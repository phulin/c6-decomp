#include "GameCore/Definition/unit_upgrade.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e250
void UnitUpgrade::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
    m_UnitHash = unit ? c6::initialization::MakeHash(unit) : 0;
}

// Linux XP2 RVA 0x221e290
void UnitUpgrade::SetUpgradeUnit(const char* upgradeUnit) {
    m_UpgradeUnit = upgradeUnit ? upgradeUnit : "";
}

// XP2 pending 0x2276d40
void UnitUpgrade::Construct() {
    /* XP2 assembly
    0x2276d40: push   r15
    0x2276d42: push   r14
    0x2276d44: push   rbx
    0x2276d45: mov    rbx,rdi
    0x2276d48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276d4d: mov    rax,QWORD PTR [rip+0x189df9c]        # 3b14cf0 <vtable for GameCore::Definition::UnitUpgrade+0xecb88>
    0x2276d54: add    rax,0x10
    0x2276d58: mov    QWORD PTR [rbx],rax
    0x2276d5b: lea    r14,[rbx+0x20]
    0x2276d5f: mov    rdi,r14
    0x2276d62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276d67: lea    rdi,[rbx+0x28]
    0x2276d6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276d70: pop    rbx
    0x2276d71: pop    r14
    0x2276d73: pop    r15
    0x2276d75: ret
    0x2276d76: mov    r15,rax
    0x2276d79: mov    rdi,r14
    0x2276d7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d81: jmp    2276d86
    0x2276d83: mov    r15,rax
    0x2276d86: mov    rdi,rbx
    0x2276d89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276d8e: mov    rdi,r15
    0x2276d91: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2276d40);
}

// XP2 pending 0x2281a40
// XP2 pending 0x2281a70
void UnitUpgrade::Destruct() {
    /* XP2 assembly
    0x2281a40: push   rbx
    0x2281a41: mov    rbx,rdi
    0x2281a44: mov    rax,QWORD PTR [rip+0x18932a5]        # 3b14cf0 <vtable for GameCore::Definition::UnitUpgrade+0xecb88>
    0x2281a4b: add    rax,0x10
    0x2281a4f: mov    QWORD PTR [rbx],rax
    0x2281a52: lea    rdi,[rbx+0x28]
    0x2281a56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a5b: lea    rdi,[rbx+0x20]
    0x2281a5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a64: mov    rdi,rbx
    0x2281a67: pop    rbx
    0x2281a68: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281a70: push   rbx
    0x2281a71: mov    rbx,rdi
    0x2281a74: call   1f3cd80 <GameCore::Definition::UnitUpgrade::~UnitUpgrade()@plt>
    0x2281a79: mov    rdi,rbx
    0x2281a7c: pop    rbx
    0x2281a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281a40);
}

// XP2 pending 0x231f230
void UnitUpgrade::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f230: ret
    */
    ::xp2::unimplemented(0x231f230);
}

} // namespace GameCore::Definition
