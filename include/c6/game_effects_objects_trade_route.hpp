#pragma once

#include "c6/effect_owners.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/trade.hpp"

namespace c6::modifiers::events {

struct TradeRouteInterface : ObjectInterface {
    virtual trade::Route* EditRoute() = 0;
    virtual const trade::Route* GetRoute() const = 0;
    virtual trade::CityID GetOriginCity() const = 0;
    virtual trade::CityID GetDestinationCity() const = 0;
};

struct TradeRouteObject final : ModifierObject, TradeRouteInterface, GameInterface, PlayerInterface {
    TradeRouteObject(Objects& objects, trade::Manager& routes, const trade::Route& route);
    TradeRouteObject(Objects& objects, trade::Manager& routes,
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
// GameEffects::Objects::TradeRoute
namespace GameEffects::Objects {
class TradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
public:
    // XP2 declaration 0x23f0150
    virtual ~TradeRoute();  // virtual slot 0
    // XP2 declaration 0x23f0460
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23f0190
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23f01d0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23f0650
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
private:
    GameCore::Player::CityID m_OriginCity;  // offset 0x110
    GameCore::Player::CityID m_DestinationCity;  // offset 0x118
};
}
#endif // XP2 scaffold
