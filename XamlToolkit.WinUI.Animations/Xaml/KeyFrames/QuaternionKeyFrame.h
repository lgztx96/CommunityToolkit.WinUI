#pragma once

#include "QuaternionKeyFrame.g.h"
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
	struct QuaternionKeyFrame : QuaternionKeyFrameT<QuaternionKeyFrame, KeyFrameBase<winrt::hstring, winrt::quaternion>>
	{
	public:
		QuaternionKeyFrame();

		~QuaternionKeyFrame();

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
		std::optional<winrt::quaternion> GetParsedValue() const override
		{
			auto value = Value();
			if (value.empty())
			{
				return std::nullopt;
			}

			return AnimationExtensions::ToQuaternion(value);
		}

	public:
		static GlobalDependencyProperty ValueProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct QuaternionKeyFrame : QuaternionKeyFrameT<QuaternionKeyFrame, implementation::QuaternionKeyFrame>
	{
		QuaternionKeyFrame()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
