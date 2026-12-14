#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Unit_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221e960
    void SetResourceMaintenanceType(const char * resourceMaintenanceType);
    // XP2 declaration 0x221e9e0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2277420
    Unit_XP2();
    // XP2 declaration 0x2277480
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277490
    void SetIsCanCauseDisasters(bool canCauseDisasters);
    // XP2 declaration 0x22774a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x22774b0
    void SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation);
    // XP2 declaration 0x22774c0
    void SetIsCanSacrificeUnits(bool canSacrificeUnits);
    // XP2 declaration 0x22774d0
    void SetIsMajorCivOnly(bool majorCivOnly);
    // XP2 declaration 0x22774e0
    void SetResourceCost(int32_t resourceCost);
    // XP2 declaration 0x22774f0
    void SetResourceMaintenanceAmount(int32_t resourceMaintenanceAmount);
    // XP2 declaration 0x2277500
    void SetTourismBomb(int32_t tourismBomb);
    // XP2 declaration 0x2277510
    void SetIsTourismBombPossible(bool tourismBombPossible);
    // XP2 declaration 0x2281be0
    // XP2 declaration 0x2281c10
    virtual ~Unit_XP2();
    // XP2 declaration 0x2311540
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ee10
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ee40
    const char * GetTypeName() const;
    // XP2 declaration 0x23257e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2325800
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x26da270
    bool IsCanCauseDisasters() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_UnitTypeHash;  // 0x18
    uint32_t m_ResourceMaintenanceTypeHash;  // 0x1c
    int32_t m_ResourceCost;  // 0x20
    int32_t m_ResourceMaintenanceAmount;  // 0x24
    int32_t m_TourismBomb;  // 0x28
    String::Basic m_UnitType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceMaintenanceType;  // 0x38
    bool m_CanCauseDisasters;  // 0x48
    bool m_CanEarnExperience;  // 0x48
    bool m_CanFormMilitaryFormation;  // 0x48
    bool m_CanSacrificeUnits;  // 0x48
    bool m_MajorCivOnly;  // 0x48
    bool m_TourismBombPossible;  // 0x48
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x50
};

} // namespace xp2::GameCore::Definition
