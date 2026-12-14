
#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkSlotType
// XP2 pending 0x2239280
GameCore::Definition::GreatWorkSlotType::GreatWorkSlotType() {
    /* XP2 assembly
    0x2239280: push   r14
    0x2239282: push   rbx
    0x2239283: push   rax
    0x2239284: mov    rbx,rdi
    0x2239287: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223928c: mov    rax,QWORD PTR [rip+0x18e38dd]        # 3b1cb70 <vtable for GameCore::Definition::GreatWorkSlotType+0xf7408>
    0x2239293: add    rax,0x10
    0x2239297: mov    QWORD PTR [rbx],rax
    0x223929a: lea    rdi,[rbx+0x20]
    0x223929e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22392a3: add    rsp,0x8
    0x22392a7: pop    rbx
    0x22392a8: pop    r14
    0x22392aa: ret
    0x22392ab: mov    r14,rax
    0x22392ae: mov    rdi,rbx
    0x22392b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22392b6: mov    rdi,r14
    0x22392b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239280";
}
// XP2 pending 0x227cf40
GameCore::Definition::GreatWorkSlotType::~GreatWorkSlotType() {
    /* XP2 assembly
    0x227cf40: push   rbx
    0x227cf41: mov    rbx,rdi
    0x227cf44: mov    rax,QWORD PTR [rip+0x189fc25]        # 3b1cb70 <vtable for GameCore::Definition::GreatWorkSlotType+0xf7408>
    0x227cf4b: add    rax,0x10
    0x227cf4f: mov    QWORD PTR [rbx],rax
    0x227cf52: lea    rdi,[rbx+0x20]
    0x227cf56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cf5b: mov    rdi,rbx
    0x227cf5e: pop    rbx
    0x227cf5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227cf40";
}
// XP2 pending 0x227cf70
GameCore::Definition::GreatWorkSlotType::~GreatWorkSlotType() {
    /* XP2 assembly
    0x227cf70: push   rbx
    0x227cf71: mov    rbx,rdi
    0x227cf74: call   1f1d2a0 <GameCore::Definition::GreatWorkSlotType::~GreatWorkSlotType()@plt>
    0x227cf79: mov    rdi,rbx
    0x227cf7c: pop    rbx
    0x227cf7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227cf70";
}
// XP2 pending 0x22969d0
int32 GameCore::Definition::GreatWorkSlotType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22969d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22969d3: ret
    */
    throw "TODO: reconstruct 0x22969d0";
}
// XP2 pending 0x22392c0
void GameCore::Definition::GreatWorkSlotType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22392c0: mov    DWORD PTR [rdi+0x10],esi
    0x22392c3: ret
    */
    throw "TODO: reconstruct 0x22392c0";
}
// XP2 pending 0x22db1e0
void GameCore::Definition::GreatWorkSlotType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22db1e0: mov    DWORD PTR [rdi+0x14],esi
    0x22db1e3: ret
    */
    throw "TODO: reconstruct 0x22db1e0";
}
// XP2 pending 0x231c910
const char * GameCore::Definition::GreatWorkSlotType::GetTypeName() const {
    /* XP2 assembly
    0x231c910: add    rdi,0x20
    0x231c914: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c910";
}
// XP2 pending 0x21fdc40
void GameCore::Definition::GreatWorkSlotType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    /* XP2 assembly
    0x21fdc40: push   r14
    0x21fdc42: push   rbx
    0x21fdc43: push   rax
    0x21fdc44: mov    rbx,rsi
    0x21fdc47: mov    r14,rdi
    0x21fdc4a: lea    rdi,[r14+0x20]
    0x21fdc4e: test   rbx,rbx
    0x21fdc51: je     21fdc65
    0x21fdc53: mov    rsi,rbx
    0x21fdc56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdc5b: mov    rdi,rbx
    0x21fdc5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fdc63: jmp    21fdc6c
    0x21fdc65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fdc6a: xor    eax,eax
    0x21fdc6c: mov    DWORD PTR [r14+0x18],eax
    0x21fdc70: add    rsp,0x8
    0x21fdc74: pop    rbx
    0x21fdc75: pop    r14
    0x21fdc77: ret
    */
    throw "TODO: reconstruct 0x21fdc40";
}
// XP2 pending 0x231c8e0
void GameCore::Definition::GreatWorkSlotType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c8e0: push   r14
    0x231c8e2: push   rbx
    0x231c8e3: push   rax
    0x231c8e4: mov    r14,rsi
    0x231c8e7: mov    rbx,rdi
    0x231c8ea: call   1e54850 <GameCore::Definition::GreatWorkSlotType::GetTypeName() const@plt>
    0x231c8ef: mov    rdi,rbx
    0x231c8f2: mov    rsi,r14
    0x231c8f5: mov    rdx,rax
    0x231c8f8: add    rsp,0x8
    0x231c8fc: pop    rbx
    0x231c8fd: pop    r14
    0x231c8ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c8e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkSlotTypeCollectionBuilder
// XP2 pending 0x21fdc80
GameCore::Definition::GreatWorkSlotType * GameCore::Definition::GreatWorkSlotTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fdc80: push   r14
    0x21fdc82: push   rbx
    0x21fdc83: push   rax
    0x21fdc84: mov    r14,rdi
    0x21fdc87: mov    edi,0x28
    0x21fdc8c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fdc91: mov    rbx,rax
    0x21fdc94: xorps  xmm0,xmm0
    0x21fdc97: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fdc9b: movaps XMMWORD PTR [rbx],xmm0
    0x21fdc9e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fdca6: mov    rdi,rbx
    0x21fdca9: call   1f360b0 <GameCore::Definition::GreatWorkSlotType::GreatWorkSlotType()@plt>
    0x21fdcae: mov    rax,QWORD PTR [r14]
    0x21fdcb1: xor    esi,esi
    0x21fdcb3: mov    rdi,r14
    0x21fdcb6: call   QWORD PTR [rax+0xf8]
    0x21fdcbc: mov    rdi,rbx
    0x21fdcbf: mov    esi,eax
    0x21fdcc1: call   1e0a740 <GameCore::Definition::GreatWorkSlotType::SetDatabaseRowId(int)@plt>
    0x21fdcc6: mov    rax,QWORD PTR [r14]
    0x21fdcc9: mov    esi,0x1
    0x21fdcce: mov    rdi,r14
    0x21fdcd1: call   QWORD PTR [rax+0xe8]
    0x21fdcd7: mov    rdi,rbx
    0x21fdcda: mov    rsi,rax
    0x21fdcdd: call   1f611a0 <GameCore::Definition::GreatWorkSlotType::SetGreatWorkSlotType(char const*)@plt>
    0x21fdce2: mov    rax,rbx
    0x21fdce5: add    rsp,0x8
    0x21fdce9: pop    rbx
    0x21fdcea: pop    r14
    0x21fdcec: ret
    0x21fdced: mov    r14,rax
    0x21fdcf0: mov    rdi,rbx
    0x21fdcf3: call   1e79f60 <operator delete(void*)@plt>
    0x21fdcf8: mov    rdi,r14
    0x21fdcfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fdc80";
}
// XP2 pending 0x21fdd00
const char * GameCore::Definition::GreatWorkSlotTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fdd00: lea    rax,[rip+0xc3ea82]        # 2e3c789 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6b69>
    0x21fdd07: ret
    */
    throw "TODO: reconstruct 0x21fdd00";
}
// XP2 pending 0x21fdd10
const char * GameCore::Definition::GreatWorkSlotTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fdd10: lea    rax,[rip+0xc3ea9a]        # 2e3c7b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6b91>
    0x21fdd17: ret
    */
    throw "TODO: reconstruct 0x21fdd10";
}
#endif // XP2 scaffold
