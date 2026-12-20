#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {
const Game::Culture& civicRules(const Player::Instance& player) {
    const auto* game = player.game;
    const auto* rules = game && game->components ? Game::Culture::Get(*game->components) : nullptr;
    if (!rules) {
        if (const auto* upkeep = player.active_upkeep()) rules = &upkeep->civic_rules;
        else if (game && game->grants) rules = &game->grants->civics;
        else throw std::logic_error("missing civics for tree analysis");
    }
    return *rules;
}

// Linux XP2 RVA 0x20282c0
void CivicAnalysis::Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player) {
    m_player = player;
    m_civic = civic;
    m_unlockedGovts.clear();
    m_unlockedPolicies.clear();
    const auto* row = Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic));
    m_isRepeatable = row->IsRepeatable();
    // The definition setters store the references as ordered collection indices.
    m_unlockedGovts.reserve(row->governments.size());
    for (const auto id : row->governments) m_unlockedGovts.push_back(GovernmentTypes{id});
    m_unlockedPolicies.reserve(row->policies.size());
    for (const auto id : row->policies) m_unlockedPolicies.push_back(PolicyTypes{id});
}

// XP2 pending 0x202a400
AutoVariableString CivicAnalysis::toString() const {
    /* XP2 assembly
    0x202a400: push   rbp
    0x202a401: push   r15
    0x202a403: push   r14
    0x202a405: push   r13
    0x202a407: push   r12
    0x202a409: push   rbx
    0x202a40a: sub    rsp,0x18
    0x202a40e: mov    rbx,rsi
    0x202a411: mov    r14,rdi
    0x202a414: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a419: mov    esi,0x80
    0x202a41e: mov    rdi,r14
    0x202a421: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a426: cmp    BYTE PTR [rbx+0xc],0x0
    0x202a42a: lea    rax,[rip+0xdd285d]        # 2dfcc8e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4be>
    0x202a431: lea    r15,[rip+0xf566a9]        # 2f80ae1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x321>
    0x202a438: cmove  r15,rax
    0x202a43c: cmp    BYTE PTR [rbx+0xd],0x0
    0x202a440: lea    rax,[rip+0xdd74b3]        # 2e018fa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xca>
    0x202a447: lea    r12,[rip+0xf5100f]        # 2f7b45d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1fd>
    0x202a44e: cmove  r12,rax
    0x202a452: cmp    BYTE PTR [rbx+0xe],0x0
    0x202a456: lea    rax,[rip+0xdd74a4]        # 2e01901 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xd1>
    0x202a45d: lea    r13,[rip+0xe70c66]        # 2e9b0ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x599a>
    0x202a464: cmove  r13,rax
    0x202a468: mov    eax,DWORD PTR [rbx+0x8]
    0x202a46b: mov    DWORD PTR [rsp+0xc],eax
    0x202a46f: mov    ebp,DWORD PTR [rbx+0x18]
    0x202a472: lea    rdi,[rbx+0x10]
    0x202a476: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a47b: cvtss2sd xmm0,xmm0
    0x202a47f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x202a485: add    rbx,0x14
    0x202a489: mov    rdi,rbx
    0x202a48c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a491: cvtss2sd xmm1,xmm0
    0x202a495: mov    DWORD PTR [rsp],ebp
    0x202a498: lea    rsi,[rip+0xdd7422]        # 2e018c1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x91>
    0x202a49f: mov    al,0x2
    0x202a4a1: mov    rdi,r14
    0x202a4a4: mov    edx,DWORD PTR [rsp+0xc]
    0x202a4a8: mov    rcx,r15
    0x202a4ab: mov    r8,r12
    0x202a4ae: mov    r9,r13
    0x202a4b1: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x202a4b7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a4bc: mov    rax,r14
    0x202a4bf: add    rsp,0x18
    0x202a4c3: pop    rbx
    0x202a4c4: pop    r12
    0x202a4c6: pop    r13
    0x202a4c8: pop    r14
    0x202a4ca: pop    r15
    0x202a4cc: pop    rbp
    0x202a4cd: ret
    0x202a4ce: mov    rbx,rax
    0x202a4d1: mov    rdi,r14
    0x202a4d4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a4d9: mov    rdi,rbx
    0x202a4dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a400);
}

// Linux XP2 RVA 0x202a7e0
CivicAnalysis::CivicAnalysis() : m_player(nullptr), m_civic{-1}, m_isOwned(false),
    m_isFavored(false), m_hasBoost(false), m_isRepeatable(false), m_soloValue{}, m_fullValue{},
    m_turnsToUnlock(-1), m_nextCivicNeeded{-1} {}

// Linux XP2 RVA 0x202a850
CivicAnalysis::~CivicAnalysis() = default;

// Linux XP2 RVA 0x202a870
void CivicAnalysis::Execute(uint32_t) {
    if (m_civic == CivicTypes{-1} || !m_player) return;
    m_turnsToUnlock = -1;
    m_isFavored = false;
    m_soloValue = 0;
    m_nextCivicNeeded = m_civic;
    const auto* culture = m_player->GetCulture();
    const auto& rules = civicRules(*m_player);
    const auto& queue = culture->GetCivicQueue();
    const int current = queue.empty() ? -1 : queue.front();
    const int goal = static_cast<int>(m_civic);
    if (!m_isRepeatable && (m_isOwned || culture->HasCivic(rules, goal))) {
        m_isOwned = true;
        m_fullValue = m_soloValue;
        return;
    }
    if (!m_hasBoost) m_hasBoost = culture->HasBoostBeenTriggered(rules, goal);

    const auto* upkeep = m_player->active_upkeep();
    if (!upkeep) throw std::logic_error("missing active civic yield inputs");
    ::Types::Vector<CivicTypes, ::Types::LinearAlloc::Default<1, 0>> level, next;
    level.push_back(m_civic);
    unsigned turns = 0;
    for (int depth = 0; depth < ALLOWED_DEPTH && !level.empty(); ++depth) {
        for (auto civic : level) {
            const int index = static_cast<int>(civic);
            const int duration = culture->GetTurnsLeft(rules, index, upkeep->culture_turn.yield);
            turns += duration > 0 ? duration : rules.GetCivicCost(index, false);
            if (culture->CanProgress(rules, index)) continue;
            const auto& prerequisites = rules.GetCivicPrerequisites(civic);
            next.reserve(prerequisites.size());
            for (const auto id : prerequisites) {
                if (culture->HasCivic(rules, static_cast<int>(id)) || std::ranges::find(next, id) != next.end()) continue;
                next.push_back(id);
                if (static_cast<int>(id) != current) m_nextCivicNeeded = id;
            }
        }
        level = std::move(next);
        next.clear();
    }
    if (level.empty()) {
        m_turnsToUnlock = std::max(0, static_cast<int>(turns));
        const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
        const int horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD);
        const auto& ai = m_player->GetCultureAI();
        const auto& policies = ai.GetPolicyAnalyzers();
        const auto& governments = ai.GetGovernmentAnalyzers();
        const auto& modifiers = ai.GetCivicAnalyzers();
        m_soloValue = ValueManager::Value(m_civic, discount, m_turnsToUnlock, horizon, *m_player,
            m_unlockedPolicies, m_unlockedGovts, policies, governments, &modifiers[goal]);
    }
    m_fullValue = m_soloValue;
}

// Linux XP2 RVA 0x202acd0
void CivicAnalysis::CalculateFullValue(const Rows& civicAnalysis, bool isFavored) {
    if (m_turnsToUnlock < 0) return;

    m_fullValue = 0;
    ::Types::Vector<CivicTypes, ::Types::LinearAlloc::Default<1, 0>> level, next;
    level.push_back(m_civic);
    const auto* rules = &civicRules(*m_player);
    for (int depth = 0; depth < ALLOWED_DEPTH && !level.empty(); ++depth) {
        for (const auto civic : level) {
            const int index = static_cast<int>(civic);
            if (index == -1 || index >= static_cast<int>(civicAnalysis.size())) continue;
            m_fullValue += std::max(civicAnalysis[index].m_soloValue, FixedPoint{0});
            const auto& prerequisites = rules->GetCivicPrerequisites(civic);
            next.reserve(prerequisites.size());
            for (const auto id : prerequisites) {
                if (std::ranges::find(next, id) == next.end())
                    next.push_back(id);
            }
        }
        level = next;
        next.clear();
    }
    if (isFavored) m_fullValue *= FixedPoint{1.5f};
}

// Linux XP2 RVA 0x2037920
bool CivicAnalysis::IsOwned() const { return m_isOwned; }

// Linux XP2 RVA 0x2037930
int CivicAnalysis::TurnsNeeded() const { return m_turnsToUnlock; }

// Linux XP2 RVA 0x2037950
GameCore::CivicTypes CivicAnalysis::NextCivicNeeded() const { return m_nextCivicNeeded; }

// Linux XP2 RVA 0x2037960
GameCore::CivicTypes CivicAnalysis::GoalCivic() const { return m_civic; }

// Linux XP2 RVA 0x2037970
FixedPoint CivicAnalysis::Value() const { return m_fullValue; }

// Linux XP2 RVA 0x20379b0
void CivicAnalysis::Increase(FixedPoint value) { m_fullValue += value; }

// Linux XP2 RVA 0x203b700
bool CivicAnalysis::HasBoost() const { return m_hasBoost; }

// Linux XP2 RVA 0x203c850
CivicAnalysis& CivicAnalysis::operator=(const CivicAnalysis&) = default;

// Linux XP2 RVA 0x2047c60
CivicAnalysis::CivicAnalysis(const CivicAnalysis&) = default;

// Linux XP2 RVA 0x2053150
FixedPoint CivicAnalysis::SoloValue() const { return m_soloValue; }

} // namespace GameCore::AI
