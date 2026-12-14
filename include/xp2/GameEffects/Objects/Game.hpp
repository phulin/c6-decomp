#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Game : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23eb660
    virtual ~Game();
    // XP2 declaration 0x23eb6c0
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23eb700
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23eb7d0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23eb810
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    GameEffects::GameSubType m_SubType;  // 0x100
    int32_t m_SubValue;  // 0x104
};

} // namespace xp2::GameEffects::Objects
