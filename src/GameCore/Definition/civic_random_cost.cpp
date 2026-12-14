#include "GameCore/Definition/civic_random_cost.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2279c80
// XP2 pending 0x2279cb0
void CivicRandomCost::Destruct() {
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
    ::xp2::unimplemented(0x2279c80);
}

// XP2 pending 0x231b320
void CivicRandomCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b320: ret
    */
    ::xp2::unimplemented(0x231b320);
}

} // namespace GameCore::Definition
