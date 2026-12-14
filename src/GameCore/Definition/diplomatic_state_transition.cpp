#include "GameCore/Definition/diplomatic_state_transition.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2096a90
const char * DiplomaticStateTransition::GetTransitionState() const {
    /* XP2 assembly
    0x2096a90: add    rdi,0x50
    0x2096a94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2096a90);
}

// XP2 pending 0x2096aa0
const GameCore::Definition::DiplomaticState * DiplomaticStateTransition::GetTransitionStateReference() const {
    /* XP2 assembly
    0x2096aa0: mov    rax,QWORD PTR [rdi+0x80]
    0x2096aa7: ret
    */
    ::xp2::unimplemented(0x2096aa0);
}

// XP2 pending 0x2096ac0
::xp2::Type<"GameCore::Optional<int>"> DiplomaticStateTransition::GetRequireTransitionMax() const {
    /* XP2 assembly
    0x2096ac0: push   rbx
    0x2096ac1: mov    rbx,rdi
    0x2096ac4: add    rsi,0x34
    0x2096ac8: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096acd: mov    rax,rbx
    0x2096ad0: pop    rbx
    0x2096ad1: ret
    */
    ::xp2::unimplemented(0x2096ac0);
}

// XP2 pending 0x2096ae0
::xp2::Type<"GameCore::Optional<int>"> DiplomaticStateTransition::GetRequireTransitionMin() const {
    /* XP2 assembly
    0x2096ae0: push   rbx
    0x2096ae1: mov    rbx,rdi
    0x2096ae4: add    rsi,0x3c
    0x2096ae8: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096aed: mov    rax,rbx
    0x2096af0: pop    rbx
    0x2096af1: ret
    */
    ::xp2::unimplemented(0x2096ae0);
}

// XP2 pending 0x2096b00
::xp2::Type<"GameCore::Optional<int>"> DiplomaticStateTransition::GetAllowTransitionMax() const {
    /* XP2 assembly
    0x2096b00: push   rbx
    0x2096b01: mov    rbx,rdi
    0x2096b04: add    rsi,0x24
    0x2096b08: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096b0d: mov    rax,rbx
    0x2096b10: pop    rbx
    0x2096b11: ret
    */
    ::xp2::unimplemented(0x2096b00);
}

// XP2 pending 0x2096b20
::xp2::Type<"GameCore::Optional<int>"> DiplomaticStateTransition::GetAllowTransitionMin() const {
    /* XP2 assembly
    0x2096b20: push   rbx
    0x2096b21: mov    rbx,rdi
    0x2096b24: add    rsi,0x2c
    0x2096b28: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096b2d: mov    rax,rbx
    0x2096b30: pop    rbx
    0x2096b31: ret
    */
    ::xp2::unimplemented(0x2096b20);
}

// XP2 pending 0x2096b40
int32_t DiplomaticStateTransition::GetThrottleTurns() const {
    /* XP2 assembly
    0x2096b40: mov    eax,DWORD PTR [rdi+0x20]
    0x2096b43: ret
    */
    ::xp2::unimplemented(0x2096b40);
}

// XP2 pending 0x2096b50
const char * DiplomaticStateTransition::GetAllowTransitionCheck() const {
    /* XP2 assembly
    0x2096b50: push   rbx
    0x2096b51: mov    rbx,rdi
    0x2096b54: add    rbx,0x58
    0x2096b58: mov    rdi,rbx
    0x2096b5b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2096b60: test   al,al
    0x2096b62: je     2096b75
    0x2096b64: mov    rdi,rbx
    0x2096b67: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2096b6c: mov    rdi,rax
    0x2096b6f: pop    rbx
    0x2096b70: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2096b75: xor    eax,eax
    0x2096b77: pop    rbx
    0x2096b78: ret
    */
    ::xp2::unimplemented(0x2096b50);
}

// XP2 pending 0x2096b80
uint32_t DiplomaticStateTransition::GetAllowTransitionCheckHash() const {
    /* XP2 assembly
    0x2096b80: mov    eax,DWORD PTR [rdi+0x18]
    0x2096b83: ret
    */
    ::xp2::unimplemented(0x2096b80);
}

// XP2 pending 0x2096b90
const char * DiplomaticStateTransition::GetOnTransitionAction() const {
    /* XP2 assembly
    0x2096b90: push   rbx
    0x2096b91: mov    rbx,rdi
    0x2096b94: add    rbx,0x68
    0x2096b98: mov    rdi,rbx
    0x2096b9b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2096ba0: test   al,al
    0x2096ba2: je     2096bb5
    0x2096ba4: mov    rdi,rbx
    0x2096ba7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2096bac: mov    rdi,rax
    0x2096baf: pop    rbx
    0x2096bb0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2096bb5: xor    eax,eax
    0x2096bb7: pop    rbx
    0x2096bb8: ret
    */
    ::xp2::unimplemented(0x2096b90);
}

// XP2 pending 0x2096bc0
uint32_t DiplomaticStateTransition::GetOnTransitionActionHash() const {
    /* XP2 assembly
    0x2096bc0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2096bc3: ret
    */
    ::xp2::unimplemented(0x2096bc0);
}

// XP2 pending 0x20971e0
uint32_t DiplomaticStateTransition::GetCollectionIndex() const {
    /* XP2 assembly
    0x20971e0: mov    eax,DWORD PTR [rdi+0x14]
    0x20971e3: ret
    */
    ::xp2::unimplemented(0x20971e0);
}

// XP2 pending 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char * allowTransitionCheck) {
    /* XP2 assembly
    0x21f37b0: push   r15
    0x21f37b2: push   r14
    0x21f37b4: push   rbx
    0x21f37b5: sub    rsp,0x10
    0x21f37b9: mov    rbx,rsi
    0x21f37bc: mov    r14,rdi
    0x21f37bf: test   rbx,rbx
    0x21f37c2: je     21f37f4
    0x21f37c4: lea    r15,[rsp+0x8]
    0x21f37c9: mov    rdi,r15
    0x21f37cc: mov    rsi,rbx
    0x21f37cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f37d4: lea    rdi,[r14+0x58]
    0x21f37d8: mov    rsi,r15
    0x21f37db: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f37e0: lea    rdi,[rsp+0x8]
    0x21f37e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f37ea: mov    rdi,rbx
    0x21f37ed: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f37f2: jmp    21f37ff
    0x21f37f4: lea    rdi,[r14+0x58]
    0x21f37f8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f37fd: xor    eax,eax
    0x21f37ff: mov    DWORD PTR [r14+0x18],eax
    0x21f3803: add    rsp,0x10
    0x21f3807: pop    rbx
    0x21f3808: pop    r14
    0x21f380a: pop    r15
    0x21f380c: ret
    0x21f380d: mov    rbx,rax
    0x21f3810: lea    rdi,[rsp+0x8]
    0x21f3815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f381a: mov    rdi,rbx
    0x21f381d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f37b0);
}

// XP2 pending 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char * baseState) {
    /* XP2 assembly
    0x21f3830: add    rdi,0x48
    0x21f3834: test   rsi,rsi
    0x21f3837: je     21f383e
    0x21f3839: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f383e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f3830);
}

// XP2 pending 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char * onTransitionAction) {
    /* XP2 assembly
    0x21f3850: push   r15
    0x21f3852: push   r14
    0x21f3854: push   rbx
    0x21f3855: sub    rsp,0x10
    0x21f3859: mov    rbx,rsi
    0x21f385c: mov    r14,rdi
    0x21f385f: test   rbx,rbx
    0x21f3862: je     21f3894
    0x21f3864: lea    r15,[rsp+0x8]
    0x21f3869: mov    rdi,r15
    0x21f386c: mov    rsi,rbx
    0x21f386f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f3874: lea    rdi,[r14+0x68]
    0x21f3878: mov    rsi,r15
    0x21f387b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f3880: lea    rdi,[rsp+0x8]
    0x21f3885: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f388a: mov    rdi,rbx
    0x21f388d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3892: jmp    21f389f
    0x21f3894: lea    rdi,[r14+0x68]
    0x21f3898: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f389d: xor    eax,eax
    0x21f389f: mov    DWORD PTR [r14+0x1c],eax
    0x21f38a3: add    rsp,0x10
    0x21f38a7: pop    rbx
    0x21f38a8: pop    r14
    0x21f38aa: pop    r15
    0x21f38ac: ret
    0x21f38ad: mov    rbx,rax
    0x21f38b0: lea    rdi,[rsp+0x8]
    0x21f38b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f38ba: mov    rdi,rbx
    0x21f38bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f3850);
}

// XP2 pending 0x21f38d0
void DiplomaticStateTransition::SetTransitionState(const char * transitionState) {
    /* XP2 assembly
    0x21f38d0: add    rdi,0x50
    0x21f38d4: test   rsi,rsi
    0x21f38d7: je     21f38de
    0x21f38d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f38de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f38d0);
}

// XP2 pending 0x222d0d0
void DiplomaticStateTransition::Construct() {
    /* XP2 assembly
    0x222d0d0: push   r15
    0x222d0d2: push   r14
    0x222d0d4: push   r13
    0x222d0d6: push   r12
    0x222d0d8: push   rbx
    0x222d0d9: mov    rbx,rdi
    0x222d0dc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222d0e1: mov    rax,QWORD PTR [rip+0x18e73c0]        # 3b144a8 <vtable for GameCore::Definition::DiplomaticStateTransition+0xefe40>
    0x222d0e8: add    rax,0x10
    0x222d0ec: mov    QWORD PTR [rbx],rax
    0x222d0ef: lea    rdi,[rbx+0x24]
    0x222d0f3: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222d0f8: lea    rdi,[rbx+0x2c]
    0x222d0fc: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222d101: lea    rdi,[rbx+0x34]
    0x222d105: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222d10a: lea    rdi,[rbx+0x3c]
    0x222d10e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222d113: lea    r14,[rbx+0x48]
    0x222d117: mov    rdi,r14
    0x222d11a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d11f: lea    r15,[rbx+0x50]
    0x222d123: mov    rdi,r15
    0x222d126: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d12b: lea    r13,[rbx+0x58]
    0x222d12f: mov    rdi,r13
    0x222d132: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222d137: lea    rdi,[rbx+0x68]
    0x222d13b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222d140: pop    rbx
    0x222d141: pop    r12
    0x222d143: pop    r13
    0x222d145: pop    r14
    0x222d147: pop    r15
    0x222d149: ret
    0x222d14a: mov    r12,rax
    0x222d14d: mov    rdi,r13
    0x222d150: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222d155: jmp    222d15a
    0x222d157: mov    r12,rax
    0x222d15a: mov    rdi,r15
    0x222d15d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222d162: jmp    222d167
    0x222d164: mov    r12,rax
    0x222d167: mov    rdi,r14
    0x222d16a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222d16f: jmp    222d174
    0x222d171: mov    r12,rax
    0x222d174: mov    rdi,rbx
    0x222d177: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222d17c: mov    rdi,r12
    0x222d17f: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222d0d0);
}

// XP2 pending 0x222d190
void DiplomaticStateTransition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222d190: mov    DWORD PTR [rdi+0x10],esi
    0x222d193: ret
    */
    ::xp2::unimplemented(0x222d190);
}

// XP2 pending 0x222d1a0
void DiplomaticStateTransition::SetAllowTransitionMax(const ::xp2::Type<"GameCore::Optional<int>"> & allowTransitionMax) {
    /* XP2 assembly
    0x222d1a0: add    rdi,0x24
    0x222d1a4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x222d1a0);
}

// XP2 pending 0x222d1b0
void DiplomaticStateTransition::SetAllowTransitionMin(const ::xp2::Type<"GameCore::Optional<int>"> & allowTransitionMin) {
    /* XP2 assembly
    0x222d1b0: add    rdi,0x2c
    0x222d1b4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x222d1b0);
}

// XP2 pending 0x222d1c0
void DiplomaticStateTransition::SetRequireTransitionMax(const ::xp2::Type<"GameCore::Optional<int>"> & requireTransitionMax) {
    /* XP2 assembly
    0x222d1c0: add    rdi,0x34
    0x222d1c4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x222d1c0);
}

// XP2 pending 0x222d1d0
void DiplomaticStateTransition::SetRequireTransitionMin(const ::xp2::Type<"GameCore::Optional<int>"> & requireTransitionMin) {
    /* XP2 assembly
    0x222d1d0: add    rdi,0x3c
    0x222d1d4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x222d1d0);
}

// XP2 pending 0x222d1e0
void DiplomaticStateTransition::SetThrottleTurns(int32_t throttleTurns) {
    /* XP2 assembly
    0x222d1e0: mov    DWORD PTR [rdi+0x20],esi
    0x222d1e3: ret
    */
    ::xp2::unimplemented(0x222d1e0);
}

// XP2 pending 0x227a980
// XP2 pending 0x227a9c0
void DiplomaticStateTransition::Destruct() {
    /* XP2 assembly
    0x227a980: push   rbx
    0x227a981: mov    rbx,rdi
    0x227a984: mov    rax,QWORD PTR [rip+0x1899b1d]        # 3b144a8 <vtable for GameCore::Definition::DiplomaticStateTransition+0xefe40>
    0x227a98b: add    rax,0x10
    0x227a98f: mov    QWORD PTR [rbx],rax
    0x227a992: lea    rdi,[rbx+0x68]
    0x227a996: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a99b: lea    rdi,[rbx+0x58]
    0x227a99f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a9a4: lea    rdi,[rbx+0x50]
    0x227a9a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a9ad: lea    rdi,[rbx+0x48]
    0x227a9b1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a9b6: mov    rdi,rbx
    0x227a9b9: pop    rbx
    0x227a9ba: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a9c0: push   rbx
    0x227a9c1: mov    rbx,rdi
    0x227a9c4: call   1ee6250 <GameCore::Definition::DiplomaticStateTransition::~DiplomaticStateTransition()@plt>
    0x227a9c9: mov    rdi,rbx
    0x227a9cc: pop    rbx
    0x227a9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a980);
}

// XP2 pending 0x228c630
int32_t DiplomaticStateTransition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228c630: mov    eax,DWORD PTR [rdi+0x10]
    0x228c633: ret
    */
    ::xp2::unimplemented(0x228c630);
}

// XP2 pending 0x228ca00
void DiplomaticStateTransition::SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference) {
    /* XP2 assembly
    0x228ca00: mov    QWORD PTR [rdi+0x78],rsi
    0x228ca04: ret
    */
    ::xp2::unimplemented(0x228ca00);
}

// XP2 pending 0x228ca30
void DiplomaticStateTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228ca30: mov    QWORD PTR [rdi+0x80],rsi
    0x228ca37: ret
    */
    ::xp2::unimplemented(0x228ca30);
}

// XP2 pending 0x22c01e0
void DiplomaticStateTransition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c01e0: mov    DWORD PTR [rdi+0x14],esi
    0x22c01e3: ret
    */
    ::xp2::unimplemented(0x22c01e0);
}

// XP2 pending 0x231b900
void DiplomaticStateTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b900: ret
    */
    ::xp2::unimplemented(0x231b900);
}

} // namespace GameCore::Definition
