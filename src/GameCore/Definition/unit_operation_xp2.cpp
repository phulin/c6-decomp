#include "GameCore/Definition/unit_operation_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221d820
void UnitOperation_XP2::SetOperationType(const char * operationType) {
    /* XP2 assembly
    0x221d820: push   r14
    0x221d822: push   rbx
    0x221d823: push   rax
    0x221d824: mov    rbx,rsi
    0x221d827: mov    r14,rdi
    0x221d82a: lea    rdi,[r14+0x20]
    0x221d82e: test   rbx,rbx
    0x221d831: je     221d845
    0x221d833: mov    rsi,rbx
    0x221d836: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d83b: mov    rdi,rbx
    0x221d83e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221d843: jmp    221d84c
    0x221d845: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221d84a: xor    eax,eax
    0x221d84c: mov    DWORD PTR [r14+0x18],eax
    0x221d850: add    rsp,0x8
    0x221d854: pop    rbx
    0x221d855: pop    r14
    0x221d857: ret
    */
    ::xp2::unimplemented(0x221d820);
}

// XP2 pending 0x2276150
void UnitOperation_XP2::Construct() {
    /* XP2 assembly
    0x2276150: push   r14
    0x2276152: push   rbx
    0x2276153: push   rax
    0x2276154: mov    rbx,rdi
    0x2276157: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227615c: mov    rax,QWORD PTR [rip+0x18a03dd]        # 3b16540 <vtable for GameCore::Definition::UnitOperation_XP2+0xee558>
    0x2276163: add    rax,0x10
    0x2276167: mov    QWORD PTR [rbx],rax
    0x227616a: lea    rdi,[rbx+0x20]
    0x227616e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276173: add    rsp,0x8
    0x2276177: pop    rbx
    0x2276178: pop    r14
    0x227617a: ret
    0x227617b: mov    r14,rax
    0x227617e: mov    rdi,rbx
    0x2276181: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276186: mov    rdi,r14
    0x2276189: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2276150);
}

// XP2 pending 0x2276190
void UnitOperation_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2276190: mov    DWORD PTR [rdi+0x10],esi
    0x2276193: ret
    */
    ::xp2::unimplemented(0x2276190);
}

// XP2 pending 0x22761a0
void UnitOperation_XP2::SetCO2Production(int32_t cO2Production) {
    /* XP2 assembly
    0x22761a0: mov    DWORD PTR [rdi+0x1c],esi
    0x22761a3: ret
    */
    ::xp2::unimplemented(0x22761a0);
}

// XP2 pending 0x22761b0
void UnitOperation_XP2::SetIsIsDisabled(bool isDisabled) {
    /* XP2 assembly
    0x22761b0: mov    al,BYTE PTR [rdi+0x28]
    0x22761b3: and    al,0xfe
    0x22761b5: or     al,sil
    0x22761b8: mov    BYTE PTR [rdi+0x28],al
    0x22761bb: ret
    */
    ::xp2::unimplemented(0x22761b0);
}

// XP2 pending 0x2281790
// XP2 pending 0x22817c0
void UnitOperation_XP2::Destruct() {
    /* XP2 assembly
    0x2281790: push   rbx
    0x2281791: mov    rbx,rdi
    0x2281794: mov    rax,QWORD PTR [rip+0x1894da5]        # 3b16540 <vtable for GameCore::Definition::UnitOperation_XP2+0xee558>
    0x228179b: add    rax,0x10
    0x228179f: mov    QWORD PTR [rbx],rax
    0x22817a2: lea    rdi,[rbx+0x20]
    0x22817a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22817ab: mov    rdi,rbx
    0x22817ae: pop    rbx
    0x22817af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22817c0: push   rbx
    0x22817c1: mov    rbx,rdi
    0x22817c4: call   1eb15c0 <GameCore::Definition::UnitOperation_XP2::~UnitOperation_XP2()@plt>
    0x22817c9: mov    rdi,rbx
    0x22817cc: pop    rbx
    0x22817cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281790);
}

// XP2 pending 0x23146e0
void UnitOperation_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23146e0: mov    DWORD PTR [rdi+0x14],esi
    0x23146e3: ret
    */
    ::xp2::unimplemented(0x23146e0);
}

// XP2 pending 0x2314c10
uint32_t UnitOperation_XP2::GetTypeHash() const {
    /* XP2 assembly
    0x2314c10: mov    eax,DWORD PTR [rdi+0x18]
    0x2314c13: ret
    */
    ::xp2::unimplemented(0x2314c10);
}

// XP2 pending 0x231f060
void UnitOperation_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f060: push   r14
    0x231f062: push   rbx
    0x231f063: push   rax
    0x231f064: mov    r14,rsi
    0x231f067: mov    rbx,rdi
    0x231f06a: call   1f3c000 <GameCore::Definition::UnitOperation_XP2::GetTypeName() const@plt>
    0x231f06f: mov    rdi,rbx
    0x231f072: mov    rsi,r14
    0x231f075: mov    rdx,rax
    0x231f078: add    rsp,0x8
    0x231f07c: pop    rbx
    0x231f07d: pop    r14
    0x231f07f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f060);
}

// XP2 pending 0x231f090
const char * UnitOperation_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231f090: add    rdi,0x20
    0x231f094: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231f090);
}

// XP2 pending 0x2d99a30
int32_t UnitOperation_XP2::GetCO2Production() const {
    /* XP2 assembly
    0x2d99a30: mov    eax,DWORD PTR [rdi+0x1c]
    0x2d99a33: ret
    */
    ::xp2::unimplemented(0x2d99a30);
}

} // namespace GameCore::Definition
