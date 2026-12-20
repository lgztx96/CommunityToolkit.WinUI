#include "pch.h"
#include "winrt_module_imports.h"
#include "../Notification/Notification.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void Notification::EnsureProperties()
	{
		if (!TitleProperty)
		{
			TitleProperty = winrt::DependencyProperty::Register(
				L"Title",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!MessageProperty)
		{
			MessageProperty = winrt::DependencyProperty::Register(
				L"Message",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!DurationProperty)
		{
			DurationProperty = winrt::DependencyProperty::Register(
				L"Duration",
				winrt::xaml_typename<winrt::IReference<winrt::TimeSpan>>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!SeverityProperty)
		{
			SeverityProperty = winrt::DependencyProperty::Register(
				L"Severity",
				winrt::xaml_typename<winrt::IReference<winrt::InfoBarSeverity>>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!IsIconVisibleProperty)
		{
			IsIconVisibleProperty = winrt::DependencyProperty::Register(
				L"IsIconVisible",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true)));
		}
		if (!IconSourceProperty)
		{
			IconSourceProperty = winrt::DependencyProperty::Register(
				L"IconSource",
				winrt::xaml_typename<winrt::IconSource>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!ContentProperty)
		{
			ContentProperty = winrt::DependencyProperty::Register(
				L"Content",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!ContentTemplateProperty)
		{
			ContentTemplateProperty = winrt::DependencyProperty::Register(
				L"ContentTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
		if (!ActionButtonProperty)
		{
			ActionButtonProperty = winrt::DependencyProperty::Register(
				L"ActionButton",
				winrt::xaml_typename<winrt::ButtonBase>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
	}
}
