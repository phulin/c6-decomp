#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x265a630
inline HeroesManager::PlayerHeroesTrackingData::PlayerHeroesTrackingData()
    : ePlayer(PlayerTypes(-1)), iNumDiscovered(0), iNumClaimed(0), iNumRecalled(0) {}

// Linux XP2 RVA 0x265a680
inline HeroesManager::HeroTrackingData::HeroTrackingData()
    : eClass(HeroClassTypes(-1)), iNumDiscoveries(0), iNumAppearances(0), eClaimPlayer(PlayerTypes(-1)) {}

// Linux XP2 RVA 0x265a670
inline HeroesManager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() {}

// Linux XP2 RVA 0x265a700
inline HeroesManager::HeroTrackingData::~HeroTrackingData() {}

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
namespace GameCore::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline bool HeroesManager::IsActive() {
    const auto& capabilities = Capabilities::Manager::Get();
    return capabilities.HasCapability(0x82ef2304u) != false;
}
}
namespace GameCore::Game {
inline PlayerTypes HeroesManager::GetHeroClaimPlayer(const HeroClassTypes eHeroClassType) const {
    if (static_cast<int>(eHeroClassType) < 0)
        return PlayerTypes(-1);
    const auto& claimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(claimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return PlayerTypes(-1);
    return PlayerTypes(claimPlayers[static_cast<uint>(eHeroClassType)]);
}
}
namespace GameCore::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline HeroClassTypes HeroesManager::GetUnitHeroClassType(const UnitTypes eUnitType) {
    if (eUnitType == UnitTypes(-1))
        return HeroClassTypes(-1);
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
#ifdef _MSC_VER
    for (const auto* heroClass : heroClasses) {
#else
    const auto begin = heroClasses.begin();
    const auto end = heroClasses.end();
    for (auto it = begin; it != end; ++it) {
        const auto* heroClass = *it;
#endif
        const auto* unit = heroClass->GetUnitReference();
        if (unit && unit->GetCollectionIndex() == static_cast<uint>(eUnitType))
            return HeroClassTypes(heroClass->GetCollectionIndex());
    }
    return HeroClassTypes(-1);
}
}
namespace GameCore::Game {
inline UnitTypes HeroesManager::GetHeroClassUnitType(const HeroClassTypes eHeroClass) {
    if (eHeroClass == HeroClassTypes(-1))
        return UnitTypes(-1);
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    return heroClass ? UnitTypes(heroClass->GetUnitReference()->GetCollectionIndex()) : UnitTypes(-1);
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanResurrectKill(const Unit::Instance* pkHeroUnit, const Unit::Instance* pkVictimUnit) {
    if (!pkHeroUnit || !pkVictimUnit)
        return false;
    if (pkHeroUnit->GetDomain() != pkVictimUnit->GetDomain() ||
        pkVictimUnit->IsHero() || pkVictimUnit->IsGreatPerson())
        return false;
    const auto* pkUnitInfo = pkVictimUnit->GetDefinition();
    if (pkUnitInfo) {
        const auto* pkPromotionClass = pkUnitInfo->GetPromotionClassReference();
        if (pkPromotionClass) {
            const uint uiPromotionClassHash = pkPromotionClass->GetTypeHash();
            if (uiPromotionClassHash == 0xf3d8b4e2u || uiPromotionClassHash == 0x0d3ca786u)
                return false;
        }
    }
    return true;
}
}
namespace GameCore::Game {
inline void HeroesManager::SetHeroClaimPlayer(const HeroClassTypes eHeroClassType, const PlayerTypes ePlayerType) {
    if (static_cast<int>(eHeroClassType) < 0)
        return;
    const auto& oldClaimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(oldClaimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return;
    auto& claimPlayers = m_abHeroClaimPlayers.edit();
    claimPlayers[static_cast<uint>(eHeroClassType)] = static_cast<int>(ePlayerType);
    Player::Instance& player = Context::Globals::EditPlayer(ePlayerType);
    player.EditHeroes().RegisterClaimData(eHeroClassType);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnPlayerChangedEra(const PlayerTypes ePlayer, const EraTypes, const EraTypes) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(ePlayer))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnTechnologyResearched(Player::Instance* pkPlayer, const TechTypes) {
    if (pkPlayer)
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnDistrictConstructed(District::Instance* pkDistrict, bool) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(pkDistrict->GetOwner()))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnFindWonder(const PlayerTypes ePlayer, const FeatureTypes eNaturalWonderFeature, PlotCoord) {
    if (ePlayer == PlayerTypes(-1) || eNaturalWonderFeature == FeatureTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NaturalWonderAttemptDiscoverHero(eNaturalWonderFeature, false);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnFindNewContinent(const PlayerTypes ePlayer, const ContinentTypes eContinent) {
    if (ePlayer == PlayerTypes(-1) || eContinent == ContinentTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NewContinentAttemptDiscoverHero(eContinent, false);
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanAdvanceProject(const City::Instance& kCity, const ProjectTypes eProject,
                                      bool, City::Operations::ResultsType*) const {
    const HeroClassTypes eHeroClassType = GetProjectHeroClass(eProject);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    if (!IsAllowedToUse(kCity.GetOwner()) ||
        kCity.GetDynamicProperties().FindVariant(0x64a77ab9u))
        return false;
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClassType));
    if (!heroClass)
        return false;
    const auto* unit = heroClass->GetUnitReference();
    if (!unit)
        return false;
    const DomainTypes eDomain = Definition::Utility::NameToDomainType(unit->GetDomainHash());
    if (!kCity.CanBuildUnitsOfDomain(eDomain))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(kCity.GetOwner());
    if (player.IsAI()) {
        if (!player.GetHeroes().CanAIClaimHeroNow(eHeroClassType)) return false;
    }
    return true;
}
}
namespace GameCore::Game {
inline void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
}
}
namespace GameCore::Game {
inline bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}
}
namespace GameCore::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline const GameCore::Game::HeroesManager & HeroesManager::Get() {
    return *static_cast<const HeroesManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline GameCore::Game::HeroesManager & HeroesManager::Edit() {
    return *static_cast<HeroesManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline void HeroesManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}
}
namespace GameCore::Game {
inline void HeroesManager::LogEvent(HeroClassTypes eHeroClass, PlayerTypes ePlayer, ::String::Basic sEvent) const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x6f716dadu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %i, %s, %s", gameTurn, ePlayer, Localization::Lookup(name).toUTF8(), sEvent.c_str());
    log->MessageV(text.c_str());
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanStartCommand(const uint32 uiCommandHash, const Unit::Instance* pkUnit,
                                    const Unit::Commands::Command&, bool,
                                    Unit::Commands::ResultsType*) {
    if (!pkUnit || pkUnit->IsDelayedDeath())
        return false;
    if (pkUnit->IsHuman() && pkUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE)
        return false;
    const Unit::Hero& hero = pkUnit->GetHero();
    if (!hero.IsHero())
        return false;
    const auto* heroClass = hero.GetClassDefinition();
    for (const auto* command : Definitions::GetHeroClassUnitCommandDefinitions()) {
        if (command->GetUnitCommandTypeHash() != uiCommandHash ||
            command->GetHeroClassReference() != heroClass)
            continue;
        if (!command->IsPassive().IsValid())
            return true;
        return !command->IsPassive().Get();
    }
    return false;
}
}
namespace GameCore::Game {
inline void HeroesManager::OnCityConquered(const PlayerTypes, const City::Instance* pkCity) {
    if (!pkCity)
        return;
    RebuildValidHeroClasses();
    const auto* pkCityHeroClaimedProp = pkCity->GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!pkCityHeroClaimedProp)
        return;
    const HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(static_cast<int>(*pkCityHeroClaimedProp));
    if (eHeroClass == HeroClassTypes(-1))
        return;
    const PlayerTypes eHeroClaimPlayer = GetHeroClaimPlayer(eHeroClass);
    if (pkCity->GetOwner() != eHeroClaimPlayer)
        return;
    const Player::Instance* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(eHeroClaimPlayer);
    if (pkPlayer->GetHeroes().IsHeroUnitAlive(eHeroClass))
        return;
    const UnitTypes eUnitType = GetHeroClassUnitType(eHeroClass);
    if (pkCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType))
        return;
    City::Instance* pkEditCity = City::CManager::EditCity(pkCity->GetComponentID());
    pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, true);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnCityBuildingOverrideAdded(City::Instance& kCity, const BuildingTypes eOldBuilding,
                                                const BuildingTypes eNewBuilding) const {
    Localization::String szOldBuildingName;
    if (!kCity.EditBuildings().GetBuildingNameOverride(eOldBuilding, szOldBuildingName))
        return;
    const auto* pkCityHeroClaimedProp = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!pkCityHeroClaimedProp)
        return;
    const HeroClassTypes eCityHeroClaimed = static_cast<HeroClassTypes>(static_cast<int>(*pkCityHeroClaimedProp));
    if (eCityHeroClaimed == HeroClassTypes(-1))
        return;
    const auto* pkHeroInfo = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eCityHeroClaimed));
    const auto* pkNewBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eNewBuilding));
    Localization::String szBuildingName = Localization::Lookup("LOC_BUILDING_NAME_FOR_HERO");
    szBuildingName << pkNewBuildingInfo->GetName();
    szBuildingName << pkHeroInfo->GetName();
    kCity.EditBuildings().SetBuildingNameOverride(eNewBuilding, szBuildingName);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnPlayerGaveInfluenceToken(Player::Instance* pkFromPlayer,
                                               Player::Instance* pkToPlayer,
                                               int iTokensReceived) {
    if (pkFromPlayer && pkToPlayer && iTokensReceived > 0 && pkFromPlayer->IsMajor())
        pkFromPlayer->EditHeroes().InfluenceCityStateAttemptDiscoverHero(pkToPlayer, false);
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanTrain(const City::Instance& kCity, const UnitTypes eUnit,
                             const bool bIsExclusionTest,
                             City::Operations::ResultsType* pkResults) const {
    const HeroClassTypes eHeroClassType = GetUnitHeroClassType(eUnit);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    const PlayerTypes eClaimPlayer = GetHeroClaimPlayer(eHeroClassType);
    if (eClaimPlayer == PlayerTypes(-1))
        return false;
    const auto* claimedHero = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!claimedHero || static_cast<int>(*claimedHero) != static_cast<int>(eHeroClassType))
        return false;
    if (kCity.GetOwner() != eClaimPlayer || !kCity.GetGold().IsUnitFaithPurchaseEnabled(eUnit))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(eClaimPlayer);
    const EraTypes eCurrentEra = player.GetHeroes().GetCurrentEra();
    const EraTypes eLastAppearanceEra = player.GetHeroes().GetHeroLastAppearanceEra(eHeroClassType);
    if (eLastAppearanceEra != EraTypes(-1) && eCurrentEra != EraTypes(-1) &&
        eCurrentEra == eLastAppearanceEra) {
        const bool bCanTrainNow = bIsExclusionTest;
        if (!bCanTrainNow && pkResults) {
            const Localization::String message =
                Localization::Lookup("LOC_CAN_TRAIN_FAILURE_SAME_ERA");
            Reporting::AddString(*pkResults, 0x87150719u, message);
        }
        return bCanTrainNow;
    }
    return true;
}
}
namespace GameCore::Game {
inline const GameCore::Game::Instance * HeroesManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline GameCore::Game::Instance * HeroesManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline HeroesManager::~HeroesManager() = default;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x269edc0
inline bool HeroesManager::IsHeroClassValid(const HeroClassTypes eHeroClassType) const {
    bool bIsHeroClassValid = false;
    if (eHeroClassType != HeroClassTypes(-1))
        bIsHeroClassValid = m_abValidHeroClasses.get()[static_cast<uint>(eHeroClassType)];
    return bIsHeroClassValid;
}

} // namespace GameCore::Game
