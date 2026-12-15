#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char* happinessType) {
    m_HappinessType = happinessType ? happinessType : "";
    m_HappinessTypeHash = happinessType ? GameCore::Utilities::MakeHash(happinessType) : 0;
}

// Linux XP2 RVA 0x21fe3f0
void Happiness::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22397c0
Happiness::Happiness() = default;

// Linux XP2 RVA 0x227d0f0
// Linux XP2 RVA 0x227d120
Happiness::~Happiness() = default;

// Linux XP2 RVA 0x231c940
void Happiness::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2907630
const char* Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x295d400
const char* Happiness::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2239840
    void Happiness::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dba10
    void Happiness::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2239850
    void Happiness::SetGrowthModifier(const std::optional<float>& growthModifier) { m_GrowthModifier = growthModifier; }

    // Linux XP2 RVA 0x2239880
    void Happiness::SetMaximumAmenityScore(const std::optional<std::int32_t>& maximumAmenityScore) { m_MaximumAmenityScore = maximumAmenityScore; }

    // Linux XP2 RVA 0x2239890
    void Happiness::SetMinimumAmenityScore(const std::optional<std::int32_t>& minimumAmenityScore) { m_MinimumAmenityScore = minimumAmenityScore; }

    // Linux XP2 RVA 0x22398a0
    void Happiness::SetNonFoodYieldModifier(const std::optional<float>& nonFoodYieldModifier) { m_NonFoodYieldModifier = nonFoodYieldModifier; }

    // Linux XP2 RVA 0x22398b0
    void Happiness::SetRebellionPoints(std::int32_t rebellionPoints) { m_RebellionPoints = rebellionPoints; }

    // Linux XP2 RVA 0x242d330
    [[nodiscard]] std::optional<float> Happiness::GetNonFoodYieldModifier() const { return m_NonFoodYieldModifier; }

    // Linux XP2 RVA 0x2be58b0
    [[nodiscard]] std::optional<float> Happiness::GetGrowthModifier() const { return m_GrowthModifier; }

    // Linux XP2 RVA 0x284bf80
    [[nodiscard]] std::optional<std::int32_t> Happiness::GetMaximumAmenityScore() const { return m_MaximumAmenityScore; }

    // Linux XP2 RVA 0x2be5890
    [[nodiscard]] std::optional<std::int32_t> Happiness::GetMinimumAmenityScore() const { return m_MinimumAmenityScore; }

    // Linux XP2 RVA 0x231c970
    [[nodiscard]] const char* Happiness::GetTypeName() const { return m_HappinessType.c_str(); }

    // Linux XP2 RVA 0x2473d90
    [[nodiscard]] std::uint32_t Happiness::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22dbf40
    [[nodiscard]] std::uint32_t Happiness::GetTypeHash() const { return m_HappinessTypeHash; }

}
