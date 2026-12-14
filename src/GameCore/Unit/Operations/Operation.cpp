#include "GameCore/Unit/Operations/Operation.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213cac0
Operation::~Operation() = default;

// Linux XP2 RVA 0x213d4a0
Operation::Operation(GameCore::UnitOperationTypes eOperation) : eOperation(eOperation) {}

// Linux XP2 RVA 0x213d650
GameCore::Unit::Operations::Operation & Operation::operator=(const GameCore::Unit::Operations::Operation &) = default;

// Linux XP2 RVA 0x213d6c0
Operation::Operation() = default;

// Linux XP2 RVA 0x2140380
Operation::Operation(GameCore::Unit::Operations::Operation &&) = default;

// Linux XP2 RVA 0x2140420
Operation::Operation(const GameCore::Unit::Operations::Operation &) = default;

// Linux XP2 RVA 0x21a3f30
GameCore::Unit::Operations::Operation & Operation::operator=(GameCore::Unit::Operations::Operation &&) = default;

// XP2 pending 0x2da6890
AutoVariableString Operation::toString() const {
    /* XP2 assembly
    0x2da6890: push   r15
    0x2da6892: push   r14
    0x2da6894: push   r13
    0x2da6896: push   r12
    0x2da6898: push   rbx
    0x2da6899: sub    rsp,0x20
    0x2da689d: mov    r12,rsi
    0x2da68a0: mov    r14,rdi
    0x2da68a3: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2da68a8: mov    rcx,QWORD PTR [rax]
    0x2da68ab: mov    esi,DWORD PTR [r12]
    0x2da68af: mov    rdi,rax
    0x2da68b2: call   QWORD PTR [rcx+0x88]
    0x2da68b8: mov    rbx,rax
    0x2da68bb: lea    r15,[rip+0x1682bf]        # 2f0eb81 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x291>
    0x2da68c2: test   rbx,rbx
    0x2da68c5: je     2da68f2
    0x2da68c7: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2da68cc: mov    r13,rax
    0x2da68cf: mov    rax,QWORD PTR [rbx]
    0x2da68d2: mov    rdi,rbx
    0x2da68d5: call   QWORD PTR [rax+0x10]
    0x2da68d8: mov    rdi,r13
    0x2da68db: mov    esi,eax
    0x2da68dd: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2da68e2: test   rax,rax
    0x2da68e5: je     2da68f2
    0x2da68e7: mov    rdi,rax
    0x2da68ea: call   1ef7370 <GameCore::Definition::UnitOperation::GetTypeName() const@plt>
    0x2da68ef: mov    r15,rax
    0x2da68f2: mov    rdi,r14
    0x2da68f5: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da68fa: mov    esi,0x80
    0x2da68ff: mov    rdi,r14
    0x2da6902: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da6907: mov    ecx,DWORD PTR [r12]
    0x2da690b: mov    r8d,DWORD PTR [r12+0x4]
    0x2da6910: mov    r9d,DWORD PTR [r12+0x18]
    0x2da6915: lea    rsi,[rip+0x1f02b4]        # 2f96bd0 <Serialization::CurrentVersion+0x4>
    0x2da691c: xor    eax,eax
    0x2da691e: mov    rdi,r14
    0x2da6921: mov    rdx,r15
    0x2da6924: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da6929: mov    rsi,QWORD PTR [r12+0x8]
    0x2da692e: test   rsi,rsi
    0x2da6931: je     2da694f
    0x2da6933: mov    rax,QWORD PTR [rsi]
    0x2da6936: mov    rdi,rsp
    0x2da6939: call   QWORD PTR [rax+0x30]
    0x2da693c: mov    rsi,rsp
    0x2da693f: mov    rdi,r14
    0x2da6942: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2da6947: mov    rdi,rsp
    0x2da694a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da694f: mov    rax,r14
    0x2da6952: add    rsp,0x20
    0x2da6956: pop    rbx
    0x2da6957: pop    r12
    0x2da6959: pop    r13
    0x2da695b: pop    r14
    0x2da695d: pop    r15
    0x2da695f: ret
    0x2da6960: mov    rbx,rax
    0x2da6963: mov    rdi,rsp
    0x2da6966: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da696b: jmp    2da6972
    0x2da696d: jmp    2da696f
    0x2da696f: mov    rbx,rax
    0x2da6972: mov    rdi,r14
    0x2da6975: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da697a: mov    rdi,rbx
    0x2da697d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da6890);
}

} // namespace GameCore::Unit::Operations
