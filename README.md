# WinUI Community Toolkit (C++ Port)

This repository contains **C++ ports** of [CommunityToolkit](https://github.com/CommunityToolkit) components.

The goal is to allow seamless usage of these controls in WinUI 3 / C++ projects.

---

## Building

Requires Visual Studio 2026 or later.

The native components are built with CMake; MSBuild project files are not used.
Restore the NuGet packages listed in `cmake/Packages.cmake` first (they are
cached under `packages/`). Run the presets from a Visual Studio developer
prompt:

```powershell
cmake --preset x64-debug
cmake --build --preset x64-debug
```

Presets are available for `x64`, `win32` (x86) and `arm64` in `debug` and
`release`. Each preset selects the matching compiler architecture and package
binaries.

The `dotnet` C#/WinRT projection projects are built by the
`XamlToolkit.Interop` target. They reference the component WinMDs directly and
require the .NET SDK; pass `-DTOOLKIT_BUILD_CSHARP=OFF` to skip them.

`compile_commands.json` is generated in the build directory.

`TOOLKIT_PROJECTION_MODE` selects `MODULES` (full C++/WinRT modules, MSVC only)
or `HEADERS` (textual projections, all compilers); `AUTO` maps MSVC to `MODULES`
and every other compiler to `HEADERS`. Requesting `MODULES` with a non-MSVC
compiler is a configuration error.

`TOOLKIT_FASTABI` defaults to `OFF`; pass `-DTOOLKIT_FASTABI=ON` to generate
C++/WinRT fast ABI projections and forwarders. Components link a single
reference projection provider containing only their dependency closure, keeping
module names unique on that target's include path.

## NuGet Packages

You can install the C++ WinUI Community Toolkit packages via NuGet (it also supports .NET):

| Package | NuGet |
|---------|-------|
| XamlToolkit.WinUI.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Native/) |
| XamlToolkit.WinUI.Helpers.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Helpers.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Helpers.Native/) |
| XamlToolkit.WinUI.Converters.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Converters.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Converters.Native/) |
| XamlToolkit.WinUI.Media.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Media.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Media.Native/) |
| XamlToolkit.WinUI.Controls.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Controls.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Controls.Native/) |
| XamlToolkit.WinUI.Animations.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Animations.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Animations.Native/) |
| XamlToolkit.WinUI.Behaviors.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Behaviors.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Behaviors.Native/) |
| XamlToolkit.WinUI.Interactivity.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Interactivity.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Interactivity.Native/) |
| XamlToolkit.Labs.WinUI.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.Labs.WinUI.Native.svg)](https://www.nuget.org/packages/XamlToolkit.Labs.WinUI.Native/) |
| XamlToolkit.WinUI.Rive.Native | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Rive.Native.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Rive.Native/) |
| XamlToolkit.WinUI.Terminal | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Terminal.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Terminal/) |
| XamlToolkit.WinUI.Markdown | [![NuGet](https://img.shields.io/nuget/v/XamlToolkit.WinUI.Markdown.svg)](https://www.nuget.org/packages/XamlToolkit.WinUI.Markdown/) |

**Note:** When using the C# version, make sure to set the `<TargetFramework>` to:

```xml
<TargetFramework>net10.0-windows10.0.26100.0</TargetFramework>
```

## Controls

### MarkdownView
![MarkdownView](docs/images/MarkdownView.png)

MarkdownView support is available via [`XamlToolkit.WinUI.Markdown`](https://github.com/lgztx96/XamlToolkit.WinUI.Markdown), an optional sub-project maintained in its own repository. See the repository for details.

### RivePlayer
![RivePlayer](docs/images/Rive.webp)

Rive support is available via [`XamlToolkit.WinUI.Rive`](https://github.com/lgztx96/XamlToolkit.WinUI.Rive), an optional sub-project maintained in its own repository. See the repository for details.

### Adorner / ResizeElementAdorner
![Adorners](docs/images/Adorners.png)

### ColorAnalyzer
![ColorAnalyzer](docs/images/ColorAnalyzer.png)

### DataTable
![DataTable](docs/images/DataTable.png)

### MarkdownTextBlock

`MarkdownTextBlock` supports syntax highlighting for **C#, C++, XML, JSON, Bash and Rust**.

![MarkdownTextBlock](docs/images/MarkdownTextBlock.webp)

### Marquee
![Marquee](docs/images/Marquee.webp)

### OpacityMaskView
![OpacityMaskView](docs/images/OpacityMaskView.png)

### Ribbon
![Ribbon](docs/images/Ribbon.png)

### Shimmer
![Shimmer](docs/images/Shimmer.webp)

### TokenView
![TokenView](docs/images/TokenView.png)

### ColorPicker / ColorPickerButton
![ColorPicker](docs/images/ColorPicker.png)

### DockPanel
![DockPanel](docs/images/DockPanel.png)

### ImageCropper
![ImageCropper](docs/images/ImageCropper.png)

### LayoutTransformControl
![LayoutTransformControl](docs/images/LayoutTransformControl.png)

### MetadataControl
![MetadataControl](docs/images/MetadataControl.png)

### HeaderedContentControl / HeaderedItemsControl / HeaderedTreeView
![HeaderedContentControl](docs/images/HeaderedContentControl.png)

### ConstrainedBox
![ConstrainedBox](docs/images/ConstrainedBox.png)

### RadialGauge
:warning: The `ValueStringFormat` property **does not support .NET string format syntax** and only supports **std::format syntax**.

![RadialGauge](docs/images/RadialGauge.png)

### RangeSelector
![RangeSelector](docs/images/RangeSelector.png)

### GradientSlider
![GradientSlider](docs/images/GradientSlider.png)

### RichSuggestBox
![RichSuggestBox](docs/images/RichSuggestBox.png)

### Segmented
![Segmented](docs/images/Segmented.png)

### SettingsCard / SettingsExpander
![SettingsCard](docs/images/SettingsCard.png)

### ContentSizer / GridSplitter / PropertySizer
![GridSplitter](docs/images/GridSplitter.png)

### StaggeredLayout / StaggeredPanel
![StaggeredLayout](docs/images/StaggeredLayout.png)

### SwitchPresenter
![SwitchPresenter](docs/images/SwitchPresenter.png)

### TabbedCommandBar
![TabbedCommandBar](docs/images/TabbedCommandBar.png)

### TokenizingTextBox
![TokenizingTextBox](docs/images/TokenizingTextBox.png)

### UniformGrid
![UniformGrid](docs/images/UniformGrid.png)

### WrapPanel / WrapPanel2
![WrapPanel](docs/images/WrapPanel.png)

### AttachedDropShadow / AttachedCardShadow
![AttachedCardShadow](docs/images/AttachedCardShadow.png)

### XamlCompositionEffectBrush

![TilesBrush](docs/images/TilesBrush.png)

### TransitionHelper

![TransitionHelper](docs/images/TransitionHelper.gif)

### Windows Terminal Control

![Terminal](docs/images/Terminal.png)

Terminal Control support is available via [`XamlToolkit.WinUI.Terminal`](https://github.com/lgztx96/XamlToolkit.WinUI.Terminal)

### Windows Store NavigationView Style

![StoreNavigationViewStyle](docs/images/StoreNavigationViewStyle.png)

Add the following resource dictionary to your application's resources:
```xml
  <ResourceDictionary Source="ms-appx:///XamlToolkit.Labs.WinUI/Styles/StoreNavigationViewStyle.xaml" />
```

---

## XamlToolkit.WinUI.Animations
### ImplicitAnimations / ExplicitAnimations / ShadowAnimations
![Animations](docs/images/Animations.gif)

### EffectAnimations (XamlToolkit.WinUI.Media.Animations)
![EffectAnimations](docs/images/EffectAnimations.gif)

---

## XamlToolkit.WinUI.Interactivity

A C++/WinRT port of [XamlBehaviors](https://github.com/microsoft/XamlBehaviors), providing a lightweight behavior and trigger system for WinUI 3 applications.

This module ports the original C# WinUI XamlBehaviors implementation to C++/WinRT, while keeping full API compatibility for seamless migration.

### Notes

- `ChangePropertyAction` and `CallMethodAction` are not implemented (due to lack of reflection support in C++/WinRT); instead, property mutation is split into:
  - `ChangeCustomPropertyAction`
  - `ChangeDependencyPropertyAction`
  
- `DataTriggerBehavior` may not work with certain types.
- `EventTriggerBehavior` includes default event mappings; missing events must be manually registered via `EventManager`.
---

## XamlToolkit.WinUI.Behaviors
![Behaviors](docs/images/Behaviors.gif)

---

## Features

- Native C++/WinRT implementation for WinUI 3.
- API style compatible with CommunityToolkit controls.

## Usage

### NuGet

Add nuget packages to your project.	

Add an XML namespace like this in your XAML

```bash
xmlns:ui="using:XamlToolkit.WinUI"
xmlns:controls="using:XamlToolkit.WinUI.Controls"
xmlns:convertors="using:XamlToolkit.WinUI.Convertors"
xmlns:labs="using:XamlToolkit.Labs.WinUI"
xmlns:media="using:XamlToolkit.WinUI.Media"
```

![Sample](docs/images/Sample.png)
