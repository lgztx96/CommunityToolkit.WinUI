// Textually included before module imports in clang module builds.
//
// clang mangles a local class inside a module-owned inline function with a
// different local-scope number in the defining module and its importers
// (winrt::impl::make_marshaler is the observable case), so the importer's
// reference does not match the symbol emitted by the module.  Parsing base.h
// textually in the implementation unit gives every TU its own definitions with
// the TU-local mangling; include-then-import is safe.
//
// This header is force-included only in compilation units that are not module
// interface units.  Module units must not see it: declaring imported
// projection types in their global module fragment is an error.
#pragma once
// Mirror the feature macros from the component pch.h before any Windows
// header is pulled in: unknwn.h includes rpc.h, which includes windows.h.
// Without these the preprocessed windows.h would define the min/max macros
// and include headers the rest of the project expects to be excluded.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef NOMCX
#define NOMCX
#endif
#ifndef NOHELP
#define NOHELP
#endif
#ifndef NOCOMM
#define NOCOMM
#endif
// base.h must see unknwn.h first so implementing classic COM interfaces
// (IUnknown-derived IDL interfaces) compiles; pch.h would normally include
// windows.h before base.h, but the prelude runs before pch.h.
#include <unknwn.h>
#include <winrt/base.h>
