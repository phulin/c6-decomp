#include "xp2/GameCore/Definition/Government_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb2e0
void Government_XP2::SetGovernmentType(const char * governmentType) {
    /* XP2 assembly
    0x21fb2e0: push   r14
    0x21fb2e2: push   rbx
    0x21fb2e3: push   rax
    0x21fb2e4: mov    rbx,rsi
    0x21fb2e7: mov    r14,rdi
    0x21fb2ea: lea    rdi,[r14+0x20]
    0x21fb2ee: test   rbx,rbx
    0x21fb2f1: je     21fb305
    0x21fb2f3: mov    rsi,rbx
    0x21fb2f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb2fb: mov    rdi,rbx
    0x21fb2fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb303: jmp    21fb30c
    0x21fb305: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb30a: xor    eax,eax
    0x21fb30c: mov    DWORD PTR [r14+0x18],eax
    0x21fb310: add    rsp,0x8
    0x21fb314: pop    rbx
    0x21fb315: pop    r14
    0x21fb317: ret
    */
    xp2::unimplemented(0x21fb2e0);
}

// XP2 pending 0x22367f0
Government_XP2::Government_XP2() {
    /* XP2 assembly
    0x22367f0: push   r14
    0x22367f2: push   rbx
    0x22367f3: push   rax
    0x22367f4: mov    rbx,rdi
    0x22367f7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22367fc: mov    rax,QWORD PTR [rip+0x18dc445]        # 3b12c48 <vtable for GameCore::Definition::Government_XP2+0xed8e0>
    0x2236803: add    rax,0x10
    0x2236807: mov    QWORD PTR [rbx],rax
    0x223680a: lea    rdi,[rbx+0x20]
    0x223680e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236813: add    rsp,0x8
    0x2236817: pop    rbx
    0x2236818: pop    r14
    0x223681a: ret
    0x223681b: mov    r14,rax
    0x223681e: mov    rdi,rbx
    0x2236821: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236826: mov    rdi,r14
    0x2236829: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22367f0);
}

// XP2 pending 0x2236830
void Government_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236830: mov    DWORD PTR [rdi+0x10],esi
    0x2236833: ret
    */
    xp2::unimplemented(0x2236830);
}

// XP2 pending 0x2236840
void Government_XP2::SetFavor(int32_t favor) {
    /* XP2 assembly
    0x2236840: mov    DWORD PTR [rdi+0x1c],esi
    0x2236843: ret
    */
    xp2::unimplemented(0x2236840);
}

// XP2 pending 0x227c6f0
// XP2 pending 0x227c720
Government_XP2::~Government_XP2() {
    /* XP2 assembly
    0x227c6f0: push   rbx
    0x227c6f1: mov    rbx,rdi
    0x227c6f4: mov    rax,QWORD PTR [rip+0x189654d]        # 3b12c48 <vtable for GameCore::Definition::Government_XP2+0xed8e0>
    0x227c6fb: add    rax,0x10
    0x227c6ff: mov    QWORD PTR [rbx],rax
    0x227c702: lea    rdi,[rbx+0x20]
    0x227c706: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c70b: mov    rdi,rbx
    0x227c70e: pop    rbx
    0x227c70f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c720: push   rbx
    0x227c721: mov    rbx,rdi
    0x227c724: call   1e1f090 <GameCore::Definition::Government_XP2::~Government_XP2()@plt>
    0x227c729: mov    rdi,rbx
    0x227c72c: pop    rbx
    0x227c72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c6f0);
}

// XP2 pending 0x22d1fe0
void Government_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d1fe0: mov    DWORD PTR [rdi+0x14],esi
    0x22d1fe3: ret
    */
    xp2::unimplemented(0x22d1fe0);
}

// XP2 pending 0x231c370
void Government_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c370: push   r14
    0x231c372: push   rbx
    0x231c373: push   rax
    0x231c374: mov    r14,rsi
    0x231c377: mov    rbx,rdi
    0x231c37a: call   1e9f440 <GameCore::Definition::Government_XP2::GetTypeName() const@plt>
    0x231c37f: mov    rdi,rbx
    0x231c382: mov    rsi,r14
    0x231c385: mov    rdx,rax
    0x231c388: add    rsp,0x8
    0x231c38c: pop    rbx
    0x231c38d: pop    r14
    0x231c38f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c370);
}

// XP2 pending 0x231c3a0
const char * Government_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c3a0: add    rdi,0x20
    0x231c3a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c3a0);
}

} // namespace xp2::GameCore::Definition
