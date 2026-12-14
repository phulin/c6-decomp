#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICityInterface.hpp"
#include "xp2/GameEffects/IDistrictInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/ITeamInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class District : public GameEffects::Objects::ModifierObject, public GameEffects::IDistrictInterface, public GameEffects::ICityInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e9f80
    virtual ~District();
    // XP2 declaration 0x23ea030
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ea070
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23ea250
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23ea460
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_District;  // 0x128
    GameEffects::DistrictSubType m_SubType;  // 0x130
    int32_t m_SubValue;  // 0x134
};

} // namespace xp2::GameEffects::Objects
