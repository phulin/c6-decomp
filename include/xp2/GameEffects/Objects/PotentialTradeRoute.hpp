#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/ITradeRouteInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class PotentialTradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
public:
    // XP2 declaration 0x23ee720
    virtual ~PotentialTradeRoute();
    // XP2 declaration 0x23ee760
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ee7a0
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23eea30
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23eec20
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    xp2::Type<"GameCore::Player::CityID"> m_OriginCity;  // 0x110
    xp2::Type<"GameCore::Player::CityID"> m_DestinationCity;  // 0x118
};

} // namespace xp2::GameEffects::Objects
