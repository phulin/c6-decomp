#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticState; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~DiplomaticStateTransition();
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
