#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Player/Trade.hpp"

#include <string>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f0150
struct TradeRoute final : ModifierObject, ITradeRouteInterface, IGameInterface, IPlayerInterface,
        Simulation::Modifiers::Events::GameContext {
    TradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes, const GameCore::Trade::Route& route);
    TradeRoute(Simulation::Modifiers::Events::Objects& objects, GameCore::Trade::Manager& routes,
                     Simulation::Trade::CityID origin, Simulation::Trade::CityID destination);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameCore::Trade::Route* EditRoute() override;
    const GameCore::Trade::Route* GetRoute() const override;
    const GameCore::Player::CityID GetOriginCity() const override;
    const GameCore::Player::CityID GetDestinationCity() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
private:
    Simulation::Modifiers::Events::Objects& objects;
    GameCore::Trade::Manager& routes;
    Simulation::Trade::CityID origin, destination;

public:
    // XP2 declaration 0x23f0190
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23f01d0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23f0460
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23f0650
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

} // namespace GameEffects::Objects
