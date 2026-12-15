#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_GreatPersonPoint : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PointsPerTurn{};
    std::string m_BuildingType{};
    std::string m_GreatPersonClassType{};
    const Building* m_BuildingReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPointsPerTurn(std::int32_t pointsPerTurn);
    void SetBuildingReference(const Building* buildingReference);
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference);

    [[nodiscard]] const Building* GetBuildingReference() const;
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const;

    [[nodiscard]] std::int32_t GetPointsPerTurn() const;

    void SetBuildingType(const char * buildingType);
    void SetGreatPersonClassType(const char * greatPersonClassType);
    Building_GreatPersonPoint();
    ~Building_GreatPersonPoint() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
