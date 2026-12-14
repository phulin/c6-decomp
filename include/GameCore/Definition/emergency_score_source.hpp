#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyScoreSource : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ScoreSourceTypeHash{};
    bool m_SpreadReligion{};

    // Linux XP2 RVA 0x2290910
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2231df0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c7430
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22c7960
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ScoreSourceTypeHash; }
    // Linux XP2 RVA 0x2231e00
    void SetIsAttackedEnemyCity(bool attackedEnemyCity) { m_AttackedEnemyCity = attackedEnemyCity; }
    // Linux XP2 RVA 0x2231e20
    void SetIsFromAtWar(bool fromAtWar) { m_FromAtWar = fromAtWar; }
    // Linux XP2 RVA 0x2231e40
    void SetIsFromBadCO2Footprint(bool fromBadCO2Footprint) { m_FromBadCO2Footprint = fromBadCO2Footprint; }
    // Linux XP2 RVA 0x2231e60
    void SetIsFromCO2Footprint(bool fromCO2Footprint) { m_FromCO2Footprint = fromCO2Footprint; }
    // Linux XP2 RVA 0x2231e80
    void SetIsFromFavor(bool fromFavor) { m_FromFavor = fromFavor; }
    // Linux XP2 RVA 0x2231ea0
    void SetIsFromGold(bool fromGold) { m_FromGold = fromGold; }
    // Linux XP2 RVA 0x2231ec0
    void SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength) { m_FromSacrificedUnitStrength = fromSacrificedUnitStrength; }
    // Linux XP2 RVA 0x2231ee0
    void SetIsKilledEnemyUnit(bool killedEnemyUnit) { m_KilledEnemyUnit = killedEnemyUnit; }
    // Linux XP2 RVA 0x2231f00
    void SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory) { m_MilitaryInEnemyTerritory = militaryInEnemyTerritory; }
    // Linux XP2 RVA 0x2231f20
    void SetIsReligionAttackedEnemy(bool religionAttackedEnemy) { m_ReligionAttackedEnemy = religionAttackedEnemy; }
    // Linux XP2 RVA 0x2231f40
    void SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory) { m_ReligiousInEnemyTerritory = religiousInEnemyTerritory; }
    // Linux XP2 RVA 0x2231f60
    void SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory) { m_ReligiousUnitsInEnemyTerritory = religiousUnitsInEnemyTerritory; }
    // Linux XP2 RVA 0x2231f80
    void SetScoreAmount(std::int32_t scoreAmount) { m_ScoreAmount = scoreAmount; }
    // Linux XP2 RVA 0x2231f90
    void SetIsSpreadReligion(bool spreadReligion) { m_SpreadReligion = spreadReligion; }

    std::optional<std::string> m_FromProject{};
    bool m_AttackedEnemyCity{};

    // Linux XP2 RVA 0x29388c0
    [[nodiscard]] const char* GetFromProject() const { return m_FromProject ? m_FromProject->c_str() : nullptr; }
    // Linux XP2 RVA 0x2938920
    [[nodiscard]] bool IsAttackedEnemyCity() const { return m_AttackedEnemyCity; }

    std::optional<std::string> m_FromBuilding{};
    std::optional<std::string> m_FromDistrict{};
    std::optional<std::string> m_FromGreatPerson{};
    bool m_FromGold{};
    bool m_KilledEnemyUnit{};
    bool m_FromFavor{};
    bool m_FromCO2Footprint{};
    bool m_FromAtWar{};
    bool m_FromBadCO2Footprint{};
    bool m_FromSacrificedUnitStrength{};
    bool m_MilitaryInEnemyTerritory{};
    bool m_ReligiousUnitsInEnemyTerritory{};
    bool m_ReligionAttackedEnemy{};
    bool m_ReligiousInEnemyTerritory{};

    // Linux XP2 RVA 0x29389d0
    [[nodiscard]] const char* GetFromBuilding() const { return m_FromBuilding ? m_FromBuilding->c_str() : nullptr; }
    // Linux XP2 RVA 0x2938a00
    [[nodiscard]] const char* GetFromDistrict() const { return m_FromDistrict ? m_FromDistrict->c_str() : nullptr; }
    // Linux XP2 RVA 0x2938960
    [[nodiscard]] const char* GetFromGreatPerson() const { return m_FromGreatPerson ? m_FromGreatPerson->c_str() : nullptr; }
    // Linux XP2 RVA 0x2938a40
    [[nodiscard]] bool IsFromAtWar() const { return m_FromAtWar; }
    // Linux XP2 RVA 0x2938a50
    [[nodiscard]] bool IsFromBadCO2Footprint() const { return m_FromBadCO2Footprint; }
    // Linux XP2 RVA 0x2938950
    [[nodiscard]] bool IsFromCO2Footprint() const { return m_FromCO2Footprint; }
    // Linux XP2 RVA 0x2938940
    [[nodiscard]] bool IsFromFavor() const { return m_FromFavor; }
    // Linux XP2 RVA 0x206de10
    [[nodiscard]] bool IsFromGold() const { return m_FromGold; }
    // Linux XP2 RVA 0x2938a60
    [[nodiscard]] bool IsFromSacrificedUnitStrength() const { return m_FromSacrificedUnitStrength; }
    // Linux XP2 RVA 0x2938910
    [[nodiscard]] bool IsKilledEnemyUnit() const { return m_KilledEnemyUnit; }
    // Linux XP2 RVA 0x29388f0
    [[nodiscard]] bool IsMilitaryInEnemyTerritory() const { return m_MilitaryInEnemyTerritory; }
    // Linux XP2 RVA 0x2938930
    [[nodiscard]] bool IsReligionAttackedEnemy() const { return m_ReligionAttackedEnemy; }
    // Linux XP2 RVA 0x2938a30
    [[nodiscard]] bool IsReligiousInEnemyTerritory() const { return m_ReligiousInEnemyTerritory; }
    // Linux XP2 RVA 0x2938900
    [[nodiscard]] bool IsReligiousUnitsInEnemyTerritory() const { return m_ReligiousUnitsInEnemyTerritory; }

    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_FromBuildingHash{};
    std::uint32_t m_FromDistrictHash{};
    std::uint32_t m_FromGreatPersonHash{};
    std::uint32_t m_FromProjectHash{};
    std::int32_t m_ScoreAmount{};

    // Linux XP2 RVA 0x21d6100
    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }
    // Linux XP2 RVA 0x29393d0
    [[nodiscard]] std::uint32_t GetFromBuildingHash() const { return m_FromBuildingHash; }
    // Linux XP2 RVA 0x2939410
    [[nodiscard]] std::uint32_t GetFromDistrictHash() const { return m_FromDistrictHash; }
    // Linux XP2 RVA 0x29393c0
    [[nodiscard]] std::uint32_t GetFromGreatPersonHash() const { return m_FromGreatPersonHash; }
    // Linux XP2 RVA 0x2939310
    [[nodiscard]] std::uint32_t GetFromProjectHash() const { return m_FromProjectHash; }
    // Linux XP2 RVA 0x2939320
    [[nodiscard]] std::int32_t GetScoreAmount() const { return m_ScoreAmount; }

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
    static void Construct();
    // XP2 declaration 0x227b670
    // XP2 declaration 0x227b6d0
    void Destruct();
    // XP2 declaration 0x231bce0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bd10
    const char * GetTypeName() const;
    // XP2 declaration 0x272e9f0
    const char * GetDescription() const;
};
}
