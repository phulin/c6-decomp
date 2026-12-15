#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingBuilding : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Building{};
    std::string m_Era{};
    std::optional<std::string> m_District{};
    std::optional<std::string> m_MinDifficulty{};
    bool m_MinorOnly{};
    const Building* m_BuildingReference{};
    const Difficulty* m_DifficultyReference{};
    const District* m_DistrictReference{};
    const Era* m_EraReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsMinorOnly(bool minorOnly);
    void SetBuildingReference(const Building* buildingReference);
    void SetDifficultyReference(const Difficulty* difficultyReference);
    void SetDistrictReference(const District* districtReference);
    void SetEraReference(const Era* eraReference);

    [[nodiscard]] const Building* GetBuildingReference() const;
    [[nodiscard]] const Difficulty* GetDifficultyReference() const;
    [[nodiscard]] const District* GetDistrictReference() const;
    [[nodiscard]] bool IsMinorOnly() const;

    void SetBuilding(const char * building);
    void SetDistrict(const char * district);
    void SetEra(const char * era);
    void SetMinDifficulty(const char * minDifficulty);
    StartingBuilding();
    ~StartingBuilding() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
