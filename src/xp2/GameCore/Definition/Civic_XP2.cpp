#include "xp2/GameCore/Definition/Civic_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2279cd0
// XP2 pending 0x2279d00
Civic_XP2::~Civic_XP2() {
    /* XP2 assembly
    0x2279cd0: push   rbx
    0x2279cd1: mov    rbx,rdi
    0x2279cd4: mov    rax,QWORD PTR [rip+0x189504d]        # 3b0ed28 <vtable for GameCore::Definition::Civic_XP2+0xeacc0>
    0x2279cdb: add    rax,0x10
    0x2279cdf: mov    QWORD PTR [rbx],rax
    0x2279ce2: lea    rdi,[rbx+0x20]
    0x2279ce6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279ceb: mov    rdi,rbx
    0x2279cee: pop    rbx
    0x2279cef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279d00: push   rbx
    0x2279d01: mov    rbx,rdi
    0x2279d04: call   1ee64f0 <GameCore::Definition::Civic_XP2::~Civic_XP2()@plt>
    0x2279d09: mov    rdi,rbx
    0x2279d0c: pop    rbx
    0x2279d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279cd0);
}

// XP2 pending 0x22b66d0
void Civic_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b66d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b66d3: ret
    */
    xp2::unimplemented(0x22b66d0);
}

// XP2 pending 0x231b2d0
void Civic_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b2d0: push   r14
    0x231b2d2: push   rbx
    0x231b2d3: push   rax
    0x231b2d4: mov    r14,rsi
    0x231b2d7: mov    rbx,rdi
    0x231b2da: call   1e51e60 <GameCore::Definition::Civic_XP2::GetTypeName() const@plt>
    0x231b2df: mov    rdi,rbx
    0x231b2e2: mov    rsi,r14
    0x231b2e5: mov    rdx,rax
    0x231b2e8: add    rsp,0x8
    0x231b2ec: pop    rbx
    0x231b2ed: pop    r14
    0x231b2ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b2d0);
}

// XP2 pending 0x231b300
const char * Civic_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b300: add    rdi,0x20
    0x231b304: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b300);
}

} // namespace xp2::GameCore::Definition
