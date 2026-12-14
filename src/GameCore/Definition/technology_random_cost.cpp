#include "GameCore/Definition/technology_random_cost.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2280c30
// XP2 pending 0x2280c60
void TechnologyRandomCost::Destruct() {
    /* XP2 assembly
    0x2280c30: push   rbx
    0x2280c31: mov    rbx,rdi
    0x2280c34: mov    rax,QWORD PTR [rip+0x188a085]        # 3b0acc0 <vtable for GameCore::Definition::TechnologyRandomCost+0xe31d8>
    0x2280c3b: add    rax,0x10
    0x2280c3f: mov    QWORD PTR [rbx],rax
    0x2280c42: lea    rdi,[rbx+0x20]
    0x2280c46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280c4b: mov    rdi,rbx
    0x2280c4e: pop    rbx
    0x2280c4f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280c60: push   rbx
    0x2280c61: mov    rbx,rdi
    0x2280c64: call   1e75f60 <GameCore::Definition::TechnologyRandomCost::~TechnologyRandomCost()@plt>
    0x2280c69: mov    rdi,rbx
    0x2280c6c: pop    rbx
    0x2280c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280c30);
}

// XP2 pending 0x231e950
void TechnologyRandomCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e950: ret
    */
    ::xp2::unimplemented(0x231e950);
}

} // namespace GameCore::Definition
