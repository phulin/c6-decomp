#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Route/Manager.hpp"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x213ca10
Instance::const_iterator Instance::begin() const { return m_availablePlots.data(); }

// Linux XP2 RVA 0x213ca20
Instance::const_iterator Instance::end() const { return m_availablePlots.data() + m_availablePlots.size(); }

// Linux XP2 RVA 0x21a36f0
bool Instance::HasPotentialKill() const { return m_hasKill; }

// Linux XP2 RVA 0x21a39d0
const Instance::TargetPlanning& Instance::GetPotentialTargets() const { return m_availableTargets; }

// XP2 pending 0x21b7820
AutoVariableString Instance::toString() const {
    /* XP2 assembly
    0x21b7820: push   rbp
    0x21b7821: push   r15
    0x21b7823: push   r14
    0x21b7825: push   r12
    0x21b7827: push   rbx
    0x21b7828: mov    rbx,rsi
    0x21b782b: mov    r14,rdi
    0x21b782e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21b7833: mov    esi,0x200
    0x21b7838: mov    rdi,r14
    0x21b783b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21b7840: mov    rdi,QWORD PTR [rbx]
    0x21b7843: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21b7848: mov    r15d,eax
    0x21b784b: mov    rdi,QWORD PTR [rbx]
    0x21b784e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21b7853: mov    r12d,eax
    0x21b7856: lea    rdi,[rbx+0x30]
    0x21b785a: call   1eb8e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b785f: mov    ebp,eax
    0x21b7861: add    rbx,0x48
    0x21b7865: mov    rdi,rbx
    0x21b7868: call   1e0a370 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b786d: mov    ebx,eax
    0x21b786f: lea    rsi,[rip+0xc7a801]        # 2e32077 <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x27>
    0x21b7876: xor    eax,eax
    0x21b7878: mov    rdi,r14
    0x21b787b: mov    edx,r15d
    0x21b787e: mov    ecx,r12d
    0x21b7881: mov    r8d,ebp
    0x21b7884: mov    r9d,ebx
    0x21b7887: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21b788c: mov    rax,r14
    0x21b788f: pop    rbx
    0x21b7890: pop    r12
    0x21b7892: pop    r14
    0x21b7894: pop    r15
    0x21b7896: pop    rbp
    0x21b7897: ret
    0x21b7898: mov    rbx,rax
    0x21b789b: mov    rdi,r14
    0x21b789e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b78a3: mov    rdi,rbx
    0x21b78a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b7820);
}

// Linux XP2 RVA 0x21b79b0
Instance::Instance() : m_unit(nullptr), m_kUnitLocation(PlotCoord::Default()), m_hasKill(false) {}

// Linux XP2 RVA 0x21b7a00
Instance::~Instance() {
    m_availablePlots.clear();
}

// Linux XP2 RVA 0x21b7a30
void Instance::Initialize(Unit::Instance* unit, const Targets& targets, int numTurns) {
    m_unit = unit;
    m_combatRange = unit->range;
    m_hasKill = false;
    m_turnsToSearch = numTurns;
    const auto radius = unsigned(movementUnit().GetMaxMoves()) * unsigned(numTurns);
    m_availablePlots.reserve(int(1u + 3u * radius * (radius + 1u)));
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7a90
void Instance::SetupTargets(const Targets& targets) {
    const auto radius = unsigned(movementUnit().GetMaxMoves()) * unsigned(m_turnsToSearch);
    const auto limit = int(radius + unsigned(m_unit->range));
    const auto origin = m_unit->GetLocation();
    m_availableTargets.clear();
    if (!targets.GetTargetList().size()) return;
    const auto inRange = [&](const AiTarget& target) {
        return placement_->map.GetPlotDistance(origin, target.Location) <= limit;
    };
    const auto count = std::count_if(targets.begin(), targets.end(), inRange);
    if (!count) return;
    // XP2 resolves these globals against the active target type collection.
    const auto resolve = [&targets](const char* name) {
        const auto key = AiTargetType(Utilities::MakeHash(name));
        if (targets.targetTypes) return Types::GetTypeIndexT(*targets.targetTypes, key);
        if (Context::Globals::GetContext()) return Types::GetIndex(key);
        throw std::logic_error("planner requires target definitions");
    };
    civilian_ = resolve("TARGET_CIVILIAN");
    religious_ = resolve("TARGET_RELIGIOUS_UNIT");
    trader_ = resolve("TARGET_TRADER");
    lowPriority_ = resolve("TARGET_LOW_PRIORITY_UNIT");
    highPriority_ = resolve("TARGET_HIGH_PRIORITY_UNIT");
    combatDistrict_ = resolve("TARGET_ENEMY_COMBAT_DISTRICT");
    m_availableTargets.reserve(count);
    for (const auto& target : targets) {
        if (!inRange(target)) continue;
        TargetInformation entry;
        entry.TargetType = target.TargetType;
        entry.TargetLocation = target.Location;
        entry.TargetId = target.TargetId;
        m_availableTargets.push_back(entry);
    }
}

// Linux XP2 RVA 0x21b7c20
void Instance::Reinitialize(const Targets& targets, int) {
    // XP2 retains the original search horizon and allocation.
    m_availablePlots.clear();
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7c50
void Instance::UpdateCachedValues() {
    const auto& moving = movementUnit();
    m_uiUnitLayerID = m_unit->GetLocationLayer(grants_->occupants);
    m_eUnitDomain = DomainTypes(moving.GetDomain());
    m_kUnitLocation = m_unit->GetLocation();
    m_eUnitOwner = PlayerTypes(m_unit->GetOwner());
    m_iUnitRange = m_unit->range;
    m_bUnitCanAttackAfterMoving = m_unit->attack_after_moving ||
        (moving.base_moves && moving.GetMaxMoves() > *moving.base_moves);
    m_bUnitIsCombat = Simulation::Fortify::IsCombat(moving);
    m_bHasReligiousStrength = m_unit->GetReligion().GetReligiousStrength(moving) > 0;
}

// Linux XP2 RVA 0x21b7cc0
void Instance::Execute() {
    if (!m_unit || m_unit->operations.IsDelayedDeath() || movementUnit().GetDomain() == 1) return;
    UpdateCachedValues();
    if (formation()) Formation::Movement::BreadthFirstSearch(formation(), *this, true, m_turnsToSearch, 0x115);
}

// Linux XP2 RVA 0x21b7d20
void Instance::DoCombatSimulations() {
    /* XP2 assembly
    0x21b7d20: push   rbp
    0x21b7d21: push   r15
    0x21b7d23: push   r14
    0x21b7d25: push   r13
    0x21b7d27: push   r12
    0x21b7d29: push   rbx
    0x21b7d2a: sub    rsp,0xfc8
    0x21b7d31: mov    r13,rdi
    0x21b7d34: lea    r15,[r13+0x48]
    0x21b7d38: mov    rdi,r15
    0x21b7d3b: call   1e1b1d0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b7d40: mov    rbx,rax
    0x21b7d43: mov    rdi,r15
    0x21b7d46: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b7d4b: cmp    rbx,rax
    0x21b7d4e: je     21b81bc
    0x21b7d54: xor    ecx,ecx
    0x21b7d56: cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7d60: add    ecx,DWORD PTR [rbx+0x18]
    0x21b7d63: add    rbx,0xd0
    0x21b7d6a: cmp    rax,rbx
    0x21b7d6d: jne    21b7d60
    0x21b7d6f: test   ecx,ecx
    0x21b7d71: je     21b81bc
    0x21b7d77: mov    rdi,r15
    0x21b7d7a: call   1e1b1d0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b7d7f: mov    rbx,rax
    0x21b7d82: mov    rdi,r15
    0x21b7d85: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b7d8a: cmp    rbx,rax
    0x21b7d8d: je     21b81bc
    0x21b7d93: mov    r12,rbx
    0x21b7d96: add    r12,0x1c
    0x21b7d9a: lea    rbp,[rsp+0x20]
    0x21b7d9f: nop
    0x21b7da0: mov    eax,DWORD PTR [rbx+0x18]
    0x21b7da3: test   eax,eax
    0x21b7da5: jle    21b819d
    0x21b7dab: xor    ecx,ecx
    0x21b7dad: nop    DWORD PTR [rax]
    0x21b7db0: mov    DWORD PTR [rbx+rcx*4+0x64],0x0
    0x21b7db8: mov    DWORD PTR [rbx+rcx*4+0x7c],0x0
    0x21b7dc0: mov    BYTE PTR [rbx+rcx*1+0xc4],0x0
    0x21b7dc8: mov    DWORD PTR [rbx+rcx*4+0x94],0x0
    0x21b7dd3: mov    DWORD PTR [rbx+rcx*4+0xac],0x0
    0x21b7dde: add    rcx,0x1
    0x21b7de2: cmp    rax,rcx
    0x21b7de5: jne    21b7db0
    0x21b7de7: mov    rdi,rbp
    0x21b7dea: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21b7def: mov    rdx,QWORD PTR [r13+0x0]
    0x21b7df3: xor    esi,esi
    0x21b7df5: mov    rdi,rbp
    0x21b7df8: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b7dfd: mov    eax,DWORD PTR [rbx]
    0x21b7dff: mov    rcx,QWORD PTR [rip+0x1963dfa]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b7e06: cmp    eax,DWORD PTR [rcx]
    0x21b7e08: jl     21b7e70
    0x21b7e0a: mov    rcx,QWORD PTR [rip+0x194e537]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21b7e11: cmp    eax,DWORD PTR [rcx]
    0x21b7e13: jg     21b7e70
    0x21b7e15: lea    rdi,[rbx+0x8]
    0x21b7e19: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x21b7e1e: mov    rbp,rax
    0x21b7e21: test   rbp,rbp
    0x21b7e24: je     21b8190
    0x21b7e2a: mov    rdi,rbp
    0x21b7e2d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21b7e32: test   al,al
    0x21b7e34: jne    21b8190
    0x21b7e3a: mov    esi,0x1
    0x21b7e3f: lea    rdi,[rsp+0x20]
    0x21b7e44: mov    rdx,rbp
    0x21b7e47: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b7e4c: mov    rdi,rbp
    0x21b7e4f: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x21b7e54: mov    r14d,eax
    0x21b7e57: mov    rdi,rbp
    0x21b7e5a: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21b7e5f: jmp    21b7ec3
    0x21b7e61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7e70: mov    rcx,QWORD PTR [rip+0x195c2a1]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21b7e77: cmp    eax,DWORD PTR [rcx]
    0x21b7e79: jne    21b8190
    0x21b7e7f: lea    rdi,[rbx+0x8]
    0x21b7e83: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21b7e88: mov    rbp,rax
    0x21b7e8b: test   rbp,rbp
    0x21b7e8e: je     21b8190
    0x21b7e94: mov    esi,0x1
    0x21b7e99: lea    rdi,[rsp+0x20]
    0x21b7e9e: mov    rdx,rbp
    0x21b7ea1: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x21b7ea6: mov    esi,0x5e97d629
    0x21b7eab: mov    rdi,rbp
    0x21b7eae: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x21b7eb3: mov    r14d,eax
    0x21b7eb6: mov    esi,0x5e97d629
    0x21b7ebb: mov    rdi,rbp
    0x21b7ebe: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x21b7ec3: sub    r14d,eax
    0x21b7ec6: lea    rbp,[rsp+0x20]
    0x21b7ecb: lea    rsi,[rbx+0x10]
    0x21b7ecf: mov    rdi,rbp
    0x21b7ed2: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x21b7ed7: mov    rdi,rbp
    0x21b7eda: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21b7edf: mov    esi,0x40
    0x21b7ee4: mov    rdi,rbp
    0x21b7ee7: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x21b7eec: mov    esi,0x1
    0x21b7ef1: mov    edx,0x1
    0x21b7ef6: mov    rdi,rbp
    0x21b7ef9: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21b7efe: mov    QWORD PTR [rsp+0x10],r15
    0x21b7f03: mov    r15,r13
    0x21b7f06: mov    esi,0x1
    0x21b7f0b: mov    rdi,rbp
    0x21b7f0e: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b7f13: mov    r13d,eax
    0x21b7f16: mov    esi,0x1
    0x21b7f1b: mov    rdi,rbp
    0x21b7f1e: call   1e0cec0 <GameCore::Combat::Results::GetDefenseDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b7f23: cmp    r13d,eax
    0x21b7f26: cmovl  r13d,eax
    0x21b7f2a: mov    eax,DWORD PTR [rbx]
    0x21b7f2c: mov    rcx,QWORD PTR [rip+0x195631d]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21b7f33: cmp    eax,DWORD PTR [rcx]
    0x21b7f35: mov    edx,0x96
    0x21b7f3a: cmove  r13d,edx
    0x21b7f3e: mov    rcx,QWORD PTR [rip+0x1963cbb]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b7f45: cmp    eax,DWORD PTR [rcx]
    0x21b7f47: cmove  r13d,edx
    0x21b7f4b: xor    esi,esi
    0x21b7f4d: mov    rdi,rbp
    0x21b7f50: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b7f55: mov    rdi,rbp
    0x21b7f58: mov    ebp,eax
    0x21b7f5a: call   1e53970 <GameCore::Combat::Results::GetType() const@plt>
    0x21b7f5f: cmp    eax,0x5e2f7468
    0x21b7f64: je     21b7f93
    0x21b7f66: cvtsi2ss xmm0,r14d
    0x21b7f6b: mulss  xmm0,DWORD PTR [rip+0xc443d5]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21b7f73: cvttss2si eax,xmm0
    0x21b7f77: mov    ecx,DWORD PTR [rbx]
    0x21b7f79: mov    rdx,QWORD PTR [rip+0x19562d0]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21b7f80: cmp    ecx,DWORD PTR [rdx]
    0x21b7f82: cmove  r13d,eax
    0x21b7f86: mov    rdx,QWORD PTR [rip+0x1951033]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21b7f8d: cmp    ecx,DWORD PTR [rdx]
    0x21b7f8f: cmove  r13d,eax
    0x21b7f93: mov    DWORD PTR [rbx+0x64],r13d
    0x21b7f97: mov    DWORD PTR [rbx+0x7c],ebp
    0x21b7f9a: cmp    r13d,r14d
    0x21b7f9d: setge  BYTE PTR [rbx+0xc4]
    0x21b7fa4: mov    r13,r15
    0x21b7fa7: jle    21b7fae
    0x21b7fa9: mov    BYTE PTR [r13+0x60],0x1
    0x21b7fae: cmp    DWORD PTR [rbx+0x18],0x2
    0x21b7fb2: mov    r15,QWORD PTR [rsp+0x10]
    0x21b7fb7: lea    rbp,[rsp+0x20]
    0x21b7fbc: jb     21b8009
    0x21b7fbe: mov    eax,0xc5
    0x21b7fc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7fd0: mov    ecx,DWORD PTR [rbx+rax*4-0x2b0]
    0x21b7fd7: mov    edx,DWORD PTR [rbx+rax*4-0x298]
    0x21b7fde: mov    DWORD PTR [rbx+rax*4-0x2ac],ecx
    0x21b7fe5: mov    DWORD PTR [rbx+rax*4-0x294],edx
    0x21b7fec: movzx  ecx,BYTE PTR [rbx+rax*1-0x1]
    0x21b7ff1: mov    BYTE PTR [rbx+rax*1],cl
    0x21b7ff4: mov    ecx,DWORD PTR [rbx+0x18]
    0x21b7ff7: lea    rdx,[rax+0x1]
    0x21b7ffb: add    rax,0xffffffffffffff3d
    0x21b8001: cmp    rax,rcx
    0x21b8004: mov    rax,rdx
    0x21b8007: jb     21b7fd0
    0x21b8009: mov    eax,DWORD PTR [rbx]
    0x21b800b: mov    rcx,QWORD PTR [rip+0x1950fae]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21b8012: cmp    eax,DWORD PTR [rcx]
    0x21b8014: jne    21b802f
    0x21b8016: mov    rdi,QWORD PTR [r13+0x0]
    0x21b801a: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21b801f: mov    rdi,rax
    0x21b8022: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x21b8027: test   eax,eax
    0x21b8029: setg   sil
    0x21b802d: jmp    21b8031
    0x21b802f: xor    esi,esi
    0x21b8031: mov    eax,DWORD PTR [rbx]
    0x21b8033: mov    rcx,QWORD PTR [rip+0x196803e]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21b803a: cmp    eax,DWORD PTR [rcx]
    0x21b803c: setge  dl
    0x21b803f: mov    rcx,QWORD PTR [rip+0x194e302]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21b8046: cmp    eax,DWORD PTR [rcx]
    0x21b8048: setle  cl
    0x21b804b: test   sil,sil
    0x21b804e: jne    21b80c2
    0x21b8050: and    dl,cl
    0x21b8052: jne    21b80c2
    0x21b8054: mov    rcx,QWORD PTR [rip+0x195c0bd]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21b805b: cmp    eax,DWORD PTR [rcx]
    0x21b805d: jne    21b8190
    0x21b8063: mov    esi,0x1
    0x21b8068: lea    rdi,[rsp+0x20]
    0x21b806d: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b8072: xor    edx,edx
    0x21b8074: mov    rdi,rsp
    0x21b8077: mov    rsi,rax
    0x21b807a: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x21b807f: xor    esi,esi
    0x21b8081: lea    rbp,[rsp+0x18]
    0x21b8086: mov    rdi,rbp
    0x21b8089: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b808e: mov    rdi,rsp
    0x21b8091: mov    rsi,rbp
    0x21b8094: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21b8099: test   al,al
    0x21b809b: jne    21b8190
    0x21b80a1: mov    esi,0x1
    0x21b80a6: lea    rbp,[rsp+0x20]
    0x21b80ab: mov    rdi,rbp
    0x21b80ae: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b80b3: xor    esi,esi
    0x21b80b5: mov    rdi,rbp
    0x21b80b8: mov    rdx,rax
    0x21b80bb: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x21b80c0: jmp    21b80dc
    0x21b80c2: mov    esi,0x1
    0x21b80c7: mov    rdi,rbp
    0x21b80ca: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b80cf: xor    esi,esi
    0x21b80d1: mov    rdi,rbp
    0x21b80d4: mov    rdx,rax
    0x21b80d7: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b80dc: mov    rdx,QWORD PTR [r13+0x0]
    0x21b80e0: mov    esi,0x1
    0x21b80e5: mov    rdi,rbp
    0x21b80e8: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b80ed: cmp    DWORD PTR [rbx+0x18],0x0
    0x21b80f1: je     21b8190
    0x21b80f7: mov    r14,r12
    0x21b80fa: xor    ebp,ebp
    0x21b80fc: mov    QWORD PTR [rsp+0x8],r12
    0x21b8101: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b8110: mov    r12,r15
    0x21b8113: mov    r15,r13
    0x21b8116: lea    r13,[rsp+0x20]
    0x21b811b: mov    rdi,r13
    0x21b811e: mov    rsi,r14
    0x21b8121: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x21b8126: mov    rdi,r13
    0x21b8129: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21b812e: mov    esi,0x40
    0x21b8133: mov    rdi,r13
    0x21b8136: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x21b813b: mov    esi,0x1
    0x21b8140: mov    edx,0x1
    0x21b8145: mov    rdi,r13
    0x21b8148: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21b814d: mov    esi,0x1
    0x21b8152: mov    rdi,r13
    0x21b8155: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b815a: mov    DWORD PTR [rbx+rbp*4+0x94],eax
    0x21b8161: xor    esi,esi
    0x21b8163: mov    rdi,r13
    0x21b8166: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b816b: mov    DWORD PTR [rbx+rbp*4+0xac],eax
    0x21b8172: add    rbp,0x1
    0x21b8176: mov    eax,DWORD PTR [rbx+0x18]
    0x21b8179: add    r14,0x8
    0x21b817d: cmp    rbp,rax
    0x21b8180: mov    r13,r15
    0x21b8183: mov    r15,r12
    0x21b8186: mov    r12,QWORD PTR [rsp+0x8]
    0x21b818b: jb     21b8110
    0x21b818d: nop    DWORD PTR [rax]
    0x21b8190: lea    rbp,[rsp+0x20]
    0x21b8195: mov    rdi,rbp
    0x21b8198: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21b819d: add    rbx,0xd0
    0x21b81a4: mov    rdi,r15
    0x21b81a7: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b81ac: add    r12,0xd0
    0x21b81b3: cmp    rbx,rax
    0x21b81b6: jne    21b7da0
    0x21b81bc: add    rsp,0xfc8
    0x21b81c3: pop    rbx
    0x21b81c4: pop    r12
    0x21b81c6: pop    r13
    0x21b81c8: pop    r14
    0x21b81ca: pop    r15
    0x21b81cc: pop    rbp
    0x21b81cd: ret
    0x21b81ce: jmp    21b81e0
    0x21b81d0: jmp    21b81e0
    0x21b81d2: jmp    21b81e0
    0x21b81d4: jmp    21b81e0
    0x21b81d6: jmp    21b81e0
    0x21b81d8: jmp    21b81e0
    0x21b81da: jmp    21b81e0
    0x21b81dc: jmp    21b81e0
    0x21b81de: jmp    21b81e0
    0x21b81e0: mov    rbx,rax
    0x21b81e3: lea    rdi,[rsp+0x20]
    0x21b81e8: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21b81ed: mov    rdi,rbx
    0x21b81f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    using Simulation::RangedOperations::Slot;
    for (auto& target : m_availableTargets) {
        const int count = target.NumAttackPositions;
        if (!count) continue;
        for (int i = 0; i < count; ++i) {
            target.ExpectedDamage[i] = target.ExpectedSelfDamage[i] = 0;
            target.ExpectedReturnDamage[i] = target.ExpectedTargetReturnDamage[i] = 0;
            target.IsKillAttack[i] = false;
        }
        const auto type = target.TargetType;
        const bool unitTarget = type >= civilian_ && type <= highPriority_;
        const auto* unit = unitTarget ? targetUnit(*grants_, target.TargetId) : nullptr;
        if (unitTarget && (!unit || unit->operations.IsDelayedDeath())) continue;
        auto* district = !unitTarget && type == combatDistrict_ && districts_
            ? districts_->EditDistrict(target.TargetId) : nullptr;
        if (!unitTarget && (!district || !district->GetCombat())) continue;
        const auto* registry = grants_->game.operations;
        if (!registry && grants_->game.components)
            registry = Simulation::UnitOperations::Registry::Get(*grants_->game.components);
        using Unit::Operations::RangeAttack;
        const auto* handler = registry ? dynamic_cast<const RangeAttack*>(
            registry->GetHandlerFromHash(RangeAttack::GetOperationHash())) : nullptr;
        if (!handler) throw std::logic_error("combat previews require a registered combat manager");
        auto& combat = handler->world;
        auto& attacker = combat.actor(movementUnit());
        Combat::Results results;
        results.SetUnit(Slot::attacker, &attacker);
        int left;
        if (unit) {
            const auto& moving = grants_->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
            results.SetUnit(Slot::defender, &combat.actor(moving));
            left = unit->health.max_damage - unit->health.damage;
        } else {
            const auto& site = combat.placement(attacker).plot(district->GetLocation(placement_->map)).district;
            if (!site) continue;
            auto& defender = combat.district(*site);
            results.SetDistrict(Slot::defender, &defender);
            const auto& hitPoints = *district->GetCombat();
            const auto garrison = Simulation::Defense::garrison;
            left = hitPoints.GetMaxDamage(garrison, defender.damage.outer_max) - hitPoints.GetDamage(garrison);
        }
        const auto preview = [&](Combat::Results& results, PlotCoord location) {
            results.SetLocation(location);
            Combat::Manager::SetCombatTypeFromMembers(&results);
            combat.AddSupportMembers(&results, 0x40);
            combat.GenerateCombatResults(results, nullptr, true);
        };
        preview(results, target.TargetLocation);
        int damage = std::max(results.GetDamageTo(Slot::defender), results.GetDefenseDamageTo(Slot::defender));
        if (type == trader_ || type == civilian_) damage = 150;
        if (results.GetType() != Simulation::RangedOperations::Type::religious &&
            (type == trader_ || type == religious_)) damage = int(float(left) * 1.5f);
        const int self = results.GetDamageTo(Slot::attacker);
        if (damage > left) m_hasKill = true;
        for (int i = 0; i < count; ++i) {
            target.ExpectedDamage[i] = damage;
            target.ExpectedSelfDamage[i] = self;
            target.IsKillAttack[i] = damage >= left;
        }
        if ((type == religious_ && m_unit->GetReligion().GetReligiousStrength(movementUnit()) > 0) ||
            (type >= lowPriority_ && type <= highPriority_)) {
            results.SetUnit(Slot::attacker, results.GetUnit(Slot::defender));
        } else {
            if (!district) continue;
            const auto* city = district->GetCity(*districts_);
            if (!city) continue;
            const auto defenses = districts_->city_defenses ? districts_->city_defenses(*city) : Simulation::CityDefenses{};
            const int outer = city->turn.combat.GetOuterDefenseHitPoints(defenses, city->buildings);
            if (!district->GetCombat()->GetAttackStrength(false, outer, defenses.max_ranged_strength_trained,
                                                         city->turn.combat)) continue;
            results.SetUnit(Slot::attacker, nullptr);
            results.SetDistrict(Slot::attacker, results.GetDistrict(Slot::defender));
            results.SetDistrict(Slot::defender, nullptr);
        }
        results.SetUnit(Slot::defender, &attacker);
        for (int i = 0; i < count; ++i) {
            preview(results, target.AttackPositions[i]);
            target.ExpectedReturnDamage[i] = results.GetDamageTo(Slot::defender);
            target.ExpectedTargetReturnDamage[i] = results.GetDamageTo(Slot::attacker);
        }
    }
}

void Instance::bindCombat(const Game::DiplomaticRelations& diplomacy, const Simulation::DistrictConstruction::World& districts) {
    diplomacy_ = &diplomacy;
    districts_ = &districts;
}

// CManager::GetUnit uses the valid player and its recycled unit slot.
const Unit::Instance* targetUnit(Simulation::Initialization::StartingGrants& grants, const Player::ComponentID& id) {
    if (!id.IsValid() || unsigned(id.GetPlayer()) >= grants.game.players.size() ||
        !grants.game.processor.players[id.GetPlayer()].valid) return nullptr;
    auto player = grants.players.find(id.GetPlayer());
    return player == grants.players.end() ? nullptr : player->second.FindByID(id.GetID());
}

// Linux XP2 RVA 0x21b8200
void Instance::AddReachablePosition(const PlotCoord& location, const PlotCoord& parent, unsigned numTurns, FixedPointT<8> movesRemaining, bool combatOnly) {
    // The capacity check precedes even the duplicate lookup.
    if (!combatOnly && m_availablePlots.size() >= m_availablePlots.capacity()) return;
    const auto* group = formation();
    if (!group || !group->IsValidLocation(placement_->units, location, 1, nullptr, INT32_MAX, {},
                                          placement_->Validator())) return;
    if (combatOnly) {
        const auto& plot = placement_->plot(location);
        for (auto& target : std::span(m_availableTargets.data(), m_availableTargets.size())) {
            auto position = location;
            const auto destination = target.TargetLocation;
            int distance = placement_->map.GetPlotDistance(position, destination);
            const auto type = target.TargetType;
            const bool unitTarget = type >= civilian_ && type <= highPriority_;
            if (!unitTarget && type != combatDistrict_) continue;

            unsigned turn = numTurns;
            if (!distance && (!m_combatRange || type == civilian_)) {
                // Contact on the target tile records the incoming edge's origin.
                if ((m_eUnitDomain == DomainTypes{2} && plot.water) ||
                    (m_eUnitDomain == DomainTypes{0} && !plot.water && !plot.city)) continue;
                position = parent;
            } else {
                if (!m_combatRange && distance == 1 && (!movesRemaining.raw || position == m_kUnitLocation)) {
                    const auto occupants = grants_->occupants.GetUnits(destination, int(m_uiUnitLayerID));
                    if (std::ranges::all_of(occupants, [this](auto key) { return key.owner == int(m_eUnitOwner); }))
                        distance = 0;
                }
                if (!movesRemaining.raw || (position != m_kUnitLocation && !m_bUnitCanAttackAfterMoving)) ++turn;
            }
            const int index = target.NumAttackPositions;
            if (distance > m_combatRange || index >= TargetInformation::MAX_NUMBER_ATTACK_POSITIONS) continue;
            if (m_eUnitDomain == DomainTypes{2}) {
                if (!m_iUnitRange && placement_->plot(destination).water) continue;
                if (m_iUnitRange > 0 && placement_->plot(position).water) continue;
            }
            if (distance > 0 && (type == civilian_ || type == religious_ || type == trader_)) continue;
            const auto previous = std::span(target.AttackPositions).first(index);
            if (std::ranges::find(previous, position) != previous.end()) continue;

            const bool religiousAttack = type == religious_ && m_bHasReligiousStrength;
            if (!religiousAttack && !m_bUnitIsCombat) continue;
            if (type == religious_ && !religiousAttack) {
                if (!diplomacy_) throw std::logic_error("planner needs diplomatic relations for religious targets");
                if (diplomacy_->GetWarType(int(m_eUnitOwner), target.TargetId.GetOwner()) == -1) continue;
            }
            if (unitTarget) {
                const auto* defender = targetUnit(*grants_, target.TargetId);
                if (!defender || defender->operations.IsDelayedDeath()) continue;
            } else {
                if (!districts_) throw std::logic_error("planner needs the district roster for district targets");
                if (!districts_->EditDistrict(target.TargetId)) continue;
            }
            if (distance >= 2 && m_combatRange >= 2) {
                if (!grants_->unit_sight) throw std::logic_error("planner needs unit sight for ranged targets");
                if (!grants_->unit_sight->CanSeePlot(m_unit, int(m_eUnitOwner), distance, position, destination)) continue;
            }
            target.AttackPositions[index] = position;
            target.AttackTurn[index] = int(turn);
            target.ExpectedDamage[index] = 0;
            target.ExpectedSelfDamage[index] = 0;
            target.ExpectedReturnDamage[index] = 0;
            target.ExpectedTargetReturnDamage[index] = 0;
            target.IsKillAttack[index] = false;
            ++target.NumAttackPositions;
        }
        return;
    }
    for (unsigned i = 0; i < m_availablePlots.size(); ++i) {
        auto& move = m_availablePlots.data()[i];
        if (move.ReachablePosition != location) continue;
        if (move.NumTurns - 1u >= numTurns ||
            (move.NumTurns == numTurns && movesRemaining.raw > move.MovesRemaining.raw)) {
            move.NumTurns = numTurns;
            move.MovesRemaining = movesRemaining;
        }
        return;
    }
    MoveInformation move;
    move.ReachablePosition = location;
    move.NumTurns = numTurns;
    move.MovesRemaining = movesRemaining;
    m_availablePlots.push_back(move);
}

// XP2 pending 0x21b88f0
bool Instance::IsUnit(GameCore::IDType id) const {
    /* XP2 assembly
    0x21b88f0: push   rbx
    0x21b88f1: mov    ebx,esi
    0x21b88f3: mov    rdi,QWORD PTR [rdi]
    0x21b88f6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21b88fb: cmp    eax,ebx
    0x21b88fd: sete   al
    0x21b8900: pop    rbx
    0x21b8901: ret
    */
    xp2::unimplemented(0x21b88f0);
}

namespace {

const Unit::Instance& unitRecord(const Simulation::Initialization::StartingGrants& grants,
                                 const Simulation::Movement::Unit& moving) {
    const auto& player = grants.players.at(moving.owner);
    for (const auto& [id, member] : player.movement.units)
        if (&member == &moving) return player.units.at(id);
    throw std::logic_error("missing movement unit in planner roster");
}

const Simulation::Movement::Unit* occupant(const Simulation::Initialization::StartingGrants& grants,
                                            Simulation::Initialization::Occupant key) {
    const auto player = grants.players.find(key.owner);
    const auto* unit = player == grants.players.end() ? nullptr :
        RecycledIDContainer<const Unit::Instance>::Find(player->second.units, key.id);
    return unit ? &player->second.movement.units.at(unit->GetID()) : nullptr;
}

} // namespace

void Instance::bindPlacement(Unit::Instance& unit, Simulation::Initialization::StartingGrants& grants,
                             Rules::Players::Shared::Instance& rules, std::span<const Simulation::Movement::Plot> plots) {
    if (plots.size() != rules.map.GetPlotCount() || rules.owner != unit.GetOwner() ||
        &rules.units != &grants.players.at(unit.GetOwner()).movement.units)
        throw std::invalid_argument("planner needs the unit owner's movement roster and one plot per map cell");
    m_unit = &unit;
    grants_ = &grants;
    placement_ = &rules;
    rules.plot = [&map = rules.map, plots](PlotCoord p) -> const auto& {
        const auto* tile = map.GetPlot(p);
        if (!tile) throw std::out_of_range("planner movement query outside map");
        return plots[tile->index];
    };
    rules.location = [&grants](const auto& u) { return unitRecord(grants, u).GetLocation(); };
    rules.delayed_death = [&grants](const auto& u) { return unitRecord(grants, u).operations.IsDelayedDeath(); };
    rules.dead = [&grants](const auto& u) { return unitRecord(grants, u).health.IsDead(); };
    rules.zoc = [&grants](const auto& u) { return unitRecord(grants, u).zoc; };
    rules.unit_layer = [&grants](int owner, unsigned id, PlotCoord p) {
        return grants.occupants.GetUnitLayerID({owner, id}, p.x, p.y);
    };
    rules.occupants = [&grants, entries = std::vector<const Simulation::Movement::Unit*>{}]
        (PlotCoord p, int layer) mutable -> Simulation::Movement::Occupants {
        entries.clear();
        for (auto key : grants.occupants.GetUnits(p, layer)) entries.push_back(occupant(grants, key));
        return entries;
    };
}

const Simulation::Movement::Unit& Instance::movementUnit() const {
    if (!grants_ || m_unit->GetOwner() != placement_->owner)
        throw std::logic_error("planner requires the unit owner's placement binding");
    return placement_->units.at(m_unit->GetID());
}

const Formation::Instance* Instance::formation() const {
    const auto* result = grants_->players.at(m_unit->GetOwner()).movement.GetFormation(m_unit->GetID());
    if (result && result != &placement_->formation)
        throw std::logic_error("planner placement is bound to a different formation");
    return result;
}

void Instance::bindSearch(Formation::Movement& pool, const Map::Player::Visibility::Instance& visibility,
                          Simulation::Movement::Parameters parameters) {
    if (!placement_ || pool.map != &placement_->map || visibility.GetPlayerID() != placement_->owner)
        throw std::invalid_argument("planner requires its map's finder pool and owner visibility");
    pool_ = &pool;
    visibility_ = &visibility;
    parameters_ = parameters;
    placement_->visible = [&visibility](int, PlotCoord p) { return visibility.IsVisible(p); };
    placement_->hidden_visible = [&visibility](int, PlotCoord p) {
        return visibility.IsLayerVisible(p, visibility.GetParent().GetHiddenVisibilityLayerID(0));
    };
}

void Instance::bindFinder(Formation::MovementPathFinder& finder) const {
    const auto& rules = *placement_;
    rules.BindPath(finder.path);
    auto& q = finder.path.queries;
    q.player_visibility = [this](int) -> const auto& { return *visibility_; };
    q.is_automated = [this](unsigned id) {
        return grants_->players.at(placement_->owner).units.at(id).operations.IsAutomated();
    };
    q.feature = [&rules](PlotCoord p) { return rules.plot(p).path_feature; };
    q.influence = [&rules](PlotCoord p) { return rules.plot(p).influence; };
    q.canyon = [&rules](PlotCoord p) { return rules.plot(p).canyon; };
    q.hills = [&rules](PlotCoord p) { return rules.plot(p).hills; };
    q.edge = [this, &rules, &finder](PlotCoord a, PlotCoord b) {
        const auto& from = rules.plot(a);
        const auto& to = rules.plot(b);
        const auto& group = rules.formation;
        const auto* routes = finder.path.queries.portals;
        const auto* portal = routes ? routes->GetPortalAtPlot(a) : nullptr;
        const Simulation::Terrain::Edges edges{.river_crossings = from.river_crossings};
        return Rules::Movement::Instance{parameters_, finder.path.grid, from, to,
            group.GetIgnores(rules.units, to.terrain, to.feature), group.CanEmbark(),
            edges.IsRiverCrossing(rules.map.GetDirectionToPlot(a, b)), portal && portal->HasExitAt(b), {}, &group};
    };
    auto& reach = finder.reach;
    reach.plot = [&rules](PlotCoord p) { return &rules.plot(p); };
    reach.district_hit_points = [](int type) {
        const auto* district = Definitions::GetDistrictDefinitions().At(unsigned(type));
        return district ? district->GetHitPoints() : std::nullopt;
    };
    reach.is_unit = [this, &rules](PlotCoord p) {
        return Simulation::Initialization::GetUnitCount(*grants_, *rules.map.GetPlot(p)) > 0;
    };
    reach.units = [this, entries = std::vector<Simulation::Movement::SearchOccupant>{}]
        (PlotCoord p, int layer) mutable -> std::span<const Simulation::Movement::SearchOccupant> {
        entries.clear();
        for (auto key : grants_->occupants.GetUnits(p, layer))
            entries.push_back({key.owner, occupant(*grants_, key)});
        return entries;
    };
    reach.in_zoc = [&rules](PlotCoord p) {
        return rules.IsSlowedByZOC(rules.formation.GetLocation(), p, std::nullopt);
    };
}

// Linux XP2 RVA 0x21b8910
bool Instance::CanReach(const PlotCoord& location, unsigned numTurns, bool movesRemain,
                        unsigned distance, PlotCoord* goodLocation) const {
    if (distance && !placement_) throw std::logic_error("planner requires formation placement rules");
    for (unsigned i = 0; i < m_availablePlots.size(); ++i) {
        const auto& move = m_availablePlots.data()[i];
        const auto& plot = move.ReachablePosition;
        if (distance ? unsigned(placement_->map.GetPlotDistance(plot, location)) != distance
                     : plot != location) continue;
        if (move.NumTurns > numTurns || (movesRemain && move.MovesRemaining.raw <= 0)) continue;
        if (distance) {
            if (!formation()) throw std::logic_error("planner unit has no formation");
            const auto layer = m_unit->GetLocationLayer(grants_->occupants);
            const auto occupants = placement_->occupants(plot, layer);
            if (placement_->GetFriendlyUnitsOfTypeCount(occupants, false) && plot != m_unit->GetLocation())
                continue;
        }
        if (goodLocation) *goodLocation = plot;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21b8a70
bool Instance::TurnsTo(const PlotCoord& location, unsigned& numTurns, FixedPointT<8>& movesLeft) const {
    for (const auto& move : *this) {
        if (move.ReachablePosition != location) continue;
        numTurns = move.NumTurns;
        movesLeft = move.MovesRemaining;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    for (const auto& target : m_availableTargets)
        if (target.TargetId == id && (targetType == AiTargetType{-1} || targetType == target.TargetType))
            return &target;
    return nullptr;
}

// Linux XP2 RVA 0x21b9d80
const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }

// Linux XP2 RVA 0x21b9d90
size_t Instance::size() const { return m_availablePlots.size(); }

// XP2 pending 0x21bbda0
Instance::Instance(const GameCore::AI::Planning::Instance &) {
    /* XP2 assembly
    0x21bbda0: push   r15
    0x21bbda2: push   r14
    0x21bbda4: push   rbx
    0x21bbda5: mov    r14,rsi
    0x21bbda8: mov    rbx,rdi
    0x21bbdab: mov    rax,QWORD PTR [r14+0x10]
    0x21bbdaf: mov    QWORD PTR [rbx+0x10],rax
    0x21bbdb3: movups xmm0,XMMWORD PTR [r14]
    0x21bbdb7: movups XMMWORD PTR [rbx],xmm0
    0x21bbdba: lea    rdi,[rbx+0x18]
    0x21bbdbe: lea    rsi,[r14+0x18]
    0x21bbdc2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21bbdc7: mov    al,BYTE PTR [r14+0x2a]
    0x21bbdcb: mov    BYTE PTR [rbx+0x2a],al
    0x21bbdce: movzx  eax,WORD PTR [r14+0x28]
    0x21bbdd3: mov    WORD PTR [rbx+0x28],ax
    0x21bbdd7: mov    rax,QWORD PTR [r14+0x20]
    0x21bbddb: mov    QWORD PTR [rbx+0x20],rax
    0x21bbddf: lea    r15,[rbx+0x30]
    0x21bbde3: lea    rsi,[r14+0x30]
    0x21bbde7: mov    rdi,r15
    0x21bbdea: call   1f70870 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21bbdef: lea    rdi,[rbx+0x48]
    0x21bbdf3: lea    rsi,[r14+0x48]
    0x21bbdf7: call   1f9bc50 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21bbdfc: mov    al,BYTE PTR [r14+0x60]
    0x21bbe00: mov    BYTE PTR [rbx+0x60],al
    0x21bbe03: pop    rbx
    0x21bbe04: pop    r14
    0x21bbe06: pop    r15
    0x21bbe08: ret
    0x21bbe09: mov    rbx,rax
    0x21bbe0c: mov    rdi,r15
    0x21bbe0f: call   1fa75f0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bbe14: mov    rdi,rbx
    0x21bbe17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21bbda0);
}

// Linux XP2 RVA 0x294a970
bool Instance::GetsCombatInfo() const { return true; }

// XP2 pending 0x21ba120
Instance::MoveInformation::MoveInformation(Instance::MoveInformation &&) {
    /* XP2 assembly
    0x21ba120: push   r14
    0x21ba122: push   rbx
    0x21ba123: push   rax
    0x21ba124: mov    r14,rsi
    0x21ba127: mov    rbx,rdi
    0x21ba12a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba12f: mov    eax,DWORD PTR [r14+0x8]
    0x21ba133: mov    DWORD PTR [rbx+0x8],eax
    0x21ba136: add    rbx,0xc
    0x21ba13a: add    r14,0xc
    0x21ba13e: mov    rdi,rbx
    0x21ba141: mov    rsi,r14
    0x21ba144: add    rsp,0x8
    0x21ba148: pop    rbx
    0x21ba149: pop    r14
    0x21ba14b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x21ba120);
}

// Linux XP2 RVA 0x21ba370
Instance::MoveInformation::MoveInformation() : ReachablePosition(PlotCoord::Default()) {}

// Linux XP2 RVA 0x21bbfa0
Instance::MoveInformation::MoveInformation(const Instance::MoveInformation&) = default;

// Linux XP2 RVA 0x21b9870
Instance::TargetInformation::TargetInformation()
    : TargetType{-1}, TargetLocation(PlotCoord::Default()), NumAttackPositions(0), AttackTurn{},
      ExpectedDamage{}, ExpectedSelfDamage{}, ExpectedReturnDamage{}, ExpectedTargetReturnDamage{}, IsKillAttack{} {
    for (auto& position : AttackPositions) position = PlotCoord::Default();
}

// XP2 pending 0x21ba290
Instance::TargetInformation::TargetInformation(Instance::TargetInformation &&) {
    /* XP2 assembly
    0x21ba290: push   r15
    0x21ba292: push   r14
    0x21ba294: push   r13
    0x21ba296: push   r12
    0x21ba298: push   rbx
    0x21ba299: mov    r15,rsi
    0x21ba29c: mov    r14,rdi
    0x21ba29f: mov    eax,DWORD PTR [r15]
    0x21ba2a2: mov    DWORD PTR [r14],eax
    0x21ba2a5: lea    rdi,[r14+0x8]
    0x21ba2a9: lea    rsi,[r15+0x8]
    0x21ba2ad: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x21ba2b2: lea    rdi,[r14+0x10]
    0x21ba2b6: lea    rsi,[r15+0x10]
    0x21ba2ba: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba2bf: mov    eax,DWORD PTR [r15+0x18]
    0x21ba2c3: mov    DWORD PTR [r14+0x18],eax
    0x21ba2c7: lea    r12,[r15+0x1c]
    0x21ba2cb: lea    rbx,[r14+0x1c]
    0x21ba2cf: mov    r13d,0x6
    0x21ba2d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21ba2e0: mov    rdi,rbx
    0x21ba2e3: mov    rsi,r12
    0x21ba2e6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba2eb: add    r12,0x8
    0x21ba2ef: add    rbx,0x8
    0x21ba2f3: add    r13,0xffffffffffffffff
    0x21ba2f7: jne    21ba2e0
    0x21ba2f9: movups xmm0,XMMWORD PTR [r15+0xba]
    0x21ba301: movups XMMWORD PTR [r14+0xba],xmm0
    0x21ba309: movups xmm0,XMMWORD PTR [r15+0xac]
    0x21ba311: movups XMMWORD PTR [r14+0xac],xmm0
    0x21ba319: movups xmm0,XMMWORD PTR [r15+0x9c]
    0x21ba321: movups XMMWORD PTR [r14+0x9c],xmm0
    0x21ba329: movups xmm0,XMMWORD PTR [r15+0x8c]
    0x21ba331: movups XMMWORD PTR [r14+0x8c],xmm0
    0x21ba339: movups xmm0,XMMWORD PTR [r15+0x4c]
    0x21ba33e: movups xmm1,XMMWORD PTR [r15+0x5c]
    0x21ba343: movups xmm2,XMMWORD PTR [r15+0x6c]
    0x21ba348: movups xmm3,XMMWORD PTR [r15+0x7c]
    0x21ba34d: movups XMMWORD PTR [r14+0x7c],xmm3
    0x21ba352: movups XMMWORD PTR [r14+0x6c],xmm2
    0x21ba357: movups XMMWORD PTR [r14+0x5c],xmm1
    0x21ba35c: movups XMMWORD PTR [r14+0x4c],xmm0
    0x21ba361: pop    rbx
    0x21ba362: pop    r12
    0x21ba364: pop    r13
    0x21ba366: pop    r14
    0x21ba368: pop    r15
    0x21ba36a: ret
    */
    xp2::unimplemented(0x21ba290);
}

// Linux XP2 RVA 0x21bc050
Instance::TargetInformation::TargetInformation(const Instance::TargetInformation&) = default;

} // namespace GameCore::AI::Planning
