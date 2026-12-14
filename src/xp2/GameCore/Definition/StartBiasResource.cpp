#include "xp2/GameCore/Definition/StartBiasResource.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217d40
void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217d40: push   r14
    0x2217d42: push   rbx
    0x2217d43: push   rax
    0x2217d44: mov    rbx,rsi
    0x2217d47: mov    r14,rdi
    0x2217d4a: lea    rdi,[r14+0x20]
    0x2217d4e: test   rbx,rbx
    0x2217d51: je     2217d65
    0x2217d53: mov    rsi,rbx
    0x2217d56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217d5b: mov    rdi,rbx
    0x2217d5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217d63: jmp    2217d6c
    0x2217d65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217d6a: xor    eax,eax
    0x2217d6c: mov    DWORD PTR [r14+0x18],eax
    0x2217d70: add    rsp,0x8
    0x2217d74: pop    rbx
    0x2217d75: pop    r14
    0x2217d77: ret
    */
    xp2::unimplemented(0x2217d40);
}

// XP2 pending 0x2217d80
void StartBiasResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2217d80: add    rdi,0x28
    0x2217d84: test   rsi,rsi
    0x2217d87: je     2217d8e
    0x2217d89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217d8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217d80);
}

// XP2 pending 0x226e790
StartBiasResource::StartBiasResource() {
    /* XP2 assembly
    0x226e790: push   r15
    0x226e792: push   r14
    0x226e794: push   rbx
    0x226e795: mov    rbx,rdi
    0x226e798: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e79d: mov    rax,QWORD PTR [rip+0x189f28c]        # 3b0da30 <vtable for GameCore::Definition::StartBiasResource+0xe6388>
    0x226e7a4: add    rax,0x10
    0x226e7a8: mov    QWORD PTR [rbx],rax
    0x226e7ab: lea    r14,[rbx+0x20]
    0x226e7af: mov    rdi,r14
    0x226e7b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e7b7: lea    rdi,[rbx+0x28]
    0x226e7bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e7c0: pop    rbx
    0x226e7c1: pop    r14
    0x226e7c3: pop    r15
    0x226e7c5: ret
    0x226e7c6: mov    r15,rax
    0x226e7c9: mov    rdi,r14
    0x226e7cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e7d1: jmp    226e7d6
    0x226e7d3: mov    r15,rax
    0x226e7d6: mov    rdi,rbx
    0x226e7d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e7de: mov    rdi,r15
    0x226e7e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226e790);
}

// XP2 pending 0x226e7f0
void StartBiasResource::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226e7f0: mov    DWORD PTR [rdi+0x10],esi
    0x226e7f3: ret
    */
    xp2::unimplemented(0x226e7f0);
}

// XP2 pending 0x226e800
void StartBiasResource::SetTier(int32_t tier) {
    /* XP2 assembly
    0x226e800: mov    DWORD PTR [rdi+0x1c],esi
    0x226e803: ret
    */
    xp2::unimplemented(0x226e800);
}

// XP2 pending 0x22804a0
// XP2 pending 0x22804d0
StartBiasResource::~StartBiasResource() {
    /* XP2 assembly
    0x22804a0: push   rbx
    0x22804a1: mov    rbx,rdi
    0x22804a4: mov    rax,QWORD PTR [rip+0x188d585]        # 3b0da30 <vtable for GameCore::Definition::StartBiasResource+0xe6388>
    0x22804ab: add    rax,0x10
    0x22804af: mov    QWORD PTR [rbx],rax
    0x22804b2: lea    rdi,[rbx+0x28]
    0x22804b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22804bb: lea    rdi,[rbx+0x20]
    0x22804bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22804c4: mov    rdi,rbx
    0x22804c7: pop    rbx
    0x22804c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22804d0: push   rbx
    0x22804d1: mov    rbx,rdi
    0x22804d4: call   1e894a0 <GameCore::Definition::StartBiasResource::~StartBiasResource()@plt>
    0x22804d9: mov    rdi,rbx
    0x22804dc: pop    rbx
    0x22804dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22804a0);
}

// XP2 pending 0x228a5a0
int32_t StartBiasResource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228a5a0: mov    eax,DWORD PTR [rdi+0x10]
    0x228a5a3: ret
    */
    xp2::unimplemented(0x228a5a0);
}

// XP2 pending 0x23057a0
void StartBiasResource::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23057a0: mov    DWORD PTR [rdi+0x14],esi
    0x23057a3: ret
    */
    xp2::unimplemented(0x23057a0);
}

// XP2 pending 0x231e480
void StartBiasResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e480: ret
    */
    xp2::unimplemented(0x231e480);
}

// XP2 pending 0x2320ff0
void StartBiasResource::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320ff0: mov    QWORD PTR [rdi+0x30],rsi
    0x2320ff4: ret
    */
    xp2::unimplemented(0x2320ff0);
}

// XP2 pending 0x2321020
void StartBiasResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2321020: mov    QWORD PTR [rdi+0x38],rsi
    0x2321024: ret
    */
    xp2::unimplemented(0x2321020);
}

} // namespace xp2::GameCore::Definition
