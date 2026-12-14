#include "GameCore/Definition/unit_upgrade.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d5610
const GameCore::Definition::Unit * UnitUpgrade::GetUnitReference() const {
    /* XP2 assembly
    0x21d5610: mov    rax,QWORD PTR [rdi+0x30]
    0x21d5614: ret
    */
    ::xp2::unimplemented(0x21d5610);
}

// XP2 pending 0x221e250
void UnitUpgrade::SetUnit(const char * unit) {
    /* XP2 assembly
    0x221e250: push   r14
    0x221e252: push   rbx
    0x221e253: push   rax
    0x221e254: mov    rbx,rsi
    0x221e257: mov    r14,rdi
    0x221e25a: lea    rdi,[r14+0x20]
    0x221e25e: test   rbx,rbx
    0x221e261: je     221e275
    0x221e263: mov    rsi,rbx
    0x221e266: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e26b: mov    rdi,rbx
    0x221e26e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e273: jmp    221e27c
    0x221e275: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e27a: xor    eax,eax
    0x221e27c: mov    DWORD PTR [r14+0x18],eax
    0x221e280: add    rsp,0x8
    0x221e284: pop    rbx
    0x221e285: pop    r14
    0x221e287: ret
    */
    ::xp2::unimplemented(0x221e250);
}

// XP2 pending 0x221e290
void UnitUpgrade::SetUpgradeUnit(const char * upgradeUnit) {
    /* XP2 assembly
    0x221e290: add    rdi,0x28
    0x221e294: test   rsi,rsi
    0x221e297: je     221e29e
    0x221e299: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e29e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221e290);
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

// XP2 pending 0x2276da0
void UnitUpgrade::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2276da0: mov    DWORD PTR [rdi+0x10],esi
    0x2276da3: ret
    */
    ::xp2::unimplemented(0x2276da0);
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

// XP2 pending 0x2316d60
void UnitUpgrade::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2316d60: mov    DWORD PTR [rdi+0x14],esi
    0x2316d63: ret
    */
    ::xp2::unimplemented(0x2316d60);
}

// XP2 pending 0x231f230
void UnitUpgrade::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f230: ret
    */
    ::xp2::unimplemented(0x231f230);
}

// XP2 pending 0x2323c80
int32_t UnitUpgrade::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2323c80: mov    eax,DWORD PTR [rdi+0x10]
    0x2323c83: ret
    */
    ::xp2::unimplemented(0x2323c80);
}

// XP2 pending 0x2325720
void UnitUpgrade::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2325720: mov    QWORD PTR [rdi+0x30],rsi
    0x2325724: ret
    */
    ::xp2::unimplemented(0x2325720);
}

// XP2 pending 0x2325750
void UnitUpgrade::SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference) {
    /* XP2 assembly
    0x2325750: mov    QWORD PTR [rdi+0x38],rsi
    0x2325754: ret
    */
    ::xp2::unimplemented(0x2325750);
}

} // namespace GameCore::Definition
