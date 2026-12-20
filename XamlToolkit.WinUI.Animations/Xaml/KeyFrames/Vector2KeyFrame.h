#pragma once

#include "Vector2KeyFrame.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "../Abstract/KeyFrame{TValue,TKeyFrame}.h"
#include "../Extensions/AnimationExtensions.h"

namespace winrt
{
	using namespace ::winrt::Windows::Foundation::Numerics;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	struct Vector2KeyFrame : Vector2KeyFrameT<Vector2KeyFrame, KeyFrameBase<winrt::hstring, winrt::float2>>
	{
	public:
		Vector2KeyFrame();

		~Vector2KeyFrame();

		static void EnsureProperties();

		winrt::hstring Value() const
		{
			return winrt::unbox_value_or<winrt::hstring>(GetValue(ValueProperty()), L"");
		}
		void Value(winrt::hstring const& value)
		{
			SetValue(ValueProperty(), winrt::box_value(value));
		}

	protected:
		std::optional<winrt::float2> GetParsedValue() const override
		{
			auto value = Value();
			if (value.empty())
			{
				return std::nullopt;
			}

			return AnimationExtensions::ToVector2(value);
		}

	public:
		static GlobalDependencyProperty ValueProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct Vector2KeyFrame : Vector2KeyFrameT<Vector2KeyFrame, implementation::Vector2KeyFrame>
	{
		Vector2KeyFrame()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
