#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartEra : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22180c0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x226edf0
    StartEra();
    // XP2 declaration 0x226ee30
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226ee40
    void SetDistrictProductionRate(int32_t districtProductionRate);
    // XP2 declaration 0x226ee50
    void SetFaith(int32_t faith);
    // XP2 declaration 0x226ee60
    void SetIsFirstTurnCivicChange(bool firstTurnCivicChange);
    // XP2 declaration 0x226ee70
    void SetGold(int32_t gold);
    // XP2 declaration 0x226ee80
    void SetGrowthRate(int32_t growthRate);
    // XP2 declaration 0x226ee90
    void SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn);
    // XP2 declaration 0x226eea0
    void SetIsObsoleteReligion(bool obsoleteReligion);
    // XP2 declaration 0x226eeb0
    void SetProductionRate(int32_t productionRate);
    // XP2 declaration 0x226eec0
    void SetStartingAmenitiesCapital(int32_t startingAmenitiesCapital);
    // XP2 declaration 0x226eed0
    void SetStartingAmenitiesOtherCities(int32_t startingAmenitiesOtherCities);
    // XP2 declaration 0x226eee0
    void SetStartingHousingCapital(int32_t startingHousingCapital);
    // XP2 declaration 0x226eef0
    void SetStartingHousingOtherCities(int32_t startingHousingOtherCities);
    // XP2 declaration 0x226ef00
    void SetStartingMeleeStrengthMajor(int32_t startingMeleeStrengthMajor);
    // XP2 declaration 0x226ef10
    void SetStartingMeleeStrengthMinor(int32_t startingMeleeStrengthMinor);
    // XP2 declaration 0x226ef20
    void SetStartingPopulationCapital(int32_t startingPopulationCapital);
    // XP2 declaration 0x226ef30
    void SetStartingPopulationOtherCities(int32_t startingPopulationOtherCities);
    // XP2 declaration 0x226ef40
    void SetStartingRangedStrengthMajor(int32_t startingRangedStrengthMajor);
    // XP2 declaration 0x226ef50
    void SetStartingRangedStrengthMinor(int32_t startingRangedStrengthMinor);
    // XP2 declaration 0x226ef60
    void SetTiles(int32_t tiles);
    // XP2 declaration 0x226ef70
    void SetYear(int32_t year);
    // XP2 declaration 0x2280590
    // XP2 declaration 0x22805c0
    virtual ~StartEra();
    // XP2 declaration 0x2291af0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23065f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e540
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e570
    const char * GetTypeName() const;
    // XP2 declaration 0x23210e0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    int32_t m_DistrictProductionRate;  // 0x1c
    int32_t m_Faith;  // 0x20
    int32_t m_Gold;  // 0x24
    int32_t m_GrowthRate;  // 0x28
    int32_t m_ProductionRate;  // 0x2c
    int32_t m_StartingAmenitiesCapital;  // 0x30
    int32_t m_StartingAmenitiesOtherCities;  // 0x34
    int32_t m_StartingHousingCapital;  // 0x38
    int32_t m_StartingHousingOtherCities;  // 0x3c
    int32_t m_StartingMeleeStrengthMajor;  // 0x40
    int32_t m_StartingMeleeStrengthMinor;  // 0x44
    int32_t m_StartingPopulationCapital;  // 0x48
    int32_t m_StartingPopulationOtherCities;  // 0x4c
    int32_t m_StartingRangedStrengthMajor;  // 0x50
    int32_t m_StartingRangedStrengthMinor;  // 0x54
    int32_t m_Tiles;  // 0x58
    int32_t m_Year;  // 0x5c
    String::Basic m_EraType;  // 0x60
    bool m_FirstTurnCivicChange;  // 0x68
    bool m_IgnoreGoodyHutTurn;  // 0x68
    bool m_ObsoleteReligion;  // 0x68
    const GameCore::Definition::Era * m_EraReference;  // 0x70
};

} // namespace xp2::GameCore::Definition
