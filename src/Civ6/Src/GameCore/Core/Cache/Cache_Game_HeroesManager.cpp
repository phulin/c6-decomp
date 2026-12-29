#include "EASTL/fixed_vector.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

void HeroesManager::Update(const GameCore::Game::HeroesManager* pkGameHeroesManager, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGameHeroesManager, m_kValues);
    Fill(pkGameHeroesManager, m_kValues);
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER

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

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x275aad0
void HeroesManager::Initialize(const GameCore::Game::HeroesManager* pkGameHeroesManager) {
    Fill(pkGameHeroesManager, m_kValues);
}

// Linux XP2 RVA 0x275ad20
void HeroesManager::Uninitialize() {}

// Linux XP2 RVA 0x275ad60
void HeroesManager::Check(const GameCore::Game::HeroesManager* pkGameHeroesManager, const Values&) {
    Values kValues;
    Fill(pkGameHeroesManager, kValues);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

HeroesManager::~HeroesManager() = default;

void HeroesManager::Update(const Values& kValues) { m_kValues = kValues; }

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

HeroesManager::HeroesManager() = default;

} // namespace GameCore::Cache::Game
