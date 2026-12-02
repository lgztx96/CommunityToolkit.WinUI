#pragma once

#ifdef __INTELLISENSE__
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
    using namespace Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Controls
{
    struct ResourceDictionaryExtensions
    {
        ResourceDictionaryExtensions() = default;

        static void CopyFrom(winrt::ResourceDictionary const& destination, winrt::ResourceDictionary const& source)
        {
            if (auto uri = source.Source())
            {
                destination.Source(uri);
            }
            else
            {
                // Clone theme dictionaries
                const auto themeDictionaries = source.ThemeDictionaries();
                if (themeDictionaries)
                {
                    const auto destinationThemeDictionaries = destination.ThemeDictionaries();
                    for (const auto& theme : themeDictionaries)
                    {
                        if (auto themedResource = theme.Value().try_as<winrt::ResourceDictionary>())
                        {
                            winrt::ResourceDictionary themeDictionary;
                            CopyFrom(themeDictionary, themedResource);
                            destinationThemeDictionaries.Insert(theme.Key(), themeDictionary);
                        }
                        else
                        {
                            destinationThemeDictionaries.Insert(theme.Key(), theme.Value());
                        }
                    }
                }

                // Clone merged dictionaries
                const auto mergedDictionaries = source.MergedDictionaries();
                if (mergedDictionaries)
                {
                    const auto destinationMergedDictionaries = destination.MergedDictionaries();
                    for (const auto& mergedResource : mergedDictionaries)
                    {
                        winrt::ResourceDictionary themeDictionary;
                        CopyFrom(themeDictionary, mergedResource);
                        destinationMergedDictionaries.Append(themeDictionary);
                    }
                }

                // Clone all contents
                for (const auto& item : source)
                {
                    destination.Insert(item.Key(), item.Value());
                }
            }
        }
    };
}
