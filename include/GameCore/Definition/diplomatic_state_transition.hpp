#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

// GameCore::Definition::DiplomaticStateTransition
namespace GameCore::Definition {
class DiplomaticStateTransition : public GameCore::Definition::IProperties {
public:

public:
    // XP2 declaration 0x2096a90
    const char * GetTransitionState() const;
    // XP2 declaration 0x2096aa0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x2096ac0
    // DWARF: GameCore::Optional<int> GetRequireTransitionMax() const;
    ::xp2::Type<"GameCore::Optional<int>"> GetRequireTransitionMax() const;
    // XP2 declaration 0x2096ae0
    // DWARF: GameCore::Optional<int> GetRequireTransitionMin() const;
    ::xp2::Type<"GameCore::Optional<int>"> GetRequireTransitionMin() const;
    // XP2 declaration 0x2096b00
    // DWARF: GameCore::Optional<int> GetAllowTransitionMax() const;
    ::xp2::Type<"GameCore::Optional<int>"> GetAllowTransitionMax() const;
    // XP2 declaration 0x2096b20
    // DWARF: GameCore::Optional<int> GetAllowTransitionMin() const;
    ::xp2::Type<"GameCore::Optional<int>"> GetAllowTransitionMin() const;
    // XP2 declaration 0x2096b40
    int32_t GetThrottleTurns() const;
    // XP2 declaration 0x2096b50
    const char * GetAllowTransitionCheck() const;
    // XP2 declaration 0x2096b80
    uint32_t GetAllowTransitionCheckHash() const;
    // XP2 declaration 0x2096b90
    const char * GetOnTransitionAction() const;
    // XP2 declaration 0x2096bc0
    uint32_t GetOnTransitionActionHash() const;
    // XP2 declaration 0x20971e0
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x21f37b0
    void SetAllowTransitionCheck(const char * allowTransitionCheck);
    // XP2 declaration 0x21f3830
    void SetBaseState(const char * baseState);
    // XP2 declaration 0x21f3850
    void SetOnTransitionAction(const char * onTransitionAction);
    // XP2 declaration 0x21f38d0
    void SetTransitionState(const char * transitionState);
    // XP2 declaration 0x222d0d0
    static void Construct();
    // XP2 declaration 0x222d190
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222d1a0
    // DWARF: void SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax);
    void SetAllowTransitionMax(const ::xp2::Type<"GameCore::Optional<int>"> & allowTransitionMax);
    // XP2 declaration 0x222d1b0
    // DWARF: void SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin);
    void SetAllowTransitionMin(const ::xp2::Type<"GameCore::Optional<int>"> & allowTransitionMin);
    // XP2 declaration 0x222d1c0
    // DWARF: void SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax);
    void SetRequireTransitionMax(const ::xp2::Type<"GameCore::Optional<int>"> & requireTransitionMax);
    // XP2 declaration 0x222d1d0
    // DWARF: void SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin);
    void SetRequireTransitionMin(const ::xp2::Type<"GameCore::Optional<int>"> & requireTransitionMin);
    // XP2 declaration 0x222d1e0
    void SetThrottleTurns(int32_t throttleTurns);
    // XP2 declaration 0x227a980
    // XP2 declaration 0x227a9c0
    void Destruct();
    // XP2 declaration 0x228c630
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228ca00
    void SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference);
    // XP2 declaration 0x228ca30
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x22c01e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b900
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
