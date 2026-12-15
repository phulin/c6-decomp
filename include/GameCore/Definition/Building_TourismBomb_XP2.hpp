#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_TourismBomb_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_TourismBombValue{};
    std::string m_BuildingType{};
    const Building* m_BuildingReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetTourismBombValue(std::int32_t tourismBombValue);
    void SetBuildingReference(const Building* buildingReference);

    [[nodiscard]] std::int32_t GetTourismBombValue() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetBuildingType(const char * buildingType);
    Building_TourismBomb_XP2();
    ~Building_TourismBomb_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
