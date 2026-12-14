#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_TourismBomb_XP2 : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_TourismBombValue{};

    // Linux XP2 RVA 0x2bf3c50
    [[nodiscard]] std::int32_t GetTourismBombValue() const { return m_TourismBombValue; }
    // Linux XP2 RVA 0x22b2620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }

public:
    // XP2 declaration 0x21ee260
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227820
    static void Construct();
    // XP2 declaration 0x2227860
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227870
    void SetTourismBombValue(int32_t tourismBombValue);
    // XP2 declaration 0x2279680
    // XP2 declaration 0x22796b0
    void Destruct();
    // XP2 declaration 0x2287b10
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287b30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x22b20f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b070
    const char * GetTypeName() const;
};
}
