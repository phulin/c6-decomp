
#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentSlot
// XP2 pending 0x2236350
GameCore::Definition::GovernmentSlot::GovernmentSlot() {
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
    throw "TODO: reconstruct 0x2236350";
}
// XP2 pending 0x227c600
GameCore::Definition::GovernmentSlot::~GovernmentSlot() {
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
    throw "TODO: reconstruct 0x227c600";
}
// XP2 pending 0x227c630
GameCore::Definition::GovernmentSlot::~GovernmentSlot() {
    /* XP2 assembly
    0x227c630: push   rbx
    0x227c631: mov    rbx,rdi
    0x227c634: call   1f02f40 <GameCore::Definition::GovernmentSlot::~GovernmentSlot()@plt>
    0x227c639: mov    rdi,rbx
    0x227c63c: pop    rbx
    0x227c63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c630";
}
// XP2 pending 0x2294ee0
int32 GameCore::Definition::GovernmentSlot::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294ee0: mov    eax,DWORD PTR [rdi+0x10]
    0x2294ee3: ret
    */
    throw "TODO: reconstruct 0x2294ee0";
}
// XP2 pending 0x22363b0
void GameCore::Definition::GovernmentSlot::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22363b0: mov    DWORD PTR [rdi+0x10],esi
    0x22363b3: ret
    */
    throw "TODO: reconstruct 0x22363b0";
}
// XP2 pending 0x22d3030
void GameCore::Definition::GovernmentSlot::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d3030: mov    DWORD PTR [rdi+0x14],esi
    0x22d3033: ret
    */
    throw "TODO: reconstruct 0x22d3030";
}
// XP2 pending 0x22363c0
void GameCore::Definition::GovernmentSlot::SetIsAllowsAnyPolicy(bool allowsAnyPolicy) {
    /* XP2 assembly
    0x22363c0: mov    al,BYTE PTR [rdi+0x30]
    0x22363c3: and    al,0xfe
    0x22363c5: or     al,sil
    0x22363c8: mov    BYTE PTR [rdi+0x30],al
    0x22363cb: ret
    */
    throw "TODO: reconstruct 0x22363c0";
}
// XP2 pending 0x21faf30
void GameCore::Definition::GovernmentSlot::SetGovernmentSlotType(const char * governmentSlotType) {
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
    throw "TODO: reconstruct 0x21faf30";
}
// XP2 pending 0x29c6000
const char * GameCore::Definition::GovernmentSlot::GetName() const {
    /* XP2 assembly
    0x29c6000: add    rdi,0x28
    0x29c6004: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x29c6000";
}
// XP2 pending 0x21faf70
void GameCore::Definition::GovernmentSlot::SetName(const char * name) {
    /* XP2 assembly
    0x21faf70: add    rdi,0x28
    0x21faf74: test   rsi,rsi
    0x21faf77: je     21faf7e
    0x21faf79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21faf7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21faf70";
}
// XP2 pending 0x231c430
void GameCore::Definition::GovernmentSlot::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231c430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentSlotCollectionBuilder
// XP2 pending 0x21faf90
GameCore::Definition::GovernmentSlot * GameCore::Definition::GovernmentSlotCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21faf90: push   r14
    0x21faf92: push   rbx
    0x21faf93: push   rax
    0x21faf94: mov    r14,rdi
    0x21faf97: mov    edi,0x38
    0x21faf9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fafa1: mov    rbx,rax
    0x21fafa4: xorps  xmm0,xmm0
    0x21fafa7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fafab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fafaf: movaps XMMWORD PTR [rbx],xmm0
    0x21fafb2: mov    QWORD PTR [rbx+0x30],0x0
    0x21fafba: mov    rdi,rbx
    0x21fafbd: call   1eb0ee0 <GameCore::Definition::GovernmentSlot::GovernmentSlot()@plt>
    0x21fafc2: mov    rax,QWORD PTR [r14]
    0x21fafc5: xor    esi,esi
    0x21fafc7: mov    rdi,r14
    0x21fafca: call   QWORD PTR [rax+0xf8]
    0x21fafd0: mov    rdi,rbx
    0x21fafd3: mov    esi,eax
    0x21fafd5: call   1ee85e0 <GameCore::Definition::GovernmentSlot::SetDatabaseRowId(int)@plt>
    0x21fafda: mov    rax,QWORD PTR [r14]
    0x21fafdd: mov    esi,0x1
    0x21fafe2: mov    rdi,r14
    0x21fafe5: call   QWORD PTR [rax+0xf0]
    0x21fafeb: movzx  esi,al
    0x21fafee: mov    rdi,rbx
    0x21faff1: call   1f494f0 <GameCore::Definition::GovernmentSlot::SetIsAllowsAnyPolicy(bool)@plt>
    0x21faff6: mov    rax,QWORD PTR [r14]
    0x21faff9: mov    esi,0x2
    0x21faffe: mov    rdi,r14
    0x21fb001: call   QWORD PTR [rax+0xe8]
    0x21fb007: mov    rdi,rbx
    0x21fb00a: mov    rsi,rax
    0x21fb00d: call   1f479e0 <GameCore::Definition::GovernmentSlot::SetGovernmentSlotType(char const*)@plt>
    0x21fb012: mov    rax,QWORD PTR [r14]
    0x21fb015: mov    esi,0x3
    0x21fb01a: mov    rdi,r14
    0x21fb01d: call   QWORD PTR [rax+0xe8]
    0x21fb023: mov    rdi,rbx
    0x21fb026: mov    rsi,rax
    0x21fb029: call   1f41cc0 <GameCore::Definition::GovernmentSlot::SetName(char const*)@plt>
    0x21fb02e: mov    rax,rbx
    0x21fb031: add    rsp,0x8
    0x21fb035: pop    rbx
    0x21fb036: pop    r14
    0x21fb038: ret
    0x21fb039: mov    r14,rax
    0x21fb03c: mov    rdi,rbx
    0x21fb03f: call   1e79f60 <operator delete(void*)@plt>
    0x21fb044: mov    rdi,r14
    0x21fb047: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21faf90";
}
// XP2 pending 0x21fb050
const char * GameCore::Definition::GovernmentSlotCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb050: lea    rax,[rip+0xc407e9]        # 2e3b840 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5c20>
    0x21fb057: ret
    */
    throw "TODO: reconstruct 0x21fb050";
}
// XP2 pending 0x21fb060
const char * GameCore::Definition::GovernmentSlotCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb060: lea    rax,[rip+0xc407fe]        # 2e3b865 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5c45>
    0x21fb067: ret
    */
    throw "TODO: reconstruct 0x21fb060";
}
#endif // XP2 scaffold
