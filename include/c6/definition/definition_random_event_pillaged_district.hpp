#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedDistrict : public IProperties {
public:
    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2a138e0
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x2a138d0
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedDistrict
    // XP2 declaration 0x2246040
    RandomEvent_PillagedDistrict();
    // XP2 declaration 0x227f7d0
    // XP2 declaration 0x227f800
    virtual ~RandomEvent_PillagedDistrict();  // virtual slot 0
    // No separate body
    RandomEvent_PillagedDistrict(const GameCore::Definition::RandomEvent_PillagedDistrict &);
    // No separate body
    RandomEvent_PillagedDistrict(GameCore::Definition::RandomEvent_PillagedDistrict &&);
    // No separate body
    GameCore::Definition::RandomEvent_PillagedDistrict & operator=(const GameCore::Definition::RandomEvent_PillagedDistrict &);
    // No separate body
    GameCore::Definition::RandomEvent_PillagedDistrict & operator=(GameCore::Definition::RandomEvent_PillagedDistrict &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22460a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa540
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x2209900
    void SetDistrictType(const char * districtType);
    // No separate body
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2209940
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231db70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x20
    String::Basic m_RandomEventType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_PillagedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2209980
    static GameCore::Definition::RandomEvent_PillagedDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209a20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209a30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
