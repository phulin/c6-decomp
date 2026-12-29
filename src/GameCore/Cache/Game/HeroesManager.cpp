#include "EASTL/fixed_vector.h"
#include "EASTL/vector.h"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Game/HeroesManager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Cache/Game/HeroesManager.cpp.h"

namespace GameCore::Cache::Game {







// Linux XP2 RVA 0x275aae0
void HeroesManager::Fill(const GameCore::Game::HeroesManager* pkGameHeroesManager, Values& kValues) {
    kValues.m_aHeroCache.clear();
    kValues.m_aPlayerHeroesCache.clear();
    if (!GameCore::Game::HeroesManager::IsActive()) return;

    const auto& kHeroClasses = Definitions::GetHeroClassDefinitions();
    for (const auto* pkHeroClass : kHeroClasses) {
        const HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(pkHeroClass->GetCollectionIndex());
        HeroCacheData kHero;
        kHero.eClaimingPlayer = pkGameHeroesManager->GetHeroClaimPlayer(eHeroClass);
        kHero.kOriginCityID = pkGameHeroesManager->GetHeroOriginCityID(eHeroClass);
        kValues.m_aHeroCache.push_back(kHero);
    }

    for (const auto* pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (!pkPlayer) continue;
        BuildingTypes eOriginBuilding = static_cast<BuildingTypes>(-1);
        for (const auto* pkHeroClass : kHeroClasses) {
            const auto* pkProject =
                Definitions::GetProjectDefinitions().Find(pkHeroClass->GetCreationProjectTypeHash());
            if (!pkProject) continue;
            if (const auto* pkBuilding = pkProject->GetRequiredBuildingReference()) {
                eOriginBuilding = pkPlayer->GetCities().GetBuildBuilding(
                    static_cast<BuildingTypes>(pkBuilding->GetCollectionIndex()));
                break;
            }
        }
        const auto& kHeroes = pkPlayer->GetHeroes();
        PlayerHeroesCacheData kPlayerHeroes;
        kPlayerHeroes.ePlayer = pkPlayer->GetID();
        kPlayerHeroes.abHeroesDiscovered = kHeroes.m_abHeroesDiscovered.get();
        kPlayerHeroes.eOriginBuildingType = eOriginBuilding;
        kValues.m_aPlayerHeroesCache.push_back(kPlayerHeroes);
    }
}









// Linux XP2 RVA 0x275ade0
bool HeroesManager::Values::operator==(const Values& rhs) const {
    return m_aHeroCache.size() == rhs.m_aHeroCache.size() &&
           m_aPlayerHeroesCache.size() == rhs.m_aPlayerHeroesCache.size();
}

// Linux XP2 RVA 0x275b060
HeroesManager::PlayerHeroesCacheData::PlayerHeroesCacheData() : eOriginBuildingType(static_cast<BuildingTypes>(-1)) {}


} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

void HeroesManager::Update(const GameCore::Game::HeroesManager* pkGameHeroesManager, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGameHeroesManager, m_kValues);
    Fill(pkGameHeroesManager, m_kValues);
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
#include "auto/GameCore/Game/HeroesManager.inl"

namespace GameCore::Cache::Game {

HeroClassTypes HeroesManager::GetUnitHeroClass(UnitTypes unit) const {
    if (unit == UnitTypes::NO_UNIT) return HeroClassTypes::NO_HERO_CLASS;
    return GameCore::Game::HeroesManager::Get().GetUnitHeroClassType(unit);
}

bool HeroesManager::IsHeroDiscovered(PlayerTypes player, HeroClassTypes hero) {
    if (player != PlayerTypes::NO_PLAYER && int(player) < int(m_kValues.m_aPlayerHeroesCache.size())) {
        const auto& data = m_kValues.m_aPlayerHeroesCache[uint(player)];
        if (hero != HeroClassTypes::NO_HERO_CLASS && int(hero) < int(data.abHeroesDiscovered.size()))
            return data.abHeroesDiscovered[uint(hero)];
    }
    return false;
}

PlayerTypes HeroesManager::GetHeroClaimPlayer(HeroClassTypes hero) {
    if (hero != HeroClassTypes::NO_HERO_CLASS && int(hero) < int(m_kValues.m_aHeroCache.size()))
        return m_kValues.m_aHeroCache[uint(hero)].eClaimingPlayer;
    return PlayerTypes::NO_PLAYER;
}

GameCore::Player::CityID HeroesManager::GetHeroOriginCityID(HeroClassTypes hero) const {
    if (hero != HeroClassTypes::NO_HERO_CLASS && int(hero) < int(m_kValues.m_aHeroCache.size()))
        return m_kValues.m_aHeroCache[uint(hero)].kOriginCityID;
    return GameCore::Player::CityID();
}

BuildingTypes HeroesManager::GetPlayerHeroOriginBuildingType(PlayerTypes player) const {
    if (player != PlayerTypes::NO_PLAYER && int(player) < int(m_kValues.m_aPlayerHeroesCache.size()))
        return m_kValues.m_aPlayerHeroesCache[uint(player)].eOriginBuildingType;
    return BuildingTypes(-1);
}

} // namespace GameCore::Cache::Game
#endif
