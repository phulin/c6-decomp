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
