#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class TurnSegment final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TurnSegmentTypeHash;
    int32 m_TimeLimit_Base;
    int32 m_TimeLimit_PerCity;
    int32 m_TimeLimit_PerUnit;
    ::String::Basic m_TurnSegmentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Sound;
    bool m_AllowStrategicCommands : 1;
    bool m_AllowTacticalCommands : 1;
    bool m_AllowTurnUnready : 1;
public:
    // XP2 declaration 0x2273130
    TurnSegment() = default;
    // XP2 declaration 0x2281080
    // XP2 declaration 0x22810c0
    virtual ~TurnSegment();
    TurnSegment(const GameCore::Definition::TurnSegment &);
    TurnSegment(GameCore::Definition::TurnSegment &&);
    GameCore::Definition::TurnSegment & operator=(const GameCore::Definition::TurnSegment &);
    GameCore::Definition::TurnSegment & operator=(GameCore::Definition::TurnSegment &&);
    // XP2 declaration 0x2323810
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22731b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d230
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230de50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230e380
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ebb0
    const char * GetTypeName() const;
    // XP2 declaration 0x2a55bb0
    bool IsAllowStrategicCommands() const;
    // XP2 declaration 0x22731c0
    void SetIsAllowStrategicCommands(bool allowStrategicCommands);
    // XP2 declaration 0x2a55bc0
    bool IsAllowTacticalCommands() const;
    // XP2 declaration 0x22731d0
    void SetIsAllowTacticalCommands(bool allowTacticalCommands);
    // XP2 declaration 0x2a55bd0
    bool IsAllowTurnUnready() const;
    // XP2 declaration 0x22731e0
    void SetIsAllowTurnUnready(bool allowTurnUnready);
    // XP2 declaration 0x295d3a0
    const char * GetName() const;
    // XP2 declaration 0x221a9d0
    void SetName(const char * name);
    // XP2 declaration 0x2a55bf0
    const char * GetSound() const;
    // XP2 declaration 0x221aa30
    void SetSound(const char * sound);
    // XP2 declaration 0x2a55c80
    int32 GetTimeLimit_Base() const;
    // XP2 declaration 0x22731f0
    void SetTimeLimit_Base(int32 timeLimit_Base);
    // XP2 declaration 0x2a55c90
    int32 GetTimeLimit_PerCity() const;
    // XP2 declaration 0x2273200
    void SetTimeLimit_PerCity(int32 timeLimit_PerCity);
    // XP2 declaration 0x2a55ca0
    int32 GetTimeLimit_PerUnit() const;
    // XP2 declaration 0x2273210
    void SetTimeLimit_PerUnit(int32 timeLimit_PerUnit);
    const char * GetTurnSegmentType() const;
    // XP2 declaration 0x2a55c70
    uint32 GetTurnSegmentTypeHash() const;
    // XP2 declaration 0x221aa90
    void SetTurnSegmentType(const char * turnSegmentType);
    // XP2 declaration 0x231eb80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
