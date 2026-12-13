#pragma once

#include "c6/effect_owners.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/game_effects_objects_trade_route.hpp"

namespace c6::modifiers::events {

struct PotentialTradeRouteObject final : ModifierObject, TradeRouteInterface, GameInterface, PlayerInterface {
    PotentialTradeRouteObject(Objects& objects, trade::Manager& routes,
                     trade::CityID origin, trade::CityID destination);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    Game* EditGame() override;
    const Game* GetGame() const override;
    trade::Route* EditRoute() override;
    const trade::Route* GetRoute() const override;
    trade::CityID GetOriginCity() const override;
    trade::CityID GetDestinationCity() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
private:
    Objects& objects;
    trade::Manager& routes;
    trade::CityID origin, destination;
};

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::PotentialTradeRoute
namespace GameEffects::Objects {
class PotentialTradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
public:
    // XP2 declaration 0x23ee720
    virtual ~PotentialTradeRoute();  // virtual slot 0
    // XP2 declaration 0x23eea30
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ee760
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ee7a0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23eec20
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
private:
    GameCore::Player::CityID m_OriginCity;  // offset 0x110
    GameCore::Player::CityID m_DestinationCity;  // offset 0x118
};
}
#endif // XP2 scaffold
