#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTriggeredTransition : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] const CivilizationLevel* GetCivLevelReference() const;
    void SetCivLevelReference(const CivilizationLevel* civLevelReference);
    [[nodiscard]] const CivilizationLevel* GetOpponentCivLevelReference() const;
    void SetOpponentCivLevelReference(const CivilizationLevel* opponentCivLevelReference);
    [[nodiscard]] const DiplomaticState* GetTransitionStateReference() const;
    void SetTransitionStateReference(const DiplomaticState* transitionStateReference);
    [[nodiscard]] const DiplomaticTrigger* GetTriggerReference() const;
    void SetTriggerReference(const DiplomaticTrigger* triggerReference);

    const char * GetTransitionState() const;
    void SetCivilizationLevel(const char * civilizationLevel);
    void SetOpponentCivilizationLevel(const char * opponentCivilizationLevel);
    void SetTransitionState(const char * transitionState);
    void SetTriggerType(const char * triggerType);
    DiplomaticTriggeredTransition();
    virtual ~DiplomaticTriggeredTransition();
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
