#include "xp2/GameCore/Definition/AllianceEffect.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8fb0
void AllianceEffect::SetAllianceType(const char * allianceType) {
    /* XP2 assembly
    0x21e8fb0: push   r14
    0x21e8fb2: push   rbx
    0x21e8fb3: push   rax
    0x21e8fb4: mov    rbx,rdi
    0x21e8fb7: test   rsi,rsi
    0x21e8fba: je     21e8fe6
    0x21e8fbc: mov    r14,rsp
    0x21e8fbf: mov    rdi,r14
    0x21e8fc2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8fc7: add    rbx,0x20
    0x21e8fcb: mov    rdi,rbx
    0x21e8fce: mov    rsi,r14
    0x21e8fd1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8fd6: mov    rdi,rsp
    0x21e8fd9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8fde: add    rsp,0x8
    0x21e8fe2: pop    rbx
    0x21e8fe3: pop    r14
    0x21e8fe5: ret
    0x21e8fe6: add    rbx,0x20
    0x21e8fea: mov    rdi,rbx
    0x21e8fed: add    rsp,0x8
    0x21e8ff1: pop    rbx
    0x21e8ff2: pop    r14
    0x21e8ff4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8ff9: mov    rbx,rax
    0x21e8ffc: mov    rdi,rsp
    0x21e8fff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9004: mov    rdi,rbx
    0x21e9007: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8fb0);
}

// XP2 pending 0x21e9010
void AllianceEffect::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21e9010: push   r14
    0x21e9012: push   rbx
    0x21e9013: push   rax
    0x21e9014: mov    rbx,rdi
    0x21e9017: test   rsi,rsi
    0x21e901a: je     21e9046
    0x21e901c: mov    r14,rsp
    0x21e901f: mov    rdi,r14
    0x21e9022: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9027: add    rbx,0x30
    0x21e902b: mov    rdi,rbx
    0x21e902e: mov    rsi,r14
    0x21e9031: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9036: mov    rdi,rsp
    0x21e9039: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e903e: add    rsp,0x8
    0x21e9042: pop    rbx
    0x21e9043: pop    r14
    0x21e9045: ret
    0x21e9046: add    rbx,0x30
    0x21e904a: mov    rdi,rbx
    0x21e904d: add    rsp,0x8
    0x21e9051: pop    rbx
    0x21e9052: pop    r14
    0x21e9054: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9059: mov    rbx,rax
    0x21e905c: mov    rdi,rsp
    0x21e905f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9064: mov    rdi,rbx
    0x21e9067: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9010);
}

// XP2 pending 0x2221a30
AllianceEffect::AllianceEffect() {
    /* XP2 assembly
    0x2221a30: push   r15
    0x2221a32: push   r14
    0x2221a34: push   rbx
    0x2221a35: mov    rbx,rdi
    0x2221a38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221a3d: mov    rax,QWORD PTR [rip+0x18f63d4]        # 3b17e18 <vtable for GameCore::Definition::AllianceEffect+0xf4770>
    0x2221a44: add    rax,0x10
    0x2221a48: mov    QWORD PTR [rbx],rax
    0x2221a4b: lea    r14,[rbx+0x20]
    0x2221a4f: mov    rdi,r14
    0x2221a52: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221a57: lea    rdi,[rbx+0x30]
    0x2221a5b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221a60: pop    rbx
    0x2221a61: pop    r14
    0x2221a63: pop    r15
    0x2221a65: ret
    0x2221a66: mov    r15,rax
    0x2221a69: mov    rdi,r14
    0x2221a6c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221a71: jmp    2221a76
    0x2221a73: mov    r15,rax
    0x2221a76: mov    rdi,rbx
    0x2221a79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221a7e: mov    rdi,r15
    0x2221a81: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2221a30);
}

// XP2 pending 0x2221a90
void AllianceEffect::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221a90: mov    DWORD PTR [rdi+0x10],esi
    0x2221a93: ret
    */
    xp2::unimplemented(0x2221a90);
}

// XP2 pending 0x2221aa0
void AllianceEffect::SetLevelRequirement(int32_t levelRequirement) {
    /* XP2 assembly
    0x2221aa0: mov    DWORD PTR [rdi+0x18],esi
    0x2221aa3: ret
    */
    xp2::unimplemented(0x2221aa0);
}

// XP2 pending 0x2278600
// XP2 pending 0x2278630
AllianceEffect::~AllianceEffect() {
    /* XP2 assembly
    0x2278600: push   rbx
    0x2278601: mov    rbx,rdi
    0x2278604: mov    rax,QWORD PTR [rip+0x189f80d]        # 3b17e18 <vtable for GameCore::Definition::AllianceEffect+0xf4770>
    0x227860b: add    rax,0x10
    0x227860f: mov    QWORD PTR [rbx],rax
    0x2278612: lea    rdi,[rbx+0x30]
    0x2278616: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227861b: lea    rdi,[rbx+0x20]
    0x227861f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278624: mov    rdi,rbx
    0x2278627: pop    rbx
    0x2278628: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278630: push   rbx
    0x2278631: mov    rbx,rdi
    0x2278634: call   1e1a4e0 <GameCore::Definition::AllianceEffect::~AllianceEffect()@plt>
    0x2278639: mov    rdi,rbx
    0x227863c: pop    rbx
    0x227863d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278600);
}

// XP2 pending 0x22aaa90
void AllianceEffect::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22aaa90: mov    DWORD PTR [rdi+0x14],esi
    0x22aaa93: ret
    */
    xp2::unimplemented(0x22aaa90);
}

// XP2 pending 0x231ac20
void AllianceEffect::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ac20: ret
    */
    xp2::unimplemented(0x231ac20);
}

} // namespace xp2::GameCore::Definition
