
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransition
// XP2 pending 0x222d0d0
GameCore::Definition::DiplomaticStateTransition::DiplomaticStateTransition() {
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
    throw "TODO: reconstruct 0x222d0d0";
}
// XP2 pending 0x227a980
GameCore::Definition::DiplomaticStateTransition::~DiplomaticStateTransition() {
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
    throw "TODO: reconstruct 0x227a980";
}
// XP2 pending 0x227a9c0
GameCore::Definition::DiplomaticStateTransition::~DiplomaticStateTransition() {
    /* XP2 assembly
    0x227a9c0: push   rbx
    0x227a9c1: mov    rbx,rdi
    0x227a9c4: call   1ee6250 <GameCore::Definition::DiplomaticStateTransition::~DiplomaticStateTransition()@plt>
    0x227a9c9: mov    rdi,rbx
    0x227a9cc: pop    rbx
    0x227a9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a9c0";
}
// XP2 pending 0x228c630
int32 GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228c630: mov    eax,DWORD PTR [rdi+0x10]
    0x228c633: ret
    */
    throw "TODO: reconstruct 0x228c630";
}
// XP2 pending 0x222d190
void GameCore::Definition::DiplomaticStateTransition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222d190: mov    DWORD PTR [rdi+0x10],esi
    0x222d193: ret
    */
    throw "TODO: reconstruct 0x222d190";
}
// XP2 pending 0x20971e0
uint32 GameCore::Definition::DiplomaticStateTransition::GetCollectionIndex() const {
    /* XP2 assembly
    0x20971e0: mov    eax,DWORD PTR [rdi+0x14]
    0x20971e3: ret
    */
    throw "TODO: reconstruct 0x20971e0";
}
// XP2 pending 0x22c01e0
void GameCore::Definition::DiplomaticStateTransition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c01e0: mov    DWORD PTR [rdi+0x14],esi
    0x22c01e3: ret
    */
    throw "TODO: reconstruct 0x22c01e0";
}
// XP2 pending 0x2096b50
const char * GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheck() const {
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
    throw "TODO: reconstruct 0x2096b50";
}
// XP2 pending 0x2096b80
uint32 GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheckHash() const {
    /* XP2 assembly
    0x2096b80: mov    eax,DWORD PTR [rdi+0x18]
    0x2096b83: ret
    */
    throw "TODO: reconstruct 0x2096b80";
}
// XP2 pending 0x21f37b0
void GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionCheck(const char * allowTransitionCheck) {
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
    throw "TODO: reconstruct 0x21f37b0";
}
// XP2 pending 0x2096b00
GameCore::Optional<int> GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMax() const {
    /* XP2 assembly
    0x2096b00: push   rbx
    0x2096b01: mov    rbx,rdi
    0x2096b04: add    rsi,0x24
    0x2096b08: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096b0d: mov    rax,rbx
    0x2096b10: pop    rbx
    0x2096b11: ret
    */
    throw "TODO: reconstruct 0x2096b00";
}
// XP2 pending 0x222d1a0
void GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax) {
    /* XP2 assembly
    0x222d1a0: add    rdi,0x24
    0x222d1a4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x222d1a0";
}
// XP2 pending 0x2096b20
GameCore::Optional<int> GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMin() const {
    /* XP2 assembly
    0x2096b20: push   rbx
    0x2096b21: mov    rbx,rdi
    0x2096b24: add    rsi,0x2c
    0x2096b28: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096b2d: mov    rax,rbx
    0x2096b30: pop    rbx
    0x2096b31: ret
    */
    throw "TODO: reconstruct 0x2096b20";
}
// XP2 pending 0x222d1b0
void GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin) {
    /* XP2 assembly
    0x222d1b0: add    rdi,0x2c
    0x222d1b4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x222d1b0";
}
// XP2 pending 0x21f3830
void GameCore::Definition::DiplomaticStateTransition::SetBaseState(const char * baseState) {
    /* XP2 assembly
    0x21f3830: add    rdi,0x48
    0x21f3834: test   rsi,rsi
    0x21f3837: je     21f383e
    0x21f3839: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f383e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f3830";
}
// XP2 pending 0x2096b90
const char * GameCore::Definition::DiplomaticStateTransition::GetOnTransitionAction() const {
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
    throw "TODO: reconstruct 0x2096b90";
}
// XP2 pending 0x2096bc0
uint32 GameCore::Definition::DiplomaticStateTransition::GetOnTransitionActionHash() const {
    /* XP2 assembly
    0x2096bc0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2096bc3: ret
    */
    throw "TODO: reconstruct 0x2096bc0";
}
// XP2 pending 0x21f3850
void GameCore::Definition::DiplomaticStateTransition::SetOnTransitionAction(const char * onTransitionAction) {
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
    throw "TODO: reconstruct 0x21f3850";
}
// XP2 pending 0x2096ac0
GameCore::Optional<int> GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMax() const {
    /* XP2 assembly
    0x2096ac0: push   rbx
    0x2096ac1: mov    rbx,rdi
    0x2096ac4: add    rsi,0x34
    0x2096ac8: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096acd: mov    rax,rbx
    0x2096ad0: pop    rbx
    0x2096ad1: ret
    */
    throw "TODO: reconstruct 0x2096ac0";
}
// XP2 pending 0x222d1c0
void GameCore::Definition::DiplomaticStateTransition::SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax) {
    /* XP2 assembly
    0x222d1c0: add    rdi,0x34
    0x222d1c4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x222d1c0";
}
// XP2 pending 0x2096ae0
GameCore::Optional<int> GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMin() const {
    /* XP2 assembly
    0x2096ae0: push   rbx
    0x2096ae1: mov    rbx,rdi
    0x2096ae4: add    rsi,0x3c
    0x2096ae8: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x2096aed: mov    rax,rbx
    0x2096af0: pop    rbx
    0x2096af1: ret
    */
    throw "TODO: reconstruct 0x2096ae0";
}
// XP2 pending 0x222d1d0
void GameCore::Definition::DiplomaticStateTransition::SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin) {
    /* XP2 assembly
    0x222d1d0: add    rdi,0x3c
    0x222d1d4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x222d1d0";
}
// XP2 pending 0x2096b40
int32 GameCore::Definition::DiplomaticStateTransition::GetThrottleTurns() const {
    /* XP2 assembly
    0x2096b40: mov    eax,DWORD PTR [rdi+0x20]
    0x2096b43: ret
    */
    throw "TODO: reconstruct 0x2096b40";
}
// XP2 pending 0x222d1e0
void GameCore::Definition::DiplomaticStateTransition::SetThrottleTurns(int32 throttleTurns) {
    /* XP2 assembly
    0x222d1e0: mov    DWORD PTR [rdi+0x20],esi
    0x222d1e3: ret
    */
    throw "TODO: reconstruct 0x222d1e0";
}
// XP2 pending 0x2096a90
const char * GameCore::Definition::DiplomaticStateTransition::GetTransitionState() const {
    /* XP2 assembly
    0x2096a90: add    rdi,0x50
    0x2096a94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2096a90";
}
// XP2 pending 0x21f38d0
void GameCore::Definition::DiplomaticStateTransition::SetTransitionState(const char * transitionState) {
    /* XP2 assembly
    0x21f38d0: add    rdi,0x50
    0x21f38d4: test   rsi,rsi
    0x21f38d7: je     21f38de
    0x21f38d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f38de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f38d0";
}
// XP2 pending 0x228ca00
void GameCore::Definition::DiplomaticStateTransition::SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference) {
    /* XP2 assembly
    0x228ca00: mov    QWORD PTR [rdi+0x78],rsi
    0x228ca04: ret
    */
    throw "TODO: reconstruct 0x228ca00";
}
// XP2 pending 0x2096aa0
const GameCore::Definition::DiplomaticState * GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const {
    /* XP2 assembly
    0x2096aa0: mov    rax,QWORD PTR [rdi+0x80]
    0x2096aa7: ret
    */
    throw "TODO: reconstruct 0x2096aa0";
}
// XP2 pending 0x228ca30
void GameCore::Definition::DiplomaticStateTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228ca30: mov    QWORD PTR [rdi+0x80],rsi
    0x228ca37: ret
    */
    throw "TODO: reconstruct 0x228ca30";
}
// XP2 pending 0x231b900
void GameCore::Definition::DiplomaticStateTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b900: ret
    */
    throw "TODO: reconstruct 0x231b900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder
// XP2 pending 0x228c9c0
const char * GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c9c0: lea    rax,[rip+0xbbcd57]        # 2e4971e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13afe>
    0x228c9c7: ret
    */
    throw "TODO: reconstruct 0x228c9c0";
}
// XP2 pending 0x228c9f0
void GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * baseStateReference) {
    /* XP2 assembly
    0x228c9f0: jmp    1ed2b30 <GameCore::Definition::DiplomaticStateTransition::SetBaseStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    throw "TODO: reconstruct 0x228c9f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionCollectionBuilder
// XP2 pending 0x21f38f0
GameCore::Definition::DiplomaticStateTransition * GameCore::Definition::DiplomaticStateTransitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f38f0: push   r15
    0x21f38f2: push   r14
    0x21f38f4: push   rbx
    0x21f38f5: sub    rsp,0x10
    0x21f38f9: mov    rbx,rdi
    0x21f38fc: mov    edi,0x88
    0x21f3901: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3906: mov    r14,rax
    0x21f3909: xorps  xmm0,xmm0
    0x21f390c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f3911: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f3916: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f391b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f3920: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f3925: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f392a: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f392f: movaps XMMWORD PTR [r14],xmm0
    0x21f3933: mov    QWORD PTR [r14+0x80],0x0
    0x21f393e: mov    rdi,r14
    0x21f3941: call   1f40d40 <GameCore::Definition::DiplomaticStateTransition::DiplomaticStateTransition()@plt>
    0x21f3946: mov    rax,QWORD PTR [rbx]
    0x21f3949: xor    esi,esi
    0x21f394b: mov    rdi,rbx
    0x21f394e: call   QWORD PTR [rax+0xf8]
    0x21f3954: mov    rdi,r14
    0x21f3957: mov    esi,eax
    0x21f3959: call   1ea3850 <GameCore::Definition::DiplomaticStateTransition::SetDatabaseRowId(int)@plt>
    0x21f395e: mov    rax,QWORD PTR [rbx]
    0x21f3961: mov    esi,0x1
    0x21f3966: mov    rdi,rbx
    0x21f3969: call   QWORD PTR [rax+0xd0]
    0x21f396f: cmp    eax,0x5
    0x21f3972: jne    21f397b
    0x21f3974: xor    esi,esi
    0x21f3976: mov    rdi,r14
    0x21f3979: jmp    21f3992
    0x21f397b: mov    rax,QWORD PTR [rbx]
    0x21f397e: mov    esi,0x1
    0x21f3983: mov    rdi,rbx
    0x21f3986: call   QWORD PTR [rax+0xe8]
    0x21f398c: mov    rdi,r14
    0x21f398f: mov    rsi,rax
    0x21f3992: call   1e8a9d0 <GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionCheck(char const*)@plt>
    0x21f3997: mov    rax,QWORD PTR [rbx]
    0x21f399a: mov    esi,0x2
    0x21f399f: mov    rdi,rbx
    0x21f39a2: call   QWORD PTR [rax+0xd0]
    0x21f39a8: cmp    eax,0x5
    0x21f39ab: jne    21f39c7
    0x21f39ad: mov    QWORD PTR [rsp],0x0
    0x21f39b5: lea    r15,[rsp+0x8]
    0x21f39ba: mov    rsi,rsp
    0x21f39bd: mov    rdi,r15
    0x21f39c0: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f39c5: jmp    21f39eb
    0x21f39c7: mov    rax,QWORD PTR [rbx]
    0x21f39ca: mov    esi,0x2
    0x21f39cf: mov    rdi,rbx
    0x21f39d2: call   QWORD PTR [rax+0xf8]
    0x21f39d8: mov    DWORD PTR [rsp],eax
    0x21f39db: lea    r15,[rsp+0x8]
    0x21f39e0: mov    rsi,rsp
    0x21f39e3: mov    rdi,r15
    0x21f39e6: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f39eb: mov    rdi,r14
    0x21f39ee: mov    rsi,r15
    0x21f39f1: call   1ee5460 <GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionMax(GameCore::Optional<int> const&)@plt>
    0x21f39f6: mov    rax,QWORD PTR [rbx]
    0x21f39f9: mov    esi,0x3
    0x21f39fe: mov    rdi,rbx
    0x21f3a01: call   QWORD PTR [rax+0xd0]
    0x21f3a07: cmp    eax,0x5
    0x21f3a0a: jne    21f3a26
    0x21f3a0c: mov    QWORD PTR [rsp],0x0
    0x21f3a14: lea    r15,[rsp+0x8]
    0x21f3a19: mov    rsi,rsp
    0x21f3a1c: mov    rdi,r15
    0x21f3a1f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f3a24: jmp    21f3a4a
    0x21f3a26: mov    rax,QWORD PTR [rbx]
    0x21f3a29: mov    esi,0x3
    0x21f3a2e: mov    rdi,rbx
    0x21f3a31: call   QWORD PTR [rax+0xf8]
    0x21f3a37: mov    DWORD PTR [rsp],eax
    0x21f3a3a: lea    r15,[rsp+0x8]
    0x21f3a3f: mov    rsi,rsp
    0x21f3a42: mov    rdi,r15
    0x21f3a45: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f3a4a: mov    rdi,r14
    0x21f3a4d: mov    rsi,r15
    0x21f3a50: call   1f41140 <GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionMin(GameCore::Optional<int> const&)@plt>
    0x21f3a55: mov    rax,QWORD PTR [rbx]
    0x21f3a58: mov    esi,0x4
    0x21f3a5d: mov    rdi,rbx
    0x21f3a60: call   QWORD PTR [rax+0xe8]
    0x21f3a66: mov    rdi,r14
    0x21f3a69: mov    rsi,rax
    0x21f3a6c: call   1eafbe0 <GameCore::Definition::DiplomaticStateTransition::SetBaseState(char const*)@plt>
    0x21f3a71: mov    rax,QWORD PTR [rbx]
    0x21f3a74: mov    esi,0x5
    0x21f3a79: mov    rdi,rbx
    0x21f3a7c: call   QWORD PTR [rax+0xd0]
    0x21f3a82: cmp    eax,0x5
    0x21f3a85: jne    21f3a8e
    0x21f3a87: xor    esi,esi
    0x21f3a89: mov    rdi,r14
    0x21f3a8c: jmp    21f3aa5
    0x21f3a8e: mov    rax,QWORD PTR [rbx]
    0x21f3a91: mov    esi,0x5
    0x21f3a96: mov    rdi,rbx
    0x21f3a99: call   QWORD PTR [rax+0xe8]
    0x21f3a9f: mov    rdi,r14
    0x21f3aa2: mov    rsi,rax
    0x21f3aa5: call   1eaa000 <GameCore::Definition::DiplomaticStateTransition::SetOnTransitionAction(char const*)@plt>
    0x21f3aaa: mov    rax,QWORD PTR [rbx]
    0x21f3aad: mov    esi,0x6
    0x21f3ab2: mov    rdi,rbx
    0x21f3ab5: call   QWORD PTR [rax+0xd0]
    0x21f3abb: cmp    eax,0x5
    0x21f3abe: jne    21f3ada
    0x21f3ac0: mov    QWORD PTR [rsp],0x0
    0x21f3ac8: lea    r15,[rsp+0x8]
    0x21f3acd: mov    rsi,rsp
    0x21f3ad0: mov    rdi,r15
    0x21f3ad3: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f3ad8: jmp    21f3afe
    0x21f3ada: mov    rax,QWORD PTR [rbx]
    0x21f3add: mov    esi,0x6
    0x21f3ae2: mov    rdi,rbx
    0x21f3ae5: call   QWORD PTR [rax+0xf8]
    0x21f3aeb: mov    DWORD PTR [rsp],eax
    0x21f3aee: lea    r15,[rsp+0x8]
    0x21f3af3: mov    rsi,rsp
    0x21f3af6: mov    rdi,r15
    0x21f3af9: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f3afe: mov    rdi,r14
    0x21f3b01: mov    rsi,r15
    0x21f3b04: call   1f9c3a0 <GameCore::Definition::DiplomaticStateTransition::SetRequireTransitionMax(GameCore::Optional<int> const&)@plt>
    0x21f3b09: mov    rax,QWORD PTR [rbx]
    0x21f3b0c: mov    esi,0x7
    0x21f3b11: mov    rdi,rbx
    0x21f3b14: call   QWORD PTR [rax+0xd0]
    0x21f3b1a: cmp    eax,0x5
    0x21f3b1d: jne    21f3b39
    0x21f3b1f: mov    QWORD PTR [rsp],0x0
    0x21f3b27: lea    r15,[rsp+0x8]
    0x21f3b2c: mov    rsi,rsp
    0x21f3b2f: mov    rdi,r15
    0x21f3b32: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f3b37: jmp    21f3b5d
    0x21f3b39: mov    rax,QWORD PTR [rbx]
    0x21f3b3c: mov    esi,0x7
    0x21f3b41: mov    rdi,rbx
    0x21f3b44: call   QWORD PTR [rax+0xf8]
    0x21f3b4a: mov    DWORD PTR [rsp],eax
    0x21f3b4d: lea    r15,[rsp+0x8]
    0x21f3b52: mov    rsi,rsp
    0x21f3b55: mov    rdi,r15
    0x21f3b58: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f3b5d: mov    rdi,r14
    0x21f3b60: mov    rsi,r15
    0x21f3b63: call   1e5c8f0 <GameCore::Definition::DiplomaticStateTransition::SetRequireTransitionMin(GameCore::Optional<int> const&)@plt>
    0x21f3b68: mov    rax,QWORD PTR [rbx]
    0x21f3b6b: mov    esi,0x8
    0x21f3b70: mov    rdi,rbx
    0x21f3b73: call   QWORD PTR [rax+0xf8]
    0x21f3b79: mov    rdi,r14
    0x21f3b7c: mov    esi,eax
    0x21f3b7e: call   1f3fe30 <GameCore::Definition::DiplomaticStateTransition::SetThrottleTurns(int)@plt>
    0x21f3b83: mov    rax,QWORD PTR [rbx]
    0x21f3b86: mov    esi,0x9
    0x21f3b8b: mov    rdi,rbx
    0x21f3b8e: call   QWORD PTR [rax+0xe8]
    0x21f3b94: mov    rdi,r14
    0x21f3b97: mov    rsi,rax
    0x21f3b9a: call   1eb5210 <GameCore::Definition::DiplomaticStateTransition::SetTransitionState(char const*)@plt>
    0x21f3b9f: mov    rax,r14
    0x21f3ba2: add    rsp,0x10
    0x21f3ba6: pop    rbx
    0x21f3ba7: pop    r14
    0x21f3ba9: pop    r15
    0x21f3bab: ret
    0x21f3bac: mov    rbx,rax
    0x21f3baf: mov    rdi,r14
    0x21f3bb2: call   1e79f60 <operator delete(void*)@plt>
    0x21f3bb7: mov    rdi,rbx
    0x21f3bba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f38f0";
}
// XP2 pending 0x21f3bc0
const char * GameCore::Definition::DiplomaticStateTransitionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3bc0: lea    rax,[rip+0xc457e6]        # 2e393ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x378d>
    0x21f3bc7: ret
    */
    throw "TODO: reconstruct 0x21f3bc0";
}
// XP2 pending 0x21f3bd0
const char * GameCore::Definition::DiplomaticStateTransitionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3bd0: lea    rax,[rip+0xc45806]        # 2e393dd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x37bd>
    0x21f3bd7: ret
    */
    throw "TODO: reconstruct 0x21f3bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder
// XP2 pending 0x228ca10
const char * GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ca10: lea    rax,[rip+0xbbcdaf]        # 2e497c6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13ba6>
    0x228ca17: ret
    */
    throw "TODO: reconstruct 0x228ca10";
}
// XP2 pending 0x228ca20
void GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228ca20: jmp    1e0b990 <GameCore::Definition::DiplomaticStateTransition::SetTransitionStateReference(GameCore::Definition::DiplomaticState const*)@plt>
    */
    throw "TODO: reconstruct 0x228ca20";
}
#endif // XP2 scaffold
