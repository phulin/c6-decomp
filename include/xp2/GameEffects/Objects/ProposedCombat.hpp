#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/IProposedCombatInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class ProposedCombat : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IProposedCombatInterface, public GameEffects::IPlotInterface {
public:
    // XP2 declaration 0x23ef200
    // XP2 declaration 0x23ef250
    virtual ~ProposedCombat();
    // XP2 declaration 0x23ef400
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
private:
    xp2::Type<"GameEffects::ProposedCombat"> m_ProposedCombat;  // 0x110
};

} // namespace xp2::GameEffects::Objects
