#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_CitizenGreatPersonPoint : public IProperties {
public:
    std::string m_DistrictType{};
    std::string m_GreatPersonClassType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x228dd40
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2230470
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c3950
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2230480
    void SetPointsPerTurn(std::int32_t pointsPerTurn) { m_PointsPerTurn = pointsPerTurn; }
    // Linux XP2 RVA 0x228faf0
    void SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }
    // Linux XP2 RVA 0x228fb20
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    const District* m_DistrictReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x2b14650
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2b14660
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x2b14670
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

    void SetDistrictType(const char * districtType);
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230410
    static void Construct();
    // XP2 declaration 0x227b190
    // XP2 declaration 0x227b1c0
    void Destruct();
    // XP2 declaration 0x231baa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
