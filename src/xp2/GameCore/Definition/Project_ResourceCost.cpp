#include "xp2/GameCore/Definition/Project_ResourceCost.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206dc0
void Project_ResourceCost::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206dc0: add    rdi,0x20
    0x2206dc4: test   rsi,rsi
    0x2206dc7: je     2206dce
    0x2206dc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206dce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2206dc0);
}

// XP2 pending 0x2206de0
void Project_ResourceCost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2206de0: add    rdi,0x28
    0x2206de4: test   rsi,rsi
    0x2206de7: je     2206dee
    0x2206de9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206dee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2206de0);
}

// XP2 pending 0x2243590
Project_ResourceCost::Project_ResourceCost() {
    /* XP2 assembly
    0x2243590: push   r15
    0x2243592: push   r14
    0x2243594: push   rbx
    0x2243595: mov    rbx,rdi
    0x2243598: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224359d: mov    rax,QWORD PTR [rip+0x18c9dc4]        # 3b0d368 <vtable for GameCore::Definition::Project_ResourceCost+0xe6a40>
    0x22435a4: add    rax,0x10
    0x22435a8: mov    QWORD PTR [rbx],rax
    0x22435ab: lea    r14,[rbx+0x20]
    0x22435af: mov    rdi,r14
    0x22435b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22435b7: lea    rdi,[rbx+0x28]
    0x22435bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22435c0: pop    rbx
    0x22435c1: pop    r14
    0x22435c3: pop    r15
    0x22435c5: ret
    0x22435c6: mov    r15,rax
    0x22435c9: mov    rdi,r14
    0x22435cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22435d1: jmp    22435d6
    0x22435d3: mov    r15,rax
    0x22435d6: mov    rdi,rbx
    0x22435d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22435de: mov    rdi,r15
    0x22435e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2243590);
}

// XP2 pending 0x22435f0
void Project_ResourceCost::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22435f0: mov    DWORD PTR [rdi+0x10],esi
    0x22435f3: ret
    */
    xp2::unimplemented(0x22435f0);
}

// XP2 pending 0x2243600
void Project_ResourceCost::SetStartProductionCost(int32_t startProductionCost) {
    /* XP2 assembly
    0x2243600: mov    DWORD PTR [rdi+0x18],esi
    0x2243603: ret
    */
    xp2::unimplemented(0x2243600);
}

// XP2 pending 0x227edb0
// XP2 pending 0x227ede0
Project_ResourceCost::~Project_ResourceCost() {
    /* XP2 assembly
    0x227edb0: push   rbx
    0x227edb1: mov    rbx,rdi
    0x227edb4: mov    rax,QWORD PTR [rip+0x188e5ad]        # 3b0d368 <vtable for GameCore::Definition::Project_ResourceCost+0xe6a40>
    0x227edbb: add    rax,0x10
    0x227edbf: mov    QWORD PTR [rbx],rax
    0x227edc2: lea    rdi,[rbx+0x28]
    0x227edc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227edcb: lea    rdi,[rbx+0x20]
    0x227edcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227edd4: mov    rdi,rbx
    0x227edd7: pop    rbx
    0x227edd8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ede0: push   rbx
    0x227ede1: mov    rbx,rdi
    0x227ede4: call   1e5aed0 <GameCore::Definition::Project_ResourceCost::~Project_ResourceCost()@plt>
    0x227ede9: mov    rdi,rbx
    0x227edec: pop    rbx
    0x227eded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227edb0);
}

// XP2 pending 0x229b990
int32_t Project_ResourceCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b990: mov    eax,DWORD PTR [rdi+0x10]
    0x229b993: ret
    */
    xp2::unimplemented(0x229b990);
}

// XP2 pending 0x229b9b0
void Project_ResourceCost::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b9b0: mov    QWORD PTR [rdi+0x30],rsi
    0x229b9b4: ret
    */
    xp2::unimplemented(0x229b9b0);
}

// XP2 pending 0x229b9e0
void Project_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x229b9e0: mov    QWORD PTR [rdi+0x38],rsi
    0x229b9e4: ret
    */
    xp2::unimplemented(0x229b9e0);
}

// XP2 pending 0x22f2770
void Project_ResourceCost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f2770: mov    DWORD PTR [rdi+0x14],esi
    0x22f2773: ret
    */
    xp2::unimplemented(0x22f2770);
}

// XP2 pending 0x231d610
void Project_ResourceCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d610: ret
    */
    xp2::unimplemented(0x231d610);
}

} // namespace xp2::GameCore::Definition
