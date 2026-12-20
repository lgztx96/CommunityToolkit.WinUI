#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <cstddef>
#include <winrt/Microsoft.UI.Xaml.h>
#else
import std;
import winrt.Microsoft.UI.Xaml;
#endif

// Helper to use instead of winrt::DependencyProperty in a static global. Avoids getting a dynamic initializer and
// destructor, so it saves on dll size as well as avoids destructing a WinRT object at dll unload.
struct GlobalDependencyProperty
{
	using DependencyProperty = winrt::Microsoft::UI::Xaml::DependencyProperty;

	constexpr GlobalDependencyProperty() noexcept = default;

	constexpr GlobalDependencyProperty(std::nullptr_t) noexcept
	{
	}

	GlobalDependencyProperty(DependencyProperty const& other)
	{
		Property() = other;
	}

	GlobalDependencyProperty& operator=(std::nullptr_t) noexcept
	{
		Property() = nullptr;
		return *this;
	}

	GlobalDependencyProperty& operator=(DependencyProperty const& other)
	{
		Property() = other;
		return *this;
	}

	GlobalDependencyProperty(GlobalDependencyProperty const&) = delete;
	GlobalDependencyProperty& operator=(GlobalDependencyProperty const&) = delete;

	operator DependencyProperty() const
	{
		return Property();
	}

	DependencyProperty operator()() const
	{
		return Property();
	}

	operator bool() const
	{
		return m_dependencyProperty != nullptr;
	}

	bool operator==(DependencyProperty const& other) const
	{
		return Property() == other;
	}

	bool operator!=(DependencyProperty const& other) const
	{
		return Property() != other;
	}

	bool operator==(std::nullptr_t) const
	{
		return Property() == nullptr;
	}

	bool operator!=(std::nullptr_t) const
	{
		return Property() != nullptr;
	}

private:
	DependencyProperty& Property()
	{
		return reinterpret_cast<DependencyProperty&>(m_dependencyProperty);
	}

	DependencyProperty const& Property() const
	{
		return reinterpret_cast<DependencyProperty const&>(m_dependencyProperty);
	}

	void* m_dependencyProperty{};
};
