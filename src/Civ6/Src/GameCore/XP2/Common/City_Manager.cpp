#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Buildings_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28b93e0
void Manager::ChangeDamage(GameCore::District::Instance * pkDistrict, int iDamageDelta,
                           GameCore::DefenseTypes eDefenseType, GameCore::PlayerTypes eDamagedByWho) {
    if (pkDistrict) pkDistrict->ChangeDamage(eDefenseType, iDamageDelta, eDamagedByWho);
}

// Linux XP2 RVA 0x28b9400
void Manager::SetComplete(GameCore::District::Instance * pkDistrict, bool bState, bool bOriginalConstruction) {
    if (!pkDistrict) return;
    pkDistrict->SetComplete(bState, bOriginalConstruction);
    const auto * pkPlot = pkDistrict->GetPlot();
    const auto ePlayer = pkDistrict->GetOwner();
    auto * pkMap = Context::Globals::GetMap();
    const auto eRoute = pkMap->GetRouteBuilder().GetBestRouteToBuild(pkPlot, ePlayer, static_cast<UnitTypes>(-1));
    if (eRoute == static_cast<RouteTypes>(-1)) return;
    if (!Context::Globals::GetMap()->GetRouteBuilder().CanHaveRoute(pkPlot, eRoute)) return;
    Context::Globals::GetPlayer(pkDistrict->GetOwner());
    auto & kEditMap = *Context::Globals::EditMap();
    auto * pkEditPlot = kEditMap.EditPlot(pkPlot->GetIndex());
    Context::Globals::EditMap()->GetRouteBuilder().SetRouteType(pkEditPlot, eRoute, ePlayer);
}

// Linux XP2 RVA 0x28b94f0
void Manager::Heal(GameCore::City::Instance * pkCity) {
    const GameCore::City::Districts & kDistricts = pkCity->GetDistricts();
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator itr = kDistricts.Begin();
    while (itr != kDistricts.End()) {
        GameCore::District::Instance * pkDistrict = kPlayer.GetDistricts().Find(*itr);
        if (pkDistrict) {
            if (pkDistrict->IsBesieged()) {
                if (pkDistrict->IsCityCenter()) {
                    Context::Globals::GetGame()->GetSignals().OnCityBesieged.Dispatch(pkCity);
                    Localization::String szMessage;
                    Localization::String szSummary;
                    {
                        const Localization::String & szText = Localization::Lookup(
                            "LOC_NOTIFICATION_CITY_BESIEGED_BY_OTHER_PLAYER_MESSAGE");
                        szMessage = szText;
                    }
                    {
                        const Localization::String & szText = Localization::Lookup(
                            "LOC_NOTIFICATION_CITY_BESIEGED_BY_OTHER_PLAYER_SUMMARY");
                        szSummary = szText;
                    }
                    szSummary << pkCity->GetName();
                    GameCore::Reporting::Notification::Send(kPlayer.GetID(),
                        0x17ca2d2f,
                        pkCity->GetLocation(), szMessage, szSummary);
                }
            } else if (!kDistricts.IsContaminated(pkDistrict->GetType()) && !pkDistrict->IsPillaged()) {
                const int iHeal = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
                pkDistrict->ChangeDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629), -iHeal,
                                         static_cast<GameCore::PlayerTypes>(-1));
            }
        }
        ++itr;
    }
}

// Linux XP2 RVA 0x28b9740
GameCore::Unit::Instance * Manager::CreateUnit(GameCore::City::Instance * pkCity,
                                               GameCore::UnitTypes eUnitType,
                                               const GameCore::PlotCoord & kLocation,
                                               GameCore::MilitaryFormationTypes eMilitaryFormation,
                                               bool bAllowUniqueOverride) {
    if (!pkCity) return nullptr;
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
    if (bAllowUniqueOverride) eUnitType = kPlayer.GetUnits().GetBuildUnit(eUnitType);
    const GameCore::Definition::UnitReference pUnitInfo =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnitType));
    GameCore::Unit::Instance * pFirstUnit = nullptr;
    if (!pUnitInfo) return pFirstUnit;
    GameCore::PlotCoord spawnLocation(kLocation);
    uint uiTargetUnitMapLayer = GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(eUnitType);
    GameCore::DomainTypes eUnitDomain = GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
    const GameCore::Unit::Manager & kUnitManager = GameCore::Unit::Manager::Get();

    if (pUnitInfo->GetCombat() > 0) {
        const GameCore::City::Districts & kDistricts = pkCity->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it = kDistricts.Begin();
        while (it != kDistricts.End()) {
            GameCore::District::Instance * pDistrict = kDistricts.Find(*it);
            if (pDistrict && pDistrict->IsComplete()) {
                GameCore::DistrictTypes eDistrict = pDistrict->GetType();
                if (!kDistricts.IsOccupiedByEnemy(eDistrict) && pDistrict->GetMilitaryDomain() == eUnitDomain &&
                    !kDistricts.IsOccupiedByEnemy(pDistrict->GetType()) &&
                    !kDistricts.IsContaminated(pDistrict->GetType()) &&
                    !kDistricts.AreAllPillaged(pDistrict->GetType())) {
                    spawnLocation = pDistrict->GetPlot()->GetLocation();
                    if (!pUnitInfo->IsStackable()) {
                        const auto * pkMap = Context::Globals::GetMap();
                        const GameCore::Map::ComponentIDFixedVector & kUnits =
                            pkMap->GetUnits().GetUnits(spawnLocation, uiTargetUnitMapLayer);
                        bool bExistingDistrictUnit = false;
                        for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnits.begin();
                             itr != kUnits.end(); ++itr) {
                            const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                            GameCore::UnitTypes eDistrictUnit = pUnit->GetType();
                            if (kUnitManager.AreSameFormationClass(eUnitType, eDistrictUnit)) bExistingDistrictUnit = true;
                        }
                        if (bExistingDistrictUnit && (pkCity->GetPlot()->IsCoastalLand(-1) ||
                                                      eUnitDomain != DomainTypes::DOMAIN_SEA)) {
                            const GameCore::Map::ComponentIDFixedVector & kCityUnits =
                                pkMap->GetUnits().GetUnits(kLocation, uiTargetUnitMapLayer);
                            bool bExistingCityUnit = false;
                            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kCityUnits.begin();
                                 itr != kCityUnits.end(); ++itr) {
                                const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                                GameCore::UnitTypes eCityUnit = pUnit->GetType();
                                if (kUnitManager.AreSameFormationClass(eUnitType, eCityUnit)) bExistingCityUnit = true;
                            }
                            if (!bExistingCityUnit) spawnLocation = kLocation;
                        }
                    }
                }
            }
            ++it;
        }
    }

    bool bTrySpawnAtHolySite = false;
    GameCore::ReligionTypes eUnitReligion = ReligionTypes::NO_RELIGION;
    if (pUnitInfo->IsTrackReligion()) {
        bTrySpawnAtHolySite = true;
        eUnitReligion = pkCity->GetReligion().GetMajorityReligion();
        if (eUnitReligion == ReligionTypes::NO_RELIGION)
            eUnitReligion = kPlayer.GetReligion().GetReligionTypeCreated();
        if (eUnitReligion == ReligionTypes::NO_RELIGION)
            eUnitReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
        if (eUnitReligion == ReligionTypes::NO_RELIGION) return nullptr;
    }
    if (GameCore::Game::HeroesManager::Get().IsHeroUnitSpawnAtHolySite(eUnitType))
        bTrySpawnAtHolySite = true;
    if (bTrySpawnAtHolySite) {
        const GameCore::Definition::DistrictCollection & kDistrictDefs =
            GameCore::Definitions::GetDistrictDefinitions();
        const auto & kDistricts = pkCity->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it = kDistricts.Begin();
        while (it != kDistricts.End()) {
            GameCore::District::Instance * pDistrict = kDistricts.Find(*it);
            if (pDistrict && pDistrict->IsComplete()) {
                GameCore::DistrictTypes eDistrict = pDistrict->GetType();
                if (!kDistricts.IsOccupiedByEnemy(eDistrict) &&
                    !kDistricts.IsContaminated(pDistrict->GetType()) &&
                    !kDistricts.AreAllPillaged(pDistrict->GetType()) &&
                    kDistrictDefs.At(static_cast<uint>(pDistrict->GetType()))->IsAllowsHolyCity()) {
                    spawnLocation = pDistrict->GetPlot()->GetLocation();
                    if (!pUnitInfo->IsStackable()) {
                        const auto * pkMap = Context::Globals::GetMap();
                        const GameCore::Map::ComponentIDFixedVector & kUnits =
                            pkMap->GetUnits().GetUnits(spawnLocation, uiTargetUnitMapLayer);
                        for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnits.begin();
                             itr != kUnits.end(); ++itr) {
                            const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                            GameCore::UnitTypes eDistrictUnit = pUnit->GetType();
                            if (kUnitManager.AreSameFormationClass(eUnitType, eDistrictUnit)) {
                                spawnLocation = kLocation;
                                break;
                            }
                        }
                    }
                }
            }
            ++it;
        }
    }
    if (spawnLocation.IsValid()) {
        GameCore::Unit::InitializationParameters kUnitParams;
        kUnitParams.m_CityID = pkCity->GetComponentID();
        kUnitParams.m_eUnitTypeHash = pUnitInfo->GetTypeHash();
        pFirstUnit = GameCore::Unit::Manager::Edit().InitUnit(
            GameCore::Player::Manager::Edit().EditValidPlayer(pkCity->GetOwner()), PlotCoord(), kUnitParams);
        if (pFirstUnit) {
            pFirstUnit->SetMilitaryFormation(eMilitaryFormation);

            if (auto * pkDistrict = CManager::GetDistrictAt(spawnLocation)) {
                if (pkDistrict->IsComplete() && pFirstUnit->GetDomain() == DomainTypes::DOMAIN_AIR &&
                    pkDistrict->GetAirSlots() > 0) {
                    GameCore::ObjectPairing::Manager::GetInstance().AddChild(
                        pkDistrict->GetComponentID(), pFirstUnit->GetComponentID());
                }
            }
            if (pUnitInfo->IsTrackReligion()) {
                if (eUnitReligion == ReligionTypes::NO_RELIGION) return nullptr;
                pFirstUnit->EditReligion().SetReligionType(eUnitReligion);
                const int iExtraPromotions = pkCity->GetReligion().GetNumExtraPromotions();
                if (iExtraPromotions > 0)
                    pFirstUnit->EditExperience().ChangeStoredPromotions(
                        pkCity->GetReligion().GetNumExtraPromotions());
            }
            if (pUnitInfo->IsExtractsArtifacts()) {
                pFirstUnit->EditArchaeology().SetHomeCityID(pkCity->GetID());
                const auto & kPrereqBuildings = pUnitInfo->GetPrereqBuildingCollection();
                for (const GameCore::Definition::Building * const & prereqBuilding : kPrereqBuildings) {
                    if (prereqBuilding) {
                        pFirstUnit->EditArchaeology().SetHomeBuilding(
                            static_cast<GameCore::BuildingTypes>(prereqBuilding->GetCollectionIndex()));
                        break;
                    }
                }
            }
            GameCore::Unit::Placement::Set(pFirstUnit, spawnLocation, 1, 0);
            const GameCore::PlayerTypes owner = pkCity->GetOwner();
            if (owner != static_cast<GameCore::PlayerTypes>(-1) &&
                pkCity->GetOwner() <= static_cast<GameCore::PlayerTypes>(63))
                Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pFirstUnit, pkCity);
            kPlayer.EditStats().UnitConstructed(pFirstUnit);
            kPlayer.EditUnits().RecomputeCost(eUnitType);
        }
    }
    return pFirstUnit;
}

// Linux XP2 RVA 0x28ba120
int Manager::GetGameAverageCitySize() {
    int iTotalSize = 0;
    int iNumCities = 0;
    for (const auto * pkPlayer : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        const auto & kCities = pkPlayer->GetCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            ++iNumCities;
            iTotalSize += itrCity->GetPopulation();
            ++itrCity;
        }
    }
    if (iNumCities >= 1) return iTotalSize / iNumCities;
    return 0;
}

// Linux XP2 RVA 0x28ba200
int Manager::GetNumBuildings(GameCore::BuildingTypes eBuilding) {
    return GameCore::Game::Stats::Get().GetNumBuildingsBuilt(eBuilding);
}

// Linux XP2 RVA 0x28ba390
GameCore::City::Instance * Manager::Transfer(GameCore::City::Instance * pkCity,
                                             GameCore::PlayerTypes eNewOwner,
                                             GameCore::CityTransferTypes eTransferType) {
    // Linux XP2 RVA 0x28bc8a0
    // Linux XP2 RVA 0x28bc8e0
    struct DistrictEntry {
        GameCore::PlotCoord location;
        GameCore::DistrictTypes type;
        bool complete;
        bool pillaged;
        int garrisonDamage;
        int outerDamage;
        int cost;
        GameCore::Player::ComponentID id;
    };
    // Linux XP2 RVA 0x28bca70
    // Linux XP2 RVA 0x28bcac0
    struct ImprovementEntry {
        // Linux XP2 RVA 0x28bc950
        // XP2 fills the improvement type and pillage state after insertion.
        ImprovementEntry() {}

        GameCore::PlotCoord location;
        GameCore::ImprovementTypes type;
        GameCore::Player::ComponentID id;
        bool pillaged;
    };

    GameCore::Context::Globals::GetGame()->GetSignals().OnCityTransferred.Dispatch(
        pkCity, eNewOwner, eTransferType);
    GameCore::ObjectPairing::Manager & kObjPairingManager =
        GameCore::ObjectPairing::Manager::GetInstance();
    GameCore::Player::Instance & kNewOwner = GameCore::Context::Globals::GetPlayer(eNewOwner);
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    const GameCore::PlotCoord kLocation = pkCity->GetLocation();
    const GameCore::PlayerTypes ePrevOwner = pkCity->GetOwner();
    [[maybe_unused]] auto & kPreviousOwner = GameCore::Context::Globals::GetPlayer(ePrevOwner);
    const bool bWasCapital = pkCity->IsCapital();
    const bool bWasOriginalCapital = pkCity->IsOriginalCapital();
    const GameCore::PlayerTypes eOriginalOwner = pkCity->GetOriginalOwner();
    GameCore::City::GreatWorkBuildingArray kGreatWorks(pkCity->GetBuildings().GetGreatWorkBuildings());
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aMovedGreatWorks;
    GameCore::Map::CityPlots & kMapCityPlots = Context::Globals::EditMap()->GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(pkCity->GetComponentID(), kPlots);

    ::Types::Vector<DistrictEntry, ::Types::LinearAlloc::Default<1, 0> > kDistrictList;
    const GameCore::City::Districts & cityDistricts = pkCity->GetDistricts();
    kDistrictList.reserve(cityDistricts.GetList().size());
    for (const unsigned int & districtId : cityDistricts) {
        const GameCore::District::Instance * const & pkDistrict = cityDistricts.GetDistrictByID(districtId);
        if (pkDistrict->IsCityCenter() || !pkDistrict->IsComplete()) continue;
        if (pkDistrict->GetTypeHash() == 0x62f1b509 &&
            pkCity->GetBuildings().GetWonderAtLocation(
                kMap.GetPlotIndex(pkDistrict->GetLocation())) == static_cast<GameCore::BuildingTypes>(-1))
            continue;
        kDistrictList.push_back();
        kDistrictList.back().type = pkDistrict->GetType();
        kDistrictList.back().location = pkDistrict->GetLocation();
        kDistrictList.back().complete = pkDistrict->IsComplete();
        kDistrictList.back().pillaged = pkDistrict->IsPillaged();
        kDistrictList.back().garrisonDamage = pkDistrict->GetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629));
        kDistrictList.back().outerDamage = pkDistrict->GetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d));
        kDistrictList.back().cost = pkDistrict->GetCost();
        kDistrictList.back().id = pkDistrict->GetComponentID();
    }

    eastl::vector<ImprovementEntry, eastl::allocator> kImprovementList;
    for (int kCityPlot : kPlots) {
        GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(kCityPlot);
        if (pkPlot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1) ||
            pkPlot->GetImprovementOwner() != ePrevOwner) continue;
        kImprovementList.push_back();
        kImprovementList.back().location = pkPlot->GetLocation();
        kImprovementList.back().type = pkPlot->GetImprovementType();
        kImprovementList.back().pillaged = pkPlot->IsImprovementPillaged();
        kImprovementList.back().id = pkPlot->GetImprovementID();
        kMap.GetImprovementBuilder().SetImprovementType(
            pkPlot, static_cast<GameCore::ImprovementTypes>(-1),
            static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::DirectionTypes>(-1), false);
    }

    const Data::TypedVariantMap kOldCityProps(pkCity->GetDynamicProperties());
    const int oldPopulation = pkCity->GetPopulation();
    const GameCore::FixedPoint oldLoyalty(pkCity->GetCulturalIdentity().GetLoyalty());
    const int iCityCenterGarrisonDamage =
        pkCity->GetDistrict().GetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629));
    const int iCityCenterOuterDefenseDamage =
        pkCity->GetDistrict().GetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d));
    GameCore::City::Buildings kTempBuildings(pkCity->GetBuildings());
    GameCore::City::Religion kTempReligion(pkCity->GetReligion());
    const GameCore::City::PlayerIdentityPresenceList kIdentitiesBeforeTransfer(
        pkCity->GetCulturalIdentity().m_aIdentitiesPresent.get());

    const GameCore::Map::Plot::Instance * pkPlot = pkCity->GetPlot();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    bool bConverted = false;
    for (int iI = 0; iI < 6 && !bConverted; ++iI) {
        const GameCore::Map::Plot::Instance * pAdjacentPlot = pkMap->GetAdjacentPlot(
            pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI));
        if (!pAdjacentPlot) continue;
        const GameCore::Map::UnitContainer & kUnits = Context::Globals::GetMap()->GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
            const GameCore::Map::ComponentIDFixedVector & kUnitList =
                kUnits.GetUnitsByIndex(pAdjacentPlot->GetLocation(), iLayerIndex);
            for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                if (!itr->IsValid()) continue;
                const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                if (!pUnit->IsDominantOnConquer()) continue;
                const GameCore::ReligionTypes eReligion = kNewOwner.GetReligion().GetReligionInMajorityOfCities();
                const GameCore::FixedPoint xReligiousPressure =
                    kTempReligion.PressureNeededForMajority(eReligion) * GameCore::FixedPoint(2);
                kTempReligion.AddReligiousPressure(
                    static_cast<GameCore::City::ReligiousFollowerChangeReason>(3), eReligion,
                    xReligiousPressure, static_cast<GameCore::PlayerTypes>(-1));
                bConverted = true;
                break;
            }
            if (bConverted) break;
        }
    }

    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const auto playerList = kPlayerManager.GetAliveMajorIDs();
    for (GameCore::PlayerTypes ePlayer : playerList) {
        GameCore::Player::Governors & kPlayerGovernors = GameCore::Player::Governors::Edit(ePlayer);
        kPlayerGovernors.RemoveGovernorFromCity(pkCity);
    }

    GameCore::City::InitializationParameters kParams;
    kParams.m_szName = pkCity->GetName();
    kParams.m_eOriginalOwner = eOriginalOwner;
    kParams.m_bOriginalCapital = bWasOriginalCapital;
    kParams.m_bCapital = kNewOwner.GetCities().GetCount() == 0;
    pkCity->SetAsCapital(false);
    kParams.m_iTurnCityFounded = pkCity->GetTurnCityFounded();
    kParams.m_eTransferType = eTransferType;

    GameCore::Player::Instance & kPrevOwner = Context::Globals::GetPlayer(pkCity->GetOwner());
    kPrevOwner.EditCities().Destroy(pkCity, true);

    for (ImprovementEntry & kImprovement : kImprovementList) {
        GameCore::Rules::Placement::Get().ExecuteForcedUnitRebase(
            kImprovement.id, kImprovement.location);
    }
    for (DistrictEntry & kDistrict : kDistrictList) {
        GameCore::Rules::Placement::Get().ExecuteForcedUnitRebase(
            kDistrict.id, kDistrict.location);
    }
    if (bWasCapital) {
        if (bWasOriginalCapital && eOriginalOwner == ePrevOwner) {
            Localization::String szMessage;
            Localization::String szSummary;
            {
                Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_CAPITAL_LOST_MESSAGE");
                szMessage = szText;
            }
            {
                Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_CAPITAL_LOST_SUMMARY");
                szSummary = szText;
            }
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<uint>(ePrevOwner)).GetCivilizationShortDescription();
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<uint>(eNewOwner)).GetCivilizationShortDescription();
            GameCore::Reporting::Notification::Send(eNewOwner,
                0xfb03a583, kLocation, szMessage, szSummary);
            GameCore::Reporting::Notification::Send(eOriginalOwner,
                0xf62e7eab, kLocation, szMessage, szSummary);
        }
        FindandMovetoNewCapital(ePrevOwner, kGreatWorks, aMovedGreatWorks);
    }
    kPrevOwner.EditDiplomacy().CheckIfOccupyingCities(eNewOwner);
    GameCore::City::Instance * pkNewCity =
        kNewOwner.EditCities().Create(kParams, GameCore::City::Placement::Parameters(kLocation), true);
    if (!pkNewCity) return pkNewCity;
    pkNewCity->SetLastTransferType(eTransferType);
    if (eTransferType != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY &&
        eTransferType != GameCore::CityTransferTypes::BY_GIFT) {
        const int iDamagePercent = GameCore::Context::Globals::GetParameters()->
            CITY_CAPTURED_DAMAGE_PERCENTAGE();
        const int iCapturedCityDamage =
            pkNewCity->GetDistrict().GetMaxDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629)) *
            iDamagePercent / 100;
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                             iCapturedCityDamage);
        if (kNewOwner.GetCities().GetCityUrbanDefenses() > 0)
            pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                                 iCityCenterOuterDefenseDamage);
    } else {
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                             iCityCenterGarrisonDamage);
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                             iCityCenterOuterDefenseDamage);
    }
    kMapCityPlots.SetPurchasedPlots(pkNewCity->GetComponentID(), kPlots);

    for (DistrictEntry & kDistrict : kDistrictList) {
        bool bTransferToNewCity = false;
        const auto * const pkDistrictInfo =
            GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(kDistrict.type));
        if (pkDistrictInfo && !pkDistrictInfo->IsCaptureRemovesDistrict()) {
            if (pkDistrictInfo->IsInternalOnly() || !pkDistrictInfo->IsOnePerCity())
                bTransferToNewCity = true;
            else
                bTransferToNewCity = !pkNewCity->GetDistricts().HasDistrict(kDistrict.type, false, false);
        }
        if (!bTransferToNewCity) continue;
        GameCore::DistrictTypes eDistrictToBuild =
            kNewOwner.GetDistricts().GetBuildDistrict(kDistrict.type);
        if (eDistrictToBuild == static_cast<GameCore::DistrictTypes>(-1)) {
            const auto * const & originalDistrictDef =
                GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(kDistrict.type));
            for (const auto * const & pkReplace : originalDistrictDef->GetReplacesCollection()) {
                if (!pkReplace) continue;
                eDistrictToBuild = static_cast<GameCore::DistrictTypes>(
                    pkReplace->GetBaseDistrictReference()->GetCollectionIndex());
                break;
            }
        }
        if (eDistrictToBuild == static_cast<GameCore::DistrictTypes>(-1) ||
            !kNewOwner.GetDistricts().CanEverZone(eDistrictToBuild)) continue;
        GameCore::District::Instance * pkNewDistrict = pkNewCity->EditDistricts().Create(
            kDistrict.location, eDistrictToBuild, kDistrict.complete, false);
        if (!pkNewDistrict) continue;
        pkNewDistrict->SetCost(kDistrict.cost);
        pkNewCity->EditDistricts().SetPillaged(pkNewDistrict, kDistrict.pillaged,
                                               static_cast<GameCore::PlayerTypes>(-1), eTransferType);
        GameCore::City::Placement::Set(pkNewDistrict, kDistrict.location);
        pkNewDistrict->SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                 kDistrict.garrisonDamage);
        pkNewDistrict->SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                 kDistrict.outerDamage);
        const auto & districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
        const auto * pkDistrictXP2 = districtsXP2.Find(pkNewDistrict->GetTypeHash());
        if (pkDistrictXP2 && pkDistrictXP2->IsCanal() && !kDistrict.pillaged) {
            GameCore::Map::Plot::Instance * pkCanalPlot =
                Context::Globals::EditMap()->EditPlot(pkNewDistrict->GetLocation());
            if (pkCanalPlot->HasCityAttributes()) {
                pkCanalPlot->EditCityAttributes().SetDomainValid(
                    GameCore::DomainMask::DOMAIN_MASK_SEA, true);
            }
            GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkCanalPlot);
        }
    }

    GameCore::Reporting::Event::BeginBlock(0xe05ec908);
    GameCore::City::Buildings & kNewCityBuildings = pkNewCity->EditBuildings();
    kNewCityBuildings.CopyBuildings(std::move(kTempBuildings));
    for (GameCore::GreatWorkListIndex iGreatWorkIndex : aMovedGreatWorks)
        kNewCityBuildings.RemoveGreatWork(iGreatWorkIndex);

    for (auto * const & pkBuilding : GameCore::Definitions::GetBuildingDefinitions()) {
        const GameCore::BuildingTypes eBuilding =
            static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
        if ((pkBuilding->GetPrereqDistrictReference() &&
             pkBuilding->GetPrereqDistrictReference()->IsCaptureRemovesDistrict()) ||
            pkBuilding->IsCapital()) {
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
            continue;
        }
        if (!kNewCityBuildings.HasBuilding(eBuilding) || pkBuilding->IsIsWonder()) continue;
        const GameCore::BuildingTypes eGenericBuilding =
            GameCore::Rules::Buildings::Get().GetGenericEquivalent(eBuilding);
        const GameCore::BuildingTypes eThisCivsBuilding =
            kNewOwner.GetCities().GetBuildBuilding(eGenericBuilding);
        if (pkBuilding->GetPrereqDistrictReference() &&
            !pkNewCity->GetDistricts().HasDistrict(static_cast<GameCore::DistrictTypes>(
                pkBuilding->GetPrereqDistrictReference()->GetCollectionIndex()), true, true)) {
            kNewCityBuildings.SetBuildingLocation(eThisCivsBuilding, -1);
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
        } else if (eThisCivsBuilding != eBuilding) {
            const bool bNewBuildingValid =
                GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eThisCivsBuilding)) != nullptr;
            const int iPlotIndex = kNewCityBuildings.GetBuildingLocation(eBuilding);
            if (bNewBuildingValid) kNewCityBuildings.SetBuildingLocation(eThisCivsBuilding, iPlotIndex);
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
            if (bNewBuildingValid)
                kNewCityBuildings.SetEraCreated(eThisCivsBuilding, kNewCityBuildings.GetEraCreated(eBuilding));
            kNewCityBuildings.SetEraCreated(eBuilding, static_cast<GameCore::EraTypes>(-1));
            for (auto & kBuildingWorks : kGreatWorks) {
                if (kBuildingWorks.m_eBuilding != eBuilding) continue;
                for (auto & kWork : kBuildingWorks.m_kSlots) {
                    if (kWork.m_eGreatWorkIndex == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
                    kNewCityBuildings.RemoveGreatWork(kWork.m_eGreatWorkIndex);
                    kNewOwner.EditCulture().ReceiveGreatWork(kWork.m_eGreatWorkIndex);
                }
            }
        }
    }

    {
        auto & buildingConstructedEvent = Context::Globals::GetGame()->GetSignals().OnBuildingConstructed;
        for (auto * const & pkBuilding : GameCore::Definitions::GetBuildingDefinitions()) {
            const GameCore::BuildingTypes eBuilding =
                static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
            if (!kNewCityBuildings.HasBuilding(eBuilding)) continue;
            GameCore::Rules::Cities::Get().OnConstructionComplete(eBuilding, kLocation, pkNewCity, true);
            buildingConstructedEvent.Dispatch(
                pkNewCity, eBuilding, kNewCityBuildings.GetBuildingLocation(eBuilding), false);
            const GameCore::PlotCoord & kBuildingLocation =
                kMap.GetPlotXY(kNewCityBuildings.GetBuildingLocation(eBuilding));
            if (kBuildingLocation.IsValid()) {
                GameCore::Reporting::Event::Send(0x07c83dae,
                    kBuildingLocation, static_cast<int>(eBuilding), 0);
                GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xe66012a7, 0x79f8c073),
                    pkNewCity->GetComponentID(), kBuildingLocation, static_cast<int>(eBuilding), 100);
                const auto eVisibility = GameCore::Context::Globals::GetLocalPlayerVisibility().
                    GetRevealedState(kBuildingLocation);
                if (eVisibility != static_cast<GameCore::RevealedState>(0)) {
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x037a1bee, static_cast<uint>(eBuilding)),
                        kBuildingLocation, static_cast<int>(eVisibility));
                }
            }
            if (kNewCityBuildings.IsPillaged(eBuilding))
                kNewCityBuildings.SetPillaged(eBuilding, true, true,
                                              static_cast<GameCore::PlayerTypes>(-1));
            if (pkBuilding->IsIsWonder()) {
                const GameCore::Map::Plot::Instance * pkWonderPlot = kMap.GetPlot(kBuildingLocation);
                auto & kBuilder = kMap.GetImprovementBuilder();
                kBuilder.SetWonderType(const_cast<GameCore::Map::Plot::Instance *>(pkWonderPlot),
                                       eBuilding, eNewOwner);
            }
        }
    }

    {
        const int desiredNewPopulation = eTransferType == GameCore::CityTransferTypes::BY_COMBAT
            ? kNewOwner.GetCities().CityPopulationAfterConquest(oldPopulation) : oldPopulation;
        const int initialPopulation = pkNewCity->GetPopulation();
        pkNewCity->ChangePopulation(desiredNewPopulation - initialPopulation);
        pkNewCity->EditCulturalIdentity().DoCityTransferred(
            kIdentitiesBeforeTransfer, ePrevOwner, eTransferType, oldLoyalty);
    }

    for (ImprovementEntry & kImprovement : kImprovementList) {
        GameCore::Map::Plot::Instance * pkImprovementPlot = kMap.EditPlot(kImprovement.location);
        if (!kMap.GetImprovementBuilder().CanBuildImprovement(
                kImprovement.type, eNewOwner, static_cast<GameCore::UnitTypes>(-1), false)) continue;
        GameCore::ImprovementInitializationParameters kImprovementParams;
        kImprovementParams.m_eType = kImprovement.type;
        kImprovementParams.m_eBuilder = eNewOwner;
        kImprovementParams.m_bFromCityTransfer = true;
        kMap.GetImprovementBuilder().SetImprovementType(pkImprovementPlot, kImprovementParams);
        if (kImprovement.pillaged)
            kMap.GetImprovementBuilder().SetImprovementPillaged(
                pkImprovementPlot, true, static_cast<GameCore::PlayerTypes>(-1));
    }

    {
        GameCore::City::Religion & kNewCityReligion = pkNewCity->EditReligion();
        kNewCityReligion = kTempReligion;
        kNewCityReligion.DoConquest(kTempReligion.GetMajorityReligion(), eNewOwner, pkNewCity);
    }

    GameCore::Rules::Espionage::Get().DisplaceSpiesOnCityCapture(pkNewCity);
    if (pkNewCity->HasCityBuildAI()) pkNewCity->EditCityBuildAI().DoFoundCity();
    GameCore::Game::Economic::Manager::Edit().CalculateResourceMonopolies();
    if (eTransferType == GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) {
        GameCore::Reporting::Event::Send(0xcf61eb26,
            pkNewCity->GetComponentID(), static_cast<int>(kPrevOwner.GetID()));
    }
    GameCore::Rules::Cities::Get().TransferCityProperties(kOldCityProps, pkNewCity);
    GameCore::Reporting::Event::EndBlock(0xe05ec908);
    GameCore::Reporting::Event::Send(0xe05ec908,
        GameCore::Reporting::Value(0x23739f42, pkNewCity->GetComponentID()),
        GameCore::Reporting::Value(0x5150e7c3, static_cast<int>(kPrevOwner.GetID())),
        GameCore::Reporting::Value(0x2be74a24, static_cast<int>(eTransferType)));
    return pkNewCity;
}

// Linux XP2 RVA 0x28bbdf0
void Manager::FindandMovetoNewCapital(
    GameCore::PlayerTypes ePlayer, GameCore::City::GreatWorkBuildingArray & kGreatWorks,
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & aMovedGreatWorks) {
    GameCore::Player::Instance & kPrevOwner = Context::Globals::GetPlayer(ePlayer);
    GameCore::Player::Cities & kPrevOwnerCities = kPrevOwner.EditCities();
    GameCore::City::Instance * pkNewCapital = nullptr;
    int iHighestPop = 0;
    for (auto it = kPrevOwnerCities.Begin(); it != kPrevOwnerCities.End(); ++it) {
        if (it->GetPopulation() > iHighestPop && !it->IsOccupied(false)) {
            iHighestPop = it->GetPopulation();
            pkNewCapital = &*it;
        }
    }
    if (pkNewCapital) {
        pkNewCapital->SetAsCapital(true);
        if (pkNewCapital->IsCapital()) kPrevOwnerCities.AddPalace(pkNewCapital);
    }
    const GameCore::Definition::BuildingCollection & kBuildingDefinitions =
        GameCore::Definitions::GetBuildingDefinitions();
    for (auto & kBldgWorks : kGreatWorks) {
        const auto * pkBuilding = kBuildingDefinitions.At(static_cast<uint>(kBldgWorks.m_eBuilding));
        if (!pkBuilding->IsCapital()) continue;
        for (auto & kWork : kBldgWorks.m_kSlots) {
            if (kWork.m_eGreatWorkIndex == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
            if (pkNewCapital) pkNewCapital->EditBuildings().AddGreatWork(kWork.m_eGreatWorkIndex);
            aMovedGreatWorks.push_back(kWork.m_eGreatWorkIndex);
        }
    }
}

// Linux XP2 RVA 0x28bbff0
void Manager::MoveCapital(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkNewCapital) {
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    const GameCore::Definition::BuildingCollection & kBuildings =
        GameCore::Definitions::GetBuildingDefinitions();
    GameCore::BuildingTypes ePalaceBuilding = static_cast<GameCore::BuildingTypes>(-1);
    for (const auto & kBldg : kBuildings) {
        if (kBldg->IsCapital()) ePalaceBuilding = static_cast<GameCore::BuildingTypes>(kBldg->GetCollectionIndex());
    }
    GameCore::City::Instance * pkOldCapital = kPlayer.GetCities().GetCapitalCity();
    if (pkOldCapital && pkNewCapital && ePalaceBuilding != GameCore::BuildingTypes::NO_BUILDING) {

        GameCore::City::GreatWorkBuildingArray kGreatWorks(pkOldCapital->GetBuildings().GetGreatWorkBuildings());
        pkOldCapital->EditBuildings().RemoveBuilding(ePalaceBuilding);
        pkOldCapital->SetAsCapital(false);
        pkNewCapital->EditBuildings().SetBuildingLocation(ePalaceBuilding, pkNewCapital->GetLocation());

        GameCore::Reporting::Event::Send(0x07c83dae,
            pkNewCapital->GetLocation(), static_cast<int>(ePalaceBuilding));

        const GameCore::Definition::BuildingCollection & kBuildingDefinitions =
            GameCore::Definitions::GetBuildingDefinitions();
        for (auto & kBldgWorks : kGreatWorks) {
            if (!kBuildingDefinitions.At(static_cast<uint>(kBldgWorks.m_eBuilding))->IsCapital()) continue;
            for (auto& kWork : kBldgWorks.m_kSlots) {
                if (kWork.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
                pkOldCapital->EditBuildings().RemoveGreatWork(kWork.m_eGreatWorkIndex);
                pkNewCapital->EditBuildings().AddGreatWork(kWork.m_eGreatWorkIndex);
                GameCore::Reporting::Event::Send(0x9648f000,
                    pkOldCapital->GetComponentID(), pkNewCapital->GetComponentID(),
                    static_cast<int>(kWork.m_eGreatWorkIndex), static_cast<int>(ePalaceBuilding));
            }
        }

        for (const GameCore::PlayerTypes playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (playerID == ePlayer) continue;
            GameCore::Player::Governors & kGovernors = GameCore::Player::Governors::Edit(playerID);
            const GameCore::Governor::Instance * pkCityGovernor = kGovernors.GetAssignedGovernor(pkOldCapital);
            if (!pkCityGovernor) continue;
            GameCore::GovernorTypes eGovernor = pkCityGovernor->GetType();
            if (eGovernor == static_cast<GameCore::GovernorTypes>(-1)) continue;
            GameCore::Governor::Instance * pkGovernor = kGovernors.EditGovernor(eGovernor);
            if (pkGovernor) kGovernors.UnassignGovernor(pkGovernor, false, true);
        }

        auto* pkOriginalCapital = kPlayer.EditCities().EditOriginalCapitalCity();
        if (pkOriginalCapital)
            pkOriginalCapital->SetAsOriginalCapital(false);
        kPlayer.EditCities().SetHomeContinent(pkNewCapital->GetPlot()->GetContinentType());
        pkNewCapital->SetAsOriginalCapital(true);
    }
}

// Linux XP2 RVA 0x28b9f30
void Manager::RemoveOnePerRiverDistrictFromCities(GameCore::DistrictTypes eDistrict,
                                                   GameCore::NamedRiverTypes eRiver,
                                                   const GameCore::Player::CityID & kDistrictCompleteCity) {
    GameCore::Map::River::Manager & kRiverManager = GameCore::Map::River::Manager::Edit();
    for (auto * pkPlayer : Context::Globals::GetPlayerManager().EditAlive()) {
        GameCore::Player::Cities & kCities = pkPlayer->EditCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            if (itrCity.operator->()->GetComponentID() != kDistrictCompleteCity) {
                GameCore::City::Districts & kCityDistricts = itrCity.operator->()->EditDistricts();
                auto itrDistrict = kCityDistricts.Begin();
                while (itrDistrict != kCityDistricts.End()) {
                    const GameCore::District::Instance * pkDistrict = kCityDistricts.GetDistrictByID(*itrDistrict);
                    if (pkDistrict->GetType() == eDistrict && !pkDistrict->IsComplete()) {
                        const int iDistrictPlotIndex = Context::Globals::GetMap()->GetPlotIndex(pkDistrict->GetLocation());
                        const GameCore::NamedRiverTypes eRiverInHex = kRiverManager.GetRiverForFloodplain(iDistrictPlotIndex);
                        if (eRiverInHex != static_cast<GameCore::NamedRiverTypes>(-1) && eRiverInHex == eRiver) {
                            itrCity.operator->()->EditDistricts().RemoveDistrict(eDistrict);
                            itrCity.operator->()->EditBuildQueue().RemoveDistrict(eDistrict);
                            break;
                        }
                    }
                    ++itrDistrict;
                }
            }
            ++itrCity;
        }
    }
}

// Linux XP2 RVA 0x28bc380
void Manager::Destroy(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return;
    auto & kPlayer = Context::Globals::EditPlayer(pkCity->GetOwner());
    kPlayer.EditCities().Destroy(pkCity, toStayCity);
}

// Linux XP2 RVA 0x28bc3c0
void Manager::Destroy(GameCore::District::Instance * pkDistrict, bool toStayCity) {
    if (!pkDistrict) return;
    auto & kPlayer = Context::Globals::GetPlayer(pkDistrict->GetOwner());
    GameCore::City::Instance * pkCity = pkDistrict->EditCity();
    if (pkDistrict->IsCityCenter()) {
        Manager::Destroy(pkCity, toStayCity);
        return;
    }
    if (pkCity) {
        pkDistrict->EditCity()->EditDistricts().RemoveDistrict(pkDistrict);
    } else {
        kPlayer.EditDistricts().Destroy(pkDistrict);
    }
}

// Linux XP2 RVA 0x28bc470
FAutoArchive * Manager::CreateCity(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const GameCore::Player::ComponentID id(archiveHeader.GetID());
    auto & cities = Context::Globals::EditPlayer(id.GetPlayer()).EditCities();
    auto * city = cities.CreateAt(id.GetID());
    if (city) {
        city->GetAutoArchive().load(archiveData);
        city->PostAutoArchiveCreate();
        city->RestoreVisualState();
        return &city->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x28bc500
bool Manager::DestroyCity(FAutoArchiveHeader & destroyArchive) {
    const GameCore::Player::ComponentID id(destroyArchive.GetID());
    auto * city = CManager::EditCity(id);
    if (city) {
        Manager::Destroy(city, true);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28bc540
bool Manager::DestroyCityAndMoveCapital(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return false;
    const GameCore::PlayerTypes owner = pkCity->GetOwner();
    GameCore::City::GreatWorkBuildingArray greatWorks(pkCity->GetBuildings().GetGreatWorkBuildings());
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> movedGreatWorks;
    const bool isCapital = pkCity->IsCapital();
    Manager::Destroy(pkCity, toStayCity);
    if (isCapital) Manager::FindandMovetoNewCapital(owner, greatWorks, movedGreatWorks);
    return true;
}

// Linux XP2 RVA 0x28bc600
FAutoArchive * Manager::CreateDistrict(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = districts.CreateAt(id.GetID());
    if (district) {
        district->GetAutoArchive().load(archiveData);
        district->RestoreVisualState();
        return &district->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x28bc690
bool Manager::DestroyDistrict(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = CManager::EditDistrict(id);
    if (district) {
        districts.Destroy(district);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ba220
uint Manager::GetNumOriginalAICities(bool neverHuman) {
    uint count = 0;
    const auto& config = Configuration::Game::GetInstance();
    for (const auto* player : Player::Manager::GetInstance().GetAlive()) {
        const auto& cities = player->GetCities().GetList();
        for (auto city = cities.begin(); city != cities.end(); ++city) {
            if (city->IsDelayedDeath()) continue;
            const auto original = city->GetOriginalOwner();
            if (original == PlayerTypes::NO_PLAYER) continue;
            const auto& owner = Context::Globals::GetPlayer(original);
            if (!owner.IsAI() || !owner.IsMajor()) continue;
            if (neverHuman) {
                const auto* name = config.GetPlayerConfiguration(uint(original)).GetNickName();
                if (name && *name) continue;
            }
            ++count;
        }
    }
    return count;
}

} // namespace GameCore::City
