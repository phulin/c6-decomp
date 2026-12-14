#include "xp2/GameCore/Definition/Project_BuildingCost.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char * consumedBuildingType) {
    /* XP2 assembly
    0x2206840: push   r14
    0x2206842: push   rbx
    0x2206843: push   rax
    0x2206844: mov    rbx,rsi
    0x2206847: mov    r14,rdi
    0x220684a: lea    rdi,[r14+0x20]
    0x220684e: test   rbx,rbx
    0x2206851: je     2206865
    0x2206853: mov    rsi,rbx
    0x2206856: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220685b: mov    rdi,rbx
    0x220685e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206863: jmp    220686c
    0x2206865: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220686a: xor    eax,eax
    0x220686c: mov    DWORD PTR [r14+0x18],eax
    0x2206870: add    rsp,0x8
    0x2206874: pop    rbx
    0x2206875: pop    r14
    0x2206877: ret
    */
    xp2::unimplemented(0x2206840);
}

// XP2 pending 0x2206880
void Project_BuildingCost::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206880: push   r14
    0x2206882: push   rbx
    0x2206883: push   rax
    0x2206884: mov    rbx,rsi
    0x2206887: mov    r14,rdi
    0x220688a: lea    rdi,[r14+0x28]
    0x220688e: test   rbx,rbx
    0x2206891: je     22068a5
    0x2206893: mov    rsi,rbx
    0x2206896: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220689b: mov    rdi,rbx
    0x220689e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22068a3: jmp    22068ac
    0x22068a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22068aa: xor    eax,eax
    0x22068ac: mov    DWORD PTR [r14+0x1c],eax
    0x22068b0: add    rsp,0x8
    0x22068b4: pop    rbx
    0x22068b5: pop    r14
    0x22068b7: ret
    */
    xp2::unimplemented(0x2206880);
}

// XP2 pending 0x2242fe0
Project_BuildingCost::Project_BuildingCost() {
    /* XP2 assembly
    0x2242fe0: push   r15
    0x2242fe2: push   r14
    0x2242fe4: push   rbx
    0x2242fe5: mov    rbx,rdi
    0x2242fe8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2242fed: mov    rax,QWORD PTR [rip+0x18d9764]        # 3b1c758 <vtable for GameCore::Definition::Project_BuildingCost+0xf5ef0>
    0x2242ff4: add    rax,0x10
    0x2242ff8: mov    QWORD PTR [rbx],rax
    0x2242ffb: lea    r14,[rbx+0x20]
    0x2242fff: mov    rdi,r14
    0x2243002: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243007: lea    rdi,[rbx+0x28]
    0x224300b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243010: pop    rbx
    0x2243011: pop    r14
    0x2243013: pop    r15
    0x2243015: ret
    0x2243016: mov    r15,rax
    0x2243019: mov    rdi,r14
    0x224301c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243021: jmp    2243026
    0x2243023: mov    r15,rax
    0x2243026: mov    rdi,rbx
    0x2243029: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224302e: mov    rdi,r15
    0x2243031: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2242fe0);
}

// XP2 pending 0x2243040
void Project_BuildingCost::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2243040: mov    DWORD PTR [rdi+0x10],esi
    0x2243043: ret
    */
    xp2::unimplemented(0x2243040);
}

// XP2 pending 0x227eca0
// XP2 pending 0x227ecd0
Project_BuildingCost::~Project_BuildingCost() {
    /* XP2 assembly
    0x227eca0: push   rbx
    0x227eca1: mov    rbx,rdi
    0x227eca4: mov    rax,QWORD PTR [rip+0x189daad]        # 3b1c758 <vtable for GameCore::Definition::Project_BuildingCost+0xf5ef0>
    0x227ecab: add    rax,0x10
    0x227ecaf: mov    QWORD PTR [rbx],rax
    0x227ecb2: lea    rdi,[rbx+0x28]
    0x227ecb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ecbb: lea    rdi,[rbx+0x20]
    0x227ecbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ecc4: mov    rdi,rbx
    0x227ecc7: pop    rbx
    0x227ecc8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ecd0: push   rbx
    0x227ecd1: mov    rbx,rdi
    0x227ecd4: call   1f7bf10 <GameCore::Definition::Project_BuildingCost::~Project_BuildingCost()@plt>
    0x227ecd9: mov    rdi,rbx
    0x227ecdc: pop    rbx
    0x227ecdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227eca0);
}

// XP2 pending 0x229b880
int32_t Project_BuildingCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b880: mov    eax,DWORD PTR [rdi+0x10]
    0x229b883: ret
    */
    xp2::unimplemented(0x229b880);
}

// XP2 pending 0x229b8a0
void Project_BuildingCost::SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference) {
    /* XP2 assembly
    0x229b8a0: mov    QWORD PTR [rdi+0x30],rsi
    0x229b8a4: ret
    */
    xp2::unimplemented(0x229b8a0);
}

// XP2 pending 0x229b8d0
void Project_BuildingCost::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b8d0: mov    QWORD PTR [rdi+0x38],rsi
    0x229b8d4: ret
    */
    xp2::unimplemented(0x229b8d0);
}

// XP2 pending 0x22f1940
void Project_BuildingCost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f1940: mov    DWORD PTR [rdi+0x14],esi
    0x22f1943: ret
    */
    xp2::unimplemented(0x22f1940);
}

// XP2 pending 0x231d590
void Project_BuildingCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d590: ret
    */
    xp2::unimplemented(0x231d590);
}

} // namespace xp2::GameCore::Definition
