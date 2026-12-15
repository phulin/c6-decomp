#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Happiness : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_HappinessTypeHash{};
    std::int32_t m_RebellionPoints{};
    std::optional<std::int32_t> m_MaximumAmenityScore{};
    std::optional<std::int32_t> m_MinimumAmenityScore{};
    std::optional<float> m_GrowthModifier{};
    std::optional<float> m_NonFoodYieldModifier{};
    std::string m_HappinessType{};
    std::string m_Name{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetGrowthModifier(const std::optional<float>& growthModifier);
    void SetMaximumAmenityScore(const std::optional<std::int32_t>& maximumAmenityScore);
    void SetMinimumAmenityScore(const std::optional<std::int32_t>& minimumAmenityScore);
    void SetNonFoodYieldModifier(const std::optional<float>& nonFoodYieldModifier);
    void SetRebellionPoints(std::int32_t rebellionPoints);

    [[nodiscard]] std::optional<float> GetNonFoodYieldModifier() const;
    [[nodiscard]] std::optional<float> GetGrowthModifier() const;

    [[nodiscard]] std::optional<std::int32_t> GetMaximumAmenityScore() const;
    [[nodiscard]] std::optional<std::int32_t> GetMinimumAmenityScore() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetHappinessType(const char * happinessType);
    void SetName(const char * name);
    Happiness();
    ~Happiness() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetHappinessType() const;
    const char * GetName() const;
};
}
