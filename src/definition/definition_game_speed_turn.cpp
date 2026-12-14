
#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_Turn
// XP2 pending 0x2235630
GameCore::Definition::GameSpeed_Turn::GameSpeed_Turn() {
    /* XP2 assembly
    0x2235630: push   r14
    0x2235632: push   rbx
    0x2235633: push   rax
    0x2235634: mov    rbx,rdi
    0x2235637: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223563c: mov    rax,QWORD PTR [rip+0x18d2a95]        # 3b080d8 <vtable for GameCore::Definition::GameSpeed_Turn+0xe2ff0>
    0x2235643: add    rax,0x10
    0x2235647: mov    QWORD PTR [rbx],rax
    0x223564a: lea    rdi,[rbx+0x20]
    0x223564e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235653: add    rsp,0x8
    0x2235657: pop    rbx
    0x2235658: pop    r14
    0x223565a: ret
    0x223565b: mov    r14,rax
    0x223565e: mov    rdi,rbx
    0x2235661: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235666: mov    rdi,r14
    0x2235669: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235630";
}
// XP2 pending 0x227c2c0
GameCore::Definition::GameSpeed_Turn::~GameSpeed_Turn() {
    /* XP2 assembly
    0x227c2c0: push   rbx
    0x227c2c1: mov    rbx,rdi
    0x227c2c4: mov    rax,QWORD PTR [rip+0x188be0d]        # 3b080d8 <vtable for GameCore::Definition::GameSpeed_Turn+0xe2ff0>
    0x227c2cb: add    rax,0x10
    0x227c2cf: mov    QWORD PTR [rbx],rax
    0x227c2d2: lea    rdi,[rbx+0x20]
    0x227c2d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c2db: mov    rdi,rbx
    0x227c2de: pop    rbx
    0x227c2df: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c2c0";
}
// XP2 pending 0x227c2f0
GameCore::Definition::GameSpeed_Turn::~GameSpeed_Turn() {
    /* XP2 assembly
    0x227c2f0: push   rbx
    0x227c2f1: mov    rbx,rdi
    0x227c2f4: call   1ee71d0 <GameCore::Definition::GameSpeed_Turn::~GameSpeed_Turn()@plt>
    0x227c2f9: mov    rdi,rbx
    0x227c2fc: pop    rbx
    0x227c2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c2f0";
}
// XP2 pending 0x2293ea0
int32 GameCore::Definition::GameSpeed_Turn::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2293ea0: mov    eax,DWORD PTR [rdi+0x10]
    0x2293ea3: ret
    */
    throw "TODO: reconstruct 0x2293ea0";
}
// XP2 pending 0x2235670
void GameCore::Definition::GameSpeed_Turn::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235670: mov    DWORD PTR [rdi+0x10],esi
    0x2235673: ret
    */
    throw "TODO: reconstruct 0x2235670";
}
// XP2 pending 0x22cf0f0
void GameCore::Definition::GameSpeed_Turn::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cf0f0: mov    DWORD PTR [rdi+0x14],esi
    0x22cf0f3: ret
    */
    throw "TODO: reconstruct 0x22cf0f0";
}
// XP2 pending 0x21f9fd0
void GameCore::Definition::GameSpeed_Turn::SetGameSpeedType(const char * gameSpeedType) {
    /* XP2 assembly
    0x21f9fd0: add    rdi,0x20
    0x21f9fd4: test   rsi,rsi
    0x21f9fd7: je     21f9fde
    0x21f9fd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9fde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9fd0";
}
// XP2 pending 0x2235680
void GameCore::Definition::GameSpeed_Turn::SetMonthIncrement(int32 monthIncrement) {
    /* XP2 assembly
    0x2235680: mov    DWORD PTR [rdi+0x18],esi
    0x2235683: ret
    */
    throw "TODO: reconstruct 0x2235680";
}
// XP2 pending 0x2235690
void GameCore::Definition::GameSpeed_Turn::SetTurnsPerIncrement(int32 turnsPerIncrement) {
    /* XP2 assembly
    0x2235690: mov    DWORD PTR [rdi+0x1c],esi
    0x2235693: ret
    */
    throw "TODO: reconstruct 0x2235690";
}
// XP2 pending 0x22945b0
void GameCore::Definition::GameSpeed_Turn::SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference) {
    /* XP2 assembly
    0x22945b0: mov    QWORD PTR [rdi+0x28],rsi
    0x22945b4: ret
    */
    throw "TODO: reconstruct 0x22945b0";
}
// XP2 pending 0x231c190
void GameCore::Definition::GameSpeed_Turn::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c190: ret
    */
    throw "TODO: reconstruct 0x231c190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_TurnCollectionBuilder
// XP2 pending 0x21f9ff0
GameCore::Definition::GameSpeed_Turn * GameCore::Definition::GameSpeed_TurnCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9ff0: push   r14
    0x21f9ff2: push   rbx
    0x21f9ff3: push   rax
    0x21f9ff4: mov    r14,rdi
    0x21f9ff7: mov    edi,0x30
    0x21f9ffc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa001: mov    rbx,rax
    0x21fa004: xorps  xmm0,xmm0
    0x21fa007: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fa00b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fa00f: movaps XMMWORD PTR [rbx],xmm0
    0x21fa012: mov    rdi,rbx
    0x21fa015: call   1ec89a0 <GameCore::Definition::GameSpeed_Turn::GameSpeed_Turn()@plt>
    0x21fa01a: mov    rax,QWORD PTR [r14]
    0x21fa01d: xor    esi,esi
    0x21fa01f: mov    rdi,r14
    0x21fa022: call   QWORD PTR [rax+0xf8]
    0x21fa028: mov    rdi,rbx
    0x21fa02b: mov    esi,eax
    0x21fa02d: call   1fb5fa0 <GameCore::Definition::GameSpeed_Turn::SetDatabaseRowId(int)@plt>
    0x21fa032: mov    rax,QWORD PTR [r14]
    0x21fa035: mov    esi,0x1
    0x21fa03a: mov    rdi,r14
    0x21fa03d: call   QWORD PTR [rax+0xe8]
    0x21fa043: mov    rdi,rbx
    0x21fa046: mov    rsi,rax
    0x21fa049: call   1f19450 <GameCore::Definition::GameSpeed_Turn::SetGameSpeedType(char const*)@plt>
    0x21fa04e: mov    rax,QWORD PTR [r14]
    0x21fa051: mov    esi,0x2
    0x21fa056: mov    rdi,r14
    0x21fa059: call   QWORD PTR [rax+0xf8]
    0x21fa05f: mov    rdi,rbx
    0x21fa062: mov    esi,eax
    0x21fa064: call   1f98700 <GameCore::Definition::GameSpeed_Turn::SetMonthIncrement(int)@plt>
    0x21fa069: mov    rax,QWORD PTR [r14]
    0x21fa06c: mov    esi,0x3
    0x21fa071: mov    rdi,r14
    0x21fa074: call   QWORD PTR [rax+0xf8]
    0x21fa07a: mov    rdi,rbx
    0x21fa07d: mov    esi,eax
    0x21fa07f: call   1e4b850 <GameCore::Definition::GameSpeed_Turn::SetTurnsPerIncrement(int)@plt>
    0x21fa084: mov    rax,rbx
    0x21fa087: add    rsp,0x8
    0x21fa08b: pop    rbx
    0x21fa08c: pop    r14
    0x21fa08e: ret
    0x21fa08f: mov    r14,rax
    0x21fa092: mov    rdi,rbx
    0x21fa095: call   1e79f60 <operator delete(void*)@plt>
    0x21fa09a: mov    rdi,r14
    0x21fa09d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9ff0";
}
// XP2 pending 0x21fa0b0
const char * GameCore::Definition::GameSpeed_TurnCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa0b0: lea    rax,[rip+0xc412ae]        # 2e3b365 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5745>
    0x21fa0b7: ret
    */
    throw "TODO: reconstruct 0x21fa0b0";
}
// XP2 pending 0x21fa0c0
const char * GameCore::Definition::GameSpeed_TurnCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa0c0: lea    rax,[rip+0xc412c3]        # 2e3b38a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x576a>
    0x21fa0c7: ret
    */
    throw "TODO: reconstruct 0x21fa0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder
// XP2 pending 0x2294520
const char * GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294520: lea    rax,[rip+0xbb8906]        # 2e4ce2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1720d>
    0x2294527: ret
    */
    throw "TODO: reconstruct 0x2294520";
}
// XP2 pending 0x22945a0
void GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference) {
    /* XP2 assembly
    0x22945a0: jmp    1f9b090 <GameCore::Definition::GameSpeed_Turn::SetGameSpeedReference(GameCore::Definition::GameSpeed const*)@plt>
    */
    throw "TODO: reconstruct 0x22945a0";
}
#endif // XP2 scaffold
