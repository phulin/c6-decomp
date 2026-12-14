#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/IInstance.hpp"

namespace xp2::GameCore::Unit {

class CInstance : public GameCore::Unit::IInstance {
public:
    // XP2 declaration 0x2c12ad0
    // XP2 declaration 0x2c12b40
    virtual ~CInstance();
private:
    xp2::Type<"FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance>"> m_eAutomation;  // 0x268
    xp2::Type<"FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance>"> m_eActivity;  // 0x280
    xp2::Type<"FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance>"> m_eDomain;  // 0x298
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::CInstance>"> m_bEmbarked;  // 0x2b0
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::CInstance>"> m_bImmobile;  // 0x2c8
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::CInstance>"> m_bDelayedDeath;  // 0x2e0
};

} // namespace xp2::GameCore::Unit
