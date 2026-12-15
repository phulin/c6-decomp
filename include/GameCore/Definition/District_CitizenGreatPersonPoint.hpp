#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_CitizenGreatPersonPoint : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PointsPerTurn{};
    std::string m_DistrictType{};
    std::string m_GreatPersonClassType{};
    const District* m_DistrictReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPointsPerTurn(std::int32_t pointsPerTurn);
    void SetDistrictReference(const District* districtReference);
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference);

    [[nodiscard]] const District* GetDistrictReference() const;
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const;

    [[nodiscard]] std::int32_t GetPointsPerTurn() const;

    void SetDistrictType(const char * districtType);
    void SetGreatPersonClassType(const char * greatPersonClassType);
    District_CitizenGreatPersonPoint();
    ~District_CitizenGreatPersonPoint() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
