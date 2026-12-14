#pragma once

#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"
#include "GameCore/Unit/IInstance.hpp"

namespace GameCore::Unit {

class CInstance : public GameCore::Unit::IInstance {
public:
    // XP2 declaration 0x2c12ad0
    // XP2 declaration 0x2c12b40
    virtual ~CInstance();
private:
    ::c6::FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance> m_eAutomation;  // 0x268
    ::c6::FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance> m_eActivity;  // 0x280
    ::c6::FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance> m_eDomain;  // 0x298
    ::c6::FAutoVariable<bool, GameCore::Unit::CInstance> m_bEmbarked;  // 0x2b0
    ::c6::FAutoVariable<bool, GameCore::Unit::CInstance> m_bImmobile;  // 0x2c8
    ::c6::FAutoVariable<bool, GameCore::Unit::CInstance> m_bDelayedDeath;  // 0x2e0
};

} // namespace GameCore::Unit
