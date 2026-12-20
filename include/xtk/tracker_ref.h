#pragma once

#include <microsoft.ui.xaml.hosting.referencetracker.h>

#if defined(__MINGW32__)
#ifndef XTK_REFERENCE_TRACKER_UUIDS_DEFINED
#define XTK_REFERENCE_TRACKER_UUIDS_DEFINED
__CRT_UUID_DECL(IReferenceTrackerExtension,
	0x4e897caa, 0x59d5, 0x4613, 0x8f, 0x8c, 0xf7, 0xeb, 0xd1, 0xf3, 0x99, 0xb0)
__CRT_UUID_DECL(ITrackerOwner,
	0xeb24c20b, 0x9816, 0x4ac7, 0x8c, 0xff, 0x36, 0xf6, 0x7a, 0x11, 0x8f, 0x4e)
#endif
#endif

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <cstdint>
#include <map>
#include <memory>
#include <type_traits>
#include <utility>
#include <unknwn.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#else
import std;
import winrt_base;
import winrt.Windows.Foundation;
import winrt.Microsoft.UI.Xaml;
#endif

struct __declspec(novtable) ITrackerHandleManager
{
	virtual ~ITrackerHandleManager() = default;

	void NewTrackerHandle(::TrackerHandle& handle) const
	{
		if (m_trackerOwnerInnerNoRef)
		{
			::TrackerHandle result{};
			if (SUCCEEDED(m_trackerOwnerInnerNoRef->CreateTrackerHandle(&result)))
			{
				handle = result;
			}
		}
	}

	void DeleteTrackerHandle(::TrackerHandle handle) const
	{
		if (m_trackerOwnerInnerNoRef && handle)
		{
			m_trackerOwnerInnerNoRef->DeleteTrackerHandle(handle);
		}
	}

	void SetTrackerValue(::TrackerHandle handle, IUnknown* value) const
	{
		if (m_trackerOwnerInnerNoRef && handle)
		{
			m_trackerOwnerInnerNoRef->SetTrackerValue(handle, value);
		}
	}

	bool GetTrackerValue(::TrackerHandle handle, IUnknown** value) const
	{
		if (!m_trackerOwnerInnerNoRef || !handle)
		{
			return false;
		}

		return !!m_trackerOwnerInnerNoRef->TryGetSafeTrackerValue(handle, value);
	}

	bool ShouldFallbackToComPointers() const
	{
		return m_trackerOwnerInnerNoRef == nullptr;
	}

protected:
	::ITrackerOwner* m_trackerOwnerInnerNoRef{ nullptr };
};

template <typename T, typename Enable = void>
struct IUnknownAccessor
{
	static IUnknown* get(T const& value)
	{
		return reinterpret_cast<IUnknown*>(winrt::get_abi(value));
	}
};

template <typename T>
struct IUnknownAccessor<winrt::com_ptr<T>>
{
	static IUnknown* get(winrt::com_ptr<T> const& value)
	{
		if (!value)
		{
			return nullptr;
		}

		auto unknown = value.template as<winrt::Windows::Foundation::IUnknown>();
		return reinterpret_cast<IUnknown*>(winrt::get_abi(unknown));
	}
};

enum class TrackerRefFallback
{
	None,
	FallbackToComPtrBeforeRS4
};

template <typename T, TrackerRefFallback fallback = TrackerRefFallback::None, typename RawStorageT = IUnknown*>
class tracker_ref final
{
	using IUnknownAccessorT = IUnknownAccessor<T>;

public:
	tracker_ref(std::nullptr_t) = delete;

	explicit tracker_ref(const ITrackerHandleManager* owner)
	{
		SetOwner(owner);
	}

	explicit tracker_ref(const ITrackerHandleManager* owner, const T& value)
	{
		SetOwner(owner);
		set(value);
	}

	tracker_ref(tracker_ref&& other) noexcept
		: m_valueNoRef(std::move(other.m_valueNoRef))
		, m_handle(std::move(other.m_handle))
		, m_owner(std::move(other.m_owner))
	{
		other.m_valueNoRef = nullptr;
		other.m_handle = nullptr;
		other.m_owner = nullptr;
	}

	tracker_ref& operator=(tracker_ref&& other) noexcept
	{
		if (this != std::addressof(other))
		{
			tracker_ref(std::move(other)).Swap(*this);
		}
		return *this;
	}

	tracker_ref(tracker_ref const& other)
	{
		SetOwner(other.m_owner);
		set(other.get());
	}

	tracker_ref& operator=(tracker_ref const& other)
	{
		if (!m_owner)
		{
			SetOwner(other.m_owner);
		}
		set(other.get());
		return *this;
	}

	tracker_ref& operator=(T const& value)
	{
		set(value);
		return *this;
	}

	tracker_ref& operator=(std::nullptr_t)
	{
		set(T{ nullptr });
		return *this;
	}

	~tracker_ref()
	{
		if (m_owner)
		{
			if (!ShouldFallbackToComPointers())
			{
				if (m_handle)
				{
					m_owner->DeleteTrackerHandle(m_handle);
				}
			}
			else
			{
				reinterpret_cast<T&>(m_valueNoRef) = nullptr;
			}
		}
	}

	void Swap(tracker_ref& other)
	{
		std::swap(m_owner, other.m_owner);
		std::swap(m_handle, other.m_handle);
		std::swap(m_valueNoRef, other.m_valueNoRef);
	}

	void set(const T& value)
	{
		if (!ShouldFallbackToComPointers())
		{
			m_valueNoRef = reinterpret_cast<RawStorageT>(winrt::get_abi(value));

			if (!m_handle && value)
			{
				m_owner->NewTrackerHandle(m_handle);
			}
			if (m_handle)
			{
				m_owner->SetTrackerValue(m_handle, IUnknownAccessorT::get(value));
			}
		}
		else
		{
			reinterpret_cast<T&>(m_valueNoRef) = value;
		}
	}

	T const& get() const
	{
		return reinterpret_cast<T const&>(m_valueNoRef);
	}

	template <typename V = T>
	V safe_get(bool useSafeGet = true) const
	{
		if (m_valueNoRef == nullptr)
		{
			return nullptr;
		}

		if (useSafeGet && !ShouldFallbackToComPointers())
		{
			winrt::com_ptr<::IUnknown> unknown;
			if (m_owner->GetTrackerValue(m_handle, unknown.put()))
			{
				if (unknown)
				{
					void* raw = nullptr;
					if (SUCCEEDED(unknown->QueryInterface(winrt::guid_of<V>(), &raw)))
					{
						return V{ raw, winrt::take_ownership_from_abi };
					}
				}

				return nullptr;
			}

			return nullptr;
		}

		return get().template as<V>();
	}

	explicit operator bool() const
	{
		return m_valueNoRef != nullptr;
	}

	bool operator==(tracker_ref const& rhs) const
	{
		return get() == rhs.get();
	}

	bool operator!=(tracker_ref const& rhs) const
	{
		return !(*this == rhs);
	}

	bool operator==(const T& rhs) const
	{
		return get() == rhs;
	}

	bool operator!=(const T& rhs) const
	{
		return !(*this == rhs);
	}

	template <typename U, std::enable_if_t<std::is_convertible_v<T, U>, int> = 0>
	operator U() const
	{
		return get();
	}

	bool operator==(std::nullptr_t) const
	{
		return m_valueNoRef == nullptr;
	}

	bool operator!=(std::nullptr_t) const
	{
		return m_valueNoRef != nullptr;
	}

	template <typename U>
	U as() const
	{
		return get().template as<U>();
	}

	template <typename U>
	U try_as() const
	{
		return get().template try_as<U>();
	}

private:
	void SetOwner(const ITrackerHandleManager* owner)
	{
		m_owner = owner;
	}

	bool ShouldFallbackToComPointers() const
	{
		return m_owner->ShouldFallbackToComPointers();
	}

	RawStorageT m_valueNoRef{ nullptr };
	::TrackerHandle m_handle{ nullptr };
	ITrackerHandleManager const* m_owner{ nullptr };
};

template <>
struct tracker_ref<winrt::hstring, TrackerRefFallback::None, IUnknown*> : winrt::hstring
{
	explicit tracker_ref(const ITrackerHandleManager*)
	{
	}

	explicit tracker_ref(const ITrackerHandleManager*, const winrt::hstring& value)
		: winrt::hstring(value)
	{
	}

	void set(const winrt::hstring& value)
	{
		static_cast<winrt::hstring&>(*this) = value;
	}

	winrt::hstring const& get() const
	{
		return static_cast<winrt::hstring const&>(*this);
	}

	winrt::hstring const& safe_get(bool) const
	{
		return static_cast<winrt::hstring const&>(*this);
	}
};

class ReferenceTrackerContainerBase
{
public:
	ReferenceTrackerContainerBase(ITrackerHandleManager* owner)
		: m_owner{ owner }
	{
	}

	ITrackerHandleManager const* GetTrackerHandleManager() const
	{
		return m_owner;
	}

private:
	ITrackerHandleManager* m_owner;
};

template <typename ImplT, typename T>
struct ReferenceTrackerStorageHelper
{
	auto wrap(const T& value) const
	{
		tracker_ref<T> holder{ Impl()->GetTrackerHandleManager() };
		holder.set(value);
		return holder;
	}

	T unwrap(const tracker_ref<T>& holder) const
	{
		return holder.get();
	}

private:
	ImplT const* Impl() const
	{
		return static_cast<ImplT const*>(this);
	}
};

template <typename T>
struct NonReferenceTrackerStorageHelper
{
	auto wrap(const T& value) const
	{
		return value;
	}

	T unwrap(const T& value) const
	{
		return value;
	}
};
