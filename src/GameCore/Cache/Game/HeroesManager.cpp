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

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x275aab0
HeroesManager::HeroesManager() {}

// Linux XP2 RVA 0x275aac0
HeroesManager::~HeroesManager() = default;

// Linux XP2 RVA 0x275aad0
void HeroesManager::Initialize(const GameCore::Game::HeroesManager* pkGameHeroesManager) {
    Fill(pkGameHeroesManager, m_kValues);
}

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

// Linux XP2 RVA 0x275ad20
void HeroesManager::Uninitialize() {}

// Linux XP2 RVA 0x275ad30
void HeroesManager::Update(const GameCore::Game::HeroesManager* pkGameHeroesManager, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGameHeroesManager, m_kValues);
    Fill(pkGameHeroesManager, m_kValues);
}

// Linux XP2 RVA 0x275ad60
void HeroesManager::Check(const GameCore::Game::HeroesManager* pkGameHeroesManager, const Values&) {
    Values kValues;
    Fill(pkGameHeroesManager, kValues);
}

// Linux XP2 RVA 0x275adb0
void HeroesManager::Update(const Values& kValues) { m_kValues = kValues; }

// Linux XP2 RVA 0x275ade0
bool HeroesManager::Values::operator==(const Values& rhs) const {
    return m_aHeroCache.size() == rhs.m_aHeroCache.size() &&
           m_aPlayerHeroesCache.size() == rhs.m_aPlayerHeroesCache.size();
}

// Linux XP2 RVA 0x275b060
HeroesManager::PlayerHeroesCacheData::PlayerHeroesCacheData() : eOriginBuildingType(static_cast<BuildingTypes>(-1)) {}

// Linux XP2 RVA 0x275b180
HeroesManager::PlayerHeroesCacheData::~PlayerHeroesCacheData() = default;

} // namespace GameCore::Cache::Game
