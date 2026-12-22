#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"

#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnitsData.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierDefinitionReference.hpp"
#include "GameCore/AI/ValueHorizon.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f2f30
ACTION_STATE OperationProtectUnits::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    OperationProtectUnitsData & myData = data.OperationProtectUnits;
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    const int * protectPercent = myData.ProtectPercent.Get();
    float damageFraction;
    if (protectPercent) {
        damageFraction = static_cast<float>(*myData.ProtectPercent.Get()) * 0.01f;
    } else {
        damageFraction = 33 * 0.01f;
    }
    myData.EndangeredUnits = false;
    const GameCore::AI::InfluenceMap & influenceMap = owner.GetInfluenceMap();
    for (const GameCore::AI::Operation::OperationTeam & it : *op) {
        if (it.GetEndangeredMembers().size()) {
            myData.EndangeredUnits = true;
            continue;
        }
        for (const unsigned int & unitId : it) {
            GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->GetLocation().IsValid()) continue;

            const float damage = static_cast<float>(unit->GetDamage());
            const float damageNeeded = static_cast<float>(unit->GetMaxDamage()) * damageFraction;
            if (damage >= damageNeeded) {
                myData.EndangeredUnits = true;
                break;
            }

            if (unit->GetDomain() != static_cast<GameCore::DomainTypes>(2)) continue;
            if (unit->GetFormation()->IncludesUnitOfClass(static_cast<GameCore::FormationClassTypes>(3))) continue;
            const GameCore::Map::Plot::Instance * plot = unit->GetPlot();
            if (influenceMap.GetInfluence(plot->GetIndex()) <= 0) continue;
            myData.EndangeredUnits = true;
            break;
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26f3140
void OperationProtectUnits::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    OperationProtectUnitsData & myData = data.OperationProtectUnits;
    GameCore::AI::Operation::Operation * op = currentTree.EditOperation();
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::AI::InfluenceMap & influenceMap = player.GetInfluenceMap();
    const GameCore::PlotCoord & opTarget = op->GetTargetPoint();
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);

    int damageNeededForProtection;
    if (myData.ProtectPercent.Get()) {
        damageNeededForProtection = *myData.ProtectPercent.Get();
    } else {
        damageNeededForProtection = 33;
    }
    int minRangeNeeded;
    if (myData.ProtectOutsideRange.Get()) {
        minRangeNeeded = *myData.ProtectOutsideRange.Get();
    } else {
        minRangeNeeded = -1;
    }
    if (!myData.EndangeredUnits) return;
    for (GameCore::AI::Operation::OperationTeam & team : *op) {
        int currentAdvantage = team.GetStrengthAdvantage();
        for (const unsigned int & endangeredUnit : team.GetEndangeredMembers()) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(endangeredUnit);
            if (!unit) continue;
            if (minRangeNeeded >= 0 && map->GetPlotDistance(opTarget, unit->GetLocation()) < minRangeNeeded) continue;
            if (unit->GetBombardCombat() > 0) continue;

            int retainMoves = 0;
            if (unit->GetExperience().CanPromote()) {
                const float damage = static_cast<float>(unit->GetDamage());
                const float damageNeeded = static_cast<float>(unit->GetMaxDamage()) *
                    (static_cast<float>(damageNeededForProtection) * 0.01f);
                if (damage >= damageNeeded) retainMoves = 1;
            }
            if (unit->GetDefinition()->IsFoundCity() && unit->GetLocation() == op->GetTargetPoint()) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            if (!unit->GetPlot()) continue;
            if (unit->GetPlot()->GetCityAttributes().IsCity()) continue;

            const bool allowSwap = unit->GetDefinition()->IsFoundCity();
            const GameCore::FixedPoint moves = unit->GetFormation()->GetMovesRemaining();
            const GameCore::PlotCoord & target = op->GetTargetPoint();
            const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                unit, moves, nullptr, allowSwap, target, retainMoves);
            unit->SetProcessedTurn(true);
            const uint uiLayerID = unit->GetLocationLayer();
            if (!bestPlot) continue;

            const GameCore::PlotCoord bestLocation = bestPlot->GetLocation();
            const GameCore::Map::ComponentIDFixedVector & plotUnits = map->GetUnits().GetUnits(bestLocation, uiLayerID);
            if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                    unit->GetFormation(), plotUnits, false)) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(bestLocation.x, bestLocation.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            } else {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::MoveTo::MakeRequest(bestLocation.x, bestLocation.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            }

            if (unit->GetMovesRemaining() == GameCore::FixedPoint(0) || bestLocation == unit->GetLocation()) {
                unit->FinishMoves();
            }
            if (log) {
                log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                    op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(), bestLocation.x, bestLocation.y);
            }
        }

        const int promotionHorizon = GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::SHORT);
        ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > unitsToRemove;
        for (unsigned int & unitId : team) {
            GameCore::Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            if (!unit->GetPlot()) continue;
            if (minRangeNeeded >= 0 && map->GetPlotDistance(opTarget, unit->GetLocation()) < minRangeNeeded) continue;

            const uint uiLayerID = unit->GetLocationLayer();
            const int damage = unit->GetDamage();
            const int maxDamage = unit->GetMaxDamage();
            bool endangered = false;
            if (unit->GetDomain() == static_cast<GameCore::DomainTypes>(2) && unit->GetPlot()->IsWater() &&
                !unit->GetFormation()->IncludesUnitOfClass(static_cast<GameCore::FormationClassTypes>(3))) {
                endangered = influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0;
            }
            if (static_cast<float>(damage) < static_cast<float>(maxDamage) *
                    (static_cast<float>(damageNeededForProtection) * 0.01f) && !endangered) continue;

            GameEffects::DatabaseUtility & databaseUtility = GameCore::Context::Globals::GetGame()
                ->GetGameEffects()->GetDatabaseUtility();
            const char * modQuery = GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
            if (unit->GetExperience().CanPromote()) {
                const GameCore::Unit::Experience & experience = unit->GetExperience();
                GameCore::UnitPromotionTypes bestPromotion = static_cast<GameCore::UnitPromotionTypes>(-1);
                GameCore::FixedPoint bestValue(0);
                const GameCore::FixedPoint discount = player.GetGrandStrategicAI().GetPlayerDiscount();
                for (GameCore::Definition::UnitPromotion * const & promotion :
                        GameCore::Definitions::GetUnitPromotionDefinitions()) {
                    const GameCore::UnitPromotionTypes promotionType =
                        static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
                    if (!experience.CanEarnPromotion(promotionType, false)) continue;
                    auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, promotion->GetUnitPromotionType());
                    ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > modList;
                    modList.reserve(modifiers.size());
                    for (std::shared_ptr<GameEffects::IModifierDefinition> & mod : modifiers) {
                        GameCore::AI::ModifierAnalyzer & modAnalyzer = modList.emplace_back();
                        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                            .InitializeModifierAnalysis(mod, modAnalyzer);
                    }
                    GameCore::FixedPoint promotionValue = GameCore::AI::ValueManager::Value(
                        promotionType, discount, 0, promotionHorizon, *unit, &modList);
                    if (promotionValue > bestValue) {
                        bestValue = promotionValue;
                        bestPromotion = promotionType;
                    }
                }
                if (bestPromotion != static_cast<GameCore::UnitPromotionTypes>(-1)) {
                    GameCore::Unit::Commands::Request request;
                    GameCore::Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                    GameCore::Unit::Operations::Manager::Edit().Clear(unit);
                    GameCore::Unit::Commands::Manager & commands = GameCore::Unit::Commands::Manager::Edit();
                    if (commands.CanStart(unit, request, false, nullptr)) commands.Start(unit, request);
                    unit->SetProcessedTurn(true);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Promote",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType());
                    }
                }
            }

            if (unit->GetBombardCombat() > 0) continue;
            if (unit->GetDomain() == static_cast<GameCore::DomainTypes>(0)) {
                if (GameCore::Rules::Movement::Get().GetDiplomaticTerritory(player.GetID(), unit->GetPlot()) !=
                    static_cast<GameCore::TerritoryTypes>(1)) {
                    unitsToRemove.push_back(unit);
                    continue;
                }
            }

            if (unit->GetDomain() == static_cast<GameCore::DomainTypes>(2) && unit->GetPlot()->IsWater()) {
                const GameCore::FixedPoint moves = unit->GetFormation()->GetMovesRemaining();
                const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                    unit, moves, nullptr, false, opTarget, 0);
                unit->SetProcessedTurn(true);
                const uint uiLayerID = unit->GetLocationLayer();
                if (bestPlot && bestPlot->GetLocation() != unit->GetLocation()) {
                    const GameCore::PlotCoord bestLocation = bestPlot->GetLocation();
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        map->GetUnits().GetUnits(bestLocation, uiLayerID);
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                            unit->GetFormation(), plotUnits, false)) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                                bestLocation.x, bestLocation.y, 0), GameCore::Unit::Operations::USE_REQUEST);
                    } else {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                bestLocation.x, bestLocation.y, 0), GameCore::Unit::Operations::USE_REQUEST);
                    }
                    unit->FinishMoves();
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            bestLocation.x, bestLocation.y);
                    }
            currentAdvantage = unit->GetCombat(false) > unit->GetRangedCombat()
                ? unit->GetCombat(false) : unit->GetRangedCombat();
                }
                if (unit->IsDelayedDeath()) continue;
            }

            if (unit->CanMove()) {
                GameCore::Unit::Operations::Request request = GameCore::Unit::Operations::Pillage::MakeRequest();
                if (GameCore::Unit::Operations::Manager::Edit().CanStart(unit, request, nullptr, false, nullptr)) {
                    const GameCore::Map::Plot::Instance * unitPlot = unit->GetPlot();
                    const GameCore::DistrictTypes eDistrict = unitPlot->GetCityAttributes().GetDistrictType();
                    const GameCore::ImprovementTypes eImprovement = unitPlot->GetImprovementType();
                    int plunderAmt;
                    if (eDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
                        plunderAmt = GameCore::Rules::Combat::Get().CalculatePlunder(unit, eDistrict);
                    } else if (eImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
                        plunderAmt = GameCore::Rules::Combat::Get().CalculatePlunder(unit, eImprovement);
                    } else {
                        plunderAmt = 0;
                    }
                    if (plunderAmt > 0) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::Pillage::MakeRequest(),
                            GameCore::Unit::Operations::USE_REQUEST);
                        if (log) {
                            const GameCore::PlotCoord location = unitPlot->GetLocation();
                            log->Message("%d, %d, %s, Operation Protect Units, %s, Plunder %d %d",
                                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                                location.x, location.y);
                        }
                    }
                }
            }
            if (unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (player.IsBarbarian()) continue;

            if (unit->GetPlot()->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
                player.IsAtWarWith(unit->GetPlot()->GetOwner())) {
                // War territory is handled by the common retreat path below.
            } else if (influenceMap.GetInfluence(unit->GetLocation()) <= 0) {
                continue;
            }

            const GameCore::FixedPoint moves = unit->GetFormation()->GetMovesRemaining();
            const GameCore::PlotCoord retreatGoal;
            const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                unit, moves, nullptr, false, retreatGoal, 0);
            if (bestPlot && bestPlot->GetLocation() != unit->GetLocation()) {
                const GameCore::PlotCoord bestLocation = bestPlot->GetLocation();
                const uint uiLayerID = unit->GetLocationLayer();
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    map->GetUnits().GetUnits(bestLocation, uiLayerID);
                if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        unit->GetFormation(), plotUnits, false)) {
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                            bestLocation.x, bestLocation.y, 0), GameCore::Unit::Operations::USE_REQUEST);
                } else {
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                            bestLocation.x, bestLocation.y, 0), GameCore::Unit::Operations::USE_REQUEST);
                }
                unit->FinishMoves();
                if (log) {
                    log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                        op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                        bestLocation.x, bestLocation.y);
                }
                if (unit->IsDelayedDeath()) continue;
            }

            GameCore::Unit::Operations::Request request;
            if (unit->IsFortifyable()) {
                request = GameCore::Unit::Operations::Fortify::MakeRequest();
            } else {
                request = GameCore::Unit::Operations::SkipTurn::MakeRequest();
            }
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, request, GameCore::Unit::Operations::USE_REQUEST);
            unit->SetProcessedTurn(true);
            unit->FinishMoves();
            if (log) {
                log->Message("%d, %d, %s, Operation Protect Units, %s, Fortify",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                    op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType());
            }
        }
        for (GameCore::Unit::Instance * unit : unitsToRemove) op->RemoveUnit(unit);
    }
}

} // namespace GameCore::AI::BehaviorTree
