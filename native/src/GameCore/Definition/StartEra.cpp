#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e540
void StartEra::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x226edf0
StartEra::StartEra() = default;

// Linux XP2 RVA 0x2280590
// Linux XP2 RVA 0x22805c0
StartEra::~StartEra() = default;

// Linux XP2 RVA 0x2291af0
int32 StartEra::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226ee30
void StartEra::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x23065f0
void StartEra::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2306b20
uint32 StartEra::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x231e570
const char * StartEra::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x2b2c630
int32 StartEra::GetDistrictProductionRate() const {
    return m_DistrictProductionRate;
}

// Linux XP2 RVA 0x226ee40
void StartEra::SetDistrictProductionRate(int32 districtProductionRate) {
    m_DistrictProductionRate = districtProductionRate;
}

// Linux XP2 RVA 0x2965070
const char * StartEra::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x28e5c80
uint32 StartEra::GetEraTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x22180c0
void StartEra::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2b2c2d0
int32 StartEra::GetFaith() const {
    return m_Faith;
}

// Linux XP2 RVA 0x226ee50
void StartEra::SetFaith(int32 faith) {
    m_Faith = faith;
}

// Linux XP2 RVA 0x226ee60
void StartEra::SetIsFirstTurnCivicChange(bool firstTurnCivicChange) {
    m_FirstTurnCivicChange = firstTurnCivicChange;
}

// Linux XP2 RVA 0x2b2c2c0
int32 StartEra::GetGold() const {
    return m_Gold;
}

// Linux XP2 RVA 0x226ee70
void StartEra::SetGold(int32 gold) {
    m_Gold = gold;
}

// Linux XP2 RVA 0x2b2c610
int32 StartEra::GetGrowthRate() const {
    return m_GrowthRate;
}

// Linux XP2 RVA 0x226ee80
void StartEra::SetGrowthRate(int32 growthRate) {
    m_GrowthRate = growthRate;
}

// Linux XP2 RVA 0x2b2c600
bool StartEra::IsIgnoreGoodyHutTurn() const {
    return m_IgnoreGoodyHutTurn;
}

// Linux XP2 RVA 0x226ee90
void StartEra::SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn) {
    m_IgnoreGoodyHutTurn = ignoreGoodyHutTurn;
}

// Linux XP2 RVA 0x29d4480
bool StartEra::IsObsoleteReligion() const {
    return m_ObsoleteReligion;
}

// Linux XP2 RVA 0x226eea0
void StartEra::SetIsObsoleteReligion(bool obsoleteReligion) {
    m_ObsoleteReligion = obsoleteReligion;
}

// Linux XP2 RVA 0x2b2c620
int32 StartEra::GetProductionRate() const {
    return m_ProductionRate;
}

// Linux XP2 RVA 0x226eeb0
void StartEra::SetProductionRate(int32 productionRate) {
    m_ProductionRate = productionRate;
}

// Linux XP2 RVA 0x2b2c5d0
int32 StartEra::GetStartingAmenitiesCapital() const {
    return m_StartingAmenitiesCapital;
}

// Linux XP2 RVA 0x226eec0
void StartEra::SetStartingAmenitiesCapital(int32 startingAmenitiesCapital) {
    m_StartingAmenitiesCapital = startingAmenitiesCapital;
}

// Linux XP2 RVA 0x2b2c5e0
int32 StartEra::GetStartingAmenitiesOtherCities() const {
    return m_StartingAmenitiesOtherCities;
}

// Linux XP2 RVA 0x226eed0
void StartEra::SetStartingAmenitiesOtherCities(int32 startingAmenitiesOtherCities) {
    m_StartingAmenitiesOtherCities = startingAmenitiesOtherCities;
}

// Linux XP2 RVA 0x2b2c5b0
int32 StartEra::GetStartingHousingCapital() const {
    return m_StartingHousingCapital;
}

// Linux XP2 RVA 0x226eee0
void StartEra::SetStartingHousingCapital(int32 startingHousingCapital) {
    m_StartingHousingCapital = startingHousingCapital;
}

// Linux XP2 RVA 0x2b2c5c0
int32 StartEra::GetStartingHousingOtherCities() const {
    return m_StartingHousingOtherCities;
}

// Linux XP2 RVA 0x226eef0
void StartEra::SetStartingHousingOtherCities(int32 startingHousingOtherCities) {
    m_StartingHousingOtherCities = startingHousingOtherCities;
}

// Linux XP2 RVA 0x2b2c390
int32 StartEra::GetStartingMeleeStrengthMajor() const {
    return m_StartingMeleeStrengthMajor;
}

// Linux XP2 RVA 0x226ef00
void StartEra::SetStartingMeleeStrengthMajor(int32 startingMeleeStrengthMajor) {
    m_StartingMeleeStrengthMajor = startingMeleeStrengthMajor;
}

// Linux XP2 RVA 0x2b2c450
int32 StartEra::GetStartingMeleeStrengthMinor() const {
    return m_StartingMeleeStrengthMinor;
}

// Linux XP2 RVA 0x226ef10
void StartEra::SetStartingMeleeStrengthMinor(int32 startingMeleeStrengthMinor) {
    m_StartingMeleeStrengthMinor = startingMeleeStrengthMinor;
}

// Linux XP2 RVA 0x2b2c590
int32 StartEra::GetStartingPopulationCapital() const {
    return m_StartingPopulationCapital;
}

// Linux XP2 RVA 0x226ef20
void StartEra::SetStartingPopulationCapital(int32 startingPopulationCapital) {
    m_StartingPopulationCapital = startingPopulationCapital;
}

// Linux XP2 RVA 0x2b2c5a0
int32 StartEra::GetStartingPopulationOtherCities() const {
    return m_StartingPopulationOtherCities;
}

// Linux XP2 RVA 0x226ef30
void StartEra::SetStartingPopulationOtherCities(int32 startingPopulationOtherCities) {
    m_StartingPopulationOtherCities = startingPopulationOtherCities;
}

// Linux XP2 RVA 0x2b2c3a0
int32 StartEra::GetStartingRangedStrengthMajor() const {
    return m_StartingRangedStrengthMajor;
}

// Linux XP2 RVA 0x226ef40
void StartEra::SetStartingRangedStrengthMajor(int32 startingRangedStrengthMajor) {
    m_StartingRangedStrengthMajor = startingRangedStrengthMajor;
}

// Linux XP2 RVA 0x2b2c460
int32 StartEra::GetStartingRangedStrengthMinor() const {
    return m_StartingRangedStrengthMinor;
}

// Linux XP2 RVA 0x226ef50
void StartEra::SetStartingRangedStrengthMinor(int32 startingRangedStrengthMinor) {
    m_StartingRangedStrengthMinor = startingRangedStrengthMinor;
}

// Linux XP2 RVA 0x2b2c5f0
int32 StartEra::GetTiles() const {
    return m_Tiles;
}

// Linux XP2 RVA 0x226ef60
void StartEra::SetTiles(int32 tiles) {
    m_Tiles = tiles;
}

// Linux XP2 RVA 0x2965080
int32 StartEra::GetYear() const {
    return m_Year;
}

// Linux XP2 RVA 0x226ef70
void StartEra::SetYear(int32 year) {
    m_Year = year;
}

// Linux XP2 RVA 0x23210e0
void StartEra::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}

} // namespace GameCore::Definition
