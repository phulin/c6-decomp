#if AU < 2
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/SharedParameters/Instance.inl"
#include "GameCore/SharedParameters/Modifiers.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Unit/Operations/BaseHandler.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "GameEffects/ArgumentProcessor.inl"
#endif
#if AU < 3
#include "auto/GameCore/SharedParameters/Location0.inl"
#include "auto/GameCore/Unit/Operations/BaseHandler.inl"
#include "auto/GameEffects/ArgumentProcessor.inl"
#include "auto/GameEffects/Effects/BaseEffect.inl"
#include "auto/GameEffects/Effects/UnitEffect.inl"
#include "auto/GameEffects/IUnitInterface.inl"
#include "auto/GameEffects/TypeInfo.inl"
#include "auto/GameEffects/TypeInfoArgument.inl"
#endif
