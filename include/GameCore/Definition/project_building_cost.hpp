#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_BuildingCost : public IProperties {
public:
    const Building* m_ConsumedBuildingReference{};

    // Linux XP2 RVA 0x21d6200
    [[nodiscard]] const Building* GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x285fd90
    [[nodiscard]] std::uint32_t GetProjectTypeHash() const { return m_ProjectTypeHash; }

public:
    // XP2 declaration 0x2206840
    void SetConsumedBuildingType(const char * consumedBuildingType);
    // XP2 declaration 0x2206880
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2242fe0
    static void Construct();
    // XP2 declaration 0x2243040
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227eca0
    // XP2 declaration 0x227ecd0
    void Destruct();
    // XP2 declaration 0x229b880
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229b8a0
    void SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference);
    // XP2 declaration 0x229b8d0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x22f1940
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d590
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
