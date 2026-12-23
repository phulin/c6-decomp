#include "FixedPointT.inl"
#include "ASL/StdLib/Lower_bound.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "Types/Vector.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"

#include <algorithm>
#include <functional>

namespace GameCore { extern int NUM_YIELD_TYPES; }
namespace ASL::StdLib::Lower_bound {
template<class Iterator, class Value>
Iterator lower_bound(Iterator first, Iterator last, const Value& value);
}

namespace GameCore::YieldMonitor {

// Linux XP2 RVA 0x2c66bc0
Instance::Instance() = default;

// Linux XP2 RVA 0x2c66bd0
Instance::~Instance() = default;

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
    const std::size_t plotCountSize = static_cast<unsigned int>(plotCount);
    for (std::size_t plotIndex = 0; plotIndex != plotCountSize; ++plotIndex) {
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

// Linux XP2 RVA 0x2c663d0
void Instance::Uninitialize() {
    m_PlotYields.clear();
    m_PlotYields.shrink_to_fit();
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
                GameCore::Reporting::Event::Type(0x1f943311), plot->GetLocation());
            anyPlotChanged = true;
        }
    }
    if (anyPlotChanged) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x8fef0d8e));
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
        TradeYieldsKey key(rRoute.GetOriginCity(), rRoute.GetDestinationCity());
        auto position = ASL::StdLib::Lower_bound::lower_bound(
            m_TradeYields.begin(), m_TradeYields.end(), key);
        if (position == m_TradeYields.end()) return;

        if (NUM_YIELD_TYPES > 0) {
            auto& originYields = position->m_axOriginYields;
            auto& destinationYields = position->m_axDestinationYields;
            bool changed = false;
            for (int yieldIndex = 0; yieldIndex < NUM_YIELD_TYPES; ++yieldIndex) {
                const auto originYield = rRoute.GetOriginYieldAmount(
                    static_cast<GameCore::YieldTypes>(yieldIndex));
                if (originYield != originYields[yieldIndex]) {
                    originYields[yieldIndex] = originYield;
                    changed = true;
                }
                const auto destinationYield = rRoute.GetDestinationYieldAmount(
                    static_cast<GameCore::YieldTypes>(yieldIndex));
                if (destinationYield != destinationYields[yieldIndex]) {
                    destinationYields[yieldIndex] = destinationYield;
                    changed = true;
                }
            }
            if (changed) {
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x14deda5a),
                    rRoute.GetOriginCity(), rRoute.GetDestinationCity());
            }
        }
    };
    GameCore::Trade::Manager::Get().IterateRoutes(visitRoute);
}

// Linux XP2 RVA 0x2c671b0
Instance::TradeYieldsKey::TradeYieldsKey() = default;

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
