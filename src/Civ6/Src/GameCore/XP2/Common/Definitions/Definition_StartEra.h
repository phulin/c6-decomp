#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class StartEra final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_DistrictProductionRate;
    int32 m_Faith;
    int32 m_Gold;
    int32 m_GrowthRate;
    int32 m_ProductionRate;
    int32 m_StartingAmenitiesCapital;
    int32 m_StartingAmenitiesOtherCities;
    int32 m_StartingHousingCapital;
    int32 m_StartingHousingOtherCities;
    int32 m_StartingMeleeStrengthMajor;
    int32 m_StartingMeleeStrengthMinor;
    int32 m_StartingPopulationCapital;
    int32 m_StartingPopulationOtherCities;
    int32 m_StartingRangedStrengthMajor;
    int32 m_StartingRangedStrengthMinor;
    int32 m_Tiles;
    int32 m_Year;
    ::String::Basic m_EraType;
    bool m_FirstTurnCivicChange : 1;
    bool m_IgnoreGoodyHutTurn : 1;
    bool m_ObsoleteReligion : 1;
    const GameCore::Definition::Era * m_EraReference;
public:
    // XP2 declaration 0x226edf0
    StartEra() = default;
    // XP2 declaration 0x2280590
    // XP2 declaration 0x22805c0
    StartEra(const GameCore::Definition::StartEra &);
    StartEra(GameCore::Definition::StartEra &&);
    GameCore::Definition::StartEra & operator=(const GameCore::Definition::StartEra &);
    GameCore::Definition::StartEra & operator=(GameCore::Definition::StartEra &&);
    // XP2 declaration 0x2291af0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226ee30
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23065f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2306b20
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e570
    const char * GetTypeName() const;
    // XP2 declaration 0x2b2c630
    int32 GetDistrictProductionRate() const;
    // XP2 declaration 0x226ee40
    void SetDistrictProductionRate(int32 districtProductionRate);
    // XP2 declaration 0x2965070
    const char * GetEraType() const;
    // XP2 declaration 0x28e5c80
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x22180c0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2b2c2d0
    int32 GetFaith() const;
    // XP2 declaration 0x226ee50
    void SetFaith(int32 faith);
    bool IsFirstTurnCivicChange() const;
    // XP2 declaration 0x226ee60
    void SetIsFirstTurnCivicChange(bool firstTurnCivicChange);
    // XP2 declaration 0x2b2c2c0
    int32 GetGold() const;
    // XP2 declaration 0x226ee70
    void SetGold(int32 gold);
    // XP2 declaration 0x2b2c610
    int32 GetGrowthRate() const;
    // XP2 declaration 0x226ee80
    void SetGrowthRate(int32 growthRate);
    // XP2 declaration 0x2b2c600
    bool IsIgnoreGoodyHutTurn() const;
    // XP2 declaration 0x226ee90
    void SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn);
    // XP2 declaration 0x29d4480
    bool IsObsoleteReligion() const;
    // XP2 declaration 0x226eea0
    void SetIsObsoleteReligion(bool obsoleteReligion);
    // XP2 declaration 0x2b2c620
    int32 GetProductionRate() const;
    // XP2 declaration 0x226eeb0
    void SetProductionRate(int32 productionRate);
    // XP2 declaration 0x2b2c5d0
    int32 GetStartingAmenitiesCapital() const;
    // XP2 declaration 0x226eec0
    void SetStartingAmenitiesCapital(int32 startingAmenitiesCapital);
    // XP2 declaration 0x2b2c5e0
    int32 GetStartingAmenitiesOtherCities() const;
    // XP2 declaration 0x226eed0
    void SetStartingAmenitiesOtherCities(int32 startingAmenitiesOtherCities);
    // XP2 declaration 0x2b2c5b0
    int32 GetStartingHousingCapital() const;
    // XP2 declaration 0x226eee0
    void SetStartingHousingCapital(int32 startingHousingCapital);
    // XP2 declaration 0x2b2c5c0
    int32 GetStartingHousingOtherCities() const;
    // XP2 declaration 0x226eef0
    void SetStartingHousingOtherCities(int32 startingHousingOtherCities);
    // XP2 declaration 0x2b2c390
    int32 GetStartingMeleeStrengthMajor() const;
    // XP2 declaration 0x226ef00
    void SetStartingMeleeStrengthMajor(int32 startingMeleeStrengthMajor);
    // XP2 declaration 0x2b2c450
    int32 GetStartingMeleeStrengthMinor() const;
    // XP2 declaration 0x226ef10
    void SetStartingMeleeStrengthMinor(int32 startingMeleeStrengthMinor);
    // XP2 declaration 0x2b2c590
    int32 GetStartingPopulationCapital() const;
    // XP2 declaration 0x226ef20
    void SetStartingPopulationCapital(int32 startingPopulationCapital);
    // XP2 declaration 0x2b2c5a0
    int32 GetStartingPopulationOtherCities() const;
    // XP2 declaration 0x226ef30
    void SetStartingPopulationOtherCities(int32 startingPopulationOtherCities);
    // XP2 declaration 0x2b2c3a0
    int32 GetStartingRangedStrengthMajor() const;
    // XP2 declaration 0x226ef40
    void SetStartingRangedStrengthMajor(int32 startingRangedStrengthMajor);
    // XP2 declaration 0x2b2c460
    int32 GetStartingRangedStrengthMinor() const;
    // XP2 declaration 0x226ef50
    void SetStartingRangedStrengthMinor(int32 startingRangedStrengthMinor);
    // XP2 declaration 0x2b2c5f0
    int32 GetTiles() const;
    // XP2 declaration 0x226ef60
    void SetTiles(int32 tiles);
    // XP2 declaration 0x2965080
    int32 GetYear() const;
    // XP2 declaration 0x226ef70
    void SetYear(int32 year);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23210e0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e540
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartEra; }

namespace GameCore::Definition {

class StartEraCollectionBuilder {
public:
    // XP2 declaration 0x2218100
    static GameCore::Definition::StartEra * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22183c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22183d0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x29d4480
inline bool StartEra::IsObsoleteReligion() const {
    return m_ObsoleteReligion;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void StartEra::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void StartEra::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void StartEra::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 StartEra::GetTypeHash() const {
    return m_EraTypeHash;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetDistrictProductionRate() const {
    return m_DistrictProductionRate;
}
}
namespace GameCore::Definition {
inline void StartEra::SetDistrictProductionRate(int32 districtProductionRate) {
    m_DistrictProductionRate = districtProductionRate;
}
}
namespace GameCore::Definition {
inline const char * StartEra::GetEraType() const {
    return m_EraType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 StartEra::GetEraTypeHash() const {
    return m_EraTypeHash;
}
}

namespace GameCore::Definition {
inline int32 StartEra::GetFaith() const {
    return m_Faith;
}
}
namespace GameCore::Definition {
inline void StartEra::SetFaith(int32 faith) {
    m_Faith = faith;
}
}
namespace GameCore::Definition {
inline void StartEra::SetIsFirstTurnCivicChange(bool firstTurnCivicChange) {
    m_FirstTurnCivicChange = firstTurnCivicChange;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetGold() const {
    return m_Gold;
}
}
namespace GameCore::Definition {
inline void StartEra::SetGold(int32 gold) {
    m_Gold = gold;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetGrowthRate() const {
    return m_GrowthRate;
}
}
namespace GameCore::Definition {
inline void StartEra::SetGrowthRate(int32 growthRate) {
    m_GrowthRate = growthRate;
}
}
namespace GameCore::Definition {
inline bool StartEra::IsIgnoreGoodyHutTurn() const {
    return m_IgnoreGoodyHutTurn;
}
}
namespace GameCore::Definition {
inline void StartEra::SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn) {
    m_IgnoreGoodyHutTurn = ignoreGoodyHutTurn;
}
}
namespace GameCore::Definition {
inline void StartEra::SetIsObsoleteReligion(bool obsoleteReligion) {
    m_ObsoleteReligion = obsoleteReligion;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetProductionRate() const {
    return m_ProductionRate;
}
}
namespace GameCore::Definition {
inline void StartEra::SetProductionRate(int32 productionRate) {
    m_ProductionRate = productionRate;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingAmenitiesCapital() const {
    return m_StartingAmenitiesCapital;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingAmenitiesCapital(int32 startingAmenitiesCapital) {
    m_StartingAmenitiesCapital = startingAmenitiesCapital;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingAmenitiesOtherCities() const {
    return m_StartingAmenitiesOtherCities;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingAmenitiesOtherCities(int32 startingAmenitiesOtherCities) {
    m_StartingAmenitiesOtherCities = startingAmenitiesOtherCities;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingHousingCapital() const {
    return m_StartingHousingCapital;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingHousingCapital(int32 startingHousingCapital) {
    m_StartingHousingCapital = startingHousingCapital;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingHousingOtherCities() const {
    return m_StartingHousingOtherCities;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingHousingOtherCities(int32 startingHousingOtherCities) {
    m_StartingHousingOtherCities = startingHousingOtherCities;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingMeleeStrengthMajor() const {
    return m_StartingMeleeStrengthMajor;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingMeleeStrengthMajor(int32 startingMeleeStrengthMajor) {
    m_StartingMeleeStrengthMajor = startingMeleeStrengthMajor;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingMeleeStrengthMinor() const {
    return m_StartingMeleeStrengthMinor;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingMeleeStrengthMinor(int32 startingMeleeStrengthMinor) {
    m_StartingMeleeStrengthMinor = startingMeleeStrengthMinor;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingPopulationCapital() const {
    return m_StartingPopulationCapital;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingPopulationCapital(int32 startingPopulationCapital) {
    m_StartingPopulationCapital = startingPopulationCapital;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingPopulationOtherCities() const {
    return m_StartingPopulationOtherCities;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingPopulationOtherCities(int32 startingPopulationOtherCities) {
    m_StartingPopulationOtherCities = startingPopulationOtherCities;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingRangedStrengthMajor() const {
    return m_StartingRangedStrengthMajor;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingRangedStrengthMajor(int32 startingRangedStrengthMajor) {
    m_StartingRangedStrengthMajor = startingRangedStrengthMajor;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetStartingRangedStrengthMinor() const {
    return m_StartingRangedStrengthMinor;
}
}
namespace GameCore::Definition {
inline void StartEra::SetStartingRangedStrengthMinor(int32 startingRangedStrengthMinor) {
    m_StartingRangedStrengthMinor = startingRangedStrengthMinor;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetTiles() const {
    return m_Tiles;
}
}
namespace GameCore::Definition {
inline void StartEra::SetTiles(int32 tiles) {
    m_Tiles = tiles;
}
}
namespace GameCore::Definition {
inline int32 StartEra::GetYear() const {
    return m_Year;
}
}
namespace GameCore::Definition {
inline void StartEra::SetYear(int32 year) {
    m_Year = year;
}
}
namespace GameCore::Definition {
inline void StartEra::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e570
inline const char * StartEra::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211b30
void ResolveReferences_StartEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartEraCollection & startEra, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition
