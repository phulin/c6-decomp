#include "EASTL/fixed_vector.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"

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

void HeroesManager::Update(const GameCore::Game::HeroesManager* pkGameHeroesManager, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGameHeroesManager, m_kValues);
    Fill(pkGameHeroesManager, m_kValues);
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"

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
