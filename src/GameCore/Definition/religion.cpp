#include "GameCore/Definition/religion.hpp"

namespace GameCore::Definition {

// XP2 pending 0x220a070
void Religion::SetColor(const char * color) {
    /* XP2 assembly
    0x220a070: add    rdi,0x20
    0x220a074: test   rsi,rsi
    0x220a077: je     220a07e
    0x220a079: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220a07e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x220a070);
}

// XP2 pending 0x220a090
void Religion::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x220a090: add    rdi,0x28
    0x220a094: test   rsi,rsi
    0x220a097: je     220a09e
    0x220a099: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220a09e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x220a090);
}

// XP2 pending 0x220a0b0
void Religion::SetName(const char * name) {
    /* XP2 assembly
    0x220a0b0: add    rdi,0x30
    0x220a0b4: test   rsi,rsi
    0x220a0b7: je     220a0be
    0x220a0b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220a0be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x220a0b0);
}

// XP2 pending 0x220a0d0
void Religion::SetReligionType(const char * religionType) {
    /* XP2 assembly
    0x220a0d0: push   r14
    0x220a0d2: push   rbx
    0x220a0d3: push   rax
    0x220a0d4: mov    rbx,rsi
    0x220a0d7: mov    r14,rdi
    0x220a0da: lea    rdi,[r14+0x38]
    0x220a0de: test   rbx,rbx
    0x220a0e1: je     220a0f5
    0x220a0e3: mov    rsi,rbx
    0x220a0e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220a0eb: mov    rdi,rbx
    0x220a0ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x220a0f3: jmp    220a0fc
    0x220a0f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220a0fa: xor    eax,eax
    0x220a0fc: mov    DWORD PTR [r14+0x18],eax
    0x220a100: add    rsp,0x8
    0x220a104: pop    rbx
    0x220a105: pop    r14
    0x220a107: ret
    */
    ::xp2::unimplemented(0x220a0d0);
}

// XP2 pending 0x2246310
void Religion::Construct() {
    /* XP2 assembly
    0x2246310: push   r15
    0x2246312: push   r14
    0x2246314: push   r13
    0x2246316: push   r12
    0x2246318: push   rbx
    0x2246319: mov    rbx,rdi
    0x224631c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2246321: mov    rax,QWORD PTR [rip+0x18ce6c0]        # 3b149e8 <vtable for GameCore::Definition::Religion+0xeda00>
    0x2246328: add    rax,0x10
    0x224632c: mov    QWORD PTR [rbx],rax
    0x224632f: lea    r14,[rbx+0x20]
    0x2246333: mov    rdi,r14
    0x2246336: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224633b: lea    r15,[rbx+0x28]
    0x224633f: mov    rdi,r15
    0x2246342: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246347: lea    r13,[rbx+0x30]
    0x224634b: mov    rdi,r13
    0x224634e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246353: lea    rdi,[rbx+0x38]
    0x2246357: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224635c: pop    rbx
    0x224635d: pop    r12
    0x224635f: pop    r13
    0x2246361: pop    r14
    0x2246363: pop    r15
    0x2246365: ret
    0x2246366: mov    r12,rax
    0x2246369: mov    rdi,r13
    0x224636c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246371: jmp    2246376
    0x2246373: mov    r12,rax
    0x2246376: mov    rdi,r15
    0x2246379: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224637e: jmp    2246383
    0x2246380: mov    r12,rax
    0x2246383: mov    rdi,r14
    0x2246386: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224638b: jmp    2246390
    0x224638d: mov    r12,rax
    0x2246390: mov    rdi,rbx
    0x2246393: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2246398: mov    rdi,r12
    0x224639b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2246310);
}

// XP2 pending 0x22463a0
void Religion::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22463a0: mov    DWORD PTR [rdi+0x10],esi
    0x22463a3: ret
    */
    ::xp2::unimplemented(0x22463a0);
}

// XP2 pending 0x22463b0
void Religion::SetIsPantheon(bool pantheon) {
    /* XP2 assembly
    0x22463b0: mov    al,BYTE PTR [rdi+0x40]
    0x22463b3: and    al,0xfe
    0x22463b5: or     al,sil
    0x22463b8: mov    BYTE PTR [rdi+0x40],al
    0x22463bb: ret
    */
    ::xp2::unimplemented(0x22463b0);
}

// XP2 pending 0x22463c0
void Religion::SetIsRequiresCustomName(bool requiresCustomName) {
    /* XP2 assembly
    0x22463c0: mov    al,BYTE PTR [rdi+0x40]
    0x22463c3: add    sil,sil
    0x22463c6: and    al,0xfd
    0x22463c8: or     al,sil
    0x22463cb: mov    BYTE PTR [rdi+0x40],al
    0x22463ce: ret
    */
    ::xp2::unimplemented(0x22463c0);
}

// XP2 pending 0x227f970
// XP2 pending 0x227f9b0
void Religion::Destruct() {
    /* XP2 assembly
    0x227f970: push   rbx
    0x227f971: mov    rbx,rdi
    0x227f974: mov    rax,QWORD PTR [rip+0x189506d]        # 3b149e8 <vtable for GameCore::Definition::Religion+0xeda00>
    0x227f97b: add    rax,0x10
    0x227f97f: mov    QWORD PTR [rbx],rax
    0x227f982: lea    rdi,[rbx+0x38]
    0x227f986: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f98b: lea    rdi,[rbx+0x30]
    0x227f98f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f994: lea    rdi,[rbx+0x28]
    0x227f998: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f99d: lea    rdi,[rbx+0x20]
    0x227f9a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f9a6: mov    rdi,rbx
    0x227f9a9: pop    rbx
    0x227f9aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f9b0: push   rbx
    0x227f9b1: mov    rbx,rdi
    0x227f9b4: call   1efc520 <GameCore::Definition::Religion::~Religion()@plt>
    0x227f9b9: mov    rdi,rbx
    0x227f9bc: pop    rbx
    0x227f9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f970);
}

// XP2 pending 0x2289ea0
int32_t Religion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2289ea0: mov    eax,DWORD PTR [rdi+0x10]
    0x2289ea3: ret
    */
    ::xp2::unimplemented(0x2289ea0);
}

// XP2 pending 0x22fb990
void Religion::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fb990: mov    DWORD PTR [rdi+0x14],esi
    0x22fb993: ret
    */
    ::xp2::unimplemented(0x22fb990);
}

// XP2 pending 0x231dc90
void Religion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dc90: push   r14
    0x231dc92: push   rbx
    0x231dc93: push   rax
    0x231dc94: mov    r14,rsi
    0x231dc97: mov    rbx,rdi
    0x231dc9a: call   1eb4bc0 <GameCore::Definition::Religion::GetTypeName() const@plt>
    0x231dc9f: mov    rdi,rbx
    0x231dca2: mov    rsi,r14
    0x231dca5: mov    rdx,rax
    0x231dca8: add    rsp,0x8
    0x231dcac: pop    rbx
    0x231dcad: pop    r14
    0x231dcaf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231dc90);
}

} // namespace GameCore::Definition
