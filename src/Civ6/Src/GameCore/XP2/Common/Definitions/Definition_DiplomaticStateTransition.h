#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticState; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticStateTransition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AllowTransitionCheckHash;
    uint32 m_OnTransitionActionHash;
    int32 m_ThrottleTurns;
    GameCore::Optional<int> m_AllowTransitionMax;
    GameCore::Optional<int> m_AllowTransitionMin;
    GameCore::Optional<int> m_RequireTransitionMax;
    GameCore::Optional<int> m_RequireTransitionMin;
    ::String::Basic m_BaseState;
    ::String::Basic m_TransitionState;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AllowTransitionCheck;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_OnTransitionAction;
    const GameCore::Definition::DiplomaticState * m_BaseStateReference;
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;
public:
    // XP2 declaration 0x222d0d0
    DiplomaticStateTransition() = default;
    // XP2 declaration 0x227a980
    // XP2 declaration 0x227a9c0
    DiplomaticStateTransition(const GameCore::Definition::DiplomaticStateTransition &);
    DiplomaticStateTransition(GameCore::Definition::DiplomaticStateTransition &&);
    GameCore::Definition::DiplomaticStateTransition & operator=(const GameCore::Definition::DiplomaticStateTransition &);
    GameCore::Definition::DiplomaticStateTransition & operator=(GameCore::Definition::DiplomaticStateTransition &&);
    // XP2 declaration 0x228c630
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222d190
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20971e0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c01e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2096b50
    const char * GetAllowTransitionCheck() const;
    // XP2 declaration 0x2096b80
    uint32 GetAllowTransitionCheckHash() const;
    // XP2 declaration 0x21f37b0
    void SetAllowTransitionCheck(const char * allowTransitionCheck);
    // XP2 declaration 0x2096b00
    GameCore::Optional<int> GetAllowTransitionMax() const;
    // XP2 declaration 0x222d1a0
    void SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax);
    // XP2 declaration 0x2096b20
    GameCore::Optional<int> GetAllowTransitionMin() const;
    // XP2 declaration 0x222d1b0
    void SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin);
    const char * GetBaseState() const;
    // XP2 declaration 0x21f3830
    void SetBaseState(const char * baseState);
    // XP2 declaration 0x2096b90
    const char * GetOnTransitionAction() const;
    // XP2 declaration 0x2096bc0
    uint32 GetOnTransitionActionHash() const;
    // XP2 declaration 0x21f3850
    void SetOnTransitionAction(const char * onTransitionAction);
    // XP2 declaration 0x2096ac0
    GameCore::Optional<int> GetRequireTransitionMax() const;
    // XP2 declaration 0x222d1c0
    void SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax);
    // XP2 declaration 0x2096ae0
    GameCore::Optional<int> GetRequireTransitionMin() const;
    // XP2 declaration 0x222d1d0
    void SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin);
    // XP2 declaration 0x2096b40
    int32 GetThrottleTurns() const;
    // XP2 declaration 0x222d1e0
    void SetThrottleTurns(int32 throttleTurns);
    // XP2 declaration 0x2096a90
    const char * GetTransitionState() const;
    // XP2 declaration 0x21f38d0
    void SetTransitionState(const char * transitionState);
    const GameCore::Definition::DiplomaticState * GetBaseStateReference() const;
    // XP2 declaration 0x228ca00
    void SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference);
    // XP2 declaration 0x2096aa0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228ca30
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x231b900
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticStateTransition; }

namespace GameCore::Definition {

class DiplomaticStateTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f38f0
    static GameCore::Definition::DiplomaticStateTransition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3bd0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2096aa0
inline const DiplomaticState * DiplomaticStateTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::DiplomaticStateTransition::GetThrottleTurns() const {
    return m_ThrottleTurns;
}
inline uint32 GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheckHash() const {
    return m_AllowTransitionCheckHash;
}
inline uint32 GameCore::Definition::DiplomaticStateTransition::GetOnTransitionActionHash() const {
    return m_OnTransitionActionHash;
}
inline uint32 GameCore::Definition::DiplomaticStateTransition::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::DiplomaticStateTransition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticStateTransition::SetThrottleTurns(int32 throttleTurns) {
    this->m_ThrottleTurns = throttleTurns;
}
inline int32 GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticStateTransition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * DiplomaticStateTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStateTransition::GetAllowTransitionCheck() const {
    return m_AllowTransitionCheck.IsValid() ? m_AllowTransitionCheck.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStateTransition::GetOnTransitionAction() const {
    return m_OnTransitionAction.IsValid() ? m_OnTransitionAction.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference) { m_BaseStateReference = baseStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetAllowTransitionMax() const {
    return m_AllowTransitionMax;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax) {
    m_AllowTransitionMax = allowTransitionMax;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetAllowTransitionMin() const {
    return m_AllowTransitionMin;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin) {
    m_AllowTransitionMin = allowTransitionMin;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetRequireTransitionMax() const {
    return m_RequireTransitionMax;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax) {
    m_RequireTransitionMax = requireTransitionMax;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetRequireTransitionMin() const {
    return m_RequireTransitionMin;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin) {
    m_RequireTransitionMin = requireTransitionMin;
}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f3be0
void ResolveReferences_DiplomaticStateTransitionBaseStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & diplomaticStateTransition, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);
// XP2 declaration 0x21f3bf0
void ResolveReferences_DiplomaticStateTransitionTransitionStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateTransitionCollection & diplomaticStateTransition, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);

} // namespace GameCore::Definition
