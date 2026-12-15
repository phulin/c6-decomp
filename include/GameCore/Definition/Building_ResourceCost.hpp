#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_ResourceCost : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PerTurnMaintenanceCost{};
    std::int32_t m_StartProductionCost{};
    std::string m_BuildingType{};
    std::string m_ResourceType{};
    const Building* m_BuildingReference{};
    const Resource* m_ResourceReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPerTurnMaintenanceCost(std::int32_t perTurnMaintenanceCost);
    void SetStartProductionCost(std::int32_t startProductionCost);
    void SetBuildingReference(const Building* buildingReference);
    void SetResourceReference(const Resource* resourceReference);

    [[nodiscard]] const Building* GetBuildingReference() const;
    [[nodiscard]] const Resource* GetResourceReference() const;

    [[nodiscard]] std::int32_t GetPerTurnMaintenanceCost() const;
    [[nodiscard]] std::int32_t GetStartProductionCost() const;

    void SetBuildingType(const char * buildingType);
    void SetResourceType(const char * resourceType);
    Building_ResourceCost();
    ~Building_ResourceCost() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
