#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {
namespace {
const Game::Techs& techRules(const Player::Instance& player) {
    const auto* game = player.game;
    const auto* rules = game && game->components ? Game::Techs::Get(*game->components) : nullptr;
    if (!rules) {
        if (const auto* upkeep = player.active_upkeep()) rules = &upkeep->tech_rules;
        else if (game && game->grants) rules = &game->grants->techs;
        else throw std::logic_error("missing techs for tree analysis");
    }
    return *rules;
}
} // namespace

// XP2 pending 0x2184070
AutoVariableString TechTreeAnalysis::toString() const {
    /* XP2 assembly
    0x2184070: push   rbp
    0x2184071: push   r15
    0x2184073: push   r14
    0x2184075: push   rbx
    0x2184076: push   rax
    0x2184077: mov    rbx,rsi
    0x218407a: mov    r14,rdi
    0x218407d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2184082: mov    esi,0x80
    0x2184087: mov    rdi,r14
    0x218408a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x218408f: mov    r15d,DWORD PTR [rbx]
    0x2184092: mov    ebp,DWORD PTR [rbx+0x4]
    0x2184095: lea    rdi,[rbx+0x10]
    0x2184099: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x218409e: cvtss2sd xmm0,xmm0
    0x21840a2: movsd  QWORD PTR [rsp],xmm0
    0x21840a7: lea    rdi,[rbx+0x14]
    0x21840ab: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21840b0: cvtss2sd xmm1,xmm0
    0x21840b4: mov    r8d,DWORD PTR [rbx+0x1c]
    0x21840b8: lea    rsi,[rip+0xcaa7de]        # 2e2e89d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xdd>
    0x21840bf: mov    al,0x2
    0x21840c1: mov    rdi,r14
    0x21840c4: mov    edx,r15d
    0x21840c7: mov    ecx,ebp
    0x21840c9: movsd  xmm0,QWORD PTR [rsp]
    0x21840ce: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21840d3: mov    rax,r14
    0x21840d6: add    rsp,0x8
    0x21840da: pop    rbx
    0x21840db: pop    r14
    0x21840dd: pop    r15
    0x21840df: pop    rbp
    0x21840e0: ret
    0x21840e1: mov    rbx,rax
    0x21840e4: mov    rdi,r14
    0x21840e7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21840ec: mov    rdi,rbx
    0x21840ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2184070);
}

// Linux XP2 RVA 0x2184100
TechTreeAnalysis::TechTreeAnalysis() : m_tech{-1}, m_nextTech{-1}, m_player(nullptr),
    m_value{}, m_fullValue{}, m_hasTech(false), m_hasBoost(false), m_isLeaf(false),
    m_isRepeatable(false), m_turnsToResearch(-1) {}

// Linux XP2 RVA 0x2184170
TechTreeAnalysis::~TechTreeAnalysis() = default;

// Linux XP2 RVA 0x2184190
void TechTreeAnalysis::Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player) {
    m_tech = tech;
    m_nextTech = tech;
    m_hasTech = false;
    m_hasBoost = false;
    const auto index = static_cast<unsigned>(tech);
    m_isRepeatable = Definitions::GetTechnologyDefinitions().At(index)->IsRepeatable();
    m_player = &player;
    m_value = 0;
    m_fullValue = 0;
    for (const auto& unit : Definitions::GetUnitDefinitions()) {
        const auto* prerequisite = unit->GetPrereqTechReference();
        if (prerequisite && prerequisite->GetCollectionIndex() == index)
            m_units.push_back(UnitTypes{static_cast<int>(unit->GetCollectionIndex())});
    }
    for (const auto& building : Definitions::GetBuildingDefinitions()) {
        const auto* prerequisite = building->GetPrereqTechReference();
        // 0x21842c9 stores the prerequisite index again for each matching building.
        if (prerequisite && prerequisite->GetCollectionIndex() == index)
            m_buildings.push_back(BuildingTypes{static_cast<int>(prerequisite->GetCollectionIndex())});
    }
    m_isLeaf = true;
    const auto& rules = techRules(player);
    for (const auto id : rules) {
        const auto& prerequisites = rules.GetTechPrerequisites(id);
        if (std::ranges::find(prerequisites, tech) != prerequisites.end()) {
            m_isLeaf = false;
            break;
        }
    }
}

// Linux XP2 RVA 0x21843a0
void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
}

// Linux XP2 RVA 0x21843d0
void TechTreeAnalysis::Evaluate() {
    m_nextTech = m_tech;
    const auto* techs = m_player->GetTechs();
    const auto& rules = techRules(*m_player);
    m_turnsToResearch = -1;
    const auto& queue = techs->GetResearchQueue();
    const int current = queue.empty() ? -1 : queue.front();
    const int goal = static_cast<int>(m_tech);
    if (!m_hasBoost) m_hasBoost = techs->HasBoostBeenTriggered(rules, goal);
    if (!m_isRepeatable && (m_hasTech || techs->HasTech(rules, goal))) {
        m_hasTech = true;
        m_value = 0;
        m_fullValue = m_value;
        return;
    }

    const auto* upkeep = m_player->active_upkeep();
    if (!upkeep) throw std::logic_error("missing active research yield inputs");
    ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> level;
    level.push_back(m_tech);
    unsigned turns = 0;
    for (int depth = 0; depth < ALLOWED_DEPTH && !level.empty(); ++depth) {
        decltype(level) next;
        for (auto tech : level) {
            const int index = static_cast<int>(tech);
            const int duration = techs->GetTurnsLeft(rules, index, upkeep->science);
            turns += duration > 0 ? duration : rules.GetTechCost(index, false);
            if (techs->CanResearch(rules, index)) continue;
            for (const auto id : rules.GetTechPrerequisites(tech)) {
                if (techs->HasTech(rules, static_cast<int>(id)) || std::ranges::find(next, id) != next.end()) continue;
                next.push_back(id);
                if (static_cast<int>(id) != current) m_nextTech = id;
            }
        }
        level = next;
    }
    if (level.empty()) {
        m_turnsToResearch = std::max(0, static_cast<int>(turns));
        const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
        const int horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD);
        const auto& modifiers = m_player->GetResearchAI().GetTechModifierAnalyzers();
        m_value = ValueManager::Value(m_tech, discount, m_turnsToResearch, horizon, *m_player, &modifiers[goal]);
    }
    // A deeper tree keeps the prior solo score.
    m_fullValue = m_value;
}

// Linux XP2 RVA 0x2184770
void TechTreeAnalysis::CalculateFullValue(const Rows& techAnalysis, bool isFavored) {
    if (m_turnsToResearch < 0) return;

    ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> level;
    level.push_back(m_tech);
    const auto* rules = &techRules(*m_player);
    for (int depth = 0; depth < ALLOWED_DEPTH && !level.empty(); ++depth) {
        decltype(level) next;
        for (const auto tech : level) {
            // The goal's contribution is already in the running value.
            if (tech != m_tech)
                m_fullValue += std::max(techAnalysis[static_cast<int>(tech)].m_value, FixedPoint{0});
            for (const auto id : rules->GetTechPrerequisites(tech)) {
                if (!m_player->GetTechs()->HasTech(*rules, static_cast<int>(id)) && std::ranges::find(next, id) == next.end())
                    next.push_back(id);
            }
        }
        level = next;
    }
    if (isFavored) m_fullValue *= FixedPoint{1.5f};
}

// Linux XP2 RVA 0x2189d00
GameCore::TechTypes TechTreeAnalysis::GoalTech() const { return m_tech; }

// Linux XP2 RVA 0x2189d20
FixedPoint TechTreeAnalysis::Value() const { return m_fullValue; }

// Linux XP2 RVA 0x2189d70
GameCore::TechTypes TechTreeAnalysis::NextTech() const { return m_nextTech; }

// Linux XP2 RVA 0x2189db0
int TechTreeAnalysis::GetNumTurns() const { return m_turnsToResearch; }

// Linux XP2 RVA 0x2189dc0
bool TechTreeAnalysis::HasBoost() const { return m_hasBoost; }

// Linux XP2 RVA 0x2189f60
bool TechTreeAnalysis::HasTech() const { return m_hasTech; }

// Linux XP2 RVA 0x2189fb0
int TechTreeAnalysis::GetNumUnits() const { return static_cast<int>(m_units.size()); }

// Linux XP2 RVA 0x2189fc0
UnitTypes TechTreeAnalysis::GetUnit(int i) const { return m_units[i]; }

// Linux XP2 RVA 0x218a000
void TechTreeAnalysis::Increase(FixedPoint amount) {
    if (!m_hasTech) m_fullValue += amount;
}

// Linux XP2 RVA 0x218a5f0
bool TechTreeAnalysis::IsLeaf() const { return m_isLeaf; }

// Linux XP2 RVA 0x218d860
TechTreeAnalysis::TechTreeAnalysis(const TechTreeAnalysis&) = default;

// Linux XP2 RVA 0x2190b00
FixedPoint TechTreeAnalysis::SoloValue() const { return m_value; }

// Linux XP2 RVA 0x2190b20
TechTreeAnalysis& TechTreeAnalysis::operator=(const TechTreeAnalysis&) = default;

} // namespace GameCore::AI
