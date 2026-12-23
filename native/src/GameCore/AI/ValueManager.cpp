#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AdjacencyBonusTypes.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Hex/GridPolicy_Base.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_SCIENCE;
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_BONUS;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_ARCHAEOLOGIST;
extern PseudoYieldTypes PSEUDOYIELD_WONDER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21d3750
GameCore::FixedPoint ValueManager::GetBestTradeRouteValue(const GameCore::Player::Instance * player) {
    return player->GetTargets().GetKnowledgeBase().GetTradeKnowledge().GetBestTradeCity().m_xTotalValue;
}


// Linux XP2 RVA 0x21d3220
GameCore::FixedPoint ValueManager::WarCost(
    GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint value{0};
    const auto & opponentPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(opponent);
    const int myMilitaryStrength =
        player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    const int hisMilitaryStrength =
        opponentPlayer.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    const int hisRegionalStrength = player.GetMilitaryAI().GetRegionalStrengthOf(opponent);
    if (static_cast<float>(hisRegionalStrength) < static_cast<float>(hisMilitaryStrength) * 0.25f) {
        value -= GameCore::FixedPoint{hisRegionalStrength};
    } else if (hisMilitaryStrength + 30 > myMilitaryStrength) {
        value -= GameCore::FixedPoint{std::min(hisMilitaryStrength, myMilitaryStrength)};
    }
    const int difference = static_cast<int>(static_cast<unsigned>(myMilitaryStrength) -
                                            static_cast<unsigned>(hisMilitaryStrength));
    value += GameCore::FixedPoint{
        difference * (myMilitaryStrength > hisMilitaryStrength ? 1 : 2)};
    for (auto * const & deal : GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(player.GetID())) {
        if (!deal || deal->GetOtherPlayer(player.GetID()) != opponent) continue;
        for (const auto & dealItem : deal->GetItems()) {
            if (!dealItem || dealItem->IsExpired()) continue;
            value -= player.GetDiplomaticAI().EvaluateDealItem(*dealItem, false);
        }
    }
    return value;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21d3720
GameCore::UnitTypes ValueManager::GetBuilderType() {
    return Types::GetIndex(UnitTypes{0x11d57532});
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21c7290
GameCore::FixedPoint ValueManager::NetValue(
    GameCore::BuildingTypes building, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance & city, const GameCore::PlotCoord & plot) {
    GameCore::FixedPoint runningTotal(0);
    bool isBuildingPillaged = false;
    if (startTurn > endTurn) return INVALID_PV;

    const auto & buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(building));
    if (plot.IsValid()) {
        const auto & owner = Context::Globals::GetPlayer(city.GetOwner());
        const auto * mapPlot = Context::Globals::GetMap()->GetPlot(plot);
        if (mapPlot) {
            const auto plotFeature = mapPlot->GetFeatureType();
            if (plotFeature != GameCore::FeatureTypes{-1}) {
                bool mustRemove = !city.GetBuildQueue().GetValidFeatureForWonder(mapPlot->GetFeatureType());
                for (const auto & validFeature : buildingDef->GetValidFeatures()) {
                    if (validFeature && static_cast<GameCore::FeatureTypes>(validFeature->GetCollectionIndex()) == plotFeature)
                        mustRemove = false;
                }

                if (mustRemove) {
                    if (!Definitions::GetFeatureDefinitions().At(static_cast<uint32_t>(plotFeature))->IsRemovable()) {
                        const auto & xp2FeatureDefs = Definitions::GetFeature_XP2Definitions();
                        const auto * xp2FeatureInfo = xp2FeatureDefs.Find(
                            Definitions::GetFeatureDefinitions().At(static_cast<uint32_t>(plotFeature))
                                ->GetFeatureTypeHash());
                        if (!xp2FeatureInfo || !xp2FeatureInfo->IsValidWonderPlacement())
                            return GameCore::FixedPoint(0);
                    }
                    runningTotal += HarvestFeatureValue(plotFeature, discountRate, mapPlot, startTurn, endTurn, owner);
                }
            }

            const auto plotResource = mapPlot->GetResourceType();
            if (plotResource != GameCore::ResourceTypes{-1} &&
                owner.GetResources().IsResourceVisible(plotResource)) {
                const auto * resourceDef = Definitions::GetResourceDefinitions().At(static_cast<uint32_t>(plotResource));
                if (resourceDef->GetHarvests().GetCount() == 0) return GameCore::FixedPoint(0);
                runningTotal += HarvestResourceValue(plotResource, discountRate, startTurn, endTurn, owner);
            }

            const auto plotImprovement = mapPlot->GetImprovementType();
            if (plotImprovement != GameCore::ImprovementTypes{-1} && !mapPlot->IsImprovementPillaged()) {
                {
                    ::Types::Vector<GameCore::AI::AiMapChange, ::Types::LinearAlloc::Default<1, 0> > noChanges;
                    runningTotal -= Value(plotImprovement, discountRate, startTurn, endTurn, mapPlot, city,
                                          noChanges);
                }
                runningTotal -= GainResourceValue(owner, plotResource, -1, discountRate, startTurn, endTurn);
            }
        }
    } else if (city.GetBuildings().HasBuilding(building)) {
        isBuildingPillaged = city.GetBuildings().IsPillaged(building);
        if (!isBuildingPillaged && city.GetCombat().GetHighestOuterDefenseDamage() > 0) {
            isBuildingPillaged = buildingDef->GetOuterDefenseHitPoints().IsValid() &&
                                 buildingDef->GetOuterDefenseHitPoints().Get() > 0;
        }
    }

    ::Types::Vector<GameCore::AI::AiMapChange, ::Types::LinearAlloc::Default<1, 0> > changes;
    runningTotal += Value(building, discountRate, startTurn, endTurn, player, city, plot, changes);
    if (isBuildingPillaged) runningTotal *= GameCore::FixedPoint(2);
    return runningTotal;
}

// Linux XP2 RVA 0x21c31b0
GameCore::FixedPoint ValueManager::Value(
    GameCore::BuildingTypes building, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance & city, const GameCore::PlotCoord & plot,
    GameCore::AI::AiMapChanges & changes) {
    if (startTurn >= endTurn) return INVALID_PV;

    const auto & buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(building));
    const auto * buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
        buildingDef->GetBuildingTypeHash());
    if (!buildingDef) return INVALID_PV;

    const auto & mods = Context::Globals::GetGame()->GetGlobalAi().GetBuildingModifierAnalyzers().at(
        static_cast<size_t>(building));
    GameCore::FixedPoint income(0);
    const auto & gameEras = GameCore::Game::Eras::Get();

    for (const auto * yieldChange : buildingDef->GetYieldChanges()) {
        if (!yieldChange) continue;

        const auto yieldType = static_cast<GameCore::YieldTypes>(
            yieldChange->GetYieldReference()->GetCollectionIndex());
        GameCore::FixedPoint cityModifier(1.0f + city.GetYieldModifier(yieldType) * 0.01f);
        GameCore::FixedPoint buildingModifier(
            1.0f + city.GetBuildings().GetYieldModifier(building, yieldType) * 0.01f);
        const auto scaledModifier = cityModifier * buildingModifier;
        GameCore::FixedPoint amount(yieldChange->GetYieldChange());
        income += NormalizeYields(scaledModifier * amount, yieldType, &player);

        if (buildingDef->GetGreatWorkCollection().GetCount()) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerCultureBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                                            &player, GameCore::PlayerTypes{-1});
        }
        if (yieldType == GameCore::YIELD_SCIENCE) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerScienceBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                                            &player, GameCore::PlayerTypes{-1});
        }
        if (buildingDef->GetPrereqDistrictReference() &&
            Definition::Utility::NameToDomainType(
                buildingDef->GetPrereqDistrictReference()->GetMilitaryDomainHash()) ==
                GameCore::DomainTypes{1}) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerAerodromeBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, GameCore::PlayerTypes{-1});
        }
        const int INDUSTRIAL_ERA_CHRONOLOGY = 5;
        if (buildingDef->GetPrereqTechReference() &&
            buildingDef->GetPrereqTechReference()->GetEraReference()->GetChronologyIndex() > 4) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerIndustrialBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                                            &player, GameCore::PlayerTypes{-1});
        } else if (buildingDef->GetPrereqCivicReference() &&
                   buildingDef->GetPrereqCivicReference()->GetEraReference()->GetChronologyIndex() >=
                       INDUSTRIAL_ERA_CHRONOLOGY) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerIndustrialBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                                            &player, GameCore::PlayerTypes{-1});
        }
    }

    const auto & cityBuildings = city.GetBuildings();
    for (auto * yieldDef : Definitions::GetYieldDefinitions()) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(yieldDef->GetCollectionIndex());
        const int yieldChange = cityBuildings.GetYieldChange(building, yieldType);
        if (yieldChange <= 0) continue;
        income += NormalizeYields(GameCore::FixedPoint(yieldChange), yieldType, &player);
    }

    GameCore::Requirements::Results buildResults;
    city.GetBuildQueue().CanConstruct(building, buildResults, false, false, false, false, false);
    if (buildResults.NeededDistrict == GameCore::DistrictTypes{-1} &&
        buildResults.NeededCivic == GameCore::CivicTypes{-1} &&
        buildResults.NeededTech == GameCore::TechTypes{-1}) {
        income += GameCore::FixedPoint(static_cast<int>(player.GetEra()));
    }

    for (const auto & point : buildingDef->GetGreatPersonPointsReference()) {
        if (!point) continue;
        const auto * pseudoYield = point->GetGreatPersonClassReference()->GetPseudoYieldReference();
        if (!pseudoYield) continue;
        income += NormalizePseudoYields(GameCore::FixedPoint(point->GetPointsPerTurn()),
                                        static_cast<GameCore::PseudoYieldTypes>(pseudoYield->GetCollectionIndex()), &player,
                                        GameCore::PlayerTypes{-1});
    }

    if (buildingDef->IsIsWonder()) {
        income += NormalizePseudoYields(GameCore::FixedPoint(1), GameCore::PSEUDOYIELD_WONDER,
                                        &player, GameCore::PlayerTypes{-1});
        const auto era = GameCore::Rules::Era::Get().GetEraOfPrereqs(building);
        GameCore::MomentTypes moment{0xd455d571};
        if (era != GameCore::EraTypes{-1} &&
            GameCore::Rules::Era::Get().GetMaxEra(player.GetEras().GetGameEra(), era) == era) {
            moment = GameCore::MomentTypes{0xd26a4edd};
        }
        const int points = GameCore::Game::History::Manager::Get().GetEraScore(moment, player.GetID());
        if (points > 0) {
            income += NormalizePseudoYields(GameCore::FixedPoint(points),
                                            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player,
                                            GameCore::PlayerTypes{-1});
        }
    }

    if (buildingDef->GetOuterDefenseHitPoints().IsValid()) {
        GameCore::FixedPoint priority(0);
        if (city.GetDistricts().GetList().size() >= 2) priority += GameCore::FixedPoint(1);
        if (city.IsCapital()) priority += GameCore::FixedPoint(2);
        if (city.GetBuildings().HasAnyWonders()) priority += GameCore::FixedPoint(1);
        priority += GameCore::FixedPoint(1 + city.GetPopulation() / 5);
        if (city.GetCityBuildAI().IsUnderThreat())
            priority += GameCore::FixedPoint(city.GetCityBuildAI().GetCityThreat());
        if (player.GetDiplomacy().IsAtWarWithAnyMajorCiv()) {
            priority += GameCore::FixedPoint(2);
            for (const auto & playerCity : player.GetCities()) {
                if (playerCity.GetCityBuildAI().IsUnderThreat()) {
                    priority += GameCore::FixedPoint(4);
                    break;
                }
            }
        }
        if (city.GetBuildings().HasBuilding(building) &&
            city.GetCombat().GetHighestOuterDefenseDamage() > 0) {
            priority *= GameCore::FixedPoint(4);
        }

        const int defense = city.GetDistrict().GetDefenseStrength(true).AsInt();
        for (const auto * major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!player.GetDiplomacy().IsAtWarWith(major->GetID()) &&
                !player.GetDiplomacy().HasDenounced(major->GetID()) &&
                !player.GetDiplomacy().HasBeenDenouncedBy(major->GetID())) continue;
            if (major->GetStats().GetMaxMeleeStrengthTrained() > defense) {
                priority *= GameCore::FixedPoint(2);
                break;
            }
        }
        income += priority;
    }
    income += GameCore::FixedPoint(buildingDef->GetOuterDefenseStrength());

    for (const auto & greatWork : buildingDef->GetGreatWorkCollection()) {
        if (!greatWork) continue;
        GameCore::FixedPoint slotValue(greatWork->GetNumSlots());
        GameCore::FixedPoint percent(35);
        slotValue = slotValue.ScaleByPercentage(percent, nullptr);
        const auto slotType = Definition::Utility::NameToGreatWorkSlotType(
            greatWork->GetGreatWorkSlotTypeHash());
        for (const auto & playerCity : player.GetCities()) {
            if (playerCity.GetBuildings().GetNumFreeSlots(slotType) > 0) {
                GameCore::FixedPoint freeSlotPercent(80);
                slotValue = slotValue.ScaleByPercentage(freeSlotPercent, nullptr);
                break;
            }
        }
        GameCore::FixedPoint baseValue(0);
        for (const auto & object : greatWork->GetValidObjectTypes()) {
            if (!object) continue;
            const auto pseudoYield = static_cast<GameCore::PseudoYieldTypes>(
                object->GetPseudoYieldReference()->GetCollectionIndex());
            GameCore::FixedPoint greatWorkValue = NormalizePseudoYields(
                slotValue, pseudoYield, &player, GameCore::PlayerTypes{-1});
            if (baseValue < greatWorkValue) baseValue = greatWorkValue;
        }
        income += baseValue;
    }

    int numPrereqsNeeded = 0;
    const auto * firstPrereqBuilding = buildingDef;
    const auto * prereqBuildingCollection = &firstPrereqBuilding->GetPrereqBuildingCollection();
    while (prereqBuildingCollection->GetCount()) {
        firstPrereqBuilding = prereqBuildingCollection->At(0);
        if (!firstPrereqBuilding) break;
        ++numPrereqsNeeded;
        prereqBuildingCollection = &firstPrereqBuilding->GetPrereqBuildingCollection();
    }
    income *= GameCore::FixedPoint(2 * numPrereqsNeeded + 1);
    if (buildingDef->GetMaintenance()) {
        income -= NormalizeYields(GameCore::FixedPoint(buildingDef->GetMaintenance()),
                                  GameCore::YIELD_GOLD, &player);
    }

    GameCore::FixedPoint totalValue = DiscountIncomeStream(income, discountRate, endTurn) -
                                      DiscountIncomeStream(income, discountRate, startTurn);
    if (buildingDef->GetEntertainment() > 0) {
        if (buildingDef->GetRegionalRange() <= 1) {
            totalValue += AmenityValue(player, city, 1, discountRate, startTurn, endTurn);
        } else {
            GameCore::FixedPoint cityValue(0);
            for (const auto & playerCity : player.GetCities()) {
                if (playerCity.IsDelayedDeath()) continue;
                if (Context::Globals::GetMap()->GetPlotDistance(playerCity.GetLocation(), city.GetLocation()) >
                    buildingDef->GetRegionalRange()) continue;
                cityValue += AmenityValue(player, playerCity, 1, discountRate, startTurn, endTurn);
            }
            if (cityValue > GameCore::FixedPoint(50)) cityValue = GameCore::FixedPoint(50);
            totalValue += cityValue;
        }
    } else if (buildingDef->GetRegionalRange() >= 2) {
        bool hasNeededResource = false;
        bool lookForCitiesThatNeedPower = false;
        if (buildingDefXp2) {
            const auto * fuel = buildingDefXp2->GetResourceTypeConvertedToPowerReference();
            if (fuel) {
                hasNeededResource = player.GetResources().HasResource(
                    static_cast<GameCore::ResourceTypes>(fuel->GetCollectionIndex()),
                    GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED);
                lookForCitiesThatNeedPower = true;
            }
        }
        if (lookForCitiesThatNeedPower && !hasNeededResource) {
            totalValue = 0;
        } else {
            int numCities = 0;
            for (const auto & playerCity : player.GetCities()) {
                if (Context::Globals::GetMap()->GetPlotDistance(playerCity.GetLocation(), city.GetLocation()) >
                    buildingDef->GetRegionalRange()) continue;
                if (!lookForCitiesThatNeedPower ||
                    playerCity.GetPower().GetMissingPower() > GameCore::FixedPoint(0) ||
                    playerCity.GetID() == city.GetID()) ++numCities;
            }
            GameCore::FixedPoint rangeValueAdded(numCities);
            totalValue *= rangeValueAdded;
        }
    }

    if (buildingDefXp2 && buildingDefXp2->GetRequiredPower() > 0) {
        totalValue += PowerValue(player, city, -buildingDefXp2->GetRequiredPower(),
                                 discountRate, startTurn, endTurn);
    }
    if (buildingDefXp2 && buildingDefXp2->IsBlocksCoastalFlooding()) {
        int numFloodablePlots = 0;
        int numFloodablePlotsWithDistricts = 0;
        const auto & coastalLowlands = GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands();
        auto countFloodPlots = [&numFloodablePlots, &numFloodablePlotsWithDistricts,
                                &coastalLowlands](GameCore::PlotCoord location) {
            const int plotIndex = Context::Globals::GetMap()->GetPlotIndex(location);
            if (coastalLowlands.GetCoastalLowlandType(plotIndex) == GameCore::CoastalLowlandTypes{-1} ||
                coastalLowlands.IsSubmerged(plotIndex)) return;
            ++numFloodablePlots;
            if (Context::Globals::GetMap()->GetPlot(location)->GetCityAttributes().GetDistrictType() !=
                GameCore::DistrictTypes{-1}) ++numFloodablePlotsWithDistricts;
        };
        coastalLowlands.EnumerateCityCoastalLowlands(city.GetComponentID(),
                                          countFloodPlots);
        const int numFloodedPlots = numFloodablePlots * 100 + numFloodablePlotsWithDistricts * 1500;
        totalValue += GameCore::FixedPoint(numFloodedPlots);
        if (numFloodablePlots == 0) totalValue = 0;
    }

    for (const auto & unit : buildingDef->GetUnitsPermittedCollection()) {
        if (!unit) continue;
        const auto * pseudoYield = unit->GetPseudoYieldReference();
        if (pseudoYield && static_cast<GameCore::PseudoYieldTypes>(pseudoYield->GetCollectionIndex()) ==
                               GameCore::PSEUDOYIELD_UNIT_ARCHAEOLOGIST)
            continue;
        totalValue += Value(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()), discountRate,
                            startTurn, endTurn, player, city);
    }
    if (buildingDef->GetHousing() > 0) {
        totalValue += HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
                                           city.GetPopulation(), buildingDef->GetHousing(), startTurn, endTurn);
    }
    if (player.GetCulture().IsCultureBombTrigger(building, nullptr)) {
        const auto * map = Context::Globals::GetMap();
        const auto * mapPlot = map->GetPlot(plot.IsValid() ? plot : city.GetLocation());
        totalValue += CultureBombValue(discountRate, startTurn, endTurn, mapPlot, city);
    }

    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Building = building;
    analysis.City = &city;
    analysis.CityId = city.GetComponentID();
    analysis.Player = &player;
    analysis.DiscountRate = discountRate.AsFloat();
    if (plot.IsValid()) analysis.Plot = Context::Globals::GetMap()->GetPlot(plot);
    totalValue += ModifierValue(analysis, mods, changes);
    if (changes.size() == 0 && plot.IsValid()) {
        auto & change = changes.emplace_back();
        change.Location = plot;
        change.PlotIndex = Context::Globals::GetMap()->GetPlotIndex(plot);
        change.AddedWonder = building;
        totalValue += AdjacenciesWithChanges(plot, changes, discountRate, startTurn, endTurn, player, city);
    }
    return totalValue;
}

} // namespace GameCore::AI


namespace GameCore::AI {

// Linux XP2 RVA 0x21cf190
GameCore::FixedPoint ValueManager::Value(
    GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts) {
    auto value = WarValue(discountRate, startTurn, player, opponent);
    if (value == INVALID_PV || ignoreCosts) return value;
    value += WarCost(discountRate, startTurn, player, opponent);
    if (war != static_cast<GameCore::WarTypes>(-1))
        value += WarmongerCost(war, discountRate, startTurn, player, opponent);
    return value;
}

// Linux XP2 RVA 0x21ca0b0
GameCore::FixedPoint ValueManager::DiscountTimedIncomeStream(
    GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime) {
    if (startTime == endTime) return DiscountFixedAmount(initial, discount, startTime);
    return DiscountIncomeStream(initial, discount, endTime) -
           DiscountIncomeStream(initial, discount, startTime);
}

// Linux XP2 RVA 0x21cd260
GameCore::FixedPoint ValueManager::DiscountFixedAmount(
    GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time) {
    if (time == 0) return initial;
    if (time < 0) return GameCore::FixedPoint{0};
    GameCore::FixedPoint firstOrder =
        discount * GameCore::FixedPoint{time} * GameCore::FixedPoint{0.01f} * discount;
    GameCore::FixedPoint secondOrder =
        firstOrder * GameCore::FixedPoint{time - 1} * GameCore::FixedPoint{0.01f} * discount;
    GameCore::FixedPoint thirdOrder =
        secondOrder * GameCore::FixedPoint{time - 2} * GameCore::FixedPoint{0.01f} * discount;
    GameCore::FixedPoint base =
        thirdOrder * GameCore::FixedPoint{-0.16667f} +
        secondOrder * GameCore::FixedPoint{0.5f} - firstOrder + GameCore::FixedPoint{1};
    base = std::max(base, GameCore::FixedPoint{0});
    if (base <= GameCore::FixedPoint{1}) return initial * base;
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x21c4a50
GameCore::FixedPoint ValueManager::NormalizePseudoYields(
    GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield,
    const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent) {
    if (yield == GameCore::PseudoYieldTypes{-1} ||
        !GameCore::Definitions::GetPseudoYieldDefinitions().At(static_cast<unsigned>(yield)))
        return GameCore::FixedPoint{0};
    GameCore::FixedPoint weight{
        GameCore::Definitions::GetPseudoYieldDefinitions().At(static_cast<unsigned>(yield))->GetDefaultValue()};
    GameCore::FixedPoint factor{1};
    if (player) {
        factor += player->GetGrandStrategicAI().PseudoYieldBonus(yield);
        const auto diplomatic = player->GetDiplomaticAI().PseudoYieldBonus(yield, opponent);
        if (factor * diplomatic < GameCore::FixedPoint{0} && diplomatic.Abs() > factor.Abs())
            factor = factor.IsPositive() ? 0.1f : -0.1f;
        else
            factor += diplomatic;
    }
    initial *= weight * factor;
    return initial;
}

// Linux XP2 RVA 0x21c3030
GameCore::FixedPoint ValueManager::ModifierValue(
    GameCore::AI::GameModifierAnalysis & modInfo, const ModList & mods,
    GameCore::AI::AiMapChanges & changes) {
    GameCore::FixedPoint modValue{0};
    const GameCore::AI::GameEffectAnalyzer & effectAnalyzer =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
    (void)effectAnalyzer;
    for (const auto & analyzer : mods) {
        GameCore::AI::GameModifierAnalysis tempAnalysis(modInfo);
        if (!effectAnalyzer.AnalyzeModifier(tempAnalysis, analyzer, changes)) continue;
        if (tempAnalysis.Yield != GameCore::YieldTypes{-1}) {
            modValue += NormalizeYields(
                GameCore::FixedPoint{tempAnalysis.ExpectedBonusValue}, tempAnalysis.Yield, nullptr);
            tempAnalysis.Yield = GameCore::YieldTypes{-1};
        } else {
            int maxMag = tempAnalysis.ExpectedBonusValue;
            if (maxMag < -0x7fffff) maxMag = -0x7fffff;
            if (maxMag > 0x7fffff) maxMag = 0x7fffff;
            modValue += GameCore::FixedPoint{maxMag};
        }
    }
    return modValue;
}

// Linux XP2 RVA 0x21d0a00
GameCore::UnitTypes ValueManager::GetCheapestBuilderForImprovement(
    GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player) {
    const auto * const & improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement));
    if (improvementDef) {
        const auto & validBuildUnits = improvementDef->GetValidBuildUnits();
        auto builderIterator = validBuildUnits.begin();
        const auto validBuildUnitsEnd = validBuildUnits.end();
        if (builderIterator != validBuildUnitsEnd) {
            GameCore::UnitTypes bestBuilder{-1};
            int bestCost = 0;
            do {
            const auto * const & validBuilder = *builderIterator;
            if (!validBuilder) {
                ++builderIterator;
                continue;
            }
            const auto builder = static_cast<GameCore::UnitTypes>(
                validBuilder->GetUnitReference()->GetCollectionIndex());
            if (!player.GetUnits().CanEverTrain(builder) && player.GetUnits().GetNumUnitsOfType(builder) <= 0) {
                ++builderIterator;
                continue;
            }
            int builderCost = 0;
            if (validBuilder->IsConsumesCharge()) builderCost = player.GetUnits().GetCost(builder);
            if (bestBuilder == GameCore::UnitTypes{-1} || builderCost < bestCost) {
                bestBuilder = builder;
                bestCost = builderCost;
            }
            ++builderIterator;
            } while (builderIterator != validBuildUnitsEnd);
            return bestBuilder;
        }
    }
    return GameCore::UnitTypes{-1};
}

// Linux XP2 RVA 0x21d2470
GameCore::FixedPoint ValueManager::TradeRouteValue(
    const GameCore::Player::Instance * player, GameCore::FixedPoint discount,
    int startTurn, int endTurn, int extraRoutes) {
    if (!player) return GameCore::FixedPoint{0};
    int numTraders = 0;
    const auto & units = player->GetUnits();
    for (const auto & unit : units)
        numTraders += unit.GetDefinition()->IsMakeTradeRoute();
    if (numTraders >= player->GetTrade().GetOutgoingRouteCapacity() + extraRoutes)
        return GameCore::FixedPoint{0};

    auto bestTradeValue = GetBestTradeRouteValue(player);
    bestTradeValue = DiscountTimedIncomeStream(
        bestTradeValue, discount, startTurn, std::min(startTurn + 30, endTurn));
    bestTradeValue += NormalizePseudoYields(
        GameCore::FixedPoint{
            GameCore::Game::Eras::Get().GetPlayerEraScorePerTradeRouteCompleted(player->GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, player, GameCore::PlayerTypes{-1});
    const int TRADE_ROUTE_VALUE_MULTIPLIER = 4;
    return bestTradeValue * GameCore::FixedPoint{TRADE_ROUTE_VALUE_MULTIPLIER};
}

// Linux XP2 RVA 0x21d2640
GameCore::FixedPoint ValueManager::AllianceValue(
    GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint worth{0};
    const auto & playerDiplomacy = player.GetDiplomaticAI();
    GameCore::FixedPoint trustValue = playerDiplomacy.GetTrustValue(opponent);
    const GameCore::FixedPoint baseTrust{20};
    const GameCore::FixedPoint scaleValue{0.02f};
    trustValue = trustValue * scaleValue * baseTrust;
    trustValue = std::max(trustValue, -baseTrust);
    trustValue = std::min(trustValue, baseTrust);
    worth = trustValue;
    if (!(worth > GameCore::FixedPoint{0})) return worth;

    const int numCurrentAlliances = player.GetDiplomacy().GetNumAlliances();
    const int currentAllianceLevel = player.GetDiplomacy().GetAllianceLevelWithPlayer(opponent);
    const int myThreatLevel = playerDiplomacy.GetThreatRanking(GameCore::PlayerTypes{player.GetID()});
    const int opponentThreatLevel = playerDiplomacy.GetThreatRanking(opponent);
    if (myThreatLevel >= 2 && numCurrentAlliances < playerDiplomacy.GetNumMajorsMet() / 3)
        worth *= GameCore::FixedPoint{2};
    if (currentAllianceLevel >= 2 && myThreatLevel > opponentThreatLevel)
        worth *= GameCore::FixedPoint{2};
    else
        worth *= GameCore::FixedPoint{
            static_cast<float>(playerDiplomacy.GetNumMajorsMet()) /
            static_cast<float>(std::abs(myThreatLevel - opponentThreatLevel) + 3)};
    return worth;
}

// Linux XP2 RVA 0x21d2860
GameCore::FixedPoint ValueManager::AllianceBenefits(
    GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const ModList * mods) {
    GameCore::FixedPoint value{0};
    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = 30;
    analysis.Player = &player;
    analysis.Opponent = opponent;
    analysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21d3430
GameCore::FixedPoint ValueManager::WarmongerCost(
    GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint value{0};
    const auto & diplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto playerId : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (playerId == player.GetID() || playerId == opponent ||
            !diplomacy.HasMet(player.GetID(), playerId)) continue;
        value += NormalizePseudoYields(GameCore::FixedPoint{0},
            GameCore::PSEUDOYIELD_DIPLOMATIC_BONUS, &player, opponent);
    }
    return value;
}

// Linux XP2 RVA 0x21d35e0
GameCore::FixedPoint ValueManager::InfluenceValue(
    int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn,
    const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient,
    const ModList * mods) {
    if (player.IsAtWarWith(recipient.GetID())) return GameCore::FixedPoint{0};
    GameCore::FixedPoint value{0};
    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.Opponent = GameCore::PlayerTypes{recipient.GetID()};
    analysis.Count = numTokens;
    analysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}


// Linux XP2 RVA 0x21c7040
GameCore::FixedPoint ValueManager::CultureBombValue(
    GameCore::FixedPoint discountRate, int startTurn, int,
    const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    auto & playerManager = GameCore::Player::Manager::GetInstance();
    auto & cityOwner = playerManager.GetPlayer(city.GetOwner());
    const GameCore::PlayerTypes ownerId = cityOwner.GetID();
    const GameCore::PlotCoord cityLocation = city.GetLocation();
    const auto * map = GameCore::Context::Globals::GetMap();
    GameCore::FixedPoint cultureBombValue{0};
    const GameCore::FixedPoint oneGoldValue = DiscountFixedAmount(
        NormalizeYields(GameCore::FixedPoint{0.5f}, GameCore::YIELD_GOLD, &cityOwner),
        discountRate, startTurn);
    const auto cultureBombPlotValue =
        [&cultureBombValue, &city, ownerId, cityLocation, map, oneGoldValue](
            const GameCore::Map::Plot::Instance * neighbor) {
            if (neighbor->GetOwner() == ownerId ||
                map->GetPlotDistance(cityLocation, neighbor->GetLocation()) > 3 ||
                (neighbor->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1) &&
                 neighbor->GetCityAttributes().IsWonderComplete()) ||
                (neighbor->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1) &&
                 neighbor->GetCityAttributes().IsDistrictComplete())) return;
            const auto quote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true);
            cultureBombValue += oneGoldValue * GameCore::FixedPoint{quote};
            if (neighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) return;
            const auto foreignQuote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true);
            cultureBombValue += oneGoldValue * GameCore::FixedPoint{foreignQuote};
            if (neighbor->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) return;
            const auto improvementQuote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true);
            cultureBombValue += oneGoldValue * GameCore::FixedPoint{improvementQuote};
        };
    map->IterateNeighbors(plot, 1, cultureBombPlotValue);
    return cultureBombValue;
}

// Linux XP2 RVA 0x21c71b0
GameCore::FixedPoint ValueManager::AdjacenciesWithChanges(
    const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes,
    GameCore::FixedPoint discountRate, int startTurn, int endTurn,
    const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    GameCore::FixedPoint extraValue{0};
    const auto neighborCheckFcn =
        [&extraValue, &changes, discountRate, startTurn, endTurn, &player, &city](
            const GameCore::Map::Plot::Instance * neighbor) {
            const auto matches = [neighbor](const GameCore::AI::AiMapChange & change) {
                return change.PlotIndex == neighbor->GetIndex();
            };
            (void)std::find_if(changes.begin(), changes.end(), matches);
            GameCore::AI::AiMapChanges baseline;
            baseline.emplace_back();
            GameCore::FixedPoint after;
            GameCore::FixedPoint before;
            const auto wonder = neighbor->GetCityAttributes().GetWonderType();
            if (wonder != static_cast<GameCore::BuildingTypes>(-1)) {
                after = Value(wonder, discountRate, startTurn, endTurn, player, city,
                              neighbor->GetLocation(), changes);
                before = Value(wonder, discountRate, startTurn, endTurn, player, city,
                               neighbor->GetLocation(), baseline);
            } else {
                const auto improvement = neighbor->GetImprovementType();
                if (improvement == static_cast<GameCore::ImprovementTypes>(-1)) return;
                after = Value(improvement, discountRate, startTurn, endTurn, neighbor, city, changes);
                before = Value(improvement, discountRate, startTurn, endTurn, neighbor, city, baseline);
            }
            extraValue += after - before;
        };
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto * plot = map->GetPlot(location);
    map->IterateRing(plot, 1, neighborCheckFcn);
    return extraValue;
}

} // namespace GameCore::AI
