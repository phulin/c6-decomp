#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "au/GameCore/AI/BehaviorTree/OperationProtectUnits.cpp.h"

// OperationAttack.cpp reads the archived target before copying the
// destination at 0x26f3bdb. GetTargetPoint has no cleanup edge there.
template const GameCore::AI::Operation::OperationTarget&
FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::get() const;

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

    int damageNeededForProtection = myData.ProtectPercent.Get() ? *myData.ProtectPercent.Get() : 33;
    int minRangeNeeded = myData.ProtectOutsideRange.Get() ? *myData.ProtectOutsideRange.Get() : -1;
    if (!myData.EndangeredUnits) return;
    for (GameCore::AI::Operation::OperationTeam & team : *op) {
        int currentAdvantage = team.GetStrengthAdvantage();
        for (const unsigned int & endangeredUnit : team.GetEndangeredMembers()) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(endangeredUnit);
            if (!unit) continue;
            if (minRangeNeeded >= 0 && map->GetPlotDistance(opTarget, unit->GetLocation()) < minRangeNeeded) continue;
            if (unit->GetBombardCombat() > 0) continue;

            int retainMoves = 0;
            if (unit->GetExperience().CanPromote() && unit->GetDamage() >=
                    (damageNeededForProtection * 0.01f) * unit->GetMaxDamage()) {
                retainMoves = 1;
            }
            if (unit->GetDefinition()->IsFoundCity() && unit->GetLocation() == op->GetTargetPoint()) continue;
            if (unit->IsDelayedDeath() || !(unit->GetMovesRemaining() > GameCore::FixedPoint(0)) ||
                !unit->GetPlot() || unit->GetPlot()->GetCityAttributes().IsCity()) continue;

            bool allowSwap = unit->GetDefinition()->IsFoundCity();
            const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                unit, unit->GetFormation()->GetMovesRemaining(), nullptr, allowSwap,
                op->GetTargetPoint(), retainMoves);
            unit->SetProcessedTurn(true);
            const uint uiLayerID = unit->GetLocationLayer();
            if (!bestPlot) continue;

            const GameCore::Map::ComponentIDFixedVector & plotUnits =
                map->GetUnits().GetUnits(bestPlot->GetLocation(), uiLayerID);
            if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                    unit->GetFormation(), plotUnits, false)) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                        bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            } else {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                        bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            }

            if (unit->GetMovesRemaining() == GameCore::FixedPoint(0) ||
                bestPlot->GetLocation() == unit->GetLocation()) {
                unit->FinishMoves();
            }
            if (log) {
                log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                    op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                    bestPlot->GetLocation().x, bestPlot->GetLocation().y);
            }
            currentAdvantage = unit->GetCombat(false) > unit->GetRangedCombat()
                ? unit->GetCombat(false) : unit->GetRangedCombat();
        }

        int promotionHorizon = GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::SHORT);
        ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > unitsToRemove;
        for (unsigned int & unitId : team) {
            GameCore::Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || !(unit->GetMovesRemaining() > GameCore::FixedPoint(0)) ||
                !unit->GetPlot() || (minRangeNeeded >= 0 &&
                    map->GetPlotDistance(opTarget, unit->GetLocation()) < minRangeNeeded)) continue;

            const uint uiLayerID = unit->GetLocationLayer();
            bool endangered = unit->GetDamage() >= (damageNeededForProtection * 0.01f) * unit->GetMaxDamage();
            endangered |= unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && unit->GetPlot()->IsWater() &&
                !unit->GetFormation()->IncludesUnitOfClass(GameCore::FormationClassTypes::FORMATION_CLASS_NAVAL) &&
                influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0;
            if (!endangered) continue;

            GameEffects::DatabaseUtility & databaseUtility = GameCore::Context::Globals::GetGame()
                ->GetGameEffects()->GetDatabaseUtility();
            const char * modQuery = GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
            if (unit->GetExperience().CanPromote()) {
                const GameCore::Unit::Experience & experience = unit->GetExperience();
                GameCore::UnitPromotionTypes bestPromotion = static_cast<GameCore::UnitPromotionTypes>(-1);
                GameCore::FixedPoint bestValue(0);
                GameCore::FixedPoint discount = player.GetGrandStrategicAI().GetPlayerDiscount();
                for (GameCore::Definition::UnitPromotion * const & promotion :
                        GameCore::Definitions::GetUnitPromotionDefinitions()) {
                    GameCore::UnitPromotionTypes promotionType =
                        static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
                    if (!experience.CanEarnPromotion(promotionType, false)) continue;
                    auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, promotion->GetUnitPromotionType());
                    ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > modList;
                    modList.reserve(static_cast<uint>(modifiers.size()));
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
                    if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                        GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
                    unit->SetProcessedTurn(true);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Promote",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType());
                    }
                }
            }

            if (unit->GetBombardCombat() > 0) continue;
            if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA && unit->GetPlot() &&
                GameCore::Rules::Movement::Get().GetDiplomaticTerritory(player.GetID(), unit->GetPlot()) !=
                    GameCore::TerritoryTypes::FRIENDLY_TERRITORY) {
                unitsToRemove.push_back(unit);
                continue;
            }

            if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && unit->GetPlot()->IsWater()) {
                const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                    unit, unit->GetFormation()->GetMovesRemaining(), nullptr, false,
                    op->GetTargetPoint(), 0);
                unit->SetProcessedTurn(true);
                const uint uiLayerID = unit->GetLocationLayer();
                if (bestPlot) {
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        map->GetUnits().GetUnits(bestPlot->GetLocation(), uiLayerID);
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                            unit->GetFormation(), plotUnits, false)) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    } else {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    }
                    if (unit->GetMovesRemaining() == GameCore::FixedPoint(0) ||
                        bestPlot->GetLocation() == unit->GetLocation()) {
                        unit->FinishMoves();
                    }
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            bestPlot->GetLocation().x, bestPlot->GetLocation().y);
                    }
                    if (unit->IsDelayedDeath()) continue;
                }
            }

            if (unit->CanMove() && GameCore::Unit::Operations::Manager::Edit().CanStart(
                    unit, GameCore::Unit::Operations::Pillage::MakeRequest(), nullptr, false, nullptr)) {
                const GameCore::Map::Plot::Instance * const unitPlot = unit->GetPlot();
                GameCore::DistrictTypes eDistrict = unitPlot->GetCityAttributes().GetDistrictType();
                GameCore::ImprovementTypes eImprovement = unitPlot->GetImprovementType();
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
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Plunder %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            unitPlot->GetLocation().x, unitPlot->GetLocation().y);
                    }
                }
                if (unit->IsDelayedDeath()) continue;
            }
            if (!unit->CanMove()) continue;
            if (player.IsBarbarian()) continue;

            if ((unit->GetPlot()->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
                 player.IsAtWarWith(unit->GetPlot()->GetOwner())) ||
                influenceMap.GetInfluence(unit->GetLocation()) > 0) {
                const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                    unit, unit->GetFormation()->GetMovesRemaining(), nullptr, false, GameCore::PlotCoord(), 0);
                unit->SetProcessedTurn(true);
                if (bestPlot && bestPlot->GetLocation() != unit->GetLocation()) {
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        map->GetUnits().GetUnits(bestPlot->GetLocation(), uiLayerID);
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                            unit->GetFormation(), plotUnits, false)) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    } else {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    }
                    unit->FinishMoves();
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            bestPlot->GetLocation().x, bestPlot->GetLocation().y);
                    }
                    if (unit->IsDelayedDeath()) continue;
                }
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
