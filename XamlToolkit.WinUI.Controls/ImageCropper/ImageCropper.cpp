#include "pch.h"
#include "winrt_module_imports.h"
#include <shcore.h>
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <cmath>
#include <optional>
#include <winrt/Windows.Storage.Streams.h>
#endif
#include "ImageCropper.h"
#include "AnimatedGif.h"
#if __has_include("ImageCropper.g.cpp")
#include "ImageCropper.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	ImageCropper::ImageCropper()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));

		_maskAreaGeometryGroup.get().FillRule(winrt::FillRule::EvenOdd);
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ImageCropper::~ImageCropper()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	/// <summary>
	/// Gets the internally used aspect ratio, rather than the user-provided value. Adjusted to handle crop shape and invalid values.
	/// </summary>
	double ImageCropper::ActualAspectRatio() const
	{
		std::optional<double> aspectRatio;
		switch (CropShape())
		{
		case CropShape::Rectangular:
			aspectRatio = AspectRatio();
			break;
		case CropShape::Circular:
			aspectRatio = 1.0;
			break;
		default:
			aspectRatio = AspectRatio();
			break;
		}

		if (aspectRatio && aspectRatio > 0)
		{
			// When not null or 0.
			return aspectRatio.value();
		}
		else
		{
			// Fallback to sentinal value.
			// Used to indicate aspect ratio should be discarded and reset during manipulation of the image cropper.
			return -1;
		}
	}

	/// <summary>
	/// Gets the minimum cropped size.
	/// </summary>
	winrt::Size ImageCropper::MinCropSize()
	{
		auto aspectRatio = KeepAspectRatio() ? ActualAspectRatio() : 1;
		winrt::Size size(static_cast<float>(MinCroppedPixelLength), static_cast<float>(MinCroppedPixelLength));
		if (aspectRatio >= 1)
		{
			size.Width = static_cast<float>(size.Height * aspectRatio);
		}
		else
		{
			size.Height = static_cast<float>(size.Width / aspectRatio);
		}

		return size;
	}

	/// <summary>
	/// Gets the minimum selectable size.
	/// </summary>
	winrt::Size ImageCropper::MinSelectSize()
	{
		auto realMinSelectSize = _imageTransform.get().TransformBounds(ToRect(MinCropSize()));
		auto minLength = std::min<float>(realMinSelectSize.Width, realMinSelectSize.Height);
		if (minLength < MinSelectedLength)
		{
			auto aspectRatio = KeepAspectRatio() ? ActualAspectRatio() : 1;
			winrt::Size minSelectSize(static_cast<float>(MinSelectedLength), static_cast<float>(MinSelectedLength));
			if (aspectRatio >= 1)
			{
				minSelectSize.Width = static_cast<float>(minSelectSize.Height * aspectRatio);
			}
			else
			{
				minSelectSize.Height = static_cast<float>(minSelectSize.Width / aspectRatio);
			}

			return minSelectSize;
		}

		return winrt::Size(realMinSelectSize.Width, realMinSelectSize.Height);
	}

	void ImageCropper::OnApplyTemplate()
	{
		UnhookEvents();
		_layoutGrid = GetTemplateChild(LayoutGridName).try_as<winrt::Grid>();
		_imageCanvas = GetTemplateChild(ImageCanvasPartName).try_as<winrt::Canvas>();
		_sourceImage = GetTemplateChild(SourceImagePartName).try_as<winrt::Image>();
		_maskAreaPath = GetTemplateChild(MaskAreaPathPartName).try_as<winrt::Path>();
		_overlayAreaPath = GetTemplateChild(OverlayAreaPathPartName).try_as<winrt::Path>();
		_topThumb = GetTemplateChild(TopThumbPartName).try_as<Controls::ImageCropperThumb>();
		_bottomThumb = GetTemplateChild(BottomThumbPartName).try_as<Controls::ImageCropperThumb>();
		_leftThumb = GetTemplateChild(LeftThumbPartName).try_as<Controls::ImageCropperThumb>();
		_rightThumb = GetTemplateChild(RightThumbPartName).try_as<Controls::ImageCropperThumb>();
		_upperLeftThumb = GetTemplateChild(UpperLeftThumbPartName).try_as<Controls::ImageCropperThumb>();
		_upperRightThumb = GetTemplateChild(UpperRightThumbPartName).try_as<Controls::ImageCropperThumb>();
		_lowerLeftThumb = GetTemplateChild(LowerLeftThumbPartName).try_as<Controls::ImageCropperThumb>();
		_lowerRightThumb = GetTemplateChild(LowerRightThumbPartName).try_as<Controls::ImageCropperThumb>();
		HookUpEvents();
		UpdateThumbsVisibility();

		if (_sourceImage)
		{
			_sourceImage.get().Source(_displayImage);
		}
	}

	void ImageCropper::HookUpEvents()
	{
		if (_imageCanvas)
		{
			_imageCanvasSizeChangedToken = _imageCanvas.get().SizeChanged({ get_weak(), &ImageCropper::ImageCanvas_SizeChanged });
		}

		if (_sourceImage)
		{
			_sourceImage.get().ManipulationMode(winrt::ManipulationModes::TranslateX | winrt::ManipulationModes::TranslateY);
			_sourceImageManipulationDeltaToken = _sourceImage.get().ManipulationDelta({ get_weak(), &ImageCropper::SourceImage_ManipulationDelta });
		}

		if (_maskAreaPath)
		{
			_maskAreaPath.get().Data(_maskAreaGeometryGroup);
		}

		if (_overlayAreaPath)
		{
			_overlayAreaPath.get().Data(_overlayGeometry);
		}

		if (_topThumb)
		{
			_topThumb.get().Position(ThumbPosition::Top);
			_topThumbManipulationDeltaToken = _topThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_topThumbManipulationCompletedToken = _topThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_topThumbKeyDownToken = _topThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_topThumbKeyUpToken = _topThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_bottomThumb)
		{
			_bottomThumb.get().Position(ThumbPosition::Bottom);
			_bottomThumbManipulationDeltaToken = _bottomThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_bottomThumbManipulationCompletedToken = _bottomThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_bottomThumbKeyDownToken = _bottomThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_bottomThumbKeyUpToken = _bottomThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_leftThumb)
		{
			_leftThumb.get().Position(ThumbPosition::Left);
			_leftThumbManipulationDeltaToken = _leftThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_leftThumbManipulationCompletedToken = _leftThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_leftThumbKeyDownToken = _leftThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_leftThumbKeyUpToken = _leftThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_rightThumb)
		{
			_rightThumb.get().Position(ThumbPosition::Right);
			_rightThumbManipulationDeltaToken = _rightThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_rightThumbManipulationCompletedToken = _rightThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_rightThumbKeyDownToken = _rightThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_rightThumbKeyUpToken = _rightThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_upperLeftThumb)
		{
			_upperLeftThumb.get().Position(ThumbPosition::UpperLeft);
			_upperLeftThumbManipulationDeltaToken = _upperLeftThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_upperLeftThumbManipulationCompletedToken = _upperLeftThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_upperLeftThumbKeyDownToken = _upperLeftThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_upperLeftThumbKeyUpToken = _upperLeftThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_upperRightThumb)
		{
			_upperRightThumb.get().Position(ThumbPosition::UpperRight);
			_upperRightThumbManipulationDeltaToken = _upperRightThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_upperRightThumbManipulationCompletedToken = _upperRightThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_upperRightThumbKeyDownToken = _upperRightThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_upperRightThumbKeyUpToken = _upperRightThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_lowerLeftThumb)
		{
			_lowerLeftThumb.get().Position(ThumbPosition::LowerLeft);
			_lowerLeftThumbManipulationDeltaToken = _lowerLeftThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_lowerLeftThumbManipulationCompletedToken = _lowerLeftThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_lowerLeftThumbKeyDownToken = _lowerLeftThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_lowerLeftThumbKeyUpToken = _lowerLeftThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}

		if (_lowerRightThumb)
		{
			_lowerRightThumb.get().Position(ThumbPosition::LowerRight);
			_lowerRightThumbManipulationDeltaToken = _lowerRightThumb.get().ManipulationDelta(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationDelta });
			_lowerRightThumbManipulationCompletedToken = _lowerRightThumb.get().ManipulationCompleted(
				{ get_weak(), &ImageCropper::ImageCropperThumb_ManipulationCompleted });
			_lowerRightThumbKeyDownToken = _lowerRightThumb.get().KeyDown(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyDown });
			_lowerRightThumbKeyUpToken = _lowerRightThumb.get().KeyUp(
				{ get_weak(), &ImageCropper::ImageCropperThumb_KeyUp });
		}
	}

	void ImageCropper::UnhookEvents()
	{
		if (_imageCanvas)
		{
			_imageCanvas.get().SizeChanged(_imageCanvasSizeChangedToken);
		}

		if (_sourceImage)
		{
			_sourceImage.get().ManipulationDelta(_sourceImageManipulationDeltaToken);
		}

		if (_maskAreaPath)
		{
			_maskAreaPath.get().Data(nullptr);
		}

		if (_topThumb)
		{
			_topThumb.get().ManipulationDelta(_topThumbManipulationDeltaToken);
			_topThumb.get().ManipulationCompleted(_topThumbManipulationCompletedToken);
			_topThumb.get().KeyDown(_topThumbKeyDownToken);
			_topThumb.get().KeyUp(_topThumbKeyUpToken);
		}

		if (_bottomThumb)
		{
			_bottomThumb.get().ManipulationDelta(_bottomThumbManipulationDeltaToken);
			_bottomThumb.get().ManipulationCompleted(_bottomThumbManipulationCompletedToken);
			_bottomThumb.get().KeyDown(_bottomThumbKeyDownToken);
			_bottomThumb.get().KeyUp(_bottomThumbKeyUpToken);
		}

		if (_leftThumb)
		{
			_leftThumb.get().ManipulationDelta(_leftThumbManipulationDeltaToken);
			_leftThumb.get().ManipulationCompleted(_leftThumbManipulationCompletedToken);
			_leftThumb.get().KeyDown(_leftThumbKeyDownToken);
			_leftThumb.get().KeyUp(_leftThumbKeyUpToken);
		}

		if (_rightThumb)
		{
			_rightThumb.get().ManipulationDelta(_rightThumbManipulationDeltaToken);
			_rightThumb.get().ManipulationCompleted(_rightThumbManipulationCompletedToken);
			_rightThumb.get().KeyDown(_rightThumbKeyDownToken);
			_rightThumb.get().KeyUp(_rightThumbKeyUpToken);
		}

		if (_upperLeftThumb)
		{
			_upperLeftThumb.get().ManipulationDelta(_upperLeftThumbManipulationDeltaToken);
			_upperLeftThumb.get().ManipulationCompleted(_upperLeftThumbManipulationCompletedToken);
			_upperLeftThumb.get().KeyDown(_upperLeftThumbKeyDownToken);
			_upperLeftThumb.get().KeyUp(_upperLeftThumbKeyUpToken);
		}

		if (_upperRightThumb)
		{
			_upperRightThumb.get().ManipulationDelta(_upperRightThumbManipulationDeltaToken);
			_upperRightThumb.get().ManipulationCompleted(_upperRightThumbManipulationCompletedToken);
			_upperRightThumb.get().KeyDown(_upperRightThumbKeyDownToken);
			_upperRightThumb.get().KeyUp(_upperRightThumbKeyUpToken);
		}

		if (_lowerLeftThumb)
		{
			_lowerLeftThumb.get().ManipulationDelta(_lowerLeftThumbManipulationDeltaToken);
			_lowerLeftThumb.get().ManipulationCompleted(_lowerLeftThumbManipulationCompletedToken);
			_lowerLeftThumb.get().KeyDown(_lowerLeftThumbKeyDownToken);
			_lowerLeftThumb.get().KeyUp(_lowerLeftThumbKeyUpToken);
		}

		if (_lowerRightThumb)
		{
			_lowerRightThumb.get().ManipulationDelta(_lowerRightThumbManipulationDeltaToken);
			_lowerRightThumb.get().ManipulationCompleted(_lowerRightThumbManipulationCompletedToken);
			_lowerRightThumb.get().KeyDown(_lowerRightThumbKeyDownToken);
			_lowerRightThumb.get().KeyUp(_lowerRightThumbKeyUpToken);
		}
	}

	winrt::Size ImageCropper::MeasureOverride(winrt::Size availableSize)
	{
		const auto pixelSize = _sourcePixelSize;
		if (pixelSize.Width == 0 || pixelSize.Height == 0)
		{
			return base_type::MeasureOverride(availableSize);
		}

		if (std::isinf(availableSize.Width) || std::isinf(availableSize.Height))
		{
			if (!std::isinf(availableSize.Width))
			{
				availableSize.Height = availableSize.Width / pixelSize.Width * pixelSize.Height;
			}
			else if (!std::isinf(availableSize.Height))
			{
				availableSize.Width = availableSize.Height / pixelSize.Height * pixelSize.Width;
			}
			else
			{
				availableSize.Width = pixelSize.Width;
				availableSize.Height = pixelSize.Height;
			}

			base_type::MeasureOverride(availableSize);
			return availableSize;
		}

		return base_type::MeasureOverride(availableSize);
	}

	winrt::IAsyncOperation<winrt::IRandomAccessStream> ImageCropper::OpenSourceStreamAsync(winrt::Uri const& uri)
	{
		if (uri.SchemeName() == L"file")
		{
			const auto path = winrt::Uri::UnescapeComponent(uri.Path());
			if (path.size() < 2 || path.data()[0] != L'/')
			{
				co_return nullptr;
			}

			const std::wstring localPath{ path.data() + 1, path.size() - 1 };

			winrt::IRandomAccessStream stream{ nullptr };
			winrt::check_hresult(::CreateRandomAccessStreamOnFile(
				localPath.c_str(),
				STGM_READ,
				winrt::guid_of<winrt::IRandomAccessStream>(),
				winrt::put_abi(stream)));

			co_return stream;
		}

		winrt::IRandomAccessStream stream = co_await winrt::RandomAccessStreamReference::CreateFromUri(uri).OpenReadAsync();

		co_return stream;
	}

	void ImageCropper::SetSourceImage(winrt::BitmapImage const& displayImage, winrt::Size const& pixelSize)
	{
		_displayImage = displayImage;
		_sourcePixelSize = pixelSize;

		if (_sourceImage)
		{
			_sourceImage.get().Source(displayImage);
		}

		InvalidateMeasure();
		UpdateCropShape();
		InitImageLayout();
	}

	void ImageCropper::UnhookSourceEvents()
	{
		if (_displayImage)
		{
			_displayImage.get().ImageOpened(_sourceImageOpenedToken);
			_displayImage.get().ImageFailed(_sourceImageFailedToken);
			_displayImage = nullptr;
		}
	}

	void ImageCropper::SourceImage_Opened(winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		const auto displayImage = sender.try_as<winrt::BitmapImage>();
		if (!displayImage || displayImage != _displayImage.get())
		{
			return;
		}

		const winrt::Size pixelSize(
			static_cast<float>(displayImage.PixelWidth()),
			static_cast<float>(displayImage.PixelHeight()));

		if (pixelSize.Width < MinCropSize().Width || pixelSize.Height < MinCropSize().Height)
		{
			SetSourceImage(nullptr, winrt::Size(0, 0));
			return;
		}

		SetSourceImage(displayImage, pixelSize);
	}

	void ImageCropper::SourceImage_Failed(winrt::IInspectable const& sender, [[maybe_unused]] winrt::ExceptionRoutedEventArgs const& e)
	{
		if (sender.try_as<winrt::BitmapImage>() != _displayImage.get())
		{
			return;
		}

		SetSourceImage(nullptr, winrt::Size(0, 0));
	}

	winrt::IAsyncAction ImageCropper::SaveAsync(winrt::IRandomAccessStream stream, winrt::BitmapFileFormat bitmapFileFormat, bool keepRectangularOutput)
	{
		auto strongThis = get_strong();
		auto source = Source();
		if (!_sourcePixelSize.Width || !source)
		{
			co_return;
		}

		const auto cropShape = CropShape();
		const auto rectangular = keepRectangularOutput || cropShape == CropShape::Rectangular;

		// The source is opened again here, so only the cropped region ever gets decoded.
		const auto sourceStream = co_await OpenSourceStreamAsync(source);
		if (!sourceStream)
		{
			co_return;
		}

		if (rectangular)
		{
			// A source that carries more than one frame keeps all of them, each cropped by the same rectangle.
			if (bitmapFileFormat == BitmapFileFormat::Gif)
			{
				const auto cropped = AnimatedGif::TryCrop(sourceStream, stream, _currentCroppedRect);

				if (cropped)
				{
					co_return;
				}
			}

			co_await CropImageAsync(sourceStream, stream, _currentCroppedRect, bitmapFileFormat);
			co_return;
		}

		winrt::InMemoryRandomAccessStream croppedRegion;
		co_await CropImageAsync(sourceStream, croppedRegion, _currentCroppedRect, bitmapFileFormat);
		croppedRegion.Seek(0);
		co_await CropImageWithShapeAsync(croppedRegion, stream, bitmapFileFormat, cropShape);
	}

	void ImageCropper::Reset()
	{
		InitImageLayout(true);
	}

	bool ImageCropper::TrySetCroppedRegion(winrt::Rect rect)
	{
		// Reject regions smaller than the minimum size
		if (rect.Width < MinCropSize().Width || rect.Height < MinCropSize().Height)
		{
			return false;
		}

		// Reject regions that are not contained in the original picture
		if (winrt::RectHelper::GetLeft(rect) < winrt::RectHelper::GetLeft(_restrictedCropRect) || winrt::RectHelper::GetTop(rect) < winrt::RectHelper::GetTop(_restrictedCropRect) || winrt::RectHelper::GetRight(rect) > winrt::RectHelper::GetRight(_restrictedCropRect) || winrt::RectHelper::GetBottom(rect) > winrt::RectHelper::GetBottom(_restrictedCropRect))
		{
			return false;
		}

		// If an aspect ratio is set, reject regions that don't respect it
		// If cropping a circle, reject regions where the aspect ratio is not 1
		if (KeepAspectRatio() && ActualAspectRatio() != rect.Width / rect.Height)
		{
			return false;
		}

		_currentCroppedRect = rect;
		if (TryUpdateImageLayout(true))
		{
			UpdateSelectionThumbs(true);
			UpdateMaskArea(true);
		}

		return true;
	}
}
