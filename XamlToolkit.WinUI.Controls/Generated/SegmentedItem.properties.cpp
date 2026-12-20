#include "pch.h"
#include "winrt_module_imports.h"
#include "../Segmented/SegmentedItem.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SegmentedItem::EnsureProperties()
	{
		if (!IconProperty)
		{
			IconProperty = winrt::DependencyProperty::Register(
						L"Icon",
						winrt::xaml_typename<winrt::IconElement>(),
						winrt::xaml_typename<class_type>(),
						winrt::PropertyMetadata(nullptr, [](auto& d, auto& e)
				{
					auto self = winrt::get_self<SegmentedItem>(d.template as<class_type>());
				self->OnIconPropertyChanged(winrt::unbox_value<winrt::IconElement>(e.OldValue()), winrt::unbox_value<winrt::IconElement>(e.NewValue()));
			}));
		}
	}
}
