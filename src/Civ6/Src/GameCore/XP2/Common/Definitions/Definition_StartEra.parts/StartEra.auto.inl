#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEra.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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
