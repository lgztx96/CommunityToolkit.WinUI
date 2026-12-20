#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#include <winrt/Microsoft.UI.Xaml.Documents.h>
#include <winrt/Microsoft.UI.Xaml.Interop.h>
#endif
#include "MetadataControl.h"
#if __has_include("MetadataControl.g.cpp")
#include "MetadataControl.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Documents;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
	using namespace ::winrt::Microsoft::UI::Xaml::Interop;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	GlobalDependencyProperty MetadataControl::SeparatorProperty{ nullptr };
	GlobalDependencyProperty MetadataControl::AccessibleSeparatorProperty{ nullptr };
	GlobalDependencyProperty MetadataControl::ItemsProperty{ nullptr };
	GlobalDependencyProperty MetadataControl::TextBlockStyleProperty{ nullptr };

	void MetadataControl::EnsureProperties()
	{
		if (!SeparatorProperty)
		{
			SeparatorProperty = winrt::DependencyProperty::Register(
				L"Separator",
				winrt::xaml_typename<hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L" • "), &MetadataControl::OnPropertyChanged });
		}

		if (!AccessibleSeparatorProperty)
		{
			AccessibleSeparatorProperty = winrt::DependencyProperty::Register(
				L"AccessibleSeparator",
				winrt::xaml_typename<hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L", "), &MetadataControl::OnPropertyChanged });
		}

		if (!ItemsProperty)
		{
			ItemsProperty = winrt::DependencyProperty::Register(
				L"Items",
				winrt::xaml_typename<winrt::IVector<MetadataItem>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &MetadataControl::OnMetadataItemsChanged });
		}

		if (!TextBlockStyleProperty)
		{
			TextBlockStyleProperty = winrt::DependencyProperty::Register(
				L"TextBlockStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}

	void MetadataControl::ClearProperties()
	{
		SeparatorProperty = nullptr;
		AccessibleSeparatorProperty = nullptr;
		ItemsProperty = nullptr;
		TextBlockStyleProperty = nullptr;
	}

	MetadataControl::MetadataControl()
	{
		EnsureProperties();
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
		ActualThemeChanged({ this, &MetadataControl::OnActualThemeChanged });
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	MetadataControl::~MetadataControl()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void MetadataControl::OnApplyTemplate()
	{
		_textContainer.set(GetTemplateChild(TextContainerPart).try_as<winrt::TextBlock>());
		Update();
	}

	void MetadataControl::OnMetadataItemsChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
	{
		if (const auto control = d.try_as<class_type>())
		{
			const auto self = winrt::get_self<MetadataControl>(control);

			if (const auto oldObservableVec = e.OldValue().try_as<winrt::IObservableVector<winrt::IInspectable>>())
			{
				oldObservableVec.VectorChanged(self->_vectorChangedToken);
			}
			else if (const auto oldBindableVec = e.OldValue().try_as<winrt::IBindableObservableVector>())
			{
				oldBindableVec.VectorChanged(self->_vectorChangedToken);
			}
			else if (const auto oldCollection = e.OldValue().try_as<winrt::INotifyCollectionChanged>())
			{
				oldCollection.CollectionChanged(self->_vectorChangedToken);
			}

			if (const auto newObservableVec = e.NewValue().try_as<winrt::IObservableVector<winrt::IInspectable>>())
			{
				self->_vectorChangedToken = newObservableVec.VectorChanged(
					[weak = winrt::make_weak(control)](auto&&, auto&&)
				{
					if (const auto strong = weak.get())
					{
						winrt::get_self<MetadataControl>(strong)->Update();
					}
				});
			}
			else if (const auto newBindableVec = e.NewValue().try_as<winrt::IBindableObservableVector>())
			{
				self->_vectorChangedToken = newBindableVec.VectorChanged(
					[weak = winrt::make_weak(control)](auto&&, auto&&)
				{
					if (const auto strong = weak.get())
					{
						winrt::get_self<MetadataControl>(strong)->Update();
					}
				});
			}
			else if (const auto newCollection = e.NewValue().try_as<winrt::INotifyCollectionChanged>())
			{
				self->_vectorChangedToken = newCollection.CollectionChanged(
					[weak = winrt::make_weak(control)](auto&&, auto&&)
				{
					if (const auto strong = weak.get())
					{
						winrt::get_self<MetadataControl>(strong)->Update();
					}
				});
			}

			self->Update();
		}
	}

	void MetadataControl::OnPropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		if (const auto control = d.try_as<class_type>())
		{
			const auto self = winrt::get_self<MetadataControl>(control);
			self->Update();
		}
	}

	void MetadataControl::OnActualThemeChanged(
		[[maybe_unused]] winrt::FrameworkElement const& sender,
		[[maybe_unused]] winrt::IInspectable const& args)
	{
		Update();
	}

	void MetadataControl::Update()
	{
		if (!_textContainer)
		{
			// The template is not ready yet.
			return;
		}

		const auto textInlines = _textContainer.get().Inlines();
		textInlines.Clear();

		const auto items = Items();
		if (items == nullptr)
		{
			winrt::AutomationProperties::SetName(_textContainer.get(), L"");
			NotifyLiveRegionChanged();
			return;
		}

		winrt::Inline unitToAppend{ nullptr };
		std::wstring accessibleString;
		for (const auto& unit : items)
		{
			if (textInlines.Size() > 0)
			{
				winrt::Run run;
				run.Text(Separator());
				textInlines.Append(run);
				const auto accessibleSeparator = AccessibleSeparator();
				accessibleString.append(!accessibleSeparator.empty() ? accessibleSeparator : Separator());
			}

			winrt::Run run;
			const auto unitLabel = unit.Label();
			run.Text(unitLabel);
			unitToAppend = run;

			if (unit.Command())
			{
				winrt::Hyperlink hyperlink;
				hyperlink.UnderlineStyle(winrt::UnderlineStyle::None);
				hyperlink.Foreground(_textContainer.get().Foreground());
				hyperlink.Inlines().Append(unitToAppend);

				hyperlink.Click([weak{ winrt::make_weak(unit) }](auto&, auto&)
				{
					if (const auto strongUnit = weak.get())
					{
						const auto command = strongUnit.Command();
						const auto parameter = strongUnit.CommandParameter();
						if (command.CanExecute(parameter))
						{
							command.Execute(parameter);
						}
					}
				});

				unitToAppend = hyperlink;
			}

			const auto accessibleLabel = unit.AccessibleLabel();
			const auto unitAccessibleLabel = !accessibleLabel.empty() ? accessibleLabel : unitLabel;
			winrt::AutomationProperties::SetName(unitToAppend, unitAccessibleLabel);
			accessibleString.append(unitAccessibleLabel);

			textInlines.Append(unitToAppend);
		}

		winrt::AutomationProperties::SetName(_textContainer.get(), accessibleString);
		NotifyLiveRegionChanged();
	}

	void MetadataControl::NotifyLiveRegionChanged()
	{
		if (winrt::AutomationPeer::ListenerExists(winrt::AutomationEvents::LiveRegionChanged))
		{
			if (const auto peer = winrt::FrameworkElementAutomationPeer::FromElement(*this))
			{
				peer.RaiseAutomationEvent(winrt::AutomationEvents::LiveRegionChanged);
			}
		}
	}
}
