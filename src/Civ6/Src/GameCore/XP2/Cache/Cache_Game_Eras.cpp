#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include <EASTL/vector.h>

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Game {

namespace Reflection = GameCore::GameEras::Reflection;

} // namespace GameCore::Cache::Game

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x274a1f0
bool Eras::Values::operator==(const GameCore::Cache::Game::Eras::Values & rhs) const {
    return m_kVariants == rhs.m_kVariants;
}

// Linux XP2 RVA 0x274a220
void Eras::Initialize(const GameCore::Game::Eras * pkEras, bool bInitializeChildObjects) {
    Fill(pkEras, m_kValues, ::GameCore::Cache::FullCopy);
}

Eras::Eras() = default;

Eras::~Eras() = default;

} // namespace GameCore::Cache::Game

// Linux XP2 RVA 0x274aad0
void GameCore::Cache::Game::Eras::Uninitialize() {
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x274aae0
void Eras::Update(const GameCore::Game::Eras * pkEras, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkEras, m_kValues);
    Fill(pkEras, m_kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x274ab70
void Eras::Update(const GameCore::Cache::GameEras::EventStream::Entry & kEventEntry) {
    m_kValues = kEventEntry.m_kValues;
}

// Linux XP2 RVA 0x274ab80
GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_kValues.m_kVariants.m_eCurrentEra;
}

// Linux XP2 RVA 0x274abb0
int Eras::GetCurrentEraMaximumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMaximumEndTurn;
}

// Linux XP2 RVA 0x274abc0
int Eras::GetCurrentEraNumPlayersMoreAdvanced() const {
    return m_kValues.m_kVariants.m_iCurrentEraNumPlayersMoreAdvanced;
}

// Linux XP2 RVA 0x274abd0
int Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    return m_kValues.m_kVariants.m_iCurrentEraNumPlayersAsOrLessAdvanced;
}

// Linux XP2 RVA 0x274abe0
int Eras::GetNextEraCountdown() const {
    return m_kValues.m_kVariants.m_iNextEraCountdown;
}

// Linux XP2 RVA 0x274abf0
bool Eras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_abCurrentGoldenAges.size())) return false;
    return v.m_abCurrentGoldenAges[index];
}

// Linux XP2 RVA 0x274ac30
bool Eras::HasHeroicGoldenAge(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_abCurrentHeroicGoldenAges.size())) return false;
    return v.m_abCurrentHeroicGoldenAges[index];
}

// Linux XP2 RVA 0x274ac70
bool Eras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_abCurrentDarkAges.size())) return false;
    return v.m_abCurrentDarkAges[index];
}

// Linux XP2 RVA 0x274acb0
void Eras::GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> & vChoices) const {
    vChoices.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerChoices.size())) return;
    vChoices = v.m_akCurrentPlayerChoices[index].vCommemorateOptions;
}

// Linux XP2 RVA 0x274ad00
void Eras::GetPlayerComplimentChoices(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vChoices) const {
    vChoices.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerChoices.size())) return;
    vChoices = v.m_akCurrentPlayerChoices[index].vComplimentOptions;
}

// Linux XP2 RVA 0x274ad50
int Eras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerScores.size())) return 0;
    unsigned total = 0;
    for (int score : v.m_akCurrentPlayerScores[index].vEraScores) total += score;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x274adc0
int Eras::GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    unsigned total = 0;
    for (int score : v.m_akPreviousPlayerScores[index].vEraScores) total += score;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x274ae30
void Eras::GetPlayerCurrentEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const {
    vScores.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerScores.size())) return;
    vScores = v.m_akCurrentPlayerScores[index].vEraScores;
}

// Linux XP2 RVA 0x274ae80
int Eras::GetPlayerCurrentEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerTechBoost;
}

// Linux XP2 RVA 0x274aec0
int Eras::GetPlayerCurrentEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCivicBoost;
}

// Linux XP2 RVA 0x274af00
int Eras::GetPlayerCurrentEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCurrentTech;
}

// Linux XP2 RVA 0x274af40
int Eras::GetPlayerCurrentEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCurrentCivic;
}

// Linux XP2 RVA 0x274af80
int Eras::GetPlayerCurrentEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCityReligionConversion;
}

// Linux XP2 RVA 0x274afc0
int Eras::GetPlayerCurrentEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerDistrictConstructed;
}

// Linux XP2 RVA 0x274b000
int Eras::GetPlayerCurrentEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCorpsKilled;
}

// Linux XP2 RVA 0x274b040
int Eras::GetPlayerCurrentEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerArmyKilled;
}

// Linux XP2 RVA 0x274b080
int Eras::GetPlayerCurrentEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerTradeRouteCompleted;
}

// Linux XP2 RVA 0x274b0c0
int Eras::GetPlayerCurrentEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerContinentDiscovered;
}

// Linux XP2 RVA 0x274b100
int Eras::GetPlayerCurrentEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerNaturalWonderDiscovered;
}

// Linux XP2 RVA 0x274b140
int Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerNonBarbarianUnitSeaKilled;
}

// Linux XP2 RVA 0x274b180
int Eras::GetPlayerCurrentEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerScienceBuildingConstructed;
}

// Linux XP2 RVA 0x274b1c0
int Eras::GetPlayerCurrentEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCultureBuildingConstructed;
}

// Linux XP2 RVA 0x274b200
int Eras::GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerAerodromeBuildingConstructed;
}

// Linux XP2 RVA 0x274b240
int Eras::GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerIndustrialBuildingConstructed;
}

// Linux XP2 RVA 0x274b280
int Eras::GetPlayerCurrentEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerSpySuccessfulMission;
}

// Linux XP2 RVA 0x274b2c0
int Eras::GetPlayerCurrentEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerArtifactExtracted;
}

// Linux XP2 RVA 0x274b300
int Eras::GetPlayerCurrentEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerGreatPersonEarned;
}

// Linux XP2 RVA 0x274b340
int Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerNonBarbarianUnitKilledByGDR;
}

// Linux XP2 RVA 0x274b380
int Eras::GetPlayerCurrentEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerUnitPromotionEarned;
}

// Linux XP2 RVA 0x274b3c0
void Eras::GetPlayerPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const {
    vScores.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return;
    vScores = v.m_akPreviousPlayerScores[index].vEraScores;
}

// Linux XP2 RVA 0x274b410
int Eras::GetPlayerPreviousEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerTechBoost;
}

// Linux XP2 RVA 0x274b450
int Eras::GetPlayerPreviousEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCivicBoost;
}

// Linux XP2 RVA 0x274b490
int Eras::GetPlayerPreviousEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCurrentTech;
}

// Linux XP2 RVA 0x274b4d0
int Eras::GetPlayerPreviousEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCurrentCivic;
}

// Linux XP2 RVA 0x274b510
int Eras::GetPlayerPreviousEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCityReligionConversion;
}

// Linux XP2 RVA 0x274b550
int Eras::GetPlayerPreviousEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerDistrictConstructed;
}

// Linux XP2 RVA 0x274b590
int Eras::GetPlayerPreviousEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCorpsKilled;
}

// Linux XP2 RVA 0x274b5d0
int Eras::GetPlayerPreviousEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerArmyKilled;
}

// Linux XP2 RVA 0x274b610
int Eras::GetPlayerPreviousEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerTradeRouteCompleted;
}

// Linux XP2 RVA 0x274b650
int Eras::GetPlayerPreviousEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerContinentDiscovered;
}

// Linux XP2 RVA 0x274b690
int Eras::GetPlayerPreviousEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerNaturalWonderDiscovered;
}

// Linux XP2 RVA 0x274b6d0
int Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerNonBarbarianUnitSeaKilled;
}

// Linux XP2 RVA 0x274b710
int Eras::GetPlayerPreviousEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerScienceBuildingConstructed;
}

// Linux XP2 RVA 0x274b750
int Eras::GetPlayerPreviousEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCultureBuildingConstructed;
}

// Linux XP2 RVA 0x274b790
int Eras::GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerAerodromeBuildingConstructed;
}

// Linux XP2 RVA 0x274b7d0
int Eras::GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerIndustrialBuildingConstructed;
}

// Linux XP2 RVA 0x274b810
int Eras::GetPlayerPreviousEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerSpySuccessfulMission;
}

// Linux XP2 RVA 0x274b850
int Eras::GetPlayerPreviousEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerArtifactExtracted;
}

// Linux XP2 RVA 0x274b890
int Eras::GetPlayerPreviousEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerGreatPersonEarned;
}

// Linux XP2 RVA 0x274b8d0
int Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerNonBarbarianUnitKilledByGDR;
}

// Linux XP2 RVA 0x274b910
int Eras::GetPlayerPreviousEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerUnitPromotionEarned;
}

// Linux XP2 RVA 0x274b950
void Eras::GetPlayerPreviousPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const {
    vScores.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPreviousPlayerScores.size())) return;
    vScores = v.m_akPreviousPreviousPlayerScores[index].vEraScores;
}

// Linux XP2 RVA 0x274b9a0
void Eras::GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> & vCommemorations) const {
    vCommemorations.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerChoices.size())) return;
    vCommemorations = v.m_akCurrentPlayerChoices[index].vActiveCommemorations;
}

// Linux XP2 RVA 0x274b9f0
int Eras::GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerChoices.size())) return 0;
    return v.m_akCurrentPlayerChoices[index].iNumAllowedCommemorations;
}

// Linux XP2 RVA 0x274ba30
int Eras::GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerThresholds.size())) return 10;
    return v.m_akCurrentPlayerThresholds[index].iGoldenAgeThreshold;
}

// Linux XP2 RVA 0x274ba70
int Eras::GetPlayerGoldenAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerThresholds.size())) return 10;
    return v.m_akCurrentPlayerThresholds[index].iGoldenAgeBaseThreshold;
}

// Linux XP2 RVA 0x274bab0
int Eras::GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerThresholds.size())) return 0;
    return v.m_akCurrentPlayerThresholds[index].iDarkAgeThreshold;
}

// Linux XP2 RVA 0x274baf0
int Eras::GetPlayerDarkAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerThresholds.size())) return 0;
    return v.m_akCurrentPlayerThresholds[index].iDarkAgeBaseThreshold;
}

// Linux XP2 RVA 0x274bb30
int Eras::GetPlayerThresholdBaseline(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerThresholds.size())) return 0;
    return v.m_akCurrentPlayerThresholds[index].iBaseline;
}

// Linux XP2 RVA 0x274bb70
void Eras::GetPlayerThresholdShifts(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vShifts) const {
    vShifts.clear();
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerThresholds.size())) return;
    vShifts = v.m_akCurrentPlayerThresholds[index].vThresholdShifts;
}

// Linux XP2 RVA 0x274bbc0
int Eras::GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerThresholds.size())) return 10;
    return v.m_akPreviousPlayerThresholds[index].iGoldenAgeThreshold;
}

// Linux XP2 RVA 0x274bc00
int Eras::GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerThresholds.size())) return 0;
    return v.m_akPreviousPlayerThresholds[index].iDarkAgeThreshold;
}

// Linux XP2 RVA 0x274bc40
bool Eras::IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_abAlwaysAllowCommemorationQuest.size())) return false;
    return v.m_abAlwaysAllowCommemorationQuest[index];
}

// Linux XP2 RVA 0x274bc80
GameCore::EraTypes Eras::GetFinalEra() const {
    return m_kValues.m_kVariants.m_eFinalEra;
}

// Linux XP2 RVA 0x274a230
void Eras::Fill(const GameCore::Game::Eras* pkEras, Values& kValues, bool bUpdateChildObjects) {
    if (pkEras != nullptr) {
        kValues.m_kVariants.m_eCurrentEra = pkEras->m_eCurrentGameEra.get();
        kValues.m_kVariants.m_iCurrentEraStartTurn = pkEras->GetCurrentEraStartTurn();
        kValues.m_kVariants.m_iCurrentEraMinimumEndTurn = pkEras->GetCurrentEraMinimumEndTurn();
        kValues.m_kVariants.m_iCurrentEraMaximumEndTurn = pkEras->GetCurrentEraMaximumEndTurn();
        kValues.m_kVariants.m_iCurrentEraNumPlayersMoreAdvanced = pkEras->GetCurrentEraNumPlayersMoreAdvanced();
        kValues.m_kVariants.m_iCurrentEraNumPlayersAsOrLessAdvanced = pkEras->GetCurrentEraNumPlayersAsOrLessAdvanced();
        kValues.m_kVariants.m_iNextEraCountdown = pkEras->m_iNextEraCountdown.get();
        uint uiCacheSize = kValues.m_kVariants.m_abCurrentGoldenAges.size();
        uint uiGameCoreSize = pkEras->m_vCurrentGoldenAges.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            kValues.m_kVariants.m_abCurrentGoldenAges[uiIndex] = (uiIndex < uiGameCoreSize) ? pkEras->m_vCurrentGoldenAges.get()[uiIndex] : false;
        }
        uiCacheSize = kValues.m_kVariants.m_abCurrentHeroicGoldenAges.size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            const GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(uiIndex);
            kValues.m_kVariants.m_abCurrentHeroicGoldenAges[uiIndex] = pkEras->HasHeroicGoldenAge(ePlayer);
        }
        uiCacheSize = kValues.m_kVariants.m_abCurrentDarkAges.size();
        uiGameCoreSize = pkEras->m_vCurrentDarkAges.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            kValues.m_kVariants.m_abCurrentDarkAges[uiIndex] = (uiIndex < uiGameCoreSize) ? pkEras->m_vCurrentDarkAges.get()[uiIndex] : false;
        }
        uiCacheSize = kValues.m_kVariants.m_akCurrentPlayerScores.size();
        uiGameCoreSize = pkEras->m_vCurrentScores.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            Reflection::PlayerScores1 kCacheScores;
            if (uiIndex < uiGameCoreSize) {
                const auto& kGameCoreScores = pkEras->m_vCurrentScores.get()[uiIndex];
                kCacheScores.vEraScores = kGameCoreScores.vEraScores;
                kCacheScores.iEraScorePerTechBoost = kGameCoreScores.iEraScorePerTechBoost;
                kCacheScores.iEraScorePerCivicBoost = kGameCoreScores.iEraScorePerCivicBoost;
                kCacheScores.iEraScorePerCurrentTech = kGameCoreScores.iEraScorePerCurrentTech;
                kCacheScores.iEraScorePerCurrentCivic = kGameCoreScores.iEraScorePerCurrentCivic;
                kCacheScores.iEraScorePerCityReligionConversion = kGameCoreScores.iEraScorePerCityReligionConversion;
                kCacheScores.iEraScorePerDistrictConstructed = kGameCoreScores.iEraScorePerDistrictConstructed;
                kCacheScores.iEraScorePerCorpsKilled = kGameCoreScores.iEraScorePerCorpsKilled;
                kCacheScores.iEraScorePerArmyKilled = kGameCoreScores.iEraScorePerArmyKilled;
                kCacheScores.iEraScorePerTradeRouteCompleted = kGameCoreScores.iEraScorePerTradeRouteCompleted;
                kCacheScores.iEraScorePerContinentDiscovered = kGameCoreScores.iEraScorePerContinentDiscovered;
                kCacheScores.iEraScorePerNaturalWonderDiscovered = kGameCoreScores.iEraScorePerNaturalWonderDiscovered;
                kCacheScores.iEraScorePerNonBarbarianUnitSeaKilled = kGameCoreScores.iEraScorePerNonBarbarianUnitSeaKilled;
                kCacheScores.iEraScorePerScienceBuildingConstructed = kGameCoreScores.iEraScorePerScienceBuildingConstructed;
                kCacheScores.iEraScorePerCultureBuildingConstructed = kGameCoreScores.iEraScorePerCultureBuildingConstructed;
                kCacheScores.iEraScorePerAerodromeBuildingConstructed = kGameCoreScores.iEraScorePerScienceBuildingConstructed;
                kCacheScores.iEraScorePerIndustrialBuildingConstructed = kGameCoreScores.iEraScorePerIndustrialBuildingConstructed;
                kCacheScores.iEraScorePerSpySuccessfulMission = kGameCoreScores.iEraScorePerSpySuccessfulMission;
                kCacheScores.iEraScorePerArtifactExtracted = kGameCoreScores.iEraScorePerArtifactExtracted;
                kCacheScores.iEraScorePerGreatPersonEarned = kGameCoreScores.iEraScorePerGreatPersonEarned;
                kCacheScores.iEraScorePerNonBarbarianUnitKilledByGDR = kGameCoreScores.iEraScorePerNonBarbarianUnitKilledByGDR;
                kCacheScores.iEraScorePerUnitPromotionEarned = kGameCoreScores.iEraScorePerUnitPromotionEarned;
            }
            kValues.m_kVariants.m_akCurrentPlayerScores[uiIndex] = kCacheScores;
        }
        uiCacheSize = kValues.m_kVariants.m_akPreviousPlayerScores.size();
        uiGameCoreSize = pkEras->m_vPreviousScores.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            Reflection::PlayerScores1 kCacheScores;
            if (uiIndex < uiGameCoreSize) {
                const auto& kGameCoreScores = pkEras->m_vPreviousScores.get()[uiIndex];
                kCacheScores.vEraScores = kGameCoreScores.vEraScores;
                kCacheScores.iEraScorePerTechBoost = kGameCoreScores.iEraScorePerTechBoost;
                kCacheScores.iEraScorePerCivicBoost = kGameCoreScores.iEraScorePerCivicBoost;
                kCacheScores.iEraScorePerCurrentTech = kGameCoreScores.iEraScorePerCurrentTech;
                kCacheScores.iEraScorePerCurrentCivic = kGameCoreScores.iEraScorePerCurrentCivic;
                kCacheScores.iEraScorePerCityReligionConversion = kGameCoreScores.iEraScorePerCityReligionConversion;
                kCacheScores.iEraScorePerDistrictConstructed = kGameCoreScores.iEraScorePerDistrictConstructed;
                kCacheScores.iEraScorePerCorpsKilled = kGameCoreScores.iEraScorePerCorpsKilled;
                kCacheScores.iEraScorePerArmyKilled = kGameCoreScores.iEraScorePerArmyKilled;
                kCacheScores.iEraScorePerTradeRouteCompleted = kGameCoreScores.iEraScorePerTradeRouteCompleted;
                kCacheScores.iEraScorePerContinentDiscovered = kGameCoreScores.iEraScorePerContinentDiscovered;
                kCacheScores.iEraScorePerNaturalWonderDiscovered = kGameCoreScores.iEraScorePerNaturalWonderDiscovered;
                kCacheScores.iEraScorePerNonBarbarianUnitSeaKilled = kGameCoreScores.iEraScorePerNonBarbarianUnitSeaKilled;
                kCacheScores.iEraScorePerScienceBuildingConstructed = kGameCoreScores.iEraScorePerScienceBuildingConstructed;
                kCacheScores.iEraScorePerCultureBuildingConstructed = kGameCoreScores.iEraScorePerCultureBuildingConstructed;
                kCacheScores.iEraScorePerAerodromeBuildingConstructed = kGameCoreScores.iEraScorePerAerodromeBuildingConstructed;
                kCacheScores.iEraScorePerIndustrialBuildingConstructed = kGameCoreScores.iEraScorePerIndustrialBuildingConstructed;
                kCacheScores.iEraScorePerSpySuccessfulMission = kGameCoreScores.iEraScorePerSpySuccessfulMission;
                kCacheScores.iEraScorePerArtifactExtracted = kGameCoreScores.iEraScorePerArtifactExtracted;
                kCacheScores.iEraScorePerGreatPersonEarned = kGameCoreScores.iEraScorePerGreatPersonEarned;
                kCacheScores.iEraScorePerNonBarbarianUnitKilledByGDR = kGameCoreScores.iEraScorePerNonBarbarianUnitKilledByGDR;
                kCacheScores.iEraScorePerUnitPromotionEarned = kGameCoreScores.iEraScorePerUnitPromotionEarned;
            }
            kValues.m_kVariants.m_akPreviousPlayerScores[uiIndex] = kCacheScores;
        }
        uiCacheSize = kValues.m_kVariants.m_akPreviousPreviousPlayerScores.size();
        uiGameCoreSize = pkEras->m_vPreviousPreviousScores.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            Reflection::PlayerScores1 kCacheScores;
            if (uiIndex < uiGameCoreSize) {
                const auto& kGameCoreScores = pkEras->m_vPreviousPreviousScores.get()[uiIndex];
                kCacheScores.vEraScores = kGameCoreScores.vEraScores;
                kCacheScores.iEraScorePerTechBoost = kGameCoreScores.iEraScorePerTechBoost;
                kCacheScores.iEraScorePerCivicBoost = kGameCoreScores.iEraScorePerCivicBoost;
                kCacheScores.iEraScorePerCurrentTech = kGameCoreScores.iEraScorePerCurrentTech;
                kCacheScores.iEraScorePerCurrentCivic = kGameCoreScores.iEraScorePerCurrentCivic;
                kCacheScores.iEraScorePerCityReligionConversion = kGameCoreScores.iEraScorePerCityReligionConversion;
                kCacheScores.iEraScorePerDistrictConstructed = kGameCoreScores.iEraScorePerDistrictConstructed;
                kCacheScores.iEraScorePerCorpsKilled = kGameCoreScores.iEraScorePerCorpsKilled;
                kCacheScores.iEraScorePerArmyKilled = kGameCoreScores.iEraScorePerArmyKilled;
                kCacheScores.iEraScorePerTradeRouteCompleted = kGameCoreScores.iEraScorePerTradeRouteCompleted;
                kCacheScores.iEraScorePerContinentDiscovered = kGameCoreScores.iEraScorePerContinentDiscovered;
                kCacheScores.iEraScorePerNaturalWonderDiscovered = kGameCoreScores.iEraScorePerNaturalWonderDiscovered;
                kCacheScores.iEraScorePerNonBarbarianUnitSeaKilled = kGameCoreScores.iEraScorePerNonBarbarianUnitSeaKilled;
                kCacheScores.iEraScorePerScienceBuildingConstructed = kGameCoreScores.iEraScorePerScienceBuildingConstructed;
                kCacheScores.iEraScorePerCultureBuildingConstructed = kGameCoreScores.iEraScorePerCultureBuildingConstructed;
                kCacheScores.iEraScorePerAerodromeBuildingConstructed = kGameCoreScores.iEraScorePerAerodromeBuildingConstructed;
                kCacheScores.iEraScorePerIndustrialBuildingConstructed = kGameCoreScores.iEraScorePerIndustrialBuildingConstructed;
                kCacheScores.iEraScorePerSpySuccessfulMission = kGameCoreScores.iEraScorePerSpySuccessfulMission;
                kCacheScores.iEraScorePerArtifactExtracted = kGameCoreScores.iEraScorePerArtifactExtracted;
                kCacheScores.iEraScorePerGreatPersonEarned = kGameCoreScores.iEraScorePerGreatPersonEarned;
                kCacheScores.iEraScorePerNonBarbarianUnitKilledByGDR = kGameCoreScores.iEraScorePerNonBarbarianUnitKilledByGDR;
                kCacheScores.iEraScorePerUnitPromotionEarned = kGameCoreScores.iEraScorePerUnitPromotionEarned;
            }
            kValues.m_kVariants.m_akPreviousPreviousPlayerScores[uiIndex] = kCacheScores;
        }
        uiCacheSize = kValues.m_kVariants.m_akCurrentPlayerChoices.size();
        uiGameCoreSize = pkEras->m_vCurrentChoices.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            Reflection::PlayerChoices1 kCacheChoices;
            if (uiIndex < uiGameCoreSize) {
                const auto& kGameCoreChoices = pkEras->m_vCurrentChoices.get()[uiIndex];
                kCacheChoices.vCommemorateOptions = kGameCoreChoices.vCommemorateOptions;
                kCacheChoices.vComplimentOptions = kGameCoreChoices.vComplimentOptions;
                kCacheChoices.vActiveCommemorations = kGameCoreChoices.vActiveCommemorations;
                kCacheChoices.iNumAllowedCommemorations = kGameCoreChoices.iNumAllowedCommemorations;
            }
            kValues.m_kVariants.m_akCurrentPlayerChoices[uiIndex] = kCacheChoices;
        }
        uiCacheSize = kValues.m_kVariants.m_akCurrentPlayerThresholds.size();
        uiGameCoreSize = pkEras->m_vCurrentThresholds.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            Reflection::PlayerThresholds1 kCacheThresholds;
            if (uiIndex < uiGameCoreSize) {
                const auto& kGameCoreThresholds = pkEras->m_vCurrentThresholds.get()[uiIndex];
                kCacheThresholds.iGoldenAgeThreshold = kGameCoreThresholds.GetGoldenAgeThreshold();
                kCacheThresholds.iDarkAgeThreshold = kGameCoreThresholds.GetDarkAgeThreshold();
                kCacheThresholds.iGoldenAgeBaseThreshold = kGameCoreThresholds.iGoldenAgeBaseThreshold;
                kCacheThresholds.iDarkAgeBaseThreshold = kGameCoreThresholds.iDarkAgeBaseThreshold;
                kCacheThresholds.iBaseline = kGameCoreThresholds.GetBaseline();
                kCacheThresholds.vThresholdShifts = kGameCoreThresholds.vThresholdShifts;
            }
            kValues.m_kVariants.m_akCurrentPlayerThresholds[uiIndex] = kCacheThresholds;
        }
        uiCacheSize = kValues.m_kVariants.m_akPreviousPlayerThresholds.size();
        uiGameCoreSize = pkEras->m_vPreviousThresholds.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            Reflection::PlayerThresholds1 kCacheThresholds;
            if (uiIndex < uiGameCoreSize) {
                const auto& kGameCoreThresholds = pkEras->m_vPreviousThresholds.get()[uiIndex];
                kCacheThresholds.iGoldenAgeThreshold = kGameCoreThresholds.GetGoldenAgeThreshold();
                kCacheThresholds.iDarkAgeThreshold = kGameCoreThresholds.GetDarkAgeThreshold();
                kCacheThresholds.iGoldenAgeBaseThreshold = kGameCoreThresholds.iGoldenAgeBaseThreshold;
                kCacheThresholds.iDarkAgeBaseThreshold = kGameCoreThresholds.iDarkAgeBaseThreshold;
                kCacheThresholds.iBaseline = kGameCoreThresholds.GetBaseline();
                kCacheThresholds.vThresholdShifts = kGameCoreThresholds.vThresholdShifts;
            }
            kValues.m_kVariants.m_akPreviousPlayerThresholds[uiIndex] = kCacheThresholds;
        }
        uiCacheSize = kValues.m_kVariants.m_abAlwaysAllowCommemorationQuest.size();
        uiGameCoreSize = pkEras->m_vAlwaysAllowCommemorationQuestCounts.get().size();
        for (uint uiIndex = 0; uiIndex < uiCacheSize; ++uiIndex) {
            if (uiIndex < uiGameCoreSize) {
                kValues.m_kVariants.m_abAlwaysAllowCommemorationQuest[uiIndex] = pkEras->m_vAlwaysAllowCommemorationQuestCounts.get()[uiIndex] > 0;
            }
        }
        kValues.m_kVariants.m_eFinalEra = GameCore::Rules::Era::Get().GetLastEra();
    }
}

// Linux XP2 RVA 0x274ab10
void Eras::Check(const GameCore::Game::Eras * pkEras, const GameCore::Cache::Game::Eras::Values & kValues) {
    Values scratch;
    Fill(pkEras, scratch, ::GameCore::Cache::FullCopy);
}

} // namespace GameCore::Cache::Game

#ifndef _MSC_VER
namespace GameCore::Cache::Game {

int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}

int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}

} // namespace GameCore::Cache::Game
#endif

#ifdef _MSC_VER
namespace GameCore::Cache::Game {

int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}

int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}

} // namespace GameCore::Cache::Game
#endif
