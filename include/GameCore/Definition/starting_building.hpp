#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingBuilding : public IProperties {
public:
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

public:
    // XP2 declaration 0x2218740
    void SetBuilding(const char * building);
    // XP2 declaration 0x2218760
    void SetDistrict(const char * district);
    // XP2 declaration 0x22187c0
    void SetEra(const char * era);
    // XP2 declaration 0x22187e0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x226f5c0
    static void Construct();
    // XP2 declaration 0x226f650
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226f660
    void SetIsMinorOnly(bool minorOnly);
    // XP2 declaration 0x22806d0
    // XP2 declaration 0x2280710
    void Destruct();
    // XP2 declaration 0x2286010
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307c30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e680
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23211d0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2321200
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x2321230
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2321260
    void SetEraReference(const GameCore::Definition::Era * eraReference);
};
}
