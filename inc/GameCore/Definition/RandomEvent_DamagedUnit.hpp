#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_DamagedUnit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RandomEventTypeHash;
    uint32 m_UnitTypeHash;
    ::String::Basic m_RandomEventType;
    ::String::Basic m_UnitType;
public:
    // XP2 declaration 0x2245d10
    RandomEvent_DamagedUnit() = default;
    // XP2 declaration 0x227f5e0
    // XP2 declaration 0x227f610
    virtual ~RandomEvent_DamagedUnit();
    RandomEvent_DamagedUnit(const GameCore::Definition::RandomEvent_DamagedUnit &);
    RandomEvent_DamagedUnit(GameCore::Definition::RandomEvent_DamagedUnit &&);
    GameCore::Definition::RandomEvent_DamagedUnit & operator=(const GameCore::Definition::RandomEvent_DamagedUnit &);
    GameCore::Definition::RandomEvent_DamagedUnit & operator=(GameCore::Definition::RandomEvent_DamagedUnit &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245d70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9340
    void SetCollectionIndex(uint32 index);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2a13960
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2208fb0
    void SetRandomEventType(const char * randomEventType);
    const char * GetUnitType() const;
    // XP2 declaration 0x2a13950
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x2208ff0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231da50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
