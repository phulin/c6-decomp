#include "GameCore/Definition/boost_name.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ec570
void BoostName::SetBoostType(const char * boostType) {
    /* XP2 assembly
    0x21ec570: push   r14
    0x21ec572: push   rbx
    0x21ec573: push   rax
    0x21ec574: mov    rbx,rsi
    0x21ec577: mov    r14,rdi
    0x21ec57a: lea    rdi,[r14+0x20]
    0x21ec57e: test   rbx,rbx
    0x21ec581: je     21ec595
    0x21ec583: mov    rsi,rbx
    0x21ec586: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec58b: mov    rdi,rbx
    0x21ec58e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec593: jmp    21ec59c
    0x21ec595: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ec59a: xor    eax,eax
    0x21ec59c: mov    DWORD PTR [r14+0x18],eax
    0x21ec5a0: add    rsp,0x8
    0x21ec5a4: pop    rbx
    0x21ec5a5: pop    r14
    0x21ec5a7: ret
    */
    ::xp2::unimplemented(0x21ec570);
}

// XP2 pending 0x22245e0
void BoostName::Construct() {
    /* XP2 assembly
    0x22245e0: push   r14
    0x22245e2: push   rbx
    0x22245e3: push   rax
    0x22245e4: mov    rbx,rdi
    0x22245e7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22245ec: mov    rax,QWORD PTR [rip+0x18f81bd]        # 3b1c7b0 <vtable for GameCore::Definition::BoostName+0xf8cc8>
    0x22245f3: add    rax,0x10
    0x22245f7: mov    QWORD PTR [rbx],rax
    0x22245fa: lea    rdi,[rbx+0x20]
    0x22245fe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224603: add    rsp,0x8
    0x2224607: pop    rbx
    0x2224608: pop    r14
    0x222460a: ret
    0x222460b: mov    r14,rax
    0x222460e: mov    rdi,rbx
    0x2224611: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2224616: mov    rdi,r14
    0x2224619: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22245e0);
}

// XP2 pending 0x2224620
void BoostName::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2224620: mov    DWORD PTR [rdi+0x10],esi
    0x2224623: ret
    */
    ::xp2::unimplemented(0x2224620);
}

// XP2 pending 0x2224630
void BoostName::SetBoostValue(int32_t boostValue) {
    /* XP2 assembly
    0x2224630: mov    DWORD PTR [rdi+0x1c],esi
    0x2224633: ret
    */
    ::xp2::unimplemented(0x2224630);
}

// XP2 pending 0x2278e40
// XP2 pending 0x2278e70
void BoostName::Destruct() {
    /* XP2 assembly
    0x2278e40: push   rbx
    0x2278e41: mov    rbx,rdi
    0x2278e44: mov    rax,QWORD PTR [rip+0x18a3965]        # 3b1c7b0 <vtable for GameCore::Definition::BoostName+0xf8cc8>
    0x2278e4b: add    rax,0x10
    0x2278e4f: mov    QWORD PTR [rbx],rax
    0x2278e52: lea    rdi,[rbx+0x20]
    0x2278e56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278e5b: mov    rdi,rbx
    0x2278e5e: pop    rbx
    0x2278e5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278e70: push   rbx
    0x2278e71: mov    rbx,rdi
    0x2278e74: call   1ee42c0 <GameCore::Definition::BoostName::~BoostName()@plt>
    0x2278e79: mov    rdi,rbx
    0x2278e7c: pop    rbx
    0x2278e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278e40);
}

// XP2 pending 0x2284330
int32_t BoostName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284330: mov    eax,DWORD PTR [rdi+0x10]
    0x2284333: ret
    */
    ::xp2::unimplemented(0x2284330);
}

// XP2 pending 0x22b01c0
void BoostName::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b01c0: mov    DWORD PTR [rdi+0x14],esi
    0x22b01c3: ret
    */
    ::xp2::unimplemented(0x22b01c0);
}

// XP2 pending 0x22b06e0
uint32_t BoostName::GetTypeHash() const {
    /* XP2 assembly
    0x22b06e0: mov    eax,DWORD PTR [rdi+0x18]
    0x22b06e3: ret
    */
    ::xp2::unimplemented(0x22b06e0);
}

// XP2 pending 0x231af60
void BoostName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231af60: push   r14
    0x231af62: push   rbx
    0x231af63: push   rax
    0x231af64: mov    r14,rsi
    0x231af67: mov    rbx,rdi
    0x231af6a: call   1fa2ae0 <GameCore::Definition::BoostName::GetTypeName() const@plt>
    0x231af6f: mov    rdi,rbx
    0x231af72: mov    rsi,r14
    0x231af75: mov    rdx,rax
    0x231af78: add    rsp,0x8
    0x231af7c: pop    rbx
    0x231af7d: pop    r14
    0x231af7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231af60);
}

// XP2 pending 0x231af90
const char * BoostName::GetTypeName() const {
    /* XP2 assembly
    0x231af90: add    rdi,0x20
    0x231af94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231af90);
}

} // namespace GameCore::Definition
