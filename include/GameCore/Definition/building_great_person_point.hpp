#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_GreatPersonPoint : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_GreatPersonClassType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2284dd0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2227110
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b17d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2227120
    void SetPointsPerTurn(std::int32_t pointsPerTurn) { m_PointsPerTurn = pointsPerTurn; }
    // Linux XP2 RVA 0x2287610
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }
    // Linux XP2 RVA 0x22876a0
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    const Building* m_BuildingReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x2b146a0
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x21d52a0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x21d52b0
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

    void SetBuildingType(const char * buildingType);
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x22270b0
    static void Construct();
    // XP2 declaration 0x2279540
    // XP2 declaration 0x2279570
    void Destruct();
    // XP2 declaration 0x231b010
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
