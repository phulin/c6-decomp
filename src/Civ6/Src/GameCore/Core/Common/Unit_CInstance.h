#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Player { class Units; }
namespace GameCore::Unit::Operations { class Manager; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

namespace GameCore::Unit {

class CInstance : public GameCore::Unit::IInstance {
    friend class GameCore::Cache::Unit::Instance;
    friend class GameCore::Unit::Operations::Manager;
    friend class GameCore::Player::Units;
protected:
    FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance> m_eAutomation;
    FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance> m_eActivity;
    FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance> m_eDomain;
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bEmbarked;
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bImmobile;
    FAutoVariable<bool, GameCore::Unit::CInstance> m_bDelayedDeath;
public:
    // XP2 declaration 0x2c128b0
    CInstance();
    // XP2 declaration 0x2c12ad0
    // XP2 declaration 0x2c12b40
    virtual ~CInstance();
    // XP2 declaration 0x1fe4f10
    GameCore::DomainTypes GetDomain() const;
    // XP2 declaration 0x2c12ca0
    bool IsEmbarked() const;
    // XP2 declaration 0x2c12c50
    bool IsImmobile() const;
    // XP2 declaration 0x265b300
    GameCore::UnitActivityTypes GetActivityType() const;
    // XP2 declaration 0x2c2c4b0
    GameCore::UnitAutomateTypes GetAutomateType() const;
    // XP2 declaration 0x294aee0
    bool IsAutomated() const;
    // XP2 declaration 0x2c12cc0
    bool IsWaiting() const;
    // XP2 declaration 0x2004610
    bool IsDelayedDeath() const;
    // XP2 declaration 0x2c12c70
    GameCore::FormationClassTypes GetFormationClass() const;
    virtual const char * GetName() const = 0;
protected:
    // XP2 declaration 0x2c12b50
    virtual bool Initialize(GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x2c12bc0
    virtual void InitializeDomain();
    // XP2 declaration 0x2c12d00
    virtual void InitializePostLoad();
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
inline GameCore::DomainTypes GameCore::Unit::CInstance::GetDomain() const { return m_eDomain.get(); }
inline GameCore::UnitActivityTypes GameCore::Unit::CInstance::GetActivityType() const { return m_eActivity.get(); }
inline GameCore::UnitAutomateTypes GameCore::Unit::CInstance::GetAutomateType() const { return m_eAutomation.get(); }
inline bool GameCore::Unit::CInstance::IsDelayedDeath() const { return m_bDelayedDeath.get(); }
namespace GameCore::Unit {
inline bool CInstance::IsAutomated() const {
    return m_eAutomation != UnitAutomateTypes::NO_AUTOMATE;
}
}
