#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_BuildingPrereq : public IProperties {
public:
    const Building* m_PrereqBuildingReference{};

    // Linux XP2 RVA 0x2869280
    [[nodiscard]] const Building* GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }

    std::int32_t m_NumSupported{};

    // Linux XP2 RVA 0x2869270
    [[nodiscard]] std::int32_t GetNumSupported() const { return m_NumSupported; }

public:
    // XP2 declaration 0x221e370
    void SetPrereqBuilding(const char * prereqBuilding);
    // XP2 declaration 0x221e390
    void SetUnit(const char * unit);
    // XP2 declaration 0x2276fb0
    static void Construct();
    // XP2 declaration 0x2277010
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277020
    void SetNumSupported(int32_t numSupported);
    // XP2 declaration 0x2281a90
    // XP2 declaration 0x2281ac0
    void Destruct();
    // XP2 declaration 0x230fed0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ecf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2325770
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2325790
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    // XP2 declaration 0x23257c0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
};
}
