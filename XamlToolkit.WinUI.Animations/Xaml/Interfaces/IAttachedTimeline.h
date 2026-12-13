// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once
#include "../../Builders/AnimationBuilder.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <rpcndr.h>
#endif

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	/// <summary>
	/// An interface representing a XAML model for a custom animation that requires a specific parent UIElement context.
	/// </summary>
	MIDL_INTERFACE("F84C9A72-31E5-4D6B-B2F1-9C7E4A58D3F6")
	IAttachedTimeline : ::IUnknown
	{
	public:
		/// <summary>
		/// Appends the current animation to a target AnimationBuilder instance.
		/// </summary>
		virtual AnimationBuilder& AppendToBuilder(
			AnimationBuilder & builder,
			winrt::UIElement const& parent,
			std::optional<winrt::TimeSpan> delayHint = std::nullopt,
			std::optional<winrt::TimeSpan> durationHint = std::nullopt,
			std::optional<EasingType> easingTypeHint = std::nullopt,
			std::optional<winrt::EasingMode> easingModeHint = std::nullopt) = 0;
	};
}

#if defined(__MINGW32__)
// MinGW's MIDL_INTERFACE drops the IID; register it for __uuidof.
__CRT_UUID_DECL(winrt::XamlToolkit::WinUI::Animations::implementation::IAttachedTimeline,
	0xF84C9A72, 0x31E5, 0x4D6B, 0xB2, 0xF1, 0x9C, 0x7E, 0x4A, 0x58, 0xD3, 0xF6)
#endif