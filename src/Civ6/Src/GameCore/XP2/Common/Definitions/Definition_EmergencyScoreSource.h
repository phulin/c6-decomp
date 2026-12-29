#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class EmergencyScoreSource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EmergencyTypeHash;
    uint32 m_FromBuildingHash;
    uint32 m_FromDistrictHash;
    uint32 m_FromGreatPersonHash;
    uint32 m_FromProjectHash;
    uint32 m_ScoreSourceTypeHash;
    int32 m_ScoreAmount;
    ::String::Basic m_EmergencyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_FromBuilding;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_FromDistrict;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_FromGreatPerson;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_FromProject;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ScoreSourceType;
    bool m_AttackedEnemyCity : 1;
    bool m_FromAtWar : 1;
    bool m_FromBadCO2Footprint : 1;
    bool m_FromCO2Footprint : 1;
    bool m_FromFavor : 1;
    bool m_FromGold : 1;
    bool m_FromSacrificedUnitStrength : 1;
    bool m_KilledEnemyUnit : 1;
    bool m_MilitaryInEnemyTerritory : 1;
    bool m_ReligionAttackedEnemy : 1;
    bool m_ReligiousInEnemyTerritory : 1;
    bool m_ReligiousUnitsInEnemyTerritory : 1;
    bool m_SpreadReligion : 1;
public:
    // XP2 declaration 0x2231cf0
    EmergencyScoreSource() = default;
    // XP2 declaration 0x227b670
    // XP2 declaration 0x227b6d0
    EmergencyScoreSource(const GameCore::Definition::EmergencyScoreSource &);
    EmergencyScoreSource(GameCore::Definition::EmergencyScoreSource &&);
    GameCore::Definition::EmergencyScoreSource & operator=(const GameCore::Definition::EmergencyScoreSource &);
    GameCore::Definition::EmergencyScoreSource & operator=(GameCore::Definition::EmergencyScoreSource &&);
    // XP2 declaration 0x2290910
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2231df0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c7430
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c7960
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bd10
    const char * GetTypeName() const;
    // XP2 declaration 0x2938920
    bool IsAttackedEnemyCity() const;
    // XP2 declaration 0x2231e00
    void SetIsAttackedEnemyCity(bool attackedEnemyCity);
    // XP2 declaration 0x272e9f0
    const char * GetDescription() const;
    // XP2 declaration 0x21f6ea0
    void SetDescription(const char * description);
    const char * GetEmergencyType() const;
    // XP2 declaration 0x21d6100
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6f00
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x2938a40
    bool IsFromAtWar() const;
    // XP2 declaration 0x2231e20
    void SetIsFromAtWar(bool fromAtWar);
    // XP2 declaration 0x2938a50
    bool IsFromBadCO2Footprint() const;
    // XP2 declaration 0x2231e40
    void SetIsFromBadCO2Footprint(bool fromBadCO2Footprint);
    // XP2 declaration 0x29389d0
    const char * GetFromBuilding() const;
    // XP2 declaration 0x29393d0
    uint32 GetFromBuildingHash() const;
    // XP2 declaration 0x21f6f40
    void SetFromBuilding(const char * fromBuilding);
    // XP2 declaration 0x2938950
    bool IsFromCO2Footprint() const;
    // XP2 declaration 0x2231e60
    void SetIsFromCO2Footprint(bool fromCO2Footprint);
    // XP2 declaration 0x2938a00
    const char * GetFromDistrict() const;
    // XP2 declaration 0x2939410
    uint32 GetFromDistrictHash() const;
    // XP2 declaration 0x21f6fc0
    void SetFromDistrict(const char * fromDistrict);
    // XP2 declaration 0x2938940
    bool IsFromFavor() const;
    // XP2 declaration 0x2231e80
    void SetIsFromFavor(bool fromFavor);
    // XP2 declaration 0x206de10
    bool IsFromGold() const;
    // XP2 declaration 0x2231ea0
    void SetIsFromGold(bool fromGold);
    // XP2 declaration 0x2938960
    const char * GetFromGreatPerson() const;
    // XP2 declaration 0x29393c0
    uint32 GetFromGreatPersonHash() const;
    // XP2 declaration 0x21f7040
    void SetFromGreatPerson(const char * fromGreatPerson);
    // XP2 declaration 0x29388c0
    const char * GetFromProject() const;
    // XP2 declaration 0x2939310
    uint32 GetFromProjectHash() const;
    // XP2 declaration 0x21f70c0
    void SetFromProject(const char * fromProject);
    // XP2 declaration 0x2938a60
    bool IsFromSacrificedUnitStrength() const;
    // XP2 declaration 0x2231ec0
    void SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength);
    // XP2 declaration 0x2938910
    bool IsKilledEnemyUnit() const;
    // XP2 declaration 0x2231ee0
    void SetIsKilledEnemyUnit(bool killedEnemyUnit);
    // XP2 declaration 0x29388f0
    bool IsMilitaryInEnemyTerritory() const;
    // XP2 declaration 0x2231f00
    void SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory);
    // XP2 declaration 0x2938930
    bool IsReligionAttackedEnemy() const;
    // XP2 declaration 0x2231f20
    void SetIsReligionAttackedEnemy(bool religionAttackedEnemy);
    // XP2 declaration 0x2938a30
    bool IsReligiousInEnemyTerritory() const;
    // XP2 declaration 0x2231f40
    void SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory);
    // XP2 declaration 0x2938900
    bool IsReligiousUnitsInEnemyTerritory() const;
    // XP2 declaration 0x2231f60
    void SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory);
    // XP2 declaration 0x2939320
    int32 GetScoreAmount() const;
    // XP2 declaration 0x2231f80
    void SetScoreAmount(int32 scoreAmount);
    const char * GetScoreSourceType() const;
    uint32 GetScoreSourceTypeHash() const;
    // XP2 declaration 0x21f7140
    void SetScoreSourceType(const char * scoreSourceType);
    bool IsSpreadReligion() const;
    // XP2 declaration 0x2231f90
    void SetIsSpreadReligion(bool spreadReligion);
    // XP2 declaration 0x231bce0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyScoreSource; }

namespace GameCore::Definition {

class EmergencyScoreSourceCollectionBuilder {
public:
    // XP2 declaration 0x21f71c0
    static GameCore::Definition::EmergencyScoreSource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7550
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7560
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline bool GameCore::Definition::EmergencyScoreSource::IsFromGold() const {
    return m_FromGold;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}
inline void GameCore::Definition::EmergencyScoreSource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsAttackedEnemyCity(bool attackedEnemyCity) {
    this->m_AttackedEnemyCity = attackedEnemyCity;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromAtWar(bool fromAtWar) {
    this->m_FromAtWar = fromAtWar;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromBadCO2Footprint(bool fromBadCO2Footprint) {
    this->m_FromBadCO2Footprint = fromBadCO2Footprint;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromCO2Footprint(bool fromCO2Footprint) {
    this->m_FromCO2Footprint = fromCO2Footprint;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromFavor(bool fromFavor) {
    this->m_FromFavor = fromFavor;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromGold(bool fromGold) {
    this->m_FromGold = fromGold;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength) {
    this->m_FromSacrificedUnitStrength = fromSacrificedUnitStrength;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsKilledEnemyUnit(bool killedEnemyUnit) {
    this->m_KilledEnemyUnit = killedEnemyUnit;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory) {
    this->m_MilitaryInEnemyTerritory = militaryInEnemyTerritory;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsReligionAttackedEnemy(bool religionAttackedEnemy) {
    this->m_ReligionAttackedEnemy = religionAttackedEnemy;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory) {
    this->m_ReligiousInEnemyTerritory = religiousInEnemyTerritory;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory) {
    this->m_ReligiousUnitsInEnemyTerritory = religiousUnitsInEnemyTerritory;
}
inline void GameCore::Definition::EmergencyScoreSource::SetScoreAmount(int32 scoreAmount) {
    this->m_ScoreAmount = scoreAmount;
}
inline void GameCore::Definition::EmergencyScoreSource::SetIsSpreadReligion(bool spreadReligion) {
    this->m_SpreadReligion = spreadReligion;
}
inline int32 GameCore::Definition::EmergencyScoreSource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyScoreSource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetTypeHash() const {
    return m_ScoreSourceTypeHash;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsMilitaryInEnemyTerritory() const {
    return m_MilitaryInEnemyTerritory;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsReligiousUnitsInEnemyTerritory() const {
    return m_ReligiousUnitsInEnemyTerritory;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsReligionAttackedEnemy() const {
    return m_ReligionAttackedEnemy;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromFavor() const {
    return m_FromFavor;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromCO2Footprint() const {
    return m_FromCO2Footprint;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsReligiousInEnemyTerritory() const {
    return m_ReligiousInEnemyTerritory;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromAtWar() const {
    return m_FromAtWar;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromBadCO2Footprint() const {
    return m_FromBadCO2Footprint;
}
inline bool GameCore::Definition::EmergencyScoreSource::IsFromSacrificedUnitStrength() const {
    return m_FromSacrificedUnitStrength;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromProjectHash() const {
    return m_FromProjectHash;
}
inline int32 GameCore::Definition::EmergencyScoreSource::GetScoreAmount() const {
    return m_ScoreAmount;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromGreatPersonHash() const {
    return m_FromGreatPersonHash;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromBuildingHash() const {
    return m_FromBuildingHash;
}
inline uint32 GameCore::Definition::EmergencyScoreSource::GetFromDistrictHash() const {
    return m_FromDistrictHash;
}

namespace GameCore::Definition {
inline void EmergencyScoreSource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromProject() const { return m_FromProject.IsValid() ? m_FromProject.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool EmergencyScoreSource::IsKilledEnemyUnit() const { return m_KilledEnemyUnit; }
}
namespace GameCore::Definition {
inline bool EmergencyScoreSource::IsAttackedEnemyCity() const { return m_AttackedEnemyCity; }
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromGreatPerson() const { return m_FromGreatPerson.IsValid() ? m_FromGreatPerson.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromBuilding() const { return m_FromBuilding.IsValid() ? m_FromBuilding.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSource::GetFromDistrict() const { return m_FromDistrict.IsValid() ? m_FromDistrict.Get().c_str() : nullptr; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bd10
inline const char * EmergencyScoreSource::GetTypeName() const {
    return m_ScoreSourceType ? m_ScoreSourceType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition
