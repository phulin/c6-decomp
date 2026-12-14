#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICityInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IGovernorInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/ITeamInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Governor : public GameEffects::Objects::ModifierObject, public GameEffects::IGovernorInterface, public GameEffects::ICityInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface {
public:
    // XP2 declaration 0x23ebc00
    virtual ~Governor();
    // XP2 declaration 0x23ebc40
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ebc80
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23ebeb0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_Governor;  // 0x128
    GameEffects::GovernorSubType m_SubType;  // 0x130
    int32_t m_SubValue;  // 0x134
};

} // namespace xp2::GameEffects::Objects
