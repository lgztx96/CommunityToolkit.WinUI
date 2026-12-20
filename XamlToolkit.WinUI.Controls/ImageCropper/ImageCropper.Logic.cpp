#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <cmath>
#endif
#include "ImageCropper.h"

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Foundation::Numerics;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ImageCropper::InitImageLayout(bool animate)
	{
		if (_sourcePixelSize.Width > 0 && _sourcePixelSize.Height > 0)
		{
			_restrictedCropRect = winrt::Rect(0, 0, _sourcePixelSize.Width, _sourcePixelSize.Height);
			if (IsValidRect(_restrictedCropRect))
			{
				_currentCroppedRect = KeepAspectRatio() ? GetUniformRect(_restrictedCropRect, ActualAspectRatio()) : _restrictedCropRect;

				if (TryUpdateImageLayout(animate))
				{
					UpdateSelectionThumbs(animate);
					UpdateMaskArea(animate);
				}
			}
		}

		UpdateThumbsVisibility();
	}

	bool ImageCropper::TryUpdateImageLayout(bool animate)
	{
		if (Source() && IsValidRect(CanvasRect()))
		{
			auto uniformSelectedRect = GetUniformRect(CanvasRect(), _currentCroppedRect.Width / _currentCroppedRect.Height);

			return TryUpdateImageLayoutWithViewport(uniformSelectedRect, _currentCroppedRect, animate);
		}

		return false;
	}

	bool ImageCropper::TryUpdateImageLayoutWithViewport(winrt::Rect viewport, winrt::Rect viewportImageRect, bool animate)
	{
		if (!IsValidRect(viewport) || !IsValidRect(viewportImageRect))
		{
			return false;
		}

		auto imageScale = viewport.Width / viewportImageRect.Width;
		_imageTransform.get().ScaleY(imageScale);
		_imageTransform.get().ScaleX(imageScale);
		const auto translateX = viewport.X - (viewportImageRect.X * imageScale);
		const auto translateY = viewport.Y - (viewportImageRect.Y * imageScale);
		_imageTransform.get().TranslateX(translateX);
		_imageTransform.get().TranslateY(translateY);
		const auto inverseScale = 1 / imageScale;
		_inverseImageTransform.get().ScaleY(inverseScale);
		_inverseImageTransform.get().ScaleX(inverseScale);
		_inverseImageTransform.get().TranslateX(-translateX / imageScale);
		_inverseImageTransform.get().TranslateY(-translateY / imageScale);
		_restrictedSelectRect = _imageTransform.get().TransformBounds(_restrictedCropRect);

		if (animate)
		{
			AnimateUIElementOffset(winrt::Point(static_cast<float>(translateX), static_cast<float>(translateY)), _animationDuration, _sourceImage);
			AnimateUIElementScale(imageScale, _animationDuration, _sourceImage);
		}
		else
		{
			auto targetVisual = winrt::ElementCompositionPreview::GetElementVisual(_sourceImage);
			targetVisual.Offset(winrt::float3(static_cast<float>(translateX), static_cast<float>(translateY), 0));
			targetVisual.Scale(winrt::float3(imageScale));
		}

		return true;
	}

	void ImageCropper::UpdateCroppedRect(ThumbPosition position, winrt::Point diffPos)
	{
		if ((diffPos.X == 0 && diffPos.Y == 0) || !IsValidRect(CanvasRect()))
		{
			return;
		}

		double radian = 0, diffPointRadian = 0;
		if (KeepAspectRatio())
		{
			radian = std::atan(ActualAspectRatio());
			diffPointRadian = std::atan(diffPos.X / diffPos.Y);
		}

		winrt::Point startPoint(_startX, _startY);
		winrt::Point endPoint(_endX, _endY);
		auto currentSelectedRect = ToRect(startPoint, endPoint);
		switch (position)
		{
		case ThumbPosition::Top:
			if (KeepAspectRatio())
			{
				auto x = -diffPos.Y * ActualAspectRatio();
				winrt::Point originSizeChange(static_cast<float>(x), -diffPos.Y);
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				startPoint.X += -safeChange.X / 2;
				endPoint.X += safeChange.X / 2;
				startPoint.Y += -safeChange.Y;
			}
			else
			{
				startPoint.Y += diffPos.Y;
			}

			break;
		case ThumbPosition::Bottom:
			if (KeepAspectRatio())
			{
				auto x = diffPos.Y * ActualAspectRatio();
				winrt::Point originSizeChange(static_cast<float>(x), diffPos.Y);
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				startPoint.X += -safeChange.X / 2;
				endPoint.X += safeChange.X / 2;
				endPoint.Y += safeChange.Y;
			}
			else
			{
				endPoint.Y += diffPos.Y;
			}

			break;
		case ThumbPosition::Left:
			if (KeepAspectRatio())
			{
				auto y = -diffPos.X / ActualAspectRatio();
				winrt::Point originSizeChange(-diffPos.X, static_cast<float>(y));
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				startPoint.Y += -safeChange.Y / 2;
				endPoint.Y += safeChange.Y / 2;
				startPoint.X += -safeChange.X;
			}
			else
			{
				startPoint.X += diffPos.X;
			}

			break;
		case ThumbPosition::Right:
			if (KeepAspectRatio())
			{
				auto y = diffPos.X / ActualAspectRatio();
				winrt::Point originSizeChange(diffPos.X, static_cast<float>(y));
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				startPoint.Y += -safeChange.Y / 2;
				endPoint.Y += safeChange.Y / 2;
				endPoint.X += safeChange.X;
			}
			else
			{
				endPoint.X += diffPos.X;
			}

			break;
		case ThumbPosition::UpperLeft:
			if (KeepAspectRatio())
			{
				auto effectiveLength = diffPos.Y / std::cos(diffPointRadian) * std::cos(diffPointRadian - radian);
				auto x = -effectiveLength * std::sin(radian);
				auto y = -effectiveLength * std::cos(radian);
				winrt::Point originSizeChange(static_cast<float>(x), static_cast<float>(y));
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				diffPos.X = -safeChange.X;
				diffPos.Y = -safeChange.Y;
			}

			startPoint.X += diffPos.X;
			startPoint.Y += diffPos.Y;
			break;
		case ThumbPosition::UpperRight:
			if (KeepAspectRatio())
			{
				diffPointRadian = -diffPointRadian;
				auto effectiveLength = diffPos.Y / std::cos(diffPointRadian) * std::cos(diffPointRadian - radian);
				auto x = -effectiveLength * std::sin(radian);
				auto y = -effectiveLength * std::cos(radian);
				winrt::Point originSizeChange(static_cast<float>(x), static_cast<float>(y));
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				diffPos.X = safeChange.X;
				diffPos.Y = -safeChange.Y;
			}

			endPoint.X += diffPos.X;
			startPoint.Y += diffPos.Y;
			break;
		case ThumbPosition::LowerLeft:
			if (KeepAspectRatio())
			{
				diffPointRadian = -diffPointRadian;
				auto effectiveLength = diffPos.Y / std::cos(diffPointRadian) * std::cos(diffPointRadian - radian);
				auto x = effectiveLength * std::sin(radian);
				auto y = effectiveLength * std::cos(radian);
				winrt::Point originSizeChange(static_cast<float>(x), static_cast<float>(y));
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				diffPos.X = -safeChange.X;
				diffPos.Y = safeChange.Y;
			}

			startPoint.X += diffPos.X;
			endPoint.Y += diffPos.Y;
			break;
		case ThumbPosition::LowerRight:
			if (KeepAspectRatio())
			{
				auto effectiveLength = diffPos.Y / std::cos(diffPointRadian) * std::cos(diffPointRadian - radian);
				auto x = effectiveLength * std::sin(radian);
				auto y = effectiveLength * std::cos(radian);
				winrt::Point originSizeChange(static_cast<float>(x), static_cast<float>(y));
				auto safeChange = GetSafeSizeChangeWhenKeepAspectRatio(_restrictedSelectRect, position, currentSelectedRect, originSizeChange, ActualAspectRatio());
				diffPos.X = safeChange.X;
				diffPos.Y = safeChange.Y;
			}

			endPoint.X += diffPos.X;
			endPoint.Y += diffPos.Y;
			break;
		}

		if (!IsSafeRect(startPoint, endPoint, MinSelectSize()))
		{
			if (KeepAspectRatio())
			{
				if ((endPoint.Y - startPoint.Y) < (_endY - _startY) ||
					(endPoint.X - startPoint.X) < (_endX - _startX))
				{
					return;
				}
			}
			else
			{
				auto safeRect = GetSafeRect(startPoint, endPoint, MinSelectSize(), position);
				safeRect = winrt::RectHelper::Intersect(safeRect, _restrictedSelectRect);
				startPoint = winrt::Point(safeRect.X, safeRect.Y);
				endPoint = winrt::Point(safeRect.X + safeRect.Width, safeRect.Y + safeRect.Height);
			}
		}

		auto isEffectiveRegion = IsSafePoint(_restrictedSelectRect, startPoint) &&
								 IsSafePoint(_restrictedSelectRect, endPoint);
		auto selectedRect = ToRect(startPoint, endPoint);
		if (!isEffectiveRegion)
		{
			if (!IsCornerThumb(position) && TryGetContainedRect(_restrictedSelectRect, selectedRect))
			{
				startPoint = winrt::Point(winrt::RectHelper::GetLeft(selectedRect), winrt::RectHelper::GetTop(selectedRect));

				endPoint = winrt::Point(winrt::RectHelper::GetRight(selectedRect), winrt::RectHelper::GetBottom(selectedRect));
			}
			else
			{
				return;
			}
		}

		selectedRect = winrt::RectHelper::Union(selectedRect, CanvasRect());
		if (selectedRect != CanvasRect())
		{
			auto croppedRect = _inverseImageTransform.get().TransformBounds(ToRect(startPoint, endPoint));
			croppedRect = winrt::RectHelper::Intersect(croppedRect, _restrictedCropRect);
			_currentCroppedRect = croppedRect;
			auto viewportRect = GetUniformRect(CanvasRect(), selectedRect.Width / selectedRect.Height);
			auto viewportImgRect = _inverseImageTransform.get().TransformBounds(selectedRect);

			if (TryUpdateImageLayoutWithViewport(viewportRect, viewportImgRect))
			{
				UpdateSelectionThumbs();
				UpdateMaskArea();
			}
		}
		else
		{
			UpdateSelectionThumbs(startPoint, endPoint);
			UpdateMaskArea();
		}
	}

	void ImageCropper::UpdateSelectionThumbs(bool animate)
	{
		auto selectedRect = _imageTransform.get().TransformBounds(_currentCroppedRect);
		auto startPoint = GetSafePoint(_restrictedSelectRect, winrt::Point(selectedRect.X, selectedRect.Y));
		auto endPoint = GetSafePoint(_restrictedSelectRect, winrt::Point(selectedRect.X + selectedRect.Width, selectedRect.Y + selectedRect.Height));

		UpdateSelectionThumbs(startPoint, endPoint, animate);
	}

	void ImageCropper::UpdateSelectionThumbs(winrt::Point startPoint, winrt::Point endPoint, bool animate)
	{
		_startX = startPoint.X;
		_startY = startPoint.Y;
		_endX = endPoint.X;
		_endY = endPoint.Y;
		auto center = SelectionAreaCenter();

		winrt::Storyboard storyboard{ nullptr };
		winrt::TimelineCollection children{ nullptr };
		if (animate)
		{
			storyboard = winrt::Storyboard();
			children = storyboard.Children();
		}

		if (_topThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(center.X, _animationDuration, _topThumb, L"X", true));
					children.Append(CreateDoubleAnimation(_startY, _animationDuration, _topThumb, L"Y", true));
				}
			}
			else
			{
				_topThumb.get().X(center.X);
				_topThumb.get().Y(_startY);
			}
		}

		if (_bottomThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(center.X, _animationDuration, _bottomThumb, L"X", true));
					children.Append(CreateDoubleAnimation(_endY, _animationDuration, _bottomThumb, L"Y", true));
				}
			}
			else
			{
				_bottomThumb.get().X(center.X);
				_bottomThumb.get().Y(_endY);
			}
		}

		if (_leftThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(_startX, _animationDuration, _leftThumb, L"X", true));
					children.Append(CreateDoubleAnimation(center.Y, _animationDuration, _leftThumb, L"Y", true));
				}
			}
			else
			{
				_leftThumb.get().X(_startX);
				_leftThumb.get().Y(center.Y);
			}
		}

		if (_rightThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(_endX, _animationDuration, _rightThumb, L"X", true));
					children.Append(CreateDoubleAnimation(center.Y, _animationDuration, _rightThumb, L"Y", true));
				}
			}
			else
			{
				_rightThumb.get().X(_endX);
				_rightThumb.get().Y(center.Y);
			}
		}

		if (_upperLeftThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(_startX, _animationDuration, _upperLeftThumb, L"X", true));
					children.Append(CreateDoubleAnimation(_startY, _animationDuration, _upperLeftThumb, L"Y", true));
				}
			}
			else
			{
				_upperLeftThumb.get().X(_startX);
				_upperLeftThumb.get().Y(_startY);
			}
		}

		if (_upperRightThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(_endX, _animationDuration, _upperRightThumb, L"X", true));
					children.Append(CreateDoubleAnimation(_startY, _animationDuration, _upperRightThumb, L"Y", true));
				}
			}
			else
			{
				_upperRightThumb.get().X(_endX);
				_upperRightThumb.get().Y(_startY);
			}
		}

		if (_lowerLeftThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(_startX, _animationDuration, _lowerLeftThumb, L"X", true));
					children.Append(CreateDoubleAnimation(_endY, _animationDuration, _lowerLeftThumb, L"Y", true));
				}
			}
			else
			{
				_lowerLeftThumb.get().X(_startX);
				_lowerLeftThumb.get().Y(_endY);
			}
		}

		if (_lowerRightThumb)
		{
			if (animate && storyboard)
			{
				if (children)
				{
					children.Append(CreateDoubleAnimation(_endX, _animationDuration, _lowerRightThumb, L"X", true));
					children.Append(CreateDoubleAnimation(_endY, _animationDuration, _lowerRightThumb, L"Y", true));
				}
			}
			else
			{
				_lowerRightThumb.get().X(_endX);
				_lowerRightThumb.get().Y(_endY);
			}
		}

		if (animate)
		{
			if (storyboard) storyboard.Begin();
		}
	}

	void ImageCropper::UpdateCropShape()
	{
		auto children = _maskAreaGeometryGroup.get().Children();
		children.Clear();
		_outerGeometry = winrt::RectangleGeometry();
		switch (CropShape())
		{
		case CropShape::Rectangular:
			_innerGeometry = winrt::RectangleGeometry();
			_overlayGeometry = winrt::RectangleGeometry();
			break;
		case CropShape::Circular:
			_innerGeometry = winrt::EllipseGeometry();
			_overlayGeometry = winrt::EllipseGeometry();
			break;
		}

		children.Append(_outerGeometry);
		children.Append(_innerGeometry);
		if (_overlayAreaPath)
		{
			_overlayAreaPath.get().Data(_overlayGeometry);
		}
	}

	void ImageCropper::UpdateMaskArea(bool animate)
	{
		if (_layoutGrid == nullptr || _maskAreaGeometryGroup.get().Children().Size() < 2)
		{
			return;
		}

		const auto layoutGridPadding = _layoutGrid.get().Padding();
		const auto layoutGridWidth = static_cast<float>(_layoutGrid.get().ActualWidth());
		const auto layoutGridHeight = static_cast<float>(_layoutGrid.get().ActualHeight());

		_outerGeometry.Rect(
			{ static_cast<float>(-layoutGridPadding.Left),
			  static_cast<float>(-layoutGridPadding.Top),
			  layoutGridWidth,
			  layoutGridHeight });

		switch (CropShape())
		{
		case CropShape::Rectangular:
		{
			auto updateRectangleGeometry = [&](winrt::RectangleGeometry rectangleGeometry)
			{
				auto to = ToRect(winrt::Point(_startX, _startY), winrt::Point(_endX, _endY));
				if (animate)
				{
					winrt::Storyboard storyboard;
					storyboard.Children().Append(CreateRectangleAnimation(to, _animationDuration, rectangleGeometry, true));
					storyboard.Begin();
				}
				else
				{
					rectangleGeometry.Rect(to);
				}
			};
			if (auto innerRectangleGeometry = _innerGeometry.get().try_as<winrt::RectangleGeometry>())
			{
				updateRectangleGeometry(innerRectangleGeometry);
			}
			if (auto overlayRectangleGeometry = _overlayGeometry.get().try_as<winrt::RectangleGeometry>())
			{
				updateRectangleGeometry(overlayRectangleGeometry);
			}

			break;
		}
		case CropShape::Circular:
		{
			auto updateEllipseGeometry = [&](winrt::EllipseGeometry ellipseGeometry)
			{
				winrt::Point center(((_endX - _startX) / 2) + _startX, ((_endY - _startY) / 2) + _startY);
				auto radiusX = (_endX - _startX) / 2;
				auto radiusY = (_endY - _startY) / 2;
				if (animate)
				{
					winrt::Storyboard storyboard;
					auto children = storyboard.Children();
					children.Append(CreatePointAnimation(center, _animationDuration, ellipseGeometry, L"Center", true));
					children.Append(CreateDoubleAnimation(radiusX, _animationDuration, ellipseGeometry, L"RadiusX", true));
					children.Append(CreateDoubleAnimation(radiusY, _animationDuration, ellipseGeometry, L"RadiusY", true));
					storyboard.Begin();
				}
				else
				{
					ellipseGeometry.Center(center);
					ellipseGeometry.RadiusX(radiusX);
					ellipseGeometry.RadiusY(radiusY);
				}
			};
			if (auto innerEllipseGeometry = _innerGeometry.get().try_as<winrt::EllipseGeometry>())
			{
				updateEllipseGeometry(innerEllipseGeometry);
			}
			if (auto overlayEllipseGeometry = _overlayGeometry.get().try_as<winrt::EllipseGeometry>())
			{
				updateEllipseGeometry(overlayEllipseGeometry);
			}

			break;
		}
		}

		winrt::RectangleGeometry geometry;
		geometry.Rect({ 0, 0, layoutGridWidth, layoutGridHeight });
		_layoutGrid.get().Clip(geometry);
	}

	bool ImageCropper::TryUpdateAspectRatio()
	{
		if (KeepAspectRatio() == false || _sourcePixelSize.Width == 0 || IsValidRect(_restrictedSelectRect) == false)
		{
			return false;
		}

		auto center = SelectionAreaCenter();
		auto restrictedMinLength = MinCroppedPixelLength * _imageTransform.get().ScaleX();
		auto maxSelectedLength = std::max<float>(_endX - _startX, _endY - _startY);
		auto viewRect = winrt::Rect(center.X - (maxSelectedLength / 2), center.Y - (maxSelectedLength / 2), maxSelectedLength, maxSelectedLength);

		auto uniformSelectedRect = GetUniformRect(viewRect, ActualAspectRatio());
		if (uniformSelectedRect.Width > _restrictedSelectRect.Width || uniformSelectedRect.Height > _restrictedSelectRect.Height)
		{
			uniformSelectedRect = GetUniformRect(_restrictedSelectRect, ActualAspectRatio());
		}

		// If selection area is smaller than allowed.
		if (uniformSelectedRect.Width < restrictedMinLength || uniformSelectedRect.Height < restrictedMinLength)
		{
			// Scale selection area to fit.
			auto scale = restrictedMinLength / std::min<float>(uniformSelectedRect.Width, uniformSelectedRect.Height);
			uniformSelectedRect.Width *= static_cast<float>(scale);
			uniformSelectedRect.Height *= static_cast<float>(scale);

			// If selection area is larger than allowed.
			if (uniformSelectedRect.Width > _restrictedSelectRect.Width || uniformSelectedRect.Height > _restrictedSelectRect.Height)
			{
				// Sentinal value. Equivelant to setting KeepAspectRatio to false. Causes AspectRatio to be recalculated.
				AspectRatio(-1);
				return false;
			}
		}

		// Fix positioning
		if (_restrictedSelectRect.X > uniformSelectedRect.X)
		{
			uniformSelectedRect.X += _restrictedSelectRect.X - uniformSelectedRect.X;
		}

		if (_restrictedSelectRect.Y > uniformSelectedRect.Y)
		{
			uniformSelectedRect.Y += _restrictedSelectRect.Y - uniformSelectedRect.Y;
		}

		// Fix size
		if ((_restrictedSelectRect.X + _restrictedSelectRect.Width) < (uniformSelectedRect.X + uniformSelectedRect.Width))
		{
			uniformSelectedRect.X += (_restrictedSelectRect.X + _restrictedSelectRect.Width) - (uniformSelectedRect.X + uniformSelectedRect.Width);
		}

		if ((_restrictedSelectRect.Y + _restrictedSelectRect.Height) < (uniformSelectedRect.Y + uniformSelectedRect.Height))
		{
			uniformSelectedRect.Y += (_restrictedSelectRect.Y + _restrictedSelectRect.Height) - (uniformSelectedRect.Y + uniformSelectedRect.Height);
		}

		// Apply transformation
		auto croppedRect = _inverseImageTransform.get().TransformBounds(uniformSelectedRect);
		croppedRect = winrt::RectHelper::Intersect(croppedRect, _restrictedCropRect);
		_currentCroppedRect = croppedRect;

		return true;
	}

	void ImageCropper::UpdateThumbsVisibility()
	{
		auto cornerThumbsVisibility = winrt::Visibility::Visible;
		auto otherThumbsVisibility = winrt::Visibility::Visible;
		switch (ThumbPlacement())
		{
		case ThumbPlacement::All:
			break;
		case ThumbPlacement::Corners:
			otherThumbsVisibility = winrt::Visibility::Collapsed;
			break;
		}

		switch (CropShape())
		{
		case CropShape::Rectangular:
			break;
		case CropShape::Circular:
			cornerThumbsVisibility = winrt::Visibility::Collapsed;
			otherThumbsVisibility = winrt::Visibility::Visible;
			break;
		}

		if (_sourcePixelSize.Width == 0)
		{
			cornerThumbsVisibility = otherThumbsVisibility = winrt::Visibility::Collapsed;
		}

		if (_topThumb)
		{
			_topThumb.get().Visibility(otherThumbsVisibility);
		}

		if (_bottomThumb)
		{
			_bottomThumb.get().Visibility(otherThumbsVisibility);
		}

		if (_leftThumb)
		{
			_leftThumb.get().Visibility(otherThumbsVisibility);
		}

		if (_rightThumb)
		{
			_rightThumb.get().Visibility(otherThumbsVisibility);
		}

		if (_upperLeftThumb)
		{
			_upperLeftThumb.get().Visibility(cornerThumbsVisibility);
		}

		if (_upperRightThumb)
		{
			_upperRightThumb.get().Visibility(cornerThumbsVisibility);
		}

		if (_lowerLeftThumb)
		{
			_lowerLeftThumb.get().Visibility(cornerThumbsVisibility);
		}

		if (_lowerRightThumb)
		{
			_lowerRightThumb.get().Visibility(cornerThumbsVisibility);
		}
	}

	winrt::Point ImageCropper::SelectionAreaCenter()
	{
		return winrt::Point(((_endX - _startX) / 2) + _startX, ((_endY - _startY) / 2) + _startY);
	}
}
