#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit_BuildingPrereq : public IProperties {
public:
    std::string m_PrereqBuilding{};
    std::string m_Unit{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2325770
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2277010
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230fed0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2277020
    void SetNumSupported(std::int32_t numSupported) { m_NumSupported = numSupported; }
    // Linux XP2 RVA 0x2325790
    void SetPrereqBuildingReference(const Building* prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }
    // Linux XP2 RVA 0x23257c0
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    const Building* m_PrereqBuildingReference{};

    // Linux XP2 RVA 0x2869280
    [[nodiscard]] const Building* GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }

    std::int32_t m_NumSupported{};

    // Linux XP2 RVA 0x2869270
    [[nodiscard]] std::int32_t GetNumSupported() const { return m_NumSupported; }

    void SetPrereqBuilding(const char * prereqBuilding);
    void SetUnit(const char * unit);
    // XP2 declaration 0x2276fb0
    static void Construct();
    // XP2 declaration 0x2281a90
    // XP2 declaration 0x2281ac0
    void Destruct();
    // XP2 declaration 0x231ecf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
