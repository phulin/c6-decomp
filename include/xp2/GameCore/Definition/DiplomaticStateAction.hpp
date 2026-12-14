#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateAction : public GameCore::Definition::IProperties {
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
    DiplomaticStateAction();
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
    virtual ~DiplomaticStateAction();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Cost;  // 0x18
    int32_t m_DiplomaticActionType;  // 0x1c
    int32_t m_StateType;  // 0x20
    int32_t m_Worth;  // 0x24
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TransitionToState;  // 0x28
    bool m_AiAllowed;  // 0x38
    bool m_TeamOnly;  // 0x38
    const GameCore::Definition::DiplomaticAction * m_DiplomaticActionReference;  // 0x40
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;  // 0x48
};

} // namespace xp2::GameCore::Definition
