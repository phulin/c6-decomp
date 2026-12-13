#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_DamagedUnit : public IProperties {
public:
    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_UnitTypeHash{};

    // Linux XP2 RVA 0x2a13960
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }
    // Linux XP2 RVA 0x2a13950
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamagedUnit
    // XP2 declaration 0x2245d10
    RandomEvent_DamagedUnit();
    // XP2 declaration 0x227f5e0
    // XP2 declaration 0x227f610
    virtual ~RandomEvent_DamagedUnit();  // virtual slot 0
    // No separate body
    RandomEvent_DamagedUnit(const GameCore::Definition::RandomEvent_DamagedUnit &);
    // No separate body
    RandomEvent_DamagedUnit(GameCore::Definition::RandomEvent_DamagedUnit &&);
    // No separate body
    GameCore::Definition::RandomEvent_DamagedUnit & operator=(const GameCore::Definition::RandomEvent_DamagedUnit &);
    // No separate body
    GameCore::Definition::RandomEvent_DamagedUnit & operator=(GameCore::Definition::RandomEvent_DamagedUnit &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245d70
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9340
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2208fb0
    void SetRandomEventType(const char * randomEventType);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x2208ff0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231da50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_RandomEventType;  // offset 0x20
    String::Basic m_UnitType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamagedUnitCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_DamagedUnitCollectionBuilder {
public:
    // XP2 declaration 0x2209030
    static GameCore::Definition::RandomEvent_DamagedUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22090d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22090e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
