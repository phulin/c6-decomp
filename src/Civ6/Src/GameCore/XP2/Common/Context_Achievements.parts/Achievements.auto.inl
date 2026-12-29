#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
namespace GameCore::Context {
inline void Achievements::OnBarbarianTribeRaided(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}
}
namespace GameCore::Context {
inline void Achievements::OnBarbarianTribeHired(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer, UnitTypes eHiredUnit) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
    const auto tribe = Barbarian::Manager::Get().GetClansManager().GetUniqueUnitClaimTribe(eHiredUnit);
    if (tribe != -1 && tribe == pkTribe->GetTribeIndex()) UnlockAchievement(eByPlayer, "STK5_ACHIEVEMENT_06");
}
}
namespace GameCore::Context {
inline void Achievements::OnBarbarianTribeBribed(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}
}
namespace GameCore::Context {
inline void Achievements::OnBarbarianTribeIncited(Barbarian::Instance* pkTribe, PlayerTypes eByPlayer, PlayerTypes) {
    ClansMode_PlayerAllActionsAchievement(pkTribe, eByPlayer);
}
}
namespace GameCore::Context {
inline void Achievements::OnCityLostToDarkAge(const City::Instance* pkCity) {
    if (!Game::Capabilities::Manager::Get().HasCapability(static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES))) return;
    const auto owner = pkCity->GetOwner();
    if (owner == Globals::GetLocalPlayer() && Game::Eras::Get().HasDarkAge(owner)) {
        if (m_iPlayerCitiesLostInDarkAge++ >= 3) UnlockAchievement(owner, "STK3_ACHIEVEMENT_05");
    }
}
}
namespace GameCore::Context {
inline void Achievements::ClansMode_PlayerAllActionsAchievement(Barbarian::Instance* pkTribe, PlayerTypes ePlayer) {
    const auto stats = pkTribe->GetStats(ePlayer);
    if (stats.m_iRaidCount > 0 && stats.m_iHireCount > 0 && stats.m_iBribeCount > 0 && stats.m_iInciteCount > 0) {
        UnlockAchievement(ePlayer, "STK5_ACHIEVEMENT_08");
    }
}
}
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "EASTL/string.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/GameCore/Interfaces/IAchievements1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
namespace GameCore::Context {
inline void Achievements::OnBarbarianTribeUnitRansomed(Barbarian::Instance*, Unit::Instance*, PlayerTypes eByPlayer) {
    int ransoms = 0;
    for (const auto& tribe : Barbarian::Manager::Get().GetTribes()) {
        const auto stats = tribe.GetStats(eByPlayer);
        ransoms += stats.m_iRansomCount;
        if (ransoms >= 5) break;
    }
    if (ransoms >= 5) UnlockAchievement(eByPlayer, "STK5_ACHIEVEMENT_07");
}
}
namespace GameCore::Context {
inline bool Achievements::CheckIntegrity() {
    return m_Context && m_Started;
}
}
namespace GameCore::Context {
inline void Achievements::IncrementStatAchievement(PlayerTypes player, const char* stat, const char* achievement,
                                            int unlockThreshold, int progressDelta, int delta) {
    if (Globals::GetLocalPlayer() != player || !CanUnlockAchievements()) return;
    auto* utility = Globals::GetEngineUtility();
    if (!utility) return;
    auto* achievements = utility->GetAchievements();
    if (achievements) achievements->IncrementStat(stat, achievement, unlockThreshold, progressDelta, delta);
}
}
namespace GameCore::Context {
inline void Achievements::OnSpyGreatWorkHeist(PlayerTypes ePlayer, City::Instance*, bool bDetected) {
    if (!CanUnlockAchievements()) return;
    if (!bDetected) UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_4_10");
}
}
namespace GameCore::Context {
inline void Achievements::OnSpyNeutralizeGovernor(PlayerTypes ePlayer, City::Instance*, bool) {
    if (!CanUnlockAchievements()) return;
    if (IsRegularGame()) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_26");
}
}
namespace GameCore::Context {
inline void Achievements::OnPlayerGaveInfluenceToken(Player::Instance* pPlayer, Player::Instance* pPlayerMinor, int) {
    if (!CanUnlockAchievements()) return;
    if (pPlayerMinor->GetInfluence().GetSuzerain() == pPlayer->GetID()) {
        UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_23");
    }
}
}
namespace GameCore::Context {
inline void Achievements::OnUnitFormationChanged(const Unit::Instance* pUnit) {
    if (!CanUnlockAchievements()) return;
    const auto* formation = pUnit->GetFormation();
    if (formation && formation->GetUnitCount() >= 2) UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_4_13");
}
}
namespace GameCore::Context {
inline void Achievements::OnUnitNamed(Unit::Instance* pkUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_19");
}
}
namespace GameCore::Context {
inline void Achievements::OnPlayerDarkAgeChanged(PlayerTypes ePlayer, bool) {
    if (Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
        Globals::GetLocalPlayer() == ePlayer) {
        m_iPlayerCitiesLostInDarkAge = 0;
    }
}
}
namespace GameCore::Context {
inline void Achievements::OnCommemorationBegun(CommemorationTypes, PlayerTypes ePlayer) {
    if (!IsRegularGame() || !CanUnlockAchievements() || ePlayer == PlayerTypes::NO_PLAYER) return;
    Globals::GetGame();
    if (Game::Eras::Get().HasHeroicGoldenAge(ePlayer)) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_35");
}
}
