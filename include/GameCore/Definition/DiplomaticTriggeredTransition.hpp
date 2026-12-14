#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTriggeredTransition : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228cad0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222d610
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c0cf0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2097210
    [[nodiscard]] const CivilizationLevel* GetCivLevelReference() const { return m_CivLevelReference; }
    // Linux XP2 RVA 0x228caf0
    void SetCivLevelReference(const CivilizationLevel* civLevelReference) { m_CivLevelReference = civLevelReference; }
    // Linux XP2 RVA 0x2097230
    [[nodiscard]] const CivilizationLevel* GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }
    // Linux XP2 RVA 0x228cb20
    void SetOpponentCivLevelReference(const CivilizationLevel* opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }
    // Linux XP2 RVA 0x2096d30
    [[nodiscard]] const DiplomaticState* GetTransitionStateReference() const { return m_TransitionStateReference; }
    // Linux XP2 RVA 0x228cb50
    void SetTransitionStateReference(const DiplomaticState* transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
    // Linux XP2 RVA 0x2096d40
    [[nodiscard]] const DiplomaticTrigger* GetTriggerReference() const { return m_TriggerReference; }
    // Linux XP2 RVA 0x228cbd0
    void SetTriggerReference(const DiplomaticTrigger* triggerReference) { m_TriggerReference = triggerReference; }

    // XP2 declaration 0x2096d20
    const char * GetTransitionState() const;
    // XP2 declaration 0x21f3cf0
    void SetCivilizationLevel(const char * civilizationLevel);
    // XP2 declaration 0x21f3d10
    void SetOpponentCivilizationLevel(const char * opponentCivilizationLevel);
    // XP2 declaration 0x21f3d30
    void SetTransitionState(const char * transitionState);
    // XP2 declaration 0x21f3d50
    void SetTriggerType(const char * triggerType);
    DiplomaticTriggeredTransition();
    virtual ~DiplomaticTriggeredTransition();
    // XP2 declaration 0x231b950
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_CivilizationLevel;  // 0x18
    std::string m_OpponentCivilizationLevel;  // 0x20
    std::string m_TransitionState;  // 0x28
    std::string m_TriggerType;  // 0x30
    const CivilizationLevel* m_CivLevelReference;  // 0x38
    const CivilizationLevel* m_OpponentCivLevelReference;  // 0x40
    const DiplomaticState* m_TransitionStateReference;  // 0x48
    const DiplomaticTrigger* m_TriggerReference;  // 0x50
};

} // namespace GameCore::Definition
