#include "xp2/GameCore/Definition/Resource_Consumption.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x226c610
Resource_Consumption::Resource_Consumption() {
    /* XP2 assembly
    0x226c610: push   r15
    0x226c612: push   r14
    0x226c614: push   rbx
    0x226c615: mov    rbx,rdi
    0x226c618: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c61d: mov    rax,QWORD PTR [rip+0x18ae814]        # 3b1ae38 <vtable for GameCore::Definition::Resource_Consumption+0xf3c90>
    0x226c624: add    rax,0x10
    0x226c628: mov    QWORD PTR [rbx],rax
    0x226c62b: lea    r14,[rbx+0x30]
    0x226c62f: mov    rdi,r14
    0x226c632: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c637: lea    rdi,[rbx+0x38]
    0x226c63b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c640: pop    rbx
    0x226c641: pop    r14
    0x226c643: pop    r15
    0x226c645: ret
    0x226c646: mov    r15,rax
    0x226c649: mov    rdi,r14
    0x226c64c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c651: jmp    226c656
    0x226c653: mov    r15,rax
    0x226c656: mov    rdi,rbx
    0x226c659: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c65e: mov    rdi,r15
    0x226c661: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226c610);
}

// XP2 pending 0x227fdd0
// XP2 pending 0x227fe00
Resource_Consumption::~Resource_Consumption() {
    /* XP2 assembly
    0x227fdd0: push   rbx
    0x227fdd1: mov    rbx,rdi
    0x227fdd4: mov    rax,QWORD PTR [rip+0x189b05d]        # 3b1ae38 <vtable for GameCore::Definition::Resource_Consumption+0xf3c90>
    0x227fddb: add    rax,0x10
    0x227fddf: mov    QWORD PTR [rbx],rax
    0x227fde2: lea    rdi,[rbx+0x38]
    0x227fde6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fdeb: lea    rdi,[rbx+0x30]
    0x227fdef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fdf4: mov    rdi,rbx
    0x227fdf7: pop    rbx
    0x227fdf8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fe00: push   rbx
    0x227fe01: mov    rbx,rdi
    0x227fe04: call   1f24470 <GameCore::Definition::Resource_Consumption::~Resource_Consumption()@plt>
    0x227fe09: mov    rdi,rbx
    0x227fe0c: pop    rbx
    0x227fe0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fdd0);
}

// XP2 pending 0x231de30
void Resource_Consumption::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231de30: push   r14
    0x231de32: push   rbx
    0x231de33: push   rax
    0x231de34: mov    r14,rsi
    0x231de37: mov    rbx,rdi
    0x231de3a: call   1f6e080 <GameCore::Definition::Resource_Consumption::GetTypeName() const@plt>
    0x231de3f: mov    rdi,rbx
    0x231de42: mov    rsi,r14
    0x231de45: mov    rdx,rax
    0x231de48: add    rsp,0x8
    0x231de4c: pop    rbx
    0x231de4d: pop    r14
    0x231de4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231de30);
}

} // namespace xp2::GameCore::Definition
