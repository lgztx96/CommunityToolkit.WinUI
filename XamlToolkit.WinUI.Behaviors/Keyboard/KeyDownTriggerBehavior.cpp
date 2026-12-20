#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "KeyDownTriggerBehavior.h"
#if __has_include("KeyDownTriggerBehavior.g.cpp")
#include "KeyDownTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	KeyDownTriggerBehavior::KeyDownTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	KeyDownTriggerBehavior::~KeyDownTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty KeyDownTriggerBehavior::KeyProperty{ nullptr };

	GlobalDependencyProperty KeyDownTriggerBehavior::ModifiersProperty{ nullptr };

	GlobalDependencyProperty KeyDownTriggerBehavior::ModifiersEnabledProperty{ nullptr };

	GlobalDependencyProperty KeyDownTriggerBehavior::HandledEventsTooProperty{ nullptr };

	void KeyDownTriggerBehavior::OnAttached()
	{
		if (auto frameworkElement = AssociatedObject().try_as<winrt::FrameworkElement>())
		{
			_previewKeyDownHandler = winrt::box_value(winrt::KeyEventHandler({ this, &KeyDownTriggerBehavior::OnAssociatedObjectPreviewKeyDown }));
			frameworkElement.AddHandler(winrt::UIElement::PreviewKeyDownEvent(), _previewKeyDownHandler, HandledEventsToo());
		}
	}

	void KeyDownTriggerBehavior::OnDetaching()
	{
		if (_previewKeyDownHandler)
		{
			if (auto frameworkElement = AssociatedObject().try_as<winrt::FrameworkElement>())
			{
				frameworkElement.RemoveHandler(winrt::UIElement::PreviewKeyDownEvent(), _previewKeyDownHandler);
			}

			_previewKeyDownHandler = nullptr;
		}
	}

	void KeyDownTriggerBehavior::OnAssociatedObjectPreviewKeyDown(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& args)
	{
		if (args.Key() != Key())
		{
			return;
		}

		if (ModifiersEnabled() && !CheckModifiers())
		{
			return;
		}

		args.Handled(true);
		winrt::XamlToolkit::WinUI::Interactivity::Interaction::ExecuteActions(sender, Actions(), args);
	}

	bool KeyDownTriggerBehavior::CheckModifiers()
	{
		auto ctrlState = winrt::InputKeyboardSource::GetKeyStateForCurrentThread(winrt::VirtualKey::Control);
		auto shiftState = winrt::InputKeyboardSource::GetKeyStateForCurrentThread(winrt::VirtualKey::Shift);
		auto altState = winrt::InputKeyboardSource::GetKeyStateForCurrentThread(winrt::VirtualKey::Menu);

		bool ctrl = (static_cast<uint32_t>(ctrlState) & static_cast<uint32_t>(winrt::CoreVirtualKeyStates::Down)) != 0;
		bool shift = (static_cast<uint32_t>(shiftState) & static_cast<uint32_t>(winrt::CoreVirtualKeyStates::Down)) != 0;
		bool alt = (static_cast<uint32_t>(altState) & static_cast<uint32_t>(winrt::CoreVirtualKeyStates::Down)) != 0;

		return Match(winrt::VirtualKeyModifiers::Control, ctrl) && Match(winrt::VirtualKeyModifiers::Shift, shift) && Match(winrt::VirtualKeyModifiers::Menu, alt);
	}

	bool KeyDownTriggerBehavior::Match(winrt::VirtualKeyModifiers mod, bool isDown) const
	{
		bool required = (Modifiers() & mod) != winrt::VirtualKeyModifiers::None;
		return required == isDown;
	}
}
