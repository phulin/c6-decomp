#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.inl"

#include <algorithm>
#include <functional>

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::YieldMonitor {

// Linux XP2 RVA 0x2c67050
Instance::TradeYieldsKey::TradeYieldsKey(
    GameCore::Player::CityID kOrigin, GameCore::Player::CityID kDestination)
    : m_Origin(kOrigin), m_Destination(kDestination) {}

// Linux XP2 RVA 0x2c660d0
void Instance::Initialize() {
    InitializePlotYields();
    InitializeTradeYields();
    RegisterEvents();
}

// Linux XP2 RVA 0x2c660f0
void Instance::InitializePlotYields() {
    const auto& map = GameCore::Map::GetInstance();
    const int plotCount = map.GetPlotCount();
    const auto observer = GameCore::Context::Globals::GetLocalObserver();
    m_PlotYields.resize(plotCount);
    if (plotCount <= 0) return;

    const auto* yieldCount = &NUM_YIELD_TYPES;
    for (int plotIndex = 0; plotIndex != static_cast<unsigned int>(plotCount); ++plotIndex) {
        auto& yields = m_PlotYields[plotIndex];
        const auto* plot = map.GetPlot(static_cast<int>(plotIndex));
        yields.Reset(0);
        for (int yieldIndex = 0; yieldIndex < *yieldCount; ++yieldIndex) {
            yields[yieldIndex] = plot->GetYield(
                static_cast<GameCore::YieldTypes>(yieldIndex), observer, false);
        }
    }
}

// Linux XP2 RVA 0x2c661f0
void Instance::InitializeTradeYields() {
    m_TradeYields.clear();
    GameCore::Trade::Manager::Get().IterateRoutes(
        std::bind(&Instance::OnTradeRouteAdded, this, std::placeholders::_1));
}

// Linux XP2 RVA 0x2c662b0
void Instance::RegisterEvents() {
    // Linux XP2 RVA 0x2c66950
    const auto ignoreCacheEvent = [](const GameCore::Events::CacheEventData &) {};
    GameCore::Cache::Dispatcher::Register(
        0x9ea4c222,
        GameCore::Cache::Dispatcher::SendEventHandler(this, &Instance::OnMessagesProcessed),
        GameCore::Cache::Dispatcher::CacheEventHandler(ignoreCacheEvent));
    GameCore::Cache::Dispatcher::Register(
        0x5d706996,
        GameCore::Cache::Dispatcher::SendEventHandler(this, &Instance::OnTradeRouteActivityChanged),
        GameCore::Cache::Dispatcher::CacheEventHandler(ignoreCacheEvent));
    GameCore::Cache::Dispatcher::Register(
        0x2b5a0873,
        GameCore::Cache::Dispatcher::SendEventHandler(this, &Instance::OnTunerRequestUpdate),
        GameCore::Cache::Dispatcher::CacheEventHandler(ignoreCacheEvent));
    GameCore::Cache::Dispatcher::Register(
        0xe869c8ff,
        GameCore::Cache::Dispatcher::SendEventHandler(this, &Instance::OnRandomEventOccurred),
        GameCore::Cache::Dispatcher::CacheEventHandler(ignoreCacheEvent));
}

// Linux XP2 RVA 0x2c66430
void Instance::OnMessagesProcessed(
    uint, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *) {
    if (GameCore::Player::Processor::GetActiveHumanPlayerCount() == 0) return;
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c66450
void Instance::OnTradeRouteActivityChanged(
    uint, const GameCore::Events::EventData1 * pEventData, const ::Data::TypedVariantMap *) {
    TradeYieldsKey key(pEventData->kCity1, pEventData->kCity2);
    auto position = ASL::StdLib::Lower_bound::lower_bound(
        m_TradeYields.begin(), m_TradeYields.end(), key);
    if (position == m_TradeYields.end() || *position != key) {
        const auto* route = GameCore::Trade::Manager::Get().GetRoute(
            pEventData->kCity1, pEventData->kCity2);
        if (route != nullptr) OnTradeRouteAdded(*route);
    } else {
        m_TradeYields.erase(position);
    }
}

// Linux XP2 RVA 0x2c665a0
void Instance::OnTunerRequestUpdate(
    uint, const GameCore::Events::EventData1 * pEventData, const ::Data::TypedVariantMap *) {
    if (pEventData->hSubType != 0 && pEventData->hSubType != 0xd9a34c75) return;
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c665d0
void Instance::OnRandomEventOccurred(
    uint, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *) {
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c665f0
void Instance::CheckForPlotYieldChanges() {
    const auto& map = GameCore::Map::GetInstance();
    const int plotCount = map.GetPlotCount();
    const auto observer = GameCore::Context::Globals::GetLocalObserver();
    bool anyPlotChanged = false;
    for (int plotIndex = 0; plotIndex < plotCount; ++plotIndex) {
        auto& yields = m_PlotYields[plotIndex];
        const auto* plot = map.GetPlot(plotIndex);
        bool plotChanged = false;
        for (int yieldIndex = 0; yieldIndex < NUM_YIELD_TYPES; ++yieldIndex) {
            const int yield = plot->GetYield(
                static_cast<GameCore::YieldTypes>(yieldIndex), observer, false);
            if (yield != yields[yieldIndex]) {
                yields[yieldIndex] = yield;
                plotChanged = true;
            }
        }
        if (plotChanged) {
            GameCore::Reporting::Event::Send(
                0x1f943311, plot->GetLocation());
            anyPlotChanged = true;
        }
    }
    if (anyPlotChanged) {
        GameCore::Reporting::Event::Send(
            0x8fef0d8e);
    }
}

// Linux XP2 RVA 0x2c66740
void Instance::OnTradeRouteAdded(const GameCore::Trade::Route & rRoute) {
    TradeYields tradeYields;
    tradeYields.m_Origin = rRoute.GetOriginCity();
    tradeYields.m_Destination = rRoute.GetDestinationCity();
    tradeYields.m_axDestinationYields.Reset(GameCore::FixedPoint(0));
    tradeYields.m_axOriginYields.Reset(GameCore::FixedPoint(0));
    for (int yieldIndex = 0; yieldIndex < NUM_YIELD_TYPES; ++yieldIndex) {
        tradeYields.m_axOriginYields[yieldIndex] =
            rRoute.GetOriginYieldAmount(static_cast<GameCore::YieldTypes>(yieldIndex));
        tradeYields.m_axDestinationYields[yieldIndex] =
            rRoute.GetDestinationYieldAmount(static_cast<GameCore::YieldTypes>(yieldIndex));
    }
    const auto position = std::upper_bound(
        m_TradeYields.begin(), m_TradeYields.end(), tradeYields);
    m_TradeYields.insert(position, tradeYields);
}

// Linux XP2 RVA 0x2c668b0
void Instance::CheckForTradeYieldChanges() {
    // Linux XP2 RVA 0x2c66a30
    const auto visitRoute = [this](const GameCore::Trade::Route & rRoute) {
        auto itr = ASL::StdLib::Lower_bound::lower_bound(
            m_TradeYields.begin(), m_TradeYields.end(),
            TradeYieldsKey(rRoute.GetOriginCity(), rRoute.GetDestinationCity()));
        if (itr == m_TradeYields.end()) return;

        TradeYields & rYields = *itr;
        int i = 0;
        bool bYieldChanged = false;
        for (; i < NUM_YIELD_TYPES; ++i) {
            const GameCore::YieldTypes eYieldType = static_cast<GameCore::YieldTypes>(i);
            const GameCore::FixedPoint xOriginYield = rRoute.GetOriginYieldAmount(eYieldType);
            if (rYields.m_axOriginYields[i] != xOriginYield) {
                rYields.m_axOriginYields[i] = xOriginYield;
                bYieldChanged = true;
            }
            const GameCore::FixedPoint xDestinationYield =
                rRoute.GetDestinationYieldAmount(eYieldType);
            if (rYields.m_axDestinationYields[i] != xDestinationYield) {
                rYields.m_axDestinationYields[i] = xDestinationYield;
                bYieldChanged = true;
            }
        }
        if (bYieldChanged) {
            GameCore::Reporting::Event::Send(
                0x14deda5a,
                rRoute.GetOriginCity(), rRoute.GetDestinationCity());
        }
    };
    GameCore::Trade::Manager::Get().IterateRoutes(visitRoute);
}

// Linux XP2 RVA 0x2c67090
const bool Instance::TradeYieldsKey::operator!=(const GameCore::YieldMonitor::Instance::TradeYieldsKey& rhs) const {
    return m_Origin != rhs.m_Origin || m_Destination != rhs.m_Destination;
}

// Linux XP2 RVA 0x2c67660
const bool Instance::TradeYieldsKey::operator<(const GameCore::YieldMonitor::Instance::TradeYieldsKey& rhs) const {
    if (m_Origin.GetBits() == rhs.m_Origin.GetBits())
        return m_Destination.GetBits() < rhs.m_Destination.GetBits();
    return m_Origin.GetBits() < rhs.m_Origin.GetBits();
}

} // namespace GameCore::YieldMonitor

namespace GameCore::YieldMonitor {

void Instance::Uninitialize() {
    m_PlotYields.clear();
    m_PlotYields.shrink_to_fit();
}

} // namespace GameCore::YieldMonitor

#include "Reconstruction/inc/GameCore/YieldMonitor/Functions.hpp"

namespace GameCore::YieldMonitor {

Instance g_GlobalInstance;

// Linux XP2 RVA 0x2c66930
const Instance& GetInstance() {
    return g_GlobalInstance;
}

// Linux XP2 RVA 0x2c66940
Instance& EditInstance() {
    return g_GlobalInstance;
}

} // namespace GameCore::YieldMonitor
