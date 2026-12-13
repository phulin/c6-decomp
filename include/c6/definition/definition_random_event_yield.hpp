#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Yield : public IProperties {
public:
    std::optional<std::int32_t> m_Turn{};
    bool m_ReplaceFeature{};

    // Linux XP2 RVA 0x2974dd0
    [[nodiscard]] std::optional<std::int32_t> GetTurn() const { return m_Turn; }
    // Linux XP2 RVA 0x2974df0
    [[nodiscard]] bool IsReplaceFeature() const { return m_ReplaceFeature; }

    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};
    std::int32_t m_Percentage{};

    // Linux XP2 RVA 0x2974b20
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2974e00
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x2974b00
    [[nodiscard]] std::int32_t GetPercentage() const { return m_Percentage; }
    // Linux XP2 RVA 0x2974b10
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Yield
    // XP2 declaration 0x2246190
    RandomEvent_Yield();
    // XP2 declaration 0x227f8c0
    // XP2 declaration 0x227f900
    virtual ~RandomEvent_Yield();  // virtual slot 0
    // No separate body
    RandomEvent_Yield(const GameCore::Definition::RandomEvent_Yield &);
    // No separate body
    RandomEvent_Yield(GameCore::Definition::RandomEvent_Yield &&);
    // No separate body
    GameCore::Definition::RandomEvent_Yield & operator=(const GameCore::Definition::RandomEvent_Yield &);
    // No separate body
    GameCore::Definition::RandomEvent_Yield & operator=(GameCore::Definition::RandomEvent_Yield &&);
    // XP2 declaration 0x229d6c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2246220
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fae40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2246230
    void SetAmount(int32 amount);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x2209c80
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2246240
    void SetPercentage(int32 percentage);
    // No separate body
    const char * GetRandomEventType() const;
    // No separate body
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209cc0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2246250
    void SetIsReplaceFeature(bool replaceFeature);
    // XP2 declaration 0x2246260
    void SetTurn(const GameCore::Optional<int> & turn);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2209d00
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x231dc00
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_RandomEventTypeHash;  // offset 0x1c
    String::Basic m_FeatureType;  // offset 0x38
    String::Basic m_RandomEventType;  // offset 0x40
    String::Basic m_YieldType;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_YieldCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_YieldCollectionBuilder {
public:
    // XP2 declaration 0x2209d40
    static GameCore::Definition::RandomEvent_Yield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209ed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209ee0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
