#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define NOMCX
#define NOHELP
#define NOCOMM
#include <windows.h>

#undef GetCurrentTime

// STL headers must be included before import std; to avoid redefinition errors
#include <algorithm>
#include <memory>
#include <numbers>
#include <ranges>
