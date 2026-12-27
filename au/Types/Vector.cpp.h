#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#endif
#if AU < 2
#include "GameCore/AI/EspionageCityAnalysis.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/AI/CityReligionAnalysis.inl"
#include "auto/GameCore/AI/EspionageCityAnalysis.inl"
#include "auto/GameCore/AI/Trade/CityTradeConnection.inl"
#include "auto/GameCore/AI/UnitEfficiencyInfo.inl"
#include "auto/GameCore/Cache/Unit/MovementNode.inl"
#include "auto/GameCore/Map/Region/ContinentMarking.inl"
#include "auto/GameCore/Pathfinder/ResultNode.inl"
#include "auto/GameCore/Player/CityID.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#endif
