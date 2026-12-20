#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Platform/JobSet.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5c80
ACTION_STATE FindTargetsNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance& owner,
                                     BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    auto& request = data.get<FindTargetsData>();
    auto* districts = request.District.Get();
    if (districts) districts->clear();
    auto* buildings = request.Buildings.Get();
    if (buildings) buildings->clear();
    if (request.ContractValue.Get()) *request.ContractValue.Get() = 100;
    if (!request.NearestOwnedCity.Get() || !*request.NearestOwnedCity.Get()) return BT_FAILURE;

    std::vector<unsigned> ids;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ids);
    auto& manager = currentTree.manager();
    if (!manager.game || !manager.game->global_ai || !manager.grants)
        throw std::logic_error("target search needs global AI and a live unit roster");
    auto& ai = manager.game->GetGlobalAi();
    std::vector<NearestCityJob> jobs;
    jobs.reserve(ids.size());
    {
        Simulation::JobSubmission submission(ai.m_aiJobList);
        for (auto id : ids) {
            auto& job = jobs.emplace_back();
            job.Initialize(owner, id, DistrictTypes{-1});
            ai.SubmitJob(job, "Nearest City Search");
        }
        ai.RunJobs();
    }
    ai.WaitForJobs();

    FixedPointT<8> bestValue(0);
    BuildingTypes bestBuilding{-1};
    bool found = false, needsBuilding = false;
    const auto roster = manager.grants->players.find(owner.GetID());
    if (roster == manager.grants->players.end()) return BT_FAILURE;
    for (auto job : jobs) {
        auto* unit = roster->second.FindByID(job.GetUnit());
        if (!unit) continue;
        if (job.GetPlot().IsValid()) {
            unit->SetAiGoal(job.GetPlot());
            found = true;
            continue;
        }
        const auto district = job.GetNeededDistrict();
        if (district == DistrictTypes{-1} && !job.GetNeedsGreatWorkBuilding()) continue;
        if (!owner.roster) throw std::logic_error("target requests need a live turn manager");
        owner.roster->manager.SetProcessedTurn(unit->GetID(), true);
        if (district != DistrictTypes{-1}) {
            if (districts) districts->emplace_back(district, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY);
            continue;
        }
        needsBuilding = true;
        if (!buildings) continue;
        if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
            throw std::logic_error("Great Work requests need the definition repository");
        const auto* individual = Definitions::GetGreatPersonIndividualDefinitions().At(int(unit->GetGreatPerson().GetIndividual()));
        if (!individual) throw std::logic_error("Great Work requests need the individual definition");
        for (const auto* work : individual->GetGreatWorkCollection()) {
            if (!work) continue;
            for (const auto* building : work->GetBuildingCollection()) {
                if (!building) continue;
                const auto type = BuildingTypes(building->GetCollectionIndex());
                const auto* cities = owner.GetCities();
                if (!cities) throw std::logic_error("Great Work requests need the player city list");
                for (auto it = cities->Begin(), end = cities->End(); it != end; ++it) {
                    const auto& city = it->second;
                    if (!city.m_pCityBuildAI) throw std::logic_error("Great Work requests need city AI");
                    const auto& build = city.GetCityBuildAI();
                    const auto* site = build.GetBestLocationFor(type, nullptr, nullptr);
                    FixedPointT<8> value;
                    value.SetRaw(build.BuildingValue(int(type), site ? &site->plot : nullptr));
                    if (value.GetRaw() > bestValue.GetRaw()) {
                        bestValue = value;
                        bestBuilding = type;
                    }
                }
            }
        }
    }
    if (bestBuilding != BuildingTypes{-1} && buildings && needsBuilding)
        buildings->emplace_back(bestBuilding, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY);
    return found ? BT_SUCCESS : BT_FAILURE;
}

// XP2 pending 0x26d61e0
const char * FindTargetsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d61e0: lea    rax,[rip+0x726b6b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d61e7: ret
    */
    xp2::unimplemented(0x26d61e0);
}

} // namespace GameCore::AI::BehaviorTree
