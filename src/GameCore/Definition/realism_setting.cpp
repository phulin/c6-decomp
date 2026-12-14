#include "GameCore/Definition/realism_setting.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209ef0
void RealismSetting::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2209f10
void RealismSetting::SetRealismSettingType(const char* realismSettingType) {
    m_RealismSettingType = realismSettingType ? realismSettingType : "";
    m_RealismSettingTypeHash = realismSettingType ? c6::initialization::MakeHash(realismSettingType) : 0;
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

// Linux XP2 RVA 0x295e100
const char* RealismSetting::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
