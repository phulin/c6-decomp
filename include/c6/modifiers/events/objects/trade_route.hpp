#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/trade/trade.hpp"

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

public:
    // XP2 declaration 0x23f0150
    void Destruct();
    // XP2 declaration 0x23f0190
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23f01d0
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23f0460
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23f0650
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace c6::modifiers::events
