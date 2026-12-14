#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_TourismBomb_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ee260
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227820
    Building_TourismBomb_XP2();
    // XP2 declaration 0x2227860
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227870
    void SetTourismBombValue(int32_t tourismBombValue);
    // XP2 declaration 0x2279680
    // XP2 declaration 0x22796b0
    virtual ~Building_TourismBomb_XP2();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    int32_t m_TourismBombValue;  // 0x1c
    String::Basic m_BuildingType;  // 0x20
    const GameCore::Definition::Building * m_BuildingReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
