#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"

#include <string>

namespace GameEffects::Objects {

struct PotentialTradeRoute final : ModifierObject, Simulation::Modifiers::Events::TradeRouteInterface, Simulation::Modifiers::Events::GameInterface, Simulation::Modifiers::Events::PlayerInterface {
    PotentialTradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes,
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
    // XP2 declaration 0x23ee720
    void Destruct();
    // XP2 declaration 0x23ee760
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23ee7a0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x23eea30
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23eec20
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace GameEffects::Objects
