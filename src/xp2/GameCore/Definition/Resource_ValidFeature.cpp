#include "xp2/GameCore/Definition/Resource_ValidFeature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216620
void Resource_ValidFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x2216620: add    rdi,0x18
    0x2216624: test   rsi,rsi
    0x2216627: je     221662e
    0x2216629: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221662e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216620);
}

// XP2 pending 0x2216640
void Resource_ValidFeature::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216640: add    rdi,0x20
    0x2216644: test   rsi,rsi
    0x2216647: je     221664e
    0x2216649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221664e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216640);
}

// XP2 pending 0x226cf20
Resource_ValidFeature::Resource_ValidFeature() {
    /* XP2 assembly
    0x226cf20: push   r15
    0x226cf22: push   r14
    0x226cf24: push   rbx
    0x226cf25: mov    rbx,rdi
    0x226cf28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cf2d: mov    rax,QWORD PTR [rip+0x18b4554]        # 3b21488 <vtable for GameCore::Definition::Resource_ValidFeature+0xfa160>
    0x226cf34: add    rax,0x10
    0x226cf38: mov    QWORD PTR [rbx],rax
    0x226cf3b: lea    r14,[rbx+0x18]
    0x226cf3f: mov    rdi,r14
    0x226cf42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cf47: lea    rdi,[rbx+0x20]
    0x226cf4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cf50: pop    rbx
    0x226cf51: pop    r14
    0x226cf53: pop    r15
    0x226cf55: ret
    0x226cf56: mov    r15,rax
    0x226cf59: mov    rdi,r14
    0x226cf5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226cf61: jmp    226cf66
    0x226cf63: mov    r15,rax
    0x226cf66: mov    rdi,rbx
    0x226cf69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226cf6e: mov    rdi,r15
    0x226cf71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226cf20);
}

// XP2 pending 0x226cf80
void Resource_ValidFeature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226cf80: mov    DWORD PTR [rdi+0x10],esi
    0x226cf83: ret
    */
    xp2::unimplemented(0x226cf80);
}

// XP2 pending 0x227ff30
// XP2 pending 0x227ff60
Resource_ValidFeature::~Resource_ValidFeature() {
    /* XP2 assembly
    0x227ff30: push   rbx
    0x227ff31: mov    rbx,rdi
    0x227ff34: mov    rax,QWORD PTR [rip+0x18a154d]        # 3b21488 <vtable for GameCore::Definition::Resource_ValidFeature+0xfa160>
    0x227ff3b: add    rax,0x10
    0x227ff3f: mov    QWORD PTR [rbx],rax
    0x227ff42: lea    rdi,[rbx+0x20]
    0x227ff46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff4b: lea    rdi,[rbx+0x18]
    0x227ff4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff54: mov    rdi,rbx
    0x227ff57: pop    rbx
    0x227ff58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ff60: push   rbx
    0x227ff61: mov    rbx,rdi
    0x227ff64: call   1e58910 <GameCore::Definition::Resource_ValidFeature::~Resource_ValidFeature()@plt>
    0x227ff69: mov    rdi,rbx
    0x227ff6c: pop    rbx
    0x227ff6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ff30);
}

// XP2 pending 0x22ff3f0
void Resource_ValidFeature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ff3f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ff3f3: ret
    */
    xp2::unimplemented(0x22ff3f0);
}

// XP2 pending 0x231df80
void Resource_ValidFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df80: ret
    */
    xp2::unimplemented(0x231df80);
}

} // namespace xp2::GameCore::Definition
