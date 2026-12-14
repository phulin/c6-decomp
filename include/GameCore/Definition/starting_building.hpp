#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartingBuilding : public IProperties {
public:
    std::string m_Building{};
    std::optional<std::string> m_District{};
    std::string m_Era{};
    std::optional<std::string> m_MinDifficulty{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Era* m_EraReference{};

    // Linux XP2 RVA 0x2286010
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226f650
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2307c30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226f660
    void SetIsMinorOnly(bool minorOnly) { m_MinorOnly = minorOnly; }
    // Linux XP2 RVA 0x23211d0
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }
    // Linux XP2 RVA 0x2321200
    void SetDifficultyReference(const Difficulty* difficultyReference) { m_DifficultyReference = difficultyReference; }
    // Linux XP2 RVA 0x2321230
    void SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }
    // Linux XP2 RVA 0x2321260
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    bool m_MinorOnly{};
    const Building* m_BuildingReference{};
    const Difficulty* m_DifficultyReference{};
    const District* m_DistrictReference{};

    // Linux XP2 RVA 0x2b2c670
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x2b2c690
    [[nodiscard]] const Difficulty* GetDifficultyReference() const { return m_DifficultyReference; }
    // Linux XP2 RVA 0x2b2c680
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2b2c6a0
    [[nodiscard]] bool IsMinorOnly() const { return m_MinorOnly; }

    void SetBuilding(const char * building);
    void SetDistrict(const char * district);
    void SetEra(const char * era);
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x226f5c0
    static void Construct();
    // XP2 declaration 0x22806d0
    // XP2 declaration 0x2280710
    void Destruct();
    // XP2 declaration 0x231e680
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
