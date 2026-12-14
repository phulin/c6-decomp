#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class MutuallyExclusiveBuilding : public IProperties {
public:
    const Building* m_MutuallyExclusiveBuildingReference{};

    // Linux XP2 RVA 0x1fe5320
    [[nodiscard]] const Building* GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

public:
    // XP2 declaration 0x2203500
    void SetBuilding(const char * building);
    // XP2 declaration 0x2203520
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    // XP2 declaration 0x223f4f0
    static void Construct();
    // XP2 declaration 0x223f550
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e180
    // XP2 declaration 0x227e1b0
    void Destruct();
    // XP2 declaration 0x22854d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299e30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2299e60
    void SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x22e8830
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
