#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IAllianceInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Alliance : public GameEffects::Objects::ModifierObject, public GameEffects::IAllianceInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e7f00
    virtual ~Alliance();
    // XP2 declaration 0x23e7f40
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23e7f80
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23e81a0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23e8320
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    GameEffects::AllianceReference m_Alliance;  // 0x108
};

} // namespace xp2::GameEffects::Objects
