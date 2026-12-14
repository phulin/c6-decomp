#include "GameCore/Definition/goody_hut.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa0e0
void GoodyHut::SetGoodyHutType(const char* goodyHutType) {
    m_GoodyHutType = goodyHutType ? goodyHutType : "";
    m_GoodyHutTypeHash = goodyHutType ? c6::initialization::MakeHash(goodyHutType) : 0;
}

// Linux XP2 RVA 0x21fa120
void GoodyHut::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// XP2 pending 0x22357a0
void GoodyHut::Construct() {
    /* XP2 assembly
    0x22357a0: push   r15
    0x22357a2: push   r14
    0x22357a4: push   rbx
    0x22357a5: mov    rbx,rdi
    0x22357a8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22357ad: mov    rax,QWORD PTR [rip+0x18db32c]        # 3b10ae0 <vtable for GameCore::Definition::GoodyHut+0xeb9b8>
    0x22357b4: add    rax,0x10
    0x22357b8: mov    QWORD PTR [rbx],rax
    0x22357bb: lea    r14,[rbx+0x20]
    0x22357bf: mov    rdi,r14
    0x22357c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22357c7: lea    rdi,[rbx+0x28]
    0x22357cb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22357d0: add    rbx,0x40
    0x22357d4: mov    rdi,rbx
    0x22357d7: pop    rbx
    0x22357d8: pop    r14
    0x22357da: pop    r15
    0x22357dc: jmp    1e7aff0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::DefinitionReferenceCollection()@plt>
    0x22357e1: mov    r15,rax
    0x22357e4: mov    rdi,r14
    0x22357e7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22357ec: jmp    22357f1
    0x22357ee: mov    r15,rax
    0x22357f1: mov    rdi,rbx
    0x22357f4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22357f9: mov    rdi,r15
    0x22357fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22357a0);
}

// XP2 pending 0x227c320
// XP2 pending 0x227c360
void GoodyHut::Destruct() {
    /* XP2 assembly
    0x227c320: push   rbx
    0x227c321: mov    rbx,rdi
    0x227c324: mov    rax,QWORD PTR [rip+0x18947b5]        # 3b10ae0 <vtable for GameCore::Definition::GoodyHut+0xeb9b8>
    0x227c32b: add    rax,0x10
    0x227c32f: mov    QWORD PTR [rbx],rax
    0x227c332: lea    rdi,[rbx+0x40]
    0x227c336: call   1ef98a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::~DefinitionReferenceCollection()@plt>
    0x227c33b: lea    rdi,[rbx+0x28]
    0x227c33f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c344: lea    rdi,[rbx+0x20]
    0x227c348: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c34d: mov    rdi,rbx
    0x227c350: pop    rbx
    0x227c351: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c360: push   rbx
    0x227c361: mov    rbx,rdi
    0x227c364: call   1f6f080 <GameCore::Definition::GoodyHut::~GoodyHut()@plt>
    0x227c369: mov    rdi,rbx
    0x227c36c: pop    rbx
    0x227c36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c320);
}

// XP2 pending 0x231c1a0
void GoodyHut::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c1a0: push   r14
    0x231c1a2: push   rbx
    0x231c1a3: push   rax
    0x231c1a4: mov    r14,rsi
    0x231c1a7: mov    rbx,rdi
    0x231c1aa: call   1f74340 <GameCore::Definition::GoodyHut::GetTypeName() const@plt>
    0x231c1af: mov    rdi,rbx
    0x231c1b2: mov    rsi,r14
    0x231c1b5: mov    rdx,rax
    0x231c1b8: add    rsp,0x8
    0x231c1bc: pop    rbx
    0x231c1bd: pop    r14
    0x231c1bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c1a0);
}

// Linux XP2 RVA 0x231c1d0
const char* GoodyHut::GetTypeName() const {
    return m_GoodyHutType.c_str();
}

} // namespace GameCore::Definition
