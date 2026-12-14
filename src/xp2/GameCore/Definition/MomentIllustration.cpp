#include "xp2/GameCore/Definition/MomentIllustration.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203180
void MomentIllustration::SetGameDataType(const char * gameDataType) {
    /* XP2 assembly
    0x2203180: add    rdi,0x18
    0x2203184: test   rsi,rsi
    0x2203187: je     220318e
    0x2203189: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220318e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203180);
}

// XP2 pending 0x22031a0
void MomentIllustration::SetMomentDataType(const char * momentDataType) {
    /* XP2 assembly
    0x22031a0: add    rdi,0x20
    0x22031a4: test   rsi,rsi
    0x22031a7: je     22031ae
    0x22031a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22031ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22031a0);
}

// XP2 pending 0x22031c0
void MomentIllustration::SetMomentIllustrationType(const char * momentIllustrationType) {
    /* XP2 assembly
    0x22031c0: add    rdi,0x28
    0x22031c4: test   rsi,rsi
    0x22031c7: je     22031ce
    0x22031c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22031ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22031c0);
}

// XP2 pending 0x22031e0
void MomentIllustration::SetTexture(const char * texture) {
    /* XP2 assembly
    0x22031e0: add    rdi,0x30
    0x22031e4: test   rsi,rsi
    0x22031e7: je     22031ee
    0x22031e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22031ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22031e0);
}

// XP2 pending 0x223f390
MomentIllustration::MomentIllustration() {
    /* XP2 assembly
    0x223f390: push   r15
    0x223f392: push   r14
    0x223f394: push   r13
    0x223f396: push   r12
    0x223f398: push   rbx
    0x223f399: mov    rbx,rdi
    0x223f39c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f3a1: mov    rax,QWORD PTR [rip+0x18dd468]        # 3b1c810 <vtable for GameCore::Definition::MomentIllustration+0xf6728>
    0x223f3a8: add    rax,0x10
    0x223f3ac: mov    QWORD PTR [rbx],rax
    0x223f3af: lea    r14,[rbx+0x18]
    0x223f3b3: mov    rdi,r14
    0x223f3b6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f3bb: lea    r15,[rbx+0x20]
    0x223f3bf: mov    rdi,r15
    0x223f3c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f3c7: lea    r13,[rbx+0x28]
    0x223f3cb: mov    rdi,r13
    0x223f3ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f3d3: lea    rdi,[rbx+0x30]
    0x223f3d7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f3dc: pop    rbx
    0x223f3dd: pop    r12
    0x223f3df: pop    r13
    0x223f3e1: pop    r14
    0x223f3e3: pop    r15
    0x223f3e5: ret
    0x223f3e6: mov    r12,rax
    0x223f3e9: mov    rdi,r13
    0x223f3ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f3f1: jmp    223f3f6
    0x223f3f3: mov    r12,rax
    0x223f3f6: mov    rdi,r15
    0x223f3f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f3fe: jmp    223f403
    0x223f400: mov    r12,rax
    0x223f403: mov    rdi,r14
    0x223f406: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f40b: jmp    223f410
    0x223f40d: mov    r12,rax
    0x223f410: mov    rdi,rbx
    0x223f413: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f418: mov    rdi,r12
    0x223f41b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223f390);
}

// XP2 pending 0x223f420
void MomentIllustration::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f420: mov    DWORD PTR [rdi+0x10],esi
    0x223f423: ret
    */
    xp2::unimplemented(0x223f420);
}

// XP2 pending 0x227e080
// XP2 pending 0x227e0c0
MomentIllustration::~MomentIllustration() {
    /* XP2 assembly
    0x227e080: push   rbx
    0x227e081: mov    rbx,rdi
    0x227e084: mov    rax,QWORD PTR [rip+0x189e785]        # 3b1c810 <vtable for GameCore::Definition::MomentIllustration+0xf6728>
    0x227e08b: add    rax,0x10
    0x227e08f: mov    QWORD PTR [rbx],rax
    0x227e092: lea    rdi,[rbx+0x30]
    0x227e096: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e09b: lea    rdi,[rbx+0x28]
    0x227e09f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e0a4: lea    rdi,[rbx+0x20]
    0x227e0a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e0ad: lea    rdi,[rbx+0x18]
    0x227e0b1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e0b6: mov    rdi,rbx
    0x227e0b9: pop    rbx
    0x227e0ba: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e0c0: push   rbx
    0x227e0c1: mov    rbx,rdi
    0x227e0c4: call   1e84c00 <GameCore::Definition::MomentIllustration::~MomentIllustration()@plt>
    0x227e0c9: mov    rdi,rbx
    0x227e0cc: pop    rbx
    0x227e0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e080);
}

// XP2 pending 0x22e74d0
void MomentIllustration::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e74d0: mov    DWORD PTR [rdi+0x14],esi
    0x22e74d3: ret
    */
    xp2::unimplemented(0x22e74d0);
}

// XP2 pending 0x231d000
void MomentIllustration::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d000: ret
    */
    xp2::unimplemented(0x231d000);
}

} // namespace xp2::GameCore::Definition
