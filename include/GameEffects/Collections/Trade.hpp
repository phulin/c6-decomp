#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Player/Trade.hpp"

namespace Simulation::Modifiers::Collections {

struct TradeRoster {
    DiplomaticRoster& groups;
    const GameCore::Trade::Manager& game;
    std::function<Object(const GameCore::Trade::Route&)> active{};
    std::function<Object(WorkerCityID, WorkerCityID)> by_city{}, potential{};
    Requirements::Signal<WorkerCityID, WorkerCityID> started{}, preview{}, ended{}, finalized{};
    Requirements::Signal<> cleared{};

    Object MakeObject(const GameCore::Trade::Route&) const;
    Object MakeTradeRouteObject(WorkerCityID, WorkerCityID) const;
    Object MakePotentialTradeRouteObject(WorkerCityID, WorkerCityID) const;
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

}

namespace GameEffects::Collections {

struct AllianceTradeRoutes final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit AllianceTradeRoutes(Simulation::Modifiers::Collections::TradeRoster&);
    AllianceTradeRoutes(const AllianceTradeRoutes&) = delete;
    AllianceTradeRoutes& operator=(const AllianceTradeRoutes&) = delete;
    ~AllianceTradeRoutes() override;
    static std::string_view GetTypeName();
    bool OnInitialize() override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
    void OnTradeRouteAdded(Simulation::WorkerCityID, Simulation::WorkerCityID);
    void OnTradeRouteRemoved(Simulation::WorkerCityID, Simulation::WorkerCityID);
    void OnPotentialTradeRouteAdded(Simulation::WorkerCityID, Simulation::WorkerCityID);
    void OnPotentialTradeRouteRemoved(Simulation::WorkerCityID, Simulation::WorkerCityID);
private:
    Simulation::Modifiers::Collections::TradeRoster& routes_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct EmergencyTradeRoutes final : SimpleCollection {
    explicit EmergencyTradeRoutes(Simulation::Modifiers::Collections::TradeRoster&);
    ~EmergencyTradeRoutes() override;
    static std::string_view GetTypeName();
    bool OnInitialize() override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
    void OnTradeRouteAdded(Simulation::WorkerCityID, Simulation::WorkerCityID);
    void OnTradeRouteRemoved(Simulation::WorkerCityID, Simulation::WorkerCityID);
    void OnPotentialTradeRouteAdded(Simulation::WorkerCityID, Simulation::WorkerCityID);
    void OnPotentialTradeRouteRemoved(Simulation::WorkerCityID, Simulation::WorkerCityID);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::TradeRoster& routes_;
    GameCore::Message::Handle m_OnTradeRouteAddedEventHandle;
    GameCore::Message::Handle m_OnTradeRouteRemovedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRouteAddedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRouteRemovedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRoutesClearedEventHandle;
};

} // namespace GameEffects::Collections
