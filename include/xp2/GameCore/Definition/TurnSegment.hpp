#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TurnSegment : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221a9d0
    void SetName(const char * name);
    // XP2 declaration 0x221aa30
    void SetSound(const char * sound);
    // XP2 declaration 0x221aa90
    void SetTurnSegmentType(const char * turnSegmentType);
    // XP2 declaration 0x2273130
    TurnSegment();
    // XP2 declaration 0x22731b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22731c0
    void SetIsAllowStrategicCommands(bool allowStrategicCommands);
    // XP2 declaration 0x22731d0
    void SetIsAllowTacticalCommands(bool allowTacticalCommands);
    // XP2 declaration 0x22731e0
    void SetIsAllowTurnUnready(bool allowTurnUnready);
    // XP2 declaration 0x22731f0
    void SetTimeLimit_Base(int32_t timeLimit_Base);
    // XP2 declaration 0x2273200
    void SetTimeLimit_PerCity(int32_t timeLimit_PerCity);
    // XP2 declaration 0x2273210
    void SetTimeLimit_PerUnit(int32_t timeLimit_PerUnit);
    // XP2 declaration 0x2281080
    // XP2 declaration 0x22810c0
    virtual ~TurnSegment();
    // XP2 declaration 0x230de50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231eb80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ebb0
    const char * GetTypeName() const;
    // XP2 declaration 0x2323810
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2a55bf0
    const char * GetSound() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TurnSegmentTypeHash;  // 0x18
    int32_t m_TimeLimit_Base;  // 0x1c
    int32_t m_TimeLimit_PerCity;  // 0x20
    int32_t m_TimeLimit_PerUnit;  // 0x24
    String::Basic m_TurnSegmentType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Sound;  // 0x40
    bool m_AllowStrategicCommands;  // 0x50
    bool m_AllowTacticalCommands;  // 0x50
    bool m_AllowTurnUnready;  // 0x50
};

} // namespace xp2::GameCore::Definition
