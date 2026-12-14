#include "GameCore/Definition/realism_setting.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2209ef0
void RealismSetting::SetName(const char * name) {
    /* XP2 assembly
    0x2209ef0: add    rdi,0x28
    0x2209ef4: test   rsi,rsi
    0x2209ef7: je     2209efe
    0x2209ef9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209efe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2209ef0);
}

// XP2 pending 0x2209f10
void RealismSetting::SetRealismSettingType(const char * realismSettingType) {
    /* XP2 assembly
    0x2209f10: push   r14
    0x2209f12: push   rbx
    0x2209f13: push   rax
    0x2209f14: mov    rbx,rsi
    0x2209f17: mov    r14,rdi
    0x2209f1a: lea    rdi,[r14+0x30]
    0x2209f1e: test   rbx,rbx
    0x2209f21: je     2209f35
    0x2209f23: mov    rsi,rbx
    0x2209f26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209f2b: mov    rdi,rbx
    0x2209f2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209f33: jmp    2209f3c
    0x2209f35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209f3a: xor    eax,eax
    0x2209f3c: mov    DWORD PTR [r14+0x18],eax
    0x2209f40: add    rsp,0x8
    0x2209f44: pop    rbx
    0x2209f45: pop    r14
    0x2209f47: ret
    */
    ::xp2::unimplemented(0x2209f10);
}

// XP2 pending 0x2246270
void RealismSetting::Construct() {
    /* XP2 assembly
    0x2246270: push   r15
    0x2246272: push   r14
    0x2246274: push   rbx
    0x2246275: mov    rbx,rdi
    0x2246278: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224627d: mov    rax,QWORD PTR [rip+0x18da664]        # 3b208e8 <vtable for GameCore::Definition::RealismSetting+0xf9940>
    0x2246284: add    rax,0x10
    0x2246288: mov    QWORD PTR [rbx],rax
    0x224628b: lea    r14,[rbx+0x28]
    0x224628f: mov    rdi,r14
    0x2246292: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246297: lea    rdi,[rbx+0x30]
    0x224629b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22462a0: pop    rbx
    0x22462a1: pop    r14
    0x22462a3: pop    r15
    0x22462a5: ret
    0x22462a6: mov    r15,rax
    0x22462a9: mov    rdi,r14
    0x22462ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22462b1: jmp    22462b6
    0x22462b3: mov    r15,rax
    0x22462b6: mov    rdi,rbx
    0x22462b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22462be: mov    rdi,r15
    0x22462c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2246270);
}

// XP2 pending 0x22462d0
void RealismSetting::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22462d0: mov    DWORD PTR [rdi+0x10],esi
    0x22462d3: ret
    */
    ::xp2::unimplemented(0x22462d0);
}

// XP2 pending 0x22462e0
void RealismSetting::SetClimateChangePoints(int32_t climateChangePoints) {
    /* XP2 assembly
    0x22462e0: mov    DWORD PTR [rdi+0x1c],esi
    0x22462e3: ret
    */
    ::xp2::unimplemented(0x22462e0);
}

// XP2 pending 0x22462f0
void RealismSetting::SetIsExtraRange(bool extraRange) {
    /* XP2 assembly
    0x22462f0: mov    al,BYTE PTR [rdi+0x38]
    0x22462f3: and    al,0xfe
    0x22462f5: or     al,sil
    0x22462f8: mov    BYTE PTR [rdi+0x38],al
    0x22462fb: ret
    */
    ::xp2::unimplemented(0x22462f0);
}

// XP2 pending 0x2246300
void RealismSetting::SetPercentVolcanoesActive(int32_t percentVolcanoesActive) {
    /* XP2 assembly
    0x2246300: mov    DWORD PTR [rdi+0x20],esi
    0x2246303: ret
    */
    ::xp2::unimplemented(0x2246300);
}

// XP2 pending 0x227f920
// XP2 pending 0x227f950
void RealismSetting::Destruct() {
    /* XP2 assembly
    0x227f920: push   rbx
    0x227f921: mov    rbx,rdi
    0x227f924: mov    rax,QWORD PTR [rip+0x18a0fbd]        # 3b208e8 <vtable for GameCore::Definition::RealismSetting+0xf9940>
    0x227f92b: add    rax,0x10
    0x227f92f: mov    QWORD PTR [rbx],rax
    0x227f932: lea    rdi,[rbx+0x30]
    0x227f936: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f93b: lea    rdi,[rbx+0x28]
    0x227f93f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f944: mov    rdi,rbx
    0x227f947: pop    rbx
    0x227f948: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f950: push   rbx
    0x227f951: mov    rbx,rdi
    0x227f954: call   1ed9400 <GameCore::Definition::RealismSetting::~RealismSetting()@plt>
    0x227f959: mov    rdi,rbx
    0x227f95c: pop    rbx
    0x227f95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f920);
}

// XP2 pending 0x22fb160
void RealismSetting::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fb160: mov    DWORD PTR [rdi+0x14],esi
    0x22fb163: ret
    */
    ::xp2::unimplemented(0x22fb160);
}

// XP2 pending 0x231dc30
void RealismSetting::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dc30: push   r14
    0x231dc32: push   rbx
    0x231dc33: push   rax
    0x231dc34: mov    r14,rsi
    0x231dc37: mov    rbx,rdi
    0x231dc3a: call   1e5dc00 <GameCore::Definition::RealismSetting::GetTypeName() const@plt>
    0x231dc3f: mov    rdi,rbx
    0x231dc42: mov    rsi,r14
    0x231dc45: mov    rdx,rax
    0x231dc48: add    rsp,0x8
    0x231dc4c: pop    rbx
    0x231dc4d: pop    r14
    0x231dc4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231dc30);
}

// XP2 pending 0x231dc60
const char * RealismSetting::GetTypeName() const {
    /* XP2 assembly
    0x231dc60: add    rdi,0x30
    0x231dc64: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231dc60);
}

// XP2 pending 0x295e100
const char * RealismSetting::GetName() const {
    /* XP2 assembly
    0x295e100: add    rdi,0x28
    0x295e104: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295e100);
}

} // namespace GameCore::Definition
