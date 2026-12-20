#include "Simulation/Components/Game.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"

namespace GameCore::AI {
namespace {
const Game::GlobalParameters& parameters() {
    if (const auto* rules = Context::Globals::GetParameters()) return *rules;
    return Context::Globals::GetGame()->GetParameters();
}

const Simulation::Initialization::Initializer& activePlayers() {
    const auto* components = Context::Globals::GetGame()->components;
    return components && components->state ? components->state->game : Context::Globals::GetContext()->GetStream().game;
}

bool isBarbarian(const Player::Instance* player) {
    return player->GetLevel(player->game->config) == Simulation::Initialization::barbarian;
}
} // namespace

// XP2 pending 0x20f4660
AutoVariableString MayhemTracker::toString() const {
    /* XP2 assembly
    0x20f4660: push   r14
    0x20f4662: push   rbx
    0x20f4663: push   rax
    0x20f4664: mov    r14,rsi
    0x20f4667: mov    rbx,rdi
    0x20f466a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20f466f: mov    esi,0x10
    0x20f4674: mov    rdi,rbx
    0x20f4677: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20f467c: movss  xmm0,DWORD PTR [r14]
    0x20f4681: cvtss2sd xmm0,xmm0
    0x20f4685: lea    rsi,[rip+0xd22602]        # 2e16c8e <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x21e>
    0x20f468c: mov    al,0x1
    0x20f468e: mov    rdi,rbx
    0x20f4691: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20f4696: mov    rax,rbx
    0x20f4699: add    rsp,0x8
    0x20f469d: pop    rbx
    0x20f469e: pop    r14
    0x20f46a0: ret
    0x20f46a1: mov    r14,rax
    0x20f46a4: mov    rdi,rbx
    0x20f46a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f46ac: mov    rdi,r14
    0x20f46af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f4660);
}

// Linux XP2 RVA 0x20f46c0
MayhemTracker::MayhemTracker() : m_currentMayhem(0.0f) {}

// Linux XP2 RVA 0x20f46d0
MayhemTracker::~MayhemTracker() = default;

// Linux XP2 RVA 0x20f46e0
void MayhemTracker::Reset(GlobalAi&) {
    m_currentMayhem = 0.0f;
}

// Linux XP2 RVA 0x20f4750
void MayhemTracker::LogCombatEvent(const Combat::Results& results) {
    /* XP2 assembly
    0x20f4750: push   rbp
    0x20f4751: push   r15
    0x20f4753: push   r14
    0x20f4755: push   r13
    0x20f4757: push   r12
    0x20f4759: push   rbx
    0x20f475a: sub    rsp,0x48
    0x20f475e: mov    rbp,rsi
    0x20f4761: mov    QWORD PTR [rsp+0x8],rdi
    0x20f4766: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f476b: mov    rdi,rax
    0x20f476e: call   1f40980 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT() const@plt>
    0x20f4773: movss  DWORD PTR [rsp+0x1c],xmm0
    0x20f4779: xor    esi,esi
    0x20f477b: mov    rdi,rbp
    0x20f477e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f4783: mov    rbx,rax
    0x20f4786: mov    esi,0x1
    0x20f478b: mov    rdi,rbp
    0x20f478e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f4793: mov    r12,rax
    0x20f4796: mov    esi,0x2
    0x20f479b: mov    rdi,rbp
    0x20f479e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47a3: xor    esi,esi
    0x20f47a5: mov    rdi,rbp
    0x20f47a8: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47ad: mov    r13,rax
    0x20f47b0: mov    esi,0x1
    0x20f47b5: mov    rdi,rbp
    0x20f47b8: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47bd: mov    r14,rax
    0x20f47c0: test   rbx,rbx
    0x20f47c3: je     20f47cf
    0x20f47c5: mov    rdi,rbx
    0x20f47c8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f47cd: jmp    20f47d7
    0x20f47cf: mov    rdi,r13
    0x20f47d2: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20f47d7: mov    r15d,eax
    0x20f47da: test   r12,r12
    0x20f47dd: je     20f47e9
    0x20f47df: mov    rdi,r12
    0x20f47e2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f47e7: jmp    20f4807
    0x20f47e9: test   r14,r14
    0x20f47ec: je     20f4a23
    0x20f47f2: mov    esi,0x1
    0x20f47f7: mov    rdi,rbp
    0x20f47fa: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47ff: mov    rdi,rax
    0x20f4802: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x20f4807: mov    QWORD PTR [rsp+0x10],rax
    0x20f480c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f4811: mov    rdi,rax
    0x20f4814: mov    esi,r15d
    0x20f4817: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x20f481c: test   al,al
    0x20f481e: jne    20f4836
    0x20f4820: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f4825: mov    rdi,rax
    0x20f4828: mov    rsi,QWORD PTR [rsp+0x10]
    0x20f482d: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x20f4832: test   al,al
    0x20f4834: je     20f4851
    0x20f4836: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f483b: mov    rdi,rax
    0x20f483e: call   1ee1cb0 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const@plt>
    0x20f4843: lea    rax,[rip+0xd2231b]        # 2e16b65 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xf5>
    0x20f484a: mov    QWORD PTR [rsp+0x20],rax
    0x20f484f: jmp    20f4863
    0x20f4851: lea    rax,[rip+0xd22312]        # 2e16b6a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xfa>
    0x20f4858: mov    QWORD PTR [rsp+0x20],rax
    0x20f485d: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x20f4863: mov    rax,QWORD PTR [rsp+0x8]
    0x20f4868: movss  xmm1,DWORD PTR [rax]
    0x20f486c: movss  DWORD PTR [rsp+0x1c],xmm0
    0x20f4872: addss  xmm1,xmm0
    0x20f4876: movss  DWORD PTR [rax],xmm1
    0x20f487a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f487f: mov    rcx,QWORD PTR [rax]
    0x20f4882: mov    esi,0x4be7ead8
    0x20f4887: mov    rdi,rax
    0x20f488a: call   QWORD PTR [rcx+0x48]
    0x20f488d: mov    rbp,rax
    0x20f4890: test   rbp,rbp
    0x20f4893: je     20f4976
    0x20f4899: mov    DWORD PTR [rsp+0x3c],r15d
    0x20f489e: mov    QWORD PTR [rsp+0x28],r13
    0x20f48a3: mov    QWORD PTR [rsp+0x30],r14
    0x20f48a8: mov    rax,QWORD PTR [rbp+0x0]
    0x20f48ac: mov    rax,QWORD PTR [rax+0x10]
    0x20f48b0: mov    QWORD PTR [rsp+0x40],rax
    0x20f48b5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f48ba: mov    rdi,rax
    0x20f48bd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f48c2: mov    DWORD PTR [rsp+0x38],eax
    0x20f48c6: lea    r14,[rip+0xd0604d]        # 2dfa91a <_fini+0x946>
    0x20f48cd: mov    r15,rbx
    0x20f48d0: mov    r13,r14
    0x20f48d3: test   r15,r15
    0x20f48d6: je     20f48fd
    0x20f48d8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f48dd: mov    rbx,rax
    0x20f48e0: mov    rdi,r15
    0x20f48e3: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f48e8: mov    rdi,rbx
    0x20f48eb: mov    esi,eax
    0x20f48ed: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f48f2: mov    rdi,rax
    0x20f48f5: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f48fa: mov    r13,rax
    0x20f48fd: test   r12,r12
    0x20f4900: je     20f4927
    0x20f4902: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4907: mov    rbx,rax
    0x20f490a: mov    rdi,r12
    0x20f490d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4912: mov    rdi,rbx
    0x20f4915: mov    esi,eax
    0x20f4917: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f491c: mov    rdi,rax
    0x20f491f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4924: mov    r14,rax
    0x20f4927: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x20f492d: cvtss2sd xmm0,xmm0
    0x20f4931: mov    rax,QWORD PTR [rsp+0x8]
    0x20f4936: movss  xmm1,DWORD PTR [rax]
    0x20f493a: cvtss2sd xmm1,xmm1
    0x20f493e: lea    rsi,[rip+0xd221fb]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f4945: mov    al,0x2
    0x20f4947: mov    rdi,rbp
    0x20f494a: mov    edx,DWORD PTR [rsp+0x38]
    0x20f494e: mov    rcx,QWORD PTR [rsp+0x20]
    0x20f4953: mov    r8d,DWORD PTR [rsp+0x3c]
    0x20f4958: mov    r9,r13
    0x20f495b: push   r14
    0x20f495d: push   QWORD PTR [rsp+0x18]
    0x20f4961: call   QWORD PTR [rsp+0x50]
    0x20f4965: add    rsp,0x10
    0x20f4969: mov    r14,QWORD PTR [rsp+0x30]
    0x20f496e: mov    r13,QWORD PTR [rsp+0x28]
    0x20f4973: mov    rbx,r15
    0x20f4976: test   rbx,rbx
    0x20f4979: je     20f4999
    0x20f497b: test   r12,r12
    0x20f497e: je     20f4999
    0x20f4980: mov    rdi,r12
    0x20f4983: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f4988: test   al,al
    0x20f498a: je     20f49f5
    0x20f498c: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4991: mov    rsi,rbx
    0x20f4994: mov    rdx,r12
    0x20f4997: jmp    20f4a10
    0x20f4999: test   r12,r12
    0x20f499c: je     20f49c3
    0x20f499e: test   r13,r13
    0x20f49a1: je     20f49c3
    0x20f49a3: mov    rdi,r12
    0x20f49a6: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f49ab: test   al,al
    0x20f49ad: je     20f4a60
    0x20f49b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f49b8: mov    rsi,r13
    0x20f49bb: mov    rdx,r12
    0x20f49be: jmp    20f4aa6
    0x20f49c3: test   rbx,rbx
    0x20f49c6: je     20f4ab9
    0x20f49cc: test   r14,r14
    0x20f49cf: je     20f4ab9
    0x20f49d5: mov    rdi,r14
    0x20f49d8: call   1e3c5e0 <GameCore::District::Instance::HasMaxDamage() const@plt>
    0x20f49dd: test   al,al
    0x20f49df: je     20f4a8f
    0x20f49e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f49ea: mov    rsi,rbx
    0x20f49ed: mov    rdx,r14
    0x20f49f0: jmp    20f4a77
    0x20f49f5: mov    rdi,rbx
    0x20f49f8: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f49fd: test   al,al
    0x20f49ff: je     20f4ab9
    0x20f4a05: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4a0a: mov    rsi,r12
    0x20f4a0d: mov    rdx,rbx
    0x20f4a10: add    rsp,0x48
    0x20f4a14: pop    rbx
    0x20f4a15: pop    r12
    0x20f4a17: pop    r13
    0x20f4a19: pop    r14
    0x20f4a1b: pop    r15
    0x20f4a1d: pop    rbp
    0x20f4a1e: jmp    1e5eaf0 <GameCore::AI::MayhemTracker::LogDeath(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x20f4a23: mov    QWORD PTR [rsp+0x20],rbx
    0x20f4a28: mov    QWORD PTR [rsp+0x28],r13
    0x20f4a2d: mov    QWORD PTR [rsp+0x30],r14
    0x20f4a32: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20f4a37: mov    r14,rax
    0x20f4a3a: mov    rax,QWORD PTR [r14]
    0x20f4a3d: mov    rbx,QWORD PTR [rax+0x78]
    0x20f4a41: mov    rdi,rbp
    0x20f4a44: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x20f4a49: mov    rdi,r14
    0x20f4a4c: mov    rsi,rax
    0x20f4a4f: call   rbx
    0x20f4a51: test   rax,rax
    0x20f4a54: je     20f4ac8
    0x20f4a56: mov    rdi,rax
    0x20f4a59: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x20f4a5e: jmp    20f4acd
    0x20f4a60: mov    rdi,r13
    0x20f4a63: call   1e3c5e0 <GameCore::District::Instance::HasMaxDamage() const@plt>
    0x20f4a68: test   al,al
    0x20f4a6a: je     20f4ab9
    0x20f4a6c: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4a71: mov    rsi,r12
    0x20f4a74: mov    rdx,r13
    0x20f4a77: mov    rcx,QWORD PTR [rsp+0x10]
    0x20f4a7c: add    rsp,0x48
    0x20f4a80: pop    rbx
    0x20f4a81: pop    r12
    0x20f4a83: pop    r13
    0x20f4a85: pop    r14
    0x20f4a87: pop    r15
    0x20f4a89: pop    rbp
    0x20f4a8a: jmp    1fa91f0 <GameCore::AI::MayhemTracker::LogDeath(GameCore::Unit::Instance const*, GameCore::District::Instance const*, GameCore::PlayerTypes)@plt>
    0x20f4a8f: mov    rdi,rbx
    0x20f4a92: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f4a97: test   al,al
    0x20f4a99: je     20f4ab9
    0x20f4a9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4aa0: mov    rsi,r14
    0x20f4aa3: mov    rdx,rbx
    0x20f4aa6: add    rsp,0x48
    0x20f4aaa: pop    rbx
    0x20f4aab: pop    r12
    0x20f4aad: pop    r13
    0x20f4aaf: pop    r14
    0x20f4ab1: pop    r15
    0x20f4ab3: pop    rbp
    0x20f4ab4: jmp    1e4aa90 <GameCore::AI::MayhemTracker::LogDeath(GameCore::District::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x20f4ab9: add    rsp,0x48
    0x20f4abd: pop    rbx
    0x20f4abe: pop    r12
    0x20f4ac0: pop    r13
    0x20f4ac2: pop    r14
    0x20f4ac4: pop    r15
    0x20f4ac6: pop    rbp
    0x20f4ac7: ret
    0x20f4ac8: mov    eax,0xffffffff
    0x20f4acd: mov    QWORD PTR [rsp+0x10],rax
    0x20f4ad2: mov    r14,QWORD PTR [rsp+0x30]
    0x20f4ad7: mov    r13,QWORD PTR [rsp+0x28]
    0x20f4adc: mov    rbx,QWORD PTR [rsp+0x20]
    0x20f4ae1: jmp    20f480c
    */
    using Simulation::RangedOperations::Slot;
    const auto& rules = parameters();
    const auto* attacker = results.GetUnit(Slot::attacker);
    const auto* defender = results.GetUnit(Slot::defender);
    const auto* source = results.GetDistrict(Slot::attacker);
    const auto* target = results.GetDistrict(Slot::defender);
    if (!attacker && !source) return;
    const auto& players = activePlayers();
    const int first = attacker ? attacker->xp.state.unit.GetOwner() : source->site.owner;
    int second = -1;
    if (defender) second = defender->xp.state.unit.GetOwner();
    else if (target) second = results.GetCombatMember(Slot::defender)->GetPlayer();
    else if (const auto* map = players.GetMap()) {
        if (const auto* plot = map->grid.GetPlotCheckInvalid(results.GetLocation()))
            second = map->View(plot->index).tile().GetOwner();
    }
    m_currentMayhem += players.IsBarbarian(first) || players.IsBarbarian(second)
        ? rules.MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() : rules.MAYHEM_UNIT_COMBAT();
    if (attacker && defender) {
        const auto& a = attacker->xp.state.unit;
        const auto& d = defender->xp.state.unit;
        if (d.health.IsDead()) LogDeath(&a, &d);
        else if (a.health.IsDead()) LogDeath(&d, &a);
    } else if ((source && defender) || (attacker && target)) {
        const auto& unit = (source ? defender : attacker)->xp.state.unit;
        const auto* district = source ? source : target;
        // Ranged district views expose the resolved definition flag, without a native instance.
        if (source && unit.health.IsDead()) LogDeath(static_cast<const District::Instance*>(nullptr), &unit);
        else if (district->HasMaxDamage()) {
            const bool barbarian = unit.IsBarbarian(players);
            if (district->site.city_center)
                m_currentMayhem += barbarian ? rules.MAYHEM_CITY_DEATH_WITH_BARBARIANS() : rules.MAYHEM_CITY_DEATH();
            else
                m_currentMayhem += barbarian ? rules.MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() : rules.MAYHEM_DISTRICT_DEATH();
        } else if (target && unit.health.IsDead()) LogDeath(static_cast<const District::Instance*>(nullptr), &unit);
    }
}

// Linux XP2 RVA 0x20f4af0
void MayhemTracker::LogDeath(const Unit::Instance* attacker, const Unit::Instance* deadDefender) {
    const auto& rules = parameters();
    const auto& players = activePlayers();
    m_currentMayhem += attacker->IsBarbarian(players) || deadDefender->IsBarbarian(players)
        ? rules.MAYHEM_UNIT_DEATH_WITH_BARBARIANS() : rules.MAYHEM_UNIT_DEATH();
}

// Linux XP2 RVA 0x20f4c60
void MayhemTracker::LogDeath(const District::Instance*, const Unit::Instance*) {
    m_currentMayhem += parameters().MAYHEM_UNIT_DEATH();
}

// XP2 pending 0x20f4d90
void MayhemTracker::LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::District::Instance * deadDistrict, GameCore::PlayerTypes districtOwner) {
    /* XP2 assembly
    0x20f4d90: push   rbp
    0x20f4d91: push   r15
    0x20f4d93: push   r14
    0x20f4d95: push   r13
    0x20f4d97: push   r12
    0x20f4d99: push   rbx
    0x20f4d9a: sub    rsp,0x28
    0x20f4d9e: mov    r13d,ecx
    0x20f4da1: mov    rbp,rdx
    0x20f4da4: mov    r14,rsi
    0x20f4da7: mov    r12,rdi
    0x20f4daa: mov    rdi,rbp
    0x20f4dad: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20f4db2: mov    ebx,eax
    0x20f4db4: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f4db9: mov    rdi,rax
    0x20f4dbc: mov    esi,ebx
    0x20f4dbe: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f4dc3: mov    rdi,rax
    0x20f4dc6: call   1fa87a0 <GameCore::Definition::District::IsCityCenter() const@plt>
    0x20f4dcb: mov    ebx,eax
    0x20f4dcd: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4dd2: mov    rdi,rax
    0x20f4dd5: test   bl,bl
    0x20f4dd7: je     20f4de0
    0x20f4dd9: call   1f29b30 <GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH() const@plt>
    0x20f4dde: jmp    20f4de5
    0x20f4de0: call   1e84e10 <GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH() const@plt>
    0x20f4de5: movss  DWORD PTR [rsp+0x8],xmm0
    0x20f4deb: mov    rdi,r14
    0x20f4dee: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4df3: test   al,al
    0x20f4df5: mov    QWORD PTR [rsp+0x20],rbp
    0x20f4dfa: je     20f4e0f
    0x20f4dfc: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4e01: mov    rdi,rax
    0x20f4e04: test   bl,bl
    0x20f4e06: je     20f4e1e
    0x20f4e08: call   1e6b310 <GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH_WITH_BARBARIANS() const@plt>
    0x20f4e0d: jmp    20f4e23
    0x20f4e0f: lea    r15,[rip+0xd21d6b]        # 2e16b81 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x111>
    0x20f4e16: movss  xmm0,DWORD PTR [rsp+0x8]
    0x20f4e1c: jmp    20f4e2a
    0x20f4e1e: call   1f5a020 <GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() const@plt>
    0x20f4e23: lea    r15,[rip+0xd21d52]        # 2e16b7c <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x10c>
    0x20f4e2a: movss  DWORD PTR [rsp+0x8],xmm0
    0x20f4e30: movss  xmm1,DWORD PTR [r12]
    0x20f4e36: addss  xmm1,xmm0
    0x20f4e3a: movss  DWORD PTR [r12],xmm1
    0x20f4e40: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4e45: mov    rcx,QWORD PTR [rax]
    0x20f4e48: mov    esi,0x4be7ead8
    0x20f4e4d: mov    rdi,rax
    0x20f4e50: call   QWORD PTR [rcx+0x48]
    0x20f4e53: mov    rbp,rax
    0x20f4e56: test   rbp,rbp
    0x20f4e59: je     20f4f15
    0x20f4e5f: mov    rax,QWORD PTR [rbp+0x0]
    0x20f4e63: mov    rax,QWORD PTR [rax+0x10]
    0x20f4e67: mov    QWORD PTR [rsp+0x18],rax
    0x20f4e6c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f4e71: mov    rdi,rax
    0x20f4e74: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f4e79: mov    DWORD PTR [rsp+0xc],eax
    0x20f4e7d: mov    rdi,r14
    0x20f4e80: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4e85: mov    QWORD PTR [rsp+0x10],r13
    0x20f4e8a: mov    r13d,eax
    0x20f4e8d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4e92: mov    rbx,rax
    0x20f4e95: mov    rdi,r14
    0x20f4e98: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4e9d: mov    rdi,rbx
    0x20f4ea0: mov    esi,eax
    0x20f4ea2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f4ea7: mov    rdi,rax
    0x20f4eaa: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4eaf: mov    r14,rax
    0x20f4eb2: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f4eb7: mov    rbx,rax
    0x20f4eba: mov    rdi,QWORD PTR [rsp+0x20]
    0x20f4ebf: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20f4ec4: mov    rdi,rbx
    0x20f4ec7: mov    esi,eax
    0x20f4ec9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f4ece: mov    rdi,rax
    0x20f4ed1: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x20f4ed6: mov    rbx,rax
    0x20f4ed9: movss  xmm0,DWORD PTR [rsp+0x8]
    0x20f4edf: cvtss2sd xmm0,xmm0
    0x20f4ee3: movss  xmm1,DWORD PTR [r12]
    0x20f4ee9: cvtss2sd xmm1,xmm1
    0x20f4eed: lea    rsi,[rip+0xd21c4c]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f4ef4: mov    al,0x2
    0x20f4ef6: mov    rdi,rbp
    0x20f4ef9: mov    edx,DWORD PTR [rsp+0xc]
    0x20f4efd: mov    rcx,r15
    0x20f4f00: mov    r8d,r13d
    0x20f4f03: mov    r9,r14
    0x20f4f06: push   rbx
    0x20f4f07: push   QWORD PTR [rsp+0x18]
    0x20f4f0b: call   QWORD PTR [rsp+0x28]
    0x20f4f0f: add    rsp,0x38
    0x20f4f13: jmp    20f4f19
    0x20f4f15: add    rsp,0x28
    0x20f4f19: pop    rbx
    0x20f4f1a: pop    r12
    0x20f4f1c: pop    r13
    0x20f4f1e: pop    r14
    0x20f4f20: pop    r15
    0x20f4f22: pop    rbp
    0x20f4f23: ret
    */
    xp2::unimplemented(0x20f4d90);
}

// XP2 pending 0x20f4f30
void MayhemTracker::LogCombatEvent(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender) {
    /* XP2 assembly
    0x20f4f30: push   rbp
    0x20f4f31: push   r15
    0x20f4f33: push   r14
    0x20f4f35: push   r13
    0x20f4f37: push   r12
    0x20f4f39: push   rbx
    0x20f4f3a: sub    rsp,0x28
    0x20f4f3e: mov    r14,rdx
    0x20f4f41: mov    r13,rsi
    0x20f4f44: mov    r12,rdi
    0x20f4f47: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4f4c: mov    rdi,rax
    0x20f4f4f: call   1f40980 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT() const@plt>
    0x20f4f54: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f4f5a: mov    rdi,r13
    0x20f4f5d: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4f62: test   al,al
    0x20f4f64: jne    20f4f72
    0x20f4f66: mov    rdi,r14
    0x20f4f69: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4f6e: test   al,al
    0x20f4f70: je     20f4f88
    0x20f4f72: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4f77: mov    rdi,rax
    0x20f4f7a: call   1ee1cb0 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const@plt>
    0x20f4f7f: lea    r15,[rip+0xd21bdf]        # 2e16b65 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xf5>
    0x20f4f86: jmp    20f4f95
    0x20f4f88: lea    r15,[rip+0xd21bdb]        # 2e16b6a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xfa>
    0x20f4f8f: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f4f95: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f4f9b: movss  xmm1,DWORD PTR [r12]
    0x20f4fa1: addss  xmm1,xmm0
    0x20f4fa5: movss  DWORD PTR [r12],xmm1
    0x20f4fab: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4fb0: mov    rcx,QWORD PTR [rax]
    0x20f4fb3: mov    esi,0x4be7ead8
    0x20f4fb8: mov    rdi,rax
    0x20f4fbb: call   QWORD PTR [rcx+0x48]
    0x20f4fbe: mov    rbx,rax
    0x20f4fc1: test   rbx,rbx
    0x20f4fc4: je     20f508f
    0x20f4fca: mov    rax,QWORD PTR [rbx]
    0x20f4fcd: mov    rax,QWORD PTR [rax+0x10]
    0x20f4fd1: mov    QWORD PTR [rsp+0x20],rax
    0x20f4fd6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f4fdb: mov    rdi,rax
    0x20f4fde: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f4fe3: mov    DWORD PTR [rsp+0xc],eax
    0x20f4fe7: mov    rdi,r13
    0x20f4fea: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4fef: mov    DWORD PTR [rsp+0x8],eax
    0x20f4ff3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4ff8: mov    rbp,rax
    0x20f4ffb: mov    rdi,r13
    0x20f4ffe: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f5003: mov    rdi,rbp
    0x20f5006: mov    esi,eax
    0x20f5008: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f500d: mov    rdi,rax
    0x20f5010: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f5015: mov    QWORD PTR [rsp+0x18],rax
    0x20f501a: mov    rdi,r14
    0x20f501d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f5022: mov    QWORD PTR [rsp+0x10],rax
    0x20f5027: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f502c: mov    r13,r15
    0x20f502f: mov    r15,rax
    0x20f5032: mov    rdi,r14
    0x20f5035: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f503a: mov    rdi,r15
    0x20f503d: mov    esi,eax
    0x20f503f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f5044: mov    rdi,rax
    0x20f5047: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f504c: mov    rbp,rax
    0x20f504f: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f5055: cvtss2sd xmm0,xmm0
    0x20f5059: movss  xmm1,DWORD PTR [r12]
    0x20f505f: cvtss2sd xmm1,xmm1
    0x20f5063: lea    rsi,[rip+0xd21ad6]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f506a: mov    al,0x2
    0x20f506c: mov    rdi,rbx
    0x20f506f: mov    edx,DWORD PTR [rsp+0xc]
    0x20f5073: mov    rcx,r13
    0x20f5076: mov    r8d,DWORD PTR [rsp+0x8]
    0x20f507b: mov    r9,QWORD PTR [rsp+0x18]
    0x20f5080: push   rbp
    0x20f5081: push   QWORD PTR [rsp+0x18]
    0x20f5085: call   QWORD PTR [rsp+0x30]
    0x20f5089: add    rsp,0x38
    0x20f508d: jmp    20f5093
    0x20f508f: add    rsp,0x28
    0x20f5093: pop    rbx
    0x20f5094: pop    r12
    0x20f5096: pop    r13
    0x20f5098: pop    r14
    0x20f509a: pop    r15
    0x20f509c: pop    rbp
    0x20f509d: ret
    */
    xp2::unimplemented(0x20f4f30);
}

// Linux XP2 RVA 0x20f50a0
void MayhemTracker::LogNuclearLaunch(const Unit::Instance*, const Map::Plot::Instance*, WMDTypes) {
    m_currentMayhem += parameters().MAYHEM_NUCLEAR_LAUNCH();
}

// Linux XP2 RVA 0x20f51d0
void MayhemTracker::LogWarDeclaration(const Player::Instance* attacker, const Player::Instance* defender, WarTypes warType) {
    float amount = static_cast<float>(parameters().MAYHEM_DECLARATION_OF_WAR());
    if (isBarbarian(attacker) || isBarbarian(defender)) return;
    if (unsigned(warType) == 0x73b8c966u) amount *= 0.5f;
    else if (unsigned(warType) == 0x4396d725u) amount += amount;
    m_currentMayhem += amount;
}

// Linux XP2 RVA 0x20f52f0
void MayhemTracker::LogPlayerDestruction(Player::Instance* player) {
    const auto amount = parameters().MAYHEM_PLAYER_DESTROYED();
    if (!isBarbarian(player)) m_currentMayhem += amount;
}

// XP2 pending 0x20f53c0
void MayhemTracker::LogPeace(const GameCore::Player::Instance * team1, const GameCore::Player::Instance * team2) {
    /* XP2 assembly
    0x20f53c0: push   rbp
    0x20f53c1: push   r15
    0x20f53c3: push   r14
    0x20f53c5: push   r13
    0x20f53c7: push   r12
    0x20f53c9: push   rbx
    0x20f53ca: sub    rsp,0x18
    0x20f53ce: mov    r15,rdx
    0x20f53d1: mov    rbx,rsi
    0x20f53d4: mov    r14,rdi
    0x20f53d7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f53dc: mov    rdi,rax
    0x20f53df: call   1f3be00 <GameCore::Game::GlobalParameters::MAYHEM_PEACE() const@plt>
    0x20f53e4: mov    ebp,eax
    0x20f53e6: mov    rdi,rbx
    0x20f53e9: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f53ee: test   al,al
    0x20f53f0: jne    20f54aa
    0x20f53f6: mov    rdi,r15
    0x20f53f9: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f53fe: test   al,al
    0x20f5400: jne    20f54aa
    0x20f5406: cvtsi2ss xmm1,ebp
    0x20f540a: movss  xmm0,DWORD PTR [r14]
    0x20f540f: movss  DWORD PTR [rsp+0xc],xmm1
    0x20f5415: addss  xmm0,xmm1
    0x20f5419: movss  DWORD PTR [r14],xmm0
    0x20f541e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f5423: mov    rcx,QWORD PTR [rax]
    0x20f5426: mov    esi,0x4be7ead8
    0x20f542b: mov    rdi,rax
    0x20f542e: call   QWORD PTR [rcx+0x48]
    0x20f5431: mov    r12,rax
    0x20f5434: test   r12,r12
    0x20f5437: je     20f54aa
    0x20f5439: mov    rax,QWORD PTR [r12]
    0x20f543d: mov    rax,QWORD PTR [rax+0x10]
    0x20f5441: mov    QWORD PTR [rsp+0x10],rax
    0x20f5446: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f544b: mov    rdi,rax
    0x20f544e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5453: mov    r13d,eax
    0x20f5456: mov    rdi,rbx
    0x20f5459: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f545e: mov    ebx,eax
    0x20f5460: mov    rdi,r15
    0x20f5463: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f5468: mov    ebp,eax
    0x20f546a: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20f5470: cvtss2sd xmm0,xmm0
    0x20f5474: movss  xmm1,DWORD PTR [r14]
    0x20f5479: cvtss2sd xmm1,xmm1
    0x20f547d: lea    r9,[rip+0xd078ce]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f5484: lea    rsi,[rip+0xd216b5]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f548b: lea    rcx,[rip+0xd2179b]        # 2e16c2d <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1bd>
    0x20f5492: mov    al,0x2
    0x20f5494: mov    rdi,r12
    0x20f5497: mov    edx,r13d
    0x20f549a: mov    r8d,ebx
    0x20f549d: push   r9
    0x20f549f: push   rbp
    0x20f54a0: call   QWORD PTR [rsp+0x20]
    0x20f54a4: add    rsp,0x28
    0x20f54a8: jmp    20f54ae
    0x20f54aa: add    rsp,0x18
    0x20f54ae: pop    rbx
    0x20f54af: pop    r12
    0x20f54b1: pop    r13
    0x20f54b3: pop    r14
    0x20f54b5: pop    r15
    0x20f54b7: pop    rbp
    0x20f54b8: ret
    */
    xp2::unimplemented(0x20f53c0);
}

// Linux XP2 RVA 0x20f54c0
void MayhemTracker::LogBuildingPillageEvent(const City::Instance*, BuildingTypes) {
    m_currentMayhem += parameters().MAYHEM_BUILDING_PILLAGED();
}

// Linux XP2 RVA 0x20f55b0
void MayhemTracker::LogDistrictPillageEvent(const District::Instance*) {
    m_currentMayhem += parameters().MAYHEM_BUILDING_PILLAGED();
}

// Linux XP2 RVA 0x20f56a0
void MayhemTracker::LogPillageEvent(Map::Plot::Instance*, ImprovementTypes) {
    m_currentMayhem += parameters().MAYHEM_IMPROVEMENT_PILLAGED();
}

// Linux XP2 RVA 0x20f5790
void MayhemTracker::LogDenouncement(const Player::Instance*, const Player::Instance*) {
    m_currentMayhem += parameters().MAYHEM_DENOUNCEMENT();
}

// Linux XP2 RVA 0x20f5870
void MayhemTracker::LogCapture(const Unit::Instance*, const Unit::Instance*) {
    m_currentMayhem += static_cast<float>(Context::Globals::GetParameters()->MAYHEM_CAPTURE_CIVILIAN());
}

// Linux XP2 RVA 0x2988a20
float MayhemTracker::GetMayhem() const {
    return m_currentMayhem;
}

} // namespace GameCore::AI
