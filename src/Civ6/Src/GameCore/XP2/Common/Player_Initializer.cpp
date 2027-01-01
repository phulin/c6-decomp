#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"

#include <cmath>

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b2b000
void Initializer::InitializeStartingState(GameCore::Player::Instance * pkInstance,
    GameCore::Configuration::Game::Instance & kConfig) {
    GameCore::EraTypes eEraType = pkInstance->GetEra();
    if (eEraType != static_cast<GameCore::EraTypes>(-1)) {
        GameCore::Definition::EraReference eraRef =
            GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEraType));
        GameCore::Definition::StartEraReference eraStartRef =
            GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEraType));
        GameCore::Definition::StartEra_XP2Reference eraStartRefXP2 =
            GameCore::Definitions::GetStartEra_XP2Definitions().Find(eraStartRef->GetTypeHash());
        GameCore::PlotCoord kStartPlot = pkInstance->GetStartingValues().GetLocation();

        pkInstance->EditTreasury().ChangeGoldBalance(FixedPointT<8u>(
            GameCore::Rules::Economic::Get().AdjustForGameSpeed(eraStartRef->GetGold())));
        pkInstance->EditReligion().ChangeFaithBalance(FixedPointT<8u>(
            GameCore::Rules::Economic::Get().AdjustForGameSpeed(eraStartRef->GetFaith())));

        int iIndex = eraRef->GetChronologyIndex();
        BoostCivics(kConfig, pkInstance);
        BoostTechs(kConfig, pkInstance);
        if (iIndex > 1) {
            pkInstance->EditTechs().SetAllTechsByPreviousEra(eEraType);
            pkInstance->EditCulture().SetAllCivicsByPreviousEra(eEraType);
        }

        bool bHasUnitOrCity = true;
        if (pkInstance->GetUnits().GetCount() == 0) {
            bHasUnitOrCity = pkInstance->GetCities().GetCount() != 0;
        }

        if (pkInstance->IsMajor()) {
            if (!bHasUnitOrCity) {
                bool bFirstUnit = true;
                const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> & pMajorStartingUnits =
                    eraRef->GetMajorStartingUnitCollection();
                for (const GameCore::Definition::MajorStartingUnit * const & startUnit : pMajorStartingUnits) {
                    if (!startUnit) continue;
                    if (pkInstance->IsHuman() && startUnit->IsAiOnly()) continue;
                    const GameCore::Definition::Unit * const pStartUnitRef = startUnit->GetUnitReference();
                    if (!pStartUnitRef) continue;

                    const GameCore::UnitTypes eUnit =
                        static_cast<GameCore::UnitTypes>(pStartUnitRef->GetCollectionIndex());
                    int iQuantity = startUnit->GetQuantity();
                    if (startUnit->GetDifficultyReference()) {
                        if (static_cast<uint>(pkInstance->GetHandicap()) <
                            startUnit->GetDifficultyReference()->GetCollectionIndex()) continue;
                        iQuantity += static_cast<int>(std::floor(
                            (static_cast<uint>(pkInstance->GetHandicap()) -
                                startUnit->GetDifficultyReference()->GetCollectionIndex()) *
                            startUnit->GetDifficultyDelta()));
                    }

                    if (startUnit->IsOnDistrictCreated()) {
                        GameCore::DistrictTypes foundDistrict =
                            static_cast<GameCore::DistrictTypes>(startUnit->GetDistrictHash());
                        pkInstance->EditUnits().ChangeAddOnDistrictFounding(
                            static_cast<uint>(foundDistrict), pStartUnitRef->GetUnitTypeHash(), iQuantity);
                        continue;
                    }
                    if (iQuantity > 0) {
                        for (int iI = 0; iI < iQuantity; ++iI) {
                            const GameCore::Player::Instance & kPlayer =
                                GameCore::Context::Globals::GetPlayer(pkInstance->GetID());
                            static_cast<void>(kPlayer);
                            GameCore::Unit::Instance * pUnit;
                            if (GameCore::Rules::Units::Get().GetAvailableUpgrade(pStartUnitRef, pkInstance) !=
                                static_cast<GameCore::UnitTypes>(-1)) {
                                GameCore::UnitTypes eNewUnit =
                                    GameCore::Rules::Units::Get().GetAvailableUpgrade(pStartUnitRef, pkInstance);
                                pUnit = GameCore::Unit::Manager::Edit().InitUnit(
                                    pkInstance, pkInstance->GetUnits().GetBuildUnit(eNewUnit), kStartPlot);
                            } else {
                                pUnit = GameCore::Unit::Manager::Edit().InitUnit(
                                    pkInstance, pkInstance->GetUnits().GetBuildUnit(eUnit), kStartPlot);
                            }
                            if (pUnit) {
                                if (bFirstUnit) {
                                    bFirstUnit = false;
                                    continue;
                                }

                                bool bOverstacked = startUnit->IsNotStartTile();
                                if (!bOverstacked && !startUnit->GetUnitReference()->IsMakeTradeRoute()) {
                                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                                        GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                                            kStartPlot, pUnit->GetLocationLayer());
                                    for (const GameCore::Player::ComponentID & plotUnitId : plotUnits) {
                                        if (plotUnitId.GetOwner() != pkInstance->GetID()) {
                                            bOverstacked = true;
                                            break;
                                        }
                                        if (plotUnitId != pUnit->GetComponentID() &&
                                            GameCore::Unit::Placement::AreUnitsOfSameType(
                                                pUnit, GameCore::Unit::CManager::GetUnit(plotUnitId), false)) {
                                            bOverstacked = true;
                                            break;
                                        }
                                    }
                                }
                                if (bOverstacked) {
                                    GameCore::PlotCoord kNewCoord;
                                    auto eResult = GameCore::Unit::Placement::IsValidLocation(
                                        pUnit, kStartPlot, 0x20, &kNewCoord, 2, {});
                                    if (eResult == 2) GameCore::Unit::Placement::Set(pUnit, kNewCoord, 0, 0);
                                }
                                GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pUnit, nullptr);
                            }
                        }
                    }
                }
            }

            pkInstance->EditStats().UpdateMaxMeleeStrengthTrained(eraStartRef->GetStartingMeleeStrengthMajor());
            pkInstance->EditStats().UpdateMaxRangedStrengthTrained(eraStartRef->GetStartingRangedStrengthMajor());
            if (eraStartRefXP2) {
                pkInstance->EditStats().ChangeDiplomaticVictoryPointsBasedOnTooltip(
                    "LOC_DVP_TOOLTIP_OTHER_SOURCES", eraStartRefXP2->GetDiploVP());
            }
        } else {
            if (!bHasUnitOrCity) {
                const uint unitHash = GameCore::Utilities::MakeHash("UNIT_SETTLER");
                const GameCore::Definition::Unit * const pUnitInfo =
                    GameCore::Definitions::GetUnitDefinitions().Find(unitHash);
                if (pUnitInfo) {
                    GameCore::Unit::Instance * pkSettler =
                        GameCore::Unit::Manager::Edit().InitUnit(pkInstance, "UNIT_SETTLER", kStartPlot);
                    if (pkSettler) {
                        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkSettler, nullptr);
                    }

                    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> & pMinorStartingUnits =
                        eraRef->GetBonusMinorStartingUnitCollection();
                    for (const GameCore::Definition::BonusMinorStartingUnit * bonusUnitRef : pMinorStartingUnits) {
                        if (!bonusUnitRef) continue;
                        const GameCore::Definition::Unit * unitRef = bonusUnitRef->GetUnitReference();
                        if (unitRef) {
                            const GameCore::UnitTypes eUnit =
                                static_cast<GameCore::UnitTypes>(unitRef->GetCollectionIndex());
                            int iQuantity = bonusUnitRef->GetQuantity();
                            if (bonusUnitRef->GetDifficultyReference()) {
                                if (static_cast<uint>(pkInstance->GetHandicap()) <
                                    bonusUnitRef->GetDifficultyReference()->GetCollectionIndex()) continue;
                                iQuantity += static_cast<int>(std::floor(
                                    (static_cast<uint>(pkInstance->GetHandicap()) -
                                        bonusUnitRef->GetDifficultyReference()->GetCollectionIndex()) *
                                    bonusUnitRef->GetDifficultyDelta()));
                            }

                            if (bonusUnitRef->IsOnDistrictCreated()) {
                                GameCore::DistrictTypes foundDistrict =
                                    static_cast<GameCore::DistrictTypes>(bonusUnitRef->GetDistrictHash());
                                pkInstance->EditUnits().ChangeAddOnDistrictFounding(
                                    static_cast<uint>(foundDistrict), unitRef->GetUnitTypeHash(), iQuantity);
                                continue;
                            }
                            if (iQuantity > 0) {
                                for (int iI = 0; iI < iQuantity; ++iI) {
                                    GameCore::Unit::Instance * pUnit = GameCore::Unit::Manager::Edit().InitUnit(
                                        pkInstance, pkInstance->GetUnits().GetBuildUnit(eUnit), kStartPlot);
                                    GameCore::PlotCoord kNewCoord;
                                    auto eResult = GameCore::Unit::Placement::IsValidLocation(
                                        pUnit, kStartPlot, 0x20, &kNewCoord, 1, {});
                                    if (eResult == 2) GameCore::Unit::Placement::Set(pUnit, kNewCoord, 0, 0);
                                    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pUnit, nullptr);
                                }
                            }
                        }
                    }
                }
            }

            pkInstance->EditStats().UpdateMaxMeleeStrengthTrained(eraStartRef->GetStartingMeleeStrengthMinor());
            pkInstance->EditStats().UpdateMaxRangedStrengthTrained(eraStartRef->GetStartingRangedStrengthMinor());
        }

        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> & pStartingGovernment =
            eraRef->GetStartingGovernmentCollection();
        for (const GameCore::Definition::StartingGovernment * it : pStartingGovernment) {
            const GameCore::Definition::Government * govRef = it->GetGovernmentReference();
            if (govRef) {
                const GameCore::GovernmentTypes eGovernment =
                    static_cast<GameCore::GovernmentTypes>(govRef->GetCollectionIndex());
                if (eGovernment == static_cast<GameCore::GovernmentTypes>(-1) || it->IsChange()) continue;
                pkInstance->EditCulture().SetCurrentGovernment(eGovernment);
            }
        }

        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> & pStartingCivic =
            eraRef->GetStartingCivicCollection();
        for (const GameCore::Definition::StartingCivic * it : pStartingCivic) {
            const GameCore::Definition::Civic * civicRef = it->GetCivicReference();
            if (civicRef) {
                const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(civicRef->GetCollectionIndex());
                if (eCivic == static_cast<GameCore::CivicTypes>(-1)) continue;
                pkInstance->EditCulture().SetProgressingCivic(eCivic, {});
            }
        }
    }
}

// Linux XP2 RVA 0x2b2bc40
bool Initializer::ObsoleteWonders(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance * kPlayer, GameCore::BuildingTypes eBuilding) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (eraRef) {
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & pBuildings =
            GameCore::Definitions::GetBuildingDefinitions();
        const GameCore::Definition::Building * const buidingDef =
            GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
        if (!buidingDef) return false;
        const uint eraHash = GameCore::Utilities::MakeHash(buidingDef->GetObsoleteEra());
        const GameCore::Definition::EraReference buildingEraRef =
            GameCore::Definitions::GetEraDefinitions().Find(eraHash);
        if (buildingEraRef && eraRef->GetChronologyIndex() >= buildingEraRef->GetChronologyIndex())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b2bae0
void Initializer::BoostCivics(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance * kPlayer) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!eraRef) return;
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> & pBoostedCivics =
        eraRef->GetStartingCivicBoostedCollection();
    for (const GameCore::Definition::StartingBoostedCivic * it : pBoostedCivics) {
        const GameCore::Definition::Civic * civicRef = it->GetCivicReference();
        if (civicRef) {
            const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(civicRef->GetCollectionIndex());
            kPlayer->EditCulture().TriggerBoost(eCivic, GameCore::NO_BOOST_SOURCE);
        }
    }
}

// Linux XP2 RVA 0x2b2bb90
void Initializer::BoostTechs(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance * kPlayer) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!eraRef) return;
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> & pBoostedTechs =
        eraRef->GetStartingTechnologyBoostedCollection();
    for (const GameCore::Definition::StartingBoostedTechnology * it : pBoostedTechs) {
        const GameCore::Definition::Technology * techRef = it->GetTechnologyReference();
        if (techRef) {
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(techRef->GetCollectionIndex());
            kPlayer->EditTechs().TriggerBoost(eTech, GameCore::NO_BOOST_SOURCE);
        }
    }
}

// Linux XP2 RVA 0x2b2bcd0
int Initializer::GetStartingCapitalPopulation(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingPopulationCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd10
int Initializer::GetStartingOtherPopulation(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingPopulationOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bd50
int Initializer::GetStartingCapitalHousing(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingHousingCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd90
int Initializer::GetStartingOtherHousing(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingHousingOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bdd0
int Initializer::GetStartingCapitalAmenities(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingAmenitiesCapital() : 0;
}

// Linux XP2 RVA 0x2b2be00
int Initializer::GetStartingOtherAmenities(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingAmenitiesOtherCities() : 0;
}

// Linux XP2 RVA 0x2b2be30
int Initializer::GetNumTiles(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetTiles() : 0;
}

// Linux XP2 RVA 0x2b2be60
bool Initializer::GetIgnoreGoodyHutTurn(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    if (startEraRef) return startEraRef->IsIgnoreGoodyHutTurn();
    return false;
}

// Linux XP2 RVA 0x2b2be90
int Initializer::GetGrowthRate(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetGrowthRate() : 1;
}

// Linux XP2 RVA 0x2b2bed0
int Initializer::GetProductionRate(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetProductionRate() : 1;
}

// Linux XP2 RVA 0x2b2bf10
int Initializer::GetDistrictProductionRate(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetDistrictProductionRate() : 1;
}

// Linux XP2 RVA 0x2b2bf50
bool Initializer::GetStartingGovernmentNotification(const GameCore::Configuration::Game::Instance & kConfig,
    const GameCore::Player::Instance & kPlayer) {
    const GameCore::EraTypes eEra = kConfig.GetStartEra();
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eEra));
    const GameCore::Definition::EraReference eraRef = GameCore::Definitions::GetEraDefinitions().Find(iIndex);
    const GameCore::Definition::StartEraReference eraStartRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(iIndex);
    if (!eraStartRef || !eraRef) return false;
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (iCurrentTurn - GameCore::Context::Globals::GetGame()->GetGameStartTurn() > 1) return false;
    if (!kPlayer.IsHuman()) return false;
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> & pStartingGovernment =
        eraRef->GetStartingGovernmentCollection();
    for (const GameCore::Definition::StartingGovernment * it : pStartingGovernment) {
        if (it->IsChange()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b2c010
void Initializer::StartingBuildings(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance & kPlayer, const GameCore::PlotCoord & kLocation,
    GameCore::City::Instance * pCity, GameCore::DistrictTypes eDistrict) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!eraRef) return;
    const int iIndex = eraRef->GetChronologyIndex();
    if (iIndex < 1) return;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & newEraRef =
        GameCore::Definitions::GetEraDefinitions();
    for (GameCore::Definition::Era * era : newEraRef) {
        if (era->GetChronologyIndex() > iIndex) continue;
        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> & pStartingBuildings =
            era->GetStartingBuildingCollection();
        for (const GameCore::Definition::StartingBuilding * it : pStartingBuildings) {
            if (!it->GetBuildingReference()) continue;
            if (!it->GetDistrictReference()) continue;
            const GameCore::BuildingTypes eBuilding =
                static_cast<GameCore::BuildingTypes>(it->GetBuildingReference()->GetCollectionIndex());
            const GameCore::BuildingTypes buildBuilding = kPlayer.GetCities().GetBuildBuilding(eBuilding);
            const GameCore::DistrictTypes eStartingDistrict =
                static_cast<GameCore::DistrictTypes>(it->GetDistrictReference()->GetCollectionIndex());
            if (kPlayer.GetDistricts().GetBuildDistrict(eStartingDistrict) != eDistrict) continue;
            if (it->GetDifficultyReference() &&
                static_cast<uint>(kPlayer.GetHandicap()) < it->GetDifficultyReference()->GetCollectionIndex()) continue;
            if (it->IsMinorOnly() && !kPlayer.IsMinor()) continue;
            if (!pCity->EditBuildQueue().CanConstruct(buildBuilding, false, GameCore::PlotCoord(), nullptr,
                false, false, false, false, false)) continue;
            pCity->EditBuildQueue().CreateBuilding(buildBuilding, kLocation, 100, false, false);
        }
    }
}

} // namespace GameCore::Player
