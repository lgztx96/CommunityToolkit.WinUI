#pragma once

#include "tracker_ref.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <memory>
#include <utility>
#include <unknwn.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.h>
#else
import std;
import winrt_base;
import winrt.Windows.Foundation;
import winrt.Microsoft.UI.Dispatching;
import winrt.Microsoft.UI.Xaml;
#endif

template <typename D, template <typename, typename...> class ImplT, typename... I>
struct ReferenceTracker
	: public ImplT<D, I..., ::IReferenceTrackerExtension>
	, public ITrackerHandleManager
{
	using impl_type = ImplT<D, I..., ::IReferenceTrackerExtension>;

	template <typename... Args>
	ReferenceTracker(Args&&... args)
		: impl_type(std::forward<Args>(args)...)
	{
		m_owningThreadId = ::GetCurrentThreadId();
		m_dispatcherQueue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::GetForCurrentThread();
		EnsureReferenceTrackerInterfaces();
	}

	bool IsOnThread() const
	{
		return ::GetCurrentThreadId() == m_owningThreadId;
	}

	void CheckThread() const
	{
		if (!IsOnThread())
		{
			throw winrt::hresult_wrong_thread();
		}
	}

	template <typename BaseType>
	auto GetBase()
	{
		return this->m_inner.template as<BaseType>();
	}

	winrt::Windows::Foundation::IInspectable GetInner()
	{
		return this->m_inner;
	}

	static void final_release(std::unique_ptr<D>&& self)
	{
		self->AddRef();
		DeleteInstanceOnUIThread(std::move(self));
	}

	static void DeleteInstanceOnUIThread(std::unique_ptr<D>&& self) noexcept
	{
		bool queued = false;

		if (!self->IsOnThread())
		{
			if (auto dispatcherQueue = static_cast<ReferenceTracker*>(self.get())->m_dispatcherQueue)
			{
				auto instance = self.release();
				dispatcherQueue.TryEnqueue(winrt::Microsoft::UI::Dispatching::DispatcherQueueHandler([instance]()
				{
					delete instance;
				}));
				queued = true;
			}
		}

		if (!queued)
		{
			self.reset();
		}
	}

	void EnsureReferenceTrackerInterfaces()
	{
		if (!this->m_inner)
		{
			winrt::impl::call_factory<winrt::Microsoft::UI::Xaml::DependencyObject, winrt::Microsoft::UI::Xaml::IDependencyObjectFactory>(
				[&](auto&& factory)
				{
					[[maybe_unused]] auto discarded = factory.CreateInstance(*this, this->m_inner);
				});
		}

		if (this->m_inner)
		{
			::ITrackerOwner* owner = nullptr;
			if (SUCCEEDED(winrt::get_unknown(this->m_inner)->QueryInterface(winrt::guid_of<::ITrackerOwner>(), reinterpret_cast<void**>(&owner))) && owner)
			{
				m_trackerOwnerInnerNoRef = owner;
				owner->Release();
			}
		}
	}

	winrt::Microsoft::UI::Dispatching::DispatcherQueue m_dispatcherQueue{ nullptr };

private:
	DWORD m_owningThreadId{};
};
