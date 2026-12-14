#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/ITeamInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Team : public GameEffects::Objects::ModifierObject, public GameEffects::IPlayerInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23ef800
    virtual ~Team();
    // XP2 declaration 0x23ef840
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ef880
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23efa00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23efaf0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
private:
    GameCore::TeamTypes m_Team;  // 0x110
};

} // namespace xp2::GameEffects::Objects
