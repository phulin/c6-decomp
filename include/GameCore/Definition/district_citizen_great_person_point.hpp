#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_CitizenGreatPersonPoint : public IProperties {
public:
    const District* m_DistrictReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x2b14650
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2b14660
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x2b14670
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

public:
    // XP2 declaration 0x21f5690
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f56b0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230410
    static void Construct();
    // XP2 declaration 0x2230470
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230480
    void SetPointsPerTurn(int32_t pointsPerTurn);
    // XP2 declaration 0x227b190
    // XP2 declaration 0x227b1c0
    void Destruct();
    // XP2 declaration 0x228dd40
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228faf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fb20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x22c3950
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231baa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
