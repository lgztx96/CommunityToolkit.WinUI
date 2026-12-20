#pragma once

#include "CaseCollection.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct CaseCollection : ReferenceTracker<CaseCollection, CaseCollectionT>
	{
		CaseCollection();

		~CaseCollection();
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct CaseCollection : CaseCollectionT<CaseCollection, implementation::CaseCollection>
	{
		CaseCollection()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
