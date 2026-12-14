#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggeredTransition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2096d20
    const char * GetTransitionState() const;
    // XP2 declaration 0x2096d30
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x2096d40
    const GameCore::Definition::DiplomaticTrigger * GetTriggerReference() const;
    // XP2 declaration 0x2097210
    const GameCore::Definition::CivilizationLevel * GetCivLevelReference() const;
    // XP2 declaration 0x2097230
    const GameCore::Definition::CivilizationLevel * GetOpponentCivLevelReference() const;
    // XP2 declaration 0x21f3cf0
    void SetCivilizationLevel(const char * civilizationLevel);
    // XP2 declaration 0x21f3d10
    void SetOpponentCivilizationLevel(const char * opponentCivilizationLevel);
    // XP2 declaration 0x21f3d30
    void SetTransitionState(const char * transitionState);
    // XP2 declaration 0x21f3d50
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x222d580
    DiplomaticTriggeredTransition();
    // XP2 declaration 0x222d610
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227aa30
    // XP2 declaration 0x227aa70
    virtual ~DiplomaticTriggeredTransition();
    // XP2 declaration 0x228cad0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228caf0
    void SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference);
    // XP2 declaration 0x228cb20
    void SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
    // XP2 declaration 0x228cb50
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x228cbd0
    void SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference);
    // XP2 declaration 0x22c0cf0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationLevel;  // 0x18
    String::Basic m_OpponentCivilizationLevel;  // 0x20
    String::Basic m_TransitionState;  // 0x28
    String::Basic m_TriggerType;  // 0x30
    const GameCore::Definition::CivilizationLevel * m_CivLevelReference;  // 0x38
    const GameCore::Definition::CivilizationLevel * m_OpponentCivLevelReference;  // 0x40
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;  // 0x48
    const GameCore::Definition::DiplomaticTrigger * m_TriggerReference;  // 0x50
};

} // namespace xp2::GameCore::Definition
