#pragma once
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/StartEra.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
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
inline void StartEra::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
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
inline void StartEra::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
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
