#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICityInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/ITeamInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class City : public GameEffects::Objects::ModifierObject, public GameEffects::ICityInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e8ea0
    virtual ~City();
    // XP2 declaration 0x23e8f50
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23e8f90
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23e9140
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23e9310
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_City;  // 0x120
    GameEffects::CitySubType m_SubType;  // 0x128
    int32_t m_SubValue;  // 0x12c
};

} // namespace xp2::GameEffects::Objects
