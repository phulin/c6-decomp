#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Store.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Simulation/UnitAiTurns.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <vector>

namespace {

using namespace GameCore;

int faithYieldIndex() {
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        const auto& yields = Definitions::GetYieldDefinitions();
        if (yields.GetCount() > 0) return yields.FindIndex("YIELD_FAITH");
    }
    return 5;
}

FixedPoint playerFaithBalance(const Player::Instance* player) {
    if (!player) return FixedPoint{0};
    const int id = player->GetID();
    if (id < 0) return FixedPoint{0};
    if (const auto* upkeep = player->active_upkeep(); upkeep && upkeep->faith) {
        const auto& players = upkeep->faith->inputs.world.players;
        if (static_cast<std::size_t>(id) < players.size())
            return FixedPoint::FromRaw(players[static_cast<std::size_t>(id)].GetFaithBalance());
    }
    if (player->game && player->game->grants) {
        const auto& players = player->game->grants->faith.players;
        if (static_cast<std::size_t>(id) < players.size())
            return FixedPoint::FromRaw(players[static_cast<std::size_t>(id)].GetFaithBalance());
    }
    return FixedPoint{0};
}

FixedPoint playerFaithYield(const Player::Instance* player) {
    if (!player) return FixedPoint{0};
    if (const auto* upkeep = player->active_upkeep(); upkeep && upkeep->faith) {
        return FixedPoint::FromRaw(
            upkeep->faith->player.GetFaithYield(upkeep->faith->game, upkeep->faith->inputs));
    }
    return FixedPoint{0};
}

int unitReligiousStrength(const Player::Instance* player, const Unit::Instance& unit) {
    if (!player) return 0;
    const auto* units = player->GetUnits();
    if (!units) return 0;
    if (auto it = units->movement.units.find(unit.GetID()); it != units->movement.units.end())
        return Unit::Religion::GetReligiousStrength(it->second);
    return 0;
}

int unitReligionType(const Player::Instance* player, const Unit::Instance& unit) {
    if (!player) return Simulation::Religion::none;
    const auto* units = player->GetUnits();
    if (!units) return Simulation::Religion::none;
    if (auto it = units->movement.units.find(unit.GetID()); it != units->movement.units.end())
        return Unit::Religion::GetReligionType(it->second);
    return Simulation::Religion::none;
}

// Mirrors GameCore::Unit::Instance::CanAttack() at Linux XP2 RVA 0x2182390.
bool unitCanAttack(const Unit::Instance& unit, int religiousStrength) {
    if (!unit.IsCombat() && religiousStrength <= 0) return false;
    return !unit.GetCombatModifiers().cannot_attack;
}

int playerUnitCost(const Player::Instance* player, const City::Instance* hint, int unitIdx) {
    if (hint && hint->GetBuildQueue().effects.units)
        return hint->GetBuildQueue().effects.units->player.GetCost(unitIdx);
    if (player) {
        if (const auto* cities = player->GetCities()) {
            for (auto it = cities->Begin(); it != cities->End(); ++it) {
                if (it->second.GetBuildQueue().effects.units)
                    return it->second.GetBuildQueue().effects.units->player.GetCost(unitIdx);
            }
        }
    }
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        if (const auto* def = Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unitIdx)))
            return def->GetCost();
    }
    return 0;
}

std::optional<Simulation::CityCommandManager> makeFaithCommandManager(
    Player::Instance* player, const Simulation::CityPurchase* purchase) {
    if (!player || !purchase) return std::nullopt;
    const GameCore::Phase::Processor* turns = nullptr;
    bool paused = false;
    if (auto* cityManager = player->GetCityManager(); cityManager && cityManager->operations) {
        turns = &cityManager->operations->Turns();
        paused = cityManager->roster().player.world.paused;
    } else if (player->game) {
        turns = &player->game->processor;
    }
    if (!turns) return std::nullopt;
    return Simulation::CityCommandManager{*turns, purchase, paused};
}

} // namespace

namespace GameCore::BOUNDEDKNAPSACK_ALGORITHM {

// Linux XP2 RVA 0x2176dd0
template <class RandomIt, class WeightFn, class CompareFn>
RandomIt bounded_knapsack(RandomIt first, RandomIt last, unsigned capacity,
                         WeightFn getWeight, CompareFn greater) {
    using MissionaryAssignment = std::iter_value_t<RandomIt>;
    if (capacity == 0 || first == last) return first;
    const auto count = static_cast<std::size_t>(last - first);
    const std::size_t cols = static_cast<std::size_t>(capacity) + 1;
    struct Cell {
        MissionaryAssignment total{};
        bool taken = false;
    };
    std::vector<Cell> table((count + 1) * cols);
    const auto at = [&](std::size_t row, std::size_t col) -> Cell& {
        return table[row * cols + col];
    };
    for (std::size_t i = 0; i < count; ++i) {
        const auto& item = first[static_cast<std::ptrdiff_t>(i)];
        const unsigned itemWeight = static_cast<unsigned>(getWeight(item));
        for (std::size_t w = 0; w < cols; ++w) {
            const Cell& prev = at(i, w);
            Cell& cur = at(i + 1, w);
            if (w >= itemWeight) {
                const MissionaryAssignment candidate = at(i, w - itemWeight).total + item;
                if (greater(candidate, prev.total)) {
                    cur.total = candidate;
                    cur.taken = true;
                    continue;
                }
            }
            cur.total = prev.total;
            cur.taken = false;
        }
    }
    std::vector<MissionaryAssignment> chosen;
    std::size_t remaining = capacity;
    for (std::size_t i = count; i > 0; --i) {
        if (at(i, remaining).taken) {
            const auto& item = first[static_cast<std::ptrdiff_t>(i - 1)];
            chosen.push_back(item);
            remaining -= static_cast<std::size_t>(static_cast<unsigned>(getWeight(item)));
        }
    }
    return std::copy(chosen.begin(), chosen.end(), first);
}

} // namespace GameCore::BOUNDEDKNAPSACK_ALGORITHM

namespace GameCore::AI {

// Linux XP2 RVA 0x2b624c0
void Religious::ChoosePantheon() {
    m_mustFoundPantheon.edit() = true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20ddec0
GameCore::ReligionTypes Religious::GetFavoredReligion() const {
    return m_favoredReligion.m_value;
}

// Linux XP2 RVA 0x2127fa0
FixedPointT<8> Religious::YieldBonus(GameCore::YieldTypes yield) const {
    const auto& boosts = m_yieldPriorityBoost.m_value;
    const auto index = static_cast<unsigned>(yield);
    return index < boosts.size() ? boosts[index] : FixedPointT<8>{};
}

// Linux XP2 RVA 0x2171d60
bool Religious::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2171d60: push   rbp
    0x2171d61: push   r15
    0x2171d63: push   r14
    0x2171d65: push   rbx
    0x2171d66: sub    rsp,0x18
    0x2171d6a: mov    r14,rsi
    0x2171d6d: mov    rbx,rdi
    0x2171d70: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2171d75: mov    rbp,QWORD PTR [rax]
    0x2171d78: lea    rdx,[rip+0xcbb7b1]        # 2e2d530 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1e0>
    0x2171d7f: lea    r8,[rip+0xcbb762]        # 2e2d4e8 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x198>
    0x2171d86: mov    esi,0x239efebd
    0x2171d8b: xor    ecx,ecx
    0x2171d8d: mov    rdi,rax
    0x2171d90: call   QWORD PTR [rbp+0x40]
    0x2171d93: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2171d98: mov    r15,rax
    0x2171d9b: mov    rax,QWORD PTR [r15]
    0x2171d9e: mov    rbp,QWORD PTR [rax+0x28]
    0x2171da2: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2171da7: mov    rcx,QWORD PTR [rax]
    0x2171daa: mov    esi,0x10b39140
    0x2171daf: mov    rdi,rax
    0x2171db2: call   QWORD PTR [rcx+0x20]
    0x2171db5: movzx  edx,al
    0x2171db8: mov    esi,0x239efebd
    0x2171dbd: mov    rdi,r15
    0x2171dc0: call   rbp
    0x2171dc2: mov    QWORD PTR [rbx+0xa0],r14
    0x2171dc9: mov    rdi,rbx
    0x2171dcc: call   1f326b0 <GameCore::AI::Religious::InitializeArchive()@plt>
    0x2171dd1: mov    rdi,rbx
    0x2171dd4: call   1e40df0 <GameCore::AI::Religious::InitializeSignals()@plt>
    0x2171dd9: mov    rdi,rbx
    0x2171ddc: call   1e73e80 <GameCore::AI::Religious::InitializeBeliefAnalyzers()@plt>
    0x2171de1: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2171de9: lea    rdi,[rbx+0xd8]
    0x2171df0: lea    rsi,[rsp+0xc]
    0x2171df5: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2171dfa: mov    BYTE PTR [rsp+0xb],0x0
    0x2171dff: lea    rdi,[rbx+0xf0]
    0x2171e06: lea    rsi,[rsp+0xb]
    0x2171e0b: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e10: mov    BYTE PTR [rsp+0xa],0x0
    0x2171e15: lea    rdi,[rbx+0x108]
    0x2171e1c: lea    rsi,[rsp+0xa]
    0x2171e21: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e26: mov    BYTE PTR [rsp+0x9],0x0
    0x2171e2b: lea    rdi,[rbx+0x120]
    0x2171e32: lea    rsi,[rsp+0x9]
    0x2171e37: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e3c: lea    rdi,[rbx+0x138]
    0x2171e43: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2171e48: mov    r14,rax
    0x2171e4b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2171e50: mov    rdi,rax
    0x2171e53: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2171e58: mov    ebp,eax
    0x2171e5a: lea    r15,[rsp+0x10]
    0x2171e5f: xor    esi,esi
    0x2171e61: mov    rdi,r15
    0x2171e64: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2171e69: mov    rdi,r14
    0x2171e6c: mov    esi,ebp
    0x2171e6e: mov    rdx,r15
    0x2171e71: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2171e76: mov    BYTE PTR [rsp+0x8],0x1
    0x2171e7b: lea    rdi,[rbx+0xa8]
    0x2171e82: lea    rsi,[rsp+0x8]
    0x2171e87: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e8c: mov    al,BYTE PTR [rbx+0xb8]
    0x2171e92: add    rsp,0x18
    0x2171e96: pop    rbx
    0x2171e97: pop    r14
    0x2171e99: pop    r15
    0x2171e9b: pop    rbp
    0x2171e9c: ret
    */
    m_player = player;
    InitializeArchive();
    InitializeSignals();
    InitializeBeliefAnalyzers();
    m_favoredReligion.edit() = ReligionTypes{-1};
    m_mustFoundPantheon.edit() = false;
    m_isReligionComplete.edit() = false;
    m_onlyConvertOwnCities.edit() = false;
    const auto count = Context::Globals::GetContext() && Context::Globals::GetDefinitions()
        ? Definitions::GetYieldDefinitions().GetCount() : 0u;
    // Partial host catalogs can omit the six stock yields, including faith (5).
    m_yieldPriorityBoost.edit().assign(std::max<unsigned>(count, 6u), FixedPoint{0});
    m_isInitialized.edit() = true;
    return m_isInitialized.m_value;
}

// Linux XP2 RVA 0x2171ea0
void Religious::InitializeBeliefAnalyzers() {
    const auto count = Context::Globals::GetContext() && Context::Globals::GetDefinitions()
        ? Definitions::GetBeliefDefinitions().GetCount() : 0u;
    auto& beliefs = m_beliefAnalyzers.edit();
    beliefs.resize(count);
    for (unsigned i = 0; i < count; ++i)
        beliefs[i].Initialize(static_cast<BeliefTypes>(i), m_player);
}

// Linux XP2 RVA 0x2172470
Religious::Religious() {
    /* XP2 assembly
    0x2172470: push   rbp
    0x2172471: push   r15
    0x2172473: push   r14
    0x2172475: push   r13
    0x2172477: push   r12
    0x2172479: push   rbx
    0x217247a: sub    rsp,0xb8
    0x2172481: mov    rbx,rdi
    0x2172484: call   1eb79b0 <GameCore::AI::IReligious::IReligious()@plt>
    0x2172489: mov    rax,QWORD PTR [rip+0x1995ca8]        # 3b08138 <vtable for GameCore::AI::Religious+0xe9220>
    0x2172490: add    rax,0x10
    0x2172494: mov    QWORD PTR [rbx],rax
    0x2172497: lea    rsi,[rip+0xcbaf9f]        # 2e2d43d <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0xed>
    0x217249e: lea    rdi,[rsp+0x10]
    0x21724a3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21724a8: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x21724ad: lea    r14,[rbx+0x8]
    0x21724b1: lea    rdx,[rsp+0x10]
    0x21724b6: mov    rdi,r14
    0x21724b9: mov    rsi,rbx
    0x21724bc: mov    rcx,rax
    0x21724bf: call   1e10470 <FAutoArchiveClassContainer<GameCore::AI::Religious>::FAutoArchiveClassContainer(GameCore::AI::Religious&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x21724c4: lea    rdi,[rsp+0x10]
    0x21724c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21724ce: mov    QWORD PTR [rbx+0xa0],0x0
    0x21724d9: lea    rsi,[rip+0xcbaf6b]        # 2e2d44b <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0xfb>
    0x21724e0: lea    rdi,[rsp+0x10]
    0x21724e5: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21724ea: lea    r15,[rbx+0xa8]
    0x21724f1: mov    BYTE PTR [rsp+0xc],0x0
    0x21724f6: lea    rsi,[rsp+0x10]
    0x21724fb: lea    rcx,[rsp+0xc]
    0x2172500: xor    r8d,r8d
    0x2172503: mov    rdi,r15
    0x2172506: mov    rdx,r14
    0x2172509: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x217250e: lea    rdi,[rsp+0x10]
    0x2172513: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172518: lea    rsi,[rip+0xc8a39d]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x217251f: lea    rdi,[rsp+0x10]
    0x2172524: mov    QWORD PTR [rsp+0xb0],r15
    0x217252c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172531: lea    rbp,[rbx+0xc0]
    0x2172538: mov    DWORD PTR [rsp+0xc],0x2
    0x2172540: lea    rsi,[rsp+0x10]
    0x2172545: lea    rcx,[rsp+0xc]
    0x217254a: xor    r8d,r8d
    0x217254d: mov    rdi,rbp
    0x2172550: mov    rdx,r14
    0x2172553: call   1f60dc0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2172558: lea    rdi,[rsp+0x10]
    0x217255d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172562: lea    rsi,[rip+0xcbaef2]        # 2e2d45b <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x10b>
    0x2172569: lea    rdi,[rsp+0x10]
    0x217256e: mov    QWORD PTR [rsp+0xa8],rbp
    0x2172576: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x217257b: lea    r12,[rbx+0xd8]
    0x2172582: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x217258a: lea    rsi,[rsp+0x10]
    0x217258f: lea    rcx,[rsp+0xc]
    0x2172594: xor    r8d,r8d
    0x2172597: mov    rdi,r12
    0x217259a: mov    rdx,r14
    0x217259d: call   1f07f50 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::ReligionTypes&&, bool)@plt>
    0x21725a2: lea    rdi,[rsp+0x10]
    0x21725a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21725ac: lea    rsi,[rip+0xcbaeba]        # 2e2d46d <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x11d>
    0x21725b3: lea    rdi,[rsp+0x10]
    0x21725b8: mov    QWORD PTR [rsp+0xa0],r12
    0x21725c0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21725c5: lea    r13,[rbx+0xf0]
    0x21725cc: mov    BYTE PTR [rsp+0xc],0x0
    0x21725d1: lea    rsi,[rsp+0x10]
    0x21725d6: lea    rcx,[rsp+0xc]
    0x21725db: xor    r8d,r8d
    0x21725de: mov    rdi,r13
    0x21725e1: mov    rdx,r14
    0x21725e4: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x21725e9: lea    rdi,[rsp+0x10]
    0x21725ee: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21725f3: lea    rsi,[rip+0xcbae87]        # 2e2d481 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x131>
    0x21725fa: lea    rdi,[rsp+0x10]
    0x21725ff: mov    QWORD PTR [rsp+0x98],r13
    0x2172607: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x217260c: lea    r15,[rbx+0x108]
    0x2172613: mov    BYTE PTR [rsp+0xc],0x0
    0x2172618: lea    rsi,[rsp+0x10]
    0x217261d: lea    rcx,[rsp+0xc]
    0x2172622: xor    r8d,r8d
    0x2172625: mov    rdi,r15
    0x2172628: mov    rdx,r14
    0x217262b: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2172630: lea    rdi,[rsp+0x10]
    0x2172635: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x217263a: lea    rsi,[rip+0xcbae55]        # 2e2d496 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x146>
    0x2172641: lea    rdi,[rsp+0x10]
    0x2172646: mov    QWORD PTR [rsp+0x90],r15
    0x217264e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172653: lea    rdi,[rbx+0x120]
    0x217265a: mov    BYTE PTR [rsp+0xc],0x0
    0x217265f: lea    rsi,[rsp+0x10]
    0x2172664: lea    rcx,[rsp+0xc]
    0x2172669: xor    r8d,r8d
    0x217266c: mov    QWORD PTR [rsp+0x88],rdi
    0x2172674: mov    rdx,r14
    0x2172677: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x217267c: lea    rdi,[rsp+0x10]
    0x2172681: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172686: lea    rsi,[rip+0xc96762]        # 2e08def <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x15f>
    0x217268d: lea    rdi,[rsp+0x10]
    0x2172692: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172697: lea    rdi,[rbx+0x138]
    0x217269e: lea    rsi,[rsp+0x10]
    0x21726a3: mov    QWORD PTR [rsp+0x80],rdi
    0x21726ab: mov    rdx,r14
    0x21726ae: call   1f8c080 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21726b3: lea    rdi,[rsp+0x10]
    0x21726b8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21726bd: lea    rsi,[rip+0xcbade9]        # 2e2d4ad <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x15d>
    0x21726c4: lea    rdi,[rsp+0x10]
    0x21726c9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21726ce: lea    rdi,[rbx+0x160]
    0x21726d5: lea    rsi,[rsp+0x10]
    0x21726da: mov    QWORD PTR [rsp+0x78],rdi
    0x21726df: mov    rdx,r14
    0x21726e2: call   1f718e0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21726e7: lea    rdi,[rsp+0x10]
    0x21726ec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21726f1: lea    rsi,[rip+0xc8a1b1]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x21726f8: lea    rdi,[rsp+0x10]
    0x21726fd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172702: lea    rdi,[rbx+0x188]
    0x2172709: lea    rsi,[rsp+0x10]
    0x217270e: mov    QWORD PTR [rsp+0x70],rdi
    0x2172713: mov    rdx,r14
    0x2172716: call   1ec5df0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x217271b: lea    rdi,[rsp+0x10]
    0x2172720: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172725: lea    rsi,[rip+0xcbad93]        # 2e2d4bf <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x16f>
    0x217272c: lea    rdi,[rsp+0x10]
    0x2172731: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172736: lea    rdi,[rbx+0x1b0]
    0x217273d: lea    rsi,[rsp+0x10]
    0x2172742: mov    QWORD PTR [rsp+0x68],rdi
    0x2172747: mov    rdx,r14
    0x217274a: call   1ed96e0 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x217274f: lea    rdi,[rsp+0x10]
    0x2172754: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172759: lea    rsi,[rip+0xcbad77]        # 2e2d4d7 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x187>
    0x2172760: lea    rdi,[rsp+0x10]
    0x2172765: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x217276a: lea    rdi,[rbx+0x1d0]
    0x2172771: lea    rsi,[rsp+0x10]
    0x2172776: mov    QWORD PTR [rsp+0x60],rdi
    0x217277b: mov    rdx,r14
    0x217277e: call   1e02d20 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2172783: lea    rdi,[rsp+0x10]
    0x2172788: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x217278d: lea    rdi,[rbx+0x1f8]
    0x2172794: mov    QWORD PTR [rsp+0x58],rdi
    0x2172799: call   1f97630 <GameCore::AI::BeliefAnalysisJob::BeliefAnalysisJob()@plt>
    0x217279e: lea    rdi,[rbx+0x230]
    0x21727a5: mov    QWORD PTR [rsp+0x50],rdi
    0x21727aa: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727af: lea    rdi,[rbx+0x240]
    0x21727b6: mov    QWORD PTR [rsp+0x48],rdi
    0x21727bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727c0: lea    rdi,[rbx+0x250]
    0x21727c7: mov    QWORD PTR [rsp+0x40],rdi
    0x21727cc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727d1: lea    rdi,[rbx+0x260]
    0x21727d8: mov    QWORD PTR [rsp+0x38],rdi
    0x21727dd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727e2: lea    rbp,[rbx+0x270]
    0x21727e9: mov    rdi,rbp
    0x21727ec: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727f1: mov    QWORD PTR [rsp+0x30],rbp
    0x21727f6: lea    r12,[rbx+0x280]
    0x21727fd: mov    rdi,r12
    0x2172800: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172805: lea    r13,[rbx+0x290]
    0x217280c: mov    rdi,r13
    0x217280f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172814: lea    rbp,[rbx+0x2a0]
    0x217281b: mov    rdi,rbp
    0x217281e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172823: lea    r15,[rbx+0x2b0]
    0x217282a: mov    rdi,r15
    0x217282d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172832: mov    BYTE PTR [rbx+0x2c0],0x0
    0x2172839: mov    esi,0x1
    0x217283e: mov    rdi,r14
    0x2172841: call   1f61e10 <FAutoArchive::SetDebugFullPayloadDeltaUnion(bool)@plt>
    0x2172846: add    rsp,0xb8
    0x217284d: pop    rbx
    0x217284e: pop    r12
    0x2172850: pop    r13
    0x2172852: pop    r14
    0x2172854: pop    r15
    0x2172856: pop    rbp
    0x2172857: ret
    0x2172858: mov    QWORD PTR [rsp],rax
    0x217285c: mov    rdi,r15
    0x217285f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172864: jmp    217286a
    0x2172866: mov    QWORD PTR [rsp],rax
    0x217286a: mov    rdi,rbp
    0x217286d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172872: jmp    2172878
    0x2172874: mov    QWORD PTR [rsp],rax
    0x2172878: mov    rdi,r13
    0x217287b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172880: jmp    2172886
    0x2172882: mov    QWORD PTR [rsp],rax
    0x2172886: mov    rdi,r12
    0x2172889: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217288e: jmp    2172894
    0x2172890: mov    QWORD PTR [rsp],rax
    0x2172894: mov    rdi,QWORD PTR [rsp+0x30]
    0x2172899: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217289e: mov    rdi,QWORD PTR [rsp+0x38]
    0x21728a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728a8: mov    rdi,QWORD PTR [rsp+0x40]
    0x21728ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728b2: mov    rdi,QWORD PTR [rsp+0x48]
    0x21728b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728bc: mov    rdi,QWORD PTR [rsp+0x50]
    0x21728c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728c6: mov    rdi,QWORD PTR [rsp+0x58]
    0x21728cb: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21728d0: mov    rdi,QWORD PTR [rsp+0x60]
    0x21728d5: call   1e49e00 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728da: mov    rdi,QWORD PTR [rsp+0x68]
    0x21728df: call   1e1b360 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728e4: mov    rdi,QWORD PTR [rsp+0x70]
    0x21728e9: call   1ee37a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728ee: mov    rdi,QWORD PTR [rsp+0x78]
    0x21728f3: call   1eb4b00 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728f8: mov    rdi,QWORD PTR [rsp+0x80]
    0x2172900: call   1ef41d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172905: mov    rdi,QWORD PTR [rsp+0x88]
    0x217290d: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172912: mov    rdi,QWORD PTR [rsp+0x90]
    0x217291a: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x217291f: mov    rdi,QWORD PTR [rsp+0x98]
    0x2172927: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x217292c: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2172934: call   1f44e80 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172939: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2172941: call   1eceb90 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172946: mov    rdi,QWORD PTR [rsp+0xb0]
    0x217294e: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172953: mov    rdi,r14
    0x2172956: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x217295b: mov    rdi,rbx
    0x217295e: call   1e50f50 <GameCore::AI::IReligious::~IReligious()@plt>
    0x2172963: mov    rdi,QWORD PTR [rsp]
    0x2172967: call   1f76d40 <_Unwind_Resume@plt>
    0x217296c: mov    QWORD PTR [rsp],rax
    0x2172970: jmp    217289e
    0x2172975: mov    QWORD PTR [rsp],rax
    0x2172979: jmp    21728a8
    0x217297e: mov    QWORD PTR [rsp],rax
    0x2172982: jmp    21728b2
    0x2172987: mov    QWORD PTR [rsp],rax
    0x217298b: jmp    21728bc
    0x2172990: mov    QWORD PTR [rsp],rax
    0x2172994: jmp    21728c6
    0x2172999: mov    QWORD PTR [rsp],rax
    0x217299d: jmp    21728d0
    0x21729a2: mov    QWORD PTR [rsp],rax
    0x21729a6: lea    rdi,[rsp+0x10]
    0x21729ab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21729b0: jmp    21728da
    0x21729b5: mov    QWORD PTR [rsp],rax
    0x21729b9: jmp    21728da
    0x21729be: mov    QWORD PTR [rsp],rax
    0x21729c2: lea    rdi,[rsp+0x10]
    0x21729c7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21729cc: jmp    21728e4
    0x21729d1: mov    QWORD PTR [rsp],rax
    0x21729d5: jmp    21728e4
    0x21729da: mov    QWORD PTR [rsp],rax
    0x21729de: lea    rdi,[rsp+0x10]
    0x21729e3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21729e8: jmp    21728ee
    0x21729ed: mov    QWORD PTR [rsp],rax
    0x21729f1: jmp    21728ee
    0x21729f6: mov    QWORD PTR [rsp],rax
    0x21729fa: lea    rdi,[rsp+0x10]
    0x21729ff: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a04: jmp    21728f8
    0x2172a09: mov    QWORD PTR [rsp],rax
    0x2172a0d: jmp    21728f8
    0x2172a12: mov    QWORD PTR [rsp],rax
    0x2172a16: lea    rdi,[rsp+0x10]
    0x2172a1b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a20: jmp    2172905
    0x2172a25: mov    QWORD PTR [rsp],rax
    0x2172a29: jmp    2172905
    0x2172a2e: mov    QWORD PTR [rsp],rax
    0x2172a32: lea    rdi,[rsp+0x10]
    0x2172a37: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a3c: jmp    2172912
    0x2172a41: mov    QWORD PTR [rsp],rax
    0x2172a45: jmp    2172912
    0x2172a4a: mov    QWORD PTR [rsp],rax
    0x2172a4e: lea    rdi,[rsp+0x10]
    0x2172a53: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a58: jmp    217291f
    0x2172a5d: mov    QWORD PTR [rsp],rax
    0x2172a61: jmp    217291f
    0x2172a66: mov    QWORD PTR [rsp],rax
    0x2172a6a: lea    rdi,[rsp+0x10]
    0x2172a6f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a74: jmp    217292c
    0x2172a79: mov    QWORD PTR [rsp],rax
    0x2172a7d: jmp    217292c
    0x2172a82: mov    QWORD PTR [rsp],rax
    0x2172a86: lea    rdi,[rsp+0x10]
    0x2172a8b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a90: jmp    2172939
    0x2172a95: mov    QWORD PTR [rsp],rax
    0x2172a99: jmp    2172939
    0x2172a9e: mov    QWORD PTR [rsp],rax
    0x2172aa2: lea    rdi,[rsp+0x10]
    0x2172aa7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172aac: jmp    2172946
    0x2172ab1: mov    QWORD PTR [rsp],rax
    0x2172ab5: jmp    2172946
    0x2172aba: mov    QWORD PTR [rsp],rax
    0x2172abe: lea    rdi,[rsp+0x10]
    0x2172ac3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172ac8: jmp    2172953
    0x2172acd: mov    QWORD PTR [rsp],rax
    0x2172ad1: jmp    2172953
    0x2172ad6: mov    QWORD PTR [rsp],rax
    0x2172ada: jmp    217295b
    0x2172adf: mov    QWORD PTR [rsp],rax
    0x2172ae3: lea    rdi,[rsp+0x10]
    0x2172ae8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172aed: jmp    217295b
    */
}

// Linux XP2 RVA 0x2172c20
// Linux XP2 RVA 0x2172b00
Religious::~Religious() {
    /* XP2 assembly
    0x2172b00: push   rbx
    0x2172b01: mov    rbx,rdi
    0x2172b04: mov    rax,QWORD PTR [rip+0x199562d]        # 3b08138 <vtable for GameCore::AI::Religious+0xe9220>
    0x2172b0b: add    rax,0x10
    0x2172b0f: mov    QWORD PTR [rbx],rax
    0x2172b12: lea    rdi,[rbx+0x2b0]
    0x2172b19: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b1e: lea    rdi,[rbx+0x2a0]
    0x2172b25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b2a: lea    rdi,[rbx+0x290]
    0x2172b31: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b36: lea    rdi,[rbx+0x280]
    0x2172b3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b42: lea    rdi,[rbx+0x270]
    0x2172b49: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b4e: lea    rdi,[rbx+0x260]
    0x2172b55: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b5a: lea    rdi,[rbx+0x250]
    0x2172b61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b66: lea    rdi,[rbx+0x240]
    0x2172b6d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b72: lea    rdi,[rbx+0x230]
    0x2172b79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b7e: lea    rdi,[rbx+0x1f8]
    0x2172b85: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2172b8a: lea    rdi,[rbx+0x1d0]
    0x2172b91: call   1e49e00 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172b96: lea    rdi,[rbx+0x1b0]
    0x2172b9d: call   1e1b360 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172ba2: lea    rdi,[rbx+0x188]
    0x2172ba9: call   1ee37a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bae: lea    rdi,[rbx+0x160]
    0x2172bb5: call   1eb4b00 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bba: lea    rdi,[rbx+0x138]
    0x2172bc1: call   1ef41d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bc6: lea    rdi,[rbx+0x120]
    0x2172bcd: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bd2: lea    rdi,[rbx+0x108]
    0x2172bd9: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bde: lea    rdi,[rbx+0xf0]
    0x2172be5: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bea: lea    rdi,[rbx+0xd8]
    0x2172bf1: call   1f44e80 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bf6: lea    rdi,[rbx+0xc0]
    0x2172bfd: call   1eceb90 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172c02: lea    rdi,[rbx+0xa8]
    0x2172c09: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172c0e: lea    rdi,[rbx+0x8]
    0x2172c12: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2172c17: mov    rdi,rbx
    0x2172c1a: pop    rbx
    0x2172c1b: jmp    1e50f50 <GameCore::AI::IReligious::~IReligious()@plt>
    */
}

// Linux XP2 RVA 0x2172c40
void Religious::InitializeArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{GameCore::PlayerTypes(m_player->GetID()), 0, Player::ComponentID::AI_RELIGION}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2172cb0
void Religious::InitializeSignals() {
    /* XP2 assembly
    0x2172cb0: push   r15
    0x2172cb2: push   r14
    0x2172cb4: push   rbx
    0x2172cb5: sub    rsp,0x1c0
    0x2172cbc: mov    rbx,rdi
    0x2172cbf: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172cc6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172ccb: lea    r14,[rax+0x1e0]
    0x2172cd2: lea    r15,[rsp+0x190]
    0x2172cda: mov    rdi,r15
    0x2172cdd: mov    rsi,rbx
    0x2172ce0: call   2173970 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Religious::InitializeSignals()::$_0, void>(GameCore::AI::Religious::InitializeSignals()::$_0)>
    0x2172ce5: mov    rdi,rsp
    0x2172ce8: mov    rsi,r14
    0x2172ceb: mov    rdx,r15
    0x2172cee: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2172cf3: lea    rdi,[rbx+0x230]
    0x2172cfa: mov    rsi,rsp
    0x2172cfd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172d02: mov    rdi,rsp
    0x2172d05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172d0a: lea    rdi,[rsp+0x190]
    0x2172d12: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2172d17: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172d1e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172d23: lea    r14,[rax+0x1f8]
    0x2172d2a: mov    rdx,QWORD PTR [rip+0x19a238f]        # 3b150c0 <GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19a1730>
    0x2172d31: lea    r15,[rsp+0x160]
    0x2172d39: xor    ecx,ecx
    0x2172d3b: mov    rdi,r15
    0x2172d3e: mov    rsi,rbx
    0x2172d41: call   1eb7e90 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2172d46: mov    rdi,rsp
    0x2172d49: mov    rsi,r14
    0x2172d4c: mov    rdx,r15
    0x2172d4f: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2172d54: lea    rdi,[rbx+0x240]
    0x2172d5b: mov    rsi,rsp
    0x2172d5e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172d63: mov    rdi,rsp
    0x2172d66: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172d6b: lea    rdi,[rsp+0x160]
    0x2172d73: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2172d78: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172d7f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172d84: lea    r14,[rax+0x210]
    0x2172d8b: mov    rdx,QWORD PTR [rip+0x19965ce]        # 3b09360 <GameCore::AI::Religious::DoTurn(GameCore::AI::Control::ControlPriority)+0x1995480>
    0x2172d92: lea    r15,[rsp+0x130]
    0x2172d9a: xor    ecx,ecx
    0x2172d9c: mov    rdi,r15
    0x2172d9f: mov    rsi,rbx
    0x2172da2: call   1e9f1e0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2172da7: mov    rdi,rsp
    0x2172daa: mov    rsi,r14
    0x2172dad: mov    rdx,r15
    0x2172db0: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2172db5: lea    rdi,[rbx+0x250]
    0x2172dbc: mov    rsi,rsp
    0x2172dbf: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172dc4: mov    rdi,rsp
    0x2172dc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172dcc: lea    rdi,[rsp+0x130]
    0x2172dd4: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2172dd9: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172de0: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172de5: lea    r14,[rax+0x30]
    0x2172de9: mov    rdx,QWORD PTR [rip+0x19a0ee0]        # 3b13cd0 <GameCore::AI::Religious::OnReligionCreated()+0x199f660>
    0x2172df0: lea    r15,[rsp+0x100]
    0x2172df8: xor    ecx,ecx
    0x2172dfa: mov    rdi,r15
    0x2172dfd: mov    rsi,rbx
    0x2172e00: call   1f3bff0 <std::__1::function<void ()> GameCore::Message::Slot<GameCore::AI::Religious, void>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)())@plt>
    0x2172e05: mov    rdi,rsp
    0x2172e08: mov    rsi,r14
    0x2172e0b: mov    rdx,r15
    0x2172e0e: call   1e95040 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void ()>)@plt>
    0x2172e13: lea    rdi,[rbx+0x270]
    0x2172e1a: mov    rsi,rsp
    0x2172e1d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172e22: mov    rdi,rsp
    0x2172e25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172e2a: lea    rdi,[rsp+0x100]
    0x2172e32: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2172e37: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172e3e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172e43: lea    r14,[rax+0x48]
    0x2172e47: mov    rdx,QWORD PTR [rip+0x19a9432]        # 3b1c280 <GameCore::AI::Religious::OnReligiousBeliefAdded()+0x19a7880>
    0x2172e4e: lea    r15,[rsp+0xd0]
    0x2172e56: xor    ecx,ecx
    0x2172e58: mov    rdi,r15
    0x2172e5b: mov    rsi,rbx
    0x2172e5e: call   1f3bff0 <std::__1::function<void ()> GameCore::Message::Slot<GameCore::AI::Religious, void>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)())@plt>
    0x2172e63: mov    rdi,rsp
    0x2172e66: mov    rsi,r14
    0x2172e69: mov    rdx,r15
    0x2172e6c: call   1e95040 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void ()>)@plt>
    0x2172e71: lea    rdi,[rbx+0x280]
    0x2172e78: mov    rsi,rsp
    0x2172e7b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172e80: mov    rdi,rsp
    0x2172e83: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172e88: lea    rdi,[rsp+0xd0]
    0x2172e90: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2172e95: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172e9c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172ea1: lea    r14,[rax+0x270]
    0x2172ea8: mov    rdx,QWORD PTR [rip+0x19986c9]        # 3b0b578 <GameCore::AI::Religious::ReceiveContract(GameCore::AI::Control::Handle&)+0x19969c8>
    0x2172eaf: lea    r15,[rsp+0xa0]
    0x2172eb7: xor    ecx,ecx
    0x2172eb9: mov    rdi,r15
    0x2172ebc: mov    rsi,rbx
    0x2172ebf: call   1e4df00 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::Handle&))@plt>
    0x2172ec4: mov    rdi,rsp
    0x2172ec7: mov    rsi,r14
    0x2172eca: mov    rdx,r15
    0x2172ecd: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x2172ed2: lea    rdi,[rbx+0x2a0]
    0x2172ed9: mov    rsi,rsp
    0x2172edc: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172ee1: mov    rdi,rsp
    0x2172ee4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172ee9: lea    rdi,[rsp+0xa0]
    0x2172ef1: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2172ef6: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172efd: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172f02: lea    r14,[rax+0x168]
    0x2172f09: mov    rdx,QWORD PTR [rip+0x199a7e8]        # 3b0d6f8 <GameCore::AI::Religious::ClaimedHeroes(GameCore::UnitTypes)+0x1998ac8>
    0x2172f10: lea    r15,[rsp+0x70]
    0x2172f15: xor    ecx,ecx
    0x2172f17: mov    rdi,r15
    0x2172f1a: mov    rsi,rbx
    0x2172f1d: call   1ea29a0 <std::__1::function<bool (GameCore::UnitTypes)> GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::UnitTypes>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::UnitTypes))@plt>
    0x2172f22: mov    rdi,rsp
    0x2172f25: mov    rsi,r14
    0x2172f28: mov    rdx,r15
    0x2172f2b: call   1f6c970 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::UnitTypes)>)@plt>
    0x2172f30: lea    rdi,[rbx+0x2b0]
    0x2172f37: mov    rsi,rsp
    0x2172f3a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172f3f: mov    rdi,rsp
    0x2172f42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172f47: lea    rdi,[rsp+0x70]
    0x2172f4c: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x2172f51: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2172f56: mov    rdi,rax
    0x2172f59: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2172f5e: lea    r14,[rax+0x1758]
    0x2172f65: mov    rdx,QWORD PTR [rip+0x1995f0c]        # 3b08e78 <GameCore::AI::Religious::OnReligionFounded(GameCore::PlayerTypes, GameCore::ReligionTypes)+0x19941f8>
    0x2172f6c: lea    r15,[rsp+0x40]
    0x2172f71: xor    ecx,ecx
    0x2172f73: mov    rdi,r15
    0x2172f76: mov    rsi,rbx
    0x2172f79: call   1e7dbe0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))@plt>
    0x2172f7e: mov    rdi,rsp
    0x2172f81: mov    rsi,r14
    0x2172f84: mov    rdx,r15
    0x2172f87: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x2172f8c: lea    rdi,[rbx+0x290]
    0x2172f93: mov    rsi,rsp
    0x2172f96: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172f9b: mov    rdi,rsp
    0x2172f9e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172fa3: lea    rdi,[rsp+0x40]
    0x2172fa8: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2172fad: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172fb4: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2172fb9: test   al,al
    0x2172fbb: je     2173018
    0x2172fbd: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172fc4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172fc9: lea    r14,[rax+0x258]
    0x2172fd0: mov    rdx,QWORD PTR [rip+0x19a6b31]        # 3b19b08 <GameCore::AI::Religious::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x19a4e48>
    0x2172fd7: lea    r15,[rsp+0x10]
    0x2172fdc: xor    ecx,ecx
    0x2172fde: mov    rdi,r15
    0x2172fe1: mov    rsi,rbx
    0x2172fe4: call   1f46f20 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x2172fe9: mov    rdi,rsp
    0x2172fec: mov    rsi,r14
    0x2172fef: mov    rdx,r15
    0x2172ff2: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2172ff7: lea    rdi,[rbx+0x260]
    0x2172ffe: mov    rsi,rsp
    0x2173001: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2173006: mov    rdi,rsp
    0x2173009: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217300e: lea    rdi,[rsp+0x10]
    0x2173013: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2173018: lea    r14,[rbx+0x1f8]
    0x217301f: add    rbx,0x160
    0x2173026: mov    rdi,rbx
    0x2173029: call   1e15cd0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217302e: mov    rdi,r14
    0x2173031: mov    rsi,rax
    0x2173034: call   1f52c30 <GameCore::AI::BeliefAnalysisJob::Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2173039: add    rsp,0x1c0
    0x2173040: pop    rbx
    0x2173041: pop    r14
    0x2173043: pop    r15
    0x2173045: ret
    0x2173046: mov    rbx,rax
    0x2173049: mov    rdi,rsp
    0x217304c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173051: jmp    2173056
    0x2173053: mov    rbx,rax
    0x2173056: lea    rdi,[rsp+0x10]
    0x217305b: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2173060: mov    rdi,rbx
    0x2173063: call   1f76d40 <_Unwind_Resume@plt>
    0x2173068: mov    rbx,rax
    0x217306b: mov    rdi,rsp
    0x217306e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173073: jmp    2173078
    0x2173075: mov    rbx,rax
    0x2173078: lea    rdi,[rsp+0x40]
    0x217307d: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2173082: mov    rdi,rbx
    0x2173085: call   1f76d40 <_Unwind_Resume@plt>
    0x217308a: mov    rbx,rax
    0x217308d: mov    rdi,rsp
    0x2173090: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173095: jmp    217309a
    0x2173097: mov    rbx,rax
    0x217309a: lea    rdi,[rsp+0x70]
    0x217309f: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x21730a4: mov    rdi,rbx
    0x21730a7: call   1f76d40 <_Unwind_Resume@plt>
    0x21730ac: mov    rbx,rax
    0x21730af: mov    rdi,rsp
    0x21730b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21730b7: jmp    21730bc
    0x21730b9: mov    rbx,rax
    0x21730bc: lea    rdi,[rsp+0xa0]
    0x21730c4: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x21730c9: mov    rdi,rbx
    0x21730cc: call   1f76d40 <_Unwind_Resume@plt>
    0x21730d1: mov    rbx,rax
    0x21730d4: mov    rdi,rsp
    0x21730d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21730dc: jmp    21730e1
    0x21730de: mov    rbx,rax
    0x21730e1: lea    rdi,[rsp+0xd0]
    0x21730e9: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x21730ee: mov    rdi,rbx
    0x21730f1: call   1f76d40 <_Unwind_Resume@plt>
    0x21730f6: mov    rbx,rax
    0x21730f9: mov    rdi,rsp
    0x21730fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173101: jmp    2173106
    0x2173103: mov    rbx,rax
    0x2173106: lea    rdi,[rsp+0x100]
    0x217310e: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2173113: mov    rdi,rbx
    0x2173116: call   1f76d40 <_Unwind_Resume@plt>
    0x217311b: mov    rbx,rax
    0x217311e: mov    rdi,rsp
    0x2173121: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173126: jmp    217312b
    0x2173128: mov    rbx,rax
    0x217312b: lea    rdi,[rsp+0x130]
    0x2173133: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2173138: mov    rdi,rbx
    0x217313b: call   1f76d40 <_Unwind_Resume@plt>
    0x2173140: mov    rbx,rax
    0x2173143: mov    rdi,rsp
    0x2173146: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217314b: jmp    2173150
    0x217314d: mov    rbx,rax
    0x2173150: lea    rdi,[rsp+0x160]
    0x2173158: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x217315d: mov    rdi,rbx
    0x2173160: call   1f76d40 <_Unwind_Resume@plt>
    0x2173165: mov    rbx,rax
    0x2173168: mov    rdi,rsp
    0x217316b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173170: jmp    2173175
    0x2173172: mov    rbx,rax
    0x2173175: lea    rdi,[rsp+0x190]
    0x217317d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2173182: mov    rdi,rbx
    0x2173185: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!m_player->game || !m_player->ai_control) return;
    const auto& slot = m_player->game->GetConfiguration(m_player->GetID());
    if (!slot.IsMinor() && slot.level != Simulation::Initialization::barbarian &&
        !m_player->IsFreeCities(m_player->game->config)) return;
    if (!m_player->player_signals) m_player->player_signals = std::make_unique<Player::Signals>();
    // The manager owns this receiver. Control caches its activation and poll
    // separately at 0x201df4a and 0x201e21e.
    turns_ = std::make_unique<Simulation::UnitAiTurns<Religious>>(*m_player, *this, nullptr);
    m_turnActivatedSignal = turns_->activate();
    m_doTurnSignal = turns_->update();
}

// Linux XP2 RVA 0x2173190
void Religious::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x21731e0
void Religious::Uninitialize() {
    /* XP2 assembly
    0x21731e0: push   r14
    0x21731e2: push   rbx
    0x21731e3: push   rax
    0x21731e4: mov    rbx,rdi
    0x21731e7: lea    rdi,[rbx+0x160]
    0x21731ee: call   1e15cd0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x21731f3: mov    rdi,rax
    0x21731f6: call   1e7d120 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21731fb: lea    rdi,[rbx+0x188]
    0x2173202: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173207: mov    rdi,rax
    0x217320a: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x217320f: lea    rdi,[rbx+0x1b0]
    0x2173216: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x217321b: mov    rdi,rax
    0x217321e: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2173223: lea    rdi,[rbx+0x138]
    0x217322a: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217322f: mov    rdi,rax
    0x2173232: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2173237: lea    r14,[rbx+0xa8]
    0x217323e: cmp    BYTE PTR [rbx+0xb8],0x0
    0x2173245: je     2173346
    0x217324b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2173252: test   rdi,rdi
    0x2173255: je     2173346
    0x217325b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2173260: lea    rdi,[rax+0x1e0]
    0x2173267: lea    rsi,[rbx+0x230]
    0x217326e: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173273: mov    rdi,QWORD PTR [rbx+0xa0]
    0x217327a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x217327f: lea    rdi,[rax+0x258]
    0x2173286: lea    rsi,[rbx+0x260]
    0x217328d: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173292: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2173299: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x217329e: lea    rdi,[rax+0x1f8]
    0x21732a5: lea    rsi,[rbx+0x240]
    0x21732ac: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21732b1: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21732b8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21732bd: lea    rdi,[rax+0x210]
    0x21732c4: lea    rsi,[rbx+0x250]
    0x21732cb: call   1f26440 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21732d0: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21732d7: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21732dc: lea    rdi,[rax+0x270]
    0x21732e3: lea    rsi,[rbx+0x2a0]
    0x21732ea: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21732ef: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21732f6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21732fb: lea    rdi,[rax+0x30]
    0x21732ff: lea    rsi,[rbx+0x270]
    0x2173306: call   1f1f240 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x217330b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2173312: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2173317: lea    rdi,[rax+0x48]
    0x217331b: lea    rsi,[rbx+0x280]
    0x2173322: call   1f1f240 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173327: mov    rdi,QWORD PTR [rbx+0xa0]
    0x217332e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2173333: lea    rdi,[rax+0x168]
    0x217333a: lea    rsi,[rbx+0x2b0]
    0x2173341: call   1e8e080 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173346: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x217334b: mov    rdi,rax
    0x217334e: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2173353: lea    rdi,[rax+0x1758]
    0x217335a: lea    rsi,[rbx+0x290]
    0x2173361: call   1e67750 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173366: lea    rdi,[rbx+0x1d0]
    0x217336d: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173372: mov    rdi,rax
    0x2173375: call   1ec2090 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x217337a: mov    QWORD PTR [rbx+0xa0],0x0
    0x2173385: mov    BYTE PTR [rsp+0x7],0x0
    0x217338a: lea    rsi,[rsp+0x7]
    0x217338f: mov    rdi,r14
    0x2173392: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2173397: add    rsp,0x8
    0x217339b: pop    rbx
    0x217339c: pop    r14
    0x217339e: ret
    */
    m_beliefAnalyzers.edit().clear();
    m_managedContracts.edit().clear();
    m_religiousUnitContract.edit().Release();
    m_yieldPriorityBoost.edit().clear();
    m_turnActivatedSignal.Unsubscribe();
    m_doTurnSignal.Unsubscribe();
    turns_.reset();
    m_conversionInfo.edit().clear();
    m_player = nullptr;
    m_isInitialized.edit() = false;
}

// Linux XP2 RVA 0x21733a0
GameCore::BeliefTypes Religious::ChoosePantheonBelief() const {
    FixedPoint bestScore{0};
    BeliefTypes bestBelief{-1};
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return bestBelief;
    const auto& beliefs = Definitions::GetBeliefDefinitions();
    for (const auto& analysis : m_beliefAnalyzers.m_value) {
        const auto* def = beliefs.At(static_cast<unsigned>(analysis.GetBelief()));
        if (!def) continue;
        const auto* beliefClass = def->GetBeliefClassTypeReference();
        if (!beliefClass || beliefClass->GetCollectionIndex() != 0) continue;
        if (analysis.IsTaken()) continue;
        if (bestBelief == BeliefTypes{-1} || analysis.GetBonus() > bestScore) {
            bestBelief = analysis.GetBelief();
            bestScore = analysis.GetBonus();
        }
    }
    return bestBelief;
}

// Linux XP2 RVA 0x21734a0
bool Religious::TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes /*eMilitaryFormation*/) {
    if (!m_player) return false;
    auto* cities = m_player->EditCities();
    if (!cities) return false;
    const bool hasDefs = Context::Globals::GetContext() && Context::Globals::GetDefinitions();
    const auto* unitDef = hasDefs ? Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unit)) : nullptr;
    for (auto it = cities->Begin(); it != cities->End(); ++it) {
        auto& target = it->second;
        if (city && &target != city) continue;
        if (target.HasCityBuildAI() && target.GetCityBuildAI().IsUnderThreat()) {
            if (!unitDef || unitDef->GetCombat() == 0) continue;
        }
        if (unitDef && unitDef->GetReligiousStrength() != 0) {
            if (!target.GetGold().IsUnitFaithPurchaseEnabled(unit)) {
                if (m_favoredReligion.m_value == ReligionTypes{-1} ||
                    target.GetReligion().GetMajorityReligion() != static_cast<int>(m_favoredReligion.m_value)) {
                    continue;
                }
            }
        }
        if (!target.HasCityBuildAI()) continue;
        const auto* purchase = target.GetCityBuildAI().purchase;
        auto commands = makeFaithCommandManager(m_player, purchase);
        if (!commands) continue;
        const int plot = purchase->center >= 0
            ? purchase->center
            : (m_player->game && m_player->game->map ? m_player->game->map->GetPlotIndex(target.GetLocation()) : -1);
        Simulation::PurchaseRequest request;
        if (commands->MakeUnit(static_cast<int>(unit), 0, plot, Simulation::PurchaseYield::faith, request) &&
            commands->CanStart(request)) {
            commands->Start(request);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2173700
bool Religious::TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    if (!m_player) return false;
    auto* cities = m_player->EditCities();
    if (!cities) return false;
    for (auto it = cities->Begin(); it != cities->End(); ++it) {
        auto& target = it->second;
        if (city && &target != city) continue;
        if (target.GetReligion().GetMajorityReligion() == Simulation::Religion::none) continue;
        if (!target.HasCityBuildAI()) continue;
        const auto* purchase = target.GetCityBuildAI().purchase;
        auto commands = makeFaithCommandManager(m_player, purchase);
        if (!commands) continue;
        const int plot = purchase->center >= 0
            ? purchase->center
            : (m_player->game && m_player->game->map ? m_player->game->map->GetPlotIndex(target.GetLocation()) : -1);
        Simulation::PurchaseRequest request;
        if (commands->MakeBuilding(static_cast<int>(building), plot, Simulation::PurchaseYield::faith, request) &&
            commands->CanStart(request)) {
            commands->Start(request);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x21738a0
GameCore::PlayerTypes Religious::GetOwner() const {
    // A disabled v6 roster entry ends before the owner ID.
    return m_player ? PlayerTypes{m_player->GetID()} : PlayerTypes{-1};
}

// XP2 pending 0x21738b0
GameCore::PlotCoord Religious::GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const {
    /* XP2 assembly
    0x21738b0: push   rbp
    0x21738b1: push   r15
    0x21738b3: push   r14
    0x21738b5: push   r13
    0x21738b7: push   r12
    0x21738b9: push   rbx
    0x21738ba: push   rax
    0x21738bb: mov    rbx,rsi
    0x21738be: mov    r14,rdi
    0x21738c1: mov    rdi,rdx
    0x21738c4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21738c9: mov    ebp,eax
    0x21738cb: add    rbx,0x1e0
    0x21738d2: mov    rdi,rbx
    0x21738d5: call   1f8bfe0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21738da: mov    r13,rax
    0x21738dd: mov    rdi,rbx
    0x21738e0: call   1e90cb0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21738e5: mov    r15,rax
    0x21738e8: cmp    r13,r15
    0x21738eb: jne    21738f9
    0x21738ed: jmp    217394b
    0x21738ef: nop
    0x21738f0: add    r13,0x40
    0x21738f4: cmp    r13,r15
    0x21738f7: je     217394b
    0x21738f9: lea    r12,[r13+0x28]
    0x21738fd: mov    rdi,r12
    0x2173900: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2173905: mov    rbx,rax
    0x2173908: mov    rdi,r12
    0x217390b: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2173910: cmp    rbx,rax
    0x2173913: je     217392d
    0x2173915: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173920: cmp    DWORD PTR [rbx],ebp
    0x2173922: je     217392d
    0x2173924: add    rbx,0x4
    0x2173928: cmp    rax,rbx
    0x217392b: jne    2173920
    0x217392d: mov    rdi,r12
    0x2173930: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2173935: cmp    rbx,rax
    0x2173938: je     21738f0
    0x217393a: add    r13,0x10
    0x217393e: mov    rdi,r14
    0x2173941: mov    rsi,r13
    0x2173944: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2173949: jmp    2173953
    0x217394b: mov    rdi,r14
    0x217394e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2173953: mov    rax,r14
    0x2173956: add    rsp,0x8
    0x217395a: pop    rbx
    0x217395b: pop    r12
    0x217395d: pop    r13
    0x217395f: pop    r14
    0x2173961: pop    r15
    0x2173963: pop    rbp
    0x2173964: ret
    */
    ::xp2::unimplemented(0x21738b0);
}

// Linux XP2 RVA 0x2173990
void Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority.m_value || !firstActivation) return;
    if (!m_player) return;

    auto* game = Context::Globals::GetGame();
    const auto* gameReligion = game && game->components ? Game::Religion::Get(*game->components) : nullptr;
    const auto* playerGame = m_player->game;

    if (m_mustFoundPantheon.m_value) {
        const BeliefTypes belief = ChoosePantheonBelief();
        if (playerGame && playerGame->messages) {
            if (const auto* ops = playerGame->messages->FindPlayerOperations(m_player->GetID());
                ops && ops->faith) {
                const auto& f = *ops->faith;
                f.game.FoundPantheon(f.player, static_cast<std::uint32_t>(belief), f.world, f.effects);
            }
        }
        m_mustFoundPantheon.edit() = false;
    }

    if (!m_isReligionComplete.m_value) {
        m_isReligionComplete.edit() = true;
        for (const auto& belief : m_beliefAnalyzers.m_value) {
            if (!belief.IsTaken()) {
                m_isReligionComplete.edit() = false;
                break;
            }
        }
    }

    auto& contracts = m_managedContracts.edit();
    // Linux XP2 RVA 0x21783d0
    auto removed = std::remove_if(contracts.begin(), contracts.end(),
        [this](const Control::Handle& handle) {
            return !handle.get() ||
                handle->GetProgress() != Simulation::AICities::Progress::CP_ACCEPTED ||
                !handle->Validate(*this);
        });
    while (contracts.end() != removed) {
        contracts.erase(contracts.end() - 1);
    }

    // Linux XP2 RVA 0x2178430
    auto update = [this](Control::Handle& handle) {
        if (handle.get()) handle->Update(*this);
    };
    std::for_each(contracts.begin(), contracts.end(), update);

    // Linux XP2 RVA 0x2178640
    std::stable_sort(contracts.begin(), contracts.end(),
        [](const Control::Handle& a, const Control::Handle& b) {
            return a->GetPresentValue() > b->GetPresentValue();
        });

    const bool isHuman = playerGame && playerGame->GetConfiguration(m_player->GetID()).IsHuman();
    const bool isBarbarian = playerGame && playerGame->IsBarbarian(m_player->GetID());

    if (!isHuman) {
        for (auto& handle : contracts) {
            if (handle.get()) handle->Execute(*this);
        }
    }

    if (gameReligion) {
        if (const auto* founded = gameReligion->GetReligionCreatedByPlayer(m_player->GetID())) {
            m_favoredReligion.edit() = ReligionTypes{founded->type};
        } else if (const auto* playerReligion = m_player->GetReligion();
                   playerReligion && playerReligion->GainsFounderBeliefOfMajorityReligion()) {
            m_onlyConvertOwnCities.edit() = true;
            const auto majority = playerReligion->GetReligionInMajorityOfCities(*gameReligion);
            if (majority != Simulation::Religion::none) {
                m_favoredReligion.edit() = ReligionTypes{majority};
            } else {
                const int everAliveMajors = playerGame ? playerGame->GetWasEverAliveMajorsCount() : 0;
                const int threshold = static_cast<int>(std::ceil(static_cast<float>(everAliveMajors) * 2.0f / 3.0f));
                int bestReligion = Simulation::Religion::none;
                int bestCities = 0;
                for (const auto& entry : gameReligion->GetReligions()) {
                    const Player::Instance* founder = Context::Globals::GetGame()
                        ? &Context::Globals::GetPlayer(PlayerTypes{entry.founder})
                        : nullptr;
                    const auto* founderRel = founder ? founder->GetReligion() : nullptr;
                    if (!founderRel) continue;
                    const int following = Simulation::Religion::ReligionStats{*founderRel, *gameReligion}
                        .GetNumCitiesFollowingReligion(true);
                    if (following >= threshold && following > bestCities) {
                        bestReligion = entry.type;
                        bestCities = following;
                    }
                }
                if (bestReligion != Simulation::Religion::none) {
                    m_favoredReligion.edit() = ReligionTypes{bestReligion};
                }
            }
        }
    }

    if (!isBarbarian && !isHuman) {
        if (auto* units = m_player->EditUnits(); units && playerGame && playerGame->commands && playerGame->components) {
            if (auto* upgrades = Unit::Upgrade::Manager::Edit(*playerGame->components)) {
                std::vector<Simulation::Movement::Id> toDelete;
                for (auto it = units->Begin(); it != units->End(); ++it) {
                    const auto& unit = it->second;
                    if (unitReligiousStrength(m_player, unit) > 0 &&
                        unitReligionType(m_player, unit) != static_cast<int>(m_favoredReligion.m_value)) {
                        toDelete.push_back(unit.GetID());
                    }
                }
                for (const auto unitId : toDelete) {
                    if (auto* unit = units->FindByID(unitId)) {
                        auto request = Unit::Commands::Delete::MakeRequest(*playerGame->commands);
                        Simulation::UnitCommands::TryUpgradeCommand(*upgrades, *unit, request);
                    }
                }
            }
        }
    }

    CalculateMissionaryMoves();
    PurchaseGreatPeople();
}

// Linux XP2 RVA 0x2173ee0
bool Religious::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    if (priority != m_priority.m_value) return true;
    m_yieldPriorityBoost.edit().at(5) = FixedPoint{0};
    if (!m_player || !m_player->game) return true;
    const auto& slot = m_player->game->GetConfiguration(m_player->GetID());
    if (slot.IsHuman() || !slot.IsMajor()) return true;

    if (m_religiousUnitContract.edit().get()) {
        m_religiousUnitContract.edit()->CancelContract();
        m_religiousUnitContract.edit().Release();
    }

    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return true;
    const auto& unitDefs = Definitions::GetUnitDefinitions();
    if (unitDefs.GetCount() == 0) return true;

    auto* game = Context::Globals::GetGame();
    const auto* heroes = game && game->components ? Game::HeroesManager::Edit(*game->components) : nullptr;
    const int faithYield = faithYieldIndex();
    int religiousPseudo = -1;
    if (game && game->global_ai) religiousPseudo = static_cast<int>(game->GetGlobalAi().indices.PSEUDOYIELD_UNIT_RELIGIOUS);
    if (religiousPseudo < 0) religiousPseudo = ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_RELIGIOUS");

    UnitTypes bestUnit{-1};
    FixedPoint bestScore{0};
    bool bestIsHero = false;

    const auto* cities = m_player->GetCities();
    for (const auto& def : unitDefs) {
        if (!def) continue;
        const int unitIdx = def->GetCollectionIndex();
        if (const auto* pseudoRef = def->GetPseudoYieldReference();
            pseudoRef && static_cast<int>(pseudoRef->GetCollectionIndex()) == religiousPseudo &&
            m_favoredReligion.m_value != ReligionTypes{-1}) {
            const int cost = playerUnitCost(m_player, nullptr, unitIdx);
            const FixedPoint normCost = ValueManager::NormalizeYields(FixedPoint{cost}, YieldTypes{faithYield}, nullptr);
            const FixedPoint balance = playerFaithBalance(m_player);
            if (cities) {
                for (auto it = cities->Begin(); it != cities->End(); ++it) {
                    const auto& city = it->second;
                    const FixedPoint pv = city.HasCityBuildAI()
                        ? FixedPoint::FromRaw(city.GetCityBuildAI().UnitValue(unitIdx))
                        : FixedPoint{0};
                    if (!city.GetBuildQueue().CanTrain(unitIdx, 0, false, false, true, false)) continue;
                    if (!(pv > normCost) && !(balance >= FixedPoint{cost * 2})) continue;
                    if ((bestUnit == UnitTypes{-1} || pv > bestScore) && !bestIsHero) {
                        bestUnit = UnitTypes{unitIdx};
                        bestScore = pv;
                    }
                }
            }
        }

        if (heroes && heroes->GetUnitHeroClassType(unitIdx) != -1 && cities) {
            for (auto it = cities->Begin(); it != cities->End(); ++it) {
                const auto& city = it->second;
                const auto* record = heroes->FindCity(m_player->GetID(), city.GetID());
                if (!record || !heroes->CanTrain(*record, unitIdx, false, nullptr)) continue;
                const int cost = playerUnitCost(m_player, &city, unitIdx);
                const FixedPoint normCost = ValueManager::NormalizeYields(FixedPoint{cost}, YieldTypes{faithYield}, nullptr);
                const FixedPoint balance = playerFaithBalance(m_player);
                if (balance >= FixedPoint{cost} &&
                    (bestUnit == UnitTypes{-1} || normCost > bestScore || !bestIsHero)) {
                    bestUnit = UnitTypes{unitIdx};
                    bestScore = normCost;
                    bestIsHero = true;
                }
            }
        }
    }

    if (bestUnit != UnitTypes{-1} && game && game->global_ai) {
        m_religiousUnitContract.edit() = game->GetGlobalAi().GetControlFactory().CreateContract(
            Control::ContractType::CreateUnit);
        if (auto* contract = m_religiousUnitContract.edit().As<Control::UnitRequestContract>()) {
            m_religiousUnitContract.edit() = contract->Initialize(
                bestUnit, *m_player, static_cast<unsigned>(m_player->GetID()),
                m_priority.m_value, bestScore.AsInt(), UINT32_MAX, false);
            m_player->GetAiControlManager().SubmitContract(m_religiousUnitContract.edit());
        }
        const int cost = playerUnitCost(m_player, nullptr, static_cast<int>(bestUnit));
        if (faithYield >= 0 && static_cast<std::size_t>(faithYield) < m_yieldPriorityBoost.m_value.size()) {
            if (playerFaithBalance(m_player) > FixedPoint{cost}) {
                m_yieldPriorityBoost.edit()[static_cast<std::size_t>(faithYield)] -= FixedPoint{0.25f};
            }
            if (playerFaithYield(m_player) > FixedPoint{static_cast<float>(cost) * 0.5f}) {
                m_yieldPriorityBoost.edit()[static_cast<std::size_t>(faithYield)] -= FixedPoint{0.25f};
            }
        }
    }
    return true;
}

// XP2 pending 0x2174670
void Religious::OnReligionCreated() {
    /* XP2 assembly
    0x2174670: push   rbp
    0x2174671: push   r15
    0x2174673: push   r14
    0x2174675: push   r13
    0x2174677: push   r12
    0x2174679: push   rbx
    0x217467a: sub    rsp,0x58
    0x217467e: mov    r12,rdi
    0x2174681: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2174686: mov    rdi,rax
    0x2174689: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x217468e: mov    rdi,rax
    0x2174691: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x2174696: mov    rdi,QWORD PTR [r12+0xa0]
    0x217469e: test   rdi,rdi
    0x21746a1: je     21749cd
    0x21746a7: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x21746ac: test   al,al
    0x21746ae: jne    21749cd
    0x21746b4: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x21746b9: mov    r14,rax
    0x21746bc: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x21746c4: lea    r15,[r12+0xd8]
    0x21746cc: lea    rsi,[rsp+0x10]
    0x21746d1: mov    rdi,r15
    0x21746d4: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x21746d9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21746de: mov    rdi,rax
    0x21746e1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21746e6: mov    rdi,QWORD PTR [r12+0xa0]
    0x21746ee: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x21746f3: mov    ebx,eax
    0x21746f5: cmp    ebx,0xffffffff
    0x21746f8: je     217479d
    0x21746fe: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2174703: mov    rdi,rax
    0x2174706: mov    esi,ebx
    0x2174708: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x217470d: mov    rdi,rax
    0x2174710: call   1fa1e00 <GameCore::Definition::Leader::GetReligionCollection() const@plt>
    0x2174715: mov    rbp,rax
    0x2174718: mov    rdi,rbp
    0x217471b: call   1f260b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::begin() const@plt>
    0x2174720: mov    rbx,rax
    0x2174723: mov    rdi,rbp
    0x2174726: call   1e69fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::end() const@plt>
    0x217472b: mov    rbp,rax
    0x217472e: cmp    rbx,rbp
    0x2174731: je     217479d
    0x2174733: lea    r13,[rsp+0x10]
    0x2174738: nop    DWORD PTR [rax+rax*1+0x0]
    0x2174740: mov    rdi,QWORD PTR [rbx]
    0x2174743: test   rdi,rdi
    0x2174746: je     2174794
    0x2174748: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x217474d: mov    rdi,r14
    0x2174750: mov    esi,eax
    0x2174752: call   1ec5700 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes)@plt>
    0x2174757: test   rax,rax
    0x217475a: jne    2174794
    0x217475c: mov    rdi,QWORD PTR [rbx]
    0x217475f: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x2174764: mov    DWORD PTR [rsp+0x10],eax
    0x2174768: mov    rdi,r15
    0x217476b: mov    rsi,r13
    0x217476e: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2174773: mov    rdi,QWORD PTR [r12+0xa0]
    0x217477b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174780: mov    edx,DWORD PTR [r12+0xe8]
    0x2174788: xor    ecx,ecx
    0x217478a: mov    rdi,r14
    0x217478d: mov    esi,eax
    0x217478f: call   1fb8ad8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)@plt>
    0x2174794: add    rbx,0x8
    0x2174798: cmp    rbp,rbx
    0x217479b: jne    2174740
    0x217479d: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x21747a5: lea    rsi,[rsp+0x10]
    0x21747aa: mov    rdi,r15
    0x21747ad: call   1e83f40 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator==(GameCore::ReligionTypes const&) const@plt>
    0x21747b2: test   al,al
    0x21747b4: je     217486d
    0x21747ba: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x21747bf: mov    rbx,rax
    0x21747c2: mov    rdi,QWORD PTR [r12+0xa0]
    0x21747ca: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x21747cf: mov    rdi,rbx
    0x21747d2: mov    esi,eax
    0x21747d4: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x21747d9: test   rax,rax
    0x21747dc: je     217486d
    0x21747e2: mov    rdi,rax
    0x21747e5: call   1f5a4c0 <GameCore::Definition::Civilization::GetReligionCollection() const@plt>
    0x21747ea: mov    rbp,rax
    0x21747ed: mov    rdi,rbp
    0x21747f0: call   1f260b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::begin() const@plt>
    0x21747f5: mov    rbx,rax
    0x21747f8: mov    rdi,rbp
    0x21747fb: call   1e69fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::end() const@plt>
    0x2174800: mov    rbp,rax
    0x2174803: cmp    rbx,rbp
    0x2174806: je     217486d
    0x2174808: lea    r13,[rsp+0x10]
    0x217480d: nop    DWORD PTR [rax]
    0x2174810: mov    rdi,QWORD PTR [rbx]
    0x2174813: test   rdi,rdi
    0x2174816: je     2174864
    0x2174818: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x217481d: mov    rdi,r14
    0x2174820: mov    esi,eax
    0x2174822: call   1ec5700 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes)@plt>
    0x2174827: test   rax,rax
    0x217482a: jne    2174864
    0x217482c: mov    rdi,QWORD PTR [rbx]
    0x217482f: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x2174834: mov    DWORD PTR [rsp+0x10],eax
    0x2174838: mov    rdi,r15
    0x217483b: mov    rsi,r13
    0x217483e: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2174843: mov    rdi,QWORD PTR [r12+0xa0]
    0x217484b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174850: mov    edx,DWORD PTR [r12+0xe8]
    0x2174858: xor    ecx,ecx
    0x217485a: mov    rdi,r14
    0x217485d: mov    esi,eax
    0x217485f: call   1fb8ad8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)@plt>
    0x2174864: add    rbx,0x8
    0x2174868: cmp    rbp,rbx
    0x217486b: jne    2174810
    0x217486d: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x2174875: lea    rsi,[rsp+0x10]
    0x217487a: mov    rdi,r15
    0x217487d: call   1e83f40 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator==(GameCore::ReligionTypes const&) const@plt>
    0x2174882: test   al,al
    0x2174884: je     2174994
    0x217488a: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x217488f: mov    rbp,rax
    0x2174892: lea    rdi,[rsp+0x10]
    0x2174897: call   1ee2190 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedVector()@plt>
    0x217489c: mov    rdi,rbp
    0x217489f: call   1ec78a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::begin() const@plt>
    0x21748a4: mov    rbx,rax
    0x21748a7: mov    rdi,rbp
    0x21748aa: call   1eb53b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::end() const@plt>
    0x21748af: mov    r13,rax
    0x21748b2: cmp    rbx,r13
    0x21748b5: je     2174919
    0x21748b7: lea    rbp,[rsp+0x40]
    0x21748bc: nop    DWORD PTR [rax+0x0]
    0x21748c0: mov    rdi,QWORD PTR [rbx]
    0x21748c3: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x21748c8: test   eax,eax
    0x21748ca: je     2174910
    0x21748cc: mov    rdi,QWORD PTR [rbx]
    0x21748cf: call   1e83a90 <GameCore::Definition::Religion::IsRequiresCustomName() const@plt>
    0x21748d4: test   al,al
    0x21748d6: jne    2174910
    0x21748d8: mov    rdi,QWORD PTR [rbx]
    0x21748db: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x21748e0: mov    rdi,r14
    0x21748e3: mov    esi,eax
    0x21748e5: call   1ec5700 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes)@plt>
    0x21748ea: test   rax,rax
    0x21748ed: jne    2174910
    0x21748ef: mov    rdi,QWORD PTR [rbx]
    0x21748f2: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x21748f7: mov    DWORD PTR [rsp+0x40],eax
    0x21748fb: mov    edx,0x1
    0x2174900: lea    rdi,[rsp+0x10]
    0x2174905: mov    rsi,rbp
    0x2174908: call   1f78bb0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::push_back(GameCore::ReligionTypes const&, int)@plt>
    0x217490d: nop    DWORD PTR [rax]
    0x2174910: add    rbx,0x8
    0x2174914: cmp    r13,rbx
    0x2174917: jne    21748c0
    0x2174919: lea    rdi,[rsp+0x10]
    0x217491e: call   1f6c8c0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::size() const@plt>
    0x2174923: test   eax,eax
    0x2174925: jle    217498a
    0x2174927: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x217492c: mov    rdx,QWORD PTR [rip+0x19a7d15]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2174933: lea    rdi,[rsp+0x40]
    0x2174938: xor    ecx,ecx
    0x217493a: mov    rsi,rax
    0x217493d: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2174942: lea    rdx,[rip+0xcb8bd0]        # 2e2d519 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1c9>
    0x2174949: lea    rdi,[rsp+0x10]
    0x217494e: lea    rsi,[rsp+0x40]
    0x2174953: call   1f9fa20 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2174958: mov    DWORD PTR [rsp+0xc],eax
    0x217495c: lea    rsi,[rsp+0xc]
    0x2174961: mov    rdi,r15
    0x2174964: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2174969: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174971: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174976: mov    edx,DWORD PTR [r12+0xe8]
    0x217497e: xor    ecx,ecx
    0x2174980: mov    rdi,r14
    0x2174983: mov    esi,eax
    0x2174985: call   1fb8ad8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)@plt>
    0x217498a: lea    rdi,[rsp+0x10]
    0x217498f: call   1e5fdc0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::~WeightedVector()@plt>
    0x2174994: mov    rdi,QWORD PTR [r12+0xa0]
    0x217499c: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21749a1: mov    rdi,rax
    0x21749a4: call   1e90ad0 <GameCore::Player::Religion::GetNumBeliefsEarned() const@plt>
    0x21749a9: mov    ebx,eax
    0x21749ab: cmp    ebx,0x2
    0x21749ae: jl     21749cd
    0x21749b0: add    ebx,0xffffffff
    0x21749b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21749c0: mov    rdi,r12
    0x21749c3: call   1fb9498 <GameCore::AI::Religious::OnReligiousBeliefAdded()@plt>
    0x21749c8: add    ebx,0xffffffff
    0x21749cb: jne    21749c0
    0x21749cd: add    rsp,0x58
    0x21749d1: pop    rbx
    0x21749d2: pop    r12
    0x21749d4: pop    r13
    0x21749d6: pop    r14
    0x21749d8: pop    r15
    0x21749da: pop    rbp
    0x21749db: ret
    0x21749dc: jmp    21749e4
    0x21749de: jmp    21749e4
    0x21749e0: jmp    21749e4
    0x21749e2: jmp    21749e4
    0x21749e4: mov    rbx,rax
    0x21749e7: lea    rdi,[rsp+0x10]
    0x21749ec: call   1e5fdc0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::~WeightedVector()@plt>
    0x21749f1: mov    rdi,rbx
    0x21749f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2174670);
}

// XP2 pending 0x2174a00
void Religious::OnReligiousBeliefAdded() {
    /* XP2 assembly
    0x2174a00: push   rbp
    0x2174a01: push   r15
    0x2174a03: push   r14
    0x2174a05: push   r13
    0x2174a07: push   r12
    0x2174a09: push   rbx
    0x2174a0a: sub    rsp,0x38
    0x2174a0e: mov    r14,rdi
    0x2174a11: mov    rdi,QWORD PTR [r14+0xa0]
    0x2174a18: test   rdi,rdi
    0x2174a1b: je     2174b93
    0x2174a21: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2174a26: test   al,al
    0x2174a28: jne    2174b93
    0x2174a2e: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x2174a33: mov    QWORD PTR [rsp+0x18],rax
    0x2174a38: mov    rdi,QWORD PTR [r14+0xa0]
    0x2174a3f: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174a44: mov    rdi,rax
    0x2174a47: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x2174a4c: mov    DWORD PTR [rsp+0x14],eax
    0x2174a50: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2174a55: lea    rdi,[rsp+0x10]
    0x2174a5a: xor    esi,esi
    0x2174a5c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2174a61: lea    rbx,[r14+0x170]
    0x2174a68: mov    rdi,rbx
    0x2174a6b: call   1f51350 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2174a70: mov    rbp,rax
    0x2174a73: mov    rdi,rbx
    0x2174a76: call   1ed54f0 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2174a7b: mov    rbx,rax
    0x2174a7e: cmp    rbp,rbx
    0x2174a81: je     2174b93
    0x2174a87: mov    QWORD PTR [rsp+0x20],r14
    0x2174a8c: mov    r13d,0xffffffff
    0x2174a92: mov    DWORD PTR [rsp+0xc],0x0
    0x2174a9a: nop    WORD PTR [rax+rax*1+0x0]
    0x2174aa0: mov    rdi,rbp
    0x2174aa3: call   1e481f0 <GameCore::AI::BeliefAnalysis::GetBeliefClass() const@plt>
    0x2174aa8: mov    r15d,eax
    0x2174aab: cmp    r15d,0x1
    0x2174aaf: sete   r14b
    0x2174ab3: mov    rdi,rbp
    0x2174ab6: call   1e02c80 <GameCore::AI::BeliefAnalysis::IsTaken() const@plt>
    0x2174abb: test   al,al
    0x2174abd: jne    2174b60
    0x2174ac3: mov    rdi,rbp
    0x2174ac6: call   1e481f0 <GameCore::AI::BeliefAnalysis::GetBeliefClass() const@plt>
    0x2174acb: test   eax,eax
    0x2174acd: je     2174b60
    0x2174ad3: lea    r12,[rsp+0x30]
    0x2174ad8: mov    rdi,r12
    0x2174adb: mov    rsi,rbp
    0x2174ade: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x2174ae3: mov    rdi,r12
    0x2174ae6: lea    rsi,[rsp+0x10]
    0x2174aeb: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2174af0: cmp    r13d,0xffffffff
    0x2174af4: je     2174b07
    0x2174af6: test   al,al
    0x2174af8: jne    2174b07
    0x2174afa: test   BYTE PTR [rsp+0xc],0x1
    0x2174aff: jne    2174b60
    0x2174b01: cmp    r15d,0x1
    0x2174b05: jne    2174b60
    0x2174b07: mov    rdi,rbp
    0x2174b0a: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2174b0f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2174b14: mov    esi,eax
    0x2174b16: mov    edx,DWORD PTR [rsp+0x14]
    0x2174b1a: call   1fb94f0 <GameCore::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const@plt>
    0x2174b1f: test   al,al
    0x2174b21: je     2174b60
    0x2174b23: test   BYTE PTR [rsp+0xc],0x1
    0x2174b28: je     2174b30
    0x2174b2a: cmp    r15d,0x1
    0x2174b2e: jne    2174b60
    0x2174b30: mov    rdi,rbp
    0x2174b33: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2174b38: mov    r13d,eax
    0x2174b3b: lea    r15,[rsp+0x28]
    0x2174b40: mov    rdi,r15
    0x2174b43: mov    rsi,rbp
    0x2174b46: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x2174b4b: lea    rdi,[rsp+0x10]
    0x2174b50: mov    rsi,r15
    0x2174b53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2174b58: mov    eax,r14d
    0x2174b5b: mov    DWORD PTR [rsp+0xc],eax
    0x2174b5f: nop
    0x2174b60: add    rbp,0x30
    0x2174b64: cmp    rbx,rbp
    0x2174b67: jne    2174aa0
    0x2174b6d: cmp    r13d,0xffffffff
    0x2174b71: mov    rax,QWORD PTR [rsp+0x20]
    0x2174b76: je     2174b93
    0x2174b78: mov    rdi,QWORD PTR [rax+0xa0]
    0x2174b7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174b84: mov    rdi,QWORD PTR [rsp+0x18]
    0x2174b89: mov    esi,eax
    0x2174b8b: mov    edx,r13d
    0x2174b8e: call   1fb8a78 <GameCore::Game::Religion::AddBelief(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x2174b93: add    rsp,0x38
    0x2174b97: pop    rbx
    0x2174b98: pop    r12
    0x2174b9a: pop    r13
    0x2174b9c: pop    r14
    0x2174b9e: pop    r15
    0x2174ba0: pop    rbp
    0x2174ba1: ret
    */
    ::xp2::unimplemented(0x2174a00);
}

// XP2 pending 0x2174bb0
bool Religious::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x2174bb0: push   r14
    0x2174bb2: push   rbx
    0x2174bb3: push   rax
    0x2174bb4: mov    rbx,rsi
    0x2174bb7: mov    r14,rdi
    0x2174bba: mov    rdi,rbx
    0x2174bbd: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2174bc2: mov    rcx,QWORD PTR [rax]
    0x2174bc5: mov    rdi,rax
    0x2174bc8: mov    rsi,r14
    0x2174bcb: call   QWORD PTR [rcx+0x98]
    0x2174bd1: test   al,al
    0x2174bd3: je     2174c1c
    0x2174bd5: lea    rdi,[r14+0x188]
    0x2174bdc: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174be1: mov    rdi,rax
    0x2174be4: mov    rsi,rbx
    0x2174be7: call   1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    0x2174bec: mov    rdi,rbx
    0x2174bef: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2174bf4: mov    rbx,rax
    0x2174bf7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2174bfc: mov    rcx,QWORD PTR [rax]
    0x2174bff: mov    esi,0xcbf885ac
    0x2174c04: mov    rdi,rax
    0x2174c07: call   QWORD PTR [rcx+0x48]
    0x2174c0a: mov    rdi,rbx
    0x2174c0d: mov    rsi,rax
    0x2174c10: mov    rdx,r14
    0x2174c13: call   1f23140 <void GameCore::AI::Control::Contract::LogContract<GameCore::AI::Religious>(GameCore::Interfaces::ILogFile1*, GameCore::AI::Religious const&) const@plt>
    0x2174c18: mov    al,0x1
    0x2174c1a: jmp    2174c1e
    0x2174c1c: xor    eax,eax
    0x2174c1e: add    rsp,0x8
    0x2174c22: pop    rbx
    0x2174c23: pop    r14
    0x2174c25: ret
    */
    ::xp2::unimplemented(0x2174bb0);
}

// XP2 pending 0x2174c30
bool Religious::ClaimedHeroes(GameCore::UnitTypes unit) {
    /* XP2 assembly
    0x2174c30: push   rbp
    0x2174c31: push   r14
    0x2174c33: push   rbx
    0x2174c34: mov    ebp,esi
    0x2174c36: mov    r14,rdi
    0x2174c39: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x2174c3e: mov    rbx,rax
    0x2174c41: mov    edi,ebp
    0x2174c43: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x2174c48: cmp    eax,0xffffffff
    0x2174c4b: je     2174c6d
    0x2174c4d: mov    rdi,rbx
    0x2174c50: mov    esi,eax
    0x2174c52: call   1e50fc0 <GameCore::Game::HeroesManager::GetHeroClaimPlayer(GameCore::HeroClassTypes) const@plt>
    0x2174c57: mov    ebx,eax
    0x2174c59: mov    rdi,QWORD PTR [r14+0xa0]
    0x2174c60: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174c65: mov    ecx,eax
    0x2174c67: mov    al,0x1
    0x2174c69: cmp    ebx,ecx
    0x2174c6b: je     2174c6f
    0x2174c6d: xor    eax,eax
    0x2174c6f: pop    rbx
    0x2174c70: pop    r14
    0x2174c72: pop    rbp
    0x2174c73: ret
    */
    ::xp2::unimplemented(0x2174c30);
}

// XP2 pending 0x2174c80
void Religious::OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion) {
    /* XP2 assembly
    0x2174c80: push   rbp
    0x2174c81: push   rbx
    0x2174c82: push   rax
    0x2174c83: mov    ebp,esi
    0x2174c85: mov    rbx,rdi
    0x2174c88: mov    DWORD PTR [rsp+0x4],edx
    0x2174c8c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2174c93: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174c98: cmp    eax,ebp
    0x2174c9a: jne    2174cb0
    0x2174c9c: add    rbx,0xd8
    0x2174ca3: lea    rsi,[rsp+0x4]
    0x2174ca8: mov    rdi,rbx
    0x2174cab: call   1f3e3d0 <void CopyAssignment<GameCore::ReligionTypes, FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious> >(FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>&, GameCore::ReligionTypes const&)@plt>
    0x2174cb0: add    rsp,0x8
    0x2174cb4: pop    rbx
    0x2174cb5: pop    rbp
    0x2174cb6: ret
    */
    ::xp2::unimplemented(0x2174c80);
}

// XP2 pending 0x2174cc0
GameCore::AI::OffTurnProcessingStatus Religious::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2174cc0: push   rbp
    0x2174cc1: push   r15
    0x2174cc3: push   r14
    0x2174cc5: push   r13
    0x2174cc7: push   r12
    0x2174cc9: push   rbx
    0x2174cca: sub    rsp,0xa8
    0x2174cd1: mov    r14,rsi
    0x2174cd4: mov    r12,rdi
    0x2174cd7: xor    ebp,ebp
    0x2174cd9: cmp    BYTE PTR [r12+0x2c0],0x0
    0x2174ce2: jne    217583c
    0x2174ce8: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174cf0: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2174cf5: mov    rdi,rax
    0x2174cf8: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x2174cfd: mov    rdi,rax
    0x2174d00: call   1e12130 <GameCore::AI::UnitProduction::IsReady() const@plt>
    0x2174d05: test   al,al
    0x2174d07: je     217583c
    0x2174d0d: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174d15: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x2174d1a: mov    rdi,rax
    0x2174d1d: call   1f032c0 <GameCore::AI::Research::HasAnalyzedTechTree() const@plt>
    0x2174d22: mov    ebp,0x1
    0x2174d27: test   al,al
    0x2174d29: je     217583c
    0x2174d2f: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174d37: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x2174d3c: mov    rdi,rax
    0x2174d3f: call   1eee130 <GameCore::AI::CultureAi::HasAnalyzedCivicTree() const@plt>
    0x2174d44: test   al,al
    0x2174d46: je     217583c
    0x2174d4c: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174d54: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2174d59: mov    rdi,rax
    0x2174d5c: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2174d61: mov    rbx,rax
    0x2174d64: mov    rdi,rbx
    0x2174d67: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x2174d6c: mov    QWORD PTR [rsp+0x50],rax
    0x2174d71: mov    rdi,rbx
    0x2174d74: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x2174d79: mov    QWORD PTR [rsp+0x28],rax
    0x2174d7e: lea    rdi,[rsp+0x50]
    0x2174d83: lea    rsi,[rsp+0x28]
    0x2174d88: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2174d8d: test   al,al
    0x2174d8f: je     2174dd7
    0x2174d91: lea    rbx,[rsp+0x50]
    0x2174d96: lea    r15,[rsp+0x28]
    0x2174d9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2174da0: mov    rdi,rbx
    0x2174da3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2174da8: mov    rdi,rax
    0x2174dab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2174db0: mov    rdi,rax
    0x2174db3: call   1f72ab0 <GameCore::AI::CityBuild::HasAnalyzedSurroundings() const@plt>
    0x2174db8: test   al,al
    0x2174dba: je     217583c
    0x2174dc0: mov    rdi,rbx
    0x2174dc3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2174dc8: mov    rdi,rbx
    0x2174dcb: mov    rsi,r15
    0x2174dce: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2174dd3: test   al,al
    0x2174dd5: jne    2174da0
    0x2174dd7: mov    BYTE PTR [r12+0x2c0],0x1
    0x2174de0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2174de5: mov    rdi,rax
    0x2174de8: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2174ded: mov    rbx,rax
    0x2174df0: lea    rsi,[r12+0x1f8]
    0x2174df8: lea    rdx,[rip+0xcb870a]        # 2e2d509 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b9>
    0x2174dff: mov    rdi,rbx
    0x2174e02: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2174e07: mov    rdi,rbx
    0x2174e0a: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x2174e0f: lea    rbp,[r12+0x1d0]
    0x2174e17: mov    rdi,rbp
    0x2174e1a: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174e1f: mov    rdi,rax
    0x2174e22: call   1ec2090 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2174e27: lea    rdi,[r12+0xd8]
    0x2174e2f: mov    DWORD PTR [rsp+0x50],0xffffffff
    0x2174e37: lea    rsi,[rsp+0x50]
    0x2174e3c: call   1ec4580 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator!=(GameCore::ReligionTypes const&) const@plt>
    0x2174e41: test   al,al
    0x2174e43: mov    QWORD PTR [rsp+0x30],rbp
    0x2174e48: je     2174ea4
    0x2174e4a: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2174e4f: mov    QWORD PTR [rsp+0x98],rax
    0x2174e57: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174e5f: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174e64: mov    rdi,rax
    0x2174e67: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2174e6c: test   rax,rax
    0x2174e6f: je     2175121
    0x2174e75: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174e7d: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174e82: mov    rdi,rax
    0x2174e85: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2174e8a: mov    rdi,rax
    0x2174e8d: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2174e92: lea    rdi,[rsp+0x28]
    0x2174e97: mov    rsi,rax
    0x2174e9a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2174e9f: jmp    217512b
    0x2174ea4: mov    QWORD PTR [rsp+0x8],r14
    0x2174ea9: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174eb1: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2174eb6: mov    rdi,rax
    0x2174eb9: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2174ebe: mov    rdi,rax
    0x2174ec1: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2174ec6: mov    rbx,rax
    0x2174ec9: mov    rdi,rbp
    0x2174ecc: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174ed1: mov    rbp,rax
    0x2174ed4: mov    rdi,rbx
    0x2174ed7: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2174edc: mov    esi,eax
    0x2174ede: mov    rdi,rbp
    0x2174ee1: call   1e366f0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2174ee6: lea    rdi,[rsp+0x50]
    0x2174eeb: call   1eff990 <GameCore::AI::CityReligionAnalysis::CityReligionAnalysis()@plt>
    0x2174ef0: mov    rdi,rbx
    0x2174ef3: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2174ef8: mov    rbp,rax
    0x2174efb: mov    rdi,rbx
    0x2174efe: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2174f03: mov    r14,rax
    0x2174f06: cmp    rbp,r14
    0x2174f09: je     21750e7
    0x2174f0f: mov    rdi,rbp
    0x2174f12: call   1e57ff0 <GameCore::AI::CityKnowledge::TimeSinceSeen() const@plt>
    0x2174f17: cmp    eax,0x1
    0x2174f1a: jg     21750d7
    0x2174f20: lea    rbx,[rsp+0x28]
    0x2174f25: mov    rdi,rbx
    0x2174f28: mov    rsi,rbp
    0x2174f2b: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2174f30: mov    rdi,rbx
    0x2174f33: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2174f38: mov    r15,rax
    0x2174f3b: test   r15,r15
    0x2174f3e: je     21750d7
    0x2174f44: mov    r13,r14
    0x2174f47: mov    rdi,r15
    0x2174f4a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2174f4f: mov    ebx,eax
    0x2174f51: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174f59: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174f5e: cmp    ebx,eax
    0x2174f60: mov    r14,r13
    0x2174f63: je     21750d7
    0x2174f69: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174f71: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2174f76: mov    rbx,rax
    0x2174f79: mov    rdi,r15
    0x2174f7c: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2174f81: mov    rdi,rbx
    0x2174f84: mov    esi,eax
    0x2174f86: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x2174f8b: test   al,al
    0x2174f8d: mov    r14,r13
    0x2174f90: jne    21750d7
    0x2174f96: lea    rbx,[rsp+0x28]
    0x2174f9b: mov    rdi,rbx
    0x2174f9e: mov    rsi,rbp
    0x2174fa1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2174fa6: lea    rdi,[rsp+0x50]
    0x2174fab: mov    rsi,rbx
    0x2174fae: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2174fb3: mov    rdi,rbp
    0x2174fb6: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2174fbb: mov    rax,QWORD PTR [rax]
    0x2174fbe: mov    QWORD PTR [rsp+0x58],rax
    0x2174fc3: mov    rdi,rbp
    0x2174fc6: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2174fcb: mov    rax,QWORD PTR [rax]
    0x2174fce: mov    QWORD PTR [rsp+0x60],rax
    0x2174fd3: xor    esi,esi
    0x2174fd5: lea    rdi,[rsp+0x68]
    0x2174fda: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2174fdf: xor    esi,esi
    0x2174fe1: lea    rdi,[rsp+0x6c]
    0x2174fe6: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2174feb: xor    esi,esi
    0x2174fed: lea    rdi,[rsp+0x74]
    0x2174ff2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2174ff7: lea    rdi,[rsp+0x78]
    0x2174ffc: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2175001: mov    rdi,QWORD PTR [rsp+0x30]
    0x2175006: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217500b: mov    rdi,rax
    0x217500e: lea    rsi,[rsp+0x50]
    0x2175013: call   1f74cf0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityReligionAnalysis const&)@plt>
    0x2175018: mov    rdi,QWORD PTR [rsp+0x30]
    0x217501d: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175022: lea    r14,[rsp+0x90]
    0x217502a: mov    rdi,rax
    0x217502d: call   1f48410 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2175032: mov    rbx,rax
    0x2175035: mov    esi,0x64
    0x217503a: mov    rdi,r14
    0x217503d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175042: mov    QWORD PTR [rsp+0x48],rbx
    0x2175047: mov    rdi,r15
    0x217504a: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x217504f: lea    r14,[rsp+0x10]
    0x2175054: mov    rdi,r14
    0x2175057: mov    rsi,rax
    0x217505a: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x217505f: lea    rbx,[rsp+0x28]
    0x2175064: mov    rdi,rbx
    0x2175067: lea    rsi,[rsp+0x90]
    0x217506f: mov    rdx,r14
    0x2175072: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2175077: mov    rsi,rbx
    0x217507a: mov    rbx,QWORD PTR [rsp+0x48]
    0x217507f: add    rbx,0x18
    0x2175083: mov    rdi,rbx
    0x2175086: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217508b: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175093: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2175098: mov    r14,rax
    0x217509b: mov    rdi,r15
    0x217509e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21750a3: mov    rdi,r14
    0x21750a6: mov    esi,eax
    0x21750a8: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21750ad: mov    r15,rbx
    0x21750b0: test   al,al
    0x21750b2: mov    r14,r13
    0x21750b5: je     21750d7
    0x21750b7: lea    rbx,[rsp+0x28]
    0x21750bc: mov    rdi,rbx
    0x21750bf: movss  xmm0,DWORD PTR [rip+0xc87281]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21750c7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21750cc: mov    rdi,r15
    0x21750cf: mov    rsi,rbx
    0x21750d2: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21750d7: add    rbp,0xe0
    0x21750de: cmp    r14,rbp
    0x21750e1: jne    2174f0f
    0x21750e7: mov    rdi,QWORD PTR [rsp+0x30]
    0x21750ec: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x21750f1: mov    rbx,rax
    0x21750f4: add    r12,0x1e0
    0x21750fb: mov    rdi,r12
    0x21750fe: call   1e524e0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2175103: mov    esi,eax
    0x2175105: mov    rdi,rbx
    0x2175108: call   1e20350 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x217510d: lea    rdi,[rsp+0x50]
    0x2175112: call   1f82640 <GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis()@plt>
    0x2175117: mov    r14,QWORD PTR [rsp+0x8]
    0x217511c: jmp    2175832
    0x2175121: lea    rdi,[rsp+0x28]
    0x2175126: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x217512b: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175133: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2175138: mov    rdi,rax
    0x217513b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2175140: mov    rdi,rax
    0x2175143: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2175148: mov    r15,rax
    0x217514b: mov    rdi,rbp
    0x217514e: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175153: mov    rbx,rax
    0x2175156: mov    rdi,r15
    0x2175159: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x217515e: mov    esi,eax
    0x2175160: mov    rdi,rbx
    0x2175163: call   1e366f0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2175168: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175170: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2175175: mov    rbx,rax
    0x2175178: mov    rdi,rbx
    0x217517b: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2175180: mov    QWORD PTR [rsp+0x50],rax
    0x2175185: mov    rdi,rbx
    0x2175188: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x217518d: mov    QWORD PTR [rsp+0x10],rax
    0x2175192: lea    rdi,[rsp+0x50]
    0x2175197: lea    rsi,[rsp+0x10]
    0x217519c: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21751a1: test   al,al
    0x21751a3: je     21751ef
    0x21751a5: lea    rbx,[rsp+0x50]
    0x21751aa: lea    r13,[rsp+0x10]
    0x21751af: mov    rdi,rbx
    0x21751b2: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21751b7: mov    rdi,rax
    0x21751ba: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x21751bf: mov    rdi,rax
    0x21751c2: call   1f9adf0 <GameCore::Unit::CombatModifiers::GetNumberHolyCitiesCombatModifier() const@plt>
    0x21751c7: mov    ebp,eax
    0x21751c9: test   ebp,ebp
    0x21751cb: jg     21751e4
    0x21751cd: mov    rdi,rbx
    0x21751d0: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21751d5: mov    rdi,rbx
    0x21751d8: mov    rsi,r13
    0x21751db: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21751e0: test   al,al
    0x21751e2: jne    21751af
    0x21751e4: test   ebp,ebp
    0x21751e6: setg   al
    0x21751e9: mov    DWORD PTR [rsp+0x48],eax
    0x21751ed: jmp    21751f7
    0x21751ef: mov    DWORD PTR [rsp+0x48],0x0
    0x21751f7: lea    rdi,[rsp+0x50]
    0x21751fc: call   1eff990 <GameCore::AI::CityReligionAnalysis::CityReligionAnalysis()@plt>
    0x2175201: mov    rdi,r15
    0x2175204: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2175209: mov    r13,rax
    0x217520c: mov    rdi,r15
    0x217520f: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2175214: mov    rbx,rax
    0x2175217: cmp    r13,rbx
    0x217521a: je     2175802
    0x2175220: lea    rbp,[rsp+0x10]
    0x2175225: mov    rdi,r13
    0x2175228: call   1e57ff0 <GameCore::AI::CityKnowledge::TimeSinceSeen() const@plt>
    0x217522d: cmp    eax,0x1
    0x2175230: jg     21757de
    0x2175236: mov    rdi,rbp
    0x2175239: mov    rsi,r13
    0x217523c: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2175241: mov    rdi,rbp
    0x2175244: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2175249: test   rax,rax
    0x217524c: je     21757de
    0x2175252: mov    QWORD PTR [rsp+0x8],rax
    0x2175257: mov    rdi,rax
    0x217525a: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x217525f: mov    rdi,rax
    0x2175262: call   1f4e780 <GameCore::City::Religion::CanConvert() const@plt>
    0x2175267: test   al,al
    0x2175269: lea    rbp,[rsp+0x10]
    0x217526e: je     21757de
    0x2175274: mov    rdi,QWORD PTR [r12+0xa0]
    0x217527c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2175281: mov    rbp,rax
    0x2175284: mov    rdi,r13
    0x2175287: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x217528c: mov    edx,0xef5ea8c1
    0x2175291: xor    ecx,ecx
    0x2175293: xor    r8d,r8d
    0x2175296: xor    r9d,r9d
    0x2175299: mov    rdi,rbp
    0x217529c: mov    esi,eax
    0x217529e: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x21752a3: test   al,al
    0x21752a5: lea    rbp,[rsp+0x10]
    0x21752aa: mov    r15,QWORD PTR [rsp+0x8]
    0x21752af: jne    21757de
    0x21752b5: mov    rdi,QWORD PTR [r12+0xa0]
    0x21752bd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21752c2: mov    rbp,rax
    0x21752c5: mov    rdi,r15
    0x21752c8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21752cd: mov    rdi,rbp
    0x21752d0: mov    esi,eax
    0x21752d2: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x21752d7: test   al,al
    0x21752d9: lea    rbp,[rsp+0x10]
    0x21752de: mov    rdi,QWORD PTR [rsp+0x8]
    0x21752e3: je     2175307
    0x21752e5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21752ea: mov    rdi,QWORD PTR [rsp+0x98]
    0x21752f2: mov    esi,eax
    0x21752f4: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x21752f9: test   rax,rax
    0x21752fc: lea    rbp,[rsp+0x10]
    0x2175301: jne    21757de
    0x2175307: mov    rdi,rbp
    0x217530a: mov    rsi,r13
    0x217530d: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2175312: lea    rdi,[rsp+0x50]
    0x2175317: mov    rsi,rbp
    0x217531a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x217531f: mov    rdi,r13
    0x2175322: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2175327: mov    rax,QWORD PTR [rax]
    0x217532a: mov    QWORD PTR [rsp+0x58],rax
    0x217532f: mov    rdi,r13
    0x2175332: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2175337: mov    rax,QWORD PTR [rax]
    0x217533a: mov    QWORD PTR [rsp+0x60],rax
    0x217533f: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175347: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x217534c: mov    rbp,rax
    0x217534f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175354: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2175359: mov    rdi,rbp
    0x217535c: mov    esi,eax
    0x217535e: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2175363: test   al,al
    0x2175365: je     2175371
    0x2175367: lea    rdi,[rsp+0x60]
    0x217536c: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x2175371: xor    esi,esi
    0x2175373: lea    rdi,[rsp+0x68]
    0x2175378: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x217537d: xor    esi,esi
    0x217537f: lea    rdi,[rsp+0x6c]
    0x2175384: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175389: xor    esi,esi
    0x217538b: lea    rdi,[rsp+0x74]
    0x2175390: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175395: lea    rdi,[rsp+0x78]
    0x217539a: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x217539f: mov    rdi,QWORD PTR [rsp+0x8]
    0x21753a4: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21753a9: mov    rbp,rax
    0x21753ac: mov    QWORD PTR [rsp+0x40],rbx
    0x21753b1: mov    rdi,rbp
    0x21753b4: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21753b9: cmp    eax,DWORD PTR [r12+0xe8]
    0x21753c1: sete   BYTE PTR [rsp+0x70]
    0x21753c6: mov    QWORD PTR [rsp+0x38],rbp
    0x21753cb: mov    rdi,rbp
    0x21753ce: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21753d3: xor    edx,edx
    0x21753d5: cmp    BYTE PTR [rsp+0x48],0x0
    0x21753da: je     217544f
    0x21753dc: cmp    eax,0xffffffff
    0x21753df: je     217544f
    0x21753e1: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x21753e6: mov    rdi,rax
    0x21753e9: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x21753ee: mov    r15,rax
    0x21753f1: mov    rdi,r15
    0x21753f4: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x21753f9: mov    rbp,rax
    0x21753fc: mov    rdi,r15
    0x21753ff: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2175404: mov    r15,rax
    0x2175407: cmp    rbp,r15
    0x217540a: je     217544d
    0x217540c: sub    r15,rbp
    0x217540f: add    r15,0xffffffffffffff70
    0x2175416: add    rbp,0xc
    0x217541a: xor    ebx,ebx
    0x217541c: mov    rdi,rbp
    0x217541f: lea    rsi,[rsp+0x58]
    0x2175424: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2175429: lea    rcx,[r15-0x90]
    0x2175430: add    rbp,0x90
    0x2175437: mov    dl,0x1
    0x2175439: test   al,al
    0x217543b: jne    217543f
    0x217543d: mov    edx,ebx
    0x217543f: jne    217544f
    0x2175441: test   r15,r15
    0x2175444: mov    r15,rcx
    0x2175447: mov    ebx,edx
    0x2175449: jne    217541c
    0x217544b: jmp    217544f
    0x217544d: xor    edx,edx
    0x217544f: mov    r15d,edx
    0x2175452: mov    rdi,QWORD PTR [rsp+0x30]
    0x2175457: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217545c: mov    rdi,rax
    0x217545f: lea    rsi,[rsp+0x50]
    0x2175464: call   1f74cf0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityReligionAnalysis const&)@plt>
    0x2175469: mov    rdi,QWORD PTR [rsp+0x30]
    0x217546e: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175473: mov    rdi,rax
    0x2175476: call   1f48410 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x217547b: add    rax,0x18
    0x217547f: cmp    BYTE PTR [rsp+0x70],0x0
    0x2175484: mov    QWORD PTR [rsp+0x18],rax
    0x2175489: je     217555c
    0x217548f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175494: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2175499: mov    ebp,eax
    0x217549b: mov    rdi,QWORD PTR [r12+0xa0]
    0x21754a3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21754a8: cmp    ebp,eax
    0x21754aa: mov    rbx,QWORD PTR [rsp+0x40]
    0x21754af: lea    rbp,[rsp+0x10]
    0x21754b4: mov    rdi,QWORD PTR [rsp+0x8]
    0x21754b9: jne    21757de
    0x21754bf: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21754c4: mov    ebp,eax
    0x21754c6: mov    esi,DWORD PTR [r12+0xe8]
    0x21754ce: mov    rdi,QWORD PTR [rsp+0x38]
    0x21754d3: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x21754d8: mov    r15d,eax
    0x21754db: mov    esi,0xffffffff
    0x21754e0: mov    rdi,QWORD PTR [rsp+0x38]
    0x21754e5: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x21754ea: sub    ebp,r15d
    0x21754ed: cmp    ebp,eax
    0x21754ef: mov    rbx,QWORD PTR [rsp+0x40]
    0x21754f4: lea    rbp,[rsp+0x10]
    0x21754f9: mov    rax,QWORD PTR [rsp+0x8]
    0x21754fe: jle    21757de
    0x2175504: mov    esi,0x14
    0x2175509: mov    rdi,QWORD PTR [rsp+0x18]
    0x217550e: mov    rbx,rax
    0x2175511: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175516: mov    rdi,rbx
    0x2175519: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x217551e: mov    rdi,rax
    0x2175521: lea    rsi,[rsp+0x28]
    0x2175526: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x217552b: test   al,al
    0x217552d: mov    rbx,QWORD PTR [rsp+0x40]
    0x2175532: lea    rbp,[rsp+0x10]
    0x2175537: je     21757de
    0x217553d: mov    esi,0xa
    0x2175542: mov    rdi,rbp
    0x2175545: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x217554a: mov    rdi,QWORD PTR [rsp+0x18]
    0x217554f: mov    rsi,rbp
    0x2175552: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2175557: jmp    21757de
    0x217555c: mov    edx,DWORD PTR [r12+0xe8]
    0x2175564: lea    rdi,[rsp+0x10]
    0x2175569: mov    rsi,QWORD PTR [rsp+0x38]
    0x217556e: call   1f89a40 <GameCore::City::Religion::PressureNeededForMajority(GameCore::ReligionTypes) const@plt>
    0x2175573: mov    rbx,QWORD PTR [rsp+0x40]
    0x2175578: mov    rdi,QWORD PTR [rsp+0x30]
    0x217557d: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175582: mov    rdi,rax
    0x2175585: call   1f48410 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x217558a: lea    rdi,[rax+0x1c]
    0x217558e: lea    rbp,[rsp+0x10]
    0x2175593: mov    rsi,rbp
    0x2175596: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217559b: mov    rdi,rbp
    0x217559e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21755a3: mov    esi,0x12c
    0x21755a8: sub    esi,eax
    0x21755aa: cmp    esi,0x31
    0x21755ad: mov    eax,0x32
    0x21755b2: cmovle esi,eax
    0x21755b5: mov    rdi,QWORD PTR [rsp+0x18]
    0x21755ba: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21755bf: mov    rdi,QWORD PTR [rsp+0x8]
    0x21755c4: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21755c9: mov    ebp,eax
    0x21755cb: mov    rdi,QWORD PTR [r12+0xa0]
    0x21755d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21755d8: cmp    ebp,eax
    0x21755da: jne    21755fd
    0x21755dc: mov    esi,0x5
    0x21755e1: lea    rbp,[rsp+0x20]
    0x21755e6: mov    rdi,rbp
    0x21755e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21755ee: mov    rdi,QWORD PTR [rsp+0x18]
    0x21755f3: mov    rsi,rbp
    0x21755f6: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21755fb: jmp    2175642
    0x21755fd: cmp    BYTE PTR [r12+0x130],0x0
    0x2175606: lea    rbp,[rsp+0x20]
    0x217560b: je     217561b
    0x217560d: xor    esi,esi
    0x217560f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2175614: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175619: jmp    2175642
    0x217561b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175620: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2175625: mov    rdi,QWORD PTR [rsp+0x98]
    0x217562d: mov    esi,eax
    0x217562f: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x2175634: test   rax,rax
    0x2175637: lea    rbp,[rsp+0x20]
    0x217563c: je     21757f0
    0x2175642: mov    rdi,QWORD PTR [rsp+0x38]
    0x2175647: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x217564c: cmp    eax,0xffffffff
    0x217564f: jne    217566b
    0x2175651: mov    esi,0x2
    0x2175656: mov    rdi,rbp
    0x2175659: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x217565e: mov    rdi,QWORD PTR [rsp+0x18]
    0x2175663: mov    rsi,rbp
    0x2175666: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x217566b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175670: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2175675: mov    rdi,rax
    0x2175678: lea    rsi,[rsp+0x28]
    0x217567d: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2175682: test   al,al
    0x2175684: lea    rbp,[rsp+0x20]
    0x2175689: je     21756a5
    0x217568b: mov    esi,0xa
    0x2175690: mov    rdi,rbp
    0x2175693: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175698: mov    rdi,QWORD PTR [rsp+0x18]
    0x217569d: mov    rsi,rbp
    0x21756a0: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21756a5: test   r15b,0x1
    0x21756a9: je     21756c5
    0x21756ab: mov    esi,0x5
    0x21756b0: mov    rdi,rbp
    0x21756b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21756b8: mov    rdi,QWORD PTR [rsp+0x18]
    0x21756bd: mov    rsi,rbp
    0x21756c0: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21756c5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21756ca: mov    rbp,rax
    0x21756cd: mov    rdi,QWORD PTR [rsp+0x8]
    0x21756d2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21756d7: mov    rdi,rbp
    0x21756da: mov    esi,eax
    0x21756dc: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x21756e1: test   al,al
    0x21756e3: je     2175764
    0x21756e5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21756ea: mov    rbp,rax
    0x21756ed: mov    rdi,QWORD PTR [rsp+0x8]
    0x21756f2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21756f7: mov    rdi,rbp
    0x21756fa: mov    esi,eax
    0x21756fc: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2175701: mov    rdi,rax
    0x2175704: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2175709: mov    rdi,rax
    0x217570c: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2175711: cmp    eax,DWORD PTR [r12+0xe8]
    0x2175719: je     2175764
    0x217571b: lea    r15,[rsp+0xa0]
    0x2175723: mov    rdi,r15
    0x2175726: mov    rsi,QWORD PTR [rsp+0x18]
    0x217572b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2175730: lea    rbp,[rsp+0x20]
    0x2175735: mov    rax,QWORD PTR [rip+0x19a4914]        # 3b1a050 <GameCore::PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE-0xe66b8>
    0x217573c: mov    edx,DWORD PTR [rax]
    0x217573e: mov    rcx,QWORD PTR [r12+0xa0]
    0x2175746: mov    r8d,0xffffffff
    0x217574c: mov    rdi,rbp
    0x217574f: mov    rsi,r15
    0x2175752: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2175757: mov    rdi,QWORD PTR [rsp+0x18]
    0x217575c: mov    rsi,rbp
    0x217575f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2175764: mov    rdi,QWORD PTR [r12+0xa0]
    0x217576c: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2175771: mov    rdi,rax
    0x2175774: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x2175779: test   eax,eax
    0x217577b: jle    21757d9
    0x217577d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2175782: mov    rbp,rax
    0x2175785: mov    rdi,QWORD PTR [rsp+0x8]
    0x217578a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x217578f: mov    rdi,rbp
    0x2175792: mov    esi,eax
    0x2175794: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2175799: mov    rdi,rax
    0x217579c: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x21757a1: test   al,al
    0x21757a3: je     21757d9
    0x21757a5: mov    rdi,QWORD PTR [r12+0xa0]
    0x21757ad: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x21757b2: mov    rdi,rax
    0x21757b5: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x21757ba: lea    rbp,[rsp+0x20]
    0x21757bf: add    eax,0x1
    0x21757c2: mov    rdi,rbp
    0x21757c5: mov    esi,eax
    0x21757c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21757cc: mov    rdi,QWORD PTR [rsp+0x18]
    0x21757d1: mov    rsi,rbp
    0x21757d4: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21757d9: lea    rbp,[rsp+0x10]
    0x21757de: add    r13,0xe0
    0x21757e5: cmp    r13,rbx
    0x21757e8: jne    2175225
    0x21757ee: jmp    2175802
    0x21757f0: mov    esi,0x3
    0x21757f5: mov    rdi,rbp
    0x21757f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21757fd: jmp    21755ee
    0x2175802: mov    rdi,QWORD PTR [rsp+0x30]
    0x2175807: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217580c: mov    rbx,rax
    0x217580f: add    r12,0x1e0
    0x2175816: mov    rdi,r12
    0x2175819: call   1e524e0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x217581e: mov    esi,eax
    0x2175820: mov    rdi,rbx
    0x2175823: call   1e20350 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2175828: lea    rdi,[rsp+0x50]
    0x217582d: call   1f82640 <GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis()@plt>
    0x2175832: mov    rdi,r14
    0x2175835: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x217583a: mov    ebp,eax
    0x217583c: mov    eax,ebp
    0x217583e: add    rsp,0xa8
    0x2175845: pop    rbx
    0x2175846: pop    r12
    0x2175848: pop    r13
    0x217584a: pop    r14
    0x217584c: pop    r15
    0x217584e: pop    rbp
    0x217584f: ret
    0x2175850: jmp    2175886
    0x2175852: jmp    2175886
    0x2175854: jmp    2175886
    0x2175856: jmp    2175886
    0x2175858: jmp    2175886
    0x217585a: jmp    2175886
    0x217585c: jmp    2175886
    0x217585e: jmp    2175886
    0x2175860: jmp    2175886
    0x2175862: jmp    2175886
    0x2175864: jmp    2175886
    0x2175866: jmp    2175886
    0x2175868: jmp    2175886
    0x217586a: jmp    2175886
    0x217586c: jmp    2175886
    0x217586e: jmp    2175886
    0x2175870: jmp    2175886
    0x2175872: jmp    2175886
    0x2175874: jmp    2175886
    0x2175876: jmp    2175886
    0x2175878: jmp    2175886
    0x217587a: jmp    2175886
    0x217587c: jmp    2175886
    0x217587e: jmp    2175886
    0x2175880: jmp    2175886
    0x2175882: jmp    2175886
    0x2175884: jmp    2175886
    0x2175886: mov    rbx,rax
    0x2175889: lea    rdi,[rsp+0x50]
    0x217588e: call   1f82640 <GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis()@plt>
    0x2175893: mov    rdi,rbx
    0x2175896: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2174cc0);
}

// Linux XP2 RVA 0x21758a0
void Religious::CalculateMissionaryMoves() {
    if (!m_player) return;
    const auto* playerUnits = m_player->GetUnits();
    if (!playerUnits) return;

    ::Types::Vector<const Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> units;
    units.reserve(playerUnits->GetCount());
    for (auto it = playerUnits->Begin(); it != playerUnits->End(); ++it) {
        const auto& unit = it->second;
        if (unitReligiousStrength(m_player, unit) > 0 || unit.GetActionCharges() > 0) {
            units.push_back(&unit);
        }
    }

    auto& cities = m_conversionInfo.edit();
    const Map::IInstance* map = m_player->game && m_player->game->map
        ? m_player->game->map
        : (Context::Globals::GetContext() ? static_cast<const Map::IInstance*>(Context::Globals::GetMap()) : nullptr);
    const int ownerId = m_player->GetID();

    using GENERALIZEDASSIGNMENT_ALGORITHM::IntVector;
    // Linux XP2 RVA 0x2176330
    auto setup = [](IntVector&) {};

    // Linux XP2 RVA 0x2176440
    auto profit = [this, &units, &cities, ownerId, map](unsigned unitIdx, unsigned cityIdx, int oldCity) -> unsigned {
        const auto* unit = units[unitIdx];
        const auto& city = cities[cityIdx];
        if (unit->GetActionCharges() > 0) {
            if (static_cast<int>(city.CityId.GetOwner()) == ownerId) return 0u;
            const int dist = map ? map->GetPlotDistance(unit->GetLocation(), city.ReachableLocation) : 0;
            return static_cast<unsigned>(city.ConversionScore.AsInt() - dist);
        }
        if (!city.ReachableLocation.IsValid() ||
            (unit->GetReligion().IsNoForeignSpread() && static_cast<int>(city.CityId.GetPlayer()) != ownerId)) {
            return 0u;
        }
        FixedPoint score = city.ConversionScore;
        const int relStr = unitReligiousStrength(m_player, *unit);
        if ((city.CommittedConversionScore + FixedPoint{relStr}) >= city.StrengthNeededForMajority) {
            score *= FixedPoint{3};
        }
        if (oldCity >= 0) {
            score -= FixedPoint{10};
        }
        if (!unitCanAttack(*unit, relStr) && static_cast<int>(city.CityId.GetPlayer()) != ownerId) {
            score -= FixedPoint{10};
        }
        const int dist = map ? map->GetPlotDistance(unit->GetLocation(), city.ReachableLocation) : 0;
        score -= FixedPoint{dist};
        score -= FixedPoint{(dist / 15) * 5};
        return static_cast<unsigned>(score.AsInt());
    };

    // Linux XP2 RVA 0x2176760
    auto weight = [this, &units](unsigned unitIdx, unsigned /*cityIdx*/) -> unsigned {
        return static_cast<unsigned>(unitReligiousStrength(m_player, *units[unitIdx]));
    };

    // Linux XP2 RVA 0x2176850
    auto capacity = [&cities](unsigned cityIdx) -> unsigned {
        const int needed = cities[cityIdx].StrengthNeededForMajority.AsInt();
        const int cap = needed <= 50 ? 100 : needed * 2;
        return static_cast<unsigned>(cap < 501 ? cap : 500);
    };

    // Linux XP2 RVA 0x2176970
    auto assign = [this, &units, &cities](unsigned unitIdx, int newCity, int oldCity, int /*pass*/) -> int {
        const FixedPoint strength{unitReligiousStrength(m_player, *units[unitIdx])};
        if (oldCity >= 0) {
            cities[static_cast<std::size_t>(oldCity)].CommittedConversionScore -= strength;
        }
        cities[static_cast<std::size_t>(newCity)].CommittedConversionScore += strength;
        return -1;
    };

    // Linux XP2 RVA 0x2176b80
    auto singleKnapsack = [&units](IntVector weights, IntVector profits, unsigned cap) -> IntVector {
        struct MissionaryAssignment {
            GameCore::IDType unitId;
            int runningWeight;
            int runningProfit;

            // Linux XP2 RVA 0x2177310
            MissionaryAssignment() noexcept : unitId(UINT32_MAX), runningWeight(0), runningProfit(0) {}

            // Linux XP2 RVA 0x2177500
            MissionaryAssignment operator+(const MissionaryAssignment& rhs) const {
                MissionaryAssignment sum;
                sum.runningWeight = runningWeight + rhs.runningWeight;
                sum.runningProfit = runningProfit + rhs.runningProfit;
                return sum;
            }

            // Linux XP2 RVA 0x2177f80
            bool operator>(const MissionaryAssignment& rhs) const {
                return runningProfit > rhs.runningProfit;
            }
        };
        Values<MissionaryAssignment> items;
        items.resize(units.size());
        for (std::size_t i = 0; i < units.size(); ++i) {
            items[i].unitId = units[i]->GetID();
            items[i].runningWeight = weights[i];
            items[i].runningProfit = profits[i];
        }
        // Linux XP2 RVA 0x21774e0
        auto getWeight = [](const MissionaryAssignment& entry) { return entry.runningWeight; };
        // Linux XP2 RVA 0x2177540
        auto cmpGreater = [](const MissionaryAssignment& a, const MissionaryAssignment& b) { return a > b; };
        auto chosenEnd = BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            items.begin(), items.end(), cap, getWeight, cmpGreater);

        IntVector result(weights.size(), 0);
        int rank = 1;
        for (auto it = items.begin(); it != chosenEnd; ++it) {
            // Linux XP2 RVA 0x21783b0
            auto found = std::find_if(units.begin(), units.end(),
                [id = it->unitId](const Unit::Instance* unit) { return unit->GetID() == id; });
            if (found != units.end()) {
                result[static_cast<unsigned>(found - units.begin())] = rank++;
            }
        }
        return result;
    };

    const IntVector assignments = GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        static_cast<unsigned>(units.size()), static_cast<unsigned>(cities.size()),
        setup, profit, weight, capacity, assign, singleKnapsack, 1u);

    for (unsigned i = 0; i < assignments.size(); ++i) {
        if (assignments[i] >= 0) {
            cities[static_cast<std::size_t>(assignments[i])].AssignedUnits.push_back(units[i]->GetID());
        }
    }
}

// Linux XP2 RVA 0x2175d90
void Religious::PurchaseGreatPeople() {
    if (!m_player || !m_player->game) return;
    if (m_player->game->GetConfiguration(m_player->GetID()).IsHuman()) return;

    const auto* components = m_player->game->components;
    const auto* people = components ? Game::GreatPeople::Get(*components) : nullptr;
    const auto* points = m_player->GetGreatPeoplePoints();
    if (!people || !points) return;

    const int faithYield = faithYieldIndex();
    const FixedPoint balance = playerFaithBalance(m_player);
    const auto* activation = m_player->game->commands ? m_player->game->commands->worlds.great_people : nullptr;

    FixedPoint bestCost{-1};
    int bestPerson = -1;
    std::vector<std::uint32_t> plots;

    const auto evaluateClass = [&](int classIdx) {
        const int person = people->GetAvailablePersonByClass(classIdx);
        if (person == -1) return;
        if (!people->CanPatronizePerson(*points, person, faithYield)) return;
        const FixedPoint cost{people->GetPatronizeCost(*points, person, faithYield)};
        if (!(bestCost < FixedPoint{0}) && !(cost < bestCost)) return;
        if (!(balance > cost)) return;
        plots.clear();
        if (activation) activation->GetActivationPlots(person, m_player->GetID(), plots);
        if (plots.empty()) return;
        bestCost = cost;
        bestPerson = person;
    };

    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions() &&
        Definitions::GetGreatPersonClassDefinitions().GetCount() > 0) {
        for (const auto& def : Definitions::GetGreatPersonClassDefinitions()) {
            if (def) evaluateClass(def->GetCollectionIndex());
        }
    } else {
        for (std::size_t c = 0; c < people->classes.size(); ++c) {
            evaluateClass(static_cast<int>(c));
        }
    }

    if (bestPerson == -1 || !m_player->game->messages) return;
    const auto* ops = m_player->game->messages->FindPlayerOperations(m_player->GetID());
    if (!ops) return;

    namespace pops = Simulation::PlayerOperations;
    Player::Operations::Request request;
    pops::Parameters params{
        {pops::Key::individual, static_cast<pops::Hash>(bestPerson), {}, true},
        {pops::Key::yield, static_cast<pops::Hash>(faithYield), {}, true},
    };
    if (ops->MakeRequest(pops::Operation::patronize_great_person, params, request) &&
        ops->CanStart(request, false)) {
        Messages::PlayerOperation{m_player->GetID(), request}.Execute(*ops);
    }
}

// XP2 pending 0x21760c0
void Religious::LogBeliefAnalyzers() {
    /* XP2 assembly
    0x21760c0: push   rbp
    0x21760c1: push   r15
    0x21760c3: push   r14
    0x21760c5: push   r13
    0x21760c7: push   r12
    0x21760c9: push   rbx
    0x21760ca: sub    rsp,0x18
    0x21760ce: mov    r12,rdi
    0x21760d1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21760d6: mov    rdi,rax
    0x21760d9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21760de: mov    DWORD PTR [rsp+0xc],eax
    0x21760e2: mov    rdi,QWORD PTR [r12+0xa0]
    0x21760ea: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21760ef: mov    DWORD PTR [rsp+0x8],eax
    0x21760f3: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21760f8: mov    rcx,QWORD PTR [rax]
    0x21760fb: mov    esi,0x239efebd
    0x2176100: mov    rdi,rax
    0x2176103: call   QWORD PTR [rcx+0x48]
    0x2176106: mov    r15,rax
    0x2176109: test   r15,r15
    0x217610c: je     21761ab
    0x2176112: add    r12,0x170
    0x2176119: mov    rdi,r12
    0x217611c: call   1f51350 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2176121: mov    rbp,rax
    0x2176124: mov    rdi,r12
    0x2176127: call   1ed54f0 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x217612c: mov    r12,rax
    0x217612f: cmp    rbp,r12
    0x2176132: je     21761ab
    0x2176134: lea    r13,[rsp+0x10]
    0x2176139: nop    DWORD PTR [rax+0x0]
    0x2176140: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2176145: mov    r14,rax
    0x2176148: mov    rdi,rbp
    0x217614b: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2176150: mov    rdi,r14
    0x2176153: mov    esi,eax
    0x2176155: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x217615a: test   rax,rax
    0x217615d: je     21761a2
    0x217615f: mov    rcx,QWORD PTR [r15]
    0x2176162: mov    r14,QWORD PTR [rcx+0x10]
    0x2176166: mov    rdi,rax
    0x2176169: call   1ea0e60 <GameCore::Definition::Belief::GetBeliefType() const@plt>
    0x217616e: mov    rbx,rax
    0x2176171: mov    rdi,r13
    0x2176174: mov    rsi,rbp
    0x2176177: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x217617c: mov    rdi,r13
    0x217617f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2176184: cvtss2sd xmm0,xmm0
    0x2176188: mov    al,0x1
    0x217618a: mov    rdi,r15
    0x217618d: lea    rsi,[rip+0xcb5366]        # 2e2b4fa <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x33a>
    0x2176194: mov    edx,DWORD PTR [rsp+0xc]
    0x2176198: mov    ecx,DWORD PTR [rsp+0x8]
    0x217619c: mov    r8,rbx
    0x217619f: call   r14
    0x21761a2: add    rbp,0x30
    0x21761a6: cmp    r12,rbp
    0x21761a9: jne    2176140
    0x21761ab: add    rsp,0x18
    0x21761af: pop    rbx
    0x21761b0: pop    r12
    0x21761b2: pop    r13
    0x21761b4: pop    r14
    0x21761b6: pop    r15
    0x21761b8: pop    rbp
    0x21761b9: ret
    */
    ::xp2::unimplemented(0x21760c0);
}

// XP2 pending 0x21761c0
void Religious::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    /* XP2 assembly
    0x21761c0: push   r14
    0x21761c2: push   rbx
    0x21761c3: push   rax
    0x21761c4: mov    r14,rsi
    0x21761c7: mov    rbx,rdi
    0x21761ca: call   1f326b0 <GameCore::AI::Religious::InitializeArchive()@plt>
    0x21761cf: mov    QWORD PTR [rbx+0xa0],r14
    0x21761d6: add    rsp,0x8
    0x21761da: pop    rbx
    0x21761db: pop    r14
    0x21761dd: ret
    */
    ::xp2::unimplemented(0x21761c0);
}

// Linux XP2 RVA 0x2183460
FAutoArchive & Religious::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x21d6410
bool Religious::IsReligionComplete() const {
    return m_isReligionComplete.m_value;
}

// Linux XP2 RVA 0x2ca03e0
void Religious::SetFavoredReligion(GameCore::ReligionTypes rel) {
    m_favoredReligion.edit() = rel;
}

} // namespace GameCore::AI

namespace GameCore::AI {

bool Religious::pantheonPending() const { return m_mustFoundPantheon.m_value; }

Religious::Values<FixedPointT<8>>& Religious::yieldPriorityBoosts() { return m_yieldPriorityBoost.m_value; }

} // namespace GameCore::AI
