#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TurnSegment; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class TurnPhase final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ActiveSegmentTypeHash;
    uint32 m_TurnModeHash;
    uint32 m_TurnPhaseTypeHash;
    uint32 m_InactiveSegmentTypeHash;
    int32 m_PhaseOrder;
    GameCore::Optional<int> m_ID;
    ::String::Basic m_ActiveSegmentType;
    ::String::Basic m_TurnMode;
    ::String::Basic m_TurnPhaseType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InactiveSegmentType;
    const GameCore::Definition::TurnSegment * m_ActiveSegment;
    const GameCore::Definition::TurnSegment * m_InactiveSegment;
public:
    // XP2 declaration 0x2272e60
    TurnPhase() = default;
    // XP2 declaration 0x2281020
    // XP2 declaration 0x2281060
    virtual ~TurnPhase();
    TurnPhase(const GameCore::Definition::TurnPhase &);
    TurnPhase(GameCore::Definition::TurnPhase &&);
    GameCore::Definition::TurnPhase & operator=(const GameCore::Definition::TurnPhase &);
    GameCore::Definition::TurnPhase & operator=(GameCore::Definition::TurnPhase &&);
    // XP2 declaration 0x23237a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2272f00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230db30
    void SetCollectionIndex(uint32 index);
    const char * GetActiveSegmentType() const;
    // XP2 declaration 0x2a55b80
    uint32 GetActiveSegmentTypeHash() const;
    // XP2 declaration 0x221a6e0
    void SetActiveSegmentType(const char * activeSegmentType);
    GameCore::Optional<int> GetID() const;
    // XP2 declaration 0x2272f10
    void SetID(const GameCore::Optional<int> & iD);
    const char * GetInactiveSegmentType() const;
    uint32 GetInactiveSegmentTypeHash() const;
    // XP2 declaration 0x221a720
    void SetInactiveSegmentType(const char * inactiveSegmentType);
    // XP2 declaration 0x2a562c0
    int32 GetPhaseOrder() const;
    // XP2 declaration 0x2272f20
    void SetPhaseOrder(int32 phaseOrder);
    const char * GetTurnMode() const;
    // XP2 declaration 0x2a55be0
    uint32 GetTurnModeHash() const;
    // XP2 declaration 0x221a7a0
    void SetTurnMode(const char * turnMode);
    const char * GetTurnPhaseType() const;
    // XP2 declaration 0x2a55cf0
    uint32 GetTurnPhaseTypeHash() const;
    // XP2 declaration 0x221a7e0
    void SetTurnPhaseType(const char * turnPhaseType);
    // XP2 declaration 0x2a55ba0
    const GameCore::Definition::TurnSegment * GetActiveSegment() const;
    // XP2 declaration 0x2323820
    void SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment);
    const GameCore::Definition::TurnSegment * GetInactiveSegment() const;
    // XP2 declaration 0x2323850
    void SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment);
    // XP2 declaration 0x231eb50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
