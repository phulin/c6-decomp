
#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubType
// XP2 pending 0x22393d0
GameCore::Definition::GreatWork_ValidSubType::GreatWork_ValidSubType() {
    /* XP2 assembly
    0x22393d0: push   r15
    0x22393d2: push   r14
    0x22393d4: push   rbx
    0x22393d5: mov    rbx,rdi
    0x22393d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22393dd: mov    rax,QWORD PTR [rip+0x18dec5c]        # 3b18040 <vtable for GameCore::Definition::GreatWork_ValidSubType+0xf2818>
    0x22393e4: add    rax,0x10
    0x22393e8: mov    QWORD PTR [rbx],rax
    0x22393eb: lea    r14,[rbx+0x20]
    0x22393ef: mov    rdi,r14
    0x22393f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22393f7: lea    rdi,[rbx+0x28]
    0x22393fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239400: pop    rbx
    0x2239401: pop    r14
    0x2239403: pop    r15
    0x2239405: ret
    0x2239406: mov    r15,rax
    0x2239409: mov    rdi,r14
    0x223940c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239411: jmp    2239416
    0x2239413: mov    r15,rax
    0x2239416: mov    rdi,rbx
    0x2239419: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223941e: mov    rdi,r15
    0x2239421: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22393d0";
}
// XP2 pending 0x227d040
GameCore::Definition::GreatWork_ValidSubType::~GreatWork_ValidSubType() {
    /* XP2 assembly
    0x227d040: push   rbx
    0x227d041: mov    rbx,rdi
    0x227d044: mov    rax,QWORD PTR [rip+0x189aff5]        # 3b18040 <vtable for GameCore::Definition::GreatWork_ValidSubType+0xf2818>
    0x227d04b: add    rax,0x10
    0x227d04f: mov    QWORD PTR [rbx],rax
    0x227d052: lea    rdi,[rbx+0x28]
    0x227d056: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d05b: lea    rdi,[rbx+0x20]
    0x227d05f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d064: mov    rdi,rbx
    0x227d067: pop    rbx
    0x227d068: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d040";
}
// XP2 pending 0x227d070
GameCore::Definition::GreatWork_ValidSubType::~GreatWork_ValidSubType() {
    /* XP2 assembly
    0x227d070: push   rbx
    0x227d071: mov    rbx,rdi
    0x227d074: call   1f7db30 <GameCore::Definition::GreatWork_ValidSubType::~GreatWork_ValidSubType()@plt>
    0x227d079: mov    rdi,rbx
    0x227d07c: pop    rbx
    0x227d07d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d070";
}
// XP2 pending 0x2296930
int32 GameCore::Definition::GreatWork_ValidSubType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296930: mov    eax,DWORD PTR [rdi+0x10]
    0x2296933: ret
    */
    throw "TODO: reconstruct 0x2296930";
}
// XP2 pending 0x2239430
void GameCore::Definition::GreatWork_ValidSubType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2239430: mov    DWORD PTR [rdi+0x10],esi
    0x2239433: ret
    */
    throw "TODO: reconstruct 0x2239430";
}
// XP2 pending 0x22da0b0
void GameCore::Definition::GreatWork_ValidSubType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22da0b0: mov    DWORD PTR [rdi+0x14],esi
    0x22da0b3: ret
    */
    throw "TODO: reconstruct 0x22da0b0";
}
// XP2 pending 0x21fe120
void GameCore::Definition::GreatWork_ValidSubType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    /* XP2 assembly
    0x21fe120: push   r14
    0x21fe122: push   rbx
    0x21fe123: push   rax
    0x21fe124: mov    rbx,rsi
    0x21fe127: mov    r14,rdi
    0x21fe12a: lea    rdi,[r14+0x20]
    0x21fe12e: test   rbx,rbx
    0x21fe131: je     21fe145
    0x21fe133: mov    rsi,rbx
    0x21fe136: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe13b: mov    rdi,rbx
    0x21fe13e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe143: jmp    21fe14c
    0x21fe145: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe14a: xor    eax,eax
    0x21fe14c: mov    DWORD PTR [r14+0x18],eax
    0x21fe150: add    rsp,0x8
    0x21fe154: pop    rbx
    0x21fe155: pop    r14
    0x21fe157: ret
    */
    throw "TODO: reconstruct 0x21fe120";
}
// XP2 pending 0x21fe160
void GameCore::Definition::GreatWork_ValidSubType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    /* XP2 assembly
    0x21fe160: push   r14
    0x21fe162: push   rbx
    0x21fe163: push   rax
    0x21fe164: mov    rbx,rsi
    0x21fe167: mov    r14,rdi
    0x21fe16a: lea    rdi,[r14+0x28]
    0x21fe16e: test   rbx,rbx
    0x21fe171: je     21fe185
    0x21fe173: mov    rsi,rbx
    0x21fe176: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe17b: mov    rdi,rbx
    0x21fe17e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe183: jmp    21fe18c
    0x21fe185: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe18a: xor    eax,eax
    0x21fe18c: mov    DWORD PTR [r14+0x1c],eax
    0x21fe190: add    rsp,0x8
    0x21fe194: pop    rbx
    0x21fe195: pop    r14
    0x21fe197: ret
    */
    throw "TODO: reconstruct 0x21fe160";
}
// XP2 pending 0x205ae10
const GameCore::Definition::GreatWorkObjectType * GameCore::Definition::GreatWork_ValidSubType::GetObjectReference() const {
    /* XP2 assembly
    0x205ae10: mov    rax,QWORD PTR [rdi+0x30]
    0x205ae14: ret
    */
    throw "TODO: reconstruct 0x205ae10";
}
// XP2 pending 0x2296950
void GameCore::Definition::GreatWork_ValidSubType::SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference) {
    /* XP2 assembly
    0x2296950: mov    QWORD PTR [rdi+0x30],rsi
    0x2296954: ret
    */
    throw "TODO: reconstruct 0x2296950";
}
// XP2 pending 0x205adf0
const GameCore::Definition::GreatWorkSlotType * GameCore::Definition::GreatWork_ValidSubType::GetSlotReference() const {
    /* XP2 assembly
    0x205adf0: mov    rax,QWORD PTR [rdi+0x38]
    0x205adf4: ret
    */
    throw "TODO: reconstruct 0x205adf0";
}
// XP2 pending 0x22969e0
void GameCore::Definition::GreatWork_ValidSubType::SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference) {
    /* XP2 assembly
    0x22969e0: mov    QWORD PTR [rdi+0x38],rsi
    0x22969e4: ret
    */
    throw "TODO: reconstruct 0x22969e0";
}
// XP2 pending 0x231c840
void GameCore::Definition::GreatWork_ValidSubType::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c840: ret
    */
    throw "TODO: reconstruct 0x231c840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder
// XP2 pending 0x21fe1a0
GameCore::Definition::GreatWork_ValidSubType * GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe1a0: push   r14
    0x21fe1a2: push   rbx
    0x21fe1a3: push   rax
    0x21fe1a4: mov    r14,rdi
    0x21fe1a7: mov    edi,0x40
    0x21fe1ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe1b1: mov    rbx,rax
    0x21fe1b4: xorps  xmm0,xmm0
    0x21fe1b7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fe1bb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fe1bf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe1c3: movaps XMMWORD PTR [rbx],xmm0
    0x21fe1c6: mov    rdi,rbx
    0x21fe1c9: call   1ec3ee0 <GameCore::Definition::GreatWork_ValidSubType::GreatWork_ValidSubType()@plt>
    0x21fe1ce: mov    rax,QWORD PTR [r14]
    0x21fe1d1: xor    esi,esi
    0x21fe1d3: mov    rdi,r14
    0x21fe1d6: call   QWORD PTR [rax+0xf8]
    0x21fe1dc: mov    rdi,rbx
    0x21fe1df: mov    esi,eax
    0x21fe1e1: call   1f066a0 <GameCore::Definition::GreatWork_ValidSubType::SetDatabaseRowId(int)@plt>
    0x21fe1e6: mov    rax,QWORD PTR [r14]
    0x21fe1e9: mov    esi,0x1
    0x21fe1ee: mov    rdi,r14
    0x21fe1f1: call   QWORD PTR [rax+0xe8]
    0x21fe1f7: mov    rdi,rbx
    0x21fe1fa: mov    rsi,rax
    0x21fe1fd: call   1ee5670 <GameCore::Definition::GreatWork_ValidSubType::SetGreatWorkObjectType(char const*)@plt>
    0x21fe202: mov    rax,QWORD PTR [r14]
    0x21fe205: mov    esi,0x2
    0x21fe20a: mov    rdi,r14
    0x21fe20d: call   QWORD PTR [rax+0xe8]
    0x21fe213: mov    rdi,rbx
    0x21fe216: mov    rsi,rax
    0x21fe219: call   1e240d0 <GameCore::Definition::GreatWork_ValidSubType::SetGreatWorkSlotType(char const*)@plt>
    0x21fe21e: mov    rax,rbx
    0x21fe221: add    rsp,0x8
    0x21fe225: pop    rbx
    0x21fe226: pop    r14
    0x21fe228: ret
    0x21fe229: mov    r14,rax
    0x21fe22c: mov    rdi,rbx
    0x21fe22f: call   1e79f60 <operator delete(void*)@plt>
    0x21fe234: mov    rdi,r14
    0x21fe237: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe1a0";
}
// XP2 pending 0x21fe240
const char * GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe240: lea    rax,[rip+0xc3e6c2]        # 2e3c909 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ce9>
    0x21fe247: ret
    */
    throw "TODO: reconstruct 0x21fe240";
}
// XP2 pending 0x21fe250
const char * GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe250: lea    rax,[rip+0xc3e6df]        # 2e3c936 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6d16>
    0x21fe257: ret
    */
    throw "TODO: reconstruct 0x21fe250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder
// XP2 pending 0x2296900
const char * GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296900: lea    rax,[rip+0xbb7fca]        # 2e4e8d1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18cb1>
    0x2296907: ret
    */
    throw "TODO: reconstruct 0x2296900";
}
// XP2 pending 0x2296940
void GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectType * objectReference) {
    /* XP2 assembly
    0x2296940: jmp    1eb9f80 <GameCore::Definition::GreatWork_ValidSubType::SetObjectReference(GameCore::Definition::GreatWorkObjectType const*)@plt>
    */
    throw "TODO: reconstruct 0x2296940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder
// XP2 pending 0x2296960
const char * GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296960: lea    rax,[rip+0xbb8027]        # 2e4e98e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18d6e>
    0x2296967: ret
    */
    throw "TODO: reconstruct 0x2296960";
}
// XP2 pending 0x22969c0
void GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotType * slotReference) {
    /* XP2 assembly
    0x22969c0: jmp    1f911b0 <GameCore::Definition::GreatWork_ValidSubType::SetSlotReference(GameCore::Definition::GreatWorkSlotType const*)@plt>
    */
    throw "TODO: reconstruct 0x22969c0";
}
#endif // XP2 scaffold
