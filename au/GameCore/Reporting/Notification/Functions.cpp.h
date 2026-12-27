#if AU < 2
#include "CoreComponent.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/VariantType.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Reporting/Notification/Instance.inl"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/TPlotCoord2.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/Reporting/Notification/Functions.inl"
#include "auto/GameCore/Reporting/Notification/Instance.inl"
#endif
