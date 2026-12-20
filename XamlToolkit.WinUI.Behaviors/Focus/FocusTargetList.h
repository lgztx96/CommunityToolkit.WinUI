#pragma once

#include "FocusTargetList.g.h"
#include <xtk/ReferenceTracker.h>

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	/// <summary>
	/// A collection of FocusTarget.
	/// </summary>
	struct FocusTargetList : ReferenceTracker<FocusTargetList, FocusTargetListT>
	{
		FocusTargetList();

		~FocusTargetList();
	};
}

namespace winrt::XamlToolkit::WinUI::Behaviors::factory_implementation
{
	struct FocusTargetList : FocusTargetListT<FocusTargetList, implementation::FocusTargetList>
	{
	};
}
