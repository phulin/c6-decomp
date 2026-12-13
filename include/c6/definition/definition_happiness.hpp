#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Happiness : public IProperties {
public:
    std::optional<float> m_NonFoodYieldModifier{};
    std::optional<float> m_GrowthModifier{};

    // Linux XP2 RVA 0x242d330
    [[nodiscard]] std::optional<float> GetNonFoodYieldModifier() const { return m_NonFoodYieldModifier; }
    // Linux XP2 RVA 0x2be58b0
    [[nodiscard]] std::optional<float> GetGrowthModifier() const { return m_GrowthModifier; }

    std::optional<std::int32_t> m_MaximumAmenityScore{};
    std::optional<std::int32_t> m_MinimumAmenityScore{};
    std::string m_HappinessType{};

    // Linux XP2 RVA 0x284bf80
    [[nodiscard]] std::optional<std::int32_t> GetMaximumAmenityScore() const { return m_MaximumAmenityScore; }
    // Linux XP2 RVA 0x2be5890
    [[nodiscard]] std::optional<std::int32_t> GetMinimumAmenityScore() const { return m_MinimumAmenityScore; }
    // Linux XP2 RVA 0x231c970
    [[nodiscard]] const char* GetTypeName() const { return m_HappinessType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_HappinessTypeHash{};

    // Linux XP2 RVA 0x2473d90
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22dbf40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_HappinessTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Happiness
    // XP2 declaration 0x22397c0
    Happiness();
    // XP2 declaration 0x227d0f0
    // XP2 declaration 0x227d120
    virtual ~Happiness();  // virtual slot 0
    // No separate body
    Happiness(const GameCore::Definition::Happiness &);
    // No separate body
    Happiness(GameCore::Definition::Happiness &&);
    // No separate body
    GameCore::Definition::Happiness & operator=(const GameCore::Definition::Happiness &);
    // No separate body
    GameCore::Definition::Happiness & operator=(GameCore::Definition::Happiness &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239840
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22dba10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2239850
    void SetGrowthModifier(const GameCore::Optional<float> & growthModifier);
    // XP2 declaration 0x2907630
    const char * GetHappinessType() const;
    // No separate body
    uint32 GetHappinessTypeHash() const;
    // XP2 declaration 0x21fe3b0
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x2239880
    void SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore);
    // XP2 declaration 0x2239890
    void SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore);
    // XP2 declaration 0x295d400
    const char * GetName() const;
    // XP2 declaration 0x21fe3f0
    void SetName(const char * name);
    // XP2 declaration 0x22398a0
    void SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier);
    // No separate body
    int32 GetRebellionPoints() const;
    // XP2 declaration 0x22398b0
    void SetRebellionPoints(int32 rebellionPoints);
    // XP2 declaration 0x231c940
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_RebellionPoints;  // offset 0x1c
    String::Basic m_Name;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::HappinessCollectionBuilder
namespace GameCore::Definition {
class HappinessCollectionBuilder {
public:
    // XP2 declaration 0x21fe410
    static GameCore::Definition::Happiness * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe670
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
