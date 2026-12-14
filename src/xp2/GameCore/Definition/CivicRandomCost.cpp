#include "xp2/GameCore/Definition/CivicRandomCost.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2279c80
// XP2 pending 0x2279cb0
CivicRandomCost::~CivicRandomCost() {
    /* XP2 assembly
    0x2279c80: push   rbx
    0x2279c81: mov    rbx,rdi
    0x2279c84: mov    rax,QWORD PTR [rip+0x189db75]        # 3b17800 <vtable for GameCore::Definition::CivicRandomCost+0xf37d8>
    0x2279c8b: add    rax,0x10
    0x2279c8f: mov    QWORD PTR [rbx],rax
    0x2279c92: lea    rdi,[rbx+0x20]
    0x2279c96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279c9b: mov    rdi,rbx
    0x2279c9e: pop    rbx
    0x2279c9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279cb0: push   rbx
    0x2279cb1: mov    rbx,rdi
    0x2279cb4: call   1e559e0 <GameCore::Definition::CivicRandomCost::~CivicRandomCost()@plt>
    0x2279cb9: mov    rdi,rbx
    0x2279cbc: pop    rbx
    0x2279cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279c80);
}

// XP2 pending 0x22896a0
int32_t CivicRandomCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22896a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22896a3: ret
    */
    xp2::unimplemented(0x22896a0);
}

// XP2 pending 0x22896c0
void CivicRandomCost::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x22896c0: mov    QWORD PTR [rdi+0x28],rsi
    0x22896c4: ret
    */
    xp2::unimplemented(0x22896c0);
}

// XP2 pending 0x22b71e0
void CivicRandomCost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b71e0: mov    DWORD PTR [rdi+0x14],esi
    0x22b71e3: ret
    */
    xp2::unimplemented(0x22b71e0);
}

// XP2 pending 0x231b320
void CivicRandomCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b320: ret
    */
    xp2::unimplemented(0x231b320);
}

} // namespace xp2::GameCore::Definition
