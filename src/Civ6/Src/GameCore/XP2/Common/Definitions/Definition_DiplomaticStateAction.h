#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction; }
namespace GameCore::Definition { class DiplomaticState; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticStateAction final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Cost;
    int32 m_DiplomaticActionType;
    int32 m_StateType;
    int32 m_Worth;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TransitionToState;
    bool m_AiAllowed : 1;
    bool m_TeamOnly : 1;
    const GameCore::Definition::DiplomaticAction * m_DiplomaticActionReference;
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;
public:
    // XP2 declaration 0x222ce20
    DiplomaticStateAction() = default;
    // XP2 declaration 0x227a930
    // XP2 declaration 0x227a960
    DiplomaticStateAction(const GameCore::Definition::DiplomaticStateAction &);
    DiplomaticStateAction(GameCore::Definition::DiplomaticStateAction &&);
    GameCore::Definition::DiplomaticStateAction & operator=(const GameCore::Definition::DiplomaticStateAction &);
    GameCore::Definition::DiplomaticStateAction & operator=(GameCore::Definition::DiplomaticStateAction &&);
    // XP2 declaration 0x228c2b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222ce60
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bfee0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2096bd0
    bool IsAiAllowed() const;
    // XP2 declaration 0x222ce70
    void SetIsAiAllowed(bool aiAllowed);
    // XP2 declaration 0x208c4e0
    int32 GetCost() const;
    // XP2 declaration 0x222ce80
    void SetCost(int32 cost);
    int32 GetDiplomaticActionType() const;
    // XP2 declaration 0x222ce90
    void SetDiplomaticActionType(int32 diplomaticActionType);
    int32 GetStateType() const;
    // XP2 declaration 0x222cea0
    void SetStateType(int32 stateType);
    // XP2 declaration 0x2ab7040
    bool IsTeamOnly() const;
    // XP2 declaration 0x222ceb0
    void SetIsTeamOnly(bool teamOnly);
    const char * GetTransitionToState() const;
    // XP2 declaration 0x21f35c0
    void SetTransitionToState(const char * transitionToState);
    // XP2 declaration 0x208c500
    int32 GetWorth() const;
    // XP2 declaration 0x222cec0
    void SetWorth(int32 worth);
    // XP2 declaration 0x208c4d0
    const GameCore::Definition::DiplomaticAction * GetDiplomaticActionReference() const;
    // XP2 declaration 0x228c980
    void SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
    // XP2 declaration 0x2096be0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228c9b0
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x231b8f0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticStateAction; }

namespace GameCore::Definition {

class DiplomaticStateActionCollectionBuilder {
public:
    // XP2 declaration 0x21f3620
    static GameCore::Definition::DiplomaticStateAction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3780
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x208c4d0
inline const DiplomaticAction * DiplomaticStateAction::GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }

// Linux XP2 RVA 0x2096be0
inline const DiplomaticState * DiplomaticStateAction::GetTransitionStateReference() const { return m_TransitionStateReference; }

// Linux XP2 RVA 0x2096bd0
inline bool DiplomaticStateAction::IsAiAllowed() const {
    return m_AiAllowed;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::DiplomaticStateAction::GetCost() const {
    return m_Cost;
}
inline int32 GameCore::Definition::DiplomaticStateAction::GetWorth() const {
    return m_Worth;
}
inline void GameCore::Definition::DiplomaticStateAction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticStateAction::SetIsAiAllowed(bool aiAllowed) {
    this->m_AiAllowed = aiAllowed;
}
inline void GameCore::Definition::DiplomaticStateAction::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionType(int32 diplomaticActionType) {
    this->m_DiplomaticActionType = diplomaticActionType;
}
inline void GameCore::Definition::DiplomaticStateAction::SetStateType(int32 stateType) {
    this->m_StateType = stateType;
}
inline void GameCore::Definition::DiplomaticStateAction::SetIsTeamOnly(bool teamOnly) {
    this->m_TeamOnly = teamOnly;
}
inline void GameCore::Definition::DiplomaticStateAction::SetWorth(int32 worth) {
    this->m_Worth = worth;
}
inline int32 GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticStateAction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::DiplomaticStateAction::IsTeamOnly() const {
    return m_TeamOnly;
}
namespace GameCore::Definition {
inline void DiplomaticStateAction::SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference) { m_DiplomaticActionReference = diplomaticActionReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateAction::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateAction::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f3790
void ResolveReferences_DiplomaticStateActionDiplomaticActionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & diplomaticStateAction, const GameCore::Definition::DiplomaticActionCollection & diplomaticActionDefinitions);
// XP2 declaration 0x21f37a0
void ResolveReferences_DiplomaticStateActionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateActionCollection & diplomaticStateAction, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);

} // namespace GameCore::Definition
