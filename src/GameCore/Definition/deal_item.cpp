#include "GameCore/Definition/deal_item.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f1b50
void DealItem::SetDealItemType(const char * dealItemType) {
    /* XP2 assembly
    0x21f1b50: push   r14
    0x21f1b52: push   rbx
    0x21f1b53: push   rax
    0x21f1b54: mov    rbx,rsi
    0x21f1b57: mov    r14,rdi
    0x21f1b5a: lea    rdi,[r14+0x20]
    0x21f1b5e: test   rbx,rbx
    0x21f1b61: je     21f1b75
    0x21f1b63: mov    rsi,rbx
    0x21f1b66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1b6b: mov    rdi,rbx
    0x21f1b6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f1b73: jmp    21f1b7c
    0x21f1b75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f1b7a: xor    eax,eax
    0x21f1b7c: mov    DWORD PTR [r14+0x18],eax
    0x21f1b80: add    rsp,0x8
    0x21f1b84: pop    rbx
    0x21f1b85: pop    r14
    0x21f1b87: ret
    */
    ::xp2::unimplemented(0x21f1b50);
}

// XP2 pending 0x21f1b90
void DealItem::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f1b90: add    rdi,0x28
    0x21f1b94: test   rsi,rsi
    0x21f1b97: je     21f1b9e
    0x21f1b99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1b9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f1b90);
}

// XP2 pending 0x21f1bb0
void DealItem::SetName(const char * name) {
    /* XP2 assembly
    0x21f1bb0: add    rdi,0x30
    0x21f1bb4: test   rsi,rsi
    0x21f1bb7: je     21f1bbe
    0x21f1bb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1bbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f1bb0);
}

// XP2 pending 0x222b520
void DealItem::Construct() {
    /* XP2 assembly
    0x222b520: push   r15
    0x222b522: push   r14
    0x222b524: push   r12
    0x222b526: push   rbx
    0x222b527: push   rax
    0x222b528: mov    rbx,rdi
    0x222b52b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b530: mov    rax,QWORD PTR [rip+0x18e84a9]        # 3b139e0 <vtable for GameCore::Definition::DealItem+0xef638>
    0x222b537: add    rax,0x10
    0x222b53b: mov    QWORD PTR [rbx],rax
    0x222b53e: lea    r14,[rbx+0x20]
    0x222b542: mov    rdi,r14
    0x222b545: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b54a: lea    r12,[rbx+0x28]
    0x222b54e: mov    rdi,r12
    0x222b551: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b556: lea    rdi,[rbx+0x30]
    0x222b55a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b55f: add    rsp,0x8
    0x222b563: pop    rbx
    0x222b564: pop    r12
    0x222b566: pop    r14
    0x222b568: pop    r15
    0x222b56a: ret
    0x222b56b: mov    r15,rax
    0x222b56e: mov    rdi,r12
    0x222b571: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b576: jmp    222b57b
    0x222b578: mov    r15,rax
    0x222b57b: mov    rdi,r14
    0x222b57e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b583: jmp    222b588
    0x222b585: mov    r15,rax
    0x222b588: mov    rdi,rbx
    0x222b58b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b590: mov    rdi,r15
    0x222b593: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222b520);
}

// XP2 pending 0x222b5a0
void DealItem::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b5a0: mov    DWORD PTR [rdi+0x10],esi
    0x222b5a3: ret
    */
    ::xp2::unimplemented(0x222b5a0);
}

// XP2 pending 0x222b5b0
void DealItem::SetIsAllowDurationTrade(bool allowDurationTrade) {
    /* XP2 assembly
    0x222b5b0: mov    al,BYTE PTR [rdi+0x38]
    0x222b5b3: and    al,0xfe
    0x222b5b5: or     al,sil
    0x222b5b8: mov    BYTE PTR [rdi+0x38],al
    0x222b5bb: ret
    */
    ::xp2::unimplemented(0x222b5b0);
}

// XP2 pending 0x227a470
// XP2 pending 0x227a4b0
void DealItem::Destruct() {
    /* XP2 assembly
    0x227a470: push   rbx
    0x227a471: mov    rbx,rdi
    0x227a474: mov    rax,QWORD PTR [rip+0x1899565]        # 3b139e0 <vtable for GameCore::Definition::DealItem+0xef638>
    0x227a47b: add    rax,0x10
    0x227a47f: mov    QWORD PTR [rbx],rax
    0x227a482: lea    rdi,[rbx+0x30]
    0x227a486: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a48b: lea    rdi,[rbx+0x28]
    0x227a48f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a494: lea    rdi,[rbx+0x20]
    0x227a498: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a49d: mov    rdi,rbx
    0x227a4a0: pop    rbx
    0x227a4a1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a4b0: push   rbx
    0x227a4b1: mov    rbx,rdi
    0x227a4b4: call   1fa32d0 <GameCore::Definition::DealItem::~DealItem()@plt>
    0x227a4b9: mov    rdi,rbx
    0x227a4bc: pop    rbx
    0x227a4bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a470);
}

// XP2 pending 0x22bb2c0
void DealItem::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bb2c0: mov    DWORD PTR [rdi+0x14],esi
    0x22bb2c3: ret
    */
    ::xp2::unimplemented(0x22bb2c0);
}

// XP2 pending 0x231b600
void DealItem::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b600: push   r14
    0x231b602: push   rbx
    0x231b603: push   rax
    0x231b604: mov    r14,rsi
    0x231b607: mov    rbx,rdi
    0x231b60a: call   1f9c810 <GameCore::Definition::DealItem::GetTypeName() const@plt>
    0x231b60f: mov    rdi,rbx
    0x231b612: mov    rsi,r14
    0x231b615: mov    rdx,rax
    0x231b618: add    rsp,0x8
    0x231b61c: pop    rbx
    0x231b61d: pop    r14
    0x231b61f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b600);
}

// XP2 pending 0x231b630
const char * DealItem::GetTypeName() const {
    /* XP2 assembly
    0x231b630: add    rdi,0x20
    0x231b634: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b630);
}

// XP2 pending 0x2c85330
const char * DealItem::GetName() const {
    /* XP2 assembly
    0x2c85330: add    rdi,0x30
    0x2c85334: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2c85330);
}

} // namespace GameCore::Definition
