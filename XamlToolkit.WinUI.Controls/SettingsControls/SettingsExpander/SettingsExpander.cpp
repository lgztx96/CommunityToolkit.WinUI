#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "SettingsExpander.h"
#if __has_include("SettingsExpander.g.cpp")
#include "SettingsExpander.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "SettingsExpanderAutomationPeer.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	GlobalDependencyProperty SettingsExpander::HeaderProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::DescriptionProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::HeaderIconProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ContentProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ItemsHeaderProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ItemsFooterProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::IsExpandedProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ItemsProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ItemsSourceProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ItemTemplateProperty{ nullptr };

	GlobalDependencyProperty SettingsExpander::ItemContainerStyleSelectorProperty{ nullptr };

	SettingsExpander::SettingsExpander()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
		Items(winrt::single_threaded_vector<winrt::IInspectable>());
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SettingsExpander::~SettingsExpander()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void SettingsExpander::OnApplyTemplate()
	{
		base_type::OnApplyTemplate();
		SetAccessibleName();

		if (_itemsRepeater)
		{
			_itemsRepeater.get().ElementPrepared(_elementPreparedToken);
		}

		_itemsRepeater = GetTemplateChild(PART_ItemsRepeater).try_as<winrt::ItemsRepeater>();

		if (_itemsRepeater)
		{
			_elementPreparedToken = _itemsRepeater.get().ElementPrepared({ this, &SettingsExpander::ItemsRepeater_ElementPrepared });

			// Update it's source based on our current items properties.
			OnItemsConnectedPropertyChanged(*this, nullptr); // Can't get it to accept type here? (DependencyPropertyChangedEventArgs)EventArgs.Empty
		}
	}

	void SettingsExpander::SetAccessibleName()
	{
		if (auto name = winrt::AutomationProperties::GetName(*this); name.empty())
		{
			if (auto headerString = Header().try_as<winrt::hstring>(); headerString && !headerString->empty())
			{
				winrt::AutomationProperties::SetName(*this, headerString.value());
			}
		}
	}

	winrt::AutomationPeer SettingsExpander::OnCreateAutomationPeer()
	{
		return winrt::make<winrt::XamlToolkit::WinUI::Controls::implementation::SettingsExpanderAutomationPeer>(*this);
	}

	void SettingsExpander::OnIsExpandedChanged([[maybe_unused]] bool oldValue, bool newValue)
	{
		if (auto peer = winrt::FrameworkElementAutomationPeer::FromElement(*this).try_as<winrt::XamlToolkit::WinUI::Controls::SettingsExpanderAutomationPeer>())
		{
			peer.RaiseExpandedChangedEvent(newValue);
		}
	}

	void SettingsExpander::OnItemsConnectedPropertyChanged(winrt::DependencyObject const& dependencyObject, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& args)
	{
		if (auto expander = dependencyObject.try_as<class_type>())
		{
			auto impl = winrt::get_self<SettingsExpander>(expander);
			if (impl->_itemsRepeater)
			{
				auto datasource = expander.ItemsSource();

				if (datasource == nullptr)
				{
					datasource = expander.Items();
				}

				impl->_itemsRepeater.get().ItemsSource(datasource);
			}
		}
	}

	void SettingsExpander::OnIsExpandedPropertyChanged(bool oldValue, bool newValue)
	{
		OnIsExpandedChanged(oldValue, newValue);

		if (newValue)
		{
			Expanded.invoke(*this, nullptr);
		}
		else
		{
			Collapsed.invoke(*this, nullptr);
		}
	}

	void SettingsExpander::ItemsRepeater_ElementPrepared([[maybe_unused]] winrt::ItemsRepeater const& sender, winrt::ItemsRepeaterElementPreparedEventArgs const& args)
	{
		if (auto styleSelector = ItemContainerStyleSelector())
		{
			auto element = args.Element().try_as<winrt::FrameworkElement>();
			if (element && element.ReadLocalValue(winrt::FrameworkElement::StyleProperty()) == winrt::DependencyProperty::UnsetValue())
			{
				// TODO: Get item from args.Index?
				element.Style(styleSelector.SelectStyle(nullptr, element));
			}
		}
	}
}
