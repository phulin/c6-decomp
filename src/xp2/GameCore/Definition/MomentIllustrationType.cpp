#include "xp2/GameCore/Definition/MomentIllustrationType.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203300
void MomentIllustrationType::SetMomentIllustrationType(const char * momentIllustrationType) {
    /* XP2 assembly
    0x2203300: push   r14
    0x2203302: push   rbx
    0x2203303: push   rax
    0x2203304: mov    rbx,rsi
    0x2203307: mov    r14,rdi
    0x220330a: lea    rdi,[r14+0x20]
    0x220330e: test   rbx,rbx
    0x2203311: je     2203325
    0x2203313: mov    rsi,rbx
    0x2203316: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220331b: mov    rdi,rbx
    0x220331e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203323: jmp    220332c
    0x2203325: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220332a: xor    eax,eax
    0x220332c: mov    DWORD PTR [r14+0x18],eax
    0x2203330: add    rsp,0x8
    0x2203334: pop    rbx
    0x2203335: pop    r14
    0x2203337: ret
    */
    xp2::unimplemented(0x2203300);
}

// XP2 pending 0x223f430
MomentIllustrationType::MomentIllustrationType() {
    /* XP2 assembly
    0x223f430: push   r14
    0x223f432: push   rbx
    0x223f433: push   rax
    0x223f434: mov    rbx,rdi
    0x223f437: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f43c: mov    rax,QWORD PTR [rip+0x18cd89d]        # 3b0cce0 <vtable for GameCore::Definition::MomentIllustrationType+0xe6bb8>
    0x223f443: add    rax,0x10
    0x223f447: mov    QWORD PTR [rbx],rax
    0x223f44a: lea    rdi,[rbx+0x20]
    0x223f44e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f453: add    rsp,0x8
    0x223f457: pop    rbx
    0x223f458: pop    r14
    0x223f45a: ret
    0x223f45b: mov    r14,rax
    0x223f45e: mov    rdi,rbx
    0x223f461: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f466: mov    rdi,r14
    0x223f469: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223f430);
}

// XP2 pending 0x223f470
void MomentIllustrationType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f470: mov    DWORD PTR [rdi+0x10],esi
    0x223f473: ret
    */
    xp2::unimplemented(0x223f470);
}

// XP2 pending 0x227e0e0
// XP2 pending 0x227e110
MomentIllustrationType::~MomentIllustrationType() {
    /* XP2 assembly
    0x227e0e0: push   rbx
    0x227e0e1: mov    rbx,rdi
    0x227e0e4: mov    rax,QWORD PTR [rip+0x188ebf5]        # 3b0cce0 <vtable for GameCore::Definition::MomentIllustrationType+0xe6bb8>
    0x227e0eb: add    rax,0x10
    0x227e0ef: mov    QWORD PTR [rbx],rax
    0x227e0f2: lea    rdi,[rbx+0x20]
    0x227e0f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e0fb: mov    rdi,rbx
    0x227e0fe: pop    rbx
    0x227e0ff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e110: push   rbx
    0x227e111: mov    rbx,rdi
    0x227e114: call   1ec94c0 <GameCore::Definition::MomentIllustrationType::~MomentIllustrationType()@plt>
    0x227e119: mov    rdi,rbx
    0x227e11c: pop    rbx
    0x227e11d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e0e0);
}

// XP2 pending 0x22e77f0
void MomentIllustrationType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e77f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e77f3: ret
    */
    xp2::unimplemented(0x22e77f0);
}

// XP2 pending 0x22e7d20
uint32_t MomentIllustrationType::GetTypeHash() const {
    /* XP2 assembly
    0x22e7d20: mov    eax,DWORD PTR [rdi+0x18]
    0x22e7d23: ret
    */
    xp2::unimplemented(0x22e7d20);
}

// XP2 pending 0x231d030
void MomentIllustrationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d030: push   r14
    0x231d032: push   rbx
    0x231d033: push   rax
    0x231d034: mov    r14,rsi
    0x231d037: mov    rbx,rdi
    0x231d03a: call   1ebdf40 <GameCore::Definition::MomentIllustrationType::GetTypeName() const@plt>
    0x231d03f: mov    rdi,rbx
    0x231d042: mov    rsi,r14
    0x231d045: mov    rdx,rax
    0x231d048: add    rsp,0x8
    0x231d04c: pop    rbx
    0x231d04d: pop    r14
    0x231d04f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d030);
}

// XP2 pending 0x231d060
const char * MomentIllustrationType::GetTypeName() const {
    /* XP2 assembly
    0x231d060: add    rdi,0x20
    0x231d064: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231d060);
}

} // namespace xp2::GameCore::Definition
