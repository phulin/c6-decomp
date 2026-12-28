#pragma once
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/CapabilityTypes/Types.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Eras.hpp"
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
inline void Achievements::OnUnitTakeDefenseDamage(const Unit::Instance*, PlayerTypes ePlayer, int iDamage) {
    if (CanUnlockAchievements() && iDamage >= 50) UnlockAchievement(ePlayer, "STK6_ACHIEVEMENT_05");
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
#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "EASTL/string.h"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Configuration/Game/MapAccess.inl"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClass.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Interfaces/IAchievements1.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "GameCore/Map/Plot/LandmassAccess.inl"
#include "GameCore/Map/Plot/RouteType.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/ReligionAccess.inl"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "MSVC2012.inl"
#include "Path/FixedBuffer.inl"
#include "RecycledIDContainer.inl"
#include "String/Buffer.inl"
#include "Types/Vector.inl"
#include "Types/VectorSize.inl"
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
