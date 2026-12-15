#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/Processor.hpp"

#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/Operation/Relations.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Requirements/Player.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include <algorithm>

namespace GameCore::AI {

ActiveOperations::~ActiveOperations() {
    while (!rows.empty()) rows.erase(rows.begin());
}

const Operation::Operation* ActiveOperations::Find(unsigned id) const {
    return RecycledIDContainer<const Operation::Operation>::Find(rows, id);
}

unsigned ActiveOperations::Add(Operation::Operation** out) {
    if (free_slots.empty()) Slots::AddBlock(capacity, free_slots);
    if (free_slots.empty()) return UINT32_MAX;
    const unsigned slot = free_slots.front();
    auto& operation = rows.try_emplace(slot).first->second;
    free_slots.pop_front();
    if (out) *out = &operation;
    generation += Slots::limit;
    return generation | slot;
}

void ActiveOperations::Remove(unsigned id) {
    const unsigned slot = Slots::Slot(id);
    if (rows.erase(slot)) free_slots.push_front(slot);
}

void ActiveOperations::Clear() {
    while (!rows.empty()) rows.erase(rows.begin());
    Slots::ClearFreeSlots(free_slots, capacity);
    generation = 0;
}

void Military::bind(Player::Instance& owner) {
    if (owner.military_ai != this || (m_player && m_player != &owner))
        throw std::invalid_argument("invalid military owner");
    m_player = &owner;
}

Operation::OperationEvaluator& Military::addEvaluator(const Operation::OperationDef& def, PlayerTypes enemy) {
    if (!m_player || !m_player->game) throw std::logic_error("missing military player");
    if (def.OpType >= 0 && std::ssize(m_currentOperationTypes) <= def.OpType) {
        const auto size = unsigned(def.OpType) + 1;
        if (m_allowedOperationTypes.size() < size) GetAllowedOperationTypes().resize(size);
        m_syncArchive.variables[2].dirty = m_syncArchive.variables[3].dirty = true;
        m_perWarOperationTypes.resize(size);
        m_currentOperationTypes.resize(size);
    }
    auto& evaluator = m_opEvaluators.emplace_back(m_player);
    evaluator.Initialize(def, enemy);
    return evaluator;
}

// Bind a configured operation without running strategy selection or allocating a generation.
Operation::Operation& Military::install(unsigned id, Player::Instance& owner) {
    if (id == UINT32_MAX) throw std::invalid_argument("invalid military operation binding");
    bind(owner);
    const auto slot = ActiveOperations::Slots::Slot(id);
    auto& active = m_activeOperations;
    while (active.capacity <= slot) ActiveOperations::Slots::AddBlock(active.capacity, active.free_slots);
    auto [it, inserted] = active.rows.try_emplace(slot);
    if (!inserted) throw std::logic_error("occupied military operation slot");
    std::erase(active.free_slots, slot);
    active.generation = std::max(active.generation, id - slot);
    it->second.m_player = m_player;
    it->second.m_controlId = id;
    return it->second;
}

// Linux XP2 RVA 0x1fe2650
bool Military::CanConstructUnits() const {
    return m_allowUnitConstruction;
}

// Linux XP2 RVA 0x1fe4a80
bool Military::IsOnWarFooting() const {
    return m_onWarFooting;
}

// Linux XP2 RVA 0x206da10
bool Military::HasAnalyzedForces() const { return m_doneOffTurn; }

// Linux XP2 RVA 0x206df40
int Military::GetRegionalStrengthOf(GameCore::PlayerTypes player) const {
    if (m_regionalMilitaryStrength.empty()) return 0; // Host may bind an owner before Military::Initialize.
    return m_regionalMilitaryStrength[static_cast<unsigned>(player)];
}

// Linux XP2 RVA 0x208e930
bool Military::IsPreparingForWarWith(GameCore::PlayerTypes player) const {
    return m_prepareForWarWith[static_cast<unsigned>(player)];
}

// Linux XP2 RVA 0x208e970
const ActiveOperations& Military::GetAllOperations() const { return m_activeOperations; }

// Linux XP2 RVA 0x210f9d0
Military::Preferences& Military::GetScoutUses() {
    m_syncArchive.variables[13].dirty = true;
    return m_scoutUsePreferences.edit();
}

// Linux XP2 RVA 0x21143c0
Military::Limits& Military::GetAllowedOperationTypes() {
    m_syncArchive.variables[1].dirty = true;
    return m_allowedOperationTypes;
}

// Linux XP2 RVA 0x2127f10
FixedPointT<8> Military::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    if (m_pseudoYieldPreferences.empty()) return {};
    return m_pseudoYieldPreferences.at(static_cast<unsigned>(yield));
}

// Linux XP2 RVA 0x2145be0
void Military::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2145be0: push   rbp
    0x2145be1: push   r15
    0x2145be3: push   r14
    0x2145be5: push   r13
    0x2145be7: push   r12
    0x2145be9: push   rbx
    0x2145bea: sub    rsp,0x188
    0x2145bf1: mov    r14,rsi
    0x2145bf4: mov    r15,rdi
    0x2145bf7: mov    BYTE PTR [r15+0x128],0x0
    0x2145bff: mov    rdi,r14
    0x2145c02: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x2145c07: test   al,al
    0x2145c09: je     2145fcb
    0x2145c0f: mov    rdi,r14
    0x2145c12: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x2145c17: mov    ebx,eax
    0x2145c19: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2145c1e: mov    rdi,rax
    0x2145c21: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2145c26: mov    rbp,rax
    0x2145c29: cmp    ebx,0xffffffff
    0x2145c2c: je     2145db6
    0x2145c32: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2145c37: mov    rdi,rax
    0x2145c3a: mov    esi,ebx
    0x2145c3c: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2145c41: mov    rbx,rax
    0x2145c44: mov    rdi,rbx
    0x2145c47: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x2145c4c: mov    QWORD PTR [rsp+0x18],rax
    0x2145c51: mov    rdi,rbp
    0x2145c54: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x2145c59: mov    QWORD PTR [rsp+0x10],rax
    0x2145c5e: lea    rdi,[r15+0x148]
    0x2145c65: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145c6a: mov    r12,rax
    0x2145c6d: mov    rdi,r14
    0x2145c70: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145c75: mov    r13d,eax
    0x2145c78: mov    rdi,r14
    0x2145c7b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145c80: mov    rdi,QWORD PTR [rsp+0x10]
    0x2145c85: mov    rsi,r12
    0x2145c88: mov    r12,QWORD PTR [rsp+0x18]
    0x2145c8d: mov    rdx,r12
    0x2145c90: mov    ecx,r13d
    0x2145c93: mov    r8d,eax
    0x2145c96: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145c9b: mov    rdi,rbp
    0x2145c9e: mov    r13,rbp
    0x2145ca1: mov    QWORD PTR [rsp+0x28],r13
    0x2145ca6: call   1ee0ec0 <GameCore::AI::GlobalAi::GetPerWarOperationsHandler()@plt>
    0x2145cab: mov    QWORD PTR [rsp+0x10],rax
    0x2145cb0: lea    rdi,[r15+0x170]
    0x2145cb7: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145cbc: mov    QWORD PTR [rsp+0x20],rax
    0x2145cc1: mov    rdi,r14
    0x2145cc4: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145cc9: mov    ebp,eax
    0x2145ccb: mov    rdi,r14
    0x2145cce: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145cd3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2145cd8: mov    rsi,QWORD PTR [rsp+0x20]
    0x2145cdd: mov    rdx,r12
    0x2145ce0: mov    ecx,ebp
    0x2145ce2: mov    r8d,eax
    0x2145ce5: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145cea: mov    rdi,r13
    0x2145ced: call   1e6bbe0 <GameCore::AI::GlobalAi::GetUnitPreferenceHandler()@plt>
    0x2145cf2: mov    QWORD PTR [rsp+0x10],rax
    0x2145cf7: lea    rdi,[r15+0x3e0]
    0x2145cfe: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145d03: mov    r13,rax
    0x2145d06: mov    rdi,r14
    0x2145d09: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145d0e: mov    ebp,eax
    0x2145d10: mov    rdi,r14
    0x2145d13: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145d18: mov    rdi,QWORD PTR [rsp+0x10]
    0x2145d1d: mov    rsi,r13
    0x2145d20: mov    rdx,r12
    0x2145d23: mov    ecx,ebp
    0x2145d25: mov    r8d,eax
    0x2145d28: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145d2d: mov    rdi,QWORD PTR [rsp+0x28]
    0x2145d32: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x2145d37: mov    r12,rax
    0x2145d3a: lea    rdi,[r15+0x458]
    0x2145d41: call   1e21170 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::edit()@plt>
    0x2145d46: mov    rdi,rax
    0x2145d49: call   1ec7540 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::edit()@plt>
    0x2145d4e: mov    r13,rax
    0x2145d51: mov    rdi,r14
    0x2145d54: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145d59: mov    ebp,eax
    0x2145d5b: mov    rdi,r14
    0x2145d5e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145d63: mov    rdi,r12
    0x2145d66: mov    rsi,r13
    0x2145d69: mov    rdx,QWORD PTR [rsp+0x18]
    0x2145d6e: mov    ecx,ebp
    0x2145d70: mov    r8d,eax
    0x2145d73: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145d78: lea    r14,[rip+0xce5876]        # 2e2b5f5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x435>
    0x2145d7f: test   rbx,rbx
    0x2145d82: je     2145e86
    0x2145d88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2145d90: mov    rdi,rbx
    0x2145d93: call   1e857b0 <GameCore::Definition::Leader::GetOperationList() const@plt>
    0x2145d98: mov    rdi,rbx
    0x2145d9b: test   rax,rax
    0x2145d9e: jne    2145e7e
    0x2145da4: call   1e6ce50 <GameCore::Definition::Leader::GetInheritLeaderReference() const@plt>
    0x2145da9: mov    rbx,rax
    0x2145dac: test   rbx,rbx
    0x2145daf: jne    2145d90
    0x2145db1: jmp    2145e86
    0x2145db6: lea    rdi,[r15+0x148]
    0x2145dbd: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145dc2: mov    rbx,rax
    0x2145dc5: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2145dca: mov    rdi,rax
    0x2145dcd: call   1f5a900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::GetCount() const@plt>
    0x2145dd2: mov    DWORD PTR [rsp],0x0
    0x2145dd9: mov    rdx,rsp
    0x2145ddc: mov    rdi,rbx
    0x2145ddf: mov    esi,eax
    0x2145de1: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2145de6: lea    rdi,[r15+0x170]
    0x2145ded: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145df2: mov    rbx,rax
    0x2145df5: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2145dfa: mov    rdi,rax
    0x2145dfd: call   1f5a900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::GetCount() const@plt>
    0x2145e02: mov    DWORD PTR [rsp],0x0
    0x2145e09: mov    rdx,rsp
    0x2145e0c: mov    rdi,rbx
    0x2145e0f: mov    esi,eax
    0x2145e11: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2145e16: lea    rdi,[r15+0x3e0]
    0x2145e1d: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145e22: mov    rbx,rax
    0x2145e25: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2145e2a: mov    rdi,rax
    0x2145e2d: call   1f36d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::GetCount() const@plt>
    0x2145e32: mov    ebp,eax
    0x2145e34: mov    r14,rsp
    0x2145e37: xor    esi,esi
    0x2145e39: mov    rdi,r14
    0x2145e3c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145e41: mov    rdi,rbx
    0x2145e44: mov    esi,ebp
    0x2145e46: mov    rdx,r14
    0x2145e49: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145e4e: lea    rdi,[r15+0x458]
    0x2145e55: call   1e21170 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::edit()@plt>
    0x2145e5a: mov    rbx,rax
    0x2145e5d: mov    rbp,rsp
    0x2145e60: xor    esi,esi
    0x2145e62: mov    rdi,rbp
    0x2145e65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145e6a: mov    rdi,rbx
    0x2145e6d: mov    rsi,rbp
    0x2145e70: call   1f0dd00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x2145e75: lea    r14,[rip+0xce5779]        # 2e2b5f5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x435>
    0x2145e7c: jmp    2145e86
    0x2145e7e: call   1e857b0 <GameCore::Definition::Leader::GetOperationList() const@plt>
    0x2145e83: mov    r14,rax
    0x2145e86: lea    rsi,[r15+0x130]
    0x2145e8d: mov    rdi,r14
    0x2145e90: call   1f7e1e0 <GameCore::AI::Operation::Operation::InitializeDefinitionList(char const*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2145e95: lea    rdi,[r15+0x198]
    0x2145e9c: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145ea1: mov    rbx,rax
    0x2145ea4: lea    rdi,[r15+0x158]
    0x2145eab: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2145eb0: mov    DWORD PTR [rsp],0x0
    0x2145eb7: mov    rdx,rsp
    0x2145eba: mov    rdi,rbx
    0x2145ebd: mov    esi,eax
    0x2145ebf: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2145ec4: lea    rdi,[r15+0x408]
    0x2145ecb: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145ed0: mov    rbx,rax
    0x2145ed3: lea    rdi,[r15+0x3f0]
    0x2145eda: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2145edf: mov    ebp,eax
    0x2145ee1: mov    r14,rsp
    0x2145ee4: xor    esi,esi
    0x2145ee6: mov    rdi,r14
    0x2145ee9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145eee: mov    rdi,rbx
    0x2145ef1: mov    esi,ebp
    0x2145ef3: mov    rdx,r14
    0x2145ef6: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145efb: lea    rdi,[r15+0x430]
    0x2145f02: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f07: mov    rbx,rax
    0x2145f0a: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x2145f0f: mov    rdi,rax
    0x2145f12: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x2145f17: mov    ebp,eax
    0x2145f19: mov    r14,rsp
    0x2145f1c: xor    esi,esi
    0x2145f1e: mov    rdi,r14
    0x2145f21: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145f26: mov    rdi,rbx
    0x2145f29: mov    esi,ebp
    0x2145f2b: mov    rdx,r14
    0x2145f2e: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145f33: lea    rdi,[r15+0x5f8]
    0x2145f3a: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f3f: mov    BYTE PTR [rsp],0x0
    0x2145f43: mov    rdx,rsp
    0x2145f46: mov    esi,0x40
    0x2145f4b: mov    rdi,rax
    0x2145f4e: call   1f883a0 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2145f53: lea    rdi,[r15+0x580]
    0x2145f5a: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f5f: mov    BYTE PTR [rsp],0x0
    0x2145f63: mov    rdx,rsp
    0x2145f66: mov    esi,0x40
    0x2145f6b: mov    rdi,rax
    0x2145f6e: call   1f883a0 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2145f73: lea    rdi,[r15+0x500]
    0x2145f7a: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f7f: mov    rbx,rax
    0x2145f82: mov    rbp,rsp
    0x2145f85: xor    esi,esi
    0x2145f87: mov    rdi,rbp
    0x2145f8a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145f8f: mov    esi,0x40
    0x2145f94: mov    rdi,rbx
    0x2145f97: mov    rdx,rbp
    0x2145f9a: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145f9f: lea    rdi,[r15+0x528]
    0x2145fa6: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145fab: mov    rbx,rax
    0x2145fae: mov    rbp,rsp
    0x2145fb1: xor    esi,esi
    0x2145fb3: mov    rdi,rbp
    0x2145fb6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145fbb: mov    esi,0x40
    0x2145fc0: mov    rdi,rbx
    0x2145fc3: mov    rdx,rbp
    0x2145fc6: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145fcb: mov    rdi,QWORD PTR [r15+0x98]
    0x2145fd2: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2145fd7: lea    rbx,[rax+0x1f8]
    0x2145fde: mov    rdx,QWORD PTR [rip+0x19da973]        # 3b20958 <GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19d6c58>
    0x2145fe5: lea    rbp,[rsp+0x150]
    0x2145fed: xor    ecx,ecx
    0x2145fef: mov    rdi,rbp
    0x2145ff2: mov    rsi,r15
    0x2145ff5: call   1efdb70 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2145ffa: mov    rdi,rsp
    0x2145ffd: mov    rsi,rbx
    0x2146000: mov    rdx,rbp
    0x2146003: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2146008: lea    rdi,[r15+0xb8]
    0x214600f: mov    rsi,rsp
    0x2146012: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2146017: mov    rdi,rsp
    0x214601a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x214601f: lea    rdi,[rsp+0x150]
    0x2146027: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x214602c: mov    rdi,QWORD PTR [r15+0x98]
    0x2146033: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2146038: lea    rbx,[rax+0x1e0]
    0x214603f: lea    rbp,[rsp+0x120]
    0x2146047: mov    rdi,rbp
    0x214604a: mov    rsi,r15
    0x214604d: call   214d270 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_3, void>(GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_3)>
    0x2146052: mov    rdi,rsp
    0x2146055: mov    rsi,rbx
    0x2146058: mov    rdx,rbp
    0x214605b: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2146060: lea    rdi,[r15+0xc8]
    0x2146067: mov    rsi,rsp
    0x214606a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214606f: mov    rdi,rsp
    0x2146072: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146077: lea    rdi,[rsp+0x120]
    0x214607f: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2146084: mov    rdi,QWORD PTR [r15+0x98]
    0x214608b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2146090: lea    rbx,[rax+0x258]
    0x2146097: mov    rdx,QWORD PTR [rip+0x19d18d2]        # 3b17970 <GameCore::AI::Military::UpdateOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x19cd870>
    0x214609e: lea    rbp,[rsp+0xf0]
    0x21460a6: xor    ecx,ecx
    0x21460a8: mov    rdi,rbp
    0x21460ab: mov    rsi,r15
    0x21460ae: call   1e1fcb0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Military*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Military::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x21460b3: mov    rdi,rsp
    0x21460b6: mov    rsi,rbx
    0x21460b9: mov    rdx,rbp
    0x21460bc: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x21460c1: lea    rdi,[r15+0xd8]
    0x21460c8: mov    rsi,rsp
    0x21460cb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21460d0: mov    rdi,rsp
    0x21460d3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21460d8: lea    rdi,[rsp+0xf0]
    0x21460e0: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x21460e5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21460ea: mov    rdi,rax
    0x21460ed: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21460f2: lea    rbx,[rax+0x900]
    0x21460f9: lea    rbp,[rsp+0xc0]
    0x2146101: mov    rdi,rbp
    0x2146104: mov    rsi,r15
    0x2146107: call   214d290 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_4, void>(GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_4)>
    0x214610c: mov    rdi,rsp
    0x214610f: mov    rsi,rbx
    0x2146112: mov    rdx,rbp
    0x2146115: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x214611a: lea    rdi,[r15+0xe8]
    0x2146121: mov    rsi,rsp
    0x2146124: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2146129: mov    rdi,rsp
    0x214612c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146131: lea    rdi,[rsp+0xc0]
    0x2146139: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x214613e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2146143: mov    rdi,rax
    0x2146146: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x214614b: lea    rbx,[rax+0x2d0]
    0x2146152: mov    rdx,QWORD PTR [rip+0x19c92f7]        # 3b0f450 <GameCore::AI::Military::OnCityConquered(GameCore::PlayerTypes, GameCore::City::Instance const*)+0x19c63b0>
    0x2146159: lea    rbp,[rsp+0x90]
    0x2146161: xor    ecx,ecx
    0x2146163: mov    rdi,rbp
    0x2146166: mov    rsi,r15
    0x2146169: call   1f7a430 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))@plt>
    0x214616e: mov    rdi,rsp
    0x2146171: mov    rsi,rbx
    0x2146174: mov    rdx,rbp
    0x2146177: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x214617c: lea    rdi,[r15+0xf8]
    0x2146183: mov    rsi,rsp
    0x2146186: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214618b: mov    rdi,rsp
    0x214618e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146193: lea    rdi,[rsp+0x90]
    0x214619b: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x21461a0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21461a5: mov    rdi,rax
    0x21461a8: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21461ad: lea    rbx,[rax+0x1878]
    0x21461b4: mov    rdx,QWORD PTR [rip+0x19dab7d]        # 3b20d38 <GameCore::AI::Military::OnPlayerConnectionChanged(GameCore::PlayerTypes)+0x19d7d48>
    0x21461bb: lea    rbp,[rsp+0x60]
    0x21461c0: xor    ecx,ecx
    0x21461c2: mov    rdi,rbp
    0x21461c5: mov    rsi,r15
    0x21461c8: call   1ef7ce0 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))@plt>
    0x21461cd: mov    rdi,rsp
    0x21461d0: mov    rsi,rbx
    0x21461d3: mov    rdx,rbp
    0x21461d6: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x21461db: lea    rdi,[r15+0x108]
    0x21461e2: mov    rsi,rsp
    0x21461e5: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21461ea: mov    rdi,rsp
    0x21461ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21461f2: lea    rdi,[rsp+0x60]
    0x21461f7: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x21461fc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2146201: mov    rdi,rax
    0x2146204: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2146209: lea    rbx,[rax+0x1890]
    0x2146210: mov    rdx,QWORD PTR [rip+0x19dab21]        # 3b20d38 <GameCore::AI::Military::OnPlayerConnectionChanged(GameCore::PlayerTypes)+0x19d7d48>
    0x2146217: lea    rbp,[rsp+0x30]
    0x214621c: xor    ecx,ecx
    0x214621e: mov    rdi,rbp
    0x2146221: mov    rsi,r15
    0x2146224: call   1ef7ce0 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))@plt>
    0x2146229: mov    rdi,rsp
    0x214622c: mov    rsi,rbx
    0x214622f: mov    rdx,rbp
    0x2146232: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x2146237: add    r15,0x118
    0x214623e: mov    rsi,rsp
    0x2146241: mov    rdi,r15
    0x2146244: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2146249: mov    rdi,rsp
    0x214624c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146251: lea    rdi,[rsp+0x30]
    0x2146256: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x214625b: add    rsp,0x188
    0x2146262: pop    rbx
    0x2146263: pop    r12
    0x2146265: pop    r13
    0x2146267: pop    r14
    0x2146269: pop    r15
    0x214626b: pop    rbp
    0x214626c: ret
    0x214626d: mov    rbx,rax
    0x2146270: mov    rdi,rsp
    0x2146273: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146278: jmp    214627d
    0x214627a: mov    rbx,rax
    0x214627d: lea    rdi,[rsp+0x30]
    0x2146282: jmp    2146299
    0x2146284: mov    rbx,rax
    0x2146287: mov    rdi,rsp
    0x214628a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x214628f: jmp    2146294
    0x2146291: mov    rbx,rax
    0x2146294: lea    rdi,[rsp+0x60]
    0x2146299: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x214629e: mov    rdi,rbx
    0x21462a1: call   1f76d40 <_Unwind_Resume@plt>
    0x21462a6: mov    rbx,rax
    0x21462a9: mov    rdi,rsp
    0x21462ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21462b1: jmp    21462b6
    0x21462b3: mov    rbx,rax
    0x21462b6: lea    rdi,[rsp+0x90]
    0x21462be: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x21462c3: mov    rdi,rbx
    0x21462c6: call   1f76d40 <_Unwind_Resume@plt>
    0x21462cb: mov    rbx,rax
    0x21462ce: mov    rdi,rsp
    0x21462d1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21462d6: jmp    21462db
    0x21462d8: mov    rbx,rax
    0x21462db: lea    rdi,[rsp+0xc0]
    0x21462e3: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x21462e8: mov    rdi,rbx
    0x21462eb: call   1f76d40 <_Unwind_Resume@plt>
    0x21462f0: mov    rbx,rax
    0x21462f3: mov    rdi,rsp
    0x21462f6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21462fb: jmp    2146300
    0x21462fd: mov    rbx,rax
    0x2146300: lea    rdi,[rsp+0xf0]
    0x2146308: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x214630d: mov    rdi,rbx
    0x2146310: call   1f76d40 <_Unwind_Resume@plt>
    0x2146315: mov    rbx,rax
    0x2146318: mov    rdi,rsp
    0x214631b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146320: jmp    2146325
    0x2146322: mov    rbx,rax
    0x2146325: lea    rdi,[rsp+0x120]
    0x214632d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2146332: mov    rdi,rbx
    0x2146335: call   1f76d40 <_Unwind_Resume@plt>
    0x214633a: mov    rbx,rax
    0x214633d: mov    rdi,rsp
    0x2146340: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146345: jmp    214634a
    0x2146347: mov    rbx,rax
    0x214634a: lea    rdi,[rsp+0x150]
    0x2146352: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2146357: mov    rdi,rbx
    0x214635a: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_doneOffTurn = false;
    if (GlobalAi::HasAiPersonality(player)) {
        if (!Context::Globals::GetContext() || !Context::Globals::GetGameplayDatabase())
            throw std::logic_error("military lists require a gameplay database");
        const auto leader = GlobalAi::GetLeaderType(player);
        auto& ai = Context::Globals::GetGame()->GetGlobalAi();
        const char* list = "Default_List";
        if (leader != LeaderTypes{-1}) {
            const auto* row = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader));
            const char* name = row->GetLeaderType();
            const CivilizationTypes civ{player->GetCivilizationType(player->game->config)};
            const HandicapTypes handicap{player->difficulty};
            ai.GetOperationsHandler().ExecuteLeaderQuery(GetAllowedOperationTypes(), name, civ, handicap);
            m_syncArchive.variables[2].dirty = true;
            ai.GetPerWarOperationsHandler().ExecuteLeaderQuery(m_perWarOperationTypes, name, civ, handicap);
            m_syncArchive.variables[10].dirty = true;
            ai.GetUnitPreferenceHandler().ExecuteLeaderQuery(m_defaultUnitPreferences, name, civ, handicap);
            ai.GetScoutUseHandler().ExecuteLeaderQuery(GetScoutUses(), name, civ, handicap);
            for (; row; row = row->GetInheritLeaderReference()) {
                if (const char* inherited = row->GetOperationList()) {
                    list = inherited;
                    break;
                }
            }
        } else {
            GetAllowedOperationTypes().assign(Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
            m_syncArchive.variables[2].dirty = true;
            m_perWarOperationTypes.assign(Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
            m_syncArchive.variables[10].dirty = true;
            m_defaultUnitPreferences.assign(Definitions::GetUnitPromotionClassDefinitions().GetCount(), FixedPoint{0});
            m_syncArchive.variables[13].dirty = true;
            m_scoutUsePreferences.Reset(FixedPoint{0});
        }
        Operation::Operation::InitializeDefinitionList(list, m_allowedOperations);
        m_syncArchive.variables[3].dirty = true;
        m_currentOperationTypes.assign(m_allowedOperationTypes.size(), 0);
        m_syncArchive.variables[11].dirty = true;
        m_modifiedUnitPreferences.assign(m_defaultUnitPreferences.size(), FixedPoint{0});
        m_syncArchive.variables[12].dirty = true;
        m_pseudoYieldPreferences.assign(Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
        m_syncArchive.variables[23].dirty = true;
        m_playerRivals.assign(64, false);
        m_syncArchive.variables[22].dirty = true;
        m_prepareForWarWith.assign(64, false);
        m_syncArchive.variables[19].dirty = true;
        m_levyMilitaryCost.assign(64, FixedPoint{0});
        m_syncArchive.variables[20].dirty = true;
        m_levyMilitaryValue.assign(64, FixedPoint{0});
    }

    // 0x2145fcb is also reached without an AI personality. Only attach the
    // standalone NPC scheduler to supported actors. Major orders stay external.
    m_turnActivateSignal.Unsubscribe();
    m_startNewTurnSignal.Unsubscribe();
    m_offturnProcessingSignal.Unsubscribe();
    const auto& config = player->game->config.GetPlayerConfiguration(player->GetID());
    if (!config.IsMinor() && !player->IsFreeCities(player->game->config) &&
        config.level != Simulation::Initialization::barbarian) return;
    if (auto* control = m_player->ai_control) {
        control->players = m_player->game->player_view.storage;
        control->owner = m_player;
    }
    if (!m_player->player_signals) m_player->player_signals = std::make_unique<Player::Signals>();
    auto& signals = m_player->GetSignals();
    m_turnActivateSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
        DoTurnActivate(Control::ControlPriority{priority}, first);
    });
    // InitializeLists lambda at 0x214d580 clears the per-turn guard.
    m_startNewTurnSignal = signals.start_new_turn.Subscribe([this](Control::ControlPriority) {
        m_doneOffTurn = false;
        return true; // std::function wrapper at 0x214d53a
    });
    m_offturnProcessingSignal = signals.off_turn_processing.Subscribe(Message::Slot(this, &Military::UpdateOffTurn));
}

// Linux XP2 RVA 0x2146360
void Military::InitArchive() {
    /* XP2 assembly
    0x2146360: push   r14
    0x2146362: push   rbx
    0x2146363: push   rax
    0x2146364: mov    rbx,rdi
    0x2146367: mov    rdi,QWORD PTR [rbx+0x98]
    0x214636e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2146373: test   al,al
    0x2146375: je     21463a7
    0x2146377: mov    rdi,QWORD PTR [rbx+0x98]
    0x214637e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2146383: mov    r14,rsp
    0x2146386: xor    edx,edx
    0x2146388: mov    ecx,0x37
    0x214638d: mov    rdi,r14
    0x2146390: mov    esi,eax
    0x2146392: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2146397: mov    rdi,r14
    0x214639a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x214639f: mov    rdi,rbx
    0x21463a2: mov    rsi,rax
    0x21463a5: jmp    21463af
    0x21463a7: mov    esi,0xffffffff
    0x21463ac: mov    rdi,rbx
    0x21463af: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21463b4: mov    rdi,rbx
    0x21463b7: call   1f2dd40 <FAutoArchive::getHeader()@plt>
    0x21463bc: mov    esi,0x4
    0x21463c1: mov    rdi,rax
    0x21463c4: call   1f89570 <FAutoArchiveHeader::SetPriority(unsigned char)@plt>
    0x21463c9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21463ce: mov    rbx,QWORD PTR [rax]
    0x21463d1: lea    rdx,[rip+0xce522c]        # 2e2b604 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x444>
    0x21463d8: lea    r8,[rip+0xce5048]        # 2e2b427 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x267>
    0x21463df: mov    esi,0xad8594cc
    0x21463e4: xor    ecx,ecx
    0x21463e6: mov    rdi,rax
    0x21463e9: call   QWORD PTR [rbx+0x40]
    0x21463ec: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21463f1: mov    rbx,rax
    0x21463f4: mov    rax,QWORD PTR [rbx]
    0x21463f7: mov    r14,QWORD PTR [rax+0x28]
    0x21463fb: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146400: mov    rcx,QWORD PTR [rax]
    0x2146403: mov    esi,0x10b39140
    0x2146408: mov    rdi,rax
    0x214640b: call   QWORD PTR [rcx+0x20]
    0x214640e: movzx  edx,al
    0x2146411: mov    esi,0xad8594cc
    0x2146416: mov    rdi,rbx
    0x2146419: call   r14
    0x214641c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146421: mov    rbx,QWORD PTR [rax]
    0x2146424: lea    rdx,[rip+0xce5219]        # 2e2b644 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x484>
    0x214642b: lea    r8,[rip+0xce5079]        # 2e2b4ab <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x2eb>
    0x2146432: mov    esi,0x54e4b54b
    0x2146437: xor    ecx,ecx
    0x2146439: mov    rdi,rax
    0x214643c: call   QWORD PTR [rbx+0x40]
    0x214643f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146444: mov    rbx,rax
    0x2146447: mov    rax,QWORD PTR [rbx]
    0x214644a: mov    r14,QWORD PTR [rax+0x28]
    0x214644e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146453: mov    rcx,QWORD PTR [rax]
    0x2146456: mov    esi,0x54e4b54b
    0x214645b: mov    rdi,rax
    0x214645e: call   QWORD PTR [rcx+0x20]
    0x2146461: movzx  edx,al
    0x2146464: mov    esi,0x54e4b54b
    0x2146469: mov    rdi,rbx
    0x214646c: call   r14
    0x214646f: add    rsp,0x8
    0x2146473: pop    rbx
    0x2146474: pop    r14
    0x2146476: ret
    */
    if (m_player->IsParticipant()) {
        Player::ComponentID component;
        component.Set(m_player->GetID(), 0, 0x37);
        m_syncArchive.SetID(component.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    m_syncArchive.getHeader().SetPriority(4);
}

// Linux XP2 RVA 0x2146900
Military::Military() {
    m_syncArchive.Register("m_priority", &m_priority);
    m_syncArchive.Register("m_allowedOperationTypes", &m_allowedOperationTypes);
    m_syncArchive.Register("m_perWarOperationTypes", &m_perWarOperationTypes);
    m_syncArchive.Register("m_currentOperationTypes", &m_currentOperationTypes);
    m_syncArchive.Register("m_regionalCombatStrength", &m_regionalCombatStrength);
    m_syncArchive.Register("m_regionalEnemyStrength", &m_regionalEnemyStrength);
    m_syncArchive.Register("m_regionalOtherStrength", &m_regionalOtherStrength);
    m_syncArchive.Register("m_onWarFooting", &m_onWarFooting);
    m_syncArchive.Register("m_turnsCitiesTaken", &m_turnsCitiesTaken);
    m_syncArchive.Register("m_regionalMilitaryStrength", &m_regionalMilitaryStrength);
    m_syncArchive.Register("m_defaultUnitPreferences", &m_defaultUnitPreferences);
    m_syncArchive.Register("m_modifiedUnitPreferences", &m_modifiedUnitPreferences);
    m_syncArchive.Register("m_pseudoYieldPreferences", &m_pseudoYieldPreferences);
    m_syncArchive.Register("m_scoutUsePreferences", &m_scoutUsePreferences);
    m_syncArchive.Register("m_genericUnitPreference", &m_genericUnitPreference);
    m_syncArchive.Register("m_desiredNumExplorers", &m_desiredNumExplorers);
    m_syncArchive.Register("m_desiredNumNavalExplorers", &m_desiredNumNavalExplorers);
    m_syncArchive.Register("m_currentExplorers", &m_currentExplorers);
    m_syncArchive.Register("m_currentNavalExplorers", &m_currentNavalExplorers);
    m_syncArchive.Register("m_levyMilitaryCost", &m_levyMilitaryCost);
    m_syncArchive.Register("m_levyMilitaryValue", &m_levyMilitaryValue);
    m_syncArchive.Register("m_allowUnitConstruction", &m_allowUnitConstruction);
    m_syncArchive.Register("m_prepareForWarWith", &m_prepareForWarWith);
    m_syncArchive.Register("m_playerRivals", &m_playerRivals);
    m_syncArchive.Register("m_mostDesiredTech", &m_mostDesiredTech);
}

// Linux XP2 RVA 0x2147540
Military::~Military() = default;

// Linux XP2 RVA 0x2147700
void Military::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    InitArchive();
    InitializeLists(m_player);
    m_activeOperations.Clear();
    m_opEvaluators.clear();
    m_syncArchive.variables[9].dirty = true;
    m_regionalMilitaryStrength.assign(64, 0);
    m_syncArchive.variables[8].dirty = true;
    m_turnsCitiesTaken.clear();
    auto assign = [this](unsigned field, auto& destination, auto value) {
        m_syncArchive.variables[field].dirty = true;
        destination = value;
    };
    assign(4, m_regionalCombatStrength, 0);
    assign(5, m_regionalEnemyStrength, 0);
    assign(6, m_regionalOtherStrength, 0);
    assign(7, m_onWarFooting, false);
    assign(14, m_genericUnitPreference, FixedPoint{0});
    assign(15, m_desiredNumExplorers, 0);
    assign(16, m_desiredNumNavalExplorers, int(player->game->config.GetPlayerConfiguration(player->GetID()).IsMajor()));
    assign(17, m_currentExplorers, 0);
    assign(18, m_currentNavalExplorers, 0);
    assign(21, m_allowUnitConstruction, true);
    assign(24, m_mostDesiredTech, TechTypes{-1});
}

// Linux XP2 RVA 0x2147880
void Military::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    for (auto& [slot, operation] : m_activeOperations.rows) operation.Uninitialize();
    m_activeOperations.Clear();
    m_opEvaluators.clear();
    GetAllowedOperationTypes().clear();
    m_syncArchive.variables[2].dirty = true;
    m_perWarOperationTypes.clear();
    m_syncArchive.variables[3].dirty = true;
    m_currentOperationTypes.clear();
    if (!m_player) return;
    m_turnActivateSignal.Unsubscribe();
    m_startNewTurnSignal.Unsubscribe();
    m_offturnProcessingSignal.Unsubscribe();
    m_playerDiedSignal.Unsubscribe();
    m_cityConqueredSignal.Unsubscribe();
    m_connectionSignal.Unsubscribe();
    m_disconnectionSignal.Unsubscribe();
}

// Linux XP2 RVA 0x2147a50
GameCore::AI::Operation::Operation * Military::StartMilitaryOperation(unsigned int opHash, Simulation::PlotCoord target, bool allowInvalidStart) {
    auto& game = *m_player->game;
    if (Simulation::Requirements::PlayerView{*m_player}.IsHuman(game.config)) return nullptr;

    const auto* diplomacy = m_player->GetDiplomacy();
    const auto* relations = Simulation::Diplomacy::operationRelations(game);
    const int wars = diplomacy && relations ? diplomacy->NumMajorCivWars(*relations) : 0;
    const auto* plot = game.map ? game.map->GetPlot(target) : nullptr;
    const PlayerTypes owner{plot && game.map_instance
        ? game.map_instance->build.yields.plots.at(plot->index).GetOwner() : -1};

    for (auto& evaluator : m_opEvaluators) {
        const auto running = evaluator.GetRunningOperation();
        const auto* active = m_activeOperations.Find(running);
        // A completed backup search still reserves its evaluator until reset.
        if (!active && running != UINT32_MAX) continue;
        const auto* def = evaluator.GetOp();
        if (!def || static_cast<unsigned>(def->NameHash) != opHash) continue;
        const auto enemy = evaluator.GetEnemy();
        if (active || (enemy != PlayerTypes{-1} && enemy != owner)) continue;
        if (!allowInvalidStart && !evaluator.IsValid()) continue;

        const int type = def->OpType;
        if (!belowOperationLimit(type, wars)) return nullptr;

        Operation::Operation* operation = nullptr;
        const unsigned id = m_activeOperations.Add(&operation);
        if (!operation || !operation->Initialize(m_player, id, *def, PlayerTypes{-1},
                target.IsValid() ? target : evaluator.GetTarget(), evaluator.GetRally())) {
            m_activeOperations.Remove(id);
            return nullptr;
        }
        if (type >= 0) {
            m_syncArchive.variables[3].dirty = true;
            ++m_currentOperationTypes[type];
        }
        if (allowInvalidStart && !operation->GetTargetPoint().IsValid()) {
            evaluator.SetBackupTargetSearch(operation->GetTargetPoint(), operation->GetCombatStrength(), operation);
            evaluator.Execute(0);
            operation->SetBackupTarget(evaluator);
            operation->SwitchToBackupTarget();
        }
        return operation;
    }
    return nullptr;
}

bool Military::belowOperationLimit(int type, int majorWars) {
    if (type < 0) return true;
    const auto limit = unsigned(m_allowedOperationTypes.at(type)) +
                       unsigned(majorWars) * unsigned(m_perWarOperationTypes.at(type));
    return m_currentOperationTypes.at(type) < static_cast<int>(limit);
}

// Linux XP2 RVA 0x2147d40
Operation::Operation* Military::StartMilitaryOperation(const Operation::OperationDef& op, PlayerTypes enemy,
                                                        const PlotCoord& target, const PlotCoord& rally) {
    const auto& game = *m_player->game;
    const auto& owner = game.GetConfiguration(m_player->GetID());
    if (owner.IsHuman() || owner.IsMajor()) return nullptr;
    const auto* diplomacy = m_player->GetDiplomacy();
    const auto* relations = Simulation::Diplomacy::operationRelations(game);
    const int wars = diplomacy && relations ? diplomacy->NumMajorCivWars(*relations) : 0;
    if (!belowOperationLimit(op.OpType, wars)) return nullptr;

    Operation::Operation* operation = nullptr;
    const unsigned id = m_activeOperations.Add(&operation);
    if (!operation) return nullptr;
    operation->Initialize(m_player, id, op, enemy, target, rally);
    if (op.OpType >= 0) {
        m_syncArchive.variables[3].dirty = true;
        ++m_currentOperationTypes[op.OpType];
    }
    return operation;
}

// XP2 pending 0x2147e70
GameCore::AI::Operation::Operation * Military::StartEmergencyOperation(unsigned int operationTypeHash, const String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x2147e70: push   rbp
    0x2147e71: push   r15
    0x2147e73: push   r14
    0x2147e75: push   r13
    0x2147e77: push   r12
    0x2147e79: push   rbx
    0x2147e7a: sub    rsp,0x128
    0x2147e81: mov    r14,r9
    0x2147e84: mov    rbp,r8
    0x2147e87: mov    ebx,ecx
    0x2147e89: mov    r13,rdx
    0x2147e8c: mov    r15d,esi
    0x2147e8f: mov    r12,rdi
    0x2147e92: mov    rdi,QWORD PTR [r12+0x98]
    0x2147e9a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2147e9f: test   al,al
    0x2147ea1: je     2147eaa
    0x2147ea3: xor    eax,eax
    0x2147ea5: jmp    2148212
    0x2147eaa: mov    QWORD PTR [rsp+0x38],r14
    0x2147eaf: lea    r14,[rsp+0x40]
    0x2147eb4: mov    rdi,r14
    0x2147eb7: mov    rsi,rbp
    0x2147eba: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2147ebf: xor    edx,edx
    0x2147ec1: xor    r8d,r8d
    0x2147ec4: mov    rdi,r12
    0x2147ec7: mov    DWORD PTR [rsp+0x1c],ebx
    0x2147ecb: mov    esi,ebx
    0x2147ecd: mov    rcx,r14
    0x2147ed0: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x2147ed5: test   al,al
    0x2147ed7: mov    QWORD PTR [rsp+0x28],rbp
    0x2147edc: je     2147f75
    0x2147ee2: lea    rbx,[r12+0x1c0]
    0x2147eea: mov    rdi,rbx
    0x2147eed: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2147ef2: mov    QWORD PTR [rsp+0x48],rax
    0x2147ef7: mov    rdi,rbx
    0x2147efa: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x2147eff: mov    QWORD PTR [rsp+0x8],rax
    0x2147f04: lea    rdi,[rsp+0x48]
    0x2147f09: lea    rsi,[rsp+0x8]
    0x2147f0e: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2147f13: test   al,al
    0x2147f15: je     2147f70
    0x2147f17: lea    rbp,[rsp+0x48]
    0x2147f1c: lea    r14,[rsp+0x8]
    0x2147f21: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2147f30: mov    rdi,rbp
    0x2147f33: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2147f38: mov    rbx,rax
    0x2147f3b: mov    rdi,rbx
    0x2147f3e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x2147f43: test   al,al
    0x2147f45: je     2147f59
    0x2147f47: mov    rdi,rbx
    0x2147f4a: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x2147f4f: cmp    eax,DWORD PTR [rsp+0x1c]
    0x2147f53: je     2148224
    0x2147f59: mov    rdi,rbp
    0x2147f5c: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2147f61: mov    rdi,rbp
    0x2147f64: mov    rsi,r14
    0x2147f67: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2147f6c: test   al,al
    0x2147f6e: jne    2147f30
    0x2147f70: mov    rbp,QWORD PTR [rsp+0x28]
    0x2147f75: mov    rdi,QWORD PTR [r12+0x98]
    0x2147f7d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2147f82: mov    rdi,rax
    0x2147f85: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x2147f8a: mov    DWORD PTR [rsp+0x18],eax
    0x2147f8e: mov    rdi,rbp
    0x2147f91: call   1f66370 <GameCore::City::CManager::GetCityAt(GameCore::PlotCoord const&)@plt>
    0x2147f96: mov    QWORD PTR [rsp+0x30],rax
    0x2147f9b: mov    rbp,r12
    0x2147f9e: lea    rbx,[r12+0x130]
    0x2147fa6: mov    rdi,rbx
    0x2147fa9: call   1f23ad0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2147fae: mov    r14,rax
    0x2147fb1: mov    rdi,rbx
    0x2147fb4: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2147fb9: mov    r12,rax
    0x2147fbc: cmp    r14,r12
    0x2147fbf: je     2148204
    0x2147fc5: xor    eax,eax
    0x2147fc7: mov    QWORD PTR [rsp+0x10],rax
    0x2147fcc: mov    ebx,0xffffffff
    0x2147fd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2147fe0: cmp    DWORD PTR [r14+0x24],r15d
    0x2147fe4: jne    21480c0
    0x2147fea: lea    rdi,[r14+0x8]
    0x2147fee: mov    rsi,r13
    0x2147ff1: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2147ff6: test   al,al
    0x2147ff8: je     21480c0
    0x2147ffe: cmp    BYTE PTR [r14+0x79],0x0
    0x2148003: je     2148025
    0x2148005: mov    rdi,QWORD PTR [rbp+0x98]
    0x214800c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2148011: mov    rdi,rax
    0x2148014: mov    esi,DWORD PTR [rsp+0x1c]
    0x2148018: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x214801d: test   al,al
    0x214801f: je     21480c0
    0x2148025: cmp    BYTE PTR [r14+0x7a],0x0
    0x214802a: je     2148044
    0x214802c: mov    rdi,QWORD PTR [rbp+0x98]
    0x2148033: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x2148038: mov    rdi,rax
    0x214803b: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x2148040: test   eax,eax
    0x2148042: jle    21480c0
    0x2148044: cmp    QWORD PTR [rsp+0x30],0x0
    0x214804a: je     214806a
    0x214804c: mov    rdi,QWORD PTR [rsp+0x30]
    0x2148051: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x2148056: mov    rdi,rax
    0x2148059: call   1f4cc70 <GameCore::District::Instance::HasWalls() const@plt>
    0x214805e: cmp    DWORD PTR [r14+0x2c],0x0
    0x2148063: setne  cl
    0x2148066: xor    cl,al
    0x2148068: jne    21480c0
    0x214806a: cmp    QWORD PTR [rsp+0x10],0x0
    0x2148070: je     214809c
    0x2148072: mov    eax,DWORD PTR [r14+0x7c]
    0x2148076: cmp    DWORD PTR [rsp+0x18],eax
    0x214807a: jge    2148092
    0x214807c: test   ebx,ebx
    0x214807e: js     21480c0
    0x2148080: cmp    DWORD PTR [rsp+0x18],eax
    0x2148084: jge    21480c0
    0x2148086: mov    rcx,QWORD PTR [rsp+0x10]
    0x214808b: cmp    eax,DWORD PTR [rcx+0x7c]
    0x214808e: jl     214809c
    0x2148090: jmp    21480c0
    0x2148092: mov    rcx,QWORD PTR [rsp+0x10]
    0x2148097: cmp    eax,DWORD PTR [rcx+0x7c]
    0x214809a: jle    21480c0
    0x214809c: mov    ebx,DWORD PTR [r14+0x7c]
    0x21480a0: cmp    DWORD PTR [rsp+0x18],ebx
    0x21480a4: mov    eax,0xffffffff
    0x21480a9: cmovge ebx,eax
    0x21480ac: mov    rax,r14
    0x21480af: mov    QWORD PTR [rsp+0x10],rax
    0x21480b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21480c0: sub    r14,0xffffffffffffff80
    0x21480c4: cmp    r12,r14
    0x21480c7: jne    2147fe0
    0x21480cd: mov    QWORD PTR [rsp+0x8],0x0
    0x21480d6: cmp    QWORD PTR [rsp+0x10],0x0
    0x21480dc: mov    r14,rbp
    0x21480df: je     214820d
    0x21480e5: lea    rsi,[rsp+0x8]
    0x21480ea: lea    rdi,[r14+0x1c0]
    0x21480f1: call   1e7b650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Add(GameCore::AI::Operation::Operation**)@plt>
    0x21480f6: mov    rdi,QWORD PTR [rsp+0x8]
    0x21480fb: test   rdi,rdi
    0x21480fe: je     214820d
    0x2148104: mov    rsi,QWORD PTR [r14+0x98]
    0x214810b: mov    rcx,QWORD PTR [rsp+0x38]
    0x2148110: mov    QWORD PTR [rsp],rcx
    0x2148114: mov    edx,eax
    0x2148116: mov    rcx,QWORD PTR [rsp+0x10]
    0x214811b: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2148120: mov    r9,QWORD PTR [rsp+0x28]
    0x2148125: call   1e0cfa0 <GameCore::AI::Operation::Operation::Initialize(GameCore::Player::Instance*, unsigned int, GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x214812a: mov    rdi,QWORD PTR [rsp+0x8]
    0x214812f: mov    esi,0x1
    0x2148134: call   1f66f00 <GameCore::AI::Operation::Operation::SetIsEmergency(bool)@plt>
    0x2148139: mov    rdi,QWORD PTR [r14+0x98]
    0x2148140: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2148145: mov    rbx,rax
    0x2148148: mov    rdi,QWORD PTR [rsp+0x8]
    0x214814d: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x2148152: mov    rdi,rbx
    0x2148155: mov    esi,eax
    0x2148157: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x214815c: mov    rbp,rax
    0x214815f: test   rbp,rbp
    0x2148162: je     21481d4
    0x2148164: lea    rbx,[rsp+0x48]
    0x2148169: mov    rdi,rbx
    0x214816c: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x2148171: mov    DWORD PTR [rsp+0x50],0x3e8
    0x2148179: mov    rdi,rbp
    0x214817c: mov    rsi,rbx
    0x214817f: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x2148184: lea    rsi,[rip+0xce3350]        # 2e2b4db <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x31b>
    0x214818b: lea    rdi,[rsp+0x20]
    0x2148190: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2148195: lea    rsi,[rsp+0x20]
    0x214819a: mov    rdi,rbp
    0x214819d: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21481a2: lea    rdi,[rsp+0x20]
    0x21481a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21481ac: mov    rdi,rbp
    0x21481af: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x21481b4: add    eax,0x1
    0x21481b7: cmp    eax,0x5
    0x21481ba: mov    esi,0x4
    0x21481bf: cmovl  esi,eax
    0x21481c2: mov    rdi,rbp
    0x21481c5: call   1e434b0 <GameCore::AI::BehaviorTree::BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x21481ca: lea    rdi,[rsp+0x48]
    0x21481cf: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21481d4: mov    rax,QWORD PTR [rsp+0x10]
    0x21481d9: cmp    DWORD PTR [rax+0x24],0x0
    0x21481dd: js     214820d
    0x21481df: add    r14,0x198
    0x21481e6: mov    rdi,r14
    0x21481e9: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x21481ee: mov    rcx,QWORD PTR [rsp+0x10]
    0x21481f3: movsxd rsi,DWORD PTR [rcx+0x24]
    0x21481f7: mov    rdi,rax
    0x21481fa: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21481ff: add    DWORD PTR [rax],0x1
    0x2148202: jmp    214820d
    0x2148204: mov    QWORD PTR [rsp+0x8],0x0
    0x214820d: mov    rax,QWORD PTR [rsp+0x8]
    0x2148212: add    rsp,0x128
    0x2148219: pop    rbx
    0x214821a: pop    r12
    0x214821c: pop    r13
    0x214821e: pop    r14
    0x2148220: pop    r15
    0x2148222: pop    rbp
    0x2148223: ret
    0x2148224: mov    rdi,rbx
    0x2148227: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x214822c: mov    rdi,rax
    0x214822f: mov    rsi,QWORD PTR [rsp+0x28]
    0x2148234: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2148239: test   al,al
    0x214823b: je     2147ea3
    0x2148241: mov    esi,0x1
    0x2148246: mov    rdi,rbx
    0x2148249: call   1f66f00 <GameCore::AI::Operation::Operation::SetIsEmergency(bool)@plt>
    0x214824e: mov    rdi,QWORD PTR [r12+0x98]
    0x2148256: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x214825b: mov    rbp,rax
    0x214825e: mov    rdi,rbx
    0x2148261: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x2148266: mov    rdi,rbp
    0x2148269: mov    esi,eax
    0x214826b: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2148270: mov    rbx,rax
    0x2148273: test   rbx,rbx
    0x2148276: je     2147ea3
    0x214827c: lea    rsi,[rip+0xce3258]        # 2e2b4db <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x31b>
    0x2148283: lea    rbp,[rsp+0x20]
    0x2148288: mov    rdi,rbp
    0x214828b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2148290: mov    rdi,rbx
    0x2148293: mov    rsi,rbp
    0x2148296: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x214829b: lea    rdi,[rsp+0x20]
    0x21482a0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21482a5: mov    esi,0x4
    0x21482aa: mov    rdi,rbx
    0x21482ad: call   1e434b0 <GameCore::AI::BehaviorTree::BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x21482b2: jmp    2147ea3
    0x21482b7: mov    rbx,rax
    0x21482ba: lea    rdi,[rsp+0x20]
    0x21482bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21482c4: mov    rdi,rbx
    0x21482c7: call   1f76d40 <_Unwind_Resume@plt>
    0x21482cc: jmp    21482e1
    0x21482ce: jmp    21482e1
    0x21482d0: mov    rbx,rax
    0x21482d3: lea    rdi,[rsp+0x20]
    0x21482d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21482dd: jmp    21482e4
    0x21482df: jmp    21482e1
    0x21482e1: mov    rbx,rax
    0x21482e4: lea    rdi,[rsp+0x48]
    0x21482e9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21482ee: mov    rdi,rbx
    0x21482f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2147e70);
}

// Linux XP2 RVA 0x2148300
bool Military::HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const {
    for (const auto& [slot, operation] : m_activeOperations.rows) {
        if (!operation.IsActive() || operation.GetEnemyPlayer() != player) continue;
        if (mustBeReady && !operation.IsReady()) continue;
        if (!location.IsValid() ||
            m_player->game->map->GetPlotDistance(location, operation.GetTargetPoint()) <= range)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2148410
const GameCore::AI::Operation::Operation * Military::GetOperation(unsigned id) const {
    const auto* operation = m_activeOperations.Find(id);
    return operation && operation->GetControlId() == id ? operation : nullptr;
}

// Linux XP2 RVA 0x2148450
GameCore::AI::Operation::Operation * Military::EditOperation(unsigned id) {
    auto* operation = RecycledIDContainer<Operation::Operation>::Find(m_activeOperations.rows, id);
    return operation && operation->GetControlId() == id ? operation : nullptr;
}

// Linux XP2 RVA 0x2148490
bool Military::IsActivelyTargeting(const GameCore::PlotCoord & location) const {
    for (const auto& [slot, operation] : m_activeOperations.rows)
        if (operation.IsActive() && operation.GetTargetPoint() == location) return true;
    return false;
}

// Linux XP2 RVA 0x2148540
void Military::EndOperationsAgainst(GameCore::PlayerTypes player) {
    for (auto& [slot, operation] : m_activeOperations.rows) {
        if (operation.IsActive() && operation.GetEnemyPlayer() == player)
            operation.Uninitialize();
    }
    m_syncArchive.variables[22].dirty = true;
    m_prepareForWarWith.at(unsigned(player)) = false;
}

// Linux XP2 RVA 0x2148600
void Military::EndNonwarOperations() {
    for (auto& [slot, operation] : m_activeOperations.rows) {
        if (!operation.IsActive()) continue;
        const int enemy = int(operation.GetEnemyPlayer());
        if (enemy == -1 || operation.IsReady()) continue;

        // IsAtWarWith (0x2aa4bb0) checks the opponent slot and life before the relation.
        const auto& game = *m_player->game;
        if (game.GetPlayer(enemy) && game.turn_state(enemy).IsAlive()) {
            const auto* relations = Simulation::Diplomacy::operationRelations(game);
            if (!relations) throw std::logic_error("missing operation diplomacy");
            if (relations->IsAtWar(m_player->GetID(), enemy)) continue;
        }
        if (int(operation.GetOpDef().Priority) <= 3) operation.Uninitialize();
    }
}

// Linux XP2 RVA 0x21486f0
void Military::EndOperation(unsigned id) {
    const auto* operation = GetOperation(id);
    if (!operation) return;
    const int type = operation->GetOpDef().OpType;
    if (type >= 0) {
        m_syncArchive.variables[3].dirty = true;
        --m_currentOperationTypes.at(type);
    }
    m_activeOperations.Remove(id);
}

// Linux XP2 RVA 0x2148770
FixedPointT<8> Military::GetOperationAdvantage(FixedPointT<8> multiplier, const Player::Instance* enemy, FixedPointT<8> enemyStrength) const {
    if (multiplier.raw <= -5 * 256) return FixedPointT<8>::FromRaw(int(0u - unsigned(enemyStrength.raw)));
    const int own = m_player->GetStats()->GetMaxMeleeStrengthTrained();
    const int other = enemy ? enemy->GetStats()->GetMaxMeleeStrengthTrained() : own;
    return FixedPointT<8>::FromRaw(int(unsigned(multiplier.raw) * unsigned(std::min(own, other))));
}

// Linux XP2 RVA 0x2148880
GameCore::FixedPoint Military::GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const {
    const auto index = static_cast<unsigned>(unitClass);
    if (index >= m_defaultUnitPreferences.size()) return FixedPoint{1};
    const auto base = m_defaultUnitPreferences[index].raw;
    if (!base) return {};
    const auto value = static_cast<int>(static_cast<unsigned>(base) + m_modifiedUnitPreferences.at(index).raw);
    return FixedPoint::FromRaw(std::max(value, FixedPoint::FromFloat(0.1f)));
}

// Linux XP2 RVA 0x2148990
bool Military::NeedsMoreMilitary() const {
    if (!m_player) return false;
    const unsigned own = m_regionalCombatStrength;
    return int(own + 20u) < m_regionalEnemyStrength || int(own + 60u) < m_regionalOtherStrength;
}

// Linux XP2 RVA 0x21489c0
void Military::EvaluateNewOps() {
    m_opEvaluators.clear();
    if (m_currentOperationTypes.empty()) {
        m_syncArchive.variables[3].dirty = true;
        m_currentOperationTypes.assign(Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
    }
    for (auto& [slot, op] : m_activeOperations.rows) {
        if (!op.IsActive()) continue;
        op.ClearBackupTarget();
        auto& evaluator = m_opEvaluators.emplace_back(m_player);
        evaluator.Initialize(op.GetOpDef(), op.GetEnemyPlayer());
        evaluator.SetBackupTargetSearch(op.GetTargetPoint(), op.GetCombatStrength(), &op);
    }

    const auto& game = *m_player->game;
    const int owner = m_player->GetID();
    // Each group reserves a full copy of the list, including uninitialized jobs.
    const auto append = [&](PlayerTypes enemy, const char* kind) {
        const auto first = m_opEvaluators.size();
        m_opEvaluators.insert(m_opEvaluators.end(), m_allowedOperations.size(), Operation::OperationEvaluator(m_player));
        for (unsigned i = 0; i < m_allowedOperations.size(); ++i) {
            const auto& def = m_allowedOperations[i];
            // 0x2148e87 tests the emergency instead of EnemyType only
            // in the final, opponent-free group.
            if (enemy == PlayerTypes{-1} && !def.ActiveEmergency.empty()) {
                const auto* type = Definitions::GetEmergencyAllianceDefinitions().Find(def.ActiveEmergency.c_str());
                if (!type) continue;
                const auto* state = game.player_lifecycle.diplomacy;
                const auto* store = state ? state->emergencies : nullptr;
                if (!store && game.components) {
                    if (const auto* manager = Emergency::Manager::Get(*game.components))
                        store = &manager->congress.emergencies;
                }
                if (!store) throw std::logic_error("missing operation emergency manager");
                if (store->GetPlayersEmergencies(owner, type->GetCollectionIndex()).empty()) continue;
            } else if (def.EnemyType != kind) continue;
            m_opEvaluators[first + i].Initialize(def, enemy);
        }
    };
    for (int other : game.GetAliveIDs()) {
        if (other == owner) continue;
        const auto* relations = Simulation::Diplomacy::operationRelations(game);
        if (!relations) throw std::logic_error("missing operation diplomacy");
        if (relations->IsAtWar(owner, other) || m_prepareForWarWith.at(other) || m_playerRivals.at(other))
            append(PlayerTypes(other), "WAR");
        else if (relations->IsAllied(owner, other) || relations->GetJointWarTarget(owner, other) != -1)
            append(PlayerTypes(other), "ALLY");
    }
    append(PlayerTypes{-1}, "NONE");

    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    Simulation::JobSubmission submission(ai.m_aiJobList);
    for (auto& evaluator : m_opEvaluators) ai.SubmitJob(evaluator, "Op Evaluation");
    ai.RunJobs();
}

// XP2 pending 0x2148ff0
void Military::OnPlayerConnectionChanged(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2148ff0: push   r15
    0x2148ff2: push   r14
    0x2148ff4: push   rbx
    0x2148ff5: sub    rsp,0x10
    0x2148ff9: mov    ebx,esi
    0x2148ffb: mov    r14,rdi
    0x2148ffe: mov    rdi,QWORD PTR [r14+0x98]
    0x2149005: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214900a: cmp    eax,ebx
    0x214900c: jne    214908f
    0x2149012: mov    rdi,QWORD PTR [r14+0x98]
    0x2149019: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x214901e: test   al,al
    0x2149020: je     214908f
    0x2149022: add    r14,0x1c0
    0x2149029: mov    rdi,r14
    0x214902c: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2149031: mov    QWORD PTR [rsp+0x8],rax
    0x2149036: mov    rdi,r14
    0x2149039: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x214903e: mov    QWORD PTR [rsp],rax
    0x2149042: lea    rdi,[rsp+0x8]
    0x2149047: mov    rsi,rsp
    0x214904a: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214904f: test   al,al
    0x2149051: je     2149087
    0x2149053: lea    rbx,[rsp+0x8]
    0x2149058: mov    r15,rsp
    0x214905b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2149060: mov    rdi,rbx
    0x2149063: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2149068: mov    rdi,rax
    0x214906b: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x2149070: mov    rdi,rbx
    0x2149073: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2149078: mov    rdi,rbx
    0x214907b: mov    rsi,r15
    0x214907e: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2149083: test   al,al
    0x2149085: jne    2149060
    0x2149087: mov    rdi,r14
    0x214908a: call   1ec5130 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Clear()@plt>
    0x214908f: add    rsp,0x10
    0x2149093: pop    rbx
    0x2149094: pop    r14
    0x2149096: pop    r15
    0x2149098: ret
    */
    xp2::unimplemented(0x2148ff0);
}

// XP2 pending 0x21490a0
void Military::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x21490a0: push   rbp
    0x21490a1: push   rbx
    0x21490a2: push   rax
    0x21490a3: mov    ebp,esi
    0x21490a5: mov    rbx,rdi
    0x21490a8: mov    rdi,QWORD PTR [rbx+0x98]
    0x21490af: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21490b4: cmp    eax,ebp
    0x21490b6: jne    21490e8
    0x21490b8: add    rbx,0x280
    0x21490bf: mov    rdi,rbx
    0x21490c2: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x21490c7: mov    rbx,rax
    0x21490ca: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21490cf: mov    rdi,rax
    0x21490d2: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21490d7: mov    DWORD PTR [rsp+0x4],eax
    0x21490db: lea    rsi,[rsp+0x4]
    0x21490e0: mov    rdi,rbx
    0x21490e3: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x21490e8: add    rsp,0x8
    0x21490ec: pop    rbx
    0x21490ed: pop    rbp
    0x21490ee: ret
    */
    xp2::unimplemented(0x21490a0);
}

// Linux XP2 RVA 0x21490f0
void Military::WarUpdateOps() {
    for (auto& [slot, operation] : m_activeOperations.rows) {
        if (!operation.IsActive()) continue;
        operation.UpdateEnemyInfo();
        operation.UpdateUnits(false, true);
    }
}

// Linux XP2 RVA 0x2149190
void Military::UpdateOps() {
    const auto& game = *m_player->game;
    const int owner = m_player->GetID();
    const auto* diplomacy = m_player->GetDiplomacy();
    const auto* relations = Simulation::Diplomacy::operationRelations(game);
    const int wars = diplomacy && relations ? diplomacy->NumMajorCivWars(*relations) : 0;
    const Operation::OperationEvaluator* best = nullptr;
    for (const auto& evaluator : m_opEvaluators) {
        if (!evaluator.IsValid()) continue;
        auto* running = RecycledIDContainer<Operation::Operation>::Find(
            m_activeOperations.rows, evaluator.GetRunningOperation());
        if (running) {
            running->SetBackupTarget(evaluator);
            continue;
        }
        const auto& def = *evaluator.GetOp();
        if (!def.SelfStart) continue;
        if (best) {
            const auto priority = best->GetOp()->Priority;
            if (def.Priority < priority ||
                (def.Priority == priority && !(evaluator.GetOdds() > best->GetOdds()))) continue;
        }
        const int enemy = int(evaluator.GetEnemy());
        if (wars && enemy != -1 && !relations->IsAtWar(owner, enemy) &&
            !m_playerRivals.at(enemy) && game.IsMajor(enemy)) continue;
        if (belowOperationLimit(def.OpType, wars)) best = &evaluator;
    }

    // Selection uses the prior counts. Only after selection do inactive slots
    // retire and the survivors contribute to the second quota check at start.
    m_syncArchive.variables[3].dirty = true;
    std::fill(m_currentOperationTypes.begin(), m_currentOperationTypes.end(), 0);
    auto& rows = m_activeOperations.rows;
    for (auto it = rows.begin(); it != rows.end();) {
        auto& operation = (it++)->second;
        if (!operation.IsActive()) m_activeOperations.Remove(operation.GetControlId());
    }
    for (auto& [slot, operation] : rows) {
        const int type = operation.GetOpDef().OpType;
        if (type >= 0) ++m_currentOperationTypes.at(type);
        operation.UpdateEnemyInfo();
        operation.UpdateUnits(false, true);
    }
    if (!best || game.GetConfiguration(owner).IsHuman()) return;
    auto* operation = StartMilitaryOperation(*best->GetOp(), best->GetEnemy(), best->GetTarget(), best->GetRally());
    if (!operation) return;
    auto* tree = m_player->GetBehaviorTreeManager().FindById(operation->GetTreeManagerId());
    if (!tree) return;
    GameModifierAnalysis trigger;
    trigger.Count = best->Value().AsInt();
    tree->AssignTrigger(trigger);
    tree->ChangeOwnerName("Military Op");
}

// Linux XP2 RVA 0x2149ac0
void Military::UpgradeUnits() {
    FixedPoint best{0};
    Unit::Instance* candidate = nullptr;
    auto& game = *m_player->game;
    auto* units = m_player->EditUnits();
    if (!units) throw std::logic_error("missing military unit roster");
    for (auto& [id, unit] : units->units) {
        if (unit.operations.IsDelayedDeath() || !unit.GetLocation().IsValid()) continue;
        const auto* upgrades = game.components ? Unit::Upgrade::Manager::Get(*game.components) : nullptr;
        if (!upgrades) throw std::logic_error("missing unit upgrade manager");
        const int target = upgrades->GetUpgradeUnitType(&unit);
        if (target == -1) continue;
        if (!m_player->grand_strategic_ai) throw std::logic_error("missing military upgrade efficiencies");
        const auto& production = m_player->GetGrandStrategicAI().GetUnitProduction();
        const auto next = production.GetUnitEfficiency(UnitTypes{target});
        const auto current = production.GetUnitEfficiency(UnitTypes{unit.GetType()});
        const auto gain = FixedPoint::FromRaw(int(unsigned(next.raw) - unsigned(current.raw)));
        if (gain.raw <= best.raw || !upgrades->CanUpgrade(&unit, false, nullptr)) continue;
        const FixedPoint cost{upgrades->GetUpgradeCost(&unit)};
        if (!m_player->GetCityManager()) throw std::logic_error("missing military upgrade budget");
        if (!m_player->GetEconomicAI().CanAfford(cost, Economic::SAVINGS_TYPE::PURCHASE_SAVING, FixedPoint{0.5f}))
            continue;
        best = gain;
        candidate = &unit;
    }
    if (candidate && !game.config.GetPlayerConfiguration(m_player->GetID()).IsHuman())
        m_player->GetEconomicAI().TryUpgradeUnit(candidate);
}

// Linux XP2 RVA 0x2149d00
void Military::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority || !firstActivation) return;
    UpdateOps();
    UpgradeUnits();
    // Stock emergency invitees are living majors. Neither the target nor an
    // uninvolved NPC can start an emergency operation at 0x2149eee.
    auto& game = *m_player->game;
    const auto& owner = game.config.GetPlayerConfiguration(m_player->GetID());
    if (owner.IsHuman() || owner.IsMajor()) return;

    // Reacquire the roster after upgrades. XP2 also visits delayed deaths.
    auto& roster = *m_player->EditUnits();
    if (!roster.grants || !roster.grants->experience) return;
    for (auto& [id, unit] : roster.units) {
        if (!Simulation::Fortify::IsCombat(roster.movement.units.at(id))) continue;
        auto& xp = roster.grants->GetExperience(unit);
        if (xp.GetLevel() < 3 || xp.GetVeteranName() != -1 || !unit.veteran_name.empty()) continue;
        auto* names = game.components ? Game::NameManager::Edit(*game.components) : nullptr;
        if (!names) throw std::logic_error("missing military veteran name manager");
        names->NameUnnamedVeteran(xp);
    }
}

// Linux XP2 RVA 0x214a100
GameCore::AI::OffTurnProcessingStatus Military::UpdateOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn || !m_player->GetGrandStrategicAI().IsDoneOffTurn())
        return OffTurnProcessingStatus::NOT_PROCESSED;
    const auto& game = *m_player->game;
    const int owner = m_player->GetID();
    if (!m_player->GetCultureAI().HasAnalyzedPolicyTree() && !game.IsBarbarian(owner))
        return OffTurnProcessingStatus::NOT_PROCESSED;

    if (!game.IsBarbarian(owner)) {
        AnalyzeForces();
        AnalyzeDefenses();
    }
    EvaluateNewOps();

    m_syncArchive.variables[20].dirty = true;
    m_levyMilitaryValue.assign(64, FixedPoint{0});
    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int duration = game.grants->AdjustForGameSpeed(Context::Globals::GetParameters()->LEVY_MILITARY_TURN_DURATION());
    for (int minor : game.GetAliveMinorIDs()) {
        const auto* upkeep = m_player->active_upkeep();
        if (!upkeep || !upkeep->levies) throw std::logic_error("missing military levy state");
        const int cost = upkeep->levies->GetLevyMilitaryCost(owner, minor);
        const auto normalized = ValueManager::NormalizeYields(FixedPoint{cost}, YieldTypes{2}, m_player);
        m_syncArchive.variables[19].dirty = true;
        m_levyMilitaryCost.at(minor) = normalized;
        m_levyMilitaryValue.at(minor) = ValueManager::LevyValue(*m_player, PlayerTypes(minor), discount, 0, duration);
    }
    m_doneOffTurn = true;
    return shouldContinue();
}

// Linux XP2 RVA 0x214a360
void Military::AnalyzeForces() {
    const auto* map = Context::Globals::GetMap();
    const auto& strategy = m_player->GetGrandStrategicAI();
    const auto& primary = strategy.GetPrimaryRegions();
    const auto& game = *m_player->game;
    const int owner = m_player->GetID();
    if (game.IsMajor(owner)) throw std::logic_error("major military analysis is external");

    const auto& yields = Definitions::GetPseudoYieldDefinitions();
    auto preference = [&](const char* name) -> FixedPoint& {
        m_syncArchive.variables[12].dirty = true;
        return m_pseudoYieldPreferences.at(yields.FindIndex(name));
    };
    preference("PSEUDOYIELD_UNIT_EXPLORER") = m_desiredNumExplorers - 1 - m_currentExplorers;
    preference("PSEUDOYIELD_UNIT_NAVAL_COMBAT") = m_desiredNumNavalExplorers - 1 - m_currentNavalExplorers;

    const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
    m_syncArchive.variables[6].dirty = m_syncArchive.variables[4].dirty = m_syncArchive.variables[5].dirty = true;
    m_regionalOtherStrength = m_regionalCombatStrength = m_regionalEnemyStrength = 0;
    const auto& definitions = Definitions::GetUnitDefinitions();
    m_syncArchive.variables[24].dirty = true;
    m_mostDesiredTech = TechTypes{-1};
    const auto& production = strategy.GetUnitProduction();
    const auto& stats = *m_player->GetStats();
    const int melee = stats.GetMaxMeleeStrengthTrained();
    const int ranged = stats.GetMaxRangedStrengthTrained(Context::Globals::GetParameters()->COMBAT_MINIMUM_CITY_STRIKE_STRENGTH());
    const int reference = std::max({1, melee, ranged});
    const auto& cities = m_player->GetCities()->GetList();
    const auto strength = [&](unsigned type) {
        const auto& unit = *definitions.At(type);
        const int value = std::max(unit.GetCombat(), unit.GetRangedCombat());
        return int(unsigned(value) + 20u) > reference ? value : 0;
    };

    const auto* relations = Simulation::Diplomacy::operationRelations(game);
    FixedPoint floor{-0.5f};
    CivKnowledge::ArmyInfo army;
    for (int id : game.GetAlive()) {
        if (!game.turn_state(id).IsAlive()) continue;
        m_syncArchive.variables[9].dirty = true;
        auto& regional = m_regionalMilitaryStrength.at(id);
        regional = 0;
        for (auto region : primary) {
            knowledge.GetFullArmyIn(PlayerTypes(id), nullptr, map->GetRegions().Get(int(region)), army, 2);
            for (const auto& row : army)
                regional = int(unsigned(regional) + row.Num * unsigned(strength(unsigned(row.UnitType))));
        }
        if (!relations) throw std::logic_error("missing military diplomacy");
        if (relations->IsAtWar(owner, id) || m_playerRivals.at(id)) {
            if (!game.IsBarbarian(id)) floor.raw += FixedPoint{0.5f}.raw;
            m_regionalEnemyStrength = std::max(m_regionalEnemyStrength, regional);
        } else if (id == owner) {
            m_regionalCombatStrength = regional;
            for (const auto& [slot, city] : cities) {
                const int type = city.GetBuildQueue().GetCurrentProduction(Simulation::ProductionKind::unit);
                if (type != -1)
                    m_regionalCombatStrength = int(unsigned(m_regionalCombatStrength) + unsigned(strength(type)));
            }
        } else {
            if (IsPreparingForWarWith(PlayerTypes(id))) floor.raw += FixedPoint{0.25f}.raw;
            m_regionalOtherStrength = std::max(m_regionalOtherStrength, regional);
        }
    }

    bool threatened = false;
    for (const auto& [slot, city] : cities) threatened |= city.GetCityBuildAI().IsUnderThreat();
    m_syncArchive.variables[7].dirty = true;
    m_onWarFooting = false;
    m_syncArchive.variables[14].dirty = true;
    m_genericUnitPreference = 0;
    auto& combat = preference("PSEUDOYIELD_UNIT_COMBAT");
    combat = 0;
    const int own = m_regionalCombatStrength;
    const int enemy = m_regionalEnemyStrength;
    const int other = m_regionalOtherStrength;
    const int deficit = int(unsigned(cities.size()) * unsigned(reference) - unsigned(own));
    if (enemy > own) {
        combat = float(int(unsigned(enemy) - unsigned(own))) * 0.05f;
    } else if (deficit > 0) {
        combat = deficit / reference;
    } else if (int(unsigned(own) - 20u) > enemy) {
        if (int(unsigned(own) + 60u) < other)
            combat = std::min(float(int(unsigned(other) - unsigned(own) - 60u)) * 0.025f, 2.0f);
        else
            combat = std::min(float(int(unsigned(enemy) - unsigned(std::max(own, int(unsigned(other) - 60u))))) * 0.025f, 3.0f);
    }
    combat.raw = combat.raw < -floor.raw ? 0 : std::max(combat.raw, floor.raw);
    if (!threatened && !IsOnWarFooting()) combat.raw = std::min(combat.raw, FixedPoint{2}.raw);

    unsigned defenders = 0;
    for (const auto& [slot, city] : cities) defenders += city.GetCityBuildAI().DefendersNeeded();
    const auto armyValue = ValueManager::NormalizePseudoYields(
        FixedPoint{1}, PseudoYieldTypes{yields.FindIndex("PSEUDOYIELD_STANDING_ARMY_VALUE")}, m_player, PlayerTypes{-1});
    const auto bonus = (std::int64_t(armyValue.raw) * FixedPoint{int(defenders)}.raw) >> 8;
    combat.raw = int(unsigned(combat.raw) + unsigned(bonus));
    const auto* diplomacy = m_player->GetDiplomacy();
    const int wars = diplomacy && relations ? diplomacy->NumMajorCivWars(*relations) : 0;
    preference("PSEUDOYIELD_NUCLEAR_WEAPON") = float(wars) * 0.5f;

    m_mostDesiredTech = TechTypes{-1};
    FixedPoint best{};
    for (const auto& row : production) {
        if (row.CanBuild || row.EfficiencyAgainstAllEnemies.raw <= best.raw || row.IsNaval) continue;
        const auto* tech = definitions.At(unsigned(row.UnitType))->GetPrereqTechReference();
        if (!tech) continue;
        const auto* upkeep = m_player->active_upkeep();
        const auto* rules = upkeep ? &upkeep->tech_rules : game.grants ? &game.grants->techs : nullptr;
        const auto* techs = m_player->GetTechs();
        if (!rules || !techs) throw std::logic_error("missing military research state");
        if (!techs->CanResearch(*rules, tech->GetCollectionIndex())) continue;
        m_mostDesiredTech = TechTypes(tech->GetCollectionIndex());
        best = row.EfficiencyAgainstAllEnemies;
    }
}

// Linux XP2 RVA 0x214b9a0
void Military::AnalyzeDefenses() {
    using Type = MilitaryDefense::DefenseType;
    const auto find = [&](Type type, IDType id) {
        return std::find_if(m_civDefense.begin(), m_civDefense.end(), [&](const MilitaryDefense& row) {
            return row.IsType(type) && row.GetId() == id;
        });
    };
    for (const auto& [slot, city] : m_player->GetCities()->GetList()) {
        int needed = !city.IsCapital() || city.city.GetPopulation() > 4;
        const auto* districts = city.GetDistricts().production;
        if (!districts) throw std::logic_error("missing city defense districts");
        if (districts->GetNumDistricts(false, false, false, false, false) > 3) ++needed;
        if (!needed) continue;
        auto it = find(Type::CITY, city.GetID());
        if (it == m_civDefense.end()) {
            m_civDefense.emplace_back().Initialize(&city);
            it = std::prev(m_civDefense.end());
        }
        it->SetNeededDefenders(needed);
    }

    const auto& regions = Context::Globals::GetMap()->GetRegions();
    for (auto id : m_player->GetGrandStrategicAI().GetPrimaryRegions()) {
        const auto* region = regions.Get(int(id));
        if (!region) continue;
        for (auto link : *region) {
            if (find(Type::CHOKE, link) != m_civDefense.end()) continue;
            auto& row = m_civDefense.emplace_back();
            row.Initialize(m_player, link);
            row.SetNeededDefenders(0);
        }
    }
}

// XP2 pending 0x214bcd0
void Military::AnalyzeExplorers() {
    /* XP2 assembly
    0x214bcd0: push   rbp
    0x214bcd1: push   r15
    0x214bcd3: push   r14
    0x214bcd5: push   r13
    0x214bcd7: push   r12
    0x214bcd9: push   rbx
    0x214bcda: sub    rsp,0x28
    0x214bcde: mov    r15,rdi
    0x214bce1: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x214bce6: mov    rbp,rax
    0x214bce9: lea    rdi,[rip+0xcdf8ea]        # 2e2b5da <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x41a>
    0x214bcf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214bcf5: mov    DWORD PTR [rsp+0x24],eax
    0x214bcf9: mov    rdi,rbp
    0x214bcfc: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x214bd01: mov    rbx,rax
    0x214bd04: mov    rdi,rbp
    0x214bd07: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x214bd0c: mov    rbp,rax
    0x214bd0f: lea    rax,[rsp+0x24]
    0x214bd14: mov    QWORD PTR [rsp],rax
    0x214bd18: cmp    rbx,rbp
    0x214bd1b: je     214bd50
    0x214bd1d: mov    r14,rsp
    0x214bd20: lea    r12,[rsp+0x8]
    0x214bd25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214bd30: mov    rax,QWORD PTR [rbx]
    0x214bd33: mov    QWORD PTR [rsp+0x8],rax
    0x214bd38: mov    rdi,r14
    0x214bd3b: mov    rsi,r12
    0x214bd3e: call   214d410 <GameCore::AI::Military::AnalyzeExplorers()::$_0::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x214bd43: test   al,al
    0x214bd45: jne    214bd50
    0x214bd47: add    rbx,0x8
    0x214bd4b: cmp    rbp,rbx
    0x214bd4e: jne    214bd30
    0x214bd50: mov    rdi,QWORD PTR [rbx]
    0x214bd53: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x214bd58: mov    r12d,eax
    0x214bd5b: mov    DWORD PTR [rsp],0x0
    0x214bd62: lea    rdi,[r15+0x4d0]
    0x214bd69: mov    rsi,rsp
    0x214bd6c: mov    QWORD PTR [rsp+0x10],rdi
    0x214bd71: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214bd76: mov    DWORD PTR [rsp],0x0
    0x214bd7d: lea    rdi,[r15+0x4e8]
    0x214bd84: mov    rsi,rsp
    0x214bd87: mov    QWORD PTR [rsp+0x18],rdi
    0x214bd8c: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214bd91: mov    rdi,QWORD PTR [r15+0x98]
    0x214bd98: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214bd9d: mov    rdi,rax
    0x214bda0: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x214bda5: mov    QWORD PTR [rsp+0x8],rax
    0x214bdaa: mov    rdi,QWORD PTR [r15+0x98]
    0x214bdb1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214bdb6: mov    rdi,rax
    0x214bdb9: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x214bdbe: mov    QWORD PTR [rsp],rax
    0x214bdc2: lea    rdi,[rsp+0x8]
    0x214bdc7: mov    rsi,rsp
    0x214bdca: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bdcf: test   al,al
    0x214bdd1: je     214beb0
    0x214bdd7: lea    r14,[r15+0x4f8]
    0x214bdde: lea    r13,[r15+0x4e0]
    0x214bde5: lea    rbx,[rsp+0x8]
    0x214bdea: mov    rbp,rsp
    0x214bded: nop    DWORD PTR [rax]
    0x214bdf0: mov    rdi,rbx
    0x214bdf3: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214bdf8: mov    rdi,rax
    0x214bdfb: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214be00: cmp    eax,0x2
    0x214be03: jne    214be7d
    0x214be05: mov    rdi,rbx
    0x214be08: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214be0d: mov    rdi,rax
    0x214be10: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214be15: mov    edi,eax
    0x214be17: mov    esi,r12d
    0x214be1a: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214be1f: test   al,al
    0x214be21: je     214be50
    0x214be23: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214be2a: mov    rax,r14
    0x214be2d: test   rdi,rdi
    0x214be30: je     214be7a
    0x214be32: mov    rax,QWORD PTR [rsp+0x18]
    0x214be37: mov    QWORD PTR [rsp],rax
    0x214be3b: add    rdi,0x38
    0x214be3f: mov    rsi,rbp
    0x214be42: mov    rdx,rbp
    0x214be45: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214be4a: mov    rax,r14
    0x214be4d: jmp    214be7a
    0x214be4f: nop
    0x214be50: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214be57: mov    rax,r13
    0x214be5a: test   rdi,rdi
    0x214be5d: je     214be7a
    0x214be5f: mov    rax,QWORD PTR [rsp+0x10]
    0x214be64: mov    QWORD PTR [rsp],rax
    0x214be68: add    rdi,0x38
    0x214be6c: mov    rsi,rbp
    0x214be6f: mov    rdx,rbp
    0x214be72: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214be77: mov    rax,r13
    0x214be7a: add    DWORD PTR [rax],0x1
    0x214be7d: mov    rdi,rbx
    0x214be80: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214be85: mov    rdi,QWORD PTR [r15+0x98]
    0x214be8c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214be91: mov    rdi,rax
    0x214be94: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x214be99: mov    QWORD PTR [rsp],rax
    0x214be9d: mov    rdi,rbx
    0x214bea0: mov    rsi,rbp
    0x214bea3: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bea8: test   al,al
    0x214beaa: jne    214bdf0
    0x214beb0: mov    rdi,QWORD PTR [r15+0x98]
    0x214beb7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bebc: mov    rdi,rax
    0x214bebf: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x214bec4: mov    QWORD PTR [rsp+0x8],rax
    0x214bec9: mov    rdi,QWORD PTR [r15+0x98]
    0x214bed0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bed5: mov    rdi,rax
    0x214bed8: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x214bedd: mov    QWORD PTR [rsp],rax
    0x214bee1: lea    rdi,[rsp+0x8]
    0x214bee6: mov    rsi,rsp
    0x214bee9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214beee: test   al,al
    0x214bef0: je     214bff3
    0x214bef6: lea    rbp,[rsp+0x8]
    0x214befb: mov    r14,rsp
    0x214befe: xchg   ax,ax
    0x214bf00: mov    rdi,rbp
    0x214bf03: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214bf08: mov    rdi,rax
    0x214bf0b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x214bf10: mov    rbx,rax
    0x214bf13: mov    rdi,rbx
    0x214bf16: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x214bf1b: test   rax,rax
    0x214bf1e: je     214bfc0
    0x214bf24: mov    rdi,rbx
    0x214bf27: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x214bf2c: cmp    DWORD PTR [rax+0x2c],0x0
    0x214bf30: jne    214bfc0
    0x214bf36: mov    rdi,rbx
    0x214bf39: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x214bf3e: mov    rdi,rax
    0x214bf41: call   1eaca10 <GameCore::City::Operations::Build::ClassParameters::GetUnitType() const@plt>
    0x214bf46: mov    ebx,eax
    0x214bf48: mov    esi,0x2
    0x214bf4d: mov    edi,ebx
    0x214bf4f: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214bf54: test   al,al
    0x214bf56: je     214bfc0
    0x214bf58: mov    edi,ebx
    0x214bf5a: mov    esi,r12d
    0x214bf5d: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214bf62: test   al,al
    0x214bf64: je     214bf94
    0x214bf66: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214bf6d: test   rdi,rdi
    0x214bf70: je     214bf8a
    0x214bf72: mov    rax,QWORD PTR [rsp+0x18]
    0x214bf77: mov    QWORD PTR [rsp],rax
    0x214bf7b: add    rdi,0x38
    0x214bf7f: mov    rsi,r14
    0x214bf82: mov    rdx,r14
    0x214bf85: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214bf8a: add    DWORD PTR [r15+0x4f8],0x1
    0x214bf92: jmp    214bfc0
    0x214bf94: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214bf9b: test   rdi,rdi
    0x214bf9e: je     214bfb8
    0x214bfa0: mov    rax,QWORD PTR [rsp+0x10]
    0x214bfa5: mov    QWORD PTR [rsp],rax
    0x214bfa9: add    rdi,0x38
    0x214bfad: mov    rsi,r14
    0x214bfb0: mov    rdx,r14
    0x214bfb3: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214bfb8: add    DWORD PTR [r15+0x4e0],0x1
    0x214bfc0: mov    rdi,rbp
    0x214bfc3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214bfc8: mov    rdi,QWORD PTR [r15+0x98]
    0x214bfcf: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bfd4: mov    rdi,rax
    0x214bfd7: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x214bfdc: mov    QWORD PTR [rsp],rax
    0x214bfe0: mov    rdi,rbp
    0x214bfe3: mov    rsi,r14
    0x214bfe6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bfeb: test   al,al
    0x214bfed: jne    214bf00
    0x214bff3: mov    rdi,QWORD PTR [r15+0x98]
    0x214bffa: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x214bfff: mov    r13,rax
    0x214c002: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214c007: mov    eax,DWORD PTR [r15+0x4b0]
    0x214c00e: cmp    DWORD PTR [r15+0x4e0],eax
    0x214c015: jge    214c2ac
    0x214c01b: mov    rdi,r13
    0x214c01e: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c023: mov    QWORD PTR [rsp+0x8],rax
    0x214c028: mov    rdi,r13
    0x214c02b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c030: mov    QWORD PTR [rsp],rax
    0x214c034: lea    rdi,[rsp+0x8]
    0x214c039: mov    rsi,rsp
    0x214c03c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c041: test   al,al
    0x214c043: je     214c167
    0x214c049: lea    rbp,[rsp+0x8]
    0x214c04e: mov    r14,rsp
    0x214c051: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c060: mov    rdi,rbp
    0x214c063: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c068: mov    rdi,rax
    0x214c06b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c070: cmp    eax,0xffffffff
    0x214c073: jne    214c140
    0x214c079: mov    rdi,rbp
    0x214c07c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c081: mov    rdi,rax
    0x214c084: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c089: cmp    eax,0x2
    0x214c08c: je     214c140
    0x214c092: mov    rdi,rbp
    0x214c095: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c09a: mov    rdi,rax
    0x214c09d: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c0a2: cmp    eax,0x4
    0x214c0a5: je     214c140
    0x214c0ab: mov    rdi,QWORD PTR [r15+0x98]
    0x214c0b2: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214c0b7: mov    rdi,rax
    0x214c0ba: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x214c0bf: mov    rdi,rbp
    0x214c0c2: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c0c7: mov    rdi,rax
    0x214c0ca: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c0cf: mov    esi,0x2
    0x214c0d4: mov    edi,eax
    0x214c0d6: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c0db: test   al,al
    0x214c0dd: je     214c140
    0x214c0df: mov    rdi,rbp
    0x214c0e2: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c0e7: mov    esi,0x2
    0x214c0ec: mov    rdi,rax
    0x214c0ef: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c0f4: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214c0fb: test   rdi,rdi
    0x214c0fe: je     214c118
    0x214c100: mov    rax,QWORD PTR [rsp+0x10]
    0x214c105: mov    QWORD PTR [rsp],rax
    0x214c109: add    rdi,0x38
    0x214c10d: mov    rsi,r14
    0x214c110: mov    rdx,r14
    0x214c113: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c118: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c11f: add    eax,0x1
    0x214c122: mov    DWORD PTR [r15+0x4e0],eax
    0x214c129: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c130: jge    214c167
    0x214c132: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c140: mov    rdi,rbp
    0x214c143: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c148: mov    rdi,r13
    0x214c14b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c150: mov    QWORD PTR [rsp],rax
    0x214c154: mov    rdi,rbp
    0x214c157: mov    rsi,r14
    0x214c15a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c15f: test   al,al
    0x214c161: jne    214c060
    0x214c167: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c16e: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c175: jge    214c3c7
    0x214c17b: mov    rdi,r13
    0x214c17e: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c183: mov    QWORD PTR [rsp+0x8],rax
    0x214c188: mov    rdi,r13
    0x214c18b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c190: mov    QWORD PTR [rsp],rax
    0x214c194: lea    rdi,[rsp+0x8]
    0x214c199: mov    rsi,rsp
    0x214c19c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c1a1: test   al,al
    0x214c1a3: je     214c3c7
    0x214c1a9: lea    rbx,[rsp+0x8]
    0x214c1ae: mov    rbp,rsp
    0x214c1b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c1c0: mov    rdi,rbx
    0x214c1c3: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c1c8: mov    rdi,rax
    0x214c1cb: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c1d0: cmp    eax,0xffffffff
    0x214c1d3: jne    214c280
    0x214c1d9: mov    rdi,rbx
    0x214c1dc: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c1e1: mov    rdi,rax
    0x214c1e4: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c1e9: cmp    eax,0x2
    0x214c1ec: je     214c280
    0x214c1f2: mov    rdi,QWORD PTR [r15+0x98]
    0x214c1f9: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214c1fe: mov    rdi,rax
    0x214c201: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x214c206: mov    rdi,rbx
    0x214c209: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c20e: mov    rdi,rax
    0x214c211: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c216: mov    esi,0x3
    0x214c21b: mov    edi,eax
    0x214c21d: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c222: test   al,al
    0x214c224: je     214c280
    0x214c226: mov    rdi,rbx
    0x214c229: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c22e: mov    esi,0x2
    0x214c233: mov    rdi,rax
    0x214c236: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c23b: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214c242: test   rdi,rdi
    0x214c245: je     214c25f
    0x214c247: mov    rax,QWORD PTR [rsp+0x10]
    0x214c24c: mov    QWORD PTR [rsp],rax
    0x214c250: add    rdi,0x38
    0x214c254: mov    rsi,rbp
    0x214c257: mov    rdx,rbp
    0x214c25a: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c25f: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c266: add    eax,0x1
    0x214c269: mov    DWORD PTR [r15+0x4e0],eax
    0x214c270: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c277: jge    214c3c7
    0x214c27d: nop    DWORD PTR [rax]
    0x214c280: mov    rdi,rbx
    0x214c283: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c288: mov    rdi,r13
    0x214c28b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c290: mov    QWORD PTR [rsp],rax
    0x214c294: mov    rdi,rbx
    0x214c297: mov    rsi,rbp
    0x214c29a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c29f: test   al,al
    0x214c2a1: jne    214c1c0
    0x214c2a7: jmp    214c3c7
    0x214c2ac: jle    214c3c7
    0x214c2b2: mov    rdi,r13
    0x214c2b5: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c2ba: mov    QWORD PTR [rsp+0x8],rax
    0x214c2bf: mov    rdi,r13
    0x214c2c2: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c2c7: mov    QWORD PTR [rsp],rax
    0x214c2cb: lea    rdi,[rsp+0x8]
    0x214c2d0: mov    rsi,rsp
    0x214c2d3: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c2d8: test   al,al
    0x214c2da: je     214c3c7
    0x214c2e0: lea    rbx,[rsp+0x8]
    0x214c2e5: mov    rbp,rsp
    0x214c2e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x214c2f0: mov    rdi,rbx
    0x214c2f3: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c2f8: mov    rdi,rax
    0x214c2fb: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c300: cmp    eax,0xffffffff
    0x214c303: jne    214c3a0
    0x214c309: mov    rdi,rbx
    0x214c30c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c311: mov    rdi,rax
    0x214c314: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c319: cmp    eax,0x2
    0x214c31c: jne    214c3a0
    0x214c322: mov    rdi,rbx
    0x214c325: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c32a: mov    rdi,rax
    0x214c32d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c332: mov    esi,0x3
    0x214c337: mov    edi,eax
    0x214c339: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c33e: test   al,al
    0x214c340: je     214c3a0
    0x214c342: mov    rdi,rbx
    0x214c345: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c34a: mov    esi,0x3
    0x214c34f: mov    rdi,rax
    0x214c352: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c357: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214c35e: test   rdi,rdi
    0x214c361: je     214c37b
    0x214c363: mov    rax,QWORD PTR [rsp+0x10]
    0x214c368: mov    QWORD PTR [rsp],rax
    0x214c36c: add    rdi,0x38
    0x214c370: mov    rsi,rbp
    0x214c373: mov    rdx,rbp
    0x214c376: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c37b: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c382: add    eax,0xffffffff
    0x214c385: mov    DWORD PTR [r15+0x4e0],eax
    0x214c38c: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c393: jle    214c3c7
    0x214c395: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c3a0: mov    rdi,rbx
    0x214c3a3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c3a8: mov    rdi,r13
    0x214c3ab: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c3b0: mov    QWORD PTR [rsp],rax
    0x214c3b4: mov    rdi,rbx
    0x214c3b7: mov    rsi,rbp
    0x214c3ba: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c3bf: test   al,al
    0x214c3c1: jne    214c2f0
    0x214c3c7: mov    eax,DWORD PTR [r15+0x4c8]
    0x214c3ce: cmp    DWORD PTR [r15+0x4f8],eax
    0x214c3d5: jge    214c51c
    0x214c3db: mov    rdi,r13
    0x214c3de: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c3e3: mov    QWORD PTR [rsp+0x8],rax
    0x214c3e8: mov    rdi,r13
    0x214c3eb: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c3f0: mov    QWORD PTR [rsp],rax
    0x214c3f4: lea    rdi,[rsp+0x8]
    0x214c3f9: mov    rsi,rsp
    0x214c3fc: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c401: test   al,al
    0x214c403: je     214c657
    0x214c409: lea    rbx,[rsp+0x8]
    0x214c40e: mov    rbp,rsp
    0x214c411: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c420: mov    rdi,rbx
    0x214c423: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c428: mov    rdi,rax
    0x214c42b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c430: cmp    eax,0xffffffff
    0x214c433: jne    214c4f0
    0x214c439: mov    rdi,rbx
    0x214c43c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c441: mov    rdi,rax
    0x214c444: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c449: cmp    eax,0x2
    0x214c44c: je     214c4f0
    0x214c452: mov    rdi,rbx
    0x214c455: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c45a: mov    rdi,rax
    0x214c45d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c462: mov    esi,0x2
    0x214c467: mov    edi,eax
    0x214c469: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c46e: test   al,al
    0x214c470: je     214c4f0
    0x214c472: mov    rdi,rbx
    0x214c475: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c47a: mov    rdi,rax
    0x214c47d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c482: mov    edi,eax
    0x214c484: mov    esi,r12d
    0x214c487: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c48c: test   al,al
    0x214c48e: je     214c4f0
    0x214c490: mov    rdi,rbx
    0x214c493: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c498: mov    esi,0x2
    0x214c49d: mov    rdi,rax
    0x214c4a0: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c4a5: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214c4ac: test   rdi,rdi
    0x214c4af: je     214c4c9
    0x214c4b1: mov    rax,QWORD PTR [rsp+0x18]
    0x214c4b6: mov    QWORD PTR [rsp],rax
    0x214c4ba: add    rdi,0x38
    0x214c4be: mov    rsi,rbp
    0x214c4c1: mov    rdx,rbp
    0x214c4c4: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c4c9: mov    eax,DWORD PTR [r15+0x4f8]
    0x214c4d0: add    eax,0x1
    0x214c4d3: mov    DWORD PTR [r15+0x4f8],eax
    0x214c4da: cmp    eax,DWORD PTR [r15+0x4c8]
    0x214c4e1: jge    214c657
    0x214c4e7: nop    WORD PTR [rax+rax*1+0x0]
    0x214c4f0: mov    rdi,rbx
    0x214c4f3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c4f8: mov    rdi,r13
    0x214c4fb: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c500: mov    QWORD PTR [rsp],rax
    0x214c504: mov    rdi,rbx
    0x214c507: mov    rsi,rbp
    0x214c50a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c50f: test   al,al
    0x214c511: jne    214c420
    0x214c517: jmp    214c657
    0x214c51c: jle    214c657
    0x214c522: mov    rdi,r13
    0x214c525: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c52a: mov    QWORD PTR [rsp+0x8],rax
    0x214c52f: mov    rdi,r13
    0x214c532: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c537: mov    QWORD PTR [rsp],rax
    0x214c53b: lea    rdi,[rsp+0x8]
    0x214c540: mov    rsi,rsp
    0x214c543: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c548: test   al,al
    0x214c54a: je     214c657
    0x214c550: lea    rbx,[rsp+0x8]
    0x214c555: mov    rbp,rsp
    0x214c558: nop    DWORD PTR [rax+rax*1+0x0]
    0x214c560: mov    rdi,rbx
    0x214c563: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c568: mov    rdi,rax
    0x214c56b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c570: cmp    eax,0xffffffff
    0x214c573: jne    214c630
    0x214c579: mov    rdi,rbx
    0x214c57c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c581: mov    rdi,rax
    0x214c584: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c589: cmp    eax,0x2
    0x214c58c: jne    214c630
    0x214c592: mov    rdi,rbx
    0x214c595: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c59a: mov    rdi,rax
    0x214c59d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c5a2: mov    esi,0x3
    0x214c5a7: mov    edi,eax
    0x214c5a9: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c5ae: test   al,al
    0x214c5b0: je     214c630
    0x214c5b2: mov    rdi,rbx
    0x214c5b5: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c5ba: mov    rdi,rax
    0x214c5bd: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c5c2: mov    edi,eax
    0x214c5c4: mov    esi,r12d
    0x214c5c7: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c5cc: test   al,al
    0x214c5ce: je     214c630
    0x214c5d0: mov    rdi,rbx
    0x214c5d3: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c5d8: mov    esi,0x3
    0x214c5dd: mov    rdi,rax
    0x214c5e0: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c5e5: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214c5ec: test   rdi,rdi
    0x214c5ef: je     214c609
    0x214c5f1: mov    rax,QWORD PTR [rsp+0x18]
    0x214c5f6: mov    QWORD PTR [rsp],rax
    0x214c5fa: add    rdi,0x38
    0x214c5fe: mov    rsi,rbp
    0x214c601: mov    rdx,rbp
    0x214c604: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c609: mov    eax,DWORD PTR [r15+0x4f8]
    0x214c610: add    eax,0xffffffff
    0x214c613: mov    DWORD PTR [r15+0x4f8],eax
    0x214c61a: cmp    eax,DWORD PTR [r15+0x4c8]
    0x214c621: jle    214c657
    0x214c623: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c630: mov    rdi,rbx
    0x214c633: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c638: mov    rdi,r13
    0x214c63b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c640: mov    QWORD PTR [rsp],rax
    0x214c644: mov    rdi,rbx
    0x214c647: mov    rsi,rbp
    0x214c64a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c64f: test   al,al
    0x214c651: jne    214c560
    0x214c657: add    rsp,0x28
    0x214c65b: pop    rbx
    0x214c65c: pop    r12
    0x214c65e: pop    r13
    0x214c660: pop    r14
    0x214c662: pop    r15
    0x214c664: pop    rbp
    0x214c665: ret
    */
    xp2::unimplemented(0x214bcd0);
}

// XP2 pending 0x214c670
GameCore::AI::Operation::Operation * Military::GetOperationForTree(GameCore::IDType treeId) {
    /* XP2 assembly
    0x214c670: push   rbp
    0x214c671: push   r15
    0x214c673: push   r14
    0x214c675: push   rbx
    0x214c676: sub    rsp,0x18
    0x214c67a: mov    r15d,esi
    0x214c67d: mov    rbx,rdi
    0x214c680: cmp    r15d,0xffffffff
    0x214c684: je     214c6ff
    0x214c686: add    rbx,0x1c0
    0x214c68d: mov    rdi,rbx
    0x214c690: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x214c695: mov    QWORD PTR [rsp+0x10],rax
    0x214c69a: mov    rdi,rbx
    0x214c69d: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x214c6a2: mov    QWORD PTR [rsp+0x8],rax
    0x214c6a7: lea    rdi,[rsp+0x10]
    0x214c6ac: lea    rsi,[rsp+0x8]
    0x214c6b1: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214c6b6: test   al,al
    0x214c6b8: je     214c6ff
    0x214c6ba: lea    rbx,[rsp+0x10]
    0x214c6bf: lea    r14,[rsp+0x8]
    0x214c6c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c6d0: mov    rdi,rbx
    0x214c6d3: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x214c6d8: mov    rbp,rax
    0x214c6db: mov    rdi,rbp
    0x214c6de: call   1ef1700 <GameCore::AI::Operation::Operation::GetTreeControlId() const@plt>
    0x214c6e3: cmp    eax,r15d
    0x214c6e6: je     214c701
    0x214c6e8: mov    rdi,rbx
    0x214c6eb: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x214c6f0: mov    rdi,rbx
    0x214c6f3: mov    rsi,r14
    0x214c6f6: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214c6fb: test   al,al
    0x214c6fd: jne    214c6d0
    0x214c6ff: xor    ebp,ebp
    0x214c701: mov    rax,rbp
    0x214c704: add    rsp,0x18
    0x214c708: pop    rbx
    0x214c709: pop    r14
    0x214c70b: pop    r15
    0x214c70d: pop    rbp
    0x214c70e: ret
    */
    xp2::unimplemented(0x214c670);
}

// Linux XP2 RVA 0x214c710
void Military::PrepareForWarWith(GameCore::PlayerTypes player, bool prepare) {
    if (prepare && !m_prepareForWarWith.at(unsigned(player)))
        m_player->game->GetSignals().ai_begin_war_preparation.Emit(*m_player, int(player));
    m_syncArchive.variables[22].dirty = true;
    m_prepareForWarWith.at(unsigned(player)) = prepare;
}

// Linux XP2 RVA 0x214c780
bool Military::HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, int unitRange, GameCore::AI::Operation::OPERATION_POINTS position) const {
    for (const auto& [slot, operation] : GetAllOperations()) {
        if (!operation.IsActive() || operation.GetEnemyPlayer() != player) continue;
        if (mustBeReady && (!operation.IsReady() || !operation.IsWarReady())) continue;
        if (position == Operation::OPERATION_POINTS{-1}) return true;
        for (const auto& team : operation) {
            const auto target = team.GetOpPosition(position);
            for (unsigned id : team) {
                const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(m_player->GetUnits()->units, id);
                if (!unit || unit->operations.IsDelayedDeath()) continue;
                if (m_player->game->map->GetPlotDistance(target, unit->GetLocation()) <= unitRange)
                    return true;
            }
        }
        // XP2 stops after the first matching operation, even when no unit is near the point.
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x214c940
void Military::SetRival(GameCore::PlayerTypes rival) {
    if (rival == PlayerTypes{-1}) return;
    m_syncArchive.variables[23].dirty = true;
    m_playerRivals[unsigned(rival)] = true;
}

// XP2 pending 0x214c970
GameCore::IDType Military::StartScriptedOperationWithTargetAndRally(const char * operationName, GameCore::PlayerTypes enemy, int targetPlotIndex, int rallyPlotIndex) {
    /* XP2 assembly
    0x214c970: push   rbp
    0x214c971: push   r15
    0x214c973: push   r14
    0x214c975: push   r13
    0x214c977: push   r12
    0x214c979: push   rbx
    0x214c97a: sub    rsp,0x148
    0x214c981: mov    r14d,r8d
    0x214c984: mov    ebx,ecx
    0x214c986: mov    QWORD PTR [rsp+0x20],rsi
    0x214c98b: mov    r12,rdi
    0x214c98e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214c993: mov    rcx,QWORD PTR [rax]
    0x214c996: mov    rdi,rax
    0x214c999: mov    esi,ebx
    0x214c99b: call   QWORD PTR [rcx+0x48]
    0x214c99e: test   rax,rax
    0x214c9a1: mov    QWORD PTR [rsp+0x30],rax
    0x214c9a6: je     214c9b7
    0x214c9a8: lea    rdi,[rsp+0x8]
    0x214c9ad: mov    rsi,rax
    0x214c9b0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214c9b5: jmp    214c9c1
    0x214c9b7: lea    rdi,[rsp+0x8]
    0x214c9bc: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214c9c1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214c9c6: mov    rcx,QWORD PTR [rax]
    0x214c9c9: mov    rdi,rax
    0x214c9cc: mov    esi,r14d
    0x214c9cf: call   QWORD PTR [rcx+0x48]
    0x214c9d2: test   rax,rax
    0x214c9d5: je     214c9e6
    0x214c9d7: lea    rdi,[rsp+0x28]
    0x214c9dc: mov    rsi,rax
    0x214c9df: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214c9e4: jmp    214c9f0
    0x214c9e6: lea    rdi,[rsp+0x28]
    0x214c9eb: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214c9f0: mov    rdi,QWORD PTR [r12+0x98]
    0x214c9f8: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x214c9fd: mov    rbp,rax
    0x214ca00: mov    rdi,rbp
    0x214ca03: mov    esi,ebx
    0x214ca05: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214ca0a: test   al,al
    0x214ca0c: je     214ca21
    0x214ca0e: mov    rdi,rbp
    0x214ca11: mov    esi,r14d
    0x214ca14: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214ca19: test   al,al
    0x214ca1b: jne    214cb76
    0x214ca21: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214ca26: mov    rdi,rax
    0x214ca29: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x214ca2e: mov    rdi,rax
    0x214ca31: call   1e8baf0 <GameCore::Map::Instance::EditPlayerVisibility()@plt>
    0x214ca36: mov    r13,rax
    0x214ca39: mov    rdi,QWORD PTR [r12+0x98]
    0x214ca41: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214ca46: mov    r15d,eax
    0x214ca49: mov    DWORD PTR [rsp+0x1c],r14d
    0x214ca4e: lea    r14,[rsp+0x60]
    0x214ca53: mov    rdi,r14
    0x214ca56: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214ca5b: mov    ecx,0x1
    0x214ca60: mov    r8d,0xffffffff
    0x214ca66: mov    r9d,0x0
    0x214ca6c: mov    rdi,r13
    0x214ca6f: mov    esi,r15d
    0x214ca72: mov    edx,ebx
    0x214ca74: mov    r15d,ebx
    0x214ca77: push   r14
    0x214ca79: push   0x1
    0x214ca7b: push   0xffffffffffffffff
    0x214ca7d: push   0x0
    0x214ca7f: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214ca84: add    rsp,0x20
    0x214ca88: mov    rdi,QWORD PTR [r12+0x98]
    0x214ca90: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214ca95: mov    ebx,eax
    0x214ca97: lea    rbp,[rsp+0x58]
    0x214ca9c: mov    rdi,rbp
    0x214ca9f: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214caa4: mov    ecx,0x1
    0x214caa9: mov    r8d,0xffffffff
    0x214caaf: mov    r9d,0x0
    0x214cab5: mov    rdi,r13
    0x214cab8: mov    esi,ebx
    0x214caba: mov    r14d,DWORD PTR [rsp+0x1c]
    0x214cabf: mov    edx,r14d
    0x214cac2: push   rbp
    0x214cac3: push   0x1
    0x214cac5: push   0xffffffffffffffff
    0x214cac7: push   0x0
    0x214cac9: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cace: add    rsp,0x20
    0x214cad2: mov    rdi,QWORD PTR [r12+0x98]
    0x214cada: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x214cadf: mov    esi,0x4
    0x214cae4: mov    rdi,rax
    0x214cae7: call   1fb9088 <GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority)@plt>
    0x214caec: mov    rdi,QWORD PTR [r12+0x98]
    0x214caf4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214caf9: mov    ebx,eax
    0x214cafb: lea    rbp,[rsp+0x50]
    0x214cb00: mov    rdi,rbp
    0x214cb03: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cb08: mov    ecx,0xffffffff
    0x214cb0d: mov    r8d,0xffffffff
    0x214cb13: mov    r9d,0x0
    0x214cb19: mov    rdi,r13
    0x214cb1c: mov    esi,ebx
    0x214cb1e: mov    edx,r15d
    0x214cb21: push   rbp
    0x214cb22: push   0x1
    0x214cb24: push   0xffffffffffffffff
    0x214cb26: push   0x0
    0x214cb28: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cb2d: add    rsp,0x20
    0x214cb31: mov    rdi,QWORD PTR [r12+0x98]
    0x214cb39: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cb3e: mov    ebx,eax
    0x214cb40: lea    rbp,[rsp+0x48]
    0x214cb45: mov    rdi,rbp
    0x214cb48: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cb4d: mov    ecx,0xffffffff
    0x214cb52: mov    r8d,0xffffffff
    0x214cb58: mov    r9d,0x0
    0x214cb5e: mov    rdi,r13
    0x214cb61: mov    esi,ebx
    0x214cb63: mov    edx,r14d
    0x214cb66: push   rbp
    0x214cb67: push   0x1
    0x214cb69: push   0xffffffffffffffff
    0x214cb6b: push   0x0
    0x214cb6d: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cb72: add    rsp,0x20
    0x214cb76: mov    rdi,QWORD PTR [rsp+0x20]
    0x214cb7b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cb80: mov    ebx,eax
    0x214cb82: lea    rbp,[rsp+0x40]
    0x214cb87: lea    rsi,[rsp+0x8]
    0x214cb8c: mov    rdi,rbp
    0x214cb8f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214cb94: mov    ecx,0x1
    0x214cb99: mov    rdi,r12
    0x214cb9c: mov    esi,ebx
    0x214cb9e: mov    rdx,rbp
    0x214cba1: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cba6: mov    rbp,rax
    0x214cba9: test   rbp,rbp
    0x214cbac: jne    214cc03
    0x214cbae: mov    rdi,r12
    0x214cbb1: call   1eaafe0 <GameCore::AI::Military::EvaluateNewOps()@plt>
    0x214cbb6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214cbbb: mov    rdi,rax
    0x214cbbe: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x214cbc3: mov    rdi,rax
    0x214cbc6: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x214cbcb: mov    rdi,QWORD PTR [rsp+0x20]
    0x214cbd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cbd5: mov    ebx,eax
    0x214cbd7: lea    rbp,[rsp+0x38]
    0x214cbdc: lea    rsi,[rsp+0x8]
    0x214cbe1: mov    rdi,rbp
    0x214cbe4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214cbe9: mov    ecx,0x1
    0x214cbee: mov    rdi,r12
    0x214cbf1: mov    esi,ebx
    0x214cbf3: mov    rdx,rbp
    0x214cbf6: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cbfb: mov    rbp,rax
    0x214cbfe: test   rbp,rbp
    0x214cc01: je     214cc35
    0x214cc03: lea    rsi,[rsp+0x8]
    0x214cc08: lea    rdx,[rsp+0x28]
    0x214cc0d: mov    rdi,rbp
    0x214cc10: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x214cc15: mov    rdi,rbp
    0x214cc18: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214cc1d: cmp    eax,0xffffffff
    0x214cc20: jne    214cc4c
    0x214cc22: mov    rdi,QWORD PTR [rsp+0x30]
    0x214cc27: test   rdi,rdi
    0x214cc2a: je     214cc3f
    0x214cc2c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x214cc31: mov    esi,eax
    0x214cc33: jmp    214cc44
    0x214cc35: mov    eax,0xffffffff
    0x214cc3a: jmp    214ccd8
    0x214cc3f: mov    esi,0xffffffff
    0x214cc44: mov    rdi,rbp
    0x214cc47: call   1f441e0 <GameCore::AI::Operation::Operation::SetEnemyPlayer(GameCore::PlayerTypes)@plt>
    0x214cc4c: mov    rdi,rbp
    0x214cc4f: call   1f28410 <GameCore::AI::Operation::Operation::ForceReadiness()@plt>
    0x214cc54: mov    rdi,QWORD PTR [r12+0x98]
    0x214cc5c: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x214cc61: mov    rbx,rax
    0x214cc64: mov    rdi,rbp
    0x214cc67: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x214cc6c: mov    rdi,rbx
    0x214cc6f: mov    esi,eax
    0x214cc71: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x214cc76: mov    rbx,rax
    0x214cc79: test   rbx,rbx
    0x214cc7c: je     214ccd0
    0x214cc7e: lea    r14,[rsp+0x68]
    0x214cc83: mov    rdi,r14
    0x214cc86: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x214cc8b: mov    DWORD PTR [rsp+0x70],0x3e8
    0x214cc93: mov    rdi,rbx
    0x214cc96: mov    rsi,r14
    0x214cc99: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x214cc9e: lea    rsi,[rip+0xcde944]        # 2e2b5e9 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x429>
    0x214cca5: lea    rdi,[rsp+0x10]
    0x214ccaa: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x214ccaf: lea    rsi,[rsp+0x10]
    0x214ccb4: mov    rdi,rbx
    0x214ccb7: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x214ccbc: lea    rdi,[rsp+0x10]
    0x214ccc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ccc6: lea    rdi,[rsp+0x68]
    0x214cccb: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214ccd0: mov    rdi,rbp
    0x214ccd3: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x214ccd8: add    rsp,0x148
    0x214ccdf: pop    rbx
    0x214cce0: pop    r12
    0x214cce2: pop    r13
    0x214cce4: pop    r14
    0x214cce6: pop    r15
    0x214cce8: pop    rbp
    0x214cce9: ret
    0x214ccea: mov    rbx,rax
    0x214cced: lea    rdi,[rsp+0x10]
    0x214ccf2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ccf7: jmp    214ccfe
    0x214ccf9: jmp    214ccfb
    0x214ccfb: mov    rbx,rax
    0x214ccfe: lea    rdi,[rsp+0x68]
    0x214cd03: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214cd08: mov    rdi,rbx
    0x214cd0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x214c970);
}

// XP2 pending 0x214cd10
GameCore::IDType Military::StartScriptedOperation(const char * operationName, GameCore::PlayerTypes enemy) {
    /* XP2 assembly
    0x214cd10: push   r15
    0x214cd12: push   r14
    0x214cd14: push   r12
    0x214cd16: push   rbx
    0x214cd17: sub    rsp,0xf8
    0x214cd1e: mov    r15,rsi
    0x214cd21: mov    r14,rdi
    0x214cd24: mov    rdi,r15
    0x214cd27: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cd2c: mov    ebx,eax
    0x214cd2e: lea    r12,[rsp+0x10]
    0x214cd33: mov    rdi,r12
    0x214cd36: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214cd3b: mov    ecx,0x1
    0x214cd40: mov    rdi,r14
    0x214cd43: mov    esi,ebx
    0x214cd45: mov    rdx,r12
    0x214cd48: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cd4d: mov    r12,rax
    0x214cd50: test   r12,r12
    0x214cd53: jne    214cda7
    0x214cd55: mov    rdi,r14
    0x214cd58: call   1eaafe0 <GameCore::AI::Military::EvaluateNewOps()@plt>
    0x214cd5d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214cd62: mov    rdi,rax
    0x214cd65: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x214cd6a: mov    rdi,rax
    0x214cd6d: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x214cd72: mov    rdi,r15
    0x214cd75: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cd7a: mov    ebx,eax
    0x214cd7c: lea    r15,[rsp+0x8]
    0x214cd81: mov    rdi,r15
    0x214cd84: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214cd89: mov    ecx,0x1
    0x214cd8e: mov    rdi,r14
    0x214cd91: mov    esi,ebx
    0x214cd93: mov    rdx,r15
    0x214cd96: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cd9b: mov    r12,rax
    0x214cd9e: test   r12,r12
    0x214cda1: je     214ce3b
    0x214cda7: mov    rdi,r12
    0x214cdaa: call   1f28410 <GameCore::AI::Operation::Operation::ForceReadiness()@plt>
    0x214cdaf: mov    rdi,QWORD PTR [r14+0x98]
    0x214cdb6: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x214cdbb: mov    rbx,rax
    0x214cdbe: mov    rdi,r12
    0x214cdc1: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x214cdc6: mov    rdi,rbx
    0x214cdc9: mov    esi,eax
    0x214cdcb: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x214cdd0: mov    r14,rax
    0x214cdd3: test   r14,r14
    0x214cdd6: je     214ce24
    0x214cdd8: lea    rbx,[rsp+0x18]
    0x214cddd: mov    rdi,rbx
    0x214cde0: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x214cde5: mov    DWORD PTR [rsp+0x20],0x3e8
    0x214cded: mov    rdi,r14
    0x214cdf0: mov    rsi,rbx
    0x214cdf3: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x214cdf8: lea    rsi,[rip+0xcde7ea]        # 2e2b5e9 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x429>
    0x214cdff: mov    rdi,rsp
    0x214ce02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x214ce07: mov    rsi,rsp
    0x214ce0a: mov    rdi,r14
    0x214ce0d: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x214ce12: mov    rdi,rsp
    0x214ce15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ce1a: lea    rdi,[rsp+0x18]
    0x214ce1f: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214ce24: mov    rdi,r12
    0x214ce27: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x214ce2c: add    rsp,0xf8
    0x214ce33: pop    rbx
    0x214ce34: pop    r12
    0x214ce36: pop    r14
    0x214ce38: pop    r15
    0x214ce3a: ret
    0x214ce3b: mov    eax,0xffffffff
    0x214ce40: jmp    214ce2c
    0x214ce42: mov    rbx,rax
    0x214ce45: mov    rdi,rsp
    0x214ce48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ce4d: jmp    214ce54
    0x214ce4f: jmp    214ce51
    0x214ce51: mov    rbx,rax
    0x214ce54: lea    rdi,[rsp+0x18]
    0x214ce59: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214ce5e: mov    rdi,rbx
    0x214ce61: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x214cd10);
}

// XP2 pending 0x214ce70
void Military::SetScriptedTargetAndRally(GameCore::IDType operationId, int targetPlotIndex, int rallyPlotIndex) {
    /* XP2 assembly
    0x214ce70: push   rbp
    0x214ce71: push   r15
    0x214ce73: push   r14
    0x214ce75: push   r13
    0x214ce77: push   r12
    0x214ce79: push   rbx
    0x214ce7a: sub    rsp,0x48
    0x214ce7e: mov    r13d,ecx
    0x214ce81: mov    r12d,edx
    0x214ce84: mov    r14d,esi
    0x214ce87: mov    rbp,rdi
    0x214ce8a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214ce8f: mov    rcx,QWORD PTR [rax]
    0x214ce92: mov    rdi,rax
    0x214ce95: mov    esi,r12d
    0x214ce98: call   QWORD PTR [rcx+0x48]
    0x214ce9b: test   rax,rax
    0x214ce9e: mov    QWORD PTR [rsp+0x20],rax
    0x214cea3: lea    rdi,[rsp+0x18]
    0x214cea8: je     214ceb4
    0x214ceaa: mov    rsi,rax
    0x214cead: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214ceb2: jmp    214ceb9
    0x214ceb4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214ceb9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214cebe: mov    rcx,QWORD PTR [rax]
    0x214cec1: mov    rdi,rax
    0x214cec4: mov    esi,r13d
    0x214cec7: call   QWORD PTR [rcx+0x48]
    0x214ceca: lea    rdi,[rsp+0x10]
    0x214cecf: test   rax,rax
    0x214ced2: je     214cede
    0x214ced4: mov    rsi,rax
    0x214ced7: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214cedc: jmp    214cee3
    0x214cede: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214cee3: mov    rdi,QWORD PTR [rbp+0x98]
    0x214ceea: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x214ceef: mov    rbx,rax
    0x214cef2: mov    rdi,rbx
    0x214cef5: mov    esi,r12d
    0x214cef8: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214cefd: test   al,al
    0x214ceff: je     214cf14
    0x214cf01: mov    rdi,rbx
    0x214cf04: mov    esi,r13d
    0x214cf07: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214cf0c: test   al,al
    0x214cf0e: jne    214d06c
    0x214cf14: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214cf19: mov    rdi,rax
    0x214cf1c: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x214cf21: mov    rdi,rax
    0x214cf24: call   1e8baf0 <GameCore::Map::Instance::EditPlayerVisibility()@plt>
    0x214cf29: mov    ebx,r12d
    0x214cf2c: mov    DWORD PTR [rsp+0x8],ebx
    0x214cf30: mov    r12,rax
    0x214cf33: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cf3a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cf3f: mov    DWORD PTR [rsp+0xc],r14d
    0x214cf44: mov    r14d,eax
    0x214cf47: lea    r15,[rsp+0x40]
    0x214cf4c: mov    rdi,r15
    0x214cf4f: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cf54: mov    ecx,0x1
    0x214cf59: mov    r8d,0xffffffff
    0x214cf5f: mov    r9d,0x0
    0x214cf65: mov    rdi,r12
    0x214cf68: mov    esi,r14d
    0x214cf6b: mov    edx,ebx
    0x214cf6d: push   r15
    0x214cf6f: push   0x1
    0x214cf71: push   0xffffffffffffffff
    0x214cf73: push   0x0
    0x214cf75: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cf7a: add    rsp,0x20
    0x214cf7e: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cf85: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cf8a: mov    ebx,eax
    0x214cf8c: lea    r14,[rsp+0x38]
    0x214cf91: mov    rdi,r14
    0x214cf94: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cf99: mov    ecx,0x1
    0x214cf9e: mov    r8d,0xffffffff
    0x214cfa4: mov    r9d,0x0
    0x214cfaa: mov    rdi,r12
    0x214cfad: mov    esi,ebx
    0x214cfaf: mov    edx,r13d
    0x214cfb2: push   r14
    0x214cfb4: push   0x1
    0x214cfb6: push   0xffffffffffffffff
    0x214cfb8: push   0x0
    0x214cfba: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cfbf: add    rsp,0x20
    0x214cfc3: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cfca: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x214cfcf: mov    esi,0x4
    0x214cfd4: mov    rdi,rax
    0x214cfd7: call   1fb9088 <GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority)@plt>
    0x214cfdc: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cfe3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cfe8: mov    ebx,eax
    0x214cfea: lea    r14,[rsp+0x30]
    0x214cfef: mov    rdi,r14
    0x214cff2: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cff7: mov    ecx,0xffffffff
    0x214cffc: mov    r8d,0xffffffff
    0x214d002: mov    r9d,0x0
    0x214d008: mov    rdi,r12
    0x214d00b: mov    esi,ebx
    0x214d00d: mov    edx,DWORD PTR [rsp+0x8]
    0x214d011: push   r14
    0x214d013: push   0x1
    0x214d015: push   0xffffffffffffffff
    0x214d017: push   0x0
    0x214d019: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214d01e: add    rsp,0x20
    0x214d022: mov    rdi,QWORD PTR [rbp+0x98]
    0x214d029: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214d02e: mov    ebx,eax
    0x214d030: lea    r14,[rsp+0x28]
    0x214d035: mov    rdi,r14
    0x214d038: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214d03d: mov    ecx,0xffffffff
    0x214d042: mov    r8d,0xffffffff
    0x214d048: mov    r9d,0x0
    0x214d04e: mov    rdi,r12
    0x214d051: mov    esi,ebx
    0x214d053: mov    edx,r13d
    0x214d056: push   r14
    0x214d058: mov    r14d,DWORD PTR [rsp+0x14]
    0x214d05d: push   0x1
    0x214d05f: push   0xffffffffffffffff
    0x214d061: push   0x0
    0x214d063: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214d068: add    rsp,0x20
    0x214d06c: add    rbp,0x1c0
    0x214d073: mov    rdi,rbp
    0x214d076: mov    esi,r14d
    0x214d079: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d07e: mov    rbx,rax
    0x214d081: test   rbx,rbx
    0x214d084: je     214d0c5
    0x214d086: lea    rsi,[rsp+0x18]
    0x214d08b: lea    rdx,[rsp+0x10]
    0x214d090: mov    rdi,rbx
    0x214d093: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x214d098: mov    rdi,rbx
    0x214d09b: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214d0a0: cmp    eax,0xffffffff
    0x214d0a3: jne    214d0c5
    0x214d0a5: mov    rdi,QWORD PTR [rsp+0x20]
    0x214d0aa: test   rdi,rdi
    0x214d0ad: je     214d0b8
    0x214d0af: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x214d0b4: mov    esi,eax
    0x214d0b6: jmp    214d0bd
    0x214d0b8: mov    esi,0xffffffff
    0x214d0bd: mov    rdi,rbx
    0x214d0c0: call   1f441e0 <GameCore::AI::Operation::Operation::SetEnemyPlayer(GameCore::PlayerTypes)@plt>
    0x214d0c5: add    rsp,0x48
    0x214d0c9: pop    rbx
    0x214d0ca: pop    r12
    0x214d0cc: pop    r13
    0x214d0ce: pop    r14
    0x214d0d0: pop    r15
    0x214d0d2: pop    rbp
    0x214d0d3: ret
    */
    xp2::unimplemented(0x214ce70);
}

// XP2 pending 0x214d0e0
void Military::SetScriptedOperationReady(GameCore::IDType operationId) {
    /* XP2 assembly
    0x214d0e0: push   rax
    0x214d0e1: add    rdi,0x1c0
    0x214d0e8: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d0ed: test   rax,rax
    0x214d0f0: je     214d0fb
    0x214d0f2: mov    rdi,rax
    0x214d0f5: pop    rax
    0x214d0f6: jmp    1f28410 <GameCore::AI::Operation::Operation::ForceReadiness()@plt>
    0x214d0fb: pop    rax
    0x214d0fc: ret
    */
    xp2::unimplemented(0x214d0e0);
}

// XP2 pending 0x214d100
void Military::AddUnitToScriptedOperation(GameCore::IDType operationId, GameCore::IDType unitId) {
    /* XP2 assembly
    0x214d100: push   rbp
    0x214d101: push   r14
    0x214d103: push   rbx
    0x214d104: mov    r14d,edx
    0x214d107: mov    rbp,rdi
    0x214d10a: lea    rdi,[rbp+0x1c0]
    0x214d111: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d116: mov    rbx,rax
    0x214d119: mov    rdi,QWORD PTR [rbp+0x98]
    0x214d120: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214d125: mov    rdi,rax
    0x214d128: mov    esi,r14d
    0x214d12b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x214d130: test   rbx,rbx
    0x214d133: je     214d147
    0x214d135: test   rax,rax
    0x214d138: je     214d147
    0x214d13a: xor    edx,edx
    0x214d13c: mov    rdi,rbx
    0x214d13f: mov    rsi,rax
    0x214d142: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x214d147: pop    rbx
    0x214d148: pop    r14
    0x214d14a: pop    rbp
    0x214d14b: ret
    */
    xp2::unimplemented(0x214d100);
}

// XP2 pending 0x214d150
void Military::ScriptForceUpdateTargets() {
    /* XP2 assembly
    0x214d150: push   rax
    0x214d151: mov    rdi,QWORD PTR [rdi+0x98]
    0x214d158: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x214d15d: mov    rdi,rax
    0x214d160: pop    rax
    0x214d161: jmp    1ec0450 <GameCore::AI::Targets::CollectTargets()@plt>
    */
    xp2::unimplemented(0x214d150);
}

// XP2 pending 0x214d170
::FAutoArchive * Military::CreateOperation(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x214d170: push   r15
    0x214d172: push   r14
    0x214d174: push   rbx
    0x214d175: sub    rsp,0x10
    0x214d179: mov    r14,rsi
    0x214d17c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x214d181: lea    r15,[rsp+0x8]
    0x214d186: mov    rdi,r15
    0x214d189: mov    rsi,rax
    0x214d18c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x214d191: mov    rdi,r15
    0x214d194: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x214d199: mov    edi,eax
    0x214d19b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x214d1a0: mov    rdi,rax
    0x214d1a3: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x214d1a8: lea    rbx,[rax+0x1c0]
    0x214d1af: mov    rdi,r15
    0x214d1b2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x214d1b7: mov    rdi,rbx
    0x214d1ba: mov    esi,eax
    0x214d1bc: call   1e3c5a0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::AddAt(unsigned int)@plt>
    0x214d1c1: mov    rbx,rax
    0x214d1c4: test   rbx,rbx
    0x214d1c7: je     214d1ee
    0x214d1c9: mov    rdi,rbx
    0x214d1cc: call   1fab9c0 <GameCore::AI::Operation::Operation::GetAutoArchive()@plt>
    0x214d1d1: mov    rdi,rax
    0x214d1d4: mov    rsi,r14
    0x214d1d7: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x214d1dc: mov    rdi,rbx
    0x214d1df: call   1f4ca70 <GameCore::AI::Operation::Operation::InitializeTeamDefs()@plt>
    0x214d1e4: mov    rdi,rbx
    0x214d1e7: call   1fab9c0 <GameCore::AI::Operation::Operation::GetAutoArchive()@plt>
    0x214d1ec: jmp    214d1f0
    0x214d1ee: xor    eax,eax
    0x214d1f0: add    rsp,0x10
    0x214d1f4: pop    rbx
    0x214d1f5: pop    r14
    0x214d1f7: pop    r15
    0x214d1f9: ret
    */
    xp2::unimplemented(0x214d170);
}

// XP2 pending 0x214d200
bool Military::DestroyOperation(::FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x214d200: push   r14
    0x214d202: push   rbx
    0x214d203: push   rax
    0x214d204: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x214d209: mov    r14,rsp
    0x214d20c: mov    rdi,r14
    0x214d20f: mov    rsi,rax
    0x214d212: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x214d217: mov    rdi,r14
    0x214d21a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x214d21f: mov    edi,eax
    0x214d221: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x214d226: mov    rdi,rax
    0x214d229: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x214d22e: mov    rbx,rax
    0x214d231: add    rbx,0x1c0
    0x214d238: mov    rdi,r14
    0x214d23b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x214d240: mov    rdi,rbx
    0x214d243: mov    esi,eax
    0x214d245: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d24a: test   rax,rax
    0x214d24d: je     214d265
    0x214d24f: mov    rdi,rsp
    0x214d252: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x214d257: mov    rdi,rbx
    0x214d25a: mov    esi,eax
    0x214d25c: call   1e05320 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Remove(unsigned int)@plt>
    0x214d261: mov    al,0x1
    0x214d263: jmp    214d267
    0x214d265: xor    eax,eax
    0x214d267: add    rsp,0x8
    0x214d26b: pop    rbx
    0x214d26c: pop    r14
    0x214d26e: ret
    */
    xp2::unimplemented(0x214d200);
}

// Linux XP2 RVA 0x214d2b0
void Military::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    const HandicapTypes handicap{m_player->difficulty};
    ai.GetOperationsHandler().ExecuteAgendaQuery(GetAllowedOperationTypes(), agenda, handicap);
    m_syncArchive.variables[2].dirty = true;
    ai.GetPerWarOperationsHandler().ExecuteAgendaQuery(m_perWarOperationTypes, agenda, handicap);
    m_syncArchive.variables[10].dirty = true;
    ai.GetUnitPreferenceHandler().ExecuteAgendaQuery(m_defaultUnitPreferences, agenda, handicap);
    ai.GetScoutUseHandler().ExecuteAgendaQuery(GetScoutUses(), agenda, handicap);
    if (agenda == AgendaTypes{-1}) return;
    const auto* row = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda));
    (void)row->GetAgendaType();
    if (const char* list = row->GetOperationList())
        Operation::Operation::ModifyDefinitionList(list, m_allowedOperations);
}

// Linux XP2 RVA 0x21d6320
GameCore::TechTypes Military::GetDesiredTech() const {
    return m_mostDesiredTech;
}

// Linux XP2 RVA 0x2702c10
const std::vector<FixedPointT<8>>& Military::GetLevyCosts() const {
    return m_levyMilitaryCost;
}

// Linux XP2 RVA 0x2702c20
const std::vector<FixedPointT<8>>& Military::GetLevyValues() const {
    return m_levyMilitaryValue;
}

// Linux XP2 RVA 0x2c9ff00
void Military::AllowUnitConstruction(bool allow) {
    m_syncArchive.variables[21].dirty = true;
    m_allowUnitConstruction = allow;
}

} // namespace GameCore::AI
