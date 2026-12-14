#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_GreatPersonPoint : public IProperties {
public:
    const Building* m_BuildingReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x2b146a0
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x21d52a0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x21d52b0
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

public:
    // XP2 declaration 0x21edcf0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21edd10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x22270b0
    static void Construct();
    // XP2 declaration 0x2227110
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227120
    void SetPointsPerTurn(int32_t pointsPerTurn);
    // XP2 declaration 0x2279540
    // XP2 declaration 0x2279570
    void Destruct();
    // XP2 declaration 0x2284dd0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287610
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x22876a0
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x22b17d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b010
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
