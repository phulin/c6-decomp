#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Espionage.hpp"
#include <stdexcept>

namespace GameCore::AI {

// XP2 pending 0x1ffde30
AutoVariableString WarKnowledge::toString() const {
    /* XP2 assembly
    0x1ffde30: push   rbp
    0x1ffde31: push   r14
    0x1ffde33: push   rbx
    0x1ffde34: sub    rsp,0x10
    0x1ffde38: mov    rbx,rsi
    0x1ffde3b: mov    r14,rdi
    0x1ffde3e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffde43: mov    esi,0x40
    0x1ffde48: mov    rdi,r14
    0x1ffde4b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x1ffde50: mov    ebp,DWORD PTR [rbx]
    0x1ffde52: lea    rdi,[rbx+0xc]
    0x1ffde56: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffde5b: cvtss2sd xmm0,xmm0
    0x1ffde5f: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1ffde65: add    rbx,0x8
    0x1ffde69: mov    rdi,rbx
    0x1ffde6c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1ffde71: cvtss2sd xmm1,xmm0
    0x1ffde75: lea    rsi,[rip+0xdffef6]        # 2dfdd72 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x242>
    0x1ffde7c: mov    al,0x2
    0x1ffde7e: mov    rdi,r14
    0x1ffde81: mov    edx,ebp
    0x1ffde83: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1ffde89: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffde8e: mov    rax,r14
    0x1ffde91: add    rsp,0x10
    0x1ffde95: pop    rbx
    0x1ffde96: pop    r14
    0x1ffde98: pop    rbp
    0x1ffde99: ret
    0x1ffde9a: mov    rbx,rax
    0x1ffde9d: mov    rdi,r14
    0x1ffdea0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffdea5: mov    rdi,rbx
    0x1ffdea8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffde30);
}

// Linux XP2 RVA 0x1fff550
WarKnowledge::WarKnowledge() noexcept : m_opponent{-1}, m_isActive(false), m_goalScore{}, m_currentTally{} {}

// Linux XP2 RVA 0x1fff580
void WarKnowledge::Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, FixedPointT<8> goalScore) {
    m_opponent = opponent;
    m_goalScore = goalScore;
    m_currentTally = 0;
    m_isActive = true;
}

// Linux XP2 RVA 0x1fff5b0
void WarKnowledge::DecayScore() {
    auto& tally = m_currentTally.raw;
    // FixedPointT<8>::Abs multiplies negative values by -1 with 32-bit wrap.
    const int magnitude = tally < 0 ? int(0u - unsigned(tally)) : tally;
    const int step = magnitude > 1000 * 256 ? 100 * 256 : 10 * 256;
    tally = tally > 0 ? std::max(0, tally - step) : std::min(0, tally + step);
}

// Linux XP2 RVA 0x1fff690
void WarKnowledge::CaptureUnit(GameCore::UnitTypes capturedUnit, FixedPointT<8> unitValue) {
    m_currentTally.raw = int(unsigned(m_currentTally.raw) + unsigned(unitValue.raw));
}

// Linux XP2 RVA 0x1fff6a0
void WarKnowledge::CaptureCity(GameCore::Player::CityID city) {}

namespace {

FixedPointT<8> unitWarScore(const Unit::Instance& unit) {
    const int cost = Definitions::GetUnitDefinitions().At(unsigned(unit.GetType()))->GetCost();
    auto& roster = *unit.roster;
    auto& live = roster.players.at(unit.GetOwner()).units.at(unit.GetID());
    const auto level = roster.GetExperience(live).GetLevel();
    return FixedPointT<8>(int(unsigned(cost >> 2) + (unsigned(level) - 1u) * unsigned(cost >> 4)));
}

FixedPointT<8> observedCityValue(const CityKnowledge& knowledge) {
    const auto* map = Context::Globals::GetMap();
    if (!map || !map->GetImprovementBuilder().game.identities)
        throw std::logic_error("missing city valuation services");
    const auto& builder = map->GetImprovementBuilder();
    // All production queues bind the same building definitions. A captured
    // city may no longer exist under the ID recorded in the observation.
    for (const auto& [owner, cities] : builder.game.players) {
        for (const auto& [id, city] : cities.GetList()) {
            const auto* production = city.GetBuildQueue().effects.buildings;
            if (production)
                return builder.yields.defs.CityValue(knowledge, nullptr, production->definitions,
                                                      *builder.game.identities);
        }
    }
    throw std::logic_error("missing building definitions for war score");
}

} // namespace

// Linux XP2 RVA 0x1fff6b0
void WarKnowledge::EnemyKilledMyUnit(const GameCore::Unit::Instance * unit) {
    m_currentTally -= unitWarScore(*unit);
}

// Linux XP2 RVA 0x1fff720
void WarKnowledge::KilledEnemyUnit(const GameCore::Unit::Instance * unit) {
    m_currentTally += unitWarScore(*unit);
}

// Linux XP2 RVA 0x1fff790
void WarKnowledge::ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine) {
    m_currentTally += FixedPointT<8>(mine ? -30 : 30);
}

// Linux XP2 RVA 0x1fff7d0
void WarKnowledge::BuildingPillaged(GameCore::BuildingTypes building, bool mine) {
    const int value = Definitions::GetBuildingDefinitions().At(unsigned(building))->GetCost() >> 2;
    m_currentTally += FixedPointT<8>(mine ? -value : value);
}

// Linux XP2 RVA 0x1fff840
void WarKnowledge::DistrictPillaged(GameCore::DistrictTypes district, bool mine) {
    const int value = Definitions::GetDistrictDefinitions().At(unsigned(district))->GetCost() >> 2;
    m_currentTally += FixedPointT<8>(mine ? -value : value);
}

// Linux XP2 RVA 0x1fff8b0
void WarKnowledge::CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine) {
    const auto value = observedCityValue(knowledge);
    m_currentTally += value * FixedPointT<8>(mine ? -1 : 1) * FixedPointT<8>(0.02f);
}

// Linux XP2 RVA 0x1fff950
void WarKnowledge::LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity) {
    const auto value = observedCityValue(knowledge);
    m_currentTally += value * FixedPointT<8>(0.3f) * FixedPointT<8>(isMyCity ? -1 : 1);
}

// XP2 pending 0x1fff9f0
void WarKnowledge::LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff9f0: push   rbp
    0x1fff9f1: push   r15
    0x1fff9f3: push   r14
    0x1fff9f5: push   r13
    0x1fff9f7: push   r12
    0x1fff9f9: push   rbx
    0x1fff9fa: sub    rsp,0x18
    0x1fff9fe: mov    rbx,rcx
    0x1fffa01: mov    r14d,edx
    0x1fffa04: mov    r15d,esi
    0x1fffa07: mov    rbp,rdi
    0x1fffa0a: test   rbx,rbx
    0x1fffa0d: je     1fffa96
    0x1fffa13: mov    r12d,DWORD PTR [rbp+0x0]
    0x1fffa17: cmp    r12d,0xffffffff
    0x1fffa1b: je     1fffa96
    0x1fffa1d: mov    rax,QWORD PTR [rbx]
    0x1fffa20: mov    rax,QWORD PTR [rax+0x10]
    0x1fffa24: mov    QWORD PTR [rsp+0x10],rax
    0x1fffa29: cmp    BYTE PTR [rbp+0x4],0x0
    0x1fffa2d: lea    rax,[rip+0xdfe284]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x1fffa34: lea    r13,[rip+0xdfe1a5]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x1fffa3b: cmove  r13,rax
    0x1fffa3f: lea    rdi,[rbp+0xc]
    0x1fffa43: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fffa48: cvtss2sd xmm0,xmm0
    0x1fffa4c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x1fffa52: add    rbp,0x8
    0x1fffa56: mov    rdi,rbp
    0x1fffa59: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x1fffa5e: cvtss2sd xmm1,xmm0
    0x1fffa62: lea    rsi,[rip+0xdfe32b]        # 2dfdd94 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x264>
    0x1fffa69: mov    al,0x2
    0x1fffa6b: mov    rdi,rbx
    0x1fffa6e: mov    edx,r15d
    0x1fffa71: mov    ecx,r14d
    0x1fffa74: mov    r8d,r12d
    0x1fffa77: mov    r9,r13
    0x1fffa7a: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x1fffa80: mov    r11,QWORD PTR [rsp+0x10]
    0x1fffa85: add    rsp,0x18
    0x1fffa89: pop    rbx
    0x1fffa8a: pop    r12
    0x1fffa8c: pop    r13
    0x1fffa8e: pop    r14
    0x1fffa90: pop    r15
    0x1fffa92: pop    rbp
    0x1fffa93: jmp    r11
    0x1fffa96: add    rsp,0x18
    0x1fffa9a: pop    rbx
    0x1fffa9b: pop    r12
    0x1fffa9d: pop    r13
    0x1fffa9f: pop    r14
    0x1fffaa1: pop    r15
    0x1fffaa3: pop    rbp
    0x1fffaa4: ret
    */
    xp2::unimplemented(0x1fff9f0);
}

// Linux XP2 RVA 0x2003ff0
GameCore::PlayerTypes WarKnowledge::Opponent() const { return m_opponent; }

// Linux XP2 RVA 0x2004700
FixedPointT<8> WarKnowledge::CurrentWarScore() const {
    return m_currentTally;
}

// Linux XP2 RVA 0x2004720
FixedPointT<8> WarKnowledge::Goal() const {
    return m_goalScore;
}

// Linux XP2 RVA 0x2008350
WarKnowledge::WarKnowledge(GameCore::AI::WarKnowledge &&) noexcept = default;

// Linux XP2 RVA 0x2008fc0
WarKnowledge::WarKnowledge(const GameCore::AI::WarKnowledge &) = default;

} // namespace GameCore::AI
