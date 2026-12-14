
#if 0 // XP2 scaffold
// GameCore::Definition::AllowedMove
// XP2 pending 0x2221ab0
GameCore::Definition::AllowedMove::AllowedMove() {
    /* XP2 assembly
    0x2221ab0: push   r14
    0x2221ab2: push   rbx
    0x2221ab3: push   rax
    0x2221ab4: mov    rbx,rdi
    0x2221ab7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221abc: mov    rax,QWORD PTR [rip+0x18f4c05]        # 3b166c8 <vtable for GameCore::Definition::AllowedMove+0xf2fe0>
    0x2221ac3: add    rax,0x10
    0x2221ac7: mov    QWORD PTR [rbx],rax
    0x2221aca: lea    rdi,[rbx+0x20]
    0x2221ace: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221ad3: add    rsp,0x8
    0x2221ad7: pop    rbx
    0x2221ad8: pop    r14
    0x2221ada: ret
    0x2221adb: mov    r14,rax
    0x2221ade: mov    rdi,rbx
    0x2221ae1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221ae6: mov    rdi,r14
    0x2221ae9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221ab0";
}
// XP2 pending 0x2278650
GameCore::Definition::AllowedMove::~AllowedMove() {
    /* XP2 assembly
    0x2278650: push   rbx
    0x2278651: mov    rbx,rdi
    0x2278654: mov    rax,QWORD PTR [rip+0x189e06d]        # 3b166c8 <vtable for GameCore::Definition::AllowedMove+0xf2fe0>
    0x227865b: add    rax,0x10
    0x227865f: mov    QWORD PTR [rbx],rax
    0x2278662: lea    rdi,[rbx+0x20]
    0x2278666: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227866b: mov    rdi,rbx
    0x227866e: pop    rbx
    0x227866f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278650";
}
// XP2 pending 0x2278680
GameCore::Definition::AllowedMove::~AllowedMove() {
    /* XP2 assembly
    0x2278680: push   rbx
    0x2278681: mov    rbx,rdi
    0x2278684: call   1eff790 <GameCore::Definition::AllowedMove::~AllowedMove()@plt>
    0x2278689: mov    rdi,rbx
    0x227868c: pop    rbx
    0x227868d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278680";
}
// XP2 pending 0x2113cf0
int32 GameCore::Definition::AllowedMove::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2113cf0: mov    eax,DWORD PTR [rdi+0x10]
    0x2113cf3: ret
    */
    throw "TODO: reconstruct 0x2113cf0";
}
// XP2 pending 0x2221af0
void GameCore::Definition::AllowedMove::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2221af0: mov    DWORD PTR [rdi+0x10],esi
    0x2221af3: ret
    */
    throw "TODO: reconstruct 0x2221af0";
}
// XP2 pending 0x2113ce0
uint32 GameCore::Definition::AllowedMove::GetCollectionIndex() const {
    /* XP2 assembly
    0x2113ce0: mov    eax,DWORD PTR [rdi+0x14]
    0x2113ce3: ret
    */
    throw "TODO: reconstruct 0x2113ce0";
}
// XP2 pending 0x22aadb0
void GameCore::Definition::AllowedMove::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22aadb0: mov    DWORD PTR [rdi+0x14],esi
    0x22aadb3: ret
    */
    throw "TODO: reconstruct 0x22aadb0";
}
// XP2 pending 0x215ab70
uint32 GameCore::Definition::AllowedMove::GetTypeHash() const {
    /* XP2 assembly
    0x215ab70: mov    eax,DWORD PTR [rdi+0x18]
    0x215ab73: ret
    */
    throw "TODO: reconstruct 0x215ab70";
}
// XP2 pending 0x231ac80
const char * GameCore::Definition::AllowedMove::GetTypeName() const {
    /* XP2 assembly
    0x231ac80: add    rdi,0x20
    0x231ac84: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ac80";
}
// XP2 pending 0x21e9190
void GameCore::Definition::AllowedMove::SetAllowedMoveType(const char * allowedMoveType) {
    /* XP2 assembly
    0x21e9190: push   r14
    0x21e9192: push   rbx
    0x21e9193: push   rax
    0x21e9194: mov    rbx,rsi
    0x21e9197: mov    r14,rdi
    0x21e919a: lea    rdi,[r14+0x20]
    0x21e919e: test   rbx,rbx
    0x21e91a1: je     21e91b5
    0x21e91a3: mov    rsi,rbx
    0x21e91a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e91ab: mov    rdi,rbx
    0x21e91ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e91b3: jmp    21e91bc
    0x21e91b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e91ba: xor    eax,eax
    0x21e91bc: mov    DWORD PTR [r14+0x18],eax
    0x21e91c0: add    rsp,0x8
    0x21e91c4: pop    rbx
    0x21e91c5: pop    r14
    0x21e91c7: ret
    */
    throw "TODO: reconstruct 0x21e9190";
}
// XP2 pending 0x2221b00
void GameCore::Definition::AllowedMove::SetIsIsHomeland(bool isHomeland) {
    /* XP2 assembly
    0x2221b00: mov    al,BYTE PTR [rdi+0x28]
    0x2221b03: and    al,0xfe
    0x2221b05: or     al,sil
    0x2221b08: mov    BYTE PTR [rdi+0x28],al
    0x2221b0b: ret
    */
    throw "TODO: reconstruct 0x2221b00";
}
// XP2 pending 0x2221b10
void GameCore::Definition::AllowedMove::SetIsIsTactical(bool isTactical) {
    /* XP2 assembly
    0x2221b10: mov    al,BYTE PTR [rdi+0x28]
    0x2221b13: add    sil,sil
    0x2221b16: and    al,0xfd
    0x2221b18: or     al,sil
    0x2221b1b: mov    BYTE PTR [rdi+0x28],al
    0x2221b1e: ret
    */
    throw "TODO: reconstruct 0x2221b10";
}
// XP2 pending 0x2221b20
void GameCore::Definition::AllowedMove::SetValue(int32 value) {
    /* XP2 assembly
    0x2221b20: mov    DWORD PTR [rdi+0x1c],esi
    0x2221b23: ret
    */
    throw "TODO: reconstruct 0x2221b20";
}
// XP2 pending 0x231ac50
void GameCore::Definition::AllowedMove::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ac50: push   r14
    0x231ac52: push   rbx
    0x231ac53: push   rax
    0x231ac54: mov    r14,rsi
    0x231ac57: mov    rbx,rdi
    0x231ac5a: call   1e4c9d0 <GameCore::Definition::AllowedMove::GetTypeName() const@plt>
    0x231ac5f: mov    rdi,rbx
    0x231ac62: mov    rsi,r14
    0x231ac65: mov    rdx,rax
    0x231ac68: add    rsp,0x8
    0x231ac6c: pop    rbx
    0x231ac6d: pop    r14
    0x231ac6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ac50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllowedMoveCollectionBuilder
// XP2 pending 0x21e91d0
GameCore::Definition::AllowedMove * GameCore::Definition::AllowedMoveCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e91d0: push   r14
    0x21e91d2: push   rbx
    0x21e91d3: push   rax
    0x21e91d4: mov    rbx,rdi
    0x21e91d7: mov    edi,0x30
    0x21e91dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e91e1: mov    r14,rax
    0x21e91e4: xorps  xmm0,xmm0
    0x21e91e7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e91ec: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e91f1: movaps XMMWORD PTR [r14],xmm0
    0x21e91f5: mov    rdi,r14
    0x21e91f8: call   1e7b5e0 <GameCore::Definition::AllowedMove::AllowedMove()@plt>
    0x21e91fd: mov    rax,QWORD PTR [rbx]
    0x21e9200: xor    esi,esi
    0x21e9202: mov    rdi,rbx
    0x21e9205: call   QWORD PTR [rax+0xf8]
    0x21e920b: mov    rdi,r14
    0x21e920e: mov    esi,eax
    0x21e9210: call   1e7d2f0 <GameCore::Definition::AllowedMove::SetDatabaseRowId(int)@plt>
    0x21e9215: mov    rax,QWORD PTR [rbx]
    0x21e9218: mov    esi,0x1
    0x21e921d: mov    rdi,rbx
    0x21e9220: call   QWORD PTR [rax+0xe8]
    0x21e9226: mov    rdi,r14
    0x21e9229: mov    rsi,rax
    0x21e922c: call   1ea2110 <GameCore::Definition::AllowedMove::SetAllowedMoveType(char const*)@plt>
    0x21e9231: mov    rax,QWORD PTR [rbx]
    0x21e9234: mov    esi,0x2
    0x21e9239: mov    rdi,rbx
    0x21e923c: call   QWORD PTR [rax+0xf0]
    0x21e9242: movzx  esi,al
    0x21e9245: mov    rdi,r14
    0x21e9248: call   1f086b0 <GameCore::Definition::AllowedMove::SetIsIsHomeland(bool)@plt>
    0x21e924d: mov    rax,QWORD PTR [rbx]
    0x21e9250: mov    esi,0x3
    0x21e9255: mov    rdi,rbx
    0x21e9258: call   QWORD PTR [rax+0xf0]
    0x21e925e: movzx  esi,al
    0x21e9261: mov    rdi,r14
    0x21e9264: call   1e0be50 <GameCore::Definition::AllowedMove::SetIsIsTactical(bool)@plt>
    0x21e9269: mov    rax,QWORD PTR [rbx]
    0x21e926c: mov    esi,0x4
    0x21e9271: mov    rdi,rbx
    0x21e9274: call   QWORD PTR [rax+0xf8]
    0x21e927a: mov    rdi,r14
    0x21e927d: mov    esi,eax
    0x21e927f: call   1e2deb0 <GameCore::Definition::AllowedMove::SetValue(int)@plt>
    0x21e9284: mov    rax,r14
    0x21e9287: add    rsp,0x8
    0x21e928b: pop    rbx
    0x21e928c: pop    r14
    0x21e928e: ret
    0x21e928f: mov    rbx,rax
    0x21e9292: mov    rdi,r14
    0x21e9295: call   1e79f60 <operator delete(void*)@plt>
    0x21e929a: mov    rdi,rbx
    0x21e929d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e91d0";
}
// XP2 pending 0x21e92b0
const char * GameCore::Definition::AllowedMoveCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e92b0: lea    rax,[rip+0xc4d19c]        # 2e36453 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x833>
    0x21e92b7: ret
    */
    throw "TODO: reconstruct 0x21e92b0";
}
// XP2 pending 0x21e92c0
const char * GameCore::Definition::AllowedMoveCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e92c0: lea    rax,[rip+0xc4d1ae]        # 2e36475 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x855>
    0x21e92c7: ret
    */
    throw "TODO: reconstruct 0x21e92c0";
}
#endif // XP2 scaffold
