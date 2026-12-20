#pragma once

#include "Vector4KeyFrame.g.h"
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
	struct Vector4KeyFrame : Vector4KeyFrameT<Vector4KeyFrame, KeyFrameBase<winrt::hstring, winrt::float4>>
	{
	public:
		Vector4KeyFrame();

		~Vector4KeyFrame();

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
		std::optional<winrt::float4> GetParsedValue() const override
		{
			auto value = Value();
			if (value.empty())
			{
				return std::nullopt;
			}

			return AnimationExtensions::ToVector4(value);
		}

	public:
		static GlobalDependencyProperty ValueProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct Vector4KeyFrame : Vector4KeyFrameT<Vector4KeyFrame, implementation::Vector4KeyFrame>
	{
		Vector4KeyFrame()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
