#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Combat/Results.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/CityAttackUnitsNode.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26ddd40
ACTION_STATE CityAttackUnitsNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& currentTree) {
    CityAttackUnitsData& myData = data.CityAttackUnits;
    if (myData.TagHash == 0) {
        uint tagHash = UINT32_MAX;
        const auto* tag = myData.PreferredTag.Get();
        if (tag) {
            tag = myData.PreferredTag.Get();
            if (!tag->IsEmpty()) {
                const auto& definitions = Definitions::GetUnitAiTypeDefinitions();
                const auto* type = definitions.Find(
                    Utilities::MakeHash(myData.PreferredTag.Get()->c_str()));
                tagHash = type->GetCollectionIndex();
            }
        }
        myData.TagHash = tagHash;
    }
    myData.AttackedUnit = static_cast<UnitTypes>(-1);

    IdList cityList;
    owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    if (cityList.size() == 0) return ACTION_STATE::BT_FAILURE;
    if (cityList.size() > 1) return ACTION_STATE::BT_ERROR;

    const City::Instance* city = owner.GetCities().Find(cityList[0]);
    if (!city) return ACTION_STATE::BT_ERROR;
    if (city->IsDelayedDeath()) return ACTION_STATE::BT_FAILURE;

    for (const unsigned int& districtId : city->GetDistricts()) {
        District::Instance* const district = owner.GetDistricts().Find(districtId);
        if (district && district->CanAttack()) return ACTION_STATE::BT_SUCCESS;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26ddf50
void CityAttackUnitsNode::Execute(NodeData& data, BehaviorTree& currentTree, Manager&, Player::Instance& player) {
    CityAttackUnitsData& myData = data.CityAttackUnits;
    if (player.IsHuman()) return;

    IdList cityList;
    player.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    City::Instance* city = player.GetCities().Find(cityList[0]);
    const Map::Instance* map = Context::Globals::GetMap();
    const AI::Targets& targets = player.GetTargets();

    for (const unsigned int& districtId : city->GetDistricts()) {
        District::Instance* const district = player.GetDistricts().Find(districtId);
        if (district && !district->IsMarkedForDelete() && district->CanAttack()) {
            const int range = district->GetAttackRange();
            PlotCoord cityLocation = district->GetLocation();
            bool targetIsPreferred = false;
            bool canKillTarget = false;
            int bestDamage = 0;
            int curTargetDamage = 0;
            PlotCoord attackPos;
            AI::TargetList validTargets = targets.GetTargetList().Filter(
                [map, range, cityLocation](const AI::AiTarget& target) {
                    return target.TargetType >= AI::TARGET_LOW_PRIORITY_UNIT &&
                        target.TargetType <= AI::TARGET_HIGH_PRIORITY_UNIT &&
                        map->GetPlotDistance(cityLocation, target.Location) <= range;
                });

            for (AI::AiTarget& target : validTargets) {
                Unit::Instance* targetUnit = Unit::CManager::EditUnit(target.TargetId);
                if (targetUnit && !targetUnit->IsDelayedDeath()) {
                    const bool curUnitIsPreferred = myData.TagHash != UINT32_MAX &&
                        player.GetGrandStrategicAI().GetUnitProduction().HasUnitAiType(
                            targetUnit->GetType(), static_cast<UnitAITypes>(myData.TagHash));
                    if ((curUnitIsPreferred == targetIsPreferred || !targetIsPreferred) &&
                        Unit::Sight::Manager::CanSeePlot(nullptr, player.GetID(), range, cityLocation, target.Location)) {
                        Combat::Results simulatedCombat;
                        simulatedCombat.SetType(CombatTypes::COMBAT_RANGED);
                        simulatedCombat.SetDistrict(Combat::MEMBER_ATTACKER, district);
                        simulatedCombat.SetUnit(Combat::MEMBER_DEFENDER, targetUnit);
                        simulatedCombat.SetLocation(targetUnit->GetLocation());
                        Combat::Manager::GenerateCombatResults(&simulatedCombat, true, true);
                        const int attackDamage = simulatedCombat.GetDamageTo(Combat::MEMBER_DEFENDER);
                        const int curDamage = targetUnit->GetDamage();
                        const bool killingAttack = targetUnit->GetDamage() + attackDamage >= targetUnit->GetMaxDamage();
                        if ((!canKillTarget || killingAttack) &&
                            curDamage + attackDamage > bestDamage + curTargetDamage) {
                            attackPos = targetUnit->GetLocation();
                            myData.AttackedUnit = targetUnit->GetType();
                            curTargetDamage = curDamage;
                            bestDamage = attackDamage;
                            canKillTarget = killingAttack;
                            targetIsPreferred = curUnitIsPreferred;
                        }
                    }
                }
            }

            if (bestDamage > 0) {
                City::Commands::Request attackRequest;
                City::Commands::RangeAttack::MakeRequest(attackPos, &attackRequest);
                if (City::Commands::Manager::Edit().CanStart(city, district, attackRequest, false, nullptr)) {
                    City::Commands::Manager::Edit().Start(city, district, attackRequest);
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
