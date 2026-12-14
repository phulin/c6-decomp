#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICityInterface.hpp"
#include "xp2/GameEffects/IEmergencyInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Emergency : public GameEffects::Objects::ModifierObject, public GameEffects::IEmergencyInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::ICityInterface {
public:
    // XP2 declaration 0x23eac60
    virtual ~Emergency();
    // XP2 declaration 0x23eaca0
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23eace0
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23eafa0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23eb120
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    GameEffects::EmergencyReference m_Emergency;  // 0x118
};

} // namespace xp2::GameEffects::Objects
