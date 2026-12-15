#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_CitizenYieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};
    std::string m_BuildingType{};
    std::string m_YieldType{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChange(std::int32_t yieldChange);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] std::int32_t GetYieldChange() const;
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const;

    void SetBuildingType(const char * buildingType);
    void SetYieldType(const char * yieldType);
    Building_CitizenYieldChange();
    ~Building_CitizenYieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
