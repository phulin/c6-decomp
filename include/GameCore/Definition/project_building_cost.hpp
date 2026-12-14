#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_BuildingCost : public IProperties {
public:
    std::string m_ConsumedBuildingType{};
    std::uint32_t m_ConsumedBuildingTypeHash{};
    std::string m_ProjectType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Project* m_ProjectReference{};

    // Linux XP2 RVA 0x229b880
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2243040
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f1940
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x229b8a0
    void SetConsumedBuildingReference(const Building* consumedBuildingReference) { m_ConsumedBuildingReference = consumedBuildingReference; }
    // Linux XP2 RVA 0x229b8d0
    void SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    const Building* m_ConsumedBuildingReference{};

    // Linux XP2 RVA 0x21d6200
    [[nodiscard]] const Building* GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x285fd90
    [[nodiscard]] std::uint32_t GetProjectTypeHash() const { return m_ProjectTypeHash; }

    void SetConsumedBuildingType(const char * consumedBuildingType);
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2242fe0
    static void Construct();
    // XP2 declaration 0x227eca0
    // XP2 declaration 0x227ecd0
    void Destruct();
    // XP2 declaration 0x231d590
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
