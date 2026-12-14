#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Congress : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e9a00
    virtual ~Congress();
    // XP2 declaration 0x23e9a40
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23e9a80
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23e9b50
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23e9ca0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace xp2::GameEffects::Objects
