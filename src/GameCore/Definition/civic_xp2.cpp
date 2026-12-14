#include "GameCore/Definition/civic_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2279cd0
// XP2 pending 0x2279d00
void Civic_XP2::Destruct() {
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
    ::xp2::unimplemented(0x2279cd0);
}

// Linux XP2 RVA 0x231b2d0
void Civic_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b300
const char* Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition
