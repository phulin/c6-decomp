#include "xp2/GameCore/Definition/Project_GreatPersonPoint.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22069a0
void Project_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x22069a0: add    rdi,0x28
    0x22069a4: test   rsi,rsi
    0x22069a7: je     22069ae
    0x22069a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22069ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22069a0);
}

// XP2 pending 0x22069c0
void Project_GreatPersonPoint::SetPointProgressionModel(const char * pointProgressionModel) {
    /* XP2 assembly
    0x22069c0: push   r14
    0x22069c2: push   rbx
    0x22069c3: push   rax
    0x22069c4: mov    rbx,rsi
    0x22069c7: mov    r14,rdi
    0x22069ca: lea    rdi,[r14+0x30]
    0x22069ce: test   rbx,rbx
    0x22069d1: je     22069e5
    0x22069d3: mov    rsi,rbx
    0x22069d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22069db: mov    rdi,rbx
    0x22069de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22069e3: jmp    22069ec
    0x22069e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22069ea: xor    eax,eax
    0x22069ec: mov    DWORD PTR [r14+0x18],eax
    0x22069f0: add    rsp,0x8
    0x22069f4: pop    rbx
    0x22069f5: pop    r14
    0x22069f7: ret
    */
    xp2::unimplemented(0x22069c0);
}

// XP2 pending 0x2206a00
void Project_GreatPersonPoint::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206a00: add    rdi,0x38
    0x2206a04: test   rsi,rsi
    0x2206a07: je     2206a0e
    0x2206a09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206a0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2206a00);
}

// XP2 pending 0x2243250
Project_GreatPersonPoint::Project_GreatPersonPoint() {
    /* XP2 assembly
    0x2243250: push   r15
    0x2243252: push   r14
    0x2243254: push   r12
    0x2243256: push   rbx
    0x2243257: push   rax
    0x2243258: mov    rbx,rdi
    0x224325b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243260: mov    rax,QWORD PTR [rip+0x18d5ba9]        # 3b18e10 <vtable for GameCore::Definition::Project_GreatPersonPoint+0xf2568>
    0x2243267: add    rax,0x10
    0x224326b: mov    QWORD PTR [rbx],rax
    0x224326e: lea    r14,[rbx+0x28]
    0x2243272: mov    rdi,r14
    0x2243275: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224327a: lea    r12,[rbx+0x30]
    0x224327e: mov    rdi,r12
    0x2243281: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243286: lea    rdi,[rbx+0x38]
    0x224328a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224328f: add    rsp,0x8
    0x2243293: pop    rbx
    0x2243294: pop    r12
    0x2243296: pop    r14
    0x2243298: pop    r15
    0x224329a: ret
    0x224329b: mov    r15,rax
    0x224329e: mov    rdi,r12
    0x22432a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22432a6: jmp    22432ab
    0x22432a8: mov    r15,rax
    0x22432ab: mov    rdi,r14
    0x22432ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22432b3: jmp    22432b8
    0x22432b5: mov    r15,rax
    0x22432b8: mov    rdi,rbx
    0x22432bb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22432c0: mov    rdi,r15
    0x22432c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2243250);
}

// XP2 pending 0x22432d0
void Project_GreatPersonPoint::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22432d0: mov    DWORD PTR [rdi+0x10],esi
    0x22432d3: ret
    */
    xp2::unimplemented(0x22432d0);
}

// XP2 pending 0x22432e0
void Project_GreatPersonPoint::SetPointProgressionParam1(int32_t pointProgressionParam1) {
    /* XP2 assembly
    0x22432e0: mov    DWORD PTR [rdi+0x1c],esi
    0x22432e3: ret
    */
    xp2::unimplemented(0x22432e0);
}

// XP2 pending 0x22432f0
void Project_GreatPersonPoint::SetPoints(int32_t points) {
    /* XP2 assembly
    0x22432f0: mov    DWORD PTR [rdi+0x20],esi
    0x22432f3: ret
    */
    xp2::unimplemented(0x22432f0);
}

// XP2 pending 0x227ecf0
// XP2 pending 0x227ed30
Project_GreatPersonPoint::~Project_GreatPersonPoint() {
    /* XP2 assembly
    0x227ecf0: push   rbx
    0x227ecf1: mov    rbx,rdi
    0x227ecf4: mov    rax,QWORD PTR [rip+0x189a115]        # 3b18e10 <vtable for GameCore::Definition::Project_GreatPersonPoint+0xf2568>
    0x227ecfb: add    rax,0x10
    0x227ecff: mov    QWORD PTR [rbx],rax
    0x227ed02: lea    rdi,[rbx+0x38]
    0x227ed06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed0b: lea    rdi,[rbx+0x30]
    0x227ed0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed14: lea    rdi,[rbx+0x28]
    0x227ed18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed1d: mov    rdi,rbx
    0x227ed20: pop    rbx
    0x227ed21: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ed30: push   rbx
    0x227ed31: mov    rbx,rdi
    0x227ed34: call   1f473e0 <GameCore::Definition::Project_GreatPersonPoint::~Project_GreatPersonPoint()@plt>
    0x227ed39: mov    rdi,rbx
    0x227ed3c: pop    rbx
    0x227ed3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ecf0);
}

// XP2 pending 0x229b020
int32_t Project_GreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b020: mov    eax,DWORD PTR [rdi+0x10]
    0x229b023: ret
    */
    xp2::unimplemented(0x229b020);
}

// XP2 pending 0x229b920
void Project_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x229b920: mov    QWORD PTR [rdi+0x40],rsi
    0x229b924: ret
    */
    xp2::unimplemented(0x229b920);
}

// XP2 pending 0x229b950
void Project_GreatPersonPoint::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b950: mov    QWORD PTR [rdi+0x48],rsi
    0x229b954: ret
    */
    xp2::unimplemented(0x229b950);
}

// XP2 pending 0x22f1c40
void Project_GreatPersonPoint::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f1c40: mov    DWORD PTR [rdi+0x14],esi
    0x22f1c43: ret
    */
    xp2::unimplemented(0x22f1c40);
}

// XP2 pending 0x231d5a0
void Project_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d5a0: ret
    */
    xp2::unimplemented(0x231d5a0);
}

} // namespace xp2::GameCore::Definition
