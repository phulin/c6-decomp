#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

#include <map>
#include <vector>

namespace GameCore::AI {

namespace {
// Bind the existing defender query to the plot's ordered occupants. The
// attacker is absent, so there is no attacking formation or owner roster.
const Unit::Instance* CampDefender(const Map::Plot::Instance& plot) {
    const auto& grants = plot.terrain.world.build.game.grants;
    const Formation::Instance formation;
    const Simulation::Movement::Units attackers;
    Rules::Players::Shared::Instance rules{plot.GetMap(), formation, attackers, -1, 0};
    using Moving = Simulation::Movement::Unit;
    std::vector<const Moving*> occupants;
    std::map<const Moving*, const Unit::Instance*> roster;
    rules.occupants = [&](PlotCoord location, int layer) -> Simulation::Movement::Occupants {
        for (auto key : grants.occupants.GetUnits(location, layer)) {
            const auto player = grants.players.find(key.owner);
            if (player == grants.players.end()) continue;
            const auto& units = player->second.units;
            const auto found = units.find(key.id);
            if (found == units.end() || found->second.GetID() != key.id) continue;
            const auto* movement = &player->second.movement.units.at(key.id);
            occupants.push_back(movement);
            roster.emplace(movement, &found->second);
        }
        return occupants;
    };
    rules.delayed_death = [&](const Moving& unit) {
        return roster.at(&unit)->operations.IsDelayedDeath();
    };
    const auto* best = rules.GetBestDefender(plot.plot.GetLocation(), -1, -1, nullptr, 1);
    return best ? roster.at(best) : nullptr;
}
} // namespace

// XP2 pending 0x1ffd930
AutoVariableString BarbarianKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd930: push   r14
    0x1ffd932: push   rbx
    0x1ffd933: push   rax
    0x1ffd934: mov    rbx,rsi
    0x1ffd937: mov    r14,rdi
    0x1ffd93a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd93f: mov    edx,DWORD PTR [rbx]
    0x1ffd941: mov    ecx,DWORD PTR [rbx+0x4]
    0x1ffd944: mov    r8d,DWORD PTR [rbx+0x8]
    0x1ffd948: mov    r9d,DWORD PTR [rbx+0xc]
    0x1ffd94c: lea    rsi,[rip+0xe003e5]        # 2dfdd38 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x208>
    0x1ffd953: xor    eax,eax
    0x1ffd955: mov    rdi,r14
    0x1ffd958: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffd95d: mov    rax,r14
    0x1ffd960: add    rsp,0x8
    0x1ffd964: pop    rbx
    0x1ffd965: pop    r14
    0x1ffd967: ret
    0x1ffd968: mov    rbx,rax
    0x1ffd96b: mov    rdi,r14
    0x1ffd96e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffd973: mov    rdi,rbx
    0x1ffd976: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffd930);
}

// Linux XP2 RVA 0x1fff470
BarbarianKnowledge::BarbarianKnowledge()
    : m_campLocation(PlotCoord::Default()), m_turnsSinceObservation(0), m_guard(UnitTypes{-1}) {}

// Linux XP2 RVA 0x1fff490
BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot)
    : m_campLocation(plot.plot.GetLocation()), m_turnsSinceObservation(0), m_guard(UnitTypes{-1}) {}

// Linux XP2 RVA 0x1fff4b0
void BarbarianKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}

// Linux XP2 RVA 0x1fff4c0
void BarbarianKnowledge::UpdateCamp(const GameCore::Map::Plot::Instance & plot) {
    m_turnsSinceObservation = 0;
    const auto* guard = CampDefender(plot);
    m_guard = guard ? UnitTypes{guard->GetType()} : UnitTypes{-1};
}

// XP2 pending 0x1fff520
void BarbarianKnowledge::LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff520: push   rax
    0x1fff521: mov    r10d,edx
    0x1fff524: mov    edx,esi
    0x1fff526: test   rcx,rcx
    0x1fff529: je     1fff54e
    0x1fff52b: mov    r11,QWORD PTR [rcx]
    0x1fff52e: mov    r8d,DWORD PTR [rdi]
    0x1fff531: mov    r9d,DWORD PTR [rdi+0x4]
    0x1fff535: mov    eax,DWORD PTR [rdi+0xc]
    0x1fff538: mov    DWORD PTR [rsp],eax
    0x1fff53b: lea    rsi,[rip+0xdfe818]        # 2dfdd5a <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x22a>
    0x1fff542: xor    eax,eax
    0x1fff544: mov    rdi,rcx
    0x1fff547: mov    ecx,r10d
    0x1fff54a: call   QWORD PTR [r11+0x10]
    0x1fff54e: pop    rax
    0x1fff54f: ret
    */
    xp2::unimplemented(0x1fff520);
}

// Linux XP2 RVA 0x20043a0
BarbarianKnowledge::~BarbarianKnowledge() = default;

// Linux XP2 RVA 0x2008550
BarbarianKnowledge::BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &) = default;

// Linux XP2 RVA 0x2167540
const GameCore::PlotCoord & BarbarianKnowledge::GetLocation() const {
    return m_campLocation;
}

} // namespace GameCore::AI
