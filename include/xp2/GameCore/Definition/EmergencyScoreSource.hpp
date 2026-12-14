#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyScoreSource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f6ea0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f6f00
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f6f40
    void SetFromBuilding(const char * fromBuilding);
    // XP2 declaration 0x21f6fc0
    void SetFromDistrict(const char * fromDistrict);
    // XP2 declaration 0x21f7040
    void SetFromGreatPerson(const char * fromGreatPerson);
    // XP2 declaration 0x21f70c0
    void SetFromProject(const char * fromProject);
    // XP2 declaration 0x21f7140
    void SetScoreSourceType(const char * scoreSourceType);
    // XP2 declaration 0x2231cf0
    EmergencyScoreSource();
    // XP2 declaration 0x2231df0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2231e00
    void SetIsAttackedEnemyCity(bool attackedEnemyCity);
    // XP2 declaration 0x2231e20
    void SetIsFromAtWar(bool fromAtWar);
    // XP2 declaration 0x2231e40
    void SetIsFromBadCO2Footprint(bool fromBadCO2Footprint);
    // XP2 declaration 0x2231e60
    void SetIsFromCO2Footprint(bool fromCO2Footprint);
    // XP2 declaration 0x2231e80
    void SetIsFromFavor(bool fromFavor);
    // XP2 declaration 0x2231ea0
    void SetIsFromGold(bool fromGold);
    // XP2 declaration 0x2231ec0
    void SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength);
    // XP2 declaration 0x2231ee0
    void SetIsKilledEnemyUnit(bool killedEnemyUnit);
    // XP2 declaration 0x2231f00
    void SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory);
    // XP2 declaration 0x2231f20
    void SetIsReligionAttackedEnemy(bool religionAttackedEnemy);
    // XP2 declaration 0x2231f40
    void SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory);
    // XP2 declaration 0x2231f60
    void SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory);
    // XP2 declaration 0x2231f80
    void SetScoreAmount(int32_t scoreAmount);
    // XP2 declaration 0x2231f90
    void SetIsSpreadReligion(bool spreadReligion);
    // XP2 declaration 0x227b670
    // XP2 declaration 0x227b6d0
    virtual ~EmergencyScoreSource();
    // XP2 declaration 0x2290910
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22c7430
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22c7960
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231bce0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bd10
    const char * GetTypeName() const;
    // XP2 declaration 0x272e9f0
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EmergencyTypeHash;  // 0x18
    uint32_t m_FromBuildingHash;  // 0x1c
    uint32_t m_FromDistrictHash;  // 0x20
    uint32_t m_FromGreatPersonHash;  // 0x24
    uint32_t m_FromProjectHash;  // 0x28
    uint32_t m_ScoreSourceTypeHash;  // 0x2c
    int32_t m_ScoreAmount;  // 0x30
    String::Basic m_EmergencyType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_FromBuilding;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_FromDistrict;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_FromGreatPerson;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_FromProject;  // 0x80
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ScoreSourceType;  // 0x90
    bool m_AttackedEnemyCity;  // 0xa0
    bool m_FromAtWar;  // 0xa0
    bool m_FromBadCO2Footprint;  // 0xa0
    bool m_FromCO2Footprint;  // 0xa0
    bool m_FromFavor;  // 0xa0
    bool m_FromGold;  // 0xa0
    bool m_FromSacrificedUnitStrength;  // 0xa0
    bool m_KilledEnemyUnit;  // 0xa0
    bool m_MilitaryInEnemyTerritory;  // 0xa1
    bool m_ReligionAttackedEnemy;  // 0xa1
    bool m_ReligiousInEnemyTerritory;  // 0xa1
    bool m_ReligiousUnitsInEnemyTerritory;  // 0xa1
    bool m_SpreadReligion;  // 0xa1
};

} // namespace xp2::GameCore::Definition
