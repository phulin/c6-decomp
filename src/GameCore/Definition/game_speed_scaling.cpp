#include "GameCore/Definition/game_speed_scaling.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9e20
void GameSpeed_Scaling::SetGameSpeedScalingType(const char* gameSpeedScalingType) {
    m_GameSpeedScalingType = gameSpeedScalingType ? gameSpeedScalingType : "";
    m_GameSpeedScalingTypeHash = gameSpeedScalingType ? c6::initialization::MakeHash(gameSpeedScalingType) : 0;
}

// Linux XP2 RVA 0x21f9e60
void GameSpeed_Scaling::SetGameSpeedType(const char* gameSpeedType) {
    m_GameSpeedType = gameSpeedType ? gameSpeedType : "";
}

// Linux XP2 RVA 0x21f9e80
void GameSpeed_Scaling::SetScalingType(const char* scalingType) {
    m_ScalingType = scalingType ? scalingType : "";
    m_ScalingTypeHash = scalingType ? c6::initialization::MakeHash(scalingType) : 0;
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

// Linux XP2 RVA 0x231c180
const char* GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}

} // namespace GameCore::Definition
