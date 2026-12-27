#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticTrigger; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~DiplomaticTriggeredTransition();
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
