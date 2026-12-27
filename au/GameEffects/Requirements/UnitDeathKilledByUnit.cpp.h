#if AU < 3
#include "GameEffects/IRequirementSet.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Message/SignalBase/CollectorInvocation.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "MSVC2012.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "GameEffects/ArgumentProcessor.inl"
#endif
#if AU < 3
#include "auto/GameEffects/ArgumentProcessor.inl"
#include "auto/GameEffects/IGameInterface.inl"
#include "auto/GameEffects/IModifierObject.inl"
#include "auto/GameEffects/IPlotInterface.inl"
#include "auto/GameEffects/IRandomInterface.inl"
#include "auto/GameEffects/IRequirement.inl"
#include "auto/GameEffects/IUnitDeathInterface.inl"
#include "auto/GameEffects/Objects/UnitDeath.inl"
#include "auto/GameEffects/TypeInfo.inl"
#include "auto/GameEffects/TypeInfoArgument.inl"
#endif
