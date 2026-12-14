#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

public:
    // XP2 declaration 0x21fe3b0
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x21fe3f0
    void SetName(const char * name);
    // XP2 declaration 0x22397c0
    static void Construct();
    // XP2 declaration 0x2239840
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2239850
    // DWARF: void SetGrowthModifier(const GameCore::Optional<float> & growthModifier);
    void SetGrowthModifier(const ::xp2::Type<"GameCore::Optional<float>"> & growthModifier);
    // XP2 declaration 0x2239880
    // DWARF: void SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore);
    void SetMaximumAmenityScore(const ::xp2::Type<"GameCore::Optional<int>"> & maximumAmenityScore);
    // XP2 declaration 0x2239890
    // DWARF: void SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore);
    void SetMinimumAmenityScore(const ::xp2::Type<"GameCore::Optional<int>"> & minimumAmenityScore);
    // XP2 declaration 0x22398a0
    // DWARF: void SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier);
    void SetNonFoodYieldModifier(const ::xp2::Type<"GameCore::Optional<float>"> & nonFoodYieldModifier);
    // XP2 declaration 0x22398b0
    void SetRebellionPoints(int32_t rebellionPoints);
    // XP2 declaration 0x227d0f0
    // XP2 declaration 0x227d120
    void Destruct();
    // XP2 declaration 0x22dba10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c940
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2907630
    const char * GetHappinessType() const;
    // XP2 declaration 0x295d400
    const char * GetName() const;
};
}
