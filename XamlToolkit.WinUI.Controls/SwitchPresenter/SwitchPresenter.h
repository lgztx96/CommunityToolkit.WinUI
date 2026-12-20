#pragma once

#include "SwitchPresenter.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct SwitchPresenter : ReferenceTracker<SwitchPresenter, SwitchPresenterT>
	{
		static void EnsureProperties();

		winrt::XamlToolkit::WinUI::Controls::Case CurrentCase() const
		{
			return GetValue(CurrentCaseProperty()).try_as<winrt::XamlToolkit::WinUI::Controls::Case>();
		}

		void CurrentCase(winrt::XamlToolkit::WinUI::Controls::Case const& value)
		{
			SetValue(CurrentCaseProperty(), value);
		}

		static inline GlobalDependencyProperty CurrentCaseProperty;

		winrt::XamlToolkit::WinUI::Controls::CaseCollection SwitchCases() const
		{
			return GetValue(SwitchCasesProperty()).try_as<winrt::XamlToolkit::WinUI::Controls::CaseCollection>();
		}

		void SwitchCases(winrt::XamlToolkit::WinUI::Controls::CaseCollection const& value)
		{
			SetValue(SwitchCasesProperty(), value);
		}

		static void OnSwitchCasesPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static inline GlobalDependencyProperty SwitchCasesProperty;

		winrt::IInspectable Value() const
		{
			return GetValue(ValueProperty());
		}

		void Value(winrt::IInspectable const& value)
		{
			SetValue(ValueProperty(), value);
		}

		static void OnValuePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static inline GlobalDependencyProperty ValueProperty;

		/*winrt::IReference<winrt::TypeName> TargetType()
		{
			return GetValue(TargetTypeProperty()).try_as<winrt::IReference<winrt::TypeName>>();
		}

		void TargetType(winrt::IReference<winrt::TypeName> const& value)
		{
			SetValue(TargetTypeProperty(), value);
		}

		static inline const GlobalDependencyProperty TargetTypeProperty =
			[] { return winrt::DependencyProperty::Register(
				L"TargetType",
				winrt::xaml_typename<winrt::TypeName>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr)); };*/

		SwitchPresenter();

		~SwitchPresenter();

		void OnApplyTemplate();

	private:
		void SwitchPresenter_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void EvaluateCases();
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct SwitchPresenter : SwitchPresenterT<SwitchPresenter, implementation::SwitchPresenter>
	{
		SwitchPresenter()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
