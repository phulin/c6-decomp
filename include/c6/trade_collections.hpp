#pragma once

#include "c6/diplomatic_collections.hpp"
#include "c6/trade.hpp"

namespace c6::modifiers::collections {

struct TradeRoster {
    DiplomaticRoster& groups;
    const trade::Manager& game;
    std::function<Object(const trade::Route&)> active{};
    std::function<Object(WorkerCityID, WorkerCityID)> by_city{}, potential{};
    requirements::Signal<WorkerCityID, WorkerCityID> started{}, preview{}, ended{}, finalized{};
    requirements::Signal<> cleared{};

    Object MakeObject(const trade::Route&) const;
    Object MakeTradeRouteObject(WorkerCityID, WorkerCityID) const;
    Object MakePotentialTradeRouteObject(WorkerCityID, WorkerCityID) const;
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

struct AllianceTradeRoutes final : DiplomaticCollection {
    explicit AllianceTradeRoutes(TradeRoster& roster) : DiplomaticCollection(roster.groups), routes_(roster) {}
    static std::string_view GetTypeName();
    bool OnInitialize() override;
    bool GetItems(Objects&) override;
    void OnTradeRouteAdded(WorkerCityID, WorkerCityID);
    void OnTradeRouteRemoved(WorkerCityID, WorkerCityID);
    void OnPotentialTradeRouteAdded(WorkerCityID, WorkerCityID);
    void OnPotentialTradeRouteRemoved(WorkerCityID, WorkerCityID);
private:
    TradeRoster& routes_;

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceTradeRoutes
public:
    // XP2 declaration 0x25642e0
    AllianceTradeRoutes();
    // XP2 declaration 0x239a210
    // XP2 declaration 0x239a300
    virtual ~AllianceTradeRoutes();  // virtual slot 0
    // XP2 declaration 0x239a330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EmergencyTradeRoutes final : DiplomaticCollection {
    explicit EmergencyTradeRoutes(TradeRoster& roster) : DiplomaticCollection(roster.groups), routes_(roster) {}
    static std::string_view GetTypeName();
    bool OnInitialize() override;
    bool GetItems(Objects&) override;
    void OnTradeRouteAdded(WorkerCityID, WorkerCityID);
    void OnTradeRouteRemoved(WorkerCityID, WorkerCityID);
    void OnPotentialTradeRouteAdded(WorkerCityID, WorkerCityID);
    void OnPotentialTradeRouteRemoved(WorkerCityID, WorkerCityID);
private:
    TradeRoster& routes_;

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyTradeRoutes
public:
    // XP2 declaration 0x2569e60
    EmergencyTradeRoutes();
    // XP2 declaration 0x239cf90
    // XP2 declaration 0x239d080
    virtual ~EmergencyTradeRoutes();  // virtual slot 0
    // XP2 declaration 0x239d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers::collections
