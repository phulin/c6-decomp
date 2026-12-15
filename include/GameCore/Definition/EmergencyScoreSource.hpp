#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyScoreSource : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_FromBuildingHash{};
    std::uint32_t m_FromDistrictHash{};
    std::uint32_t m_FromGreatPersonHash{};
    std::uint32_t m_FromProjectHash{};
    std::uint32_t m_ScoreSourceTypeHash{};
    std::int32_t m_ScoreAmount{};
    std::string m_EmergencyType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_FromBuilding{};
    std::optional<std::string> m_FromDistrict{};
    std::optional<std::string> m_FromGreatPerson{};
    std::optional<std::string> m_FromProject{};
    std::optional<std::string> m_ScoreSourceType{};
    bool m_AttackedEnemyCity{};
    bool m_FromAtWar{};
    bool m_FromBadCO2Footprint{};
    bool m_FromCO2Footprint{};
    bool m_FromFavor{};
    bool m_FromGold{};
    bool m_FromSacrificedUnitStrength{};
    bool m_KilledEnemyUnit{};
    bool m_MilitaryInEnemyTerritory{};
    bool m_ReligionAttackedEnemy{};
    bool m_ReligiousInEnemyTerritory{};
    bool m_ReligiousUnitsInEnemyTerritory{};
    bool m_SpreadReligion{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetIsAttackedEnemyCity(bool attackedEnemyCity);
    void SetIsFromAtWar(bool fromAtWar);
    void SetIsFromBadCO2Footprint(bool fromBadCO2Footprint);
    void SetIsFromCO2Footprint(bool fromCO2Footprint);
    void SetIsFromFavor(bool fromFavor);
    void SetIsFromGold(bool fromGold);
    void SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength);
    void SetIsKilledEnemyUnit(bool killedEnemyUnit);
    void SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory);
    void SetIsReligionAttackedEnemy(bool religionAttackedEnemy);
    void SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory);
    void SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory);
    void SetScoreAmount(std::int32_t scoreAmount);
    void SetIsSpreadReligion(bool spreadReligion);

    [[nodiscard]] const char* GetFromProject() const;
    [[nodiscard]] bool IsAttackedEnemyCity() const;

    [[nodiscard]] const char* GetFromBuilding() const;
    [[nodiscard]] const char* GetFromDistrict() const;
    [[nodiscard]] const char* GetFromGreatPerson() const;
    [[nodiscard]] bool IsFromAtWar() const;
    [[nodiscard]] bool IsFromBadCO2Footprint() const;
    [[nodiscard]] bool IsFromCO2Footprint() const;
    [[nodiscard]] bool IsFromFavor() const;
    [[nodiscard]] bool IsFromGold() const;
    [[nodiscard]] bool IsFromSacrificedUnitStrength() const;
    [[nodiscard]] bool IsKilledEnemyUnit() const;
    [[nodiscard]] bool IsMilitaryInEnemyTerritory() const;
    [[nodiscard]] bool IsReligionAttackedEnemy() const;
    [[nodiscard]] bool IsReligiousInEnemyTerritory() const;
    [[nodiscard]] bool IsReligiousUnitsInEnemyTerritory() const;

    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const;
    [[nodiscard]] std::uint32_t GetFromBuildingHash() const;
    [[nodiscard]] std::uint32_t GetFromDistrictHash() const;
    [[nodiscard]] std::uint32_t GetFromGreatPersonHash() const;
    [[nodiscard]] std::uint32_t GetFromProjectHash() const;
    [[nodiscard]] std::int32_t GetScoreAmount() const;

    void SetDescription(const char * description);
    void SetEmergencyType(const char * emergencyType);
    void SetFromBuilding(const char * fromBuilding);
    void SetFromDistrict(const char * fromDistrict);
    void SetFromGreatPerson(const char * fromGreatPerson);
    void SetFromProject(const char * fromProject);
    void SetScoreSourceType(const char * scoreSourceType);
    EmergencyScoreSource();
    ~EmergencyScoreSource() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetDescription() const;
};
}
