#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticTrigger; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticTriggeredTransition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationLevel;
    ::String::Basic m_OpponentCivilizationLevel;
    ::String::Basic m_TransitionState;
    ::String::Basic m_TriggerType;
    const GameCore::Definition::CivilizationLevel * m_CivLevelReference;
    const GameCore::Definition::CivilizationLevel * m_OpponentCivLevelReference;
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;
    const GameCore::Definition::DiplomaticTrigger * m_TriggerReference;
public:
    // XP2 declaration 0x222d580
    DiplomaticTriggeredTransition() = default;
    // XP2 declaration 0x227aa30
    // XP2 declaration 0x227aa70
    DiplomaticTriggeredTransition(const GameCore::Definition::DiplomaticTriggeredTransition &);
    DiplomaticTriggeredTransition(GameCore::Definition::DiplomaticTriggeredTransition &&);
    GameCore::Definition::DiplomaticTriggeredTransition & operator=(const GameCore::Definition::DiplomaticTriggeredTransition &);
    GameCore::Definition::DiplomaticTriggeredTransition & operator=(GameCore::Definition::DiplomaticTriggeredTransition &&);
    // XP2 declaration 0x228cad0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222d610
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c0cf0
    void SetCollectionIndex(uint32 index);
    const char * GetCivilizationLevel() const;
    // XP2 declaration 0x21f3cf0
    void SetCivilizationLevel(const char * civilizationLevel);
    const char * GetOpponentCivilizationLevel() const;
    // XP2 declaration 0x21f3d10
    void SetOpponentCivilizationLevel(const char * opponentCivilizationLevel);
    // XP2 declaration 0x2096d20
    const char * GetTransitionState() const;
    // XP2 declaration 0x21f3d30
    void SetTransitionState(const char * transitionState);
    const char * GetTriggerType() const;
    // XP2 declaration 0x21f3d50
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2097210
    const GameCore::Definition::CivilizationLevel * GetCivLevelReference() const;
    // XP2 declaration 0x228caf0
    void SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference);
    // XP2 declaration 0x2097230
    const GameCore::Definition::CivilizationLevel * GetOpponentCivLevelReference() const;
    // XP2 declaration 0x228cb20
    void SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
    // XP2 declaration 0x2096d30
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228cb50
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x2096d40
    const GameCore::Definition::DiplomaticTrigger * GetTriggerReference() const;
    // XP2 declaration 0x228cbd0
    void SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference);
    // XP2 declaration 0x231b950
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f3d70
    static GameCore::Definition::DiplomaticTriggeredTransition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3e50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3e60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::DiplomaticTriggeredTransition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticTriggeredTransition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::DiplomaticState * DiplomaticTriggeredTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::DiplomaticTrigger * DiplomaticTriggeredTransition::GetTriggerReference() const { return m_TriggerReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetCivLevelReference() const { return m_CivLevelReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }
}

namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference) { m_CivLevelReference = civLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference) { m_TriggerReference = triggerReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f3e70
void ResolveReferences_DiplomaticTriggeredTransitionCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevelCollection & civilizationLevelDefinitions);
// XP2 declaration 0x21f3e80
void ResolveReferences_DiplomaticTriggeredTransitionOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevelCollection & civilizationLevelDefinitions);
// XP2 declaration 0x21f3e90
void ResolveReferences_DiplomaticTriggeredTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);
// XP2 declaration 0x21f3ea0
void ResolveReferences_DiplomaticTriggeredTransitionTriggerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggeredTransitionCollection & diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticTriggerCollection & diplomaticTriggerDefinitions);

} // namespace GameCore::Definition
