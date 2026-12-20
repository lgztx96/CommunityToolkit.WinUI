#pragma once

#include "tracker_ref.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <cstdint>
#include <map>
#include <memory>
#else
import std;
#endif

inline int64_t s_eventHandlerId = 0;

template <typename ImplT, typename T, typename StorageT = T>
class event_base
{
protected:
	std::shared_ptr<std::map<int64_t, StorageT>> m_handlers;

public:
	event_base(event_base const&) = delete;
	event_base& operator=(event_base const&) = delete;

	event_base() = default;

	~event_base()
	{
	}

	winrt::event_token add(const T& value)
	{
		auto const token = InterlockedIncrement64(&s_eventHandlerId);

		auto handlers = std::make_shared<std::map<int64_t, StorageT>>();
		if (auto const* before = m_handlers.get())
		{
			handlers->insert(before->begin(), before->end());
		}

		auto holder = Impl()->wrap(value);
		handlers->insert({ token, holder });
		m_handlers = std::move(handlers);
		return winrt::event_token{ token };
	}

	void remove(winrt::event_token const token)
	{
		auto handlers = std::make_shared<std::map<int64_t, StorageT>>();
		if (auto const* before = m_handlers.get())
		{
			handlers->insert(before->begin(), before->end());
		}

		handlers->erase(token.value);
		m_handlers = std::move(handlers);
	}

	template <typename... A>
	void operator()(A const&... args) const
	{
		auto handlers = m_handlers;
		if (auto const* map = handlers.get())
		{
			for (auto const& pair : *map)
			{
				auto handler = Impl()->unwrap(pair.second);
				handler(args...);
			}
		}
	}

	explicit operator bool() const noexcept
	{
		return static_cast<bool>(m_handlers) && m_handlers->size() > 0;
	}

private:
	ImplT const* Impl() const
	{
		return static_cast<ImplT const*>(this);
	}
};

template <typename T>
class event_source
	: public event_base<event_source<T>, T, tracker_ref<T>>
	, public ReferenceTrackerContainerBase
	, public ReferenceTrackerStorageHelper<event_source<T>, T>
{
public:
	event_source(ITrackerHandleManager* owner)
		: ReferenceTrackerContainerBase{ owner }
	{
	}
};

template <typename T>
class event
	: public event_base<event<T>, T, T>
	, public NonReferenceTrackerStorageHelper<T>
{
};

namespace xtk
{
	template <typename T>
	class untyped_event
		: public ::event_source<winrt::Windows::Foundation::EventHandler<T>>
	{
		using base_type = ::event_source<winrt::Windows::Foundation::EventHandler<T>>;

	public:
		explicit untyped_event(ITrackerHandleManager* owner)
			: base_type(owner)
		{
		}

		winrt::event_token operator()(winrt::Windows::Foundation::EventHandler<T> const& handler)
		{
			return this->add(handler);
		}

		void operator()(winrt::event_token const& token) noexcept
		{
			this->remove(token);
		}

		template <typename... Args>
		void invoke(Args&&... args)
		{
			base_type::operator()(std::forward<Args>(args)...);
		}
	};

	template <typename TSender, typename TArgs>
	class typed_event
		: public ::event_source<winrt::Windows::Foundation::TypedEventHandler<TSender, TArgs>>
	{
		using base_type = ::event_source<winrt::Windows::Foundation::TypedEventHandler<TSender, TArgs>>;

	public:
		explicit typed_event(ITrackerHandleManager* owner)
			: base_type(owner)
		{
		}

		winrt::event_token operator()(winrt::Windows::Foundation::TypedEventHandler<TSender, TArgs> const& handler)
		{
			return this->add(handler);
		}

		void operator()(winrt::event_token const& token) noexcept
		{
			this->remove(token);
		}

		template <typename... Args>
		void invoke(Args&&... args)
		{
			base_type::operator()(std::forward<Args>(args)...);
		}
	};
}
