#include "GameCore/Definition/technology_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2280c80
// XP2 pending 0x2280cb0
void Technology_XP2::Destruct() {
    /* XP2 assembly
    0x2280c80: push   rbx
    0x2280c81: mov    rbx,rdi
    0x2280c84: mov    rax,QWORD PTR [rip+0x1897a4d]        # 3b186d8 <vtable for GameCore::Definition::Technology_XP2+0xf0bb0>
    0x2280c8b: add    rax,0x10
    0x2280c8f: mov    QWORD PTR [rbx],rax
    0x2280c92: lea    rdi,[rbx+0x20]
    0x2280c96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280c9b: mov    rdi,rbx
    0x2280c9e: pop    rbx
    0x2280c9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280cb0: push   rbx
    0x2280cb1: mov    rbx,rdi
    0x2280cb4: call   1f531f0 <GameCore::Definition::Technology_XP2::~Technology_XP2()@plt>
    0x2280cb9: mov    rdi,rbx
    0x2280cbc: pop    rbx
    0x2280cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280c80);
}

// Linux XP2 RVA 0x231e8c0
void Technology_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e8f0
const char* Technology_XP2::GetTypeName() const {
    return m_TechnologyType.c_str();
}

} // namespace GameCore::Definition
