#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IBeliefInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IReligionInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Belief : public GameEffects::Objects::ModifierObject, public GameEffects::IBeliefInterface, public GameEffects::IReligionInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e86b0
    virtual ~Belief();
    // XP2 declaration 0x23e86f0
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23e8730
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23e88a0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23e8a40
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    GameEffects::BeliefReference m_Belief;  // 0x110
};

} // namespace xp2::GameEffects::Objects
