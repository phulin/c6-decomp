#include "xp2/GameCore/Unit/Operations/Operation.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x213cac0
Operation::~Operation() {
    /* XP2 assembly
    0x213cac0: add    rdi,0x8
    0x213cac4: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x213cac0);
}

// XP2 pending 0x213d4a0
Operation::Operation(GameCore::UnitOperationTypes eOperation) {
    /* XP2 assembly
    0x213d4a0: mov    DWORD PTR [rdi],esi
    0x213d4a2: mov    DWORD PTR [rdi+0x4],0xffffffff
    0x213d4a9: xorps  xmm0,xmm0
    0x213d4ac: movups XMMWORD PTR [rdi+0x8],xmm0
    0x213d4b0: mov    DWORD PTR [rdi+0x18],0x0
    0x213d4b7: ret
    */
    xp2::unimplemented(0x213d4a0);
}

// XP2 pending 0x213d650
GameCore::Unit::Operations::Operation & Operation::operator=(const GameCore::Unit::Operations::Operation &) {
    /* XP2 assembly
    0x213d650: push   r14
    0x213d652: push   rbx
    0x213d653: sub    rsp,0x18
    0x213d657: mov    r14,rsi
    0x213d65a: mov    rbx,rdi
    0x213d65d: mov    rax,QWORD PTR [r14]
    0x213d660: mov    QWORD PTR [rbx],rax
    0x213d663: mov    rax,QWORD PTR [r14+0x8]
    0x213d667: mov    QWORD PTR [rsp+0x8],rax
    0x213d66c: mov    rcx,QWORD PTR [r14+0x10]
    0x213d670: mov    QWORD PTR [rsp+0x10],rcx
    0x213d675: test   rcx,rcx
    0x213d678: je     213d683
    0x213d67a: lock add QWORD PTR [rcx+0x8],0x1
    0x213d683: mov    rcx,QWORD PTR [rbx+0x8]
    0x213d687: mov    QWORD PTR [rsp+0x8],rcx
    0x213d68c: mov    QWORD PTR [rbx+0x8],rax
    0x213d690: mov    rax,QWORD PTR [rsp+0x10]
    0x213d695: mov    rcx,QWORD PTR [rbx+0x10]
    0x213d699: mov    QWORD PTR [rsp+0x10],rcx
    0x213d69e: mov    QWORD PTR [rbx+0x10],rax
    0x213d6a2: lea    rdi,[rsp+0x8]
    0x213d6a7: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x213d6ac: mov    eax,DWORD PTR [r14+0x18]
    0x213d6b0: mov    DWORD PTR [rbx+0x18],eax
    0x213d6b3: mov    rax,rbx
    0x213d6b6: add    rsp,0x18
    0x213d6ba: pop    rbx
    0x213d6bb: pop    r14
    0x213d6bd: ret
    */
    xp2::unimplemented(0x213d650);
}

// XP2 pending 0x213d6c0
Operation::Operation() {
    /* XP2 assembly
    0x213d6c0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x213d6c7: xorps  xmm0,xmm0
    0x213d6ca: movups XMMWORD PTR [rdi+0x8],xmm0
    0x213d6ce: mov    DWORD PTR [rdi+0x18],0x0
    0x213d6d5: ret
    */
    xp2::unimplemented(0x213d6c0);
}

// XP2 pending 0x2140380
Operation::Operation(GameCore::Unit::Operations::Operation &&) {
    /* XP2 assembly
    0x2140380: mov    rax,QWORD PTR [rsi]
    0x2140383: mov    QWORD PTR [rdi],rax
    0x2140386: mov    rax,QWORD PTR [rsi+0x8]
    0x214038a: mov    QWORD PTR [rdi+0x8],rax
    0x214038e: mov    rax,QWORD PTR [rsi+0x10]
    0x2140392: mov    QWORD PTR [rdi+0x10],rax
    0x2140396: xorps  xmm0,xmm0
    0x2140399: movups XMMWORD PTR [rsi+0x8],xmm0
    0x214039d: mov    eax,DWORD PTR [rsi+0x18]
    0x21403a0: mov    DWORD PTR [rdi+0x18],eax
    0x21403a3: ret
    */
    xp2::unimplemented(0x2140380);
}

// XP2 pending 0x2140420
Operation::Operation(const GameCore::Unit::Operations::Operation &) {
    /* XP2 assembly
    0x2140420: mov    rax,QWORD PTR [rsi]
    0x2140423: mov    QWORD PTR [rdi],rax
    0x2140426: mov    rax,QWORD PTR [rsi+0x8]
    0x214042a: mov    QWORD PTR [rdi+0x8],rax
    0x214042e: mov    rax,QWORD PTR [rsi+0x10]
    0x2140432: mov    QWORD PTR [rdi+0x10],rax
    0x2140436: test   rax,rax
    0x2140439: je     2140444
    0x214043b: lock add QWORD PTR [rax+0x8],0x1
    0x2140444: mov    eax,DWORD PTR [rsi+0x18]
    0x2140447: mov    DWORD PTR [rdi+0x18],eax
    0x214044a: ret
    */
    xp2::unimplemented(0x2140420);
}

// XP2 pending 0x21a3f30
GameCore::Unit::Operations::Operation & Operation::operator=(GameCore::Unit::Operations::Operation &&) {
    /* XP2 assembly
    0x21a3f30: push   r14
    0x21a3f32: push   rbx
    0x21a3f33: sub    rsp,0x18
    0x21a3f37: mov    r14,rsi
    0x21a3f3a: mov    rbx,rdi
    0x21a3f3d: mov    rax,QWORD PTR [r14]
    0x21a3f40: mov    QWORD PTR [rbx],rax
    0x21a3f43: mov    rax,QWORD PTR [r14+0x8]
    0x21a3f47: mov    rcx,QWORD PTR [r14+0x10]
    0x21a3f4b: xorps  xmm0,xmm0
    0x21a3f4e: movups XMMWORD PTR [r14+0x8],xmm0
    0x21a3f53: mov    rdx,QWORD PTR [rbx+0x8]
    0x21a3f57: mov    QWORD PTR [rsp+0x8],rdx
    0x21a3f5c: mov    QWORD PTR [rbx+0x8],rax
    0x21a3f60: mov    rax,QWORD PTR [rbx+0x10]
    0x21a3f64: mov    QWORD PTR [rsp+0x10],rax
    0x21a3f69: mov    QWORD PTR [rbx+0x10],rcx
    0x21a3f6d: lea    rdi,[rsp+0x8]
    0x21a3f72: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x21a3f77: mov    eax,DWORD PTR [r14+0x18]
    0x21a3f7b: mov    DWORD PTR [rbx+0x18],eax
    0x21a3f7e: mov    rax,rbx
    0x21a3f81: add    rsp,0x18
    0x21a3f85: pop    rbx
    0x21a3f86: pop    r14
    0x21a3f88: ret
    */
    xp2::unimplemented(0x21a3f30);
}

// XP2 pending 0x2da6890
xp2::Type<"AutoVariableString"> Operation::toString() const {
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

} // namespace xp2::GameCore::Unit::Operations
