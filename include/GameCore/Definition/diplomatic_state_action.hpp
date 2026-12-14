#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticStateAction : public IProperties {
public:
    bool m_TeamOnly{};
    const DiplomaticAction* m_DiplomaticActionReference{};

    // Linux XP2 RVA 0x208c4d0
    [[nodiscard]] const DiplomaticAction* GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }
    // Linux XP2 RVA 0x2ab7040
    [[nodiscard]] bool IsTeamOnly() const { return m_TeamOnly; }

public:
    // XP2 declaration 0x208c4e0
    int32_t GetCost() const;
    // XP2 declaration 0x208c500
    int32_t GetWorth() const;
    // XP2 declaration 0x2096bd0
    bool IsAiAllowed() const;
    // XP2 declaration 0x2096be0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x21f35c0
    void SetTransitionToState(const char * transitionToState);
    // XP2 declaration 0x222ce20
    static void Construct();
    // XP2 declaration 0x222ce60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222ce70
    void SetIsAiAllowed(bool aiAllowed);
    // XP2 declaration 0x222ce80
    void SetCost(int32_t cost);
    // XP2 declaration 0x222ce90
    void SetDiplomaticActionType(int32_t diplomaticActionType);
    // XP2 declaration 0x222cea0
    void SetStateType(int32_t stateType);
    // XP2 declaration 0x222ceb0
    void SetIsTeamOnly(bool teamOnly);
    // XP2 declaration 0x222cec0
    void SetWorth(int32_t worth);
    // XP2 declaration 0x227a930
    // XP2 declaration 0x227a960
    void Destruct();
    // XP2 declaration 0x228c2b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228c980
    void SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
    // XP2 declaration 0x228c9b0
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x22bfee0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b8f0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
