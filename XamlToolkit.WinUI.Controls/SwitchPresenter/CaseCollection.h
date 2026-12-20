#pragma once

#include "CaseCollection.g.h"
#include <xtk/ComponentProperties.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct CaseCollection : CaseCollectionT<CaseCollection>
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
