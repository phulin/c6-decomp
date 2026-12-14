#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TurnPhase : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221a6e0
    void SetActiveSegmentType(const char * activeSegmentType);
    // XP2 declaration 0x221a720
    void SetInactiveSegmentType(const char * inactiveSegmentType);
    // XP2 declaration 0x221a7a0
    void SetTurnMode(const char * turnMode);
    // XP2 declaration 0x221a7e0
    void SetTurnPhaseType(const char * turnPhaseType);
    // XP2 declaration 0x2272e60
    TurnPhase();
    // XP2 declaration 0x2272f00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2272f10
    // DWARF: void SetID(const GameCore::Optional<int> & iD);
    void SetID(const xp2::Type<"GameCore::Optional<int>"> & iD);
    // XP2 declaration 0x2272f20
    void SetPhaseOrder(int32_t phaseOrder);
    // XP2 declaration 0x2281020
    // XP2 declaration 0x2281060
    virtual ~TurnPhase();
    // XP2 declaration 0x230db30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231eb50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23237a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2323820
    void SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment);
    // XP2 declaration 0x2323850
    void SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ActiveSegmentTypeHash;  // 0x18
    uint32_t m_TurnModeHash;  // 0x1c
    uint32_t m_TurnPhaseTypeHash;  // 0x20
    uint32_t m_InactiveSegmentTypeHash;  // 0x24
    int32_t m_PhaseOrder;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_ID;  // 0x2c
    String::Basic m_ActiveSegmentType;  // 0x38
    String::Basic m_TurnMode;  // 0x40
    String::Basic m_TurnPhaseType;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InactiveSegmentType;  // 0x50
    const GameCore::Definition::TurnSegment * m_ActiveSegment;  // 0x60
    const GameCore::Definition::TurnSegment * m_InactiveSegment;  // 0x68
};

} // namespace xp2::GameCore::Definition
