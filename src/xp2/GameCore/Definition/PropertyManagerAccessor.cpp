#include "xp2/GameCore/Definition/PropertyManagerAccessor.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2641140
PropertyManagerAccessor::~PropertyManagerAccessor() {
    /* XP2 assembly
    0x2641140: mov    rdi,QWORD PTR [rdi]
    0x2641143: test   rdi,rdi
    0x2641146: je     264114e
    0x2641148: mov    rax,QWORD PTR [rdi]
    0x264114b: jmp    QWORD PTR [rax+0x8]
    0x264114e: ret
    */
    xp2::unimplemented(0x2641140);
}

// XP2 pending 0x2641150
GameCore::Definition::PropertyManager * PropertyManagerAccessor::Get() {
    /* XP2 assembly
    0x2641150: push   rbp
    0x2641151: push   r14
    0x2641153: push   rbx
    0x2641154: mov    rbx,rdi
    0x2641157: cmp    QWORD PTR [rbx],0x0
    0x264115b: jne    2641195
    0x264115d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2641162: mov    r14d,eax
    0x2641165: lea    rdx,[rip+0x8acc52]        # 2eeddbe <typeinfo name for GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}+0x6e>
    0x264116c: mov    edi,0x80
    0x2641171: mov    ecx,0x1e
    0x2641176: mov    r8d,0x33
    0x264117c: xor    r9d,r9d
    0x264117f: mov    esi,r14d
    0x2641182: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2641187: mov    rbp,rax
    0x264118a: mov    rdi,rbp
    0x264118d: call   1f18200 <Data::TypedVariantManager::TypedVariantManager()@plt>
    0x2641192: mov    QWORD PTR [rbx],rbp
    0x2641195: mov    rax,QWORD PTR [rbx]
    0x2641198: pop    rbx
    0x2641199: pop    r14
    0x264119b: pop    rbp
    0x264119c: ret
    0x264119d: mov    rbx,rax
    0x26411a0: lea    rdx,[rip+0x8acc17]        # 2eeddbe <typeinfo name for GameCore::Message::Slot<GameCore::Barbarian::ClansManager, void, unsigned int>(GameCore::Barbarian::ClansManager*, void (GameCore::Barbarian::ClansManager::*)(unsigned int))::{lambda(unsigned int)#1}+0x6e>
    0x26411a7: mov    ecx,0x1e
    0x26411ac: mov    r8d,0x33
    0x26411b2: xor    r9d,r9d
    0x26411b5: mov    rdi,rbp
    0x26411b8: mov    esi,r14d
    0x26411bb: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26411c0: mov    rdi,rbx
    0x26411c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2641150);
}

// XP2 pending 0x2641510
PropertyManagerAccessor::PropertyManagerAccessor() {
    /* XP2 assembly
    0x2641510: mov    QWORD PTR [rdi],0x0
    0x2641517: ret
    */
    xp2::unimplemented(0x2641510);
}

} // namespace xp2::GameCore::Definition
