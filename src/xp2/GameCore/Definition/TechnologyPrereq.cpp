#include "xp2/GameCore/Definition/TechnologyPrereq.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2280be0
// XP2 pending 0x2280c10
TechnologyPrereq::~TechnologyPrereq() {
    /* XP2 assembly
    0x2280be0: push   rbx
    0x2280be1: mov    rbx,rdi
    0x2280be4: mov    rax,QWORD PTR [rip+0x189660d]        # 3b171f8 <vtable for GameCore::Definition::TechnologyPrereq+0xef750>
    0x2280beb: add    rax,0x10
    0x2280bef: mov    QWORD PTR [rbx],rax
    0x2280bf2: lea    rdi,[rbx+0x20]
    0x2280bf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280bfb: lea    rdi,[rbx+0x18]
    0x2280bff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280c04: mov    rdi,rbx
    0x2280c07: pop    rbx
    0x2280c08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280c10: push   rbx
    0x2280c11: mov    rbx,rdi
    0x2280c14: call   1f27fc0 <GameCore::Definition::TechnologyPrereq::~TechnologyPrereq()@plt>
    0x2280c19: mov    rdi,rbx
    0x2280c1c: pop    rbx
    0x2280c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280be0);
}

// XP2 pending 0x230ae90
void TechnologyPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230ae90: mov    DWORD PTR [rdi+0x14],esi
    0x230ae93: ret
    */
    xp2::unimplemented(0x230ae90);
}

// XP2 pending 0x231e920
void TechnologyPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e920: ret
    */
    xp2::unimplemented(0x231e920);
}

// XP2 pending 0x2322440
int32_t TechnologyPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2322440: mov    eax,DWORD PTR [rdi+0x10]
    0x2322443: ret
    */
    xp2::unimplemented(0x2322440);
}

// XP2 pending 0x23227a0
void TechnologyPrereq::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x23227a0: mov    QWORD PTR [rdi+0x28],rsi
    0x23227a4: ret
    */
    xp2::unimplemented(0x23227a0);
}

// XP2 pending 0x23227d0
void TechnologyPrereq::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x23227d0: mov    QWORD PTR [rdi+0x30],rsi
    0x23227d4: ret
    */
    xp2::unimplemented(0x23227d0);
}

} // namespace xp2::GameCore::Definition
