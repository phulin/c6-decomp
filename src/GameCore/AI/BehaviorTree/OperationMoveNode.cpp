#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "Simulation/OperationActors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Commands/Relocation.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Hex/GridPolicy_Base.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {
namespace {
bool pastRally(const PlotCoord& unit, const PlotCoord& rally, const PlotCoord& target) {
    const auto hex = [](const PlotCoord& p) { return HEXVec_i(Simulation::Hexspace::PlotXToX(p), p.y); };
    const auto a = hex(unit), b = hex(rally), c = hex(target);
    const auto product = [](unsigned x, unsigned y, unsigned z) { return (x - y) * (y - z); };
    return int(product(a.i, b.i, c.i) + product(a.j, b.j, c.j) + product(a.k, b.k, c.k)) < 0;
}

using MoveCandidates = std::vector<const Unit::Instance*>;

// XP2 expands the connected group one band at a time. Only the most recent
// band participates in ordering and admitting the next one.
MoveCandidates::iterator connectedEnd(MoveCandidates& units, const Map::IInstance& map,
                                      PlotCoord point, int spacing, bool first) {
    auto start = units.begin();
    auto end = std::find_if_not(start, units.end(), [&](auto* u) {
        return map.GetPlotDistance(u->GetLocation(), point) <= spacing;
    });
    while (first && spacing > 0 && start != end) {
        const auto nearest = [&](auto* unit) {
            int best = -1;
            for (auto it = start; it != end; ++it) {
                const auto d = map.GetPlotDistance(unit->GetLocation(), (*it)->GetLocation());
                if (best < 0 || d < best) best = d;
            }
            return best;
        };
        std::sort(end, units.end(), [&](auto* a, auto* b) { return nearest(a) < nearest(b); });
        // The scan at 0x26fb2cd starts at the beginning of the current band.
        auto next = std::find_if_not(start, units.end(), [&](auto* unit) { return nearest(unit) <= spacing; });
        start = end;
        end = next;
    }
    return end;
}

unsigned operationRegion(const Player::Instance& player, const Map::IInstance::Plot* plot) {
    if (!plot || !player.game->map_instance) return UINT32_MAX;
    const auto* region = player.game->map_instance->View(plot->index).GetRegion();
    return region ? region->GetID() : UINT32_MAX;
}

void alternateDestination(Player::Instance& player, Unit::Instance& unit, PlotCoord& destination, int radius) {
    const auto& map = *player.game->map;
    const auto& occupants = player.game->grants->occupants;
    const auto& formations = *player.game->commands->worlds.formation;
    const auto region = operationRegion(player, map.GetPlot(destination));
    const auto center = destination;
    int best = -1;
    bool sameRegion = false;
    map.IterateNeighbors(center, radius, [&](const auto* plot) {
        const auto candidate = operationRegion(player, plot);
        const bool same = candidate != UINT32_MAX && candidate == region;
        const auto distance = map.GetPlotDistance(unit.GetLocation(), plot->location);
        if (best != -1 && (same == sameRegion ? distance >= best : !same)) return;
        if (unit.GetPlot(map) != plot) {
            const auto layer = unit.GetLocationLayer(occupants);
            for (const auto& other : occupants.GetUnits(plot->location, layer)) {
                if (int(other.GetOwner()) == unit.GetOwner() &&
                    !formations.CanAddUnit(unit.GetOwner(), unit.GetFormationID(*player.game->grants), other.GetID())) return;
            }
        }
        if (!player.game->grants->IsValidLocation(unit, plot->location, 0, nullptr, INT32_MAX)) return;
        best = distance;
        destination = plot->location;
        sameRegion = same;
    });
}

void operationParadrop(Player::Instance& player, Unit::Instance& unit, PlotCoord destination) {
    auto& commands = *player.game->commands;
    Simulation::UnitCommands::Actor actor{commands.worlds.formation->operations(unit), unit, nullptr,
                                          &player.game->processor};
    Unit::Commands::Request request;
    Simulation::UnitCommands::Values results;
    if (!Unit::Commands::Paradrop::MakeRequests(commands, PlotCoord::Default(), request) ||
        !commands.CanStart(actor, request, false, &results)) return;
    const auto& map = *player.game->map;
    const auto* plot = map.GetPlot(destination);
    int best = -1, selected = -1;
    for (auto index : results.arrays[Simulation::RelocationCommands::targets]) {
        const auto distance = map.GetPlotDistance(plot ? plot->index : -1, index);
        if (best < 0 || distance < best) {
            best = distance;
            selected = index;
        }
    }
    if (selected >= 0 && Unit::Commands::Paradrop::MakeRequests(commands, map.GetPlotXY(selected), request))
        commands.Execute(actor, request);
}
} // namespace

// Linux XP2 RVA 0x26fa1d0
GameCore::AI::BehaviorTree::ACTION_STATE OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    auto& state = data.get<OperationMoveData>();
    state.GoodPosition = false;
    if (!Simulation::operationNpc(owner.game->GetConfiguration(owner.id))) return BT_FAILURE;
    auto* operation = currentTree.EditOperation();
    if (!operation) return BT_ERROR;
    const auto& map = *owner.game->map;
    const int spacing = state.InterUnitDistance.Get() ? *state.InterUnitDistance.Get() : 1;
    const int near = state.NearestUnit.Get() ? *state.NearestUnit.Get() : 0;
    if (near < 0) return BT_ERROR;
    if (state.LeaderAiType == UnitAITypes{0}) {
        state.LeaderAiType = UnitAITypes{-1};
        if (const auto* tag = state.LeaderUnitTag.Get()) {
            const auto hash = Utilities::MakeHash(tag->c_str());
            for (const auto& type : Definitions::GetUnitAiTypeDefinitions()) {
                if (type->GetAiTypeHash() != hash) continue;
                state.LeaderAiType = UnitAITypes(type->GetCollectionIndex());
                break;
            }
        }
    }
    if (!state.VerifyRequestId)
        for (auto& team : *operation) state.VerifyRequestId = team.AddUnitList();
    if (!state.RequestId)
        for (auto& team : *operation) state.RequestId = team.AddUnitList();

    const auto find = [&](unsigned id) { return owner.roster->grants.FindByID(id); };
    const auto leader = [&](const Unit::Instance* unit) {
        return UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), state.LeaderAiType);
    };
    const bool needLeader = state.LeaderAiType != UnitAITypes{-1};
    bool first = true, waitingForLeader = false;
    for (auto& team : *operation) {
        if (team.IsReady(&owner, operation->IsEmergencyOperation()) && !team.size()) continue;
        const int position = state.MovePosition.Get() ? *state.MovePosition.Get() : 1;
        if (unsigned(position) >= team.m_opPositions.size()) return BT_ERROR;
        auto point = team.GetOpPosition(Operation::OPERATION_POINTS(position));
        if (!point.IsValid()) return position == 0 ? BT_SUCCESS : BT_FAILURE;
        IdList verify;
        if (state.VerifyRequestId && team.HasUnitList(state.VerifyRequestId)) {
            verify = team.GetUnitList(state.VerifyRequestId);
            if (team.GetUnitListLocation(state.VerifyRequestId) != point) verify.clear();
        } else {
            for (auto id : team) verify.push_back(id);
        }
        if (!state.IgnoreNewRecruits.Get() || !*state.IgnoreNewRecruits.Get()) {
            const auto& recruits = team.GetNewUnits();
            verify.insert(verify.end(), recruits.begin(), recruits.end());
        }

        bool hasLeader = !needLeader;
        MoveCandidates units;
        units.reserve(team.size());
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || owner.GetUnits()->movement.units.at(unit->GetID()).GetMovementModifiers().CanParadrop()) continue;
            if (std::find(verify.begin(), verify.end(), id) == verify.end()) {
                units.push_back(unit);
            } else {
                if (!needLeader || !leader(unit)) continue;
                std::erase(verify, unit->GetID());
                waitingForLeader = true;
            }
            if (!needLeader || !leader(unit)) continue;
            const auto canMove = [&](unsigned flags) {
                const Simulation::SkipTurn::MoveExecution preview(owner.game->commands->worlds.formation->operations(*unit));
                return preview.TestMoveTo(point, flags) != 0;
            };
            if (unit->GetLocation() == point || canMove(0x14)) {
                if (position == 0 && pastRally(unit->GetLocation(), point,
                                             team.GetOpPosition(Operation::OPERATION_POINTS{1}))) return BT_SUCCESS;
            } else {
                if (position != 1) return BT_SUCCESS;
                bool reachable = false;
                if (operation->HasBackupTarget()) {
                    operation->SwitchToBackupTarget();
                    point = operation->GetTargetPoint();
                    reachable = canMove(0);
                }
                // XP2 tests the resolved role index, including zero after tag lookup.
                if (!reachable) {
                    if (state.LeaderAiType != UnitAITypes{0}) return BT_FAILURE;
                    const auto* plot = unit->GetPlot(map);
                    const auto* world = Context::Globals::GetMap();
                    if (!plot || !world || !owner.grand_strategic_ai) return BT_FAILURE;
                    const auto* area = world->View(plot->index).GetArea();
                    if (!area || owner.GetGrandStrategicAI().GetBestSettleLocationInArea(point, area->first) <= 0 ||
                        !canMove(0)) return BT_FAILURE;
                    operation->SetTargetAndRallyPoints(point, point);
                }
            }
            hasLeader = true;
        }
        if (!currentTree.CanRecruit() && !hasLeader) return BT_FAILURE;

        const auto distance = [&](const Unit::Instance* unit) { return map.GetPlotDistance(unit->GetLocation(), point); };
        const auto closer = [&](auto* a, auto* b) { return distance(a) < distance(b); };
        std::stable_sort(units.begin(), units.end(), closer);
        bool reachable = false;
        if (first && !units.empty()) {
            state.GoodPosition = distance(units.front()) <= near;
            reachable = state.GoodPosition;
            if (!state.GoodPosition) {
                auto* selected = units.front();
                if (hasLeader) {
                    auto it = std::find_if(units.begin(), units.end(), leader);
                    if (it != units.end()) selected = *it;
                }
                if (const auto* planner = selected->GetAiPlanner())
                    reachable = planner->CanReach(point, 1, true, near, nullptr);
                IdList dead;
                for (auto id : verify) {
                    const auto* unit = find(id);
                    if (!unit || unit->operations.IsDelayedDeath()) dead.push_back(id);
                    else if (distance(unit) <= near) {
                        reachable = state.GoodPosition = true;
                        units.push_back(unit);
                    }
                }
                std::erase_if(verify, [&](auto id) { return std::find(dead.begin(), dead.end(), id) != dead.end(); });
                if (state.GoodPosition) {
                    std::stable_sort(units.begin(), units.end(), closer);
                    std::erase_if(verify, [&](auto id) {
                        return std::ranges::any_of(units, [&](auto* unit) { return unit->GetID() == id; });
                    });
                }
            }
        } else if (!verify.empty()) {
            MoveCandidates saved;
            for (auto id : verify)
                if (auto* unit = find(id)) saved.push_back(unit);
            if (!saved.empty()) {
                std::stable_sort(saved.begin(), saved.end(), closer);
                units.push_back(saved.front());
                const auto promoted = std::find(verify.begin(), verify.end(), saved.front()->GetID());
                if (promoted != verify.end()) verify.erase(promoted);
                reachable = state.GoodPosition = distance(units.front()) <= near;
            }
        }
        if (state.AlwaysRunning.Get() && *state.AlwaysRunning.Get()) {
            state.GoodPosition = false;
            return BT_RUNNING;
        }
        if (!waitingForLeader && (reachable || state.GoodPosition) && position == 1) return BT_SUCCESS;

        auto connected = connectedEnd(units, map, point, spacing, first);
        if (first && spacing && 2 * (units.end() - connected) >= std::ssize(units)) state.GoodPosition = false;
        if (team.HasUnitList(state.RequestId)) team.GetUnitList(state.RequestId).clear();
        waitingForLeader = false;
        if (spacing > 0 && !verify.empty()) {
            // XP2 scans the tail before erasing it. Copy retained IDs forward
            // explicitly so the values left in that tail are well-defined.
            auto removed = verify.begin();
            for (auto id : verify) {
                const auto* unit = find(id);
                if (!unit) continue;
                if (std::none_of(units.begin(), connected, [&](auto* member) {
                    return map.GetPlotDistance(unit->GetLocation(), member->GetLocation()) <= spacing;
                })) *removed++ = id;
            }
            for (auto it = removed; it != verify.end(); ++it) {
                if (auto* unit = find(*it); unit && distance(unit) <= near) {
                    state.GoodPosition = true;
                    break;
                }
            }
            verify.erase(removed, verify.end());
            if (needLeader)
                for (auto id : verify)
                    if (auto* unit = find(id); unit && leader(unit)) waitingForLeader = true;
            if (team.HasUnitList(state.VerifyRequestId)) team.GetUnitList(state.VerifyRequestId) = verify;
            if (team.HasUnitListLocation(state.VerifyRequestId)) team.GetUnitListLocation(state.VerifyRequestId) = point;
        }
        first = false;
    }
    return !waitingForLeader && state.GoodPosition ? BT_SUCCESS : BT_RUNNING;
}

// XP2 pending 0x26fb920
const char * OperationMoveNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fb920: push   rbp
    0x26fb921: push   r15
    0x26fb923: push   r14
    0x26fb925: push   r13
    0x26fb927: push   r12
    0x26fb929: push   rbx
    0x26fb92a: push   rax
    0x26fb92b: mov    r14,rcx
    0x26fb92e: mov    rbp,rdx
    0x26fb931: mov    r12d,esi
    0x26fb934: mov    rbx,rdi
    0x26fb937: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26fb93c: test   rax,rax
    0x26fb93f: je     26fb94e
    0x26fb941: mov    rdi,rbx
    0x26fb944: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26fb949: mov    r13d,DWORD PTR [rax]
    0x26fb94c: jmp    26fb951
    0x26fb94e: xor    r13d,r13d
    0x26fb951: mov    rdi,rbp
    0x26fb954: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fb959: mov    r15,rax
    0x26fb95c: test   r15,r15
    0x26fb95f: je     26fb98a
    0x26fb961: lea    rbp,[rip+0x81d974]        # 2f192dc <typeinfo name for GameCore::AI::PlayerComponent+0x8c>
    0x26fb968: test   r12d,r12d
    0x26fb96b: je     26fbaae
    0x26fb971: cmp    r12d,0x5
    0x26fb975: je     26fbaae
    0x26fb97b: cmp    BYTE PTR [rbx+0x70],0x0
    0x26fb97f: je     26fb996
    0x26fb981: lea    rsi,[rip+0x80b7b3]        # 2f0713b <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x13b>
    0x26fb988: jmp    26fb99d
    0x26fb98a: lea    rbp,[rip+0x80b79d]        # 2f0712e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x12e>
    0x26fb991: jmp    26fbaae
    0x26fb996: lea    rsi,[rip+0x80b7b2]        # 2f0714f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x14f>
    0x26fb99d: mov    rdi,r14
    0x26fb9a0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fb9a5: mov    rdi,rsp
    0x26fb9a8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26fb9ad: mov    rdi,r15
    0x26fb9b0: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fb9b5: mov    rbx,rax
    0x26fb9b8: mov    rdi,r15
    0x26fb9bb: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fb9c0: mov    r15,rax
    0x26fb9c3: cmp    rbx,r15
    0x26fb9c6: je     26fba9b
    0x26fb9cc: mov    ebp,r13d
    0x26fb9cf: lea    r12,[rip+0x80b52a]        # 2f06f00 <typeinfo name for GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7+0x90>
    0x26fb9d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fb9e0: mov    rdi,rbx
    0x26fb9e3: mov    esi,r13d
    0x26fb9e6: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fb9eb: cmp    r13d,0x5
    0x26fb9ef: ja     26fba80
    0x26fb9f5: movsxd rcx,DWORD PTR [r12+rbp*4]
    0x26fb9f9: add    rcx,r12
    0x26fb9fc: jmp    rcx
    0x26fb9fe: mov    edx,DWORD PTR [rax]
    0x26fba00: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba03: xor    eax,eax
    0x26fba05: mov    rdi,rsp
    0x26fba08: lea    rsi,[rip+0x80b74b]        # 2f0715a <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x15a>
    0x26fba0f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba14: jmp    26fba80
    0x26fba16: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fba20: mov    edx,DWORD PTR [rax]
    0x26fba22: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba25: xor    eax,eax
    0x26fba27: mov    rdi,rsp
    0x26fba2a: lea    rsi,[rip+0x80b75e]        # 2f0718f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x18f>
    0x26fba31: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba36: jmp    26fba80
    0x26fba38: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fba40: mov    edx,DWORD PTR [rax]
    0x26fba42: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba45: xor    eax,eax
    0x26fba47: mov    rdi,rsp
    0x26fba4a: lea    rsi,[rip+0x80b71f]        # 2f07170 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x170>
    0x26fba51: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba56: jmp    26fba80
    0x26fba58: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fba60: mov    edx,DWORD PTR [rax]
    0x26fba62: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba65: xor    eax,eax
    0x26fba67: mov    rdi,rsp
    0x26fba6a: lea    rsi,[rip+0x80b717]        # 2f07188 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x188>
    0x26fba71: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba76: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fba80: mov    rdi,r14
    0x26fba83: mov    rsi,rsp
    0x26fba86: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26fba8b: add    rbx,0x118
    0x26fba92: cmp    r15,rbx
    0x26fba95: jne    26fb9e0
    0x26fba9b: mov    rdi,r14
    0x26fba9e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fbaa3: mov    rbp,rax
    0x26fbaa6: mov    rdi,rsp
    0x26fbaa9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26fbaae: mov    rax,rbp
    0x26fbab1: add    rsp,0x8
    0x26fbab5: pop    rbx
    0x26fbab6: pop    r12
    0x26fbab8: pop    r13
    0x26fbaba: pop    r14
    0x26fbabc: pop    r15
    0x26fbabe: pop    rbp
    0x26fbabf: ret
    0x26fbac0: jmp    26fbac6
    0x26fbac2: jmp    26fbac6
    0x26fbac4: jmp    26fbac6
    0x26fbac6: mov    rbx,rax
    0x26fbac9: mov    rdi,rsp
    0x26fbacc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26fbad1: mov    rdi,rbx
    0x26fbad4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fb920);
}

// Linux XP2 RVA 0x26fbae0
void OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance & player) {
    if (!Simulation::operationNpc(player.game->GetConfiguration(player.id))) return;
    auto& state = data.get<OperationMoveData>();
    const int position = state.MovePosition.Get() ? *state.MovePosition.Get() : 0;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return;
    const auto& map = *player.game->map;
    const auto find = [&](unsigned id) { return player.EditUnits()->FindByID(id); };
    for (const auto& team : *operation) {
        for (auto id : team) {
            auto* unit = find(id);
            if (unit && unit->operations.HasPendingOperations())
                player.game->commands->worlds.formation->operations(*unit).Clear();
        }
    }
    if (operation->IsReady() && state.GoodPosition && state.LeaderAiType == UnitAITypes{-1}) return;
    if (!player.IsAI(player.game->config)) return;
    const bool weaker = operation->GetCombatStrength() < operation->GetTargetStrength();
    const int spacing = state.InterUnitDistance.Get() ? *state.InterUnitDistance.Get() : 1;
    for (const auto& team : *operation) {
        if (unsigned(position) >= team.m_opPositions.size()) continue;
        const auto& point = team.GetOpPosition(Operation::OPERATION_POINTS(position));
        if (!point.IsValid()) continue;
        IdList held;
        if (state.RequestId && !team.m_memberStorage.empty()) held = team.GetUnitList(state.RequestId);
        std::vector<Unit::Instance*> moving;
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto moves = FixedPointT<8>::FromRaw(player.GetUnits()->movement.units.at(unit->GetID()).GetMovesRemaining());
            if (moves == FixedPointT<8>{}) continue;
            if (std::find(held.begin(), held.end(), id) != held.end()) {
                player.game->commands->worlds.formation->lifetime.FinishMoves(*unit);
                player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            } else {
                moving.push_back(unit);
            }
        }
        std::stable_sort(moving.begin(), moving.end(), [&](auto* a, auto* b) {
            return map.GetPlotDistance(a->GetLocation(), point) < map.GetPlotDistance(b->GetLocation(), point);
        });
        for (auto* unit : moving) {
            const auto* planner = unit->GetAiPlanner();
            const auto* plot = map.GetPlot(point);
            auto destination = plot ? plot->location : PlotCoord::Default();
            const bool explore = state.CanExplore.Get() && *state.CanExplore.Get() &&
                                 !player.game->IsBarbarian(player.id);
            unsigned flags = explore ? 0x1000 : 0x1001;
            if (const auto* parameters = Context::Globals::GetParameters();
                parameters && parameters->PLOT_WATER_DAMAGE_BASE() > 0) flags |= 0x80;
            if (unit->operations.IsDelayedDeath()) continue;
            auto& grants = *player.game->grants;
            auto& orders = player.game->commands->worlds.formation->operations(*unit);
            if (!orders.formation || !orders.moves || !orders.moves->placement_rules)
                throw std::logic_error("operation movement requires formation and placement bindings");
            const auto& group = orders.formation->formation;
            const auto count = Simulation::FormationCommands::GetUnitCount(group);
            const auto& rules = *orders.moves->placement_rules;
            const auto occupants = rules.occupants(point, unit->GetLocationLayer(grants.occupants));
            const bool unarmed = !unit->health.GetCombat(false);
            if ((weaker && (unarmed || group.IncludesUnitOfClass(grants, 2))) ||
                (unarmed && count == 1)) flags |= 8;
            if (orders.unit.GetDomain() == 2 && !group.IncludesUnitOfClass(grants, 3)) flags |= 0x8000;
            const bool leader = count <= 1 && UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), state.LeaderAiType);
            int radius = std::min(spacing, count > 1 || leader ? 0 : unit->range);
            if (unit->GetLocation() != destination &&
                (!grants.IsValidLocation(*unit, destination, 0x40, nullptr, INT32_MAX) ||
                 rules.HasVisibleEnemyUnit(player.id, occupants) ||
                 rules.GetFriendlyUnitsOfTypeCount(occupants, false))) {
                radius = std::max(radius, 1);
            } else if (spacing > 0 && state.LeaderAiType != UnitAITypes{-1} && count == 1 && !leader) {
                radius = std::max(radius, 1);
            }
            const auto original = destination;
            const bool reached = planner && planner->CanReach(point, 2, false, radius, &destination);
            if (radius > 0) {
                const auto region = operationRegion(player, map.GetPlot(destination));
                const auto goal = operationRegion(player, plot);
                if (!reached || (region != UINT32_MAX && goal != UINT32_MAX && region != goal)) {
                    destination = original;
                    alternateDestination(player, *unit, destination, radius);
                    if (!destination.IsValid()) {
                        destination = point;
                        flags |= 0x10;
                    }
                }
            }
            player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            if (orders.unit.GetMovementModifiers().CanParadrop() && count == 1 && planner &&
                !planner->CanReach(point, 2, false, radius, nullptr)) {
                operationParadrop(player, *unit, destination);
            } else {
                orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, destination.x, destination.y, flags));
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
