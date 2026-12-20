#pragma once

#include "Behavior.g.h"
#include <xtk/ReferenceTracker.h>
#include "Core/ResourceHelper.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::ApplicationModel;
}

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A base class for behaviors, implementing the basic plumbing of IBehavior.
	/// </summary>
	struct Behavior : ReferenceTracker<Behavior, BehaviorT>
	{
		Behavior();

		~Behavior();

		/// <summary>
		/// Gets the <see cref="DependencyObject"/> to which the behavior is attached.
		/// </summary>
		winrt::DependencyObject AssociatedObject() const noexcept
		{
			return _associatedObject.get();
		}

		/// <summary>
		/// Attaches the behavior to the specified <see cref="DependencyObject"/>.
		/// </summary>
		/// <param name="associatedObject">The <see cref="DependencyObject"/> to which to attach.</param>
		/// <exception cref="global::System.ArgumentNullException"><paramref name="associatedObject"/> is null.</exception>
		void Attach(winrt::DependencyObject const& associatedObject)
		{
			if (associatedObject == AssociatedObject() || winrt::DesignMode::DesignModeEnabled())
			{
				return;
			}

			if (AssociatedObject())
			{
				throw winrt::hresult_error(E_FAIL, ResourceHelper::CannotAttachBehaviorMultipleTimesExceptionMessage());
			}

			if (!associatedObject)
			{
				throw winrt::hresult_invalid_argument(L"associatedObject");
			}

			_associatedObject = associatedObject;

			overridable().OnAttached();
		}

		/// <summary>
		/// Detaches the behaviors from the <see cref="Microsoft.Xaml.Interactivity.Behavior.AssociatedObject"/>.
		/// </summary>
		void Detach()
		{
			overridable().OnDetaching();
			_associatedObject = nullptr;
		}

		/// <summary>
		/// Called after the behavior is attached to the <see cref="Microsoft.Xaml.Interactivity.Behavior.AssociatedObject"/>.
		/// </summary>
		/// <remarks>
		/// Override this to hook up functionality to the <see cref="Microsoft.Xaml.Interactivity.Behavior.AssociatedObject"/>
		/// </remarks>
		virtual void OnAttached() {}

		/// <summary>
		/// Called when the behavior is being detached from its <see cref="Microsoft.Xaml.Interactivity.Behavior.AssociatedObject"/>.
		/// </summary>
		/// <remarks>
		/// Override this to unhook functionality from the <see cref="Microsoft.Xaml.Interactivity.Behavior.AssociatedObject"/>
		/// </remarks>
		virtual void OnDetaching() {}

	private:
		winrt::weak_ref<winrt::DependencyObject> _associatedObject{ nullptr };
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct Behavior : BehaviorT<Behavior, implementation::Behavior>
	{
	};
}
