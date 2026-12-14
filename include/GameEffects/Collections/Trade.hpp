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

struct EmergencyTradeRoutes final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit EmergencyTradeRoutes(Simulation::Modifiers::Collections::TradeRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster.groups), routes_(roster) {}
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
    // XP2 declaration 0x239cf90
    // XP2 declaration 0x239d080
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2569e60
    static void Construct();
};

} // namespace GameEffects::Collections
