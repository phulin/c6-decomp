#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/modifiers/events/objects/trade_route.hpp"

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

public:
    // XP2 declaration 0x23ee720
    void Destruct();
    // XP2 declaration 0x23ee760
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ee7a0
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23eea30
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23eec20
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace c6::modifiers::events
