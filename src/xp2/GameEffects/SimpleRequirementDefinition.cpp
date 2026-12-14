#include "xp2/GameEffects/SimpleRequirementDefinition.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x233b720
bool SimpleRequirementDefinition::Matches(GameEffects::IRequirementDefinition * other) const {
    /* XP2 assembly
    0x233b720: push   rbp
    0x233b721: push   r15
    0x233b723: push   r14
    0x233b725: push   rbx
    0x233b726: push   rax
    0x233b727: mov    rbx,rsi
    0x233b72a: mov    r14,rdi
    0x233b72d: test   rbx,rbx
    0x233b730: je     233b860
    0x233b736: mov    rdi,r14
    0x233b739: call   1f98bd0 <GameEffects::SimpleRequirementDefinition::GetTypeId() const@plt>
    0x233b73e: mov    ebp,eax
    0x233b740: mov    rax,QWORD PTR [rbx]
    0x233b743: mov    rdi,rbx
    0x233b746: call   QWORD PTR [rax+0x18]
    0x233b749: cmp    ebp,eax
    0x233b74b: jne    233b860
    0x233b751: mov    rdi,r14
    0x233b754: call   1f4c9c0 <GameEffects::SimpleRequirementDefinition::GetImpact() const@plt>
    0x233b759: mov    ebp,eax
    0x233b75b: mov    rax,QWORD PTR [rbx]
    0x233b75e: mov    rdi,rbx
    0x233b761: call   QWORD PTR [rax+0x30]
    0x233b764: cmp    ebp,eax
    0x233b766: jne    233b860
    0x233b76c: mov    rdi,r14
    0x233b76f: call   1e0e9d0 <GameEffects::SimpleRequirementDefinition::GetLikeliness() const@plt>
    0x233b774: mov    ebp,eax
    0x233b776: mov    rax,QWORD PTR [rbx]
    0x233b779: mov    rdi,rbx
    0x233b77c: call   QWORD PTR [rax+0x38]
    0x233b77f: cmp    ebp,eax
    0x233b781: jne    233b860
    0x233b787: mov    rdi,r14
    0x233b78a: call   1f42030 <GameEffects::SimpleRequirementDefinition::GetProgressWeight() const@plt>
    0x233b78f: mov    ebp,eax
    0x233b791: mov    rax,QWORD PTR [rbx]
    0x233b794: mov    rdi,rbx
    0x233b797: call   QWORD PTR [rax+0x40]
    0x233b79a: cmp    ebp,eax
    0x233b79c: jne    233b860
    0x233b7a2: mov    rdi,r14
    0x233b7a5: call   1e54170 <GameEffects::SimpleRequirementDefinition::IsInverse() const@plt>
    0x233b7aa: mov    ebp,eax
    0x233b7ac: mov    rax,QWORD PTR [rbx]
    0x233b7af: mov    rdi,rbx
    0x233b7b2: call   QWORD PTR [rax+0x48]
    0x233b7b5: cmp    bpl,al
    0x233b7b8: jne    233b860
    0x233b7be: mov    rdi,r14
    0x233b7c1: call   1eb7b70 <GameEffects::SimpleRequirementDefinition::IsPersistent() const@plt>
    0x233b7c6: mov    ebp,eax
    0x233b7c8: mov    rax,QWORD PTR [rbx]
    0x233b7cb: mov    rdi,rbx
    0x233b7ce: call   QWORD PTR [rax+0x50]
    0x233b7d1: cmp    bpl,al
    0x233b7d4: jne    233b860
    0x233b7da: mov    rdi,r14
    0x233b7dd: call   1ebc8f0 <GameEffects::SimpleRequirementDefinition::IsReverse() const@plt>
    0x233b7e2: mov    ebp,eax
    0x233b7e4: mov    rax,QWORD PTR [rbx]
    0x233b7e7: mov    rdi,rbx
    0x233b7ea: call   QWORD PTR [rax+0x58]
    0x233b7ed: cmp    bpl,al
    0x233b7f0: jne    233b860
    0x233b7f2: mov    rdi,r14
    0x233b7f5: call   1e2a9f0 <GameEffects::SimpleRequirementDefinition::IsTriggered() const@plt>
    0x233b7fa: mov    ebp,eax
    0x233b7fc: mov    rax,QWORD PTR [rbx]
    0x233b7ff: mov    rdi,rbx
    0x233b802: call   QWORD PTR [rax+0x60]
    0x233b805: cmp    bpl,al
    0x233b808: jne    233b860
    0x233b80a: mov    rdi,r14
    0x233b80d: call   1f360f0 <GameEffects::SimpleRequirementDefinition::GetArguments() const@plt>
    0x233b812: mov    r15,rax
    0x233b815: mov    rax,QWORD PTR [rbx]
    0x233b818: mov    rdi,rbx
    0x233b81b: call   QWORD PTR [rax+0x20]
    0x233b81e: mov    rcx,QWORD PTR [r15+0x8]
    0x233b822: sub    rcx,QWORD PTR [r15]
    0x233b825: mov    rdx,QWORD PTR [rax+0x8]
    0x233b829: sub    rdx,QWORD PTR [rax]
    0x233b82c: cmp    rcx,rdx
    0x233b82f: jne    233b860
    0x233b831: mov    r14,QWORD PTR [r15]
    0x233b834: mov    rbp,QWORD PTR [r15+0x8]
    0x233b838: mov    bl,0x1
    0x233b83a: cmp    r14,rbp
    0x233b83d: je     233b862
    0x233b83f: mov    r15,QWORD PTR [rax]
    0x233b842: mov    rdi,r14
    0x233b845: mov    rsi,r15
    0x233b848: call   1e0fe90 <GameEffects::ArgumentDefinition::operator==(GameEffects::ArgumentDefinition const&) const@plt>
    0x233b84d: test   al,al
    0x233b84f: je     233b860
    0x233b851: add    r14,0x78
    0x233b855: add    r15,0x78
    0x233b859: cmp    rbp,r14
    0x233b85c: jne    233b842
    0x233b85e: jmp    233b862
    0x233b860: xor    ebx,ebx
    0x233b862: mov    eax,ebx
    0x233b864: add    rsp,0x8
    0x233b868: pop    rbx
    0x233b869: pop    r14
    0x233b86b: pop    r15
    0x233b86d: pop    rbp
    0x233b86e: ret
    */
    xp2::unimplemented(0x233b720);
}

// XP2 pending 0x2430c80
// XP2 pending 0x2430cb0
SimpleRequirementDefinition::~SimpleRequirementDefinition() {
    /* XP2 assembly
    0x2430c80: push   rbx
    0x2430c81: mov    rbx,rdi
    0x2430c84: mov    rax,QWORD PTR [rip+0x16ee115]        # 3b1eda0 <vtable for GameEffects::SimpleRequirementDefinition+0xf6230>
    0x2430c8b: add    rax,0x10
    0x2430c8f: mov    QWORD PTR [rbx],rax
    0x2430c92: lea    rdi,[rbx+0x28]
    0x2430c96: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x2430c9b: lea    rdi,[rbx+0x8]
    0x2430c9f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430ca4: mov    rdi,rbx
    0x2430ca7: pop    rbx
    0x2430ca8: jmp    1f56460 <GameEffects::IRequirementDefinition::~IRequirementDefinition()@plt>
    */
    /* XP2 assembly
    0x2430cb0: push   rbx
    0x2430cb1: mov    rbx,rdi
    0x2430cb4: call   1ee4f60 <GameEffects::SimpleRequirementDefinition::~SimpleRequirementDefinition()@plt>
    0x2430cb9: mov    rdi,rbx
    0x2430cbc: pop    rbx
    0x2430cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430c80);
}

} // namespace xp2::GameEffects
