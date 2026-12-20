#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "RegexStateTrigger.h"
#if __has_include("RegexStateTrigger.g.cpp")
#include "RegexStateTrigger.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <regex>
#endif

namespace winrt::XamlToolkit::WinUI::implementation
{
	RegexStateTrigger::RegexStateTrigger()
	{
		UpdateTrigger();

		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RegexStateTrigger::~RegexStateTrigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty RegexStateTrigger::ValueProperty{ nullptr };

	GlobalDependencyProperty RegexStateTrigger::ExpressionProperty{ nullptr };

	GlobalDependencyProperty RegexStateTrigger::OptionsProperty{ nullptr };

	void RegexStateTrigger::OnValuePropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		winrt::get_self<RegexStateTrigger>(d.as<class_type>())->UpdateTrigger();
	}

	void RegexStateTrigger::UpdateTrigger()
	{
		auto value = Value();
		auto expression = Expression();

		bool isActive = !value.empty() && !expression.empty();

		if (isActive)
		{
			try
			{
				auto options = ToStdRegexOptions(Options());
				std::wregex pattern(expression.begin(), expression.end(), options);
				isActive = std::regex_search(value.begin(), value.end(), pattern);
			}
			catch (...)
			{
				isActive = false;
			}
		}

		SetActive(isActive);
	}

	std::regex_constants::syntax_option_type RegexStateTrigger::ToStdRegexOptions(winrt::XamlToolkit::WinUI::RegexOptions options)
	{
		using namespace std::regex_constants;

		auto flags = std::regex_constants::ECMAScript;

		if (static_cast<int>(options) & static_cast<int>(winrt::XamlToolkit::WinUI::RegexOptions::IgnoreCase))
			flags |= icase;
		if (static_cast<int>(options) & static_cast<int>(winrt::XamlToolkit::WinUI::RegexOptions::Multiline))
			flags |= multiline;
		if (static_cast<int>(options) & static_cast<int>(winrt::XamlToolkit::WinUI::RegexOptions::Optimize))
			flags |= optimize;

		return flags;
	}
}
