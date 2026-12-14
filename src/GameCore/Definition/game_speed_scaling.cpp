#include "GameCore/Definition/game_speed_scaling.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f9e20
void GameSpeed_Scaling::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    /* XP2 assembly
    0x21f9e20: push   r14
    0x21f9e22: push   rbx
    0x21f9e23: push   rax
    0x21f9e24: mov    rbx,rsi
    0x21f9e27: mov    r14,rdi
    0x21f9e2a: lea    rdi,[r14+0x28]
    0x21f9e2e: test   rbx,rbx
    0x21f9e31: je     21f9e45
    0x21f9e33: mov    rsi,rbx
    0x21f9e36: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9e3b: mov    rdi,rbx
    0x21f9e3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9e43: jmp    21f9e4c
    0x21f9e45: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f9e4a: xor    eax,eax
    0x21f9e4c: mov    DWORD PTR [r14+0x18],eax
    0x21f9e50: add    rsp,0x8
    0x21f9e54: pop    rbx
    0x21f9e55: pop    r14
    0x21f9e57: ret
    */
    ::xp2::unimplemented(0x21f9e20);
}

// XP2 pending 0x21f9e60
void GameSpeed_Scaling::SetGameSpeedType(const char * gameSpeedType) {
    /* XP2 assembly
    0x21f9e60: add    rdi,0x30
    0x21f9e64: test   rsi,rsi
    0x21f9e67: je     21f9e6e
    0x21f9e69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9e6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f9e60);
}

// XP2 pending 0x21f9e80
void GameSpeed_Scaling::SetScalingType(const char * scalingType) {
    /* XP2 assembly
    0x21f9e80: push   r14
    0x21f9e82: push   rbx
    0x21f9e83: push   rax
    0x21f9e84: mov    rbx,rsi
    0x21f9e87: mov    r14,rdi
    0x21f9e8a: lea    rdi,[r14+0x38]
    0x21f9e8e: test   rbx,rbx
    0x21f9e91: je     21f9ea5
    0x21f9e93: mov    rsi,rbx
    0x21f9e96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9e9b: mov    rdi,rbx
    0x21f9e9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9ea3: jmp    21f9eac
    0x21f9ea5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f9eaa: xor    eax,eax
    0x21f9eac: mov    DWORD PTR [r14+0x1c],eax
    0x21f9eb0: add    rsp,0x8
    0x21f9eb4: pop    rbx
    0x21f9eb5: pop    r14
    0x21f9eb7: ret
    */
    ::xp2::unimplemented(0x21f9e80);
}

// XP2 pending 0x2235450
void GameSpeed_Scaling::Construct() {
    /* XP2 assembly
    0x2235450: push   r15
    0x2235452: push   r14
    0x2235454: push   r12
    0x2235456: push   rbx
    0x2235457: push   rax
    0x2235458: mov    rbx,rdi
    0x223545b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235460: mov    rax,QWORD PTR [rip+0x18ec3c9]        # 3b21830 <vtable for GameCore::Definition::GameSpeed_Scaling+0xfc788>
    0x2235467: add    rax,0x10
    0x223546b: mov    QWORD PTR [rbx],rax
    0x223546e: lea    r14,[rbx+0x28]
    0x2235472: mov    rdi,r14
    0x2235475: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223547a: lea    r12,[rbx+0x30]
    0x223547e: mov    rdi,r12
    0x2235481: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235486: lea    rdi,[rbx+0x38]
    0x223548a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223548f: add    rbx,0x40
    0x2235493: mov    rdi,rbx
    0x2235496: add    rsp,0x8
    0x223549a: pop    rbx
    0x223549b: pop    r12
    0x223549d: pop    r14
    0x223549f: pop    r15
    0x22354a1: jmp    1f3f6c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::DefinitionReferenceCollection()@plt>
    0x22354a6: mov    r15,rax
    0x22354a9: mov    rdi,r12
    0x22354ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22354b1: jmp    22354b6
    0x22354b3: mov    r15,rax
    0x22354b6: mov    rdi,r14
    0x22354b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22354be: jmp    22354c3
    0x22354c0: mov    r15,rax
    0x22354c3: mov    rdi,rbx
    0x22354c6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22354cb: mov    rdi,r15
    0x22354ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2235450);
}

// XP2 pending 0x22354e0
void GameSpeed_Scaling::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22354e0: mov    DWORD PTR [rdi+0x10],esi
    0x22354e3: ret
    */
    ::xp2::unimplemented(0x22354e0);
}

// XP2 pending 0x22354f0
void GameSpeed_Scaling::SetDefaultCostMultiplier(int32_t defaultCostMultiplier) {
    /* XP2 assembly
    0x22354f0: mov    DWORD PTR [rdi+0x20],esi
    0x22354f3: ret
    */
    ::xp2::unimplemented(0x22354f0);
}

// XP2 pending 0x227c230
// XP2 pending 0x227c270
void GameSpeed_Scaling::Destruct() {
    /* XP2 assembly
    0x227c230: push   rbx
    0x227c231: mov    rbx,rdi
    0x227c234: mov    rax,QWORD PTR [rip+0x18a55f5]        # 3b21830 <vtable for GameCore::Definition::GameSpeed_Scaling+0xfc788>
    0x227c23b: add    rax,0x10
    0x227c23f: mov    QWORD PTR [rbx],rax
    0x227c242: lea    rdi,[rbx+0x40]
    0x227c246: call   1f8a760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::~DefinitionReferenceCollection()@plt>
    0x227c24b: lea    rdi,[rbx+0x38]
    0x227c24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c254: lea    rdi,[rbx+0x30]
    0x227c258: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c25d: lea    rdi,[rbx+0x28]
    0x227c261: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c266: mov    rdi,rbx
    0x227c269: pop    rbx
    0x227c26a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c270: push   rbx
    0x227c271: mov    rbx,rdi
    0x227c274: call   1ec5a40 <GameCore::Definition::GameSpeed_Scaling::~GameSpeed_Scaling()@plt>
    0x227c279: mov    rdi,rbx
    0x227c27c: pop    rbx
    0x227c27d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c230);
}

// XP2 pending 0x2293b20
int32_t GameSpeed_Scaling::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2293b20: mov    eax,DWORD PTR [rdi+0x10]
    0x2293b23: ret
    */
    ::xp2::unimplemented(0x2293b20);
}

// XP2 pending 0x2294480
void GameSpeed_Scaling::SetGameSpeedDurationCollection(GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    /* XP2 assembly
    0x2294480: add    rdi,0x40
    0x2294484: jmp    1f86440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>&&)@plt>
    */
    ::xp2::unimplemented(0x2294480);
}

// XP2 pending 0x22ce8e0
void GameSpeed_Scaling::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ce8e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ce8e3: ret
    */
    ::xp2::unimplemented(0x22ce8e0);
}

// XP2 pending 0x22cee10
uint32_t GameSpeed_Scaling::GetTypeHash() const {
    /* XP2 assembly
    0x22cee10: mov    eax,DWORD PTR [rdi+0x18]
    0x22cee13: ret
    */
    ::xp2::unimplemented(0x22cee10);
}

// XP2 pending 0x231c150
void GameSpeed_Scaling::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c150: push   r14
    0x231c152: push   rbx
    0x231c153: push   rax
    0x231c154: mov    r14,rsi
    0x231c157: mov    rbx,rdi
    0x231c15a: call   1e48750 <GameCore::Definition::GameSpeed_Scaling::GetTypeName() const@plt>
    0x231c15f: mov    rdi,rbx
    0x231c162: mov    rsi,r14
    0x231c165: mov    rdx,rax
    0x231c168: add    rsp,0x8
    0x231c16c: pop    rbx
    0x231c16d: pop    r14
    0x231c16f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c150);
}

// XP2 pending 0x231c180
const char * GameSpeed_Scaling::GetTypeName() const {
    /* XP2 assembly
    0x231c180: add    rdi,0x28
    0x231c184: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c180);
}

} // namespace GameCore::Definition
