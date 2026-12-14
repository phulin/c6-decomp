#include "xp2/GameEffects/Factories/DynamicModifierFactory.hpp"

namespace xp2::GameEffects::Factories {

// XP2 pending 0x23280c0
bool DynamicModifierFactory::ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const {
    /* XP2 assembly
    0x23280c0: push   rbp
    0x23280c1: push   r15
    0x23280c3: push   r14
    0x23280c5: push   r13
    0x23280c7: push   r12
    0x23280c9: push   rbx
    0x23280ca: sub    rsp,0xc8
    0x23280d1: mov    rbx,rsi
    0x23280d4: mov    rbp,rdi
    0x23280d7: cmp    QWORD PTR [rbp+0x18],0x0
    0x23280dc: je     2328202
    0x23280e2: lea    r14,[rsp+0x20]
    0x23280e7: mov    rdi,r14
    0x23280ea: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x23280ef: mov    rdi,QWORD PTR [rbp+0x18]
    0x23280f3: mov    rax,QWORD PTR [rdi]
    0x23280f6: mov    rsi,r14
    0x23280f9: call   QWORD PTR [rax+0x20]
    0x23280fc: mov    rdi,QWORD PTR [rbx]
    0x23280ff: mov    rax,QWORD PTR [rdi]
    0x2328102: call   QWORD PTR [rax+0x58]
    0x2328105: mov    r13,rax
    0x2328108: lea    rdi,[rsp+0x20]
    0x232810d: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2328112: mov    rbx,QWORD PTR [rax]
    0x2328115: mov    r14,QWORD PTR [rax+0x8]
    0x2328119: cmp    rbx,r14
    0x232811c: je     2328206
    0x2328122: mov    rax,r13
    0x2328125: add    rax,0x10
    0x2328129: mov    QWORD PTR [rsp+0x18],rax
    0x232812e: mov    DWORD PTR [rsp+0x4],0x0
    0x2328136: lea    r12,[rsp+0x10]
    0x232813b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2328140: mov    rdi,rbx
    0x2328143: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2328148: test   al,al
    0x232814a: je     23281f0
    0x2328150: mov    rax,r13
    0x2328153: mov    r13,QWORD PTR [rax]
    0x2328156: mov    r15,rax
    0x2328159: mov    rbp,QWORD PTR [rax+0x8]
    0x232815d: mov    QWORD PTR [rsp+0x10],rbx
    0x2328162: cmp    r13,rbp
    0x2328165: je     2328188
    0x2328167: nop    WORD PTR [rax+rax*1+0x0]
    0x2328170: mov    rdi,r12
    0x2328173: mov    rsi,r13
    0x2328176: call   23f9180 <GameEffects::Factories::DynamicModifierFactory::ExtendArguments(std::__1::shared_ptr<GameEffects::IModifierDefinition>&) const::$_2::operator()(GameEffects::ArgumentDefinition const&) const>
    0x232817b: test   al,al
    0x232817d: jne    2328188
    0x232817f: add    r13,0x78
    0x2328183: cmp    rbp,r13
    0x2328186: jne    2328170
    0x2328188: mov    rax,r15
    0x232818b: mov    r15,QWORD PTR [rax+0x8]
    0x232818f: cmp    r13,r15
    0x2328192: mov    r13,rax
    0x2328195: jne    23281f0
    0x2328197: mov    rdi,rbx
    0x232819a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x232819f: mov    QWORD PTR [rsp+0x10],rax
    0x23281a4: mov    rdi,rbx
    0x23281a7: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x23281ac: mov    QWORD PTR [rsp+0x8],rax
    0x23281b1: cmp    r15,QWORD PTR [r13+0x10]
    0x23281b5: jae    23281d3
    0x23281b7: mov    rdi,QWORD PTR [rsp+0x18]
    0x23281bc: mov    rsi,r15
    0x23281bf: mov    rdx,r12
    0x23281c2: lea    rcx,[rsp+0x8]
    0x23281c7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x23281cc: add    QWORD PTR [r13+0x8],0x78
    0x23281d1: jmp    23281e3
    0x23281d3: mov    rdi,r13
    0x23281d6: mov    rsi,r12
    0x23281d9: lea    rdx,[rsp+0x8]
    0x23281de: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x23281e3: mov    al,0x1
    0x23281e5: mov    DWORD PTR [rsp+0x4],eax
    0x23281e9: nop    DWORD PTR [rax+0x0]
    0x23281f0: add    rbx,0xd0
    0x23281f7: cmp    rbx,r14
    0x23281fa: jne    2328140
    0x2328200: jmp    232820e
    0x2328202: xor    eax,eax
    0x2328204: jmp    232821c
    0x2328206: mov    DWORD PTR [rsp+0x4],0x0
    0x232820e: lea    rdi,[rsp+0x20]
    0x2328213: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2328218: mov    eax,DWORD PTR [rsp+0x4]
    0x232821c: and    al,0x1
    0x232821e: add    rsp,0xc8
    0x2328225: pop    rbx
    0x2328226: pop    r12
    0x2328228: pop    r13
    0x232822a: pop    r14
    0x232822c: pop    r15
    0x232822e: pop    rbp
    0x232822f: ret
    0x2328230: jmp    2328234
    0x2328232: jmp    2328234
    0x2328234: mov    rbx,rax
    0x2328237: lea    rdi,[rsp+0x20]
    0x232823c: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2328241: mov    rdi,rbx
    0x2328244: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23280c0);
}

// XP2 pending 0x2430a70
DynamicModifierFactory::~DynamicModifierFactory() {
    /* XP2 assembly
    0x2430a70: push   rbx
    0x2430a71: mov    rbx,rdi
    0x2430a74: call   1f81bd0 <GameEffects::IModifierFactory::~IModifierFactory()@plt>
    0x2430a79: mov    rdi,rbx
    0x2430a7c: pop    rbx
    0x2430a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430a70);
}

} // namespace xp2::GameEffects::Factories
