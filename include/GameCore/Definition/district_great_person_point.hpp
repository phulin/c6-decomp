#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_GreatPersonPoint : public IProperties {
public:
    const District* m_DistrictReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x2b14600
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x21d5950
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x21d5960
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

public:
    // XP2 declaration 0x21f5930
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5950
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2230910
    static void Construct();
    // XP2 declaration 0x2230970
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230980
    void SetPointsPerTurn(int32_t pointsPerTurn);
    // XP2 declaration 0x227b230
    // XP2 declaration 0x227b260
    void Destruct();
    // XP2 declaration 0x228e7c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228fbf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fc20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x22c3f50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
