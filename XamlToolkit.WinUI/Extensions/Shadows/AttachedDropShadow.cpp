#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <ranges>
#endif
#include "AttachedDropShadow.h"
#if __has_include("AttachedDropShadow.g.cpp")
#include "AttachedDropShadow.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	AttachedDropShadow::AttachedDropShadow()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	AttachedDropShadow::~AttachedDropShadow()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	static inline bool Contains(winrt::VisualCollection const& collection, winrt::Visual const& visual)
	{
		return std::ranges::any_of(collection, [&](const auto& item)
		{ return item == visual; });
	}

	void AttachedDropShadow::OnCastToPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
	{
		if (auto obj = d.try_as<class_type>())
		{
			auto shadow = winrt::get_self<AttachedDropShadow>(obj);
			if (auto element = e.OldValue().try_as<winrt::FrameworkElement>())
			{
				winrt::ElementCompositionPreview::SetElementChildVisual(element, nullptr);
				if (shadow->_castToSizeChangedToken)
				{
					element.SizeChanged(shadow->_castToSizeChangedToken);
					shadow->_castToSizeChangedToken = { 0 };
				}
			}

			if (auto elementNew = e.NewValue().try_as<winrt::FrameworkElement>())
			{
				auto prevContainer = shadow->_container;

				auto child = winrt::ElementCompositionPreview::GetElementChildVisual(elementNew);
				if (auto visual = child.try_as<winrt::ContainerVisual>())
				{
					shadow->_container = visual;
				}
				else
				{
					auto compositor = winrt::CompositionTarget::GetCompositorForCurrentThread();
					shadow->_container = compositor.CreateContainerVisual();

					winrt::ElementCompositionPreview::SetElementChildVisual(elementNew, shadow->_container);
				}

				const auto contexts = shadow->EnumerateElementContexts();

				// Need to remove all old children from previous container if it's changed
				if (prevContainer && prevContainer != shadow->_container)
				{
					const auto prevChildren = prevContainer.Children();
					for (const auto& context : contexts)
					{
						if (context.IsInitialized()
							//&& prevChildren.IndexOf(context.SpriteVisual())
						)
						{
							prevChildren.Remove(context.SpriteVisual());
						}
					}
				}

				// Make sure all child shadows are hooked into container
				for (const auto& context : contexts)
				{
					if (context.IsInitialized())
					{
						shadow->SetElementChildVisual(context);
					}
				}

				shadow->_castToSizeChangedToken = elementNew.SizeChanged(
					[shadowWeak(winrt::make_weak(obj))](auto& s, auto& e)
				{
					if (auto shadow = shadowWeak.get())
					{
						auto shadowSelf = winrt::get_self<AttachedDropShadow>(shadow);
						shadowSelf->CastToElement_SizeChanged(s, e);
					}
				});

				// Re-trigger updates to all shadow locations for new parent
				shadow->CastToElement_SizeChanged(nullptr, nullptr);
			}
		}
	}

	void AttachedDropShadow::CastToElement_SizeChanged([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::SizeChangedEventArgs const& e)
	{
		// Don't use sender or 'e' here as related to container element not
		// element for shadow, grab values off context. (Also may be null from internal call.)
		for (const auto& context : EnumerateElementContexts())
		{
			if (context.IsInitialized())
			{
				// TODO: Should we use ActualWidth/Height instead of RenderSize?
				auto renderSize = context.Element().RenderSize();
				OnSizeChanged(context, renderSize, renderSize);
			}
		}
	}

	void AttachedDropShadow::OnElementContextUninitialized(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		auto contextSelf = winrt::get_self<AttachedShadowElementContext>(context);

		const auto spriteVisual = context.SpriteVisual();
		if (_container
			//&& _container.Children().Contains(spriteVisual)
		)
		{
			_container.Children().Remove(spriteVisual);
		}

		if (spriteVisual)
		{
			spriteVisual.StopAnimation(L"Size");
		}

		if (const auto element = context.Element())
		{
			element.LayoutUpdated(contextSelf->_layoutUpdatedToken);

			if (const auto token = contextSelf->VisibilityToken())
			{
				element.UnregisterPropertyChangedCallback(winrt::UIElement::VisibilityProperty(), token.value());
				contextSelf->VisibilityToken(std::nullopt);
			}
		}

		base_type::OnElementContextUninitialized(context);
	}

	void AttachedDropShadow::SetElementChildVisual(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		if (_container)
		{
			const auto children = _container.Children();
			const auto spriteVisual = context.SpriteVisual();
			if (!Contains(children, spriteVisual))
			{
				children.InsertAtTop(spriteVisual);
			}
		}

		if (const auto element = context.Element())
		{
			auto contextSelf = winrt::get_self<AttachedShadowElementContext>(context);
			// Handles size changing and other elements around it updating.
			contextSelf->_layoutUpdatedToken = element.LayoutUpdated({ get_weak(), &AttachedDropShadow::Element_LayoutUpdated });

			if (auto visibilityToken = contextSelf->VisibilityToken())
			{
				element.UnregisterPropertyChangedCallback(winrt::UIElement::VisibilityProperty(), visibilityToken.value());
				contextSelf->VisibilityToken(std::nullopt);
			}

			contextSelf->VisibilityToken(element.RegisterPropertyChangedCallback(winrt::UIElement::VisibilityProperty(), { get_weak(), &AttachedDropShadow::Element_VisibilityChanged }));
		}
	}

	void AttachedDropShadow::Element_LayoutUpdated([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::IInspectable const& e)
	{
		// Update other shadows to account for layout changes
		CastToElement_SizeChanged(nullptr, nullptr);
	}

	void AttachedDropShadow::Element_VisibilityChanged(winrt::DependencyObject const& sender, [[maybe_unused]] winrt::DependencyProperty const& dp)
	{
		auto element = sender.try_as<winrt::FrameworkElement>();
		auto context = element ? GetElementContext(element).try_as<winrt::XamlToolkit::WinUI::AttachedShadowElementContext>() : nullptr;
		if (element && context)
		{
			if (element.Visibility() == winrt::Visibility::Collapsed)
			{
				if (_container
					//&& _container.Children().Contains(context.SpriteVisual())
				)
				{
					_container.Children().Remove(context.SpriteVisual());
				}
			}
			else if (_container)
			{
				const auto children = _container.Children();
				const auto spriteVisual = context.SpriteVisual();
				if (!Contains(children, spriteVisual))
				{
					children.InsertAtTop(spriteVisual);
				}
			}
		}

		// Update other shadows to account for layout changes
		CastToElement_SizeChanged(nullptr, nullptr);
	}

	winrt::CompositionBrush AttachedDropShadow::GetShadowMask(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context)
	{
		winrt::CompositionBrush mask{ nullptr };

		if (const auto element = context.Element())
		{
			if (IsMasked())
			{
				// We check for IAlphaMaskProvider first, to ensure that we use the custom
				// alpha mask even if Content happens to extend any of the other classes
				if (auto maskedControl = element.try_as<IAlphaMaskProvider>())
				{
					if (maskedControl.WaitUntilLoaded() && !element.IsLoaded())
					{
						auto elementLoadedToken = std::make_shared<winrt::event_token>();
						*elementLoadedToken = element.Loaded([elementLoadedToken, weakThis{ get_weak() }](auto& s, auto& e)
						{
							auto element = s.template try_as<winrt::FrameworkElement>();
							if (auto shadow = weakThis.get())
							{
								shadow->CustomMaskedElement_Loaded(s, e);
							}

							element.Loaded(*elementLoadedToken);
						});
					}
					else
					{
						mask = maskedControl.GetAlphaMask();
					}
				}
				else if (auto image = element.try_as<winrt::Image>())
				{
					mask = image.GetAlphaMask();
				}
				else if (auto shape = element.try_as<winrt::Shape>())
				{
					mask = shape.GetAlphaMask();
				}
				else if (auto textBlock = element.try_as<winrt::TextBlock>())
				{
					mask = textBlock.GetAlphaMask();
				}
			}

			// If we don't have a mask and have specified rounded corners, we'll generate a simple quick mask.
			// This is the same code from link:AttachedCardShadow.cs:GetShadowMask
			if (mask == nullptr)
			{
				const auto cornerRadius = CornerRadius();
				const auto compositor = context.Compositor();
				if (cornerRadius > 0 && compositor)
				{
					// Create rounded rectangle geometry and add it to a shape
					auto geometry = context.GetResource(RoundedRectangleGeometryResourceKey).try_as<winrt::CompositionRoundedRectangleGeometry>();
					if (!geometry) geometry = context.AddResource(RoundedRectangleGeometryResourceKey,
																  compositor.CreateRoundedRectangleGeometry())
												  .as<winrt::CompositionRoundedRectangleGeometry>();

					geometry.CornerRadius(winrt::float2(static_cast<float>(cornerRadius)));

					auto shape = context.GetResource(ShapeResourceKey).try_as<winrt::CompositionSpriteShape>();
					if (!shape) shape = context.AddResource(ShapeResourceKey, compositor.CreateSpriteShape(geometry)).as<CompositionSpriteShape>();
					shape.FillBrush(compositor.CreateColorBrush(winrt::Microsoft::UI::Colors::Black()));

					// Create a ShapeVisual so that our geometry can be rendered to a visual
					auto shapeVisual = context.GetResource(ShapeVisualResourceKey).try_as<winrt::ShapeVisual>();
					if (!shapeVisual) shapeVisual = context.AddResource(ShapeVisualResourceKey, compositor.CreateShapeVisual()).as<ShapeVisual>();
					const auto shapes = shapeVisual.Shapes();
					if (uint32_t index; !shapes.IndexOf(shape, index))
					{
						shapes.Append(shape);
					}

					// Create a CompositionVisualSurface, which renders our ShapeVisual to a texture
					auto visualSurface = context.GetResource(VisualSurfaceResourceKey).try_as<winrt::CompositionVisualSurface>();
					if (!visualSurface) visualSurface = context.AddResource(VisualSurfaceResourceKey, compositor.CreateVisualSurface()).as<CompositionVisualSurface>();
					visualSurface.SourceVisual(shapeVisual);

					// Create a CompositionSurfaceBrush to render our CompositionVisualSurface to a brush.
					// Now we have a rounded rectangle brush that can be used on as the mask for our shadow.
					auto surfaceBrush = context.GetResource(SurfaceBrushResourceKey).try_as<winrt::CompositionSurfaceBrush>();
					if (!surfaceBrush) surfaceBrush = context.AddResource(
																 SurfaceBrushResourceKey,
																 compositor.CreateSurfaceBrush(visualSurface))
														  .as<winrt::CompositionSurfaceBrush>();

					winrt::float2 size(element.RenderSize());
					shapeVisual.Size(size);
					visualSurface.SourceSize(size);
					geometry.Size(size);

					mask = surfaceBrush;
				}
			}

			// Position our shadow in the correct spot to match the corresponding element.
			if (auto spriteVisual = context.SpriteVisual())
			{
				auto point = UIElementExtensions::CoordinatesFrom(element, CastTo());
				auto offset = winrt::float3(winrt::float2(point), 0.0f);
				spriteVisual.Offset(offset);

				BindSizeAndScale(spriteVisual, element);
			}
		}

		return mask;
	}

	void AttachedDropShadow::BindSizeAndScale(winrt::CompositionObject const& source, winrt::UIElement const& target)
	{
		auto visual = winrt::ElementCompositionPreview::GetElementVisual(target);
		auto bindSizeAnimation = source.Compositor().CreateExpressionAnimation(L"visual.Size * visual.Scale.XY");

		bindSizeAnimation.SetReferenceParameter(L"visual", visual);

		// Start the animation
		source.StartAnimation(L"Size", bindSizeAnimation);
	}

	void AttachedDropShadow::CustomMaskedElement_Loaded(winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		auto element = sender.try_as<winrt::FrameworkElement>();
		if (auto context = GetElementContext(element).try_as<winrt::XamlToolkit::WinUI::AttachedShadowElementContext>())
		{
			// context.Element().Loaded -= CustomMaskedElement_Loaded;

			UpdateShadowClip(context);
			UpdateShadowMask(context);
		}
	}

	void AttachedDropShadow::OnSizeChanged(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context, winrt::Size newSize, winrt::Size previousSize)
	{
		if (auto spriteVisual = context.SpriteVisual())
		{
			auto point = UIElementExtensions::CoordinatesFrom(context.Element(), CastTo());
			auto offset = winrt::float3(winrt::float2(point), 0.0f);
			spriteVisual.Offset(offset);
		}

		UpdateShadowClip(context);
		UpdateShadowMask(context);

		base_type::OnSizeChanged(context, newSize, previousSize);
	}

	void AttachedDropShadow::OnPropertyChanged(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context, winrt::DependencyProperty const& property, winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue)
	{
		if (property == IsMaskedProperty())
		{
			UpdateShadowMask(context);
		}
		else if (property == CornerRadiusProperty())
		{
			if (auto geometry = context.GetResource(RoundedRectangleGeometryResourceKey).try_as<CompositionRoundedRectangleGeometry>())
			{
				geometry.CornerRadius(winrt::float2(static_cast<float>(winrt::unbox_value<double>(newValue))));
			}

			UpdateShadowMask(context);
		}
		else
		{
			base_type::OnPropertyChanged(context, property, oldValue, newValue);
		}
	}
}
