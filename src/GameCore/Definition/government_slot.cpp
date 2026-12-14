#include "GameCore/Definition/government_slot.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x21faf30: push   r14
    0x21faf32: push   rbx
    0x21faf33: push   rax
    0x21faf34: mov    rbx,rsi
    0x21faf37: mov    r14,rdi
    0x21faf3a: lea    rdi,[r14+0x20]
    0x21faf3e: test   rbx,rbx
    0x21faf41: je     21faf55
    0x21faf43: mov    rsi,rbx
    0x21faf46: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21faf4b: mov    rdi,rbx
    0x21faf4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21faf53: jmp    21faf5c
    0x21faf55: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21faf5a: xor    eax,eax
    0x21faf5c: mov    DWORD PTR [r14+0x18],eax
    0x21faf60: add    rsp,0x8
    0x21faf64: pop    rbx
    0x21faf65: pop    r14
    0x21faf67: ret
    */
    ::xp2::unimplemented(0x21faf30);
}

// XP2 pending 0x21faf70
void GovernmentSlot::SetName(const char * name) {
    /* XP2 assembly
    0x21faf70: add    rdi,0x28
    0x21faf74: test   rsi,rsi
    0x21faf77: je     21faf7e
    0x21faf79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21faf7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21faf70);
}

// XP2 pending 0x2236350
void GovernmentSlot::Construct() {
    /* XP2 assembly
    0x2236350: push   r15
    0x2236352: push   r14
    0x2236354: push   rbx
    0x2236355: mov    rbx,rdi
    0x2236358: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223635d: mov    rax,QWORD PTR [rip+0x18d8a1c]        # 3b0ed80 <vtable for GameCore::Definition::GovernmentSlot+0xe9ad8>
    0x2236364: add    rax,0x10
    0x2236368: mov    QWORD PTR [rbx],rax
    0x223636b: lea    r14,[rbx+0x20]
    0x223636f: mov    rdi,r14
    0x2236372: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236377: lea    rdi,[rbx+0x28]
    0x223637b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236380: pop    rbx
    0x2236381: pop    r14
    0x2236383: pop    r15
    0x2236385: ret
    0x2236386: mov    r15,rax
    0x2236389: mov    rdi,r14
    0x223638c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236391: jmp    2236396
    0x2236393: mov    r15,rax
    0x2236396: mov    rdi,rbx
    0x2236399: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223639e: mov    rdi,r15
    0x22363a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2236350);
}

// XP2 pending 0x22363b0
void GovernmentSlot::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22363b0: mov    DWORD PTR [rdi+0x10],esi
    0x22363b3: ret
    */
    ::xp2::unimplemented(0x22363b0);
}

// XP2 pending 0x22363c0
void GovernmentSlot::SetIsAllowsAnyPolicy(bool allowsAnyPolicy) {
    /* XP2 assembly
    0x22363c0: mov    al,BYTE PTR [rdi+0x30]
    0x22363c3: and    al,0xfe
    0x22363c5: or     al,sil
    0x22363c8: mov    BYTE PTR [rdi+0x30],al
    0x22363cb: ret
    */
    ::xp2::unimplemented(0x22363c0);
}

// XP2 pending 0x227c600
// XP2 pending 0x227c630
void GovernmentSlot::Destruct() {
    /* XP2 assembly
    0x227c600: push   rbx
    0x227c601: mov    rbx,rdi
    0x227c604: mov    rax,QWORD PTR [rip+0x1892775]        # 3b0ed80 <vtable for GameCore::Definition::GovernmentSlot+0xe9ad8>
    0x227c60b: add    rax,0x10
    0x227c60f: mov    QWORD PTR [rbx],rax
    0x227c612: lea    rdi,[rbx+0x28]
    0x227c616: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c61b: lea    rdi,[rbx+0x20]
    0x227c61f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c624: mov    rdi,rbx
    0x227c627: pop    rbx
    0x227c628: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c630: push   rbx
    0x227c631: mov    rbx,rdi
    0x227c634: call   1f02f40 <GameCore::Definition::GovernmentSlot::~GovernmentSlot()@plt>
    0x227c639: mov    rdi,rbx
    0x227c63c: pop    rbx
    0x227c63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c600);
}

// XP2 pending 0x2294ee0
int32_t GovernmentSlot::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294ee0: mov    eax,DWORD PTR [rdi+0x10]
    0x2294ee3: ret
    */
    ::xp2::unimplemented(0x2294ee0);
}

// XP2 pending 0x22d3030
void GovernmentSlot::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d3030: mov    DWORD PTR [rdi+0x14],esi
    0x22d3033: ret
    */
    ::xp2::unimplemented(0x22d3030);
}

// XP2 pending 0x231c430
void GovernmentSlot::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c430: push   r14
    0x231c432: push   rbx
    0x231c433: push   rax
    0x231c434: mov    r14,rsi
    0x231c437: mov    rbx,rdi
    0x231c43a: call   1f535f0 <GameCore::Definition::GovernmentSlot::GetTypeName() const@plt>
    0x231c43f: mov    rdi,rbx
    0x231c442: mov    rsi,r14
    0x231c445: mov    rdx,rax
    0x231c448: add    rsp,0x8
    0x231c44c: pop    rbx
    0x231c44d: pop    r14
    0x231c44f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c430);
}

// XP2 pending 0x29c6000
const char * GovernmentSlot::GetName() const {
    /* XP2 assembly
    0x29c6000: add    rdi,0x28
    0x29c6004: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x29c6000);
}

} // namespace GameCore::Definition
