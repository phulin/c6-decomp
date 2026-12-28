#if AU < 3
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#endif
#if AU < 2
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Game/Economic/Manager.inl"
#include "auto/GameCore/Game/Economic/PlayerCorporation.inl"
#include "auto/GameCore/Game/Economic/PlayerIndustry.inl"
#include "auto/GameCore/Game/Economic/ResourceMonopolySummary.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Lua/IGameEconomicManager.inl"
#endif
