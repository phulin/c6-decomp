#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Player/Trade.hpp"

#include <string>

namespace Simulation::Modifiers::Events {

struct TradeRouteInterface : ObjectInterface {
    virtual GameCore::Trade::Route* EditRoute() = 0;
    virtual const GameCore::Trade::Route* GetRoute() const = 0;
    virtual Trade::CityID GetOriginCity() const = 0;
    virtual Trade::CityID GetDestinationCity() const = 0;
};

}

namespace GameEffects::Objects {

struct TradeRoute final : ModifierObject, Simulation::Modifiers::Events::TradeRouteInterface, Simulation::Modifiers::Events::GameInterface, Simulation::Modifiers::Events::PlayerInterface {
    TradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes, const GameCore::Trade::Route& route);
    TradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes,
                     Simulation::Trade::CityID origin, Simulation::Trade::CityID destination);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report);
    Simulation::Modifiers::Events::Game* EditGame() override;
    const Simulation::Modifiers::Events::Game* GetGame() const override;
    GameCore::Trade::Route* EditRoute() override;
    const GameCore::Trade::Route* GetRoute() const override;
    Simulation::Trade::CityID GetOriginCity() const override;
    Simulation::Trade::CityID GetDestinationCity() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
private:
    Simulation::Modifiers::Events::Objects& objects;
    GameCore::Trade::Manager& routes;
    Simulation::Trade::CityID origin, destination;

public:
    // XP2 declaration 0x23f0150
    void Destruct();
    // XP2 declaration 0x23f0190
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23f01d0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x23f0460
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23f0650
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace GameEffects::Objects
