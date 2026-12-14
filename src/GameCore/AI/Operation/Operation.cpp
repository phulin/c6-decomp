#include "GameCore/AI/Operation/Operation.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include <algorithm>

namespace GameCore::AI::Operation {

namespace {
// XP2 resolves these globals at 0x1fc924d and following, using the active target table.
bool matchesTarget(const Operation& op, AiTargetType type, const char* name) {
    if (int(type) < 0) return false;
    const auto key = AiTargetType(GameCore::Utilities::MakeHash(name));
    if (auto* targets = op.m_player->external_targets; targets && targets->targetTypes)
        return type == Types::GetTypeIndexT(*targets->targetTypes, key);
    if (Context::Globals::GetContext()) return type == Types::GetIndex(key);
    throw std::logic_error("operation requires target definitions");
}

void resolveDistrict(Operation& op, const Simulation::PlotCoord& location) {
    if (!matchesTarget(op, op.m_target.TargetType, "TARGET_ENEMY_COMBAT_DISTRICT") &&
        !matchesTarget(op, op.m_target.TargetType, "TARGET_ENEMY_PASSIVE_DISTRICT")) return;
    const auto index = op.m_player->game->map->GetPlotIndex(location);
    op.m_target.TargetId = op.m_player->roster->player.world.cities.plots.at(index).GetDistrict();
}
} // namespace

// Linux XP2 RVA 0x1fccea0
unsigned Operation::GetTreeControlId() const {
    return m_treeControlId;
}

// Linux XP2 RVA 0x1fcceb0
unsigned Operation::GetTreeManagerId() const {
    return m_treeManagerId;
}

// Linux XP2 RVA 0x206dfc0
const Simulation::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.Location;
}

// Linux XP2 RVA 0x208e9c0
const GameCore::PlayerTypes Operation::GetEnemyPlayer() const {
    return m_target.Enemy;
}

// Linux XP2 RVA 0x208e9d0
const GameCore::AI::AiTargetType Operation::GetTargetType() const {
    return m_target.TargetType;
}

// Linux XP2 RVA 0x214ee50
int Operation::GetCombatStrength() const {
    return m_opStrength;
}

// XP2 pending 0x214ee60
void Operation::SetIsEmergency(bool emergency) {
    /* XP2 assembly
    0x214ee60: push   rax
    0x214ee61: mov    BYTE PTR [rsp+0x7],sil
    0x214ee66: add    rdi,0x290
    0x214ee6d: lea    rsi,[rsp+0x7]
    0x214ee72: call   1f29360 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::Operation::Operation> >(FAutoVariable<bool, GameCore::AI::Operation::Operation>&, bool const&)@plt>
    0x214ee77: pop    rax
    0x214ee78: ret
    */
    xp2::unimplemented(0x214ee60);
}

// Linux XP2 RVA 0x214eef0
unsigned Operation::GetControlId() const {
    return m_controlId;
}

// Linux XP2 RVA 0x214ef60
const GameCore::AI::Operation::OperationDef & Operation::GetOpDef() const {
    return m_opDefinition;
}

// XP2 pending 0x214f330
bool Operation::IsWarReady() const {
    /* XP2 assembly
    0x214f330: mov    al,BYTE PTR [rdi+0x288]
    0x214f336: ret
    */
    xp2::unimplemented(0x214f330);
}

// XP2 pending 0x214f340
xp2::Type<"GameCore::AI::Operation::Operation::const_iterator"> Operation::begin() const {
    /* XP2 assembly
    0x214f340: add    rdi,0x158
    0x214f347: jmp    1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x214f340);
}

// XP2 pending 0x214f350
xp2::Type<"GameCore::AI::Operation::Operation::const_iterator"> Operation::end() const {
    /* XP2 assembly
    0x214f350: add    rdi,0x158
    0x214f357: jmp    1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x214f350);
}

// Linux XP2 RVA 0x214f3a0
void Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    m_syncArchive.variables[3].dirty = true;
    m_target.Enemy = player;
}

// XP2 pending 0x214f3c0
void Operation::ForceReadiness() {
    /* XP2 assembly
    0x214f3c0: push   rax
    0x214f3c1: mov    BYTE PTR [rsp+0x7],0x1
    0x214f3c6: add    rdi,0x260
    0x214f3cd: lea    rsi,[rsp+0x7]
    0x214f3d2: call   1f1ff10 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::operator=(bool&&)@plt>
    0x214f3d7: pop    rax
    0x214f3d8: ret
    */
    xp2::unimplemented(0x214f3c0);
}

// Linux XP2 RVA 0x214f610
::FAutoArchive & Operation::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x215c8c0
void Operation::InitArchive() {
    const Player::ComponentID key{static_cast<std::int16_t>(m_player ? m_player->GetID() : -1),
                                  0x38, m_controlId};
    m_syncArchive.SetID(key.GetBits());
}

// XP2 pending 0x215c970
AutoVariableString Operation::toString() const {
    /* XP2 assembly
    0x215c970: push   rbp
    0x215c971: push   r15
    0x215c973: push   r14
    0x215c975: push   r13
    0x215c977: push   r12
    0x215c979: push   rbx
    0x215c97a: sub    rsp,0x18
    0x215c97e: mov    r15,rsi
    0x215c981: mov    rbx,rdi
    0x215c984: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215c989: mov    esi,0x40
    0x215c98e: mov    QWORD PTR [rsp+0x8],rbx
    0x215c993: mov    rdi,rbx
    0x215c996: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215c99b: lea    rdi,[r15+0xb0]
    0x215c9a2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215c9a7: mov    rdx,rax
    0x215c9aa: mov    ecx,DWORD PTR [r15+0x180]
    0x215c9b1: mov    r8d,DWORD PTR [r15+0x188]
    0x215c9b8: mov    r9d,DWORD PTR [r15+0x18c]
    0x215c9bf: mov    r10d,DWORD PTR [r15+0x228]
    0x215c9c6: mov    ebx,DWORD PTR [r15+0x258]
    0x215c9cd: mov    ebp,DWORD PTR [r15+0x240]
    0x215c9d4: sub    rsp,0x8
    0x215c9d8: lea    rsi,[rip+0xccff8a]        # 2e2c969 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x509>
    0x215c9df: mov    eax,0x0
    0x215c9e4: mov    rdi,QWORD PTR [rsp+0x10]
    0x215c9e9: push   rbp
    0x215c9ea: push   rbx
    0x215c9eb: push   r10
    0x215c9ed: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215c9f2: add    rsp,0x20
    0x215c9f6: cmp    BYTE PTR [r15+0x288],0x0
    0x215c9fe: lea    rax,[rip+0xca12b3]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x215ca05: lea    rbx,[rip+0xca11d4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x215ca0c: cmove  rbx,rax
    0x215ca10: mov    r14d,DWORD PTR [r15+0x1e8]
    0x215ca17: mov    r13d,DWORD PTR [r15+0x1ec]
    0x215ca1e: lea    rdi,[r15+0x2a8]
    0x215ca25: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ca2a: mov    r12d,eax
    0x215ca2d: lea    rdi,[r15+0x2c0]
    0x215ca34: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ca39: mov    ebp,eax
    0x215ca3b: sub    rsp,0x8
    0x215ca3f: lea    rsi,[rip+0xccff66]        # 2e2c9ac <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x54c>
    0x215ca46: xor    eax,eax
    0x215ca48: mov    rdi,QWORD PTR [rsp+0x10]
    0x215ca4d: mov    rdx,rbx
    0x215ca50: mov    ecx,r14d
    0x215ca53: mov    r8d,r13d
    0x215ca56: mov    r9d,r12d
    0x215ca59: push   rbp
    0x215ca5a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ca5f: add    rsp,0x10
    0x215ca63: add    r15,0x158
    0x215ca6a: mov    rdi,r15
    0x215ca6d: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215ca72: mov    rbx,rax
    0x215ca75: mov    rdi,r15
    0x215ca78: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215ca7d: mov    r15,rax
    0x215ca80: cmp    rbx,r15
    0x215ca83: je     215cb38
    0x215ca89: sub    r15,rbx
    0x215ca8c: add    rbx,0xa0
    0x215ca93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215caa0: cmp    BYTE PTR [rbx-0x8f],0x0
    0x215caa7: lea    r13,[rip+0xca1132]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x215caae: lea    rax,[rip+0xca1203]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x215cab5: cmove  r13,rax
    0x215cab9: cmp    BYTE PTR [rbx-0x90],0x0
    0x215cac0: lea    rbp,[rip+0xcba21a]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x215cac7: lea    rax,[rip+0xca1118]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x215cace: cmove  rbp,rax
    0x215cad2: lea    rdi,[rbx-0x88]
    0x215cad9: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215cade: mov    r12d,eax
    0x215cae1: mov    r14d,DWORD PTR [rbx-0xc]
    0x215cae5: mov    eax,DWORD PTR [rbx-0x8]
    0x215cae8: mov    QWORD PTR [rsp+0x10],rax
    0x215caed: mov    rdi,rbx
    0x215caf0: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215caf5: mov    r10d,eax
    0x215caf8: mov    eax,0x0
    0x215cafd: mov    rdi,QWORD PTR [rsp+0x8]
    0x215cb02: lea    rsi,[rip+0xccfed5]        # 2e2c9de <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x57e>
    0x215cb09: mov    rdx,r13
    0x215cb0c: mov    rcx,rbp
    0x215cb0f: mov    r8d,r12d
    0x215cb12: mov    r9d,r14d
    0x215cb15: push   r10
    0x215cb17: push   QWORD PTR [rsp+0x18]
    0x215cb1b: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215cb20: add    rsp,0x10
    0x215cb24: add    rbx,0x118
    0x215cb2b: add    r15,0xfffffffffffffee8
    0x215cb32: jne    215caa0
    0x215cb38: mov    rax,QWORD PTR [rsp+0x8]
    0x215cb3d: add    rsp,0x18
    0x215cb41: pop    rbx
    0x215cb42: pop    r12
    0x215cb44: pop    r13
    0x215cb46: pop    r14
    0x215cb48: pop    r15
    0x215cb4a: pop    rbp
    0x215cb4b: ret
    0x215cb4c: jmp    215cb4e
    0x215cb4e: mov    rbx,rax
    0x215cb51: mov    rdi,QWORD PTR [rsp+0x8]
    0x215cb56: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215cb5b: mov    rdi,rbx
    0x215cb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215c970);
}

// XP2 pending 0x215d1a0
int Operation::InitializeDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list) {
    /* XP2 assembly
    0x215d1a0: push   rbp
    0x215d1a1: push   r14
    0x215d1a3: push   rbx
    0x215d1a4: mov    rbx,rsi
    0x215d1a7: mov    r14,rdi
    0x215d1aa: mov    rdi,rbx
    0x215d1ad: call   1e6f400 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d1b2: mov    rdi,rbx
    0x215d1b5: mov    rsi,r14
    0x215d1b8: call   1e06ee0 <int GameCore::Utilities::LoadSortedList<Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::OperationsListReader>(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&, char const*)@plt>
    0x215d1bd: mov    ebp,eax
    0x215d1bf: mov    rdi,rbx
    0x215d1c2: call   1f85510 <GameCore::AI::Operation::Operation::FillInList(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x215d1c7: mov    eax,ebp
    0x215d1c9: pop    rbx
    0x215d1ca: pop    r14
    0x215d1cc: pop    rbp
    0x215d1cd: ret
    */
    xp2::unimplemented(0x215d1a0);
}

// XP2 pending 0x215d1d0
void Operation::FillInList(GameCore::AI::Operation::OperationDefList & list) {
    /* XP2 assembly
    0x215d1d0: push   rbp
    0x215d1d1: push   r15
    0x215d1d3: push   r14
    0x215d1d5: push   r13
    0x215d1d7: push   r12
    0x215d1d9: push   rbx
    0x215d1da: sub    rsp,0x18
    0x215d1de: mov    rbp,rdi
    0x215d1e1: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x215d1e6: mov    rdi,rax
    0x215d1e9: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x215d1ee: mov    rbx,rax
    0x215d1f1: mov    rax,QWORD PTR [rbx]
    0x215d1f4: lea    rsi,[rip+0xccf2ad]        # 2e2c4a8 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x48>
    0x215d1fb: mov    edx,0xffffffff
    0x215d200: mov    rdi,rbx
    0x215d203: call   QWORD PTR [rax+0x18]
    0x215d206: mov    r14,rax
    0x215d209: mov    rax,QWORD PTR [rbx]
    0x215d20c: lea    rsi,[rip+0xccf363]        # 2e2c576 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x116>
    0x215d213: mov    edx,0xffffffff
    0x215d218: mov    rdi,rbx
    0x215d21b: call   QWORD PTR [rax+0x18]
    0x215d21e: mov    r13,rax
    0x215d221: test   r14,r14
    0x215d224: je     215d4fe
    0x215d22a: test   r13,r13
    0x215d22d: je     215d510
    0x215d233: mov    rdi,rbp
    0x215d236: call   1f23ad0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215d23b: mov    rbx,rax
    0x215d23e: mov    rdi,rbp
    0x215d241: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215d246: cmp    rbx,rax
    0x215d249: je     215d503
    0x215d24f: mov    QWORD PTR [rsp+0x8],rax
    0x215d254: lea    rdi,[rbx+0x48]
    0x215d258: mov    r15,rdi
    0x215d25b: call   1ed77d0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d260: mov    rax,QWORD PTR [r14]
    0x215d263: mov    rbp,QWORD PTR [rax+0x90]
    0x215d26a: mov    QWORD PTR [rsp+0x10],rbx
    0x215d26f: mov    rdi,rbx
    0x215d272: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215d277: mov    esi,0x1
    0x215d27c: mov    ecx,0xffffffff
    0x215d281: mov    rdi,r14
    0x215d284: mov    rdx,rax
    0x215d287: call   rbp
    0x215d289: mov    rbx,r15
    0x215d28c: mov    rax,QWORD PTR [r14]
    0x215d28f: mov    rdi,r14
    0x215d292: call   QWORD PTR [rax+0x20]
    0x215d295: test   al,al
    0x215d297: je     215d4de
    0x215d29d: mov    rdi,rbx
    0x215d2a0: call   1ee40a0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x215d2a5: mov    rdi,rbx
    0x215d2a8: call   1ed4ab0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x215d2ad: mov    r15,rax
    0x215d2b0: mov    rax,QWORD PTR [r14]
    0x215d2b3: mov    esi,0x1
    0x215d2b8: mov    rdi,r14
    0x215d2bb: call   QWORD PTR [rax+0xf8]
    0x215d2c1: mov    DWORD PTR [r15],eax
    0x215d2c4: mov    rax,QWORD PTR [r14]
    0x215d2c7: mov    esi,0x2
    0x215d2cc: mov    rdi,r14
    0x215d2cf: call   QWORD PTR [rax+0xf8]
    0x215d2d5: mov    DWORD PTR [r15+0x4],eax
    0x215d2d9: mov    rax,QWORD PTR [r14]
    0x215d2dc: mov    esi,0x3
    0x215d2e1: mov    rdi,r14
    0x215d2e4: call   QWORD PTR [rax+0x108]
    0x215d2ea: cvtsd2ss xmm0,xmm0
    0x215d2ee: movss  DWORD PTR [r15+0x8],xmm0
    0x215d2f4: mov    rax,QWORD PTR [r14]
    0x215d2f7: mov    esi,0x4
    0x215d2fc: mov    rdi,r14
    0x215d2ff: call   QWORD PTR [rax+0x108]
    0x215d305: cvtsd2ss xmm0,xmm0
    0x215d309: movss  DWORD PTR [r15+0xc],xmm0
    0x215d30f: mov    rax,QWORD PTR [r14]
    0x215d312: mov    esi,0x5
    0x215d317: mov    rdi,r14
    0x215d31a: call   QWORD PTR [rax+0xf0]
    0x215d320: mov    BYTE PTR [r15+0x10],al
    0x215d324: mov    rax,QWORD PTR [r14]
    0x215d327: mov    esi,0x6
    0x215d32c: mov    rdi,r14
    0x215d32f: call   QWORD PTR [rax+0xe8]
    0x215d335: test   rax,rax
    0x215d338: je     215d355
    0x215d33a: mov    rax,QWORD PTR [r14]
    0x215d33d: mov    esi,0x6
    0x215d342: mov    rdi,r14
    0x215d345: call   QWORD PTR [rax+0xe8]
    0x215d34b: mov    rdi,rax
    0x215d34e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215d353: jmp    215d35a
    0x215d355: mov    eax,0xffffffff
    0x215d35a: mov    DWORD PTR [r15+0x14],eax
    0x215d35e: add    r15,0x18
    0x215d362: mov    rdi,r15
    0x215d365: call   1f5e9e0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d36a: mov    rax,QWORD PTR [r13+0x0]
    0x215d36e: mov    rbp,QWORD PTR [rax+0x90]
    0x215d375: mov    rax,QWORD PTR [r14]
    0x215d378: xor    esi,esi
    0x215d37a: mov    rdi,r14
    0x215d37d: call   QWORD PTR [rax+0xe8]
    0x215d383: mov    esi,0x1
    0x215d388: mov    ecx,0xffffffff
    0x215d38d: mov    rdi,r13
    0x215d390: mov    rdx,rax
    0x215d393: call   rbp
    0x215d395: jmp    215d3a5
    0x215d397: nop    WORD PTR [rax+rax*1+0x0]
    0x215d3a0: mov    BYTE PTR [r12+0x18],al
    0x215d3a5: mov    rax,QWORD PTR [r13+0x0]
    0x215d3a9: mov    rdi,r13
    0x215d3ac: call   QWORD PTR [rax+0x20]
    0x215d3af: test   al,al
    0x215d3b1: je     215d4cf
    0x215d3b7: mov    rdi,r15
    0x215d3ba: call   1edc680 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x215d3bf: mov    rdi,r15
    0x215d3c2: call   1e3bb40 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x215d3c7: mov    r12,rax
    0x215d3ca: mov    rax,QWORD PTR [r13+0x0]
    0x215d3ce: xor    esi,esi
    0x215d3d0: mov    rdi,r13
    0x215d3d3: call   QWORD PTR [rax+0xe8]
    0x215d3d9: mov    rdi,rax
    0x215d3dc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215d3e1: mov    DWORD PTR [r12],eax
    0x215d3e5: mov    rax,QWORD PTR [r13+0x0]
    0x215d3e9: mov    esi,0x6
    0x215d3ee: mov    rdi,r13
    0x215d3f1: call   QWORD PTR [rax+0xe8]
    0x215d3f7: test   rax,rax
    0x215d3fa: je     215d418
    0x215d3fc: mov    rax,QWORD PTR [r13+0x0]
    0x215d400: mov    esi,0x6
    0x215d405: mov    rdi,r13
    0x215d408: call   QWORD PTR [rax+0xe8]
    0x215d40e: mov    rdi,rax
    0x215d411: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215d416: jmp    215d41d
    0x215d418: mov    eax,0xffffffff
    0x215d41d: mov    DWORD PTR [r12+0x4],eax
    0x215d422: mov    rax,QWORD PTR [r13+0x0]
    0x215d426: mov    esi,0x1
    0x215d42b: mov    rdi,r13
    0x215d42e: call   QWORD PTR [rax+0xd0]
    0x215d434: cmp    eax,0x5
    0x215d437: je     215d450
    0x215d439: mov    rax,QWORD PTR [r13+0x0]
    0x215d43d: mov    esi,0x1
    0x215d442: mov    rdi,r13
    0x215d445: call   QWORD PTR [rax+0xf8]
    0x215d44b: mov    DWORD PTR [r12+0x8],eax
    0x215d450: mov    rax,QWORD PTR [r13+0x0]
    0x215d454: mov    esi,0x2
    0x215d459: mov    rdi,r13
    0x215d45c: call   QWORD PTR [rax+0xd0]
    0x215d462: cmp    eax,0x5
    0x215d465: je     215d47e
    0x215d467: mov    rax,QWORD PTR [r13+0x0]
    0x215d46b: mov    esi,0x2
    0x215d470: mov    rdi,r13
    0x215d473: call   QWORD PTR [rax+0xf8]
    0x215d479: mov    DWORD PTR [r12+0xc],eax
    0x215d47e: mov    rax,QWORD PTR [r13+0x0]
    0x215d482: mov    esi,0x3
    0x215d487: mov    rdi,r13
    0x215d48a: call   QWORD PTR [rax+0x108]
    0x215d490: cvtsd2ss xmm0,xmm0
    0x215d494: movss  DWORD PTR [r12+0x10],xmm0
    0x215d49b: mov    rax,QWORD PTR [r13+0x0]
    0x215d49f: mov    esi,0x4
    0x215d4a4: mov    rdi,r13
    0x215d4a7: call   QWORD PTR [rax+0x108]
    0x215d4ad: cvtsd2ss xmm0,xmm0
    0x215d4b1: movss  DWORD PTR [r12+0x14],xmm0
    0x215d4b8: mov    rax,QWORD PTR [r13+0x0]
    0x215d4bc: mov    esi,0x5
    0x215d4c1: mov    rdi,r13
    0x215d4c4: call   QWORD PTR [rax+0xf0]
    0x215d4ca: jmp    215d3a0
    0x215d4cf: mov    rax,QWORD PTR [r13+0x0]
    0x215d4d3: mov    rdi,r13
    0x215d4d6: call   QWORD PTR [rax+0x38]
    0x215d4d9: jmp    215d28c
    0x215d4de: mov    rax,QWORD PTR [r14]
    0x215d4e1: mov    rdi,r14
    0x215d4e4: call   QWORD PTR [rax+0x38]
    0x215d4e7: mov    rbx,QWORD PTR [rsp+0x10]
    0x215d4ec: sub    rbx,0xffffffffffffff80
    0x215d4f0: mov    rax,QWORD PTR [rsp+0x8]
    0x215d4f5: cmp    rbx,rax
    0x215d4f8: jne    215d254
    0x215d4fe: test   r13,r13
    0x215d501: je     215d50b
    0x215d503: mov    rdi,r13
    0x215d506: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d50b: test   r14,r14
    0x215d50e: je     215d526
    0x215d510: mov    rdi,r14
    0x215d513: add    rsp,0x18
    0x215d517: pop    rbx
    0x215d518: pop    r12
    0x215d51a: pop    r13
    0x215d51c: pop    r14
    0x215d51e: pop    r15
    0x215d520: pop    rbp
    0x215d521: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d526: add    rsp,0x18
    0x215d52a: pop    rbx
    0x215d52b: pop    r12
    0x215d52d: pop    r13
    0x215d52f: pop    r14
    0x215d531: pop    r15
    0x215d533: pop    rbp
    0x215d534: ret
    0x215d535: jmp    215d55c
    0x215d537: mov    rbp,rax
    0x215d53a: test   r14,r14
    0x215d53d: je     215d554
    0x215d53f: jmp    215d56c
    0x215d541: jmp    215d547
    0x215d543: jmp    215d547
    0x215d545: jmp    215d547
    0x215d547: mov    rbp,rax
    0x215d54a: test   r13,r13
    0x215d54d: jne    215d55f
    0x215d54f: test   r14,r14
    0x215d552: jne    215d56c
    0x215d554: mov    rdi,rbp
    0x215d557: call   1f76d40 <_Unwind_Resume@plt>
    0x215d55c: mov    rbp,rax
    0x215d55f: mov    rdi,r13
    0x215d562: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d567: test   r14,r14
    0x215d56a: je     215d554
    0x215d56c: mov    rdi,r14
    0x215d56f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d574: mov    rdi,rbp
    0x215d577: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215d1d0);
}

// XP2 pending 0x215d580
int Operation::ModifyDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list) {
    /* XP2 assembly
    0x215d580: push   rbp
    0x215d581: push   rbx
    0x215d582: push   rax
    0x215d583: mov    rbx,rsi
    0x215d586: mov    rax,rdi
    0x215d589: mov    rdi,rbx
    0x215d58c: mov    rsi,rax
    0x215d58f: call   1f7c210 <int GameCore::Utilities::ModifySortedList<Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::OperationsListReader>(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&, char const*)@plt>
    0x215d594: mov    ebp,eax
    0x215d596: mov    rdi,rbx
    0x215d599: call   1f85510 <GameCore::AI::Operation::Operation::FillInList(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x215d59e: mov    eax,ebp
    0x215d5a0: add    rsp,0x8
    0x215d5a4: pop    rbx
    0x215d5a5: pop    rbp
    0x215d5a6: ret
    */
    xp2::unimplemented(0x215d580);
}

// XP2 pending 0x215d5b0
GameCore::UnitTypes Operation::GetNeededUnit() const {
    /* XP2 assembly
    0x215d5b0: push   rbp
    0x215d5b1: push   r14
    0x215d5b3: push   rbx
    0x215d5b4: mov    rbp,rdi
    0x215d5b7: add    rbp,0x158
    0x215d5be: mov    rdi,rbp
    0x215d5c1: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215d5c6: mov    rbx,rax
    0x215d5c9: mov    rdi,rbp
    0x215d5cc: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215d5d1: mov    rbp,rax
    0x215d5d4: mov    r14d,0xffffffff
    0x215d5da: cmp    rbx,rbp
    0x215d5dd: je     215d5fe
    0x215d5df: nop
    0x215d5e0: mov    rdi,rbx
    0x215d5e3: call   1f52b80 <GameCore::AI::Operation::OperationTeam::GetNeededUnit() const@plt>
    0x215d5e8: cmp    eax,0xffffffff
    0x215d5eb: jne    215d5fb
    0x215d5ed: add    rbx,0x118
    0x215d5f4: cmp    rbp,rbx
    0x215d5f7: jne    215d5e0
    0x215d5f9: jmp    215d5fe
    0x215d5fb: mov    r14d,eax
    0x215d5fe: mov    eax,r14d
    0x215d601: pop    rbx
    0x215d602: pop    r14
    0x215d604: pop    rbp
    0x215d605: ret
    */
    xp2::unimplemented(0x215d5b0);
}

// XP2 pending 0x215d620
bool Operation::MatchUnitsForFormation(int teamIndex, unsigned int combatTag, unsigned int civilianTag, unsigned int supportTag, unsigned int navalTag) {
    /* XP2 assembly
    0x215d620: push   rbp
    0x215d621: push   r15
    0x215d623: push   r14
    0x215d625: push   r13
    0x215d627: push   r12
    0x215d629: push   rbx
    0x215d62a: sub    rsp,0x38
    0x215d62e: mov    ebx,ecx
    0x215d630: mov    ebp,edx
    0x215d632: mov    DWORD PTR [rsp+0x28],esi
    0x215d636: mov    QWORD PTR [rsp+0x30],rdi
    0x215d63b: mov    DWORD PTR [rsp+0x2c],ebp
    0x215d63f: mov    DWORD PTR [rsp+0x24],ebx
    0x215d643: mov    DWORD PTR [rsp+0x20],r8d
    0x215d648: mov    DWORD PTR [rsp+0x1c],r9d
    0x215d64d: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x215d652: mov    QWORD PTR [rsp],rax
    0x215d656: mov    r13d,0xffffffff
    0x215d65c: mov    r15d,0xffffffff
    0x215d662: cmp    ebp,0xffffffff
    0x215d665: je     215d6e5
    0x215d667: mov    rbp,QWORD PTR [rsp]
    0x215d66b: mov    rdi,rbp
    0x215d66e: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d673: mov    rbx,rax
    0x215d676: mov    rdi,rbp
    0x215d679: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d67e: mov    rbp,rax
    0x215d681: lea    rax,[rsp+0x2c]
    0x215d686: mov    QWORD PTR [rsp+0x10],rax
    0x215d68b: cmp    rbx,rbp
    0x215d68e: je     215d6c0
    0x215d690: lea    r14,[rsp+0x10]
    0x215d695: lea    r15,[rsp+0x8]
    0x215d69a: nop    WORD PTR [rax+rax*1+0x0]
    0x215d6a0: mov    rax,QWORD PTR [rbx]
    0x215d6a3: mov    QWORD PTR [rsp+0x8],rax
    0x215d6a8: mov    rdi,r14
    0x215d6ab: mov    rsi,r15
    0x215d6ae: call   2164220 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_0::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d6b3: test   al,al
    0x215d6b5: jne    215d6c0
    0x215d6b7: add    rbx,0x8
    0x215d6bb: cmp    rbp,rbx
    0x215d6be: jne    215d6a0
    0x215d6c0: mov    rdi,QWORD PTR [rsp]
    0x215d6c4: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d6c9: cmp    rbx,rax
    0x215d6cc: je     215d6db
    0x215d6ce: mov    rdi,QWORD PTR [rbx]
    0x215d6d1: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d6d6: mov    r15d,eax
    0x215d6d9: jmp    215d6e1
    0x215d6db: mov    r15d,0xffffffff
    0x215d6e1: mov    ebx,DWORD PTR [rsp+0x24]
    0x215d6e5: cmp    ebx,0xffffffff
    0x215d6e8: je     215d759
    0x215d6ea: mov    rbp,QWORD PTR [rsp]
    0x215d6ee: mov    rdi,rbp
    0x215d6f1: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d6f6: mov    rbx,rax
    0x215d6f9: mov    rdi,rbp
    0x215d6fc: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d701: mov    rbp,rax
    0x215d704: lea    rax,[rsp+0x24]
    0x215d709: mov    QWORD PTR [rsp+0x10],rax
    0x215d70e: cmp    rbx,rbp
    0x215d711: je     215d740
    0x215d713: lea    r14,[rsp+0x10]
    0x215d718: lea    r12,[rsp+0x8]
    0x215d71d: nop    DWORD PTR [rax]
    0x215d720: mov    rax,QWORD PTR [rbx]
    0x215d723: mov    QWORD PTR [rsp+0x8],rax
    0x215d728: mov    rdi,r14
    0x215d72b: mov    rsi,r12
    0x215d72e: call   2164240 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_1::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d733: test   al,al
    0x215d735: jne    215d740
    0x215d737: add    rbx,0x8
    0x215d73b: cmp    rbp,rbx
    0x215d73e: jne    215d720
    0x215d740: mov    rdi,QWORD PTR [rsp]
    0x215d744: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d749: cmp    rbx,rax
    0x215d74c: je     215d759
    0x215d74e: mov    rdi,QWORD PTR [rbx]
    0x215d751: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d756: mov    r13d,eax
    0x215d759: mov    r12d,0xffffffff
    0x215d75f: cmp    DWORD PTR [rsp+0x20],0xffffffff
    0x215d764: mov    DWORD PTR [rsp+0x18],r13d
    0x215d769: je     215d7de
    0x215d76b: mov    rbx,QWORD PTR [rsp]
    0x215d76f: mov    rdi,rbx
    0x215d772: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d777: mov    r14,rax
    0x215d77a: mov    rdi,rbx
    0x215d77d: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d782: mov    rbx,rax
    0x215d785: lea    rax,[rsp+0x20]
    0x215d78a: mov    QWORD PTR [rsp+0x10],rax
    0x215d78f: cmp    r14,rbx
    0x215d792: je     215d7c0
    0x215d794: lea    rbp,[rsp+0x10]
    0x215d799: lea    r13,[rsp+0x8]
    0x215d79e: xchg   ax,ax
    0x215d7a0: mov    rax,QWORD PTR [r14]
    0x215d7a3: mov    QWORD PTR [rsp+0x8],rax
    0x215d7a8: mov    rdi,rbp
    0x215d7ab: mov    rsi,r13
    0x215d7ae: call   2164260 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_2::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d7b3: test   al,al
    0x215d7b5: jne    215d7c0
    0x215d7b7: add    r14,0x8
    0x215d7bb: cmp    rbx,r14
    0x215d7be: jne    215d7a0
    0x215d7c0: mov    rdi,QWORD PTR [rsp]
    0x215d7c4: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d7c9: cmp    r14,rax
    0x215d7cc: mov    r13d,DWORD PTR [rsp+0x18]
    0x215d7d1: je     215d7de
    0x215d7d3: mov    rdi,QWORD PTR [r14]
    0x215d7d6: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d7db: mov    r12d,eax
    0x215d7de: cmp    DWORD PTR [rsp+0x1c],0xffffffff
    0x215d7e3: je     215d85d
    0x215d7e5: mov    rbx,QWORD PTR [rsp]
    0x215d7e9: mov    rdi,rbx
    0x215d7ec: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d7f1: mov    rbp,rax
    0x215d7f4: mov    rdi,rbx
    0x215d7f7: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d7fc: mov    rbx,rax
    0x215d7ff: lea    rax,[rsp+0x1c]
    0x215d804: mov    QWORD PTR [rsp+0x10],rax
    0x215d809: cmp    rbp,rbx
    0x215d80c: je     215d841
    0x215d80e: lea    r14,[rsp+0x10]
    0x215d813: lea    r13,[rsp+0x8]
    0x215d818: nop    DWORD PTR [rax+rax*1+0x0]
    0x215d820: mov    rax,QWORD PTR [rbp+0x0]
    0x215d824: mov    QWORD PTR [rsp+0x8],rax
    0x215d829: mov    rdi,r14
    0x215d82c: mov    rsi,r13
    0x215d82f: call   2164280 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_3::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d834: test   al,al
    0x215d836: jne    215d841
    0x215d838: add    rbp,0x8
    0x215d83c: cmp    rbx,rbp
    0x215d83f: jne    215d820
    0x215d841: mov    rdi,QWORD PTR [rsp]
    0x215d845: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d84a: cmp    rbp,rax
    0x215d84d: mov    r13d,DWORD PTR [rsp+0x18]
    0x215d852: je     215d85d
    0x215d854: mov    rdi,QWORD PTR [rbp+0x0]
    0x215d858: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d85d: mov    rdi,QWORD PTR [rsp+0x30]
    0x215d862: lea    r14,[rdi+0x148]
    0x215d869: mov    ebp,DWORD PTR [rsp+0x28]
    0x215d86d: test   ebp,ebp
    0x215d86f: js     215d8ab
    0x215d871: add    rdi,0x158
    0x215d878: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215d87d: mov    bl,0x1
    0x215d87f: cmp    eax,ebp
    0x215d881: jle    215d8ff
    0x215d883: mov    rdi,r14
    0x215d886: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215d88b: movsxd rsi,ebp
    0x215d88e: mov    rdi,rax
    0x215d891: call   1e2de00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215d896: mov    rdi,rax
    0x215d899: mov    esi,r15d
    0x215d89c: mov    edx,r13d
    0x215d89f: mov    ecx,r12d
    0x215d8a2: call   1f265d0 <GameCore::AI::Operation::OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes)@plt>
    0x215d8a7: mov    ebx,eax
    0x215d8a9: jmp    215d8ff
    0x215d8ab: mov    rdi,r14
    0x215d8ae: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215d8b3: mov    rbx,rax
    0x215d8b6: mov    rdi,rbx
    0x215d8b9: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215d8be: mov    rbp,rax
    0x215d8c1: mov    rdi,rbx
    0x215d8c4: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215d8c9: mov    r14,rax
    0x215d8cc: mov    bl,0x1
    0x215d8ce: cmp    rbp,r14
    0x215d8d1: je     215d8ff
    0x215d8d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215d8e0: mov    rdi,rbp
    0x215d8e3: mov    esi,r15d
    0x215d8e6: mov    edx,r13d
    0x215d8e9: mov    ecx,r12d
    0x215d8ec: call   1f265d0 <GameCore::AI::Operation::OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes)@plt>
    0x215d8f1: and    bl,al
    0x215d8f3: add    rbp,0x118
    0x215d8fa: cmp    r14,rbp
    0x215d8fd: jne    215d8e0
    0x215d8ff: mov    eax,ebx
    0x215d901: add    rsp,0x38
    0x215d905: pop    rbx
    0x215d906: pop    r12
    0x215d908: pop    r13
    0x215d90a: pop    r14
    0x215d90c: pop    r15
    0x215d90e: pop    rbp
    0x215d90f: ret
    */
    xp2::unimplemented(0x215d620);
}

// XP2 pending 0x215dd70
bool Operation::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x215dd70: push   rbp
    0x215dd71: push   r15
    0x215dd73: push   r14
    0x215dd75: push   r12
    0x215dd77: push   rbx
    0x215dd78: mov    r14,rcx
    0x215dd7b: mov    r15,rdx
    0x215dd7e: mov    r12d,esi
    0x215dd81: mov    rbp,rdi
    0x215dd84: add    rbp,0x158
    0x215dd8b: mov    rdi,rbp
    0x215dd8e: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215dd93: mov    rbx,rax
    0x215dd96: mov    rdi,rbp
    0x215dd99: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215dd9e: mov    rbp,rax
    0x215dda1: cmp    rbx,rbp
    0x215dda4: je     215ddd1
    0x215dda6: cs nop WORD PTR [rax+rax*1+0x0]
    0x215ddb0: mov    rdi,rbx
    0x215ddb3: mov    esi,r12d
    0x215ddb6: mov    rdx,r15
    0x215ddb9: mov    rcx,r14
    0x215ddbc: call   1f781e0 <GameCore::AI::Operation::OperationTeam::DoesUnitNeedFormation(unsigned int, unsigned int&, GameCore::PlotCoord&) const@plt>
    0x215ddc1: test   al,al
    0x215ddc3: jne    215ddd5
    0x215ddc5: add    rbx,0x118
    0x215ddcc: cmp    rbp,rbx
    0x215ddcf: jne    215ddb0
    0x215ddd1: xor    eax,eax
    0x215ddd3: jmp    215ddd7
    0x215ddd5: mov    al,0x1
    0x215ddd7: pop    rbx
    0x215ddd8: pop    r12
    0x215ddda: pop    r14
    0x215dddc: pop    r15
    0x215ddde: pop    rbp
    0x215dddf: ret
    */
    xp2::unimplemented(0x215dd70);
}

// XP2 pending 0x215de60
void Operation::SyncTeamDefs(::FAutoVariableBase * teams) {
    /* XP2 assembly
    0x215de60: push   rbp
    0x215de61: push   rbx
    0x215de62: push   rax
    0x215de63: mov    rax,QWORD PTR [rdi]
    0x215de66: call   QWORD PTR [rax+0x58]
    0x215de69: mov    rbx,rsp
    0x215de6c: mov    rdi,rbx
    0x215de6f: mov    rsi,rax
    0x215de72: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x215de77: mov    rdi,rbx
    0x215de7a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x215de7f: mov    ebp,eax
    0x215de81: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x215de86: mov    rdi,rax
    0x215de89: mov    esi,ebp
    0x215de8b: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x215de90: mov    rdi,rax
    0x215de93: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215de98: mov    rbp,rax
    0x215de9b: mov    rdi,rbx
    0x215de9e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x215dea3: mov    rdi,rbp
    0x215dea6: mov    esi,eax
    0x215dea8: call   1e404a0 <GameCore::AI::Military::EditOperation(unsigned int)@plt>
    0x215dead: mov    rdi,rax
    0x215deb0: call   1f4ca70 <GameCore::AI::Operation::Operation::InitializeTeamDefs()@plt>
    0x215deb5: add    rsp,0x8
    0x215deb9: pop    rbx
    0x215deba: pop    rbp
    0x215debb: ret
    */
    xp2::unimplemented(0x215de60);
}

// Linux XP2 RVA 0x215dec0
void Operation::InitializeTeamDefs() {
    /* XP2 assembly
    0x215dec0: push   rbp
    0x215dec1: push   r15
    0x215dec3: push   r14
    0x215dec5: push   r13
    0x215dec7: push   r12
    0x215dec9: push   rbx
    0x215deca: push   rax
    0x215decb: mov    r15,rdi
    0x215dece: lea    rbx,[r15+0x148]
    0x215ded5: mov    rdi,rbx
    0x215ded8: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215dedd: mov    rdi,rax
    0x215dee0: call   1e6bb00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215dee5: mov    QWORD PTR [rsp],rbx
    0x215dee9: mov    rdi,rbx
    0x215deec: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215def1: mov    rbx,rax
    0x215def4: lea    r13,[r15+0xf8]
    0x215defb: mov    rdi,r13
    0x215defe: call   1e70ea0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215df03: mov    esi,eax
    0x215df05: mov    rdi,rbx
    0x215df08: call   1f40090 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215df0d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215df12: mov    rdi,rax
    0x215df15: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x215df1a: mov    rdi,rax
    0x215df1d: call   1f85450 <GameCore::AI::GlobalAi::GetOperationsSupport()@plt>
    0x215df22: mov    r12,rax
    0x215df25: mov    rdi,r13
    0x215df28: call   1e70ea0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215df2d: test   eax,eax
    0x215df2f: je     215dfa9
    0x215df31: xor    ebx,ebx
    0x215df33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215df40: mov    rdi,r13
    0x215df43: mov    rsi,rbx
    0x215df46: call   1ebe330 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215df4b: mov    esi,DWORD PTR [rax+0x14]
    0x215df4e: cmp    esi,0xffffffff
    0x215df51: je     215df62
    0x215df53: mov    rdi,r12
    0x215df56: mov    rdx,r15
    0x215df59: call   1fb3cf0 <GameCore::AI::Operation::OperationConditionFunctions::MeetsCondition(unsigned int, GameCore::AI::Operation::Operation const*)@plt>
    0x215df5e: test   al,al
    0x215df60: je     215df96
    0x215df62: mov    rdi,QWORD PTR [rsp]
    0x215df66: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215df6b: mov    rdi,rax
    0x215df6e: call   1ea1d10 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x215df73: mov    rbp,rax
    0x215df76: mov    r14,QWORD PTR [r15+0x98]
    0x215df7d: mov    rdi,r13
    0x215df80: mov    rsi,rbx
    0x215df83: call   1ebe330 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215df88: mov    rdi,rbp
    0x215df8b: mov    rsi,r14
    0x215df8e: mov    rdx,rax
    0x215df91: call   1efc560 <GameCore::AI::Operation::OperationTeam::Initialize(GameCore::Player::Instance*, GameCore::AI::Operation::TeamDefinition const&)@plt>
    0x215df96: add    rbx,0x1
    0x215df9a: mov    rdi,r13
    0x215df9d: call   1e70ea0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215dfa2: mov    eax,eax
    0x215dfa4: cmp    rbx,rax
    0x215dfa7: jb     215df40
    0x215dfa9: add    rsp,0x8
    0x215dfad: pop    rbx
    0x215dfae: pop    r12
    0x215dfb0: pop    r13
    0x215dfb2: pop    r14
    0x215dfb4: pop    r15
    0x215dfb6: pop    rbp
    0x215dfb7: ret
    */
    m_syncArchive.variables[2].dirty = true;
    m_teams.clear();
    m_teams.reserve(m_opDefinition.Teams.size());
    for (const auto& def : m_opDefinition.Teams) {
        if (def.ConditionHash != UINT32_MAX) xp2::unimplemented(0x215dfc0);
        m_teams.emplace_back().Initialize(m_player, def);
    }
}

// Linux XP2 RVA 0x21618e0
Operation::Operation() {
    /* XP2 assembly
    0x21618e0: push   rbp
    0x21618e1: push   r15
    0x21618e3: push   r14
    0x21618e5: push   r13
    0x21618e7: push   r12
    0x21618e9: push   rbx
    0x21618ea: sub    rsp,0xb8
    0x21618f1: mov    rbx,rdi
    0x21618f4: lea    rsi,[rip+0xccaf16]        # 2e2c811 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3b1>
    0x21618fb: lea    rdi,[rsp+0x8]
    0x2161900: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161905: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x216190a: lea    rdx,[rsp+0x8]
    0x216190f: mov    rdi,rbx
    0x2161912: mov    rsi,rbx
    0x2161915: mov    rcx,rax
    0x2161918: call   1e6dd00 <FAutoArchiveClassContainer<GameCore::AI::Operation::Operation>::FAutoArchiveClassContainer(GameCore::AI::Operation::Operation&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x216191d: lea    rdi,[rsp+0x8]
    0x2161922: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161927: mov    QWORD PTR [rbx+0x98],0x0
    0x2161932: lea    rsi,[rip+0xccaee6]        # 2e2c81f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3bf>
    0x2161939: lea    rdi,[rsp+0x8]
    0x216193e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161943: lea    r14,[rbx+0xa0]
    0x216194a: lea    rsi,[rsp+0x8]
    0x216194f: mov    rdi,r14
    0x2161952: mov    rdx,rbx
    0x2161955: call   1f98dc0 <FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x216195a: lea    rdi,[rsp+0x8]
    0x216195f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161964: lea    rsi,[rip+0xcc8942]        # 2e2a2ad <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x8d>
    0x216196b: lea    rdi,[rsp+0x8]
    0x2161970: mov    QWORD PTR [rsp+0x98],r14
    0x2161978: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x216197d: lea    r12,[rbx+0x130]
    0x2161984: lea    rcx,[rip+0xcca925]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x216198b: lea    rsi,[rsp+0x8]
    0x2161990: xor    r8d,r8d
    0x2161993: mov    rdi,r12
    0x2161996: mov    rdx,rbx
    0x2161999: call   1eabe20 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x216199e: lea    rdi,[rsp+0x8]
    0x21619a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21619a8: lea    rsi,[rip+0xccae7f]        # 2e2c82e <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3ce>
    0x21619af: lea    rdi,[rsp+0x8]
    0x21619b4: mov    QWORD PTR [rsp+0x90],r12
    0x21619bc: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21619c1: lea    rdi,[rbx+0x148]
    0x21619c8: lea    rsi,[rsp+0x8]
    0x21619cd: mov    QWORD PTR [rsp+0x28],rdi
    0x21619d2: mov    rdx,rbx
    0x21619d5: call   1e0f0a0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21619da: lea    rdi,[rsp+0x8]
    0x21619df: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21619e4: lea    rsi,[rip+0xccae4b]        # 2e2c836 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3d6>
    0x21619eb: lea    rdi,[rsp+0x8]
    0x21619f0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21619f5: lea    r15,[rbx+0x170]
    0x21619fc: lea    rsi,[rsp+0x8]
    0x2161a01: mov    rdi,r15
    0x2161a04: mov    rdx,rbx
    0x2161a07: call   1f2b660 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2161a0c: lea    rdi,[rsp+0x8]
    0x2161a11: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161a16: lea    rsi,[rip+0xccae22]        # 2e2c83f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3df>
    0x2161a1d: lea    rdi,[rsp+0x8]
    0x2161a22: mov    QWORD PTR [rsp+0x88],r15
    0x2161a2a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161a2f: lea    rbp,[rbx+0x1a0]
    0x2161a36: lea    rsi,[rsp+0x8]
    0x2161a3b: mov    rdi,rbp
    0x2161a3e: mov    rdx,rbx
    0x2161a41: call   1f3c8e0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2161a46: lea    rdi,[rsp+0x8]
    0x2161a4b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161a50: lea    rsi,[rip+0xccadf5]        # 2e2c84c <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3ec>
    0x2161a57: lea    rdi,[rsp+0x8]
    0x2161a5c: mov    QWORD PTR [rsp+0x80],rbp
    0x2161a64: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161a69: lea    r13,[rbx+0x1b8]
    0x2161a70: mov    DWORD PTR [rsp+0x4],0x0
    0x2161a78: lea    rsi,[rsp+0x8]
    0x2161a7d: lea    rcx,[rsp+0x4]
    0x2161a82: xor    r8d,r8d
    0x2161a85: mov    rdi,r13
    0x2161a88: mov    rdx,rbx
    0x2161a8b: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161a90: lea    rdi,[rsp+0x8]
    0x2161a95: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161a9a: lea    rsi,[rip+0xccadba]        # 2e2c85b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3fb>
    0x2161aa1: lea    rdi,[rsp+0x8]
    0x2161aa6: mov    QWORD PTR [rsp+0x78],r13
    0x2161aab: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161ab0: lea    rdi,[rbx+0x1d0]
    0x2161ab7: lea    rsi,[rsp+0x8]
    0x2161abc: mov    QWORD PTR [rsp+0x70],rdi
    0x2161ac1: mov    rdx,rbx
    0x2161ac4: call   1f2b660 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2161ac9: lea    rdi,[rsp+0x8]
    0x2161ace: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161ad3: lea    rsi,[rip+0xccad90]        # 2e2c86a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x40a>
    0x2161ada: lea    rdi,[rsp+0x8]
    0x2161adf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161ae4: lea    rdi,[rbx+0x200]
    0x2161aeb: mov    BYTE PTR [rsp+0x4],0x0
    0x2161af0: lea    rsi,[rsp+0x8]
    0x2161af5: lea    rcx,[rsp+0x4]
    0x2161afa: xor    r8d,r8d
    0x2161afd: mov    QWORD PTR [rsp+0x68],rdi
    0x2161b02: mov    rdx,rbx
    0x2161b05: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161b0a: lea    rdi,[rsp+0x8]
    0x2161b0f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161b14: lea    rsi,[rip+0xccad63]        # 2e2c87e <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x41e>
    0x2161b1b: lea    rdi,[rsp+0x8]
    0x2161b20: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161b25: lea    rdi,[rbx+0x218]
    0x2161b2c: mov    DWORD PTR [rsp+0x4],0x0
    0x2161b34: lea    rsi,[rsp+0x8]
    0x2161b39: lea    rcx,[rsp+0x4]
    0x2161b3e: xor    r8d,r8d
    0x2161b41: mov    QWORD PTR [rsp+0x60],rdi
    0x2161b46: mov    rdx,rbx
    0x2161b49: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161b4e: lea    rdi,[rsp+0x8]
    0x2161b53: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161b58: lea    rsi,[rip+0xccad2c]        # 2e2c88b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x42b>
    0x2161b5f: lea    rdi,[rsp+0x8]
    0x2161b64: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161b69: lea    rdi,[rbx+0x230]
    0x2161b70: mov    DWORD PTR [rsp+0x4],0x0
    0x2161b78: lea    rsi,[rsp+0x8]
    0x2161b7d: lea    rcx,[rsp+0x4]
    0x2161b82: xor    r8d,r8d
    0x2161b85: mov    QWORD PTR [rsp+0x58],rdi
    0x2161b8a: mov    rdx,rbx
    0x2161b8d: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161b92: lea    rdi,[rsp+0x8]
    0x2161b97: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161b9c: lea    rsi,[rip+0xccacf9]        # 2e2c89c <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x43c>
    0x2161ba3: lea    rdi,[rsp+0x8]
    0x2161ba8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161bad: lea    rdi,[rbx+0x248]
    0x2161bb4: mov    DWORD PTR [rsp+0x4],0x0
    0x2161bbc: lea    rsi,[rsp+0x8]
    0x2161bc1: lea    rcx,[rsp+0x4]
    0x2161bc6: xor    r8d,r8d
    0x2161bc9: mov    QWORD PTR [rsp+0x50],rdi
    0x2161bce: mov    rdx,rbx
    0x2161bd1: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161bd6: lea    rdi,[rsp+0x8]
    0x2161bdb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161be0: lea    rsi,[rip+0xccaccd]        # 2e2c8b4 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x454>
    0x2161be7: lea    rdi,[rsp+0x8]
    0x2161bec: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161bf1: lea    rdi,[rbx+0x260]
    0x2161bf8: mov    BYTE PTR [rsp+0x4],0x0
    0x2161bfd: lea    rsi,[rsp+0x8]
    0x2161c02: lea    rcx,[rsp+0x4]
    0x2161c07: xor    r8d,r8d
    0x2161c0a: mov    QWORD PTR [rsp+0x48],rdi
    0x2161c0f: mov    rdx,rbx
    0x2161c12: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161c17: lea    rdi,[rsp+0x8]
    0x2161c1c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161c21: lea    rsi,[rip+0xccac99]        # 2e2c8c1 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x461>
    0x2161c28: lea    rdi,[rsp+0x8]
    0x2161c2d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161c32: lea    rdi,[rbx+0x278]
    0x2161c39: mov    BYTE PTR [rsp+0x4],0x0
    0x2161c3e: lea    rsi,[rsp+0x8]
    0x2161c43: lea    rcx,[rsp+0x4]
    0x2161c48: xor    r8d,r8d
    0x2161c4b: mov    QWORD PTR [rsp+0x40],rdi
    0x2161c50: mov    rdx,rbx
    0x2161c53: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161c58: lea    rdi,[rsp+0x8]
    0x2161c5d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161c62: lea    rsi,[rip+0xccac63]        # 2e2c8cc <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x46c>
    0x2161c69: lea    rdi,[rsp+0x8]
    0x2161c6e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161c73: lea    rdi,[rbx+0x290]
    0x2161c7a: mov    BYTE PTR [rsp+0x4],0x0
    0x2161c7f: lea    rsi,[rsp+0x8]
    0x2161c84: lea    rcx,[rsp+0x4]
    0x2161c89: xor    r8d,r8d
    0x2161c8c: mov    QWORD PTR [rsp+0x38],rdi
    0x2161c91: mov    rdx,rbx
    0x2161c94: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161c99: lea    rdi,[rsp+0x8]
    0x2161c9e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161ca3: lea    rbp,[rbx+0x2a8]
    0x2161caa: mov    rdi,rbp
    0x2161cad: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2161cb2: lea    r15,[rbx+0x2c0]
    0x2161cb9: mov    rdi,r15
    0x2161cbc: mov    QWORD PTR [rsp+0x30],rbp
    0x2161cc1: call   1f58310 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2161cc6: lea    rsi,[rip+0xccac0d]        # 2e2c8da <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x47a>
    0x2161ccd: lea    rdi,[rsp+0x8]
    0x2161cd2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161cd7: lea    r13,[rbx+0x2d8]
    0x2161cde: lea    rcx,[rip+0xcca5cb]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2161ce5: lea    rsi,[rsp+0x8]
    0x2161cea: xor    r8d,r8d
    0x2161ced: mov    rdi,r13
    0x2161cf0: mov    rdx,rbx
    0x2161cf3: call   1eabe20 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x2161cf8: lea    rdi,[rsp+0x8]
    0x2161cfd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161d02: lea    rsi,[rip+0xccabe1]        # 2e2c8ea <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x48a>
    0x2161d09: lea    rdi,[rsp+0x8]
    0x2161d0e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161d13: lea    r12,[rbx+0x2f0]
    0x2161d1a: lea    rcx,[rip+0xcca58f]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2161d21: lea    rsi,[rsp+0x8]
    0x2161d26: xor    r8d,r8d
    0x2161d29: mov    rdi,r12
    0x2161d2c: mov    rdx,rbx
    0x2161d2f: call   1eabe20 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x2161d34: lea    rdi,[rsp+0x8]
    0x2161d39: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161d3e: mov    rsi,QWORD PTR [rip+0x19b642b]        # 3b18170 <GameCore::AI::Operation::Operation::SyncTeamDefs(FAutoVariableBase*)+0x19ba310>
    0x2161d45: lea    rdi,[rsp+0xa0]
    0x2161d4d: call   1e43a30 <fastdelegate::FastDelegate1<FAutoVariableBase*, void>::FastDelegate1(void (*)(FAutoVariableBase*))@plt>
    0x2161d52: lea    rsi,[rsp+0xa0]
    0x2161d5a: mov    rdi,QWORD PTR [rsp+0x28]
    0x2161d5f: call   1f79cc0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::SetDeltaDesyncCallback(fastdelegate::FastDelegate1<FAutoVariableBase*, void>)@plt>
    0x2161d64: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2161d69: mov    rbp,QWORD PTR [rax]
    0x2161d6c: lea    rdx,[rip+0xccaff5]        # 2e2cd68 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x908>
    0x2161d73: lea    r8,[rip+0xccab80]        # 2e2c8fa <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x49a>
    0x2161d7a: mov    esi,0x52137a3f
    0x2161d7f: xor    ecx,ecx
    0x2161d81: mov    rdi,rax
    0x2161d84: call   QWORD PTR [rbp+0x40]
    0x2161d87: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2161d8c: mov    rbp,rax
    0x2161d8f: mov    rax,QWORD PTR [rbp+0x0]
    0x2161d93: mov    r14,QWORD PTR [rax+0x28]
    0x2161d97: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2161d9c: mov    rcx,QWORD PTR [rax]
    0x2161d9f: mov    esi,0x10b39140
    0x2161da4: mov    rdi,rax
    0x2161da7: call   QWORD PTR [rcx+0x20]
    0x2161daa: movzx  edx,al
    0x2161dad: mov    esi,0x52137a3f
    0x2161db2: mov    rdi,rbp
    0x2161db5: call   r14
    0x2161db8: add    rsp,0xb8
    0x2161dbf: pop    rbx
    0x2161dc0: pop    r12
    0x2161dc2: pop    r13
    0x2161dc4: pop    r14
    0x2161dc6: pop    r15
    0x2161dc8: pop    rbp
    0x2161dc9: ret
    0x2161dca: mov    rbp,rax
    0x2161dcd: lea    rdi,[rsp+0x8]
    0x2161dd2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161dd7: jmp    2161f9a
    0x2161ddc: mov    rbp,rax
    0x2161ddf: jmp    2161f9a
    0x2161de4: mov    rbp,rax
    0x2161de7: lea    rdi,[rsp+0x8]
    0x2161dec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161df1: jmp    2161fa2
    0x2161df6: mov    rbp,rax
    0x2161df9: jmp    2161fa2
    0x2161dfe: mov    rbp,rax
    0x2161e01: jmp    2161faa
    0x2161e06: mov    rbp,rax
    0x2161e09: jmp    2161fb4
    0x2161e0e: mov    rbp,rax
    0x2161e11: lea    rdi,[rsp+0x8]
    0x2161e16: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e1b: jmp    2161fbe
    0x2161e20: mov    rbp,rax
    0x2161e23: jmp    2161fbe
    0x2161e28: mov    rbp,rax
    0x2161e2b: lea    rdi,[rsp+0x8]
    0x2161e30: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e35: jmp    2161fc8
    0x2161e3a: mov    rbp,rax
    0x2161e3d: jmp    2161fc8
    0x2161e42: mov    rbp,rax
    0x2161e45: lea    rdi,[rsp+0x8]
    0x2161e4a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e4f: jmp    2161fd2
    0x2161e54: mov    rbp,rax
    0x2161e57: jmp    2161fd2
    0x2161e5c: mov    rbp,rax
    0x2161e5f: lea    rdi,[rsp+0x8]
    0x2161e64: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e69: jmp    2161fdc
    0x2161e6e: mov    rbp,rax
    0x2161e71: jmp    2161fdc
    0x2161e76: mov    rbp,rax
    0x2161e79: lea    rdi,[rsp+0x8]
    0x2161e7e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e83: jmp    2161fe6
    0x2161e88: mov    rbp,rax
    0x2161e8b: jmp    2161fe6
    0x2161e90: mov    rbp,rax
    0x2161e93: lea    rdi,[rsp+0x8]
    0x2161e98: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e9d: jmp    2161ff0
    0x2161ea2: mov    rbp,rax
    0x2161ea5: jmp    2161ff0
    0x2161eaa: mov    rbp,rax
    0x2161ead: lea    rdi,[rsp+0x8]
    0x2161eb2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161eb7: jmp    2161ffa
    0x2161ebc: mov    rbp,rax
    0x2161ebf: jmp    2161ffa
    0x2161ec4: mov    rbp,rax
    0x2161ec7: lea    rdi,[rsp+0x8]
    0x2161ecc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161ed1: jmp    2162004
    0x2161ed6: mov    rbp,rax
    0x2161ed9: jmp    2162004
    0x2161ede: mov    rbp,rax
    0x2161ee1: lea    rdi,[rsp+0x8]
    0x2161ee6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161eeb: jmp    216200e
    0x2161ef0: mov    rbp,rax
    0x2161ef3: jmp    216200e
    0x2161ef8: mov    rbp,rax
    0x2161efb: lea    rdi,[rsp+0x8]
    0x2161f00: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f05: jmp    216201b
    0x2161f0a: mov    rbp,rax
    0x2161f0d: jmp    216201b
    0x2161f12: mov    rbp,rax
    0x2161f15: lea    rdi,[rsp+0x8]
    0x2161f1a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f1f: jmp    2162028
    0x2161f24: mov    rbp,rax
    0x2161f27: jmp    2162028
    0x2161f2c: mov    rbp,rax
    0x2161f2f: lea    rdi,[rsp+0x8]
    0x2161f34: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f39: jmp    2162032
    0x2161f3e: mov    rbp,rax
    0x2161f41: jmp    2162032
    0x2161f46: mov    rbp,rax
    0x2161f49: lea    rdi,[rsp+0x8]
    0x2161f4e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f53: jmp    216203f
    0x2161f58: mov    rbp,rax
    0x2161f5b: jmp    216203f
    0x2161f60: mov    rbp,rax
    0x2161f63: lea    rdi,[rsp+0x8]
    0x2161f68: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f6d: jmp    216204c
    0x2161f72: mov    rbp,rax
    0x2161f75: jmp    216204c
    0x2161f7a: mov    rbp,rax
    0x2161f7d: lea    rdi,[rsp+0x8]
    0x2161f82: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f87: mov    rdi,rbp
    0x2161f8a: call   1f76d40 <_Unwind_Resume@plt>
    0x2161f8f: mov    rbp,rax
    0x2161f92: mov    rdi,r12
    0x2161f95: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161f9a: mov    rdi,r13
    0x2161f9d: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fa2: mov    rdi,r15
    0x2161fa5: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2161faa: mov    rdi,QWORD PTR [rsp+0x30]
    0x2161faf: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2161fb4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2161fb9: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fbe: mov    rdi,QWORD PTR [rsp+0x40]
    0x2161fc3: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fc8: mov    rdi,QWORD PTR [rsp+0x48]
    0x2161fcd: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fd2: mov    rdi,QWORD PTR [rsp+0x50]
    0x2161fd7: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fdc: mov    rdi,QWORD PTR [rsp+0x58]
    0x2161fe1: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fe6: mov    rdi,QWORD PTR [rsp+0x60]
    0x2161feb: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161ff0: mov    rdi,QWORD PTR [rsp+0x68]
    0x2161ff5: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161ffa: mov    rdi,QWORD PTR [rsp+0x70]
    0x2161fff: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162004: mov    rdi,QWORD PTR [rsp+0x78]
    0x2162009: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216200e: mov    rdi,QWORD PTR [rsp+0x80]
    0x2162016: call   1e85050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216201b: mov    rdi,QWORD PTR [rsp+0x88]
    0x2162023: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162028: mov    rdi,QWORD PTR [rsp+0x28]
    0x216202d: call   1ec6d40 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162032: mov    rdi,QWORD PTR [rsp+0x90]
    0x216203a: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216203f: mov    rdi,QWORD PTR [rsp+0x98]
    0x2162047: call   1f7d400 <FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216204c: mov    rdi,rbx
    0x216204f: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2162054: mov    rdi,rbp
    0x2162057: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_syncArchive.Register("m_opDefinition", &m_opDefinition);
    m_syncArchive.Register("m_controlId", &m_controlId);
    m_syncArchive.Register("m_teams", &m_teams);
    m_syncArchive.Register("m_target", &m_target);
    m_syncArchive.Register("m_rallyPoint", &m_rallyPoint);
    m_syncArchive.Register("m_blockedTurns", &m_blockedTurns);
    m_syncArchive.Register("m_backupTarget", &m_backupTarget);
    m_syncArchive.Register("m_forceTargetSwitch", &m_forceTargetSwitch);
    m_syncArchive.Register("m_opStrength", &m_opStrength);
    m_syncArchive.Register("m_targetStrength", &m_targetStrength);
    m_syncArchive.Register("m_currentCombatStrength", &m_currentCombatStrength);
    m_syncArchive.Register("m_forceReady", &m_forceReady);
    m_syncArchive.Register("m_warReady", &m_warReady);
    m_syncArchive.Register("m_isEmergency", &m_isEmergency);
    m_syncArchive.Register("m_treeControlId", &m_treeControlId);
    m_syncArchive.Register("m_treeManagerId", &m_treeManagerId);
}

// Linux XP2 RVA 0x2162060
Operation::~Operation() {
    Uninitialize();
}

// Linux XP2 RVA 0x2162240
void Operation::Uninitialize() {
    m_syncArchive.variables[2].dirty = true;
    m_teams.clear();
    m_knownEnemies.clear();
    m_knownEnemyDistricts.clear();
    if (m_treeManagerId == UINT32_MAX) return;
    m_player->GetBehaviorTreeManager().RemoveTree(m_treeManagerId);
    m_treeManagerId = UINT32_MAX;
    m_treeControlId = UINT32_MAX;
}

// Linux XP2 RVA 0x2162370
bool Operation::Initialize(GameCore::Player::Instance * player, unsigned id, const GameCore::AI::Operation::OperationDef & def, GameCore::PlayerTypes enemy, const Simulation::PlotCoord & target, const Simulation::PlotCoord & rally) {
    /* XP2 assembly
    0x2162370: push   rbp
    0x2162371: push   r15
    0x2162373: push   r14
    0x2162375: push   r13
    0x2162377: push   r12
    0x2162379: push   rbx
    0x216237a: sub    rsp,0x18
    0x216237e: mov    r12,r9
    0x2162381: mov    r15d,r8d
    0x2162384: mov    r14,rcx
    0x2162387: mov    ebp,edx
    0x2162389: mov    rbx,rsi
    0x216238c: mov    r13,rdi
    0x216238f: mov    rdi,rbx
    0x2162392: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2162397: test   al,al
    0x2162399: je     21623a2
    0x216239b: xor    ebp,ebp
    0x216239d: jmp    21625e2
    0x21623a2: mov    QWORD PTR [r13+0x98],rbx
    0x21623a9: mov    DWORD PTR [rsp],0x0
    0x21623b0: lea    rdi,[r13+0x1b8]
    0x21623b7: mov    rsi,rsp
    0x21623ba: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x21623bf: mov    rdi,r13
    0x21623c2: mov    esi,ebp
    0x21623c4: call   1e6be40 <GameCore::AI::Operation::Operation::SetControlId(unsigned int)@plt>
    0x21623c9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21623ce: mov    QWORD PTR [rsp+0x8],rax
    0x21623d3: lea    rdi,[r13+0x148]
    0x21623da: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21623df: mov    rdi,rax
    0x21623e2: call   1e6bb00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21623e7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21623ec: mov    rcx,QWORD PTR [rax]
    0x21623ef: mov    esi,0x52137a3f
    0x21623f4: mov    rdi,rax
    0x21623f7: call   QWORD PTR [rcx+0x48]
    0x21623fa: mov    QWORD PTR [rsp+0x10],rax
    0x21623ff: lea    rdi,[r13+0xa0]
    0x2162406: mov    rsi,r14
    0x2162409: call   1f56ed0 <void CopyAssignment<GameCore::AI::Operation::OperationDef, FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation> >(FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>&, GameCore::AI::Operation::OperationDef const&)@plt>
    0x216240e: lea    rbp,[r13+0x170]
    0x2162415: mov    rdi,rbp
    0x2162418: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216241d: mov    DWORD PTR [rax],r15d
    0x2162420: mov    ebx,DWORD PTR [r14+0x28]
    0x2162424: mov    rdi,rbp
    0x2162427: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216242c: mov    DWORD PTR [rax+0x4],ebx
    0x216242f: mov    rdi,r12
    0x2162432: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2162437: test   al,al
    0x2162439: je     2162491
    0x216243b: mov    eax,DWORD PTR [r13+0x184]
    0x2162442: mov    rcx,QWORD PTR [rip+0x19b1ccf]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2162449: cmp    eax,DWORD PTR [rcx]
    0x216244b: je     2162458
    0x216244d: mov    rcx,QWORD PTR [rip+0x19a8914]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2162454: cmp    eax,DWORD PTR [rcx]
    0x2162456: jne    2162491
    0x2162458: mov    rdi,QWORD PTR [rsp+0x8]
    0x216245d: mov    rax,QWORD PTR [rdi]
    0x2162460: mov    rsi,r12
    0x2162463: call   QWORD PTR [rax+0x78]
    0x2162466: mov    rcx,QWORD PTR [rax]
    0x2162469: mov    rdi,rax
    0x216246c: call   QWORD PTR [rcx+0x38]
    0x216246f: mov    rbx,rsp
    0x2162472: mov    rdi,rbx
    0x2162475: mov    rsi,rax
    0x2162478: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x216247d: mov    rdi,rbp
    0x2162480: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162485: lea    rdi,[rax+0x18]
    0x2162489: mov    rsi,rbx
    0x216248c: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2162491: mov    rdi,rbp
    0x2162494: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162499: mov    rcx,QWORD PTR [r12]
    0x216249d: mov    QWORD PTR [rax+0x8],rcx
    0x21624a1: mov    rdi,r13
    0x21624a4: call   1f4ca70 <GameCore::AI::Operation::Operation::InitializeTeamDefs()@plt>
    0x21624a9: mov    rdi,r13
    0x21624ac: mov    rsi,r12
    0x21624af: mov    rdx,QWORD PTR [rsp+0x50]
    0x21624b4: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x21624b9: lea    rbp,[r14+0x38]
    0x21624bd: mov    rdi,rbp
    0x21624c0: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x21624c5: test   rax,rax
    0x21624c8: je     216255f
    0x21624ce: mov    rdi,QWORD PTR [r13+0x98]
    0x21624d5: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x21624da: mov    rbx,rax
    0x21624dd: lea    rsi,[rip+0xe34196]        # 2f9667a <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0xda>
    0x21624e4: mov    r15,rsp
    0x21624e7: mov    rdi,r15
    0x21624ea: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21624ef: mov    rdi,rbx
    0x21624f2: mov    rsi,rbp
    0x21624f5: mov    rdx,r15
    0x21624f8: call   1e0c530 <GameCore::AI::BehaviorTree::Manager::CreateOneUseBehaviorTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21624fd: mov    rbp,rax
    0x2162500: mov    rdi,rsp
    0x2162503: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2162508: test   rbp,rbp
    0x216250b: je     216255f
    0x216250d: mov    rsi,QWORD PTR [r13+0x98]
    0x2162514: mov    edx,DWORD PTR [r14+0x40]
    0x2162518: mov    rdi,rbp
    0x216251b: call   1ecda90 <GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance&, GameCore::AI::Control::ControlPriority)@plt>
    0x2162520: mov    rdi,rbp
    0x2162523: mov    rsi,r13
    0x2162526: call   1f84dd0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation*)@plt>
    0x216252b: mov    rdi,rbp
    0x216252e: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x2162533: mov    DWORD PTR [rsp],eax
    0x2162536: lea    rdi,[r13+0x2d8]
    0x216253d: mov    rsi,rsp
    0x2162540: call   1e82b70 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator=(unsigned int&&)@plt>
    0x2162545: mov    rdi,rbp
    0x2162548: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x216254d: mov    DWORD PTR [rsp],eax
    0x2162550: lea    rdi,[r13+0x2f0]
    0x2162557: mov    rsi,rsp
    0x216255a: call   1e82b70 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator=(unsigned int&&)@plt>
    0x216255f: mov    rdi,r13
    0x2162562: call   1e30340 <GameCore::AI::Operation::Operation::UpdateEnemyInfo()@plt>
    0x2162567: mov    esi,0x1
    0x216256c: mov    edx,0x1
    0x2162571: mov    rdi,r13
    0x2162574: call   1ed2380 <GameCore::AI::Operation::Operation::UpdateUnits(bool, bool)@plt>
    0x2162579: mov    bpl,0x1
    0x216257c: mov    rax,QWORD PTR [rsp+0x10]
    0x2162581: test   rax,rax
    0x2162584: je     21625e2
    0x2162586: mov    rbx,r14
    0x2162589: mov    r14,rax
    0x216258c: mov    rax,QWORD PTR [r14]
    0x216258f: mov    rax,QWORD PTR [rax+0x10]
    0x2162593: mov    QWORD PTR [rsp+0x8],rax
    0x2162598: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x216259d: mov    rdi,rax
    0x21625a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21625a5: mov    r15d,eax
    0x21625a8: mov    rdi,QWORD PTR [r13+0x98]
    0x21625af: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21625b4: mov    r12d,eax
    0x21625b7: mov    rdi,rbx
    0x21625ba: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21625bf: mov    rbx,rax
    0x21625c2: lea    rsi,[rip+0xcca37e]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x21625c9: lea    r9,[rip+0xe0da83]        # 2f70053 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2a3>
    0x21625d0: xor    eax,eax
    0x21625d2: mov    rdi,r14
    0x21625d5: mov    edx,r15d
    0x21625d8: mov    ecx,r12d
    0x21625db: mov    r8,rbx
    0x21625de: call   QWORD PTR [rsp+0x8]
    0x21625e2: mov    eax,ebp
    0x21625e4: add    rsp,0x18
    0x21625e8: pop    rbx
    0x21625e9: pop    r12
    0x21625eb: pop    r13
    0x21625ed: pop    r14
    0x21625ef: pop    r15
    0x21625f1: pop    rbp
    0x21625f2: ret
    0x21625f3: mov    rbx,rax
    0x21625f6: mov    rdi,rsp
    0x21625f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21625fe: mov    rdi,rbx
    0x2162601: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (player->game->GetConfiguration(player->GetID()).IsHuman()) return false;
    m_player = player;
    m_syncArchive.variables[5].dirty = true;
    m_blockedTurns = 0;
    SetControlId(id);
    m_syncArchive.variables[2].dirty = true;
    m_teams.clear();
    m_syncArchive.variables[0].dirty = true;
    m_opDefinition = def;
    m_syncArchive.variables[3].dirty = true;
    m_target.Enemy = enemy;
    m_target.TargetType = def.TargetType;
    if (target.IsValid()) resolveDistrict(*this, target);
    m_target.Location = target;
    InitializeTeamDefs();
    SetTargetAndRallyPoints(target, rally);
    if (!def.BehaviorTreeName.empty()) {
        auto& manager = m_player->GetBehaviorTreeManager();
        if (auto* tree = manager.CreateOneUseBehaviorTree(def.BehaviorTreeName, "Operation")) {
            tree->AddToAiControl(*m_player, def.Priority);
            tree->AssignOperation(this);
            m_syncArchive.variables[14].dirty = true;
            m_treeControlId = tree->GetControlId();
            m_syncArchive.variables[15].dirty = true;
            m_treeManagerId = tree->GetTreeId();
        }
    }
    UpdateEnemyInfo();
    UpdateUnits(true, true);
    return true;
}

// Linux XP2 RVA 0x2162610
void Operation::SetTargetAndRallyPoints(const Simulation::PlotCoord & target, const Simulation::PlotCoord & rally) {
    m_syncArchive.variables[3].dirty = true;
    m_target.Location = target;
    m_syncArchive.variables[4].dirty = true;
    m_rallyPoint = rally;
    m_syncArchive.variables[2].dirty = true;
    for (auto& team : m_teams) {
        team.SetRallyPoint(m_rallyPoint);
        team.SetTargetPoint(m_target.Location);
    }
}

// Linux XP2 RVA 0x21626b0
void Operation::UpdateEnemyInfo() {
    if (m_forceTargetSwitch && m_backupTarget.Location.IsValid()) {
        SwitchToBackupTarget();
        m_forceTargetSwitch = false;
    }
    const auto& game = *m_player->game;
    const auto* targets = m_player->external_targets ? &m_player->GetTargets() : nullptr;
    m_knownEnemyDistricts.clear();
    m_syncArchive.variables[9].dirty = true;
    m_targetStrength = 0;
    m_knownEnemies.clear();
    std::vector<CivKnowledge::ArmyUnitInfo> army;
    int enemyStrength = 0;
    const int enemy = int(m_target.Enemy);
    for (int player : game.GetAliveIDs()) {
        if (!targets) throw std::logic_error("missing operation targets");
        if (player != enemy) {
            if (enemy != -1) continue;
            if (!targets->relations) throw std::logic_error("missing operation diplomacy");
            if (!targets->relations->IsAtWar(m_player->GetID(), player)) continue;
        }
        const auto& knowledge = targets->GetKnowledgeBase();
        const int strength = knowledge.GetArmyAt(PlayerTypes(player), m_target.Location, 3, army, 0, 2, false);
        if (player == enemy) enemyStrength = strength;
        m_targetStrength = int(unsigned(m_targetStrength) + strength);
        for (unsigned i = 0; i < knowledge.NumKnownCities(); ++i) {
            const auto& city = knowledge.GetKnownCity(i);
            if (city.OwnedBy(PlayerTypes(player)) && game.map->GetPlotDistance(city.GetLocation(), m_target.Location) <= 3)
                m_knownEnemyDistricts.push_back(city);
        }
        for (const auto& unit : army) {
            auto found = std::ranges::find(m_knownEnemies, unit.UnitType, &CivKnowledge::ArmyUnitInfo::UnitType);
            if (found == m_knownEnemies.end()) m_knownEnemies.push_back(unit);
            else found->Num += unit.Num;
        }
    }
    bool adjusted = enemy != -1 && !game.IsMajor(enemy);
    for (const auto& city : m_knownEnemyDistricts) {
        m_targetStrength = int(unsigned(m_targetStrength) + city.GetDefense(false));
        if (city.GetDefense(false) <= 0 || adjusted) continue;
        const auto* stats = game.GetPlayer(city.GetId().GetOwner())->GetStats();
        const int melee = stats->GetMaxMeleeStrengthTrained();
        adjusted = true;
        if (enemyStrength < melee)
            m_targetStrength = int(unsigned(m_targetStrength) + melee - enemyStrength);
    }
}

// Linux XP2 RVA 0x2162b20
void Operation::UpdateUnits(bool lockTeamUnits, bool clearNewUnits) {
    /* XP2 assembly
    0x2162b20: push   rbp
    0x2162b21: push   r15
    0x2162b23: push   r14
    0x2162b25: push   r13
    0x2162b27: push   r12
    0x2162b29: push   rbx
    0x2162b2a: sub    rsp,0x68
    0x2162b2e: mov    DWORD PTR [rsp+0x2c],edx
    0x2162b32: mov    r12d,esi
    0x2162b35: mov    r13,rdi
    0x2162b38: mov    DWORD PTR [rsp+0x48],0x0
    0x2162b40: lea    rdi,[r13+0x218]
    0x2162b47: lea    rsi,[rsp+0x48]
    0x2162b4c: mov    QWORD PTR [rsp+0x40],rdi
    0x2162b51: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162b56: mov    rdi,r13
    0x2162b59: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x2162b5e: mov    eax,DWORD PTR [rax+0x28]
    0x2162b61: mov    rcx,QWORD PTR [rip+0x19b3a00]        # 3b16568 <GameCore::AI::TARGET_NAVAL_SUPERIORITY-0xea374>
    0x2162b68: cmp    eax,DWORD PTR [rcx]
    0x2162b6a: jne    2162bd4
    0x2162b6c: mov    rdi,QWORD PTR [r13+0x98]
    0x2162b73: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2162b78: mov    esi,DWORD PTR [r13+0x300]
    0x2162b7f: mov    rdi,rax
    0x2162b82: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2162b87: mov    rbx,rax
    0x2162b8a: test   rbx,rbx
    0x2162b8d: je     2162bd4
    0x2162b8f: mov    rdi,QWORD PTR [r13+0x98]
    0x2162b96: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2162b9b: mov    ebp,eax
    0x2162b9d: cmp    ebp,0xffffffff
    0x2162ba0: je     2162bd4
    0x2162ba2: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2162ba7: mov    rdi,rax
    0x2162baa: mov    esi,ebp
    0x2162bac: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2162bb1: mov    rdi,rax
    0x2162bb4: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2162bb9: imul   esi,eax,0x64
    0x2162bbc: lea    rbp,[rsp+0x60]
    0x2162bc1: mov    rdi,rbp
    0x2162bc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2162bc9: mov    rdi,rbx
    0x2162bcc: mov    rsi,rbp
    0x2162bcf: call   1e4bf90 <GameCore::AI::BehaviorTree::BehaviorTree::SetPresentValue(FixedPointT<8u>)@plt>
    0x2162bd4: lea    rbx,[rsp+0x48]
    0x2162bd9: mov    rdi,rbx
    0x2162bdc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2162be1: mov    rdi,QWORD PTR [r13+0x98]
    0x2162be8: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2162bed: mov    esi,DWORD PTR [r13+0x2e8]
    0x2162bf4: mov    rdi,rax
    0x2162bf7: mov    rdx,rbx
    0x2162bfa: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2162bff: lea    rbx,[rsp+0x48]
    0x2162c04: mov    rdi,rbx
    0x2162c07: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162c0c: mov    r14,rax
    0x2162c0f: mov    rdi,rbx
    0x2162c12: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162c17: lea    r15,[r13+0x148]
    0x2162c1e: mov    QWORD PTR [rsp+0x18],rax
    0x2162c23: cmp    r14,rax
    0x2162c26: mov    QWORD PTR [rsp+0x38],r15
    0x2162c2b: je     2162d41
    0x2162c31: lea    rbp,[r13+0x158]
    0x2162c38: xor    eax,eax
    0x2162c3a: mov    QWORD PTR [rsp+0x10],rax
    0x2162c3f: mov    DWORD PTR [rsp+0x28],r12d
    0x2162c44: mov    QWORD PTR [rsp+0x30],rbp
    0x2162c49: mov    rdi,rbp
    0x2162c4c: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2162c51: mov    rbx,rax
    0x2162c54: mov    rdi,rbp
    0x2162c57: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2162c5c: mov    rbp,rax
    0x2162c5f: cmp    rbx,rbp
    0x2162c62: je     2162cd0
    0x2162c64: xor    r12d,r12d
    0x2162c67: nop    WORD PTR [rax+rax*1+0x0]
    0x2162c70: mov    rdi,rbx
    0x2162c73: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x2162c78: mov    r15,rax
    0x2162c7b: mov    rdi,rbx
    0x2162c7e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x2162c83: cmp    r15,rax
    0x2162c86: je     2162c9e
    0x2162c88: mov    ecx,DWORD PTR [r14]
    0x2162c8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2162c90: cmp    DWORD PTR [r15],ecx
    0x2162c93: je     2162c9e
    0x2162c95: add    r15,0x4
    0x2162c99: cmp    rax,r15
    0x2162c9c: jne    2162c90
    0x2162c9e: mov    rdi,rbx
    0x2162ca1: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x2162ca6: cmp    r15,rax
    0x2162ca9: je     2162cae
    0x2162cab: mov    r12b,0x1
    0x2162cae: add    rbx,0x118
    0x2162cb5: cmp    rbx,rbp
    0x2162cb8: jne    2162c70
    0x2162cba: test   r12b,0x1
    0x2162cbe: mov    r12d,DWORD PTR [rsp+0x28]
    0x2162cc3: mov    r15,QWORD PTR [rsp+0x38]
    0x2162cc8: jne    2162d26
    0x2162cca: nop    WORD PTR [rax+rax*1+0x0]
    0x2162cd0: mov    rdi,QWORD PTR [r13+0x98]
    0x2162cd7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2162cdc: mov    esi,DWORD PTR [r14]
    0x2162cdf: mov    rdi,rax
    0x2162ce2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2162ce7: mov    rbx,rax
    0x2162cea: mov    rbp,QWORD PTR [rsp+0x30]
    0x2162cef: test   rbx,rbx
    0x2162cf2: je     2162d30
    0x2162cf4: mov    rdi,rbx
    0x2162cf7: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2162cfc: test   al,al
    0x2162cfe: jne    2162d30
    0x2162d00: mov    rdi,r15
    0x2162d03: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162d08: xor    esi,esi
    0x2162d0a: mov    rdi,rax
    0x2162d0d: call   1e2de00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2162d12: mov    cl,0x1
    0x2162d14: mov    QWORD PTR [rsp+0x10],rcx
    0x2162d19: mov    rdi,rax
    0x2162d1c: mov    rsi,rbx
    0x2162d1f: call   1f65f40 <GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance*)@plt>
    0x2162d24: jmp    2162d30
    0x2162d26: mov    rbp,QWORD PTR [rsp+0x30]
    0x2162d2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2162d30: add    r14,0x4
    0x2162d34: cmp    r14,QWORD PTR [rsp+0x18]
    0x2162d39: jne    2162c49
    0x2162d3f: jmp    2162d48
    0x2162d41: xor    eax,eax
    0x2162d43: mov    QWORD PTR [rsp+0x10],rax
    0x2162d48: mov    rdi,r15
    0x2162d4b: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162d50: mov    rbx,rax
    0x2162d53: mov    rdi,rbx
    0x2162d56: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162d5b: mov    rbp,rax
    0x2162d5e: mov    rdi,rbx
    0x2162d61: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162d66: mov    r15,rax
    0x2162d69: cmp    rbp,r15
    0x2162d6c: je     2162e31
    0x2162d72: test   BYTE PTR [rsp+0x10],0x1
    0x2162d77: sete   al
    0x2162d7a: and    al,BYTE PTR [rsp+0x2c]
    0x2162d7e: movzx  ecx,r12b
    0x2162d82: mov    DWORD PTR [rsp+0x18],ecx
    0x2162d86: movzx  r14d,al
    0x2162d8a: nop    WORD PTR [rax+rax*1+0x0]
    0x2162d90: cmp    DWORD PTR [r13+0x180],0xffffffff
    0x2162d98: je     2162dc0
    0x2162d9a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2162d9f: mov    esi,DWORD PTR [r13+0x180]
    0x2162da6: mov    rdi,rax
    0x2162da9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2162dae: mov    r12,rax
    0x2162db1: jmp    2162dc3
    0x2162db3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2162dc0: xor    r12d,r12d
    0x2162dc3: mov    esi,DWORD PTR [r13+0x240]
    0x2162dca: mov    ebx,DWORD PTR [r13+0x2e8]
    0x2162dd1: lea    rdi,[rsp+0x20]
    0x2162dd6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2162ddb: mov    rdi,rbp
    0x2162dde: mov    esi,ebx
    0x2162de0: lea    rdx,[rsp+0x20]
    0x2162de5: mov    rcx,r12
    0x2162de8: mov    r8d,DWORD PTR [rsp+0x18]
    0x2162ded: mov    r9d,r14d
    0x2162df0: call   1f765b0 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)@plt>
    0x2162df5: add    eax,DWORD PTR [r13+0x228]
    0x2162dfc: mov    DWORD PTR [rsp+0xc],eax
    0x2162e00: mov    rdi,QWORD PTR [rsp+0x40]
    0x2162e05: lea    rsi,[rsp+0xc]
    0x2162e0a: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162e0f: cmp    BYTE PTR [r13+0xe0],0x0
    0x2162e17: je     2162e21
    0x2162e19: mov    rdi,rbp
    0x2162e1c: call   1e88980 <GameCore::AI::Operation::OperationTeam::UpdateMovePoints()@plt>
    0x2162e21: add    rbp,0x118
    0x2162e28: cmp    r15,rbp
    0x2162e2b: jne    2162d90
    0x2162e31: mov    DWORD PTR [rsp+0xc],0x0
    0x2162e39: lea    r14,[r13+0x248]
    0x2162e40: lea    rsi,[rsp+0xc]
    0x2162e45: mov    rdi,r14
    0x2162e48: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162e4d: mov    rdi,QWORD PTR [rsp+0x38]
    0x2162e52: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162e57: mov    rbp,rax
    0x2162e5a: mov    rdi,rbp
    0x2162e5d: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162e62: mov    rbx,rax
    0x2162e65: mov    rdi,rbp
    0x2162e68: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162e6d: mov    rbp,rax
    0x2162e70: cmp    rbx,rbp
    0x2162e73: je     2162ec1
    0x2162e75: lea    r15,[r13+0xb0]
    0x2162e7c: nop    DWORD PTR [rax+0x0]
    0x2162e80: mov    r12d,DWORD PTR [r13+0x180]
    0x2162e87: mov    rdi,r15
    0x2162e8a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2162e8f: mov    rdi,rbx
    0x2162e92: mov    esi,r12d
    0x2162e95: mov    rdx,rax
    0x2162e98: call   1f344c0 <GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)@plt>
    0x2162e9d: add    eax,DWORD PTR [r13+0x258]
    0x2162ea4: mov    DWORD PTR [rsp+0xc],eax
    0x2162ea8: mov    rdi,r14
    0x2162eab: lea    rsi,[rsp+0xc]
    0x2162eb0: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162eb5: add    rbx,0x118
    0x2162ebc: cmp    rbp,rbx
    0x2162ebf: jne    2162e80
    0x2162ec1: lea    rdi,[rsp+0x48]
    0x2162ec6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162ecb: add    rsp,0x68
    0x2162ecf: pop    rbx
    0x2162ed0: pop    r12
    0x2162ed2: pop    r13
    0x2162ed4: pop    r14
    0x2162ed6: pop    r15
    0x2162ed8: pop    rbp
    0x2162ed9: ret
    0x2162eda: jmp    2162eee
    0x2162edc: jmp    2162eee
    0x2162ede: jmp    2162eee
    0x2162ee0: jmp    2162eee
    0x2162ee2: jmp    2162eee
    0x2162ee4: jmp    2162eee
    0x2162ee6: jmp    2162eee
    0x2162ee8: jmp    2162eee
    0x2162eea: jmp    2162eee
    0x2162eec: jmp    2162eee
    0x2162eee: mov    rbx,rax
    0x2162ef1: lea    rdi,[rsp+0x48]
    0x2162ef6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162efb: mov    rdi,rbx
    0x2162efe: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_syncArchive.variables[8].dirty = true;
    m_opStrength = 0;
    if (matchesTarget(*this, GetOpDef().TargetType, "TARGET_NAVAL_SUPERIORITY")) {
        if (auto* tree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId)) {
            const auto era = m_player->GetEra();
            if (era != -1) {
                FixedPointT<8> value;
                value = int(unsigned(m_player->game->config.eras.at(era).chronology) * 100);
                tree->SetPresentValue(value);
            }
        }
    }
    std::vector<unsigned> ids;
    m_player->GetAiControlManager().GetMyUnits(m_treeControlId, ids);
    bool assigned = false;
    for (const auto id : ids) {
        if (std::ranges::any_of(m_teams, [id](const auto& team) {
            return std::ranges::find(team.m_teamMembers, id) != team.m_teamMembers.end();
        })) continue;
        auto* units = m_player->EditUnits();
        auto* unit = RecycledIDContainer<Unit::Instance>::Find(units->units, id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        m_syncArchive.variables[2].dirty = true;
        m_teams.at(0).AssignToTeam(unit);
        assigned = true;
    }
    m_syncArchive.variables[2].dirty = true;
    for (auto& team : m_teams) {
        const auto* enemy = int(m_target.Enemy) == -1 ? nullptr : m_player->game->GetPlayer(int(m_target.Enemy));
        FixedPointT<8> strength;
        strength = m_targetStrength;
        const int delta = team.UpdateUnits(m_treeControlId, strength, enemy, lockTeamUnits, clearNewUnits && !assigned);
        m_opStrength = int(unsigned(m_opStrength) + unsigned(delta));
        if (m_opDefinition.UpdateTeamPoints) team.UpdateMovePoints();
    }
    m_syncArchive.variables[10].dirty = true;
    m_currentCombatStrength = 0;
    for (auto& team : m_teams) {
        const auto delta = team.FindBattleLinesAgainst(m_target.Enemy, m_opDefinition.OpName.c_str());
        m_currentCombatStrength = int(unsigned(m_currentCombatStrength) + unsigned(delta));
    }
}

// XP2 pending 0x2162f10
bool Operation::IsActive() const {
    /* XP2 assembly
    0x2162f10: push   rbx
    0x2162f11: mov    rbx,rdi
    0x2162f14: lea    rdi,[rbx+0x2d8]
    0x2162f1b: lea    rsi,[rip+0xcc938e]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2162f22: call   1f5e4e0 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator!=(unsigned int const&) const@plt>
    0x2162f27: test   al,al
    0x2162f29: je     2162f4d
    0x2162f2b: mov    rdi,QWORD PTR [rbx+0x98]
    0x2162f32: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2162f37: mov    esi,DWORD PTR [rbx+0x2e8]
    0x2162f3d: mov    rdi,rax
    0x2162f40: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x2162f45: test   rax,rax
    0x2162f48: setne  al
    0x2162f4b: jmp    2162f4f
    0x2162f4d: xor    eax,eax
    0x2162f4f: pop    rbx
    0x2162f50: ret
    */
    xp2::unimplemented(0x2162f10);
}

// XP2 pending 0x2162f60
bool Operation::MeetsMinimumRequirements() const {
    /* XP2 assembly
    0x2162f60: push   rbp
    0x2162f61: push   r14
    0x2162f63: push   rbx
    0x2162f64: mov    rbp,rdi
    0x2162f67: add    rbp,0x158
    0x2162f6e: mov    rdi,rbp
    0x2162f71: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2162f76: mov    rbx,rax
    0x2162f79: mov    rdi,rbp
    0x2162f7c: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2162f81: mov    r14,rax
    0x2162f84: mov    bpl,0x1
    0x2162f87: cmp    rbx,r14
    0x2162f8a: je     2162fa7
    0x2162f8c: nop    DWORD PTR [rax+0x0]
    0x2162f90: mov    rdi,rbx
    0x2162f93: call   1f8c3f0 <GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const@plt>
    0x2162f98: and    bpl,al
    0x2162f9b: add    rbx,0x118
    0x2162fa2: cmp    r14,rbx
    0x2162fa5: jne    2162f90
    0x2162fa7: mov    eax,ebp
    0x2162fa9: pop    rbx
    0x2162faa: pop    r14
    0x2162fac: pop    rbp
    0x2162fad: ret
    */
    xp2::unimplemented(0x2162f60);
}

// Linux XP2 RVA 0x2162fb0
bool Operation::IsReady() const {
    const auto* tree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId);
    if (m_forceReady || (tree && !tree->CanRecruit())) return true;
    bool ready = true;
    for (const auto& team : m_teams) ready &= team.IsReady(m_player, m_isEmergency);
    return ready;
}

// XP2 pending 0x2163060
bool Operation::IsFullStrength() const {
    /* XP2 assembly
    0x2163060: push   rbp
    0x2163061: push   r14
    0x2163063: push   rbx
    0x2163064: mov    r14,rdi
    0x2163067: mov    rdi,QWORD PTR [r14+0x98]
    0x216306e: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2163073: mov    esi,DWORD PTR [r14+0x300]
    0x216307a: mov    rdi,rax
    0x216307d: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2163082: mov    bpl,0x1
    0x2163085: cmp    BYTE PTR [r14+0x270],0x0
    0x216308d: je     2163096
    0x216308f: mov    eax,ebp
    0x2163091: pop    rbx
    0x2163092: pop    r14
    0x2163094: pop    rbp
    0x2163095: ret
    0x2163096: test   rax,rax
    0x2163099: je     21630a7
    0x216309b: mov    rdi,rax
    0x216309e: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x21630a3: test   al,al
    0x21630a5: je     216308f
    0x21630a7: add    r14,0x158
    0x21630ae: mov    rdi,r14
    0x21630b1: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21630b6: mov    rbx,rax
    0x21630b9: mov    rdi,r14
    0x21630bc: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21630c1: mov    r14,rax
    0x21630c4: cmp    rbx,r14
    0x21630c7: je     216308f
    0x21630c9: mov    bpl,0x1
    0x21630cc: nop    DWORD PTR [rax+0x0]
    0x21630d0: xor    edx,edx
    0x21630d2: mov    rdi,rbx
    0x21630d5: call   1f28dd0 <GameCore::AI::Operation::OperationTeam::IsFullStrengfth(GameCore::Player::Instance const*, bool) const@plt>
    0x21630da: and    bpl,al
    0x21630dd: add    rbx,0x118
    0x21630e4: cmp    r14,rbx
    0x21630e7: jne    21630d0
    0x21630e9: jmp    216308f
    */
    xp2::unimplemented(0x2163060);
}

// XP2 pending 0x21630f0
bool Operation::IsFinished() const {
    /* XP2 assembly
    0x21630f0: push   rbp
    0x21630f1: push   r15
    0x21630f3: push   r14
    0x21630f5: push   r12
    0x21630f7: push   rbx
    0x21630f8: mov    r12,rdi
    0x21630fb: mov    rdi,QWORD PTR [r12+0x98]
    0x2163103: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2163108: mov    rdi,rax
    0x216310b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2163110: mov    ecx,DWORD PTR [r12+0x184]
    0x2163118: mov    rdx,QWORD PTR [rip+0x19a6f19]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x216311f: cmp    ecx,DWORD PTR [rdx]
    0x2163121: jne    2163189
    0x2163123: mov    rdi,rax
    0x2163126: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x216312b: mov    rbx,rax
    0x216312e: mov    rdi,rbx
    0x2163131: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163136: mov    rbp,rax
    0x2163139: mov    rdi,rbx
    0x216313c: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2163141: mov    rbx,rax
    0x2163144: mov    r14b,0x1
    0x2163147: cmp    rbp,rbx
    0x216314a: je     2163218
    0x2163150: add    r12,0x188
    0x2163157: nop    WORD PTR [rax+rax*1+0x0]
    0x2163160: mov    rdi,rbp
    0x2163163: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x2163168: mov    rdi,rax
    0x216316b: mov    rsi,r12
    0x216316e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2163173: test   al,al
    0x2163175: jne    2163215
    0x216317b: add    rbp,0x10
    0x216317f: cmp    rbx,rbp
    0x2163182: jne    2163160
    0x2163184: jmp    2163218
    0x2163189: mov    rdx,QWORD PTR [rip+0x19b0f88]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2163190: cmp    ecx,DWORD PTR [rdx]
    0x2163192: je     21631b8
    0x2163194: mov    rdx,QWORD PTR [rip+0x19a7bcd]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x216319b: cmp    ecx,DWORD PTR [rdx]
    0x216319d: je     21631b8
    0x216319f: mov    rax,QWORD PTR [rip+0x19a96e2]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21631a6: cmp    ecx,DWORD PTR [rax]
    0x21631a8: je     2163215
    0x21631aa: mov    rax,QWORD PTR [rip+0x19b9e07]        # 3b1cfb8 <GameCore::AI::TARGET_SETTLE_LOCATION-0xe3914>
    0x21631b1: cmp    ecx,DWORD PTR [rax]
    0x21631b3: setne  al
    0x21631b6: jmp    216321b
    0x21631b8: mov    rdi,rax
    0x21631bb: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21631c0: mov    rbx,rax
    0x21631c3: mov    rdi,rbx
    0x21631c6: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21631cb: mov    rbp,rax
    0x21631ce: mov    rdi,rbx
    0x21631d1: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21631d6: mov    r15,rax
    0x21631d9: mov    r14b,0x1
    0x21631dc: cmp    rbp,r15
    0x21631df: je     2163218
    0x21631e1: add    r12,0x188
    0x21631e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21631f0: mov    rdi,rbp
    0x21631f3: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21631f8: mov    rdi,rax
    0x21631fb: mov    rsi,r12
    0x21631fe: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2163203: test   al,al
    0x2163205: jne    2163215
    0x2163207: add    rbp,0xe0
    0x216320e: cmp    r15,rbp
    0x2163211: jne    21631f0
    0x2163213: jmp    2163218
    0x2163215: xor    r14d,r14d
    0x2163218: mov    eax,r14d
    0x216321b: pop    rbx
    0x216321c: pop    r12
    0x216321e: pop    r14
    0x2163220: pop    r15
    0x2163222: pop    rbp
    0x2163223: ret
    */
    xp2::unimplemented(0x21630f0);
}

// Linux XP2 RVA 0x2163230
void Operation::SwitchToBackupTarget() {
    if (!m_backupTarget.Location.IsValid()) return;
    const auto enemy = m_target.Enemy;
    m_syncArchive.variables[3].dirty = true;
    m_target = m_backupTarget;
    m_target.Enemy = enemy;
    resolveDistrict(*this, m_backupTarget.Location);
    m_syncArchive.variables[2].dirty = true;
    for (auto& team : m_teams) {
        team.SetTargetPoint(m_target.Location);
        if (m_target.Rally.IsValid()) team.SetRallyPoint(m_target.Rally);
    }
    m_syncArchive.variables[7].dirty = true;
    m_forceTargetSwitch = false;
}

// Linux XP2 RVA 0x2163380
void Operation::SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval) {
    if (eval.IsValid()) {
        m_syncArchive.variables[6].dirty = true;
        m_backupTarget.Enemy = eval.GetEnemy();
        m_backupTarget.Location = eval.GetTarget();
        m_backupTarget.Rally = eval.GetRally();
        m_backupTarget.TargetType = eval.GetOp()->TargetType;
    }
    const bool valid = IsTargetValid(true);
    m_syncArchive.variables[5].dirty = true;
    m_blockedTurns = valid ? 0 : int(unsigned(m_blockedTurns) + 1);
}

// Linux XP2 RVA 0x2163470
bool Operation::IsTargetValid(bool checkForBlocked) const {
    /* XP2 assembly
    0x2163470: push   rbp
    0x2163471: push   r15
    0x2163473: push   r14
    0x2163475: push   r13
    0x2163477: push   r12
    0x2163479: push   rbx
    0x216347a: sub    rsp,0xfe8
    0x2163481: mov    r12d,esi
    0x2163484: mov    r15,rdi
    0x2163487: mov    eax,DWORD PTR [r15+0x184]
    0x216348e: mov    rcx,QWORD PTR [rip+0x19b0c83]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2163495: cmp    eax,DWORD PTR [rcx]
    0x2163497: jne    216355f
    0x216349d: lea    rdi,[r15+0x198]
    0x21634a4: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21634a9: mov    r12,rax
    0x21634ac: test   r12,r12
    0x21634af: je     2163866
    0x21634b5: mov    rdi,r12
    0x21634b8: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x21634bd: lea    rbx,[rsp+0x40]
    0x21634c2: mov    rdi,rbx
    0x21634c5: mov    rsi,rax
    0x21634c8: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21634cd: lea    rdi,[rsp+0x30]
    0x21634d2: mov    rsi,rbx
    0x21634d5: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x21634da: mov    rdi,QWORD PTR [r15+0x98]
    0x21634e1: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21634e6: mov    rdi,rax
    0x21634e9: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21634ee: mov    rdi,rax
    0x21634f1: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21634f6: mov    rbp,rax
    0x21634f9: mov    rdi,rbp
    0x21634fc: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163501: mov    rbx,rax
    0x2163504: mov    rdi,rbp
    0x2163507: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x216350c: mov    rbp,rax
    0x216350f: cmp    rbx,rbp
    0x2163512: je     2163866
    0x2163518: lea    r14,[rsp+0x38]
    0x216351d: lea    r13,[rsp+0x30]
    0x2163522: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2163530: mov    rdi,r14
    0x2163533: mov    rsi,rbx
    0x2163536: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x216353b: mov    rdi,r14
    0x216353e: mov    rsi,r13
    0x2163541: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2163546: test   al,al
    0x2163548: jne    216387e
    0x216354e: add    rbx,0xe0
    0x2163555: cmp    rbp,rbx
    0x2163558: jne    2163530
    0x216355a: jmp    2163866
    0x216355f: mov    rcx,QWORD PTR [rip+0x19b85ea]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x2163566: cmp    eax,DWORD PTR [rcx]
    0x2163568: jne    2163685
    0x216356e: lea    r13,[r15+0x188]
    0x2163575: mov    rdi,r13
    0x2163578: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x216357d: test   al,al
    0x216357f: je     2163866
    0x2163585: mov    rdi,QWORD PTR [r15+0x98]
    0x216358c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2163591: mov    rdi,rax
    0x2163594: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2163599: mov    r14,rax
    0x216359c: lea    rbp,[rsp+0x40]
    0x21635a1: mov    rdi,rbp
    0x21635a4: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21635a9: mov    esi,DWORD PTR [r15+0x180]
    0x21635b0: mov    ecx,0x6
    0x21635b5: mov    r9d,0xa
    0x21635bb: mov    rdi,r14
    0x21635be: mov    rdx,r13
    0x21635c1: mov    r8,rbp
    0x21635c4: push   0x0
    0x21635c6: push   0x2
    0x21635c8: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21635cd: add    rsp,0x10
    0x21635d1: test   eax,eax
    0x21635d3: jle    21639e9
    0x21635d9: mov    rdi,QWORD PTR [r15+0x98]
    0x21635e0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21635e5: mov    esi,DWORD PTR [r15+0x180]
    0x21635ec: mov    rdi,rax
    0x21635ef: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x21635f4: test   al,al
    0x21635f6: je     2163979
    0x21635fc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2163601: mov    rdi,rax
    0x2163604: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2163609: mov    rbx,rax
    0x216360c: mov    rdi,rbx
    0x216360f: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2163614: mov    rbp,rax
    0x2163617: mov    rdi,rbx
    0x216361a: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x216361f: mov    r12,rax
    0x2163622: cmp    rbp,r12
    0x2163625: je     21639e9
    0x216362b: lea    rbx,[rsp+0x40]
    0x2163630: mov    rdi,QWORD PTR [r15+0x98]
    0x2163637: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x216363c: mov    esi,DWORD PTR [rbp+0x0]
    0x216363f: mov    rdi,rax
    0x2163642: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2163647: test   al,al
    0x2163649: je     2163677
    0x216364b: mov    esi,DWORD PTR [rbp+0x0]
    0x216364e: mov    ecx,0x6
    0x2163653: mov    r9d,0xa
    0x2163659: mov    rdi,r14
    0x216365c: mov    rdx,r13
    0x216365f: mov    r8,rbx
    0x2163662: push   0x0
    0x2163664: push   0x2
    0x2163666: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x216366b: add    rsp,0x10
    0x216366f: test   eax,eax
    0x2163671: jg     2163c15
    0x2163677: add    rbp,0x4
    0x216367b: cmp    r12,rbp
    0x216367e: jne    2163630
    0x2163680: jmp    21639e9
    0x2163685: mov    rcx,QWORD PTR [rip+0x19b992c]        # 3b1cfb8 <GameCore::AI::TARGET_SETTLE_LOCATION-0xe3914>
    0x216368c: cmp    eax,DWORD PTR [rcx]
    0x216368e: jne    21637ea
    0x2163694: mov    rdi,QWORD PTR [r15+0x98]
    0x216369b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21636a0: mov    edi,eax
    0x21636a2: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21636a7: mov    r14,rax
    0x21636aa: lea    rbx,[r15+0x188]
    0x21636b1: mov    rdi,rbx
    0x21636b4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21636b9: test   al,al
    0x21636bb: je     2163866
    0x21636c1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21636c6: mov    rcx,QWORD PTR [rax]
    0x21636c9: mov    rdi,rax
    0x21636cc: mov    rsi,rbx
    0x21636cf: call   QWORD PTR [rcx+0x78]
    0x21636d2: mov    rbp,rax
    0x21636d5: test   rbp,rbp
    0x21636d8: je     21639fb
    0x21636de: mov    rdi,QWORD PTR [r15+0x98]
    0x21636e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21636ea: mov    r13d,eax
    0x21636ed: lea    rdi,[rsp+0x40]
    0x21636f2: mov    rsi,rbp
    0x21636f5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21636fa: mov    edi,r13d
    0x21636fd: lea    rsi,[rsp+0x40]
    0x2163702: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2163707: test   eax,eax
    0x2163709: je     2163866
    0x216370f: mov    rdi,r14
    0x2163712: mov    rsi,rbx
    0x2163715: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x216371a: mov    r14b,0x1
    0x216371d: test   rbp,rbp
    0x2163720: je     2163869
    0x2163726: test   al,al
    0x2163728: je     2163869
    0x216372e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2163733: mov    rcx,QWORD PTR [rax]
    0x2163736: mov    rdi,rax
    0x2163739: call   QWORD PTR [rcx+0xc0]
    0x216373f: mov    rbp,rax
    0x2163742: mov    rdi,rbp
    0x2163745: mov    rsi,rbx
    0x2163748: call   1f0c200 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&) const@plt>
    0x216374d: test   eax,eax
    0x216374f: jle    2163a06
    0x2163755: xor    edx,edx
    0x2163757: mov    rdi,rbp
    0x216375a: mov    rsi,rbx
    0x216375d: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2163762: mov    rbx,rax
    0x2163765: mov    rdi,rbx
    0x2163768: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x216376d: mov    rbp,rax
    0x2163770: mov    rdi,rbx
    0x2163773: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2163778: mov    r14,rax
    0x216377b: cmp    rbp,r14
    0x216377e: je     2163a06
    0x2163784: lea    rbx,[rsp+0x40]
    0x2163789: mov    rdi,rbx
    0x216378c: mov    rsi,rbp
    0x216378f: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2163794: mov    rdi,rbx
    0x2163797: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x216379c: mov    rbx,rax
    0x216379f: mov    rdi,QWORD PTR [r15+0x98]
    0x21637a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21637ab: mov    r13d,eax
    0x21637ae: mov    rdi,rbx
    0x21637b1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21637b6: cmp    r13d,eax
    0x21637b9: je     21637dc
    0x21637bb: mov    r13,QWORD PTR [r15+0x98]
    0x21637c2: mov    rdi,rbx
    0x21637c5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21637ca: mov    rdi,r13
    0x21637cd: mov    esi,eax
    0x21637cf: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21637d4: test   al,al
    0x21637d6: je     2163c1d
    0x21637dc: add    rbp,0x8
    0x21637e0: cmp    r14,rbp
    0x21637e3: jne    2163784
    0x21637e5: jmp    2163a06
    0x21637ea: mov    rcx,QWORD PTR [rip+0x19a6847]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x21637f1: cmp    eax,DWORD PTR [rcx]
    0x21637f3: jne    2163956
    0x21637f9: mov    rdi,QWORD PTR [r15+0x98]
    0x2163800: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2163805: mov    rdi,rax
    0x2163808: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x216380d: mov    rdi,rax
    0x2163810: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x2163815: mov    rbp,rax
    0x2163818: mov    rdi,rbp
    0x216381b: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163820: mov    rbx,rax
    0x2163823: mov    rdi,rbp
    0x2163826: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x216382b: mov    rbp,rax
    0x216382e: cmp    rbx,rbp
    0x2163831: je     2163866
    0x2163833: add    r15,0x188
    0x216383a: xor    r14d,r14d
    0x216383d: nop    DWORD PTR [rax]
    0x2163840: mov    rdi,rbx
    0x2163843: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x2163848: mov    rdi,rax
    0x216384b: mov    rsi,r15
    0x216384e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2163853: test   al,al
    0x2163855: jne    2163a06
    0x216385b: add    rbx,0x10
    0x216385f: cmp    rbp,rbx
    0x2163862: jne    2163840
    0x2163864: jmp    2163869
    0x2163866: xor    r14d,r14d
    0x2163869: mov    eax,r14d
    0x216386c: add    rsp,0xfe8
    0x2163873: pop    rbx
    0x2163874: pop    r12
    0x2163876: pop    r13
    0x2163878: pop    r14
    0x216387a: pop    r15
    0x216387c: pop    rbp
    0x216387d: ret
    0x216387e: mov    rdi,rbx
    0x2163881: call   1e75fb0 <GameCore::AI::CityKnowledge::GetNumDefenses() const@plt>
    0x2163886: mov    ebp,eax
    0x2163888: mov    rdi,rbx
    0x216388b: call   1e834b0 <GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const@plt>
    0x2163890: mov    r14b,0x1
    0x2163893: cmp    ebp,eax
    0x2163895: jle    2163869
    0x2163897: cmp    DWORD PTR [r15+0xdc],0x1
    0x216389f: je     2163869
    0x21638a1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21638a6: mov    rdi,rax
    0x21638a9: call   1f52320 <GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_GARRISON() const@plt>
    0x21638ae: mov    r14d,eax
    0x21638b1: lea    rbx,[rsp+0x40]
    0x21638b6: mov    rdi,rbx
    0x21638b9: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21638be: mov    esi,0x1
    0x21638c3: mov    rdi,rbx
    0x21638c6: mov    rdx,r12
    0x21638c9: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x21638ce: mov    rdi,r12
    0x21638d1: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x21638d6: mov    ebx,eax
    0x21638d8: mov    edi,ebx
    0x21638da: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21638df: mov    rdi,rax
    0x21638e2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21638e7: cmp    ebx,0xffffffff
    0x21638ea: je     2163a0e
    0x21638f0: mov    edi,ebx
    0x21638f2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21638f7: mov    rbx,rax
    0x21638fa: mov    rdi,rbx
    0x21638fd: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x2163902: test   al,al
    0x2163904: je     2163a17
    0x216390a: mov    rdi,r12
    0x216390d: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x2163912: test   al,al
    0x2163914: je     2163a0e
    0x216391a: mov    rdi,r12
    0x216391d: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x2163922: mov    rbp,rax
    0x2163925: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x216392a: mov    rbx,rax
    0x216392d: mov    rdi,rbp
    0x2163930: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2163935: mov    rdi,rbx
    0x2163938: mov    rsi,rax
    0x216393b: call   1fa18b0 <GameCore::FreeCities::Manager::GetFreeCityAt(GameCore::PlotCoord const&) const@plt>
    0x2163940: test   rax,rax
    0x2163943: je     2163a0e
    0x2163949: mov    rdi,rax
    0x216394c: call   1fb8ce8 <GameCore::FreeCities::Instance::GetUrbanDefenses() const@plt>
    0x2163951: jmp    2163a27
    0x2163956: mov    rcx,QWORD PTR [rip+0x19bc6eb]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x216395d: mov    r14b,0x1
    0x2163960: cmp    eax,DWORD PTR [rcx]
    0x2163962: je     2163869
    0x2163968: mov    rcx,QWORD PTR [rip+0x19a3db9]        # 3b07728 <GameCore::AI::TARGET_DISASTER_CAPABLE-0xf91bc>
    0x216396f: cmp    eax,DWORD PTR [rcx]
    0x2163971: sete   al
    0x2163974: jmp    216386c
    0x2163979: mov    rdi,QWORD PTR [r15+0x98]
    0x2163980: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2163985: mov    esi,DWORD PTR [r15+0x180]
    0x216398c: mov    rdi,rax
    0x216398f: call   1f5daf0 <GameCore::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes) const@plt>
    0x2163994: test   al,al
    0x2163996: je     21639e9
    0x2163998: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x216399d: mov    rbp,rax
    0x21639a0: mov    rdi,QWORD PTR [r15+0x98]
    0x21639a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21639ac: mov    edx,DWORD PTR [r15+0x180]
    0x21639b3: mov    rdi,rbp
    0x21639b6: mov    esi,eax
    0x21639b8: call   1ed95a0 <GameCore::Game::DiplomaticRelations::GetJointWarTarget(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x21639bd: lea    r8,[rsp+0x40]
    0x21639c2: mov    ecx,0x6
    0x21639c7: mov    r9d,0xa
    0x21639cd: mov    rdi,r14
    0x21639d0: mov    esi,eax
    0x21639d2: mov    rdx,r13
    0x21639d5: push   0x0
    0x21639d7: push   0x2
    0x21639d9: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21639de: add    rsp,0x10
    0x21639e2: mov    r14b,0x1
    0x21639e5: test   eax,eax
    0x21639e7: jg     21639ec
    0x21639e9: xor    r14d,r14d
    0x21639ec: lea    rdi,[rsp+0x40]
    0x21639f1: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21639f6: jmp    2163869
    0x21639fb: mov    rdi,r14
    0x21639fe: mov    rsi,rbx
    0x2163a01: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2163a06: mov    r14b,0x1
    0x2163a09: jmp    2163869
    0x2163a0e: mov    DWORD PTR [rsp],0x0
    0x2163a15: jmp    2163a2f
    0x2163a17: mov    rdi,rbx
    0x2163a1a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2163a1f: mov    rdi,rax
    0x2163a22: call   1e1c480 <GameCore::Player::Cities::GetCityUrbanDefenses() const@plt>
    0x2163a27: test   eax,eax
    0x2163a29: setg   al
    0x2163a2c: mov    DWORD PTR [rsp],eax
    0x2163a2f: lea    rbp,[r15+0x158]
    0x2163a36: mov    rdi,rbp
    0x2163a39: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163a3e: mov    rbx,rax
    0x2163a41: mov    rdi,rbp
    0x2163a44: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2163a49: mov    DWORD PTR [rsp+0x4],0x0
    0x2163a51: mov    QWORD PTR [rsp+0x18],rax
    0x2163a56: cmp    rbx,rax
    0x2163a59: je     2163c03
    0x2163a5f: mov    eax,r14d
    0x2163a62: sar    eax,1
    0x2163a64: mov    DWORD PTR [rsp+0x14],eax
    0x2163a68: lea    eax,[r14+r14*1]
    0x2163a6c: mov    DWORD PTR [rsp+0x10],eax
    0x2163a70: mov    DWORD PTR [rsp+0xc],0x0
    0x2163a78: mov    DWORD PTR [rsp+0x8],0x0
    0x2163a80: mov    QWORD PTR [rsp+0x20],r14
    0x2163a85: mov    rdi,rbx
    0x2163a88: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x2163a8d: mov    rbp,rax
    0x2163a90: mov    rdi,rbx
    0x2163a93: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x2163a98: mov    r12,rax
    0x2163a9b: mov    QWORD PTR [rsp+0x28],rbx
    0x2163aa0: cmp    rbp,r12
    0x2163aa3: lea    rbx,[rsp+0x40]
    0x2163aa8: je     2163bec
    0x2163aae: mov    rdi,QWORD PTR [r15+0x98]
    0x2163ab5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2163aba: mov    esi,DWORD PTR [rbp+0x0]
    0x2163abd: mov    rdi,rax
    0x2163ac0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2163ac5: mov    r13,rax
    0x2163ac8: test   r13,r13
    0x2163acb: je     2163bdf
    0x2163ad1: mov    rdi,r13
    0x2163ad4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2163ad9: test   al,al
    0x2163adb: jne    2163bdf
    0x2163ae1: cmp    BYTE PTR [rsp],0x0
    0x2163ae5: jne    2163b3a
    0x2163ae7: mov    rdi,r13
    0x2163aea: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2163aef: mov    rdi,rax
    0x2163af2: call   1e0a7b0 <GameCore::Unit::CombatModifiers::IsBypassWalls() const@plt>
    0x2163af7: mov    r14b,0x1
    0x2163afa: test   al,al
    0x2163afc: jne    2163c06
    0x2163b02: mov    rdi,r13
    0x2163b05: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2163b0a: mov    rdi,rax
    0x2163b0d: call   1f3ed80 <GameCore::Unit::CombatModifiers::IsEnableWallAttack() const@plt>
    0x2163b12: test   al,al
    0x2163b14: jne    2163c06
    0x2163b1a: mov    rdi,r13
    0x2163b1d: call   1e3e4a0 <GameCore::Unit::Instance::HasAnyBypassWallsPromotionClass() const@plt>
    0x2163b22: test   al,al
    0x2163b24: jne    2163c06
    0x2163b2a: mov    rdi,r13
    0x2163b2d: call   1e2cf10 <GameCore::Unit::Instance::HasAnyEnableWallAttackPromotionClass() const@plt>
    0x2163b32: test   al,al
    0x2163b34: jne    2163c06
    0x2163b3a: xor    esi,esi
    0x2163b3c: mov    rdi,rbx
    0x2163b3f: mov    rdx,r13
    0x2163b42: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2163b47: mov    rdi,rbx
    0x2163b4a: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x2163b4f: mov    esi,0x40
    0x2163b54: mov    rdi,rbx
    0x2163b57: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x2163b5c: mov    esi,0x1
    0x2163b61: mov    edx,0x1
    0x2163b66: mov    rdi,rbx
    0x2163b69: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2163b6e: mov    esi,0x1
    0x2163b73: mov    rdi,rbx
    0x2163b76: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2163b7b: mov    rdi,rbx
    0x2163b7e: mov    ebx,eax
    0x2163b80: mov    r13,QWORD PTR [rsp+0x20]
    0x2163b85: mov    esi,0x1
    0x2163b8a: call   1e0cec0 <GameCore::Combat::Results::GetDefenseDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2163b8f: mov    r14b,0x1
    0x2163b92: cmp    ebx,r13d
    0x2163b95: jge    2163c06
    0x2163b97: cmp    eax,r13d
    0x2163b9a: jge    2163c06
    0x2163b9c: mov    esi,DWORD PTR [rsp+0x8]
    0x2163ba0: add    esi,ebx
    0x2163ba2: mov    edx,DWORD PTR [rsp+0xc]
    0x2163ba6: add    edx,eax
    0x2163ba8: mov    ecx,DWORD PTR [rsp+0x14]
    0x2163bac: cmp    ebx,ecx
    0x2163bae: mov    DWORD PTR [rsp+0xc],edx
    0x2163bb2: mov    DWORD PTR [rsp+0x8],esi
    0x2163bb6: jge    2163bce
    0x2163bb8: cmp    eax,ecx
    0x2163bba: jge    2163bce
    0x2163bbc: cmp    esi,r13d
    0x2163bbf: lea    rbx,[rsp+0x40]
    0x2163bc4: jg     2163c06
    0x2163bc6: cmp    edx,DWORD PTR [rsp+0x10]
    0x2163bca: jle    2163bdf
    0x2163bcc: jmp    2163c06
    0x2163bce: cmp    DWORD PTR [rsp+0x4],0x0
    0x2163bd3: lea    rbx,[rsp+0x40]
    0x2163bd8: jg     2163c06
    0x2163bda: add    DWORD PTR [rsp+0x4],0x1
    0x2163bdf: add    rbp,0x4
    0x2163be3: cmp    r12,rbp
    0x2163be6: jne    2163aae
    0x2163bec: mov    rbx,QWORD PTR [rsp+0x28]
    0x2163bf1: add    rbx,0x118
    0x2163bf8: cmp    rbx,QWORD PTR [rsp+0x18]
    0x2163bfd: jne    2163a85
    0x2163c03: xor    r14d,r14d
    0x2163c06: lea    rdi,[rsp+0x40]
    0x2163c0b: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2163c10: jmp    2163869
    0x2163c15: mov    r14b,0x1
    0x2163c18: jmp    21639ec
    0x2163c1d: xor    r14d,r14d
    0x2163c20: cmp    DWORD PTR [r15+0x1c8],0x2
    0x2163c28: jg     2163869
    0x2163c2e: test   r12b,r12b
    0x2163c31: je     2163a06
    0x2163c37: jmp    2163869
    0x2163c3c: jmp    2163c58
    0x2163c3e: jmp    2163c58
    0x2163c40: jmp    2163c58
    0x2163c42: jmp    2163c58
    0x2163c44: jmp    2163c58
    0x2163c46: jmp    2163c58
    0x2163c48: jmp    2163c58
    0x2163c4a: jmp    2163c67
    0x2163c4c: jmp    2163c67
    0x2163c4e: jmp    2163c67
    0x2163c50: jmp    2163c58
    0x2163c52: jmp    2163c58
    0x2163c54: jmp    2163c58
    0x2163c56: jmp    2163c58
    0x2163c58: mov    rbx,rax
    0x2163c5b: lea    rdi,[rsp+0x40]
    0x2163c60: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2163c65: jmp    2163c74
    0x2163c67: mov    rbx,rax
    0x2163c6a: lea    rdi,[rsp+0x40]
    0x2163c6f: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2163c74: mov    rdi,rbx
    0x2163c77: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto type = m_target.TargetType;
    if (matchesTarget(*this, type, "TARGET_ENEMY_COMBAT_DISTRICT") ||
        matchesTarget(*this, type, "TARGET_ALLY_SUPPORT") ||
        matchesTarget(*this, type, "TARGET_SETTLE_LOCATION") ||
        matchesTarget(*this, type, "TARGET_BARBARIAN_CAMP"))
        xp2::unimplemented(0x2163470);
    return matchesTarget(*this, type, "TARGET_SCRIPT_SUPPLIED") ||
           matchesTarget(*this, type, "TARGET_DISASTER_CAPABLE");
}

// XP2 pending 0x2163c80
void Operation::ClearBackupTarget() {
    /* XP2 assembly
    0x2163c80: push   rbx
    0x2163c81: sub    rsp,0x10
    0x2163c85: mov    rbx,rdi
    0x2163c88: add    rbx,0x1d0
    0x2163c8f: mov    rdi,rbx
    0x2163c92: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163c97: mov    DWORD PTR [rax],0xffffffff
    0x2163c9d: lea    rdi,[rsp+0x8]
    0x2163ca2: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2163ca7: mov    rdi,rbx
    0x2163caa: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163caf: mov    rcx,QWORD PTR [rsp+0x8]
    0x2163cb4: mov    QWORD PTR [rax+0x8],rcx
    0x2163cb8: lea    rdi,[rsp+0x8]
    0x2163cbd: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2163cc2: mov    rdi,rbx
    0x2163cc5: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163cca: mov    rcx,QWORD PTR [rsp+0x8]
    0x2163ccf: mov    QWORD PTR [rax+0x10],rcx
    0x2163cd3: mov    rdi,rbx
    0x2163cd6: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163cdb: mov    DWORD PTR [rax+0x4],0xffffffff
    0x2163ce2: add    rsp,0x10
    0x2163ce6: pop    rbx
    0x2163ce7: ret
    */
    xp2::unimplemented(0x2163c80);
}

// XP2 pending 0x2163cf0
void Operation::LogStatus() const {
    /* XP2 assembly
    0x2163cf0: push   rbp
    0x2163cf1: push   r15
    0x2163cf3: push   r14
    0x2163cf5: push   r13
    0x2163cf7: push   r12
    0x2163cf9: push   rbx
    0x2163cfa: push   rax
    0x2163cfb: mov    r12,rdi
    0x2163cfe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2163d03: mov    rdi,rax
    0x2163d06: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2163d0b: mov    r14d,eax
    0x2163d0e: mov    rdi,QWORD PTR [r12+0x98]
    0x2163d16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2163d1b: mov    r15d,eax
    0x2163d1e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2163d23: mov    rcx,QWORD PTR [rax]
    0x2163d26: mov    esi,0x52137a3f
    0x2163d2b: mov    rdi,rax
    0x2163d2e: call   QWORD PTR [rcx+0x48]
    0x2163d31: test   rax,rax
    0x2163d34: je     2163d9d
    0x2163d36: mov    rcx,QWORD PTR [rax]
    0x2163d39: mov    rdi,rax
    0x2163d3c: call   QWORD PTR [rcx+0x38]
    0x2163d3f: test   al,al
    0x2163d41: je     2163d9d
    0x2163d43: lea    r13,[r12+0x158]
    0x2163d4b: mov    rdi,r13
    0x2163d4e: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163d53: test   eax,eax
    0x2163d55: je     2163d9d
    0x2163d57: add    r12,0xb0
    0x2163d5e: xor    ebx,ebx
    0x2163d60: mov    rdi,r13
    0x2163d63: mov    rsi,rbx
    0x2163d66: call   1f2ed20 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2163d6b: mov    rbp,rax
    0x2163d6e: mov    rdi,r12
    0x2163d71: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2163d76: mov    rdi,rbp
    0x2163d79: mov    esi,r14d
    0x2163d7c: mov    edx,r15d
    0x2163d7f: mov    rcx,rax
    0x2163d82: mov    r8d,ebx
    0x2163d85: call   1f78600 <GameCore::AI::Operation::OperationTeam::LogStatus(int, GameCore::PlayerTypes, char const*, unsigned int) const@plt>
    0x2163d8a: add    rbx,0x1
    0x2163d8e: mov    rdi,r13
    0x2163d91: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163d96: mov    eax,eax
    0x2163d98: cmp    rbx,rax
    0x2163d9b: jb     2163d60
    0x2163d9d: add    rsp,0x8
    0x2163da1: pop    rbx
    0x2163da2: pop    r12
    0x2163da4: pop    r13
    0x2163da6: pop    r14
    0x2163da8: pop    r15
    0x2163daa: pop    rbp
    0x2163dab: ret
    */
    xp2::unimplemented(0x2163cf0);
}

// XP2 pending 0x2163db0
bool Operation::ChooseForRecruiting(std::vector<GameCore::Unit::Instance *> & possibleUnits, bool ongoingRecruitment, int range) {
    /* XP2 assembly
    0x2163db0: push   rbp
    0x2163db1: push   r15
    0x2163db3: push   r14
    0x2163db5: push   r13
    0x2163db7: push   r12
    0x2163db9: push   rbx
    0x2163dba: sub    rsp,0x78
    0x2163dbe: mov    r12d,ecx
    0x2163dc1: mov    r13d,edx
    0x2163dc4: mov    rbp,rsi
    0x2163dc7: mov    r14,rdi
    0x2163dca: cmp    DWORD PTR [r14+0x180],0xffffffff
    0x2163dd2: je     2163dea
    0x2163dd4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2163dd9: mov    esi,DWORD PTR [r14+0x180]
    0x2163de0: mov    rdi,rax
    0x2163de3: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2163de8: jmp    2163dec
    0x2163dea: xor    eax,eax
    0x2163dec: mov    QWORD PTR [rsp+0x20],rax
    0x2163df1: lea    rdi,[rsp+0x60]
    0x2163df6: mov    rsi,rbp
    0x2163df9: call   1f14910 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2163dfe: lea    rdi,[rsp+0x48]
    0x2163e03: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2163e08: mov    rdi,rbp
    0x2163e0b: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163e10: mov    esi,eax
    0x2163e12: lea    rdi,[rsp+0x48]
    0x2163e17: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2163e1c: mov    rdi,rbp
    0x2163e1f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163e24: mov    rbx,rax
    0x2163e27: mov    rdi,rbp
    0x2163e2a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163e2f: mov    rdi,rbx
    0x2163e32: mov    rsi,rax
    0x2163e35: call   2164040 <void ASL::StdLib::Sort::sort<GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_15>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_15)>
    0x2163e3a: lea    rdi,[r14+0x148]
    0x2163e41: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163e46: mov    rbx,rax
    0x2163e49: mov    QWORD PTR [rsp+0x10],rbp
    0x2163e4e: mov    rdi,rbx
    0x2163e51: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163e56: mov    r15,rax
    0x2163e59: mov    rdi,rbx
    0x2163e5c: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163e61: mov    QWORD PTR [rsp+0x38],rax
    0x2163e66: cmp    r15,rax
    0x2163e69: je     2163fc5
    0x2163e6f: lea    rax,[r14+0xb0]
    0x2163e76: mov    QWORD PTR [rsp+0x40],rax
    0x2163e7b: lea    rax,[rsp+0x8]
    0x2163e80: movzx  ecx,r13b
    0x2163e84: mov    DWORD PTR [rsp+0x1c],ecx
    0x2163e88: lea    rbp,[rsp+0x60]
    0x2163e8d: mov    DWORD PTR [rsp+0x18],r12d
    0x2163e92: mov    QWORD PTR [rsp+0x28],r14
    0x2163e97: mov    esi,DWORD PTR [r14+0x240]
    0x2163e9e: mov    rdi,rax
    0x2163ea1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2163ea6: mov    rax,QWORD PTR [rsp+0x40]
    0x2163eab: mov    QWORD PTR [rsp],rax
    0x2163eaf: mov    rdi,r15
    0x2163eb2: mov    rsi,rbp
    0x2163eb5: lea    rdx,[rsp+0x8]
    0x2163eba: mov    rcx,QWORD PTR [rsp+0x20]
    0x2163ebf: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2163ec4: mov    r9d,r12d
    0x2163ec7: call   1e40760 <GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2163ecc: mov    rdi,rbp
    0x2163ecf: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163ed4: mov    rbx,rax
    0x2163ed7: mov    rdi,rbp
    0x2163eda: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163edf: mov    rdi,rbx
    0x2163ee2: mov    rsi,rax
    0x2163ee5: call   2164050 <void ASL::StdLib::Sort::sort<GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_16>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_16)>
    0x2163eea: mov    rdi,rbp
    0x2163eed: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163ef2: mov    r13,rax
    0x2163ef5: mov    rdi,rbp
    0x2163ef8: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163efd: mov    r12,rax
    0x2163f00: cmp    r13,r12
    0x2163f03: lea    rbx,[rsp+0x48]
    0x2163f08: je     2163f24
    0x2163f0a: nop    WORD PTR [rax+rax*1+0x0]
    0x2163f10: mov    rdi,rbx
    0x2163f13: mov    rsi,r13
    0x2163f16: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2163f1b: add    r13,0x8
    0x2163f1f: cmp    r12,r13
    0x2163f22: jne    2163f10
    0x2163f24: mov    r13,rbp
    0x2163f27: mov    r14,QWORD PTR [rsp+0x10]
    0x2163f2c: mov    rdi,r14
    0x2163f2f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163f34: mov    QWORD PTR [rsp+0x30],rax
    0x2163f39: mov    rdi,r14
    0x2163f3c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163f41: mov    rbp,rax
    0x2163f44: mov    rdi,r13
    0x2163f47: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163f4c: mov    rbx,rax
    0x2163f4f: mov    rdi,r13
    0x2163f52: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163f57: mov    r12,rax
    0x2163f5a: mov    rdi,r14
    0x2163f5d: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163f62: mov    rdi,QWORD PTR [rsp+0x30]
    0x2163f67: mov    rsi,rbp
    0x2163f6a: mov    rdx,rbx
    0x2163f6d: mov    rcx,r12
    0x2163f70: mov    r8,rax
    0x2163f73: call   2165720 <GameCore::Unit::Instance** std::__1::__set_difference<GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_17&, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_17&)>
    0x2163f78: mov    rbx,rax
    0x2163f7b: mov    r12d,DWORD PTR [rsp+0x18]
    0x2163f80: mov    r14,QWORD PTR [rsp+0x28]
    0x2163f85: mov    rbp,QWORD PTR [rsp+0x10]
    0x2163f8a: mov    rdi,rbp
    0x2163f8d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163f92: mov    rdi,rbp
    0x2163f95: mov    rsi,rbx
    0x2163f98: mov    rdx,rax
    0x2163f9b: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x2163fa0: mov    rdi,r13
    0x2163fa3: mov    rsi,rbp
    0x2163fa6: mov    rbp,r13
    0x2163fa9: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2163fae: add    r15,0x118
    0x2163fb5: cmp    r15,QWORD PTR [rsp+0x38]
    0x2163fba: lea    rax,[rsp+0x8]
    0x2163fbf: jne    2163e97
    0x2163fc5: lea    rsi,[rsp+0x48]
    0x2163fca: mov    rbx,QWORD PTR [rsp+0x10]
    0x2163fcf: mov    rdi,rbx
    0x2163fd2: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2163fd7: mov    rdi,rbx
    0x2163fda: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163fdf: test   eax,eax
    0x2163fe1: setne  bl
    0x2163fe4: lea    rdi,[rsp+0x48]
    0x2163fe9: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2163fee: lea    rdi,[rsp+0x60]
    0x2163ff3: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2163ff8: mov    eax,ebx
    0x2163ffa: add    rsp,0x78
    0x2163ffe: pop    rbx
    0x2163fff: pop    r12
    0x2164001: pop    r13
    0x2164003: pop    r14
    0x2164005: pop    r15
    0x2164007: pop    rbp
    0x2164008: ret
    0x2164009: jmp    2164016
    0x216400b: jmp    2164016
    0x216400d: mov    rbx,rax
    0x2164010: jmp    2164023
    0x2164012: jmp    2164016
    0x2164014: jmp    2164016
    0x2164016: mov    rbx,rax
    0x2164019: lea    rdi,[rsp+0x48]
    0x216401e: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2164023: lea    rdi,[rsp+0x60]
    0x2164028: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216402d: mov    rdi,rbx
    0x2164030: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2163db0);
}

// Linux XP2 RVA 0x2164060
bool Operation::AssignToTeam(GameCore::Unit::Instance * unit, unsigned int teamNumber) {
    if (m_treeControlId == UINT32_MAX || teamNumber >= m_teams.size()) return false;
    if (teamNumber == 0) {
        for (const auto& team : m_teams)
            if (team.HasUnit(unit)) return true;
    }

    unit->controller = m_treeControlId;
    if (m_player && m_player->ai_control) {
        auto* view = m_player->GetAiControlManager().findUnit(unit->GetID());
        if (view && view->record == unit) view->controller = m_treeControlId;
    }
    m_syncArchive.variables[2].dirty = true;
    m_teams[teamNumber].AssignToTeam(unit);
    return true;
}

// XP2 pending 0x2164160
void Operation::RemoveUnit(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x2164160: push   r15
    0x2164162: push   r14
    0x2164164: push   r12
    0x2164166: push   rbx
    0x2164167: sub    rsp,0x118
    0x216416e: mov    r14,rsi
    0x2164171: mov    rbx,rdi
    0x2164174: mov    esi,0xffffffff
    0x2164179: mov    rdi,r14
    0x216417c: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x2164181: add    rbx,0x148
    0x2164188: mov    rdi,rbx
    0x216418b: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2164190: mov    r15,rax
    0x2164193: mov    rdi,r15
    0x2164196: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216419b: mov    rbx,rax
    0x216419e: mov    rdi,r15
    0x21641a1: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21641a6: mov    r15,rax
    0x21641a9: cmp    rbx,r15
    0x21641ac: je     21641f1
    0x21641ae: mov    r12,rsp
    0x21641b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21641c0: mov    rdi,r12
    0x21641c3: mov    rsi,rbx
    0x21641c6: call   1e90b10 <GameCore::AI::Operation::OperationTeam::OperationTeam(GameCore::AI::Operation::OperationTeam const&)@plt>
    0x21641cb: mov    rdi,r14
    0x21641ce: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21641d3: mov    rdi,r12
    0x21641d6: mov    esi,eax
    0x21641d8: call   1fa21f0 <GameCore::AI::Operation::OperationTeam::RemoveUnit(unsigned int)@plt>
    0x21641dd: mov    rdi,r12
    0x21641e0: call   1fb1d40 <GameCore::AI::Operation::OperationTeam::~OperationTeam()@plt>
    0x21641e5: add    rbx,0x118
    0x21641ec: cmp    r15,rbx
    0x21641ef: jne    21641c0
    0x21641f1: add    rsp,0x118
    0x21641f8: pop    rbx
    0x21641f9: pop    r12
    0x21641fb: pop    r14
    0x21641fd: pop    r15
    0x21641ff: ret
    0x2164200: mov    rbx,rax
    0x2164203: mov    rdi,rsp
    0x2164206: call   1fb1d40 <GameCore::AI::Operation::OperationTeam::~OperationTeam()@plt>
    0x216420b: mov    rdi,rbx
    0x216420e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2164160);
}

// Linux XP2 RVA 0x2167480
void Operation::SetControlId(unsigned id) {
    m_syncArchive.variables[1].dirty = true;
    m_controlId = id;
    InitArchive();
}

// XP2 pending 0x26d7620
xp2::Type<"GameCore::AI::Operation::Operation::iterator"> Operation::begin() {
    /* XP2 assembly
    0x26d7620: push   rax
    0x26d7621: add    rdi,0x148
    0x26d7628: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x26d762d: mov    rdi,rax
    0x26d7630: pop    rax
    0x26d7631: jmp    1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x26d7620);
}

// XP2 pending 0x26d7640
xp2::Type<"GameCore::AI::Operation::Operation::iterator"> Operation::end() {
    /* XP2 assembly
    0x26d7640: push   rax
    0x26d7641: add    rdi,0x148
    0x26d7648: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x26d764d: mov    rdi,rax
    0x26d7650: pop    rax
    0x26d7651: jmp    1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x26d7640);
}

// XP2 pending 0x26e6170
void Operation::ForceTargetSwitch() {
    /* XP2 assembly
    0x26e6170: push   rax
    0x26e6171: mov    BYTE PTR [rsp+0x7],0x1
    0x26e6176: add    rdi,0x200
    0x26e617d: lea    rsi,[rsp+0x7]
    0x26e6182: call   1f1ff10 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::operator=(bool&&)@plt>
    0x26e6187: pop    rax
    0x26e6188: ret
    */
    xp2::unimplemented(0x26e6170);
}

// XP2 pending 0x2702c30
bool Operation::IsEmergencyOperation() const {
    /* XP2 assembly
    0x2702c30: mov    al,BYTE PTR [rdi+0x2a0]
    0x2702c36: ret
    */
    xp2::unimplemented(0x2702c30);
}

// XP2 pending 0x2702c80
bool Operation::HasBackupTarget() const {
    /* XP2 assembly
    0x2702c80: push   rbx
    0x2702c81: mov    rbx,rdi
    0x2702c84: lea    rdi,[rbx+0x1e8]
    0x2702c8b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2702c90: test   al,al
    0x2702c92: je     2702ca5
    0x2702c94: mov    eax,DWORD PTR [rbx+0x1e4]
    0x2702c9a: cmp    eax,DWORD PTR [rbx+0x184]
    0x2702ca0: sete   al
    0x2702ca3: jmp    2702ca7
    0x2702ca5: xor    eax,eax
    0x2702ca7: pop    rbx
    0x2702ca8: ret
    */
    xp2::unimplemented(0x2702c80);
}

// Linux XP2 RVA 0x2702cf0
int Operation::GetTargetStrength() const {
    return m_targetStrength;
}

// Linux XP2 RVA 0x2702ea0
const GameCore::Player::Instance * Operation::GetOwner() const {
    return m_player;
}

// XP2 pending 0x2702eb0
void Operation::SetWarReady(bool ready) {
    /* XP2 assembly
    0x2702eb0: push   rax
    0x2702eb1: mov    BYTE PTR [rsp+0x7],sil
    0x2702eb6: add    rdi,0x278
    0x2702ebd: lea    rsi,[rsp+0x7]
    0x2702ec2: call   1f29360 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::Operation::Operation> >(FAutoVariable<bool, GameCore::AI::Operation::Operation>&, bool const&)@plt>
    0x2702ec7: pop    rax
    0x2702ec8: ret
    */
    xp2::unimplemented(0x2702eb0);
}

} // namespace GameCore::AI::Operation
