#include "pch.h"
#include "winrt_module_imports.h"
#include "AttachedShadowBase.h"
#if __has_include("AttachedShadowBase.g.cpp")
#include "AttachedShadowBase.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	AttachedShadowBase::AttachedShadowBase()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	AttachedShadowBase::~AttachedShadowBase()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> AttachedShadowBase::ShadowElementContextProperty =
		winrt::DependencyProperty::RegisterAttached(
			L"ShadowElementContext",
			winrt::xaml_typename<winrt::IInspectable>(),
			winrt::xaml_typename<winrt::XamlToolkit::WinUI::AttachedShadowBase>(),
			winrt::PropertyMetadata(nullptr));

	const wil::single_threaded_property<winrt::DependencyProperty> AttachedShadowBase::BlurRadiusProperty =
		winrt::DependencyProperty::Register(
			L"BlurRadius",
			winrt::xaml_typename<double>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(winrt::box_value(12.0), &AttachedShadowBase::OnDependencyPropertyChanged));

	const wil::single_threaded_property<winrt::DependencyProperty> AttachedShadowBase::ColorProperty =
		winrt::DependencyProperty::Register(
			L"Color",
			winrt::xaml_typename<winrt::Color>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(winrt::box_value(winrt::Microsoft::UI::Colors::Black()), &AttachedShadowBase::OnDependencyPropertyChanged));

	const wil::single_threaded_property<winrt::DependencyProperty> AttachedShadowBase::OffsetProperty =
		winrt::DependencyProperty::Register(
			L"Offset",
			winrt::xaml_typename<winrt::hstring>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(winrt::box_value(L""), &AttachedShadowBase::OnDependencyPropertyChanged));

	const wil::single_threaded_property<winrt::DependencyProperty> AttachedShadowBase::OpacityProperty =
		winrt::DependencyProperty::Register(
			L"Opacity",
			winrt::xaml_typename<double>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(winrt::box_value(1.0), &AttachedShadowBase::OnDependencyPropertyChanged));

	void AttachedShadowBase::OnDependencyPropertyChanged(winrt::IInspectable const& sender, winrt::DependencyPropertyChangedEventArgs const& args)
	{
		if (auto shadow = sender.try_as<class_type>())
		{
			auto ref = winrt::get_self<AttachedShadowBase>(shadow);
			ref->CallPropertyChangedForEachElement(args.Property(), args.OldValue(), args.NewValue());
		}
	}

	void AttachedShadowBase::PurgeExpiredContexts()
	{
		std::erase_if(_elementContexts, [this](auto&& weak)
		{
			const auto context = weak.get();
			if (!context)
			{
				return true;
			}

			const auto contextImpl = winrt::get_self<AttachedShadowElementContext>(context);
			if (contextImpl->_parentImpl != this)
			{
				return true;
			}

			if (!context.Element())
			{
				context.DisconnectFromElement();
				return true;
			}

			return false;
		});
	}

	winrt::XamlToolkit::WinUI::AttachedShadowElementContext AttachedShadowBase::GetShadowContext(winrt::FrameworkElement const& element) const
	{
		if (!element)
		{
			return nullptr;
		}

		const auto context = element.GetValue(ShadowElementContextProperty()).try_as<winrt::XamlToolkit::WinUI::AttachedShadowElementContext>();
		if (context && winrt::get_self<AttachedShadowElementContext>(context)->_parentImpl == this)
		{
			return context;
		}

		return nullptr;
	}

	void AttachedShadowBase::ConnectElement(winrt::FrameworkElement const& element)
	{
		if (!element)
		{
			return;
		}

		PurgeExpiredContexts();

		if (GetShadowContext(element))
		{
			return;
		}

		if (const auto existing = element.GetValue(ShadowElementContextProperty()).try_as<winrt::XamlToolkit::WinUI::AttachedShadowElementContext>())
		{
			if (const auto parent = existing.Parent(); parent)
			{
				parent.DisconnectElement(element);
			}
		}

		auto context = winrt::make_self<winrt::XamlToolkit::WinUI::implementation::AttachedShadowElementContext>(this, element);
		element.SetValue(ShadowElementContextProperty(), *context);
		_elementContexts.emplace_back(*context);
	}

	void AttachedShadowBase::DisconnectElement(winrt::FrameworkElement const& element)
	{
		PurgeExpiredContexts();

		if (!element)
		{
			return;
		}

		if (const auto context = GetShadowContext(element))
		{
			context.DisconnectFromElement();
			element.ClearValue(ShadowElementContextProperty());

			const auto contextImpl = winrt::get_self<AttachedShadowElementContext>(context);
			std::erase_if(_elementContexts, [contextImpl](auto&& weak)
			{
				if (const auto current = weak.get())
				{
					return winrt::get_self<AttachedShadowElementContext>(current) == contextImpl;
				}

				return true;
			});
		}
	}

	winrt::XamlToolkit::WinUI::AttachedShadowElementContext AttachedShadowBase::GetElementContext(winrt::FrameworkElement const& element)
	{
		return GetShadowContext(element);
	}

	bool AttachedShadowBase::SupportsOnSizeChangedEvent() const noexcept
	{
		return false;
	}

	void AttachedShadowBase::OnSizeChanged(
		[[maybe_unused]] winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context,
		[[maybe_unused]] winrt::Size newSize,
		[[maybe_unused]] winrt::Size previousSize)
	{
	}

	void AttachedShadowBase::OnElementContextInitialized(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		const auto opacity = Opacity();
		const auto blurRadius = BlurRadius();
		const auto color = Color();
		const auto offset = Offset();

		overridable().OnPropertyChanged(context, OpacityProperty, winrt::box_value(opacity), winrt::box_value(opacity));
		overridable().OnPropertyChanged(context, BlurRadiusProperty, winrt::box_value(blurRadius), winrt::box_value(blurRadius));
		overridable().OnPropertyChanged(context, ColorProperty, winrt::box_value(color), winrt::box_value(color));
		overridable().OnPropertyChanged(context, OffsetProperty, winrt::box_value(offset), winrt::box_value(offset));
		UpdateShadowClip(context);
		UpdateShadowMask(context);
		overridable().SetElementChildVisual(context);
	}

	void AttachedShadowBase::OnElementContextUninitialized(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		if (const auto element = context.Element())
		{
			winrt::ElementCompositionPreview::SetElementChildVisual(element, nullptr);
		}
		context.ClearAndDisposeResources();
	}

	winrt::IVector<winrt::XamlToolkit::WinUI::AttachedShadowElementContext> AttachedShadowBase::EnumerateElementContexts()
	{
		PurgeExpiredContexts();

		std::vector<winrt::XamlToolkit::WinUI::AttachedShadowElementContext> vec;
		vec.reserve(_elementContexts.size());

		for (const auto& weak : _elementContexts)
		{
			if (const auto context = weak.get())
			{
				vec.emplace_back(context);
			}
		}

		return winrt::single_threaded_vector<winrt::XamlToolkit::WinUI::AttachedShadowElementContext>(std::move(vec));
	}

	void AttachedShadowBase::SetElementChildVisual(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		ElementCompositionPreview::SetElementChildVisual(context.Element(), context.SpriteVisual());
	}

	void AttachedShadowBase::CallPropertyChangedForEachElement(winrt::DependencyProperty const& property, winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue)
	{
		PurgeExpiredContexts();

		for (const auto& weak : _elementContexts)
		{
			if (const auto context = weak.get(); context && context.IsInitialized())
			{
				overridable().OnPropertyChanged(context, property, oldValue, newValue);
			}
		}
	}

	winrt::CompositionBrush AttachedShadowBase::GetShadowMask([[maybe_unused]] winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		return nullptr;
	}

	winrt::CompositionClip AttachedShadowBase::GetShadowClip([[maybe_unused]] winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		return nullptr;
	}

	void AttachedShadowBase::UpdateShadowMask(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		if (const auto shadow = context.Shadow(); shadow && context.IsInitialized())
		{
			shadow.Mask(overridable().GetShadowMask(context));
		}
	}

	void AttachedShadowBase::UpdateShadowClip(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		if (const auto spriteVisual = context.SpriteVisual(); spriteVisual && context.IsInitialized())
		{
			spriteVisual.Clip(overridable().GetShadowClip(context));
		}
	}

	void AttachedShadowBase::OnPropertyChanged(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context, winrt::DependencyProperty const& property, [[maybe_unused]] winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue)
	{
		if (!context.IsInitialized())
		{
			return;
		}

		const auto shadow = context.Shadow();
		if (!shadow)
		{
			return;
		}

		if (property == BlurRadiusProperty)
		{
			shadow.BlurRadius(static_cast<float>(winrt::unbox_value<double>(newValue)));
		}
		else if (property == OpacityProperty)
		{
			shadow.Opacity(static_cast<float>(winrt::unbox_value<double>(newValue)));
		}
		else if (property == ColorProperty)
		{
			shadow.Color(winrt::unbox_value<winrt::Color>(newValue));
		}
		else if (property == OffsetProperty)
		{
			shadow.Offset(ToVector3(winrt::unbox_value<winrt::hstring>(newValue)));
		}
	}
}
