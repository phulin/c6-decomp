#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Frequency : public IProperties {
public:
    float m_OccurrencesPerGame{};

    // Linux XP2 RVA 0x29aabb0
    [[nodiscard]] float GetOccurrencesPerGame() const { return m_OccurrencesPerGame; }

    std::uint32_t m_RealismSettingTypeHash{};

    // Linux XP2 RVA 0x29aaba0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Frequency
    // XP2 declaration 0x2245df0
    RandomEvent_Frequency();
    // XP2 declaration 0x227f680
    // XP2 declaration 0x227f6b0
    virtual ~RandomEvent_Frequency();  // virtual slot 0
    // No separate body
    RandomEvent_Frequency(const GameCore::Definition::RandomEvent_Frequency &);
    // No separate body
    RandomEvent_Frequency(GameCore::Definition::RandomEvent_Frequency &&);
    // No separate body
    GameCore::Definition::RandomEvent_Frequency & operator=(const GameCore::Definition::RandomEvent_Frequency &);
    // No separate body
    GameCore::Definition::RandomEvent_Frequency & operator=(GameCore::Definition::RandomEvent_Frequency &&);
    // XP2 declaration 0x229cc10
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245e50
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9940
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2245e60
    void SetOccurrencesPerGame(float occurrencesPerGame);
    // No separate body
    const char * GetRandomEventType() const;
    // No separate body
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209230
    void SetRandomEventType(const char * randomEventType);
    // No separate body
    const char * GetRealismSettingType() const;
    // XP2 declaration 0x2209270
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x231dab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_RandomEventTypeHash;  // offset 0x18
    String::Basic m_RandomEventType;  // offset 0x28
    String::Basic m_RealismSettingType;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_FrequencyCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_FrequencyCollectionBuilder {
public:
    // XP2 declaration 0x22092b0
    static GameCore::Definition::RandomEvent_Frequency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209370
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209380
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
