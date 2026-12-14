#include "xp2/GameCore/Definition/Project_YieldConversion.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207400
void Project_YieldConversion::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2207400: add    rdi,0x20
    0x2207404: test   rsi,rsi
    0x2207407: je     220740e
    0x2207409: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220740e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207400);
}

// XP2 pending 0x2207420
void Project_YieldConversion::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2207420: add    rdi,0x28
    0x2207424: test   rsi,rsi
    0x2207427: je     220742e
    0x2207429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220742e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207420);
}

// XP2 pending 0x2243df0
Project_YieldConversion::Project_YieldConversion() {
    /* XP2 assembly
    0x2243df0: push   r15
    0x2243df2: push   r14
    0x2243df4: push   rbx
    0x2243df5: mov    rbx,rdi
    0x2243df8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243dfd: mov    rax,QWORD PTR [rip+0x18c9c8c]        # 3b0da90 <vtable for GameCore::Definition::Project_YieldConversion+0xe70a8>
    0x2243e04: add    rax,0x10
    0x2243e08: mov    QWORD PTR [rbx],rax
    0x2243e0b: lea    r14,[rbx+0x20]
    0x2243e0f: mov    rdi,r14
    0x2243e12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243e17: lea    rdi,[rbx+0x28]
    0x2243e1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243e20: pop    rbx
    0x2243e21: pop    r14
    0x2243e23: pop    r15
    0x2243e25: ret
    0x2243e26: mov    r15,rax
    0x2243e29: mov    rdi,r14
    0x2243e2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243e31: jmp    2243e36
    0x2243e33: mov    r15,rax
    0x2243e36: mov    rdi,rbx
    0x2243e39: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243e3e: mov    rdi,r15
    0x2243e41: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2243df0);
}

// XP2 pending 0x2243e50
void Project_YieldConversion::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2243e50: mov    DWORD PTR [rdi+0x10],esi
    0x2243e53: ret
    */
    xp2::unimplemented(0x2243e50);
}

// XP2 pending 0x2243e60
void Project_YieldConversion::SetPercentOfProductionRate(int32_t percentOfProductionRate) {
    /* XP2 assembly
    0x2243e60: mov    DWORD PTR [rdi+0x18],esi
    0x2243e63: ret
    */
    xp2::unimplemented(0x2243e60);
}

// XP2 pending 0x227ef00
// XP2 pending 0x227ef30
Project_YieldConversion::~Project_YieldConversion() {
    /* XP2 assembly
    0x227ef00: push   rbx
    0x227ef01: mov    rbx,rdi
    0x227ef04: mov    rax,QWORD PTR [rip+0x188eb85]        # 3b0da90 <vtable for GameCore::Definition::Project_YieldConversion+0xe70a8>
    0x227ef0b: add    rax,0x10
    0x227ef0f: mov    QWORD PTR [rbx],rax
    0x227ef12: lea    rdi,[rbx+0x28]
    0x227ef16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ef1b: lea    rdi,[rbx+0x20]
    0x227ef1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ef24: mov    rdi,rbx
    0x227ef27: pop    rbx
    0x227ef28: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ef30: push   rbx
    0x227ef31: mov    rbx,rdi
    0x227ef34: call   1e11db0 <GameCore::Definition::Project_YieldConversion::~Project_YieldConversion()@plt>
    0x227ef39: mov    rdi,rbx
    0x227ef3c: pop    rbx
    0x227ef3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ef00);
}

// XP2 pending 0x229b4f0
int32_t Project_YieldConversion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b4f0: mov    eax,DWORD PTR [rdi+0x10]
    0x229b4f3: ret
    */
    xp2::unimplemented(0x229b4f0);
}

// XP2 pending 0x229be60
void Project_YieldConversion::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229be60: mov    QWORD PTR [rdi+0x30],rsi
    0x229be64: ret
    */
    xp2::unimplemented(0x229be60);
}

// XP2 pending 0x229be90
void Project_YieldConversion::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x229be90: mov    QWORD PTR [rdi+0x38],rsi
    0x229be94: ret
    */
    xp2::unimplemented(0x229be90);
}

// XP2 pending 0x22f3ab0
void Project_YieldConversion::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f3ab0: mov    DWORD PTR [rdi+0x14],esi
    0x22f3ab3: ret
    */
    xp2::unimplemented(0x22f3ab0);
}

// XP2 pending 0x231d6c0
void Project_YieldConversion::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d6c0: ret
    */
    xp2::unimplemented(0x231d6c0);
}

} // namespace xp2::GameCore::Definition
