#include "pch.h"
#include "winrt_module_imports.h"
#include "OnDeviceExtension.h"
#if __has_include("OnDeviceExtension.g.cpp")
#include "OnDeviceExtension.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	OnDeviceExtension::OnDeviceExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	OnDeviceExtension::~OnDeviceExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::IInspectable OnDeviceExtension::ProvideValue() const
	{
		auto deviceFamily = winrt::Windows::System::Profile::AnalyticsInfo::VersionInfo().DeviceFamily();

		if (deviceFamily == L"Windows.Desktop")
		{
			const auto desktop = Desktop();
			return desktop ? desktop : Default();
		}
		else if (deviceFamily == L"Windows.Holographic")
		{
			const auto holographic = Holographic();
			return holographic ? holographic : Default();
		}
		else if (deviceFamily == L"Windows.IoT")
		{
			const auto ioT = IoT();
			return ioT ? ioT : Default();
		}
		else if (deviceFamily == L"Windows.Team")
		{
			const auto team = Team();
			return team ? team : Default();
		}
		else if (deviceFamily == L"Windows.Xbox")
		{
			const auto xbox = Xbox();
			return xbox ? xbox : Default();
		}

		return Default();
	}

	winrt::IInspectable OnDeviceExtension::ProvideValue([[maybe_unused]] winrt::IXamlServiceProvider const& provider) const
	{
		return ProvideValue();
	}
}
