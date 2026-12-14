#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticStateAction : public IProperties {
public:
    std::optional<std::string> m_TransitionToState{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_Cost{};
    std::int32_t m_DiplomaticActionType{};
    std::int32_t m_StateType{};
    std::int32_t m_Worth{};
    bool m_AiAllowed{};
    const DiplomaticState* m_TransitionStateReference{};

    // Linux XP2 RVA 0x228c2b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222ce60
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bfee0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2096bd0
    [[nodiscard]] bool IsAiAllowed() const { return m_AiAllowed; }
    // Linux XP2 RVA 0x222ce70
    void SetIsAiAllowed(bool aiAllowed) { m_AiAllowed = aiAllowed; }
    // Linux XP2 RVA 0x208c4e0
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x222ce80
    void SetCost(std::int32_t cost) { m_Cost = cost; }
    // Linux XP2 RVA 0x222ce90
    void SetDiplomaticActionType(std::int32_t diplomaticActionType) { m_DiplomaticActionType = diplomaticActionType; }
    // Linux XP2 RVA 0x222cea0
    void SetStateType(std::int32_t stateType) { m_StateType = stateType; }
    // Linux XP2 RVA 0x222ceb0
    void SetIsTeamOnly(bool teamOnly) { m_TeamOnly = teamOnly; }
    // Linux XP2 RVA 0x208c500
    [[nodiscard]] std::int32_t GetWorth() const { return m_Worth; }
    // Linux XP2 RVA 0x222cec0
    void SetWorth(std::int32_t worth) { m_Worth = worth; }
    // Linux XP2 RVA 0x228c980
    void SetDiplomaticActionReference(const DiplomaticAction* diplomaticActionReference) { m_DiplomaticActionReference = diplomaticActionReference; }
    // Linux XP2 RVA 0x2096be0
    [[nodiscard]] const DiplomaticState* GetTransitionStateReference() const { return m_TransitionStateReference; }
    // Linux XP2 RVA 0x228c9b0
    void SetTransitionStateReference(const DiplomaticState* transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

    bool m_TeamOnly{};
    const DiplomaticAction* m_DiplomaticActionReference{};

    // Linux XP2 RVA 0x208c4d0
    [[nodiscard]] const DiplomaticAction* GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }
    // Linux XP2 RVA 0x2ab7040
    [[nodiscard]] bool IsTeamOnly() const { return m_TeamOnly; }

    void SetTransitionToState(const char * transitionToState);
    // XP2 declaration 0x222ce20
    static void Construct();
    // XP2 declaration 0x227a930
    // XP2 declaration 0x227a960
    void Destruct();
    // XP2 declaration 0x231b8f0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
