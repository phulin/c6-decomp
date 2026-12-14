#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
using SiegeUnits = ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>;

struct CoverageRecord {
    PlotCoord location;
    DomainTypes domain{};
    bool next{}, previous{};
    int count{};
    Unit::Instance* assigned{};
};
static_assert(sizeof(CoverageRecord) == 0x20);

void positionSiegeUnits(Player::Instance& player, const PlotCoord& center, SiegeUnits& units,
                        const Rules::Players::Shared::Instance& rules) {
    using GENERALIZEDASSIGNMENT_ALGORITHM::IntVector;
    std::array<CoverageRecord, 6> ring{};
    const auto& map = rules.map;
    // CoverageRecord::Initialize at 0x26f8260 tests the edges between ring plots.
    for (int j = 0; j < 6; ++j) {
        auto& record = ring[j];
        record.location = map.GetAdjacentPlotLocation(center, j);
        if (!record.location.IsValid() || !map.GetPlot(record.location)) {
            record.count = 1;
            continue;
        }
        const auto& plot = rules.plot(record.location);
        record.domain = DomainTypes(plot.water ? 0 : 2);
        const Simulation::Terrain::Edges edges{.river_crossings = plot.river_crossings};
        const auto linked = [&](int neighbor, int crossing) {
            const auto* other = map.GetAdjacentPlot(center, neighbor);
            return other && rules.plot(other->location).water == plot.water && !edges.IsRiverCrossing(crossing);
        };
        record.next = linked((j + 1) % 6, (j + 2) % 6);
        record.previous = linked((j + 5) % 6, (j + 4) % 6);
    }

    const auto visit = [&](const Unit::Instance& unit, int j, auto apply) {
        apply(ring[j].count);
        if (!rules.ExertsZOC(rules.units.at(unit.GetID()))) return;
        if (ring[j].next) apply(ring[(j + 1) % 6].count);
        if (ring[j].previous) apply(ring[(j + 5) % 6].count);
    };
    const auto reach = [&](const Unit::Instance& unit, int j, unsigned& turns, FixedPointT<8>& left) {
        return rules.units.at(unit.GetID()).GetDomain() == int(ring[j].domain) &&
               unit.GetAiPlanner()->TurnsTo(ring[j].location, turns, left);
    };
    // 0x26f8640 adjusts counts only for same-turn arrivals. A displaced
    // assignment is returned to generalized_assignment by unit index.
    const auto assign = [&](unsigned i, int j, int old, int) {
        auto* unit = units[i];
        const auto change = [&](int direction, int delta) {
            unsigned turns{};
            FixedPointT<8> left{};
            if (reach(*unit, direction, turns, left) && turns == 1)
                visit(*unit, direction, [delta](int& n) { n += delta; });
        };
        if (old >= 0 && ring[old].assigned == unit) {
            ring[old].assigned = nullptr;
            change(old, -1);
        }
        int displaced = -1;
        if (auto* prior = ring[j].assigned) {
            const auto it = std::find(units.begin(), units.end(), prior);
            if (it != units.end()) displaced = int(it - units.begin());
        }
        ring[j].assigned = unit;
        change(j, 1);
        return displaced;
    };
    const auto setup = [&](IntVector& result) {
        for (int j = 0; j < 6; ++j)
            for (unsigned i = 0; i < units.size(); ++i)
                if (units[i]->GetLocation() == ring[j].location) {
                    assign(i, j, -1, 0);
                    result[i] = j;
                }
    };
    // 0x26f8970 temporarily subtracts the old coverage without a turn
    // check. The early zero-profit exit at 0x26f8b0d skips restoration.
    const auto profit = [&](unsigned i, unsigned j, int old) -> unsigned {
        const auto& unit = *units[i];
        unsigned turns{};
        FixedPointT<8> left{};
        if (!ring[j].location.IsValid() || !reach(unit, j, turns, left)) return 0;
        if (old != -1) visit(unit, old, [](int& n) { --n; });
        const bool same = ring[j].assigned == &unit;
        auto gaps = std::count_if(ring.begin(), ring.end(), [](const auto& r) { return !r.count; });
        if (!same && !gaps) return 0;
        bool essential = same && !gaps;
        unsigned score = 0;
        visit(unit, j, [&](int n) {
            score += 1 + (n == int(same));
            if (same) essential &= n == 1;
            else if (!n) --gaps;
        });
        if (old != -1) visit(unit, old, [](int& n) { ++n; });
        const bool closes = !same && turns == 1 && !gaps;
        return score * (1 + (turns == 1) + (left != FixedPointT<8>{})) + (essential || closes ? 100 : 0);
    };
    const auto select = [](IntVector weights, IntVector profits, unsigned capacity) {
        IntVector selected(weights.size(), 0);
        const auto best = std::max_element(profits.begin(), profits.end());
        if (capacity && best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        return selected;
    };
    const auto assignments = GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        units.size(), 6, setup, profit, [](unsigned, unsigned) { return 1u; },
        [](unsigned) { return 1u; }, assign, select, 3);

    const auto& occupants = player.game->grants->occupants;
    bool moved;
    do {
        moved = false;
        for (const auto& record : ring) {
            auto* unit = record.assigned;
            if (!unit) continue;
            const auto layer = unit->GetLocationLayer(occupants);
            const auto blocked = [&](auto key) {
                return std::any_of(ring.begin(), ring.end(), [&](const auto& other) {
                    return other.assigned && other.assigned->GetOwner() == key.owner &&
                           other.assigned->GetID() == key.id;
                });
            };
            if (std::ranges::any_of(occupants.GetUnits(record.location, layer), blocked)) continue;
            const auto before = unit->GetLocation();
            player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            auto& orders = player.game->commands->worlds.formation->operations(*unit);
            orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, record.location.x, record.location.y, 0x10));
            moved |= before != unit->GetLocation();
        }
    } while (moved);
}
} // namespace

// Linux XP2 RVA 0x26f75d0
GameCore::AI::BehaviorTree::ACTION_STATE OperationSiegeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f75d0: push   rbp
    0x26f75d1: push   r15
    0x26f75d3: push   r14
    0x26f75d5: push   rbx
    0x26f75d6: sub    rsp,0x18
    0x26f75da: mov    r15,rdx
    0x26f75dd: mov    r14,rsi
    0x26f75e0: mov    rdi,r15
    0x26f75e3: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f75e8: mov    rbx,rax
    0x26f75eb: mov    rdi,rbx
    0x26f75ee: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f75f3: mov    ebp,0x1
    0x26f75f8: test   al,al
    0x26f75fa: jne    26f7658
    0x26f75fc: mov    rdi,rbx
    0x26f75ff: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f7604: cmp    eax,0xffffffff
    0x26f7607: je     26f7653
    0x26f7609: mov    rdi,rsp
    0x26f760c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f7611: mov    rdi,r14
    0x26f7614: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f7619: mov    rbp,rax
    0x26f761c: mov    rdi,r15
    0x26f761f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f7624: mov    rdx,rsp
    0x26f7627: mov    rdi,rbp
    0x26f762a: mov    esi,eax
    0x26f762c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f7631: mov    rbx,rsp
    0x26f7634: mov    rdi,rbx
    0x26f7637: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f763c: xor    ecx,ecx
    0x26f763e: test   eax,eax
    0x26f7640: sete   cl
    0x26f7643: lea    ebp,[rcx+rcx*1]
    0x26f7646: add    ebp,0x1
    0x26f7649: mov    rdi,rbx
    0x26f764c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f7651: jmp    26f7658
    0x26f7653: mov    ebp,0x4
    0x26f7658: mov    eax,ebp
    0x26f765a: add    rsp,0x18
    0x26f765e: pop    rbx
    0x26f765f: pop    r14
    0x26f7661: pop    r15
    0x26f7663: pop    rbp
    0x26f7664: ret
    0x26f7665: mov    rbx,rax
    0x26f7668: mov    rdi,rsp
    0x26f766b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f7670: mov    rdi,rbx
    0x26f7673: call   1f76d40 <_Unwind_Resume@plt>
    */
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!config.IsMinor() && config.level != Simulation::Initialization::barbarian) return BT_FAILURE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    if (operation->GetEnemyPlayer() == PlayerTypes{-1}) return BT_ERROR;
    IdList ids;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ids);
    return ids.empty() ? BT_FAILURE : BT_SUCCESS;
}

// XP2 pending 0x26f7680
const char * OperationSiegeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f7680: mov    rdi,rcx
    0x26f7683: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f7680);
}

// Linux XP2 RVA 0x26f7690
void OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f7690: push   rbp
    0x26f7691: push   r15
    0x26f7693: push   r14
    0x26f7695: push   r13
    0x26f7697: push   r12
    0x26f7699: push   rbx
    0x26f769a: sub    rsp,0x308
    0x26f76a1: mov    r12,rcx
    0x26f76a4: mov    rbp,rsi
    0x26f76a7: mov    rdi,rbp
    0x26f76aa: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f76af: mov    rbx,rax
    0x26f76b2: mov    rdi,rbx
    0x26f76b5: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f76ba: mov    QWORD PTR [rsp+0x38],rax
    0x26f76bf: mov    QWORD PTR [rsp+0x40],rbx
    0x26f76c4: mov    rdi,rbx
    0x26f76c7: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f76cc: mov    r14d,eax
    0x26f76cf: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f76d4: mov    rcx,QWORD PTR [rax]
    0x26f76d7: mov    esi,0x52137a3f
    0x26f76dc: mov    rdi,rax
    0x26f76df: call   QWORD PTR [rcx+0x48]
    0x26f76e2: mov    QWORD PTR [rsp+0x8],rax
    0x26f76e7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f76ec: mov    rdi,rax
    0x26f76ef: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f76f4: mov    DWORD PTR [rsp+0x2c],eax
    0x26f76f8: lea    rdi,[rsp+0x98]
    0x26f7700: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f7705: mov    rdi,r12
    0x26f7708: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f770d: mov    rbx,rax
    0x26f7710: mov    rdi,rbp
    0x26f7713: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f7718: lea    rdx,[rsp+0x98]
    0x26f7720: mov    rdi,rbx
    0x26f7723: mov    esi,eax
    0x26f7725: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f772a: mov    rdi,r12
    0x26f772d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f7732: mov    QWORD PTR [rsp+0x50],rax
    0x26f7737: cmp    r14d,0xffffffff
    0x26f773b: mov    QWORD PTR [rsp+0x48],r12
    0x26f7740: je     26f77b2
    0x26f7742: mov    edi,r14d
    0x26f7745: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26f774a: mov    rbx,rax
    0x26f774d: mov    rdi,rbx
    0x26f7750: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x26f7755: test   al,al
    0x26f7757: je     26f77bd
    0x26f7759: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f775e: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x26f7763: mov    rbx,rax
    0x26f7766: test   rbx,rbx
    0x26f7769: je     26f77b2
    0x26f776b: mov    rdi,rbx
    0x26f776e: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x26f7773: test   al,al
    0x26f7775: je     26f77b2
    0x26f7777: mov    rdi,rbx
    0x26f777a: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x26f777f: mov    rbp,rax
    0x26f7782: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x26f7787: mov    rbx,rax
    0x26f778a: mov    rdi,rbp
    0x26f778d: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26f7792: mov    rdi,rbx
    0x26f7795: mov    rsi,rax
    0x26f7798: call   1fa18b0 <GameCore::FreeCities::Manager::GetFreeCityAt(GameCore::PlotCoord const&) const@plt>
    0x26f779d: test   rax,rax
    0x26f77a0: je     26f77b2
    0x26f77a2: mov    rdi,rax
    0x26f77a5: call   1fb8ce8 <GameCore::FreeCities::Instance::GetUrbanDefenses() const@plt>
    0x26f77aa: test   eax,eax
    0x26f77ac: setg   r15b
    0x26f77b0: jmp    26f7819
    0x26f77b2: xor    r12d,r12d
    0x26f77b5: xor    r14d,r14d
    0x26f77b8: xor    r15d,r15d
    0x26f77bb: jmp    26f781f
    0x26f77bd: mov    rdi,rbx
    0x26f77c0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26f77c5: mov    rdi,rax
    0x26f77c8: call   1e1c480 <GameCore::Player::Cities::GetCityUrbanDefenses() const@plt>
    0x26f77cd: test   eax,eax
    0x26f77cf: setg   r15b
    0x26f77d3: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f77d8: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x26f77dd: mov    rbx,rax
    0x26f77e0: test   rbx,rbx
    0x26f77e3: je     26f7819
    0x26f77e5: mov    rdi,rbx
    0x26f77e8: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x26f77ed: test   al,al
    0x26f77ef: je     26f7819
    0x26f77f1: mov    rdi,rbx
    0x26f77f4: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x26f77f9: mov    rbp,rax
    0x26f77fc: test   rbp,rbp
    0x26f77ff: je     26f7819
    0x26f7801: mov    rdi,rbp
    0x26f7804: call   1e9d540 <GameCore::City::Instance::GetPreventBypassOuterDefenses() const@plt>
    0x26f7809: mov    r14d,eax
    0x26f780c: mov    rdi,rbp
    0x26f780f: call   1f623c0 <GameCore::City::Instance::GetPreventMeleeAttackOuterDefenses() const@plt>
    0x26f7814: mov    r12d,eax
    0x26f7817: jmp    26f781f
    0x26f7819: xor    r12d,r12d
    0x26f781c: xor    r14d,r14d
    0x26f781f: lea    rbx,[rsp+0x98]
    0x26f7827: mov    rdi,rbx
    0x26f782a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f782f: mov    rbp,rax
    0x26f7832: mov    rdi,rbx
    0x26f7835: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f783a: mov    r13,rax
    0x26f783d: cmp    rbp,r13
    0x26f7840: je     26f7a2d
    0x26f7846: or     r14b,r15b
    0x26f7849: or     r12b,r14b
    0x26f784c: lea    r14,[rsp+0x60]
    0x26f7851: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7860: mov    esi,DWORD PTR [rbp+0x0]
    0x26f7863: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7868: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f786d: mov    r15,rax
    0x26f7870: test   r15,r15
    0x26f7873: je     26f7a20
    0x26f7879: mov    rdi,r15
    0x26f787c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f7881: test   al,al
    0x26f7883: jne    26f7a20
    0x26f7889: mov    rdi,r15
    0x26f788c: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f7891: test   al,al
    0x26f7893: je     26f7a20
    0x26f7899: mov    rdi,r15
    0x26f789c: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x26f78a1: mov    rbx,rax
    0x26f78a4: test   r12b,r12b
    0x26f78a7: jne    26f7a20
    0x26f78ad: mov    rdi,rbx
    0x26f78b0: call   1e0a7b0 <GameCore::Unit::CombatModifiers::IsBypassWalls() const@plt>
    0x26f78b5: test   al,al
    0x26f78b7: jne    26f78e1
    0x26f78b9: mov    rdi,rbx
    0x26f78bc: call   1f3ed80 <GameCore::Unit::CombatModifiers::IsEnableWallAttack() const@plt>
    0x26f78c1: test   al,al
    0x26f78c3: jne    26f78e1
    0x26f78c5: mov    rdi,r15
    0x26f78c8: call   1e3e4a0 <GameCore::Unit::Instance::HasAnyBypassWallsPromotionClass() const@plt>
    0x26f78cd: test   al,al
    0x26f78cf: jne    26f78e1
    0x26f78d1: mov    rdi,r15
    0x26f78d4: call   1e2cf10 <GameCore::Unit::Instance::HasAnyEnableWallAttackPromotionClass() const@plt>
    0x26f78d9: test   al,al
    0x26f78db: je     26f7a20
    0x26f78e1: mov    DWORD PTR [rsp+0x20],r12d
    0x26f78e6: mov    rdi,r15
    0x26f78e9: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f78ee: mov    rbx,rax
    0x26f78f1: mov    rdi,r14
    0x26f78f4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f78f9: mov    edx,0x1
    0x26f78fe: xor    ecx,ecx
    0x26f7900: mov    r8d,0x1
    0x26f7906: mov    rdi,rbx
    0x26f7909: mov    rsi,QWORD PTR [rsp+0x38]
    0x26f790e: mov    r9,r14
    0x26f7911: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f7916: test   al,al
    0x26f7918: je     26f7a0f
    0x26f791e: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f7924: je     26f79c3
    0x26f792a: mov    rax,QWORD PTR [rsp+0x8]
    0x26f792f: mov    rax,QWORD PTR [rax]
    0x26f7932: mov    r12,QWORD PTR [rax+0x10]
    0x26f7936: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f793b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f7940: mov    DWORD PTR [rsp+0x18],eax
    0x26f7944: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f7949: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f794e: mov    rdi,rax
    0x26f7951: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f7956: mov    QWORD PTR [rsp+0x10],rax
    0x26f795b: mov    rdi,r15
    0x26f795e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f7963: mov    rdi,rax
    0x26f7966: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f796b: mov    r14,rax
    0x26f796e: mov    rdi,r15
    0x26f7971: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7976: mov    ebx,DWORD PTR [rax]
    0x26f7978: mov    rdi,r15
    0x26f797b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7980: mov    eax,DWORD PTR [rax+0x4]
    0x26f7983: mov    QWORD PTR [rsp+0x30],rax
    0x26f7988: mov    r11d,DWORD PTR [rsp+0x60]
    0x26f798d: mov    r10d,DWORD PTR [rsp+0x64]
    0x26f7992: mov    eax,0x0
    0x26f7997: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f799c: lea    rsi,[rip+0x80ec62]        # 2f06605 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x525>
    0x26f79a3: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f79a7: mov    ecx,DWORD PTR [rsp+0x18]
    0x26f79ab: mov    r8,QWORD PTR [rsp+0x10]
    0x26f79b0: mov    r9,r14
    0x26f79b3: push   r10
    0x26f79b5: push   r11
    0x26f79b7: push   QWORD PTR [rsp+0x40]
    0x26f79bb: push   rbx
    0x26f79bc: call   r12
    0x26f79bf: add    rsp,0x20
    0x26f79c3: mov    esi,0x1
    0x26f79c8: mov    rdi,r15
    0x26f79cb: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f79d0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f79d5: mov    rbx,rax
    0x26f79d8: mov    rax,QWORD PTR [rbx]
    0x26f79db: mov    r14,QWORD PTR [rax+0x68]
    0x26f79df: mov    esi,DWORD PTR [rsp+0x60]
    0x26f79e3: mov    edx,DWORD PTR [rsp+0x64]
    0x26f79e7: xor    ecx,ecx
    0x26f79e9: lea    r12,[rsp+0x190]
    0x26f79f1: mov    rdi,r12
    0x26f79f4: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f79f9: xor    ecx,ecx
    0x26f79fb: mov    rdi,rbx
    0x26f79fe: mov    rsi,r15
    0x26f7a01: mov    rdx,r12
    0x26f7a04: call   r14
    0x26f7a07: mov    rdi,r12
    0x26f7a0a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f7a0f: lea    r14,[rsp+0x60]
    0x26f7a14: mov    r12d,DWORD PTR [rsp+0x20]
    0x26f7a19: nop    DWORD PTR [rax+0x0]
    0x26f7a20: add    rbp,0x4
    0x26f7a24: cmp    r13,rbp
    0x26f7a27: jne    26f7860
    0x26f7a2d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f7a32: mov    r13,rax
    0x26f7a35: mov    rax,QWORD PTR [r13+0x0]
    0x26f7a39: mov    rdi,r13
    0x26f7a3c: mov    rsi,QWORD PTR [rsp+0x38]
    0x26f7a41: call   QWORD PTR [rax+0x78]
    0x26f7a44: mov    rcx,QWORD PTR [rax]
    0x26f7a47: mov    rdi,rax
    0x26f7a4a: call   QWORD PTR [rcx+0x38]
    0x26f7a4d: lea    rdi,[rsp+0xc8]
    0x26f7a55: mov    rsi,rax
    0x26f7a58: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x26f7a5d: lea    rdi,[rsp+0xc8]
    0x26f7a65: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x26f7a6a: mov    r12,rax
    0x26f7a6d: test   r12,r12
    0x26f7a70: je     26f7c2d
    0x26f7a76: mov    rdi,r12
    0x26f7a79: call   1ef91f0 <GameCore::District::Instance::IsBesieged() const@plt>
    0x26f7a7e: test   al,al
    0x26f7a80: je     26f7c4c
    0x26f7a86: mov    rdi,r12
    0x26f7a89: call   1ef91f0 <GameCore::District::Instance::IsBesieged() const@plt>
    0x26f7a8e: test   al,al
    0x26f7a90: je     26f7c2d
    0x26f7a96: lea    rbp,[rsp+0x98]
    0x26f7a9e: mov    rdi,rbp
    0x26f7aa1: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f7aa6: mov    rbx,rax
    0x26f7aa9: mov    rdi,rbp
    0x26f7aac: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f7ab1: mov    r13,rax
    0x26f7ab4: cmp    rbx,r13
    0x26f7ab7: je     26f7c2d
    0x26f7abd: lea    r14,[rsp+0x190]
    0x26f7ac5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7ad0: mov    esi,DWORD PTR [rbx]
    0x26f7ad2: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7ad7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f7adc: mov    rbp,rax
    0x26f7adf: test   rbp,rbp
    0x26f7ae2: je     26f7c20
    0x26f7ae8: mov    rdi,rbp
    0x26f7aeb: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f7af0: test   al,al
    0x26f7af2: je     26f7c20
    0x26f7af8: mov    rdi,rbp
    0x26f7afb: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f7b00: test   al,al
    0x26f7b02: jne    26f7c20
    0x26f7b08: mov    rdi,rbp
    0x26f7b0b: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f7b10: test   eax,eax
    0x26f7b12: jle    26f7c20
    0x26f7b18: mov    rdi,r14
    0x26f7b1b: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f7b20: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f7b25: mov    r15,r14
    0x26f7b28: mov    rsi,r14
    0x26f7b2b: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f7b30: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x26f7b35: mov    r10,QWORD PTR [rax]
    0x26f7b38: xor    ecx,ecx
    0x26f7b3a: xor    r8d,r8d
    0x26f7b3d: xor    r9d,r9d
    0x26f7b40: mov    rdi,rax
    0x26f7b43: mov    rsi,rbp
    0x26f7b46: mov    rdx,r15
    0x26f7b49: call   QWORD PTR [r10+0x50]
    0x26f7b4d: test   al,al
    0x26f7b4f: je     26f7c12
    0x26f7b55: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f7b5b: je     26f7bee
    0x26f7b61: mov    rax,QWORD PTR [rsp+0x8]
    0x26f7b66: mov    rax,QWORD PTR [rax]
    0x26f7b69: mov    rax,QWORD PTR [rax+0x10]
    0x26f7b6d: mov    QWORD PTR [rsp+0x20],rax
    0x26f7b72: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f7b77: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f7b7c: mov    DWORD PTR [rsp+0x18],eax
    0x26f7b80: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f7b85: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f7b8a: mov    rdi,rax
    0x26f7b8d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f7b92: mov    QWORD PTR [rsp+0x10],rax
    0x26f7b97: mov    rdi,rbp
    0x26f7b9a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f7b9f: mov    rdi,rax
    0x26f7ba2: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f7ba7: mov    r14,rax
    0x26f7baa: mov    rdi,rbp
    0x26f7bad: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7bb2: mov    r12d,DWORD PTR [rax]
    0x26f7bb5: mov    rdi,rbp
    0x26f7bb8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7bbd: mov    r10d,DWORD PTR [rax+0x4]
    0x26f7bc1: mov    eax,0x0
    0x26f7bc6: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f7bcb: lea    rsi,[rip+0x80eab4]        # 2f06686 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x5a6>
    0x26f7bd2: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f7bd6: mov    ecx,DWORD PTR [rsp+0x18]
    0x26f7bda: mov    r8,QWORD PTR [rsp+0x10]
    0x26f7bdf: mov    r9,r14
    0x26f7be2: push   r10
    0x26f7be4: push   r12
    0x26f7be6: call   QWORD PTR [rsp+0x30]
    0x26f7bea: add    rsp,0x10
    0x26f7bee: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f7bf3: mov    r8,QWORD PTR [rax]
    0x26f7bf6: xor    ecx,ecx
    0x26f7bf8: mov    rdi,rax
    0x26f7bfb: mov    rsi,rbp
    0x26f7bfe: mov    rdx,r15
    0x26f7c01: call   QWORD PTR [r8+0x68]
    0x26f7c05: mov    esi,0x1
    0x26f7c0a: mov    rdi,rbp
    0x26f7c0d: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f7c12: mov    r14,r15
    0x26f7c15: mov    rdi,r14
    0x26f7c18: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f7c1d: nop    DWORD PTR [rax]
    0x26f7c20: add    rbx,0x4
    0x26f7c24: cmp    r13,rbx
    0x26f7c27: jne    26f7ad0
    0x26f7c2d: lea    rdi,[rsp+0x98]
    0x26f7c35: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f7c3a: add    rsp,0x308
    0x26f7c41: pop    rbx
    0x26f7c42: pop    r12
    0x26f7c44: pop    r13
    0x26f7c46: pop    r14
    0x26f7c48: pop    r15
    0x26f7c4a: pop    rbp
    0x26f7c4b: ret
    0x26f7c4c: lea    rbx,[rsp+0x190]
    0x26f7c54: mov    ebp,0xc0
    0x26f7c59: nop    DWORD PTR [rax+0x0]
    0x26f7c60: mov    rdi,rbx
    0x26f7c63: call   26f8250 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::CoverageRecord::CoverageRecord()>
    0x26f7c68: add    rbx,0x20
    0x26f7c6c: add    rbp,0xffffffffffffffe0
    0x26f7c70: jne    26f7c60
    0x26f7c72: lea    rbx,[rsp+0x190]
    0x26f7c7a: xor    ebp,ebp
    0x26f7c7c: nop    DWORD PTR [rax+0x0]
    0x26f7c80: mov    rdi,r12
    0x26f7c83: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26f7c88: mov    rdi,rbx
    0x26f7c8b: mov    rsi,r13
    0x26f7c8e: mov    rdx,rax
    0x26f7c91: mov    ecx,ebp
    0x26f7c93: call   26f8260 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::CoverageRecord::Initialize(GameCore::Map::Instance const*, GameCore::PlotCoord const&, int)>
    0x26f7c98: add    rbp,0x1
    0x26f7c9c: add    rbx,0x20
    0x26f7ca0: cmp    rbp,0x6
    0x26f7ca4: jb     26f7c80
    0x26f7ca6: lea    r15,[rsp+0xe8]
    0x26f7cae: mov    rdi,r15
    0x26f7cb1: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f7cb6: lea    rbx,[rsp+0x98]
    0x26f7cbe: mov    rdi,rbx
    0x26f7cc1: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f7cc6: mov    rbp,rax
    0x26f7cc9: mov    rdi,rbx
    0x26f7ccc: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f7cd1: mov    rbx,rax
    0x26f7cd4: cmp    rbp,rbx
    0x26f7cd7: je     26f7d49
    0x26f7cd9: lea    r14,[rsp+0xe8]
    0x26f7ce1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7cf0: mov    esi,DWORD PTR [rbp+0x0]
    0x26f7cf3: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7cf8: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f7cfd: mov    QWORD PTR [rsp+0x60],rax
    0x26f7d02: test   rax,rax
    0x26f7d05: je     26f7d40
    0x26f7d07: mov    rdi,rax
    0x26f7d0a: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f7d0f: test   al,al
    0x26f7d11: je     26f7d40
    0x26f7d13: mov    rdi,QWORD PTR [rsp+0x60]
    0x26f7d18: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f7d1d: test   eax,eax
    0x26f7d1f: jne    26f7d40
    0x26f7d21: mov    rdi,QWORD PTR [rsp+0x60]
    0x26f7d26: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f7d2b: test   rax,rax
    0x26f7d2e: je     26f7d40
    0x26f7d30: mov    rdi,r14
    0x26f7d33: lea    rsi,[rsp+0x60]
    0x26f7d38: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26f7d3d: nop    DWORD PTR [rax]
    0x26f7d40: add    rbp,0x4
    0x26f7d44: cmp    rbx,rbp
    0x26f7d47: jne    26f7cf0
    0x26f7d49: mov    QWORD PTR [rsp+0x88],r15
    0x26f7d51: lea    rbp,[rsp+0x190]
    0x26f7d59: mov    QWORD PTR [rsp+0x90],rbp
    0x26f7d61: mov    rdi,r15
    0x26f7d64: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f7d69: mov    QWORD PTR [rsp+0xd0],r15
    0x26f7d71: mov    QWORD PTR [rsp+0xd8],rbp
    0x26f7d79: mov    ebx,eax
    0x26f7d7b: lea    rax,[rsp+0x88]
    0x26f7d83: mov    QWORD PTR [rsp+0xe0],rax
    0x26f7d8b: sub    rsp,0x20
    0x26f7d8f: mov    rax,QWORD PTR [rsp+0x100]
    0x26f7d97: mov    QWORD PTR [rsp+0x10],rax
    0x26f7d9c: movups xmm0,XMMWORD PTR [rsp+0xf0]
    0x26f7da4: movups XMMWORD PTR [rsp],xmm0
    0x26f7da8: lea    rdi,[rsp+0x180]
    0x26f7db0: call   26f83c0 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2)>
    0x26f7db5: add    rsp,0x20
    0x26f7db9: lea    rdi,[rsp+0x130]
    0x26f7dc1: mov    rsi,r15
    0x26f7dc4: mov    rdx,rbp
    0x26f7dc7: call   26f83f0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3)>
    0x26f7dcc: lea    rbp,[rsp+0x2b0]
    0x26f7dd4: mov    rdi,rbp
    0x26f7dd7: call   26f8410 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4)>
    0x26f7ddc: lea    rdi,[rsp+0x100]
    0x26f7de4: call   26f8420 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_5, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_5)>
    0x26f7de9: mov    rsi,QWORD PTR [rsp+0x88]
    0x26f7df1: mov    rdx,QWORD PTR [rsp+0x90]
    0x26f7df9: lea    r14,[rsp+0x280]
    0x26f7e01: mov    rdi,r14
    0x26f7e04: call   26f8430 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_6, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_6)>
    0x26f7e09: lea    r15,[rsp+0x250]
    0x26f7e11: mov    rdi,r15
    0x26f7e14: call   26f8450 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7)>
    0x26f7e19: lea    rdi,[rsp+0x60]
    0x26f7e1e: mov    edx,0x6
    0x26f7e23: mov    esi,ebx
    0x26f7e25: lea    rcx,[rsp+0x160]
    0x26f7e2d: lea    r8,[rsp+0x130]
    0x26f7e35: mov    r9,rbp
    0x26f7e38: push   0x3
    0x26f7e3a: push   r15
    0x26f7e3c: push   r14
    0x26f7e3e: lea    rax,[rsp+0x118]
    0x26f7e46: push   rax
    0x26f7e47: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x26f7e4c: add    rsp,0x20
    0x26f7e50: lea    rdi,[rsp+0x250]
    0x26f7e58: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x26f7e5d: lea    rdi,[rsp+0x280]
    0x26f7e65: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x26f7e6a: lea    rdi,[rsp+0x100]
    0x26f7e72: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x26f7e77: lea    rdi,[rsp+0x2b0]
    0x26f7e7f: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x26f7e84: lea    rdi,[rsp+0x130]
    0x26f7e8c: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x26f7e91: lea    rdi,[rsp+0x160]
    0x26f7e99: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x26f7e9e: xor    r15d,r15d
    0x26f7ea1: xor    ecx,ecx
    0x26f7ea3: jmp    26f7eb7
    0x26f7ea5: mov    r15,QWORD PTR [rsp+0x80]
    0x26f7ead: mov    rcx,QWORD PTR [rsp+0x30]
    0x26f7eb2: jmp    26f8124
    0x26f7eb7: mov    rbp,r15
    0x26f7eba: shl    rbp,0x5
    0x26f7ebe: cmp    QWORD PTR [rsp+rbp*1+0x1a8],0x0
    0x26f7ec7: je     26f8124
    0x26f7ecd: mov    QWORD PTR [rsp+0x30],rcx
    0x26f7ed2: mov    rax,QWORD PTR [r13+0x0]
    0x26f7ed6: mov    rdi,r13
    0x26f7ed9: call   QWORD PTR [rax+0xc0]
    0x26f7edf: mov    rbx,rax
    0x26f7ee2: lea    r14,[rsp+rbp*1]
    0x26f7ee6: add    r14,0x1a8
    0x26f7eed: mov    rdi,QWORD PTR [r14]
    0x26f7ef0: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f7ef5: lea    rsi,[rsp+rbp*1]
    0x26f7ef9: add    rsi,0x190
    0x26f7f00: mov    rdi,rbx
    0x26f7f03: mov    QWORD PTR [rsp+0x10],rsi
    0x26f7f08: mov    edx,eax
    0x26f7f0a: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f7f0f: mov    rbx,rax
    0x26f7f12: mov    QWORD PTR [rsp+0x18],rbp
    0x26f7f17: mov    rdi,rbx
    0x26f7f1a: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x26f7f1f: mov    rbp,rax
    0x26f7f22: mov    QWORD PTR [rsp+0x80],r15
    0x26f7f2a: mov    rdi,rbx
    0x26f7f2d: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x26f7f32: mov    QWORD PTR [rsp+0x20],rax
    0x26f7f37: cmp    rbp,rax
    0x26f7f3a: je     26f7f9a
    0x26f7f3c: lea    rdi,[rsp+0xc0]
    0x26f7f44: mov    rsi,rbp
    0x26f7f47: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x26f7f4c: mov    r15d,0xc0
    0x26f7f52: lea    rbx,[rsp+0x190]
    0x26f7f5a: nop    WORD PTR [rax+rax*1+0x0]
    0x26f7f60: lea    rdi,[rsp+0xc0]
    0x26f7f68: mov    rsi,rbx
    0x26f7f6b: call   26f9160 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_8::operator()(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::CoverageRecord const&) const>
    0x26f7f70: test   al,al
    0x26f7f72: jne    26f7f7e
    0x26f7f74: add    rbx,0x20
    0x26f7f78: add    r15,0xffffffffffffffe0
    0x26f7f7c: jne    26f7f60
    0x26f7f7e: lea    rax,[rsp+0x250]
    0x26f7f86: cmp    rbx,rax
    0x26f7f89: jne    26f7ea5
    0x26f7f8f: add    rbp,0x8
    0x26f7f93: cmp    rbp,QWORD PTR [rsp+0x20]
    0x26f7f98: jne    26f7f3c
    0x26f7f9a: mov    r14,QWORD PTR [r14]
    0x26f7f9d: mov    rdi,r14
    0x26f7fa0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7fa5: mov    rbp,QWORD PTR [rsp+0x18]
    0x26f7faa: lea    rdi,[rsp+0x58]
    0x26f7faf: mov    rsi,rax
    0x26f7fb2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f7fb7: mov    esi,0x1
    0x26f7fbc: mov    rdi,r14
    0x26f7fbf: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f7fc4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f7fc9: mov    rbx,rax
    0x26f7fcc: mov    rax,QWORD PTR [rbx]
    0x26f7fcf: mov    r15,QWORD PTR [rax+0x68]
    0x26f7fd3: mov    rax,QWORD PTR [rsp+0x10]
    0x26f7fd8: mov    esi,DWORD PTR [rax]
    0x26f7fda: mov    edx,DWORD PTR [rsp+rbp*1+0x194]
    0x26f7fe1: mov    ecx,0x10
    0x26f7fe6: lea    rbp,[rsp+0x2e8]
    0x26f7fee: mov    rdi,rbp
    0x26f7ff1: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f7ff6: xor    ecx,ecx
    0x26f7ff8: mov    rdi,rbx
    0x26f7ffb: mov    rsi,r14
    0x26f7ffe: mov    rdx,rbp
    0x26f8001: call   r15
    0x26f8004: mov    rdi,rbp
    0x26f8007: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f800c: mov    rdi,r14
    0x26f800f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f8014: mov    rbp,QWORD PTR [rsp+0x18]
    0x26f8019: lea    rdi,[rsp+0x58]
    0x26f801e: mov    rsi,rax
    0x26f8021: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f8026: mov    bl,0x1
    0x26f8028: test   al,al
    0x26f802a: jne    26f8033
    0x26f802c: mov    rcx,QWORD PTR [rsp+0x30]
    0x26f8031: mov    ebx,ecx
    0x26f8033: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f8039: je     26f811a
    0x26f803f: test   al,al
    0x26f8041: je     26f811a
    0x26f8047: mov    rax,QWORD PTR [rsp+0x8]
    0x26f804c: mov    rax,QWORD PTR [rax]
    0x26f804f: mov    rbx,QWORD PTR [rax+0x10]
    0x26f8053: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f8058: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f805d: mov    DWORD PTR [rsp+0x20],eax
    0x26f8061: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f8066: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f806b: mov    rdi,rax
    0x26f806e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f8073: mov    QWORD PTR [rsp+0x30],rax
    0x26f8078: mov    rdi,r14
    0x26f807b: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f8080: mov    rdi,rax
    0x26f8083: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f8088: mov    QWORD PTR [rsp+0xb8],rax
    0x26f8090: lea    rax,[rsp+rbp*1]
    0x26f8094: add    rax,0x194
    0x26f809a: mov    ecx,DWORD PTR [rsp+0x58]
    0x26f809e: mov    QWORD PTR [rsp+0x18],rcx
    0x26f80a3: mov    ecx,DWORD PTR [rsp+0x5c]
    0x26f80a7: mov    QWORD PTR [rsp+0xb0],rcx
    0x26f80af: mov    rcx,QWORD PTR [rsp+0x10]
    0x26f80b4: mov    ecx,DWORD PTR [rcx]
    0x26f80b6: mov    QWORD PTR [rsp+0x10],rcx
    0x26f80bb: mov    ebp,DWORD PTR [rax]
    0x26f80bd: mov    rdi,r14
    0x26f80c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f80c5: mov    r15d,DWORD PTR [rax]
    0x26f80c8: mov    rdi,r14
    0x26f80cb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f80d0: mov    r10d,DWORD PTR [rax+0x4]
    0x26f80d4: mov    r11,rbx
    0x26f80d7: mov    bl,0x1
    0x26f80d9: mov    eax,0x0
    0x26f80de: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f80e3: lea    rsi,[rip+0x80e552]        # 2f0663c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x55c>
    0x26f80ea: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f80ee: mov    ecx,DWORD PTR [rsp+0x20]
    0x26f80f2: mov    r8,QWORD PTR [rsp+0x30]
    0x26f80f7: mov    r9,QWORD PTR [rsp+0xb8]
    0x26f80ff: push   r10
    0x26f8101: push   r15
    0x26f8103: push   rbp
    0x26f8104: push   QWORD PTR [rsp+0x28]
    0x26f8108: push   QWORD PTR [rsp+0xd0]
    0x26f810f: push   QWORD PTR [rsp+0x40]
    0x26f8113: call   r11
    0x26f8116: add    rsp,0x30
    0x26f811a: mov    ecx,ebx
    0x26f811c: mov    r15,QWORD PTR [rsp+0x80]
    0x26f8124: add    r15,0x1
    0x26f8128: cmp    r15,0x6
    0x26f812c: jb     26f7eb7
    0x26f8132: xor    r15d,r15d
    0x26f8135: test   cl,0x1
    0x26f8138: mov    ecx,0x0
    0x26f813d: jne    26f7eb7
    0x26f8143: lea    rdi,[rsp+0x60]
    0x26f8148: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x26f814d: lea    rdi,[rsp+0xe8]
    0x26f8155: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f815a: jmp    26f7a86
    0x26f815f: mov    rbx,rax
    0x26f8162: lea    rdi,[rsp+0x250]
    0x26f816a: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x26f816f: lea    rdi,[rsp+0x280]
    0x26f8177: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x26f817c: lea    rdi,[rsp+0x100]
    0x26f8184: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x26f8189: lea    rdi,[rsp+0x2b0]
    0x26f8191: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x26f8196: lea    rdi,[rsp+0x130]
    0x26f819e: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x26f81a3: lea    rdi,[rsp+0x160]
    0x26f81ab: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x26f81b0: jmp    26f8213
    0x26f81b2: jmp    26f822a
    0x26f81b4: jmp    26f822a
    0x26f81b6: jmp    26f822a
    0x26f81b8: jmp    26f822a
    0x26f81ba: jmp    26f822a
    0x26f81bc: jmp    26f822a
    0x26f81be: jmp    26f822a
    0x26f81c0: jmp    26f822a
    0x26f81c2: jmp    26f822a
    0x26f81c4: jmp    26f822a
    0x26f81c6: jmp    26f822a
    0x26f81c8: jmp    26f822a
    0x26f81ca: jmp    26f822a
    0x26f81cc: mov    rbx,rax
    0x26f81cf: lea    rdi,[rsp+0x2e8]
    0x26f81d7: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f81dc: jmp    26f8204
    0x26f81de: jmp    26f8201
    0x26f81e0: jmp    26f8201
    0x26f81e2: jmp    26f822a
    0x26f81e4: jmp    26f8201
    0x26f81e6: jmp    26f8201
    0x26f81e8: mov    rbx,rax
    0x26f81eb: jmp    26f81f2
    0x26f81ed: jmp    26f822a
    0x26f81ef: mov    rbx,rax
    0x26f81f2: lea    rdi,[rsp+0x190]
    0x26f81fa: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f81ff: jmp    26f822d
    0x26f8201: mov    rbx,rax
    0x26f8204: lea    rdi,[rsp+0x60]
    0x26f8209: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x26f820e: jmp    26f8213
    0x26f8210: mov    rbx,rax
    0x26f8213: lea    rdi,[rsp+0xe8]
    0x26f821b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f8220: jmp    26f822d
    0x26f8222: jmp    26f822a
    0x26f8224: jmp    26f822a
    0x26f8226: jmp    26f822a
    0x26f8228: jmp    26f822a
    0x26f822a: mov    rbx,rax
    0x26f822d: lea    rdi,[rsp+0x98]
    0x26f8235: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f823a: mov    rdi,rbx
    0x26f823d: call   1f76d40 <_Unwind_Resume@plt>
    */
    using Unit::Operations::RangeAttack;
    const auto& game = *player.game;
    const auto& config = game.GetConfiguration(player.id);
    if (config.IsHuman() || (!config.IsMinor() && config.level != Simulation::Initialization::barbarian)) return;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return;
    const auto& target = operation->GetTargetPoint();
    const int enemy = int(operation->GetEnemyPlayer());
    IdList ids;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ids);
    auto& roster = *player.EditUnits();
    const auto find = [&](unsigned id) { return RecycledIDContainer<Unit::Instance>::Find(roster.units, id); };
    const auto first = std::find_if(ids.begin(), ids.end(), [&](auto id) { return find(id) != nullptr; });
    if (first == ids.end()) return;
    const auto* registry = game.operations;
    if (!registry && game.components) registry = Simulation::UnitOperations::Registry::Get(*game.components);
    const auto* attack = registry ? dynamic_cast<const RangeAttack*>(
        registry->GetHandlerFromHash(RangeAttack::GetOperationHash())) : nullptr;
    if (!attack || !game.commands || !game.commands->worlds.formation)
        throw std::logic_error("siege needs live combat and formation orders");
    auto& formations = *game.commands->worlds.formation;
    auto& lifetime = formations.lifetime;
    const auto& combat = attack->world;
    const auto& rules = combat.placement(combat.actor(roster.movement.units.at(find(*first)->GetID())));
    const auto* plot = rules.map.GetPlot(target);
    if (!plot) return;
    bool prevented = false;
    if (enemy != -1) {
        const bool free = game.IsFreeCities(enemy);
        if (!free) {
            const auto walls = combat.wall_effects.find(enemy);
            if (walls != combat.wall_effects.end() && walls->second.buildings)
                prevented = walls->second.buildings->GetCityUrbanDefenses() > 0;
        }
        const auto& site = rules.plot(target).district;
        const auto at = lifetime.districts.find(plot->index);
        if (site && site->defensible && at != lifetime.districts.end()) {
            const auto key = at->second.city;
            const auto owner = lifetime.world.players.find(key.owner);
            const auto* city = owner == lifetime.world.players.end() ? nullptr :
                Simulation::TeleportOperations::FindCity(owner->second, key.id);
            if (city && free) {
                const auto* cities = game.components ? FreeCities::Manager::Get(*game.components) : combat.free_cities;
                if (const auto* record = cities ? cities->GetFreeCityAt(city->GetLocation()) : nullptr)
                    prevented = record->GetUrbanDefenses() > 0;
            } else if (city) {
                const Simulation::RangedOperations::CityWalls walls{*city};
                prevented |= walls.GetPreventBypassOuterDefenses();
                prevented |= walls.GetPreventMeleeAttackOuterDefenses();
            }
        }
    }
    for (auto id : ids) {
        auto* unit = find(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto& moving = roster.movement.units.at(unit->GetID());
        if (!moving.CanMove()) continue;
        const auto& actor = combat.actor(moving);
        if (prevented || !(actor.IsBypassWalls() || actor.IsEnableWallAttack() ||
                           actor.HasAnyBypassWallsPromotionClass() || actor.HasAnyEnableWallAttackPromotionClass())) continue;
        const auto* planner = unit->GetAiPlanner();
        PlotCoord destination;
        if (!planner || !planner->CanReach(target, 1, false, 1, &destination)) continue;
        player.roster->manager.SetProcessedTurn(unit->GetID(), true);
        auto& orders = formations.operations(*unit);
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, destination.x, destination.y, 0));
    }

    const auto at = lifetime.districts.find(plot->index);
    if (at == lifetime.districts.end()) return;
    if (!lifetime.IsBesieged(at->second, target)) {
        SiegeUnits candidates;
        for (auto id : ids) {
            auto* unit = find(id);
            if (!unit) continue;
            const auto& moving = roster.movement.units.at(unit->GetID());
            if (moving.CanMove() && !moving.bombard_combat && unit->GetAiPlanner()) candidates.push_back(unit);
        }
        positionSiegeUnits(player, target, candidates, rules);
    }
    if (!lifetime.IsBesieged(at->second, target)) return;
    for (auto id : ids) {
        auto* unit = find(id);
        if (!unit || !roster.movement.units.at(unit->GetID()).CanMove() ||
            unit->operations.IsDelayedDeath() || unit->range <= 0) continue;
        Simulation::SkipTurn::Request request;
        if (!RangeAttack::MakeRequest(*registry, target, request)) continue;
        auto& orders = formations.operations(*unit);
        if (!orders.CanStart(request)) continue;
        orders.Add(request);
        player.roster->manager.SetProcessedTurn(unit->GetID(), true);
    }
}

} // namespace GameCore::AI::BehaviorTree
