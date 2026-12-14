#include "xp2/GameCore/Definition/Improvement_ValidResource.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200b40
void Improvement_ValidResource::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200b40: add    rdi,0x18
    0x2200b44: test   rsi,rsi
    0x2200b47: je     2200b4e
    0x2200b49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200b4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200b40);
}

// XP2 pending 0x2200b60
void Improvement_ValidResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2200b60: add    rdi,0x20
    0x2200b64: test   rsi,rsi
    0x2200b67: je     2200b6e
    0x2200b69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200b6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200b60);
}

// XP2 pending 0x223ce80
Improvement_ValidResource::Improvement_ValidResource() {
    /* XP2 assembly
    0x223ce80: push   r15
    0x223ce82: push   r14
    0x223ce84: push   rbx
    0x223ce85: mov    rbx,rdi
    0x223ce88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ce8d: mov    rax,QWORD PTR [rip+0x18d4294]        # 3b11128 <vtable for GameCore::Definition::Improvement_ValidResource+0xeb4c0>
    0x223ce94: add    rax,0x10
    0x223ce98: mov    QWORD PTR [rbx],rax
    0x223ce9b: lea    r14,[rbx+0x18]
    0x223ce9f: mov    rdi,r14
    0x223cea2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cea7: lea    rdi,[rbx+0x20]
    0x223ceab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ceb0: pop    rbx
    0x223ceb1: pop    r14
    0x223ceb3: pop    r15
    0x223ceb5: ret
    0x223ceb6: mov    r15,rax
    0x223ceb9: mov    rdi,r14
    0x223cebc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cec1: jmp    223cec6
    0x223cec3: mov    r15,rax
    0x223cec6: mov    rdi,rbx
    0x223cec9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223cece: mov    rdi,r15
    0x223ced1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223ce80);
}

// XP2 pending 0x223cee0
void Improvement_ValidResource::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223cee0: mov    DWORD PTR [rdi+0x10],esi
    0x223cee3: ret
    */
    xp2::unimplemented(0x223cee0);
}

// XP2 pending 0x223cef0
void Improvement_ValidResource::SetIsMustRemoveFeature(bool mustRemoveFeature) {
    /* XP2 assembly
    0x223cef0: mov    al,BYTE PTR [rdi+0x28]
    0x223cef3: and    al,0xfe
    0x223cef5: or     al,sil
    0x223cef8: mov    BYTE PTR [rdi+0x28],al
    0x223cefb: ret
    */
    xp2::unimplemented(0x223cef0);
}

// XP2 pending 0x227d920
// XP2 pending 0x227d950
Improvement_ValidResource::~Improvement_ValidResource() {
    /* XP2 assembly
    0x227d920: push   rbx
    0x227d921: mov    rbx,rdi
    0x227d924: mov    rax,QWORD PTR [rip+0x18937fd]        # 3b11128 <vtable for GameCore::Definition::Improvement_ValidResource+0xeb4c0>
    0x227d92b: add    rax,0x10
    0x227d92f: mov    QWORD PTR [rbx],rax
    0x227d932: lea    rdi,[rbx+0x20]
    0x227d936: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d93b: lea    rdi,[rbx+0x18]
    0x227d93f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d944: mov    rdi,rbx
    0x227d947: pop    rbx
    0x227d948: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d950: push   rbx
    0x227d951: mov    rbx,rdi
    0x227d954: call   1eccae0 <GameCore::Definition::Improvement_ValidResource::~Improvement_ValidResource()@plt>
    0x227d959: mov    rdi,rbx
    0x227d95c: pop    rbx
    0x227d95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d920);
}

// XP2 pending 0x2298320
int32_t Improvement_ValidResource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2298320: mov    eax,DWORD PTR [rdi+0x10]
    0x2298323: ret
    */
    xp2::unimplemented(0x2298320);
}

// XP2 pending 0x2298e90
void Improvement_ValidResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298e90: mov    QWORD PTR [rdi+0x30],rsi
    0x2298e94: ret
    */
    xp2::unimplemented(0x2298e90);
}

// XP2 pending 0x2298ec0
void Improvement_ValidResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2298ec0: mov    QWORD PTR [rdi+0x38],rsi
    0x2298ec4: ret
    */
    xp2::unimplemented(0x2298ec0);
}

// XP2 pending 0x22e05f0
void Improvement_ValidResource::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e05f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e05f3: ret
    */
    xp2::unimplemented(0x22e05f0);
}

// XP2 pending 0x231cb70
void Improvement_ValidResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb70: ret
    */
    xp2::unimplemented(0x231cb70);
}

} // namespace xp2::GameCore::Definition
