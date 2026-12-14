#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitRetreat_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221df90
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x221e010
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x221e090
    void SetUnitRetreatType(const char * unitRetreatType);
    // XP2 declaration 0x221e0d0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2276ca0
    UnitRetreat_XP1();
    // XP2 declaration 0x2276d30
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22819e0
    // XP2 declaration 0x2281a20
    virtual ~UnitRetreat_XP1();
    // XP2 declaration 0x2316a60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f200
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_UnitRetreatTypeHash;  // 0x18
    uint32_t m_UnitTypeHash;  // 0x1c
    uint32_t m_BuildingTypeHash;  // 0x20
    uint32_t m_ImprovementTypeHash;  // 0x24
    String::Basic m_UnitRetreatType;  // 0x28
    String::Basic m_UnitType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BuildingType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ImprovementType;  // 0x48
};

} // namespace xp2::GameCore::Definition
