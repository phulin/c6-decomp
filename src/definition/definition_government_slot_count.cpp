
#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCount
// XP2 pending 0x2236570
GameCore::Definition::Government_SlotCount::Government_SlotCount() {
    /* XP2 assembly
    0x2236570: push   r15
    0x2236572: push   r14
    0x2236574: push   rbx
    0x2236575: mov    rbx,rdi
    0x2236578: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223657d: mov    rax,QWORD PTR [rip+0x18d0e54]        # 3b073d8 <vtable for GameCore::Definition::Government_SlotCount+0xe20b0>
    0x2236584: add    rax,0x10
    0x2236588: mov    QWORD PTR [rbx],rax
    0x223658b: lea    r14,[rbx+0x20]
    0x223658f: mov    rdi,r14
    0x2236592: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236597: lea    rdi,[rbx+0x28]
    0x223659b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22365a0: pop    rbx
    0x22365a1: pop    r14
    0x22365a3: pop    r15
    0x22365a5: ret
    0x22365a6: mov    r15,rax
    0x22365a9: mov    rdi,r14
    0x22365ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22365b1: jmp    22365b6
    0x22365b3: mov    r15,rax
    0x22365b6: mov    rdi,rbx
    0x22365b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22365be: mov    rdi,r15
    0x22365c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236570";
}
// XP2 pending 0x227c6a0
GameCore::Definition::Government_SlotCount::~Government_SlotCount() {
    /* XP2 assembly
    0x227c6a0: push   rbx
    0x227c6a1: mov    rbx,rdi
    0x227c6a4: mov    rax,QWORD PTR [rip+0x188ad2d]        # 3b073d8 <vtable for GameCore::Definition::Government_SlotCount+0xe20b0>
    0x227c6ab: add    rax,0x10
    0x227c6af: mov    QWORD PTR [rbx],rax
    0x227c6b2: lea    rdi,[rbx+0x28]
    0x227c6b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c6bb: lea    rdi,[rbx+0x20]
    0x227c6bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c6c4: mov    rdi,rbx
    0x227c6c7: pop    rbx
    0x227c6c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c6a0";
}
// XP2 pending 0x227c6d0
GameCore::Definition::Government_SlotCount::~Government_SlotCount() {
    /* XP2 assembly
    0x227c6d0: push   rbx
    0x227c6d1: mov    rbx,rdi
    0x227c6d4: call   1ee48a0 <GameCore::Definition::Government_SlotCount::~Government_SlotCount()@plt>
    0x227c6d9: mov    rdi,rbx
    0x227c6dc: pop    rbx
    0x227c6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c6d0";
}
// XP2 pending 0x2294a60
int32 GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294a60: mov    eax,DWORD PTR [rdi+0x10]
    0x2294a63: ret
    */
    throw "TODO: reconstruct 0x2294a60";
}
// XP2 pending 0x22365d0
void GameCore::Definition::Government_SlotCount::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22365d0: mov    DWORD PTR [rdi+0x10],esi
    0x22365d3: ret
    */
    throw "TODO: reconstruct 0x22365d0";
}
// XP2 pending 0x22d1cc0
void GameCore::Definition::Government_SlotCount::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d1cc0: mov    DWORD PTR [rdi+0x14],esi
    0x22d1cc3: ret
    */
    throw "TODO: reconstruct 0x22d1cc0";
}
// XP2 pending 0x21fb180
void GameCore::Definition::Government_SlotCount::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x21fb180: add    rdi,0x20
    0x21fb184: test   rsi,rsi
    0x21fb187: je     21fb18e
    0x21fb189: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb18e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb180";
}
// XP2 pending 0x21fb1a0
void GameCore::Definition::Government_SlotCount::SetGovernmentType(const char * governmentType) {
    /* XP2 assembly
    0x21fb1a0: push   r14
    0x21fb1a2: push   rbx
    0x21fb1a3: push   rax
    0x21fb1a4: mov    rbx,rsi
    0x21fb1a7: mov    r14,rdi
    0x21fb1aa: lea    rdi,[r14+0x28]
    0x21fb1ae: test   rbx,rbx
    0x21fb1b1: je     21fb1c5
    0x21fb1b3: mov    rsi,rbx
    0x21fb1b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb1bb: mov    rdi,rbx
    0x21fb1be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb1c3: jmp    21fb1cc
    0x21fb1c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb1ca: xor    eax,eax
    0x21fb1cc: mov    DWORD PTR [r14+0x18],eax
    0x21fb1d0: add    rsp,0x8
    0x21fb1d4: pop    rbx
    0x21fb1d5: pop    r14
    0x21fb1d7: ret
    */
    throw "TODO: reconstruct 0x21fb1a0";
}
// XP2 pending 0x22365e0
void GameCore::Definition::Government_SlotCount::SetNumSlots(int32 numSlots) {
    /* XP2 assembly
    0x22365e0: mov    DWORD PTR [rdi+0x1c],esi
    0x22365e3: ret
    */
    throw "TODO: reconstruct 0x22365e0";
}
// XP2 pending 0x2294e60
void GameCore::Definition::Government_SlotCount::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2294e60: mov    QWORD PTR [rdi+0x30],rsi
    0x2294e64: ret
    */
    throw "TODO: reconstruct 0x2294e60";
}
// XP2 pending 0x2294ef0
void GameCore::Definition::Government_SlotCount::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x2294ef0: mov    QWORD PTR [rdi+0x38],rsi
    0x2294ef4: ret
    */
    throw "TODO: reconstruct 0x2294ef0";
}
// XP2 pending 0x231c340
void GameCore::Definition::Government_SlotCount::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c340: ret
    */
    throw "TODO: reconstruct 0x231c340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCountCollectionBuilder
// XP2 pending 0x21fb1e0
GameCore::Definition::Government_SlotCount * GameCore::Definition::Government_SlotCountCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb1e0: push   r14
    0x21fb1e2: push   rbx
    0x21fb1e3: push   rax
    0x21fb1e4: mov    r14,rdi
    0x21fb1e7: mov    edi,0x40
    0x21fb1ec: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb1f1: mov    rbx,rax
    0x21fb1f4: xorps  xmm0,xmm0
    0x21fb1f7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fb1fb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb1ff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb203: movaps XMMWORD PTR [rbx],xmm0
    0x21fb206: mov    rdi,rbx
    0x21fb209: call   1e18740 <GameCore::Definition::Government_SlotCount::Government_SlotCount()@plt>
    0x21fb20e: mov    rax,QWORD PTR [r14]
    0x21fb211: xor    esi,esi
    0x21fb213: mov    rdi,r14
    0x21fb216: call   QWORD PTR [rax+0xf8]
    0x21fb21c: mov    rdi,rbx
    0x21fb21f: mov    esi,eax
    0x21fb221: call   1f077e0 <GameCore::Definition::Government_SlotCount::SetDatabaseRowId(int)@plt>
    0x21fb226: mov    rax,QWORD PTR [r14]
    0x21fb229: mov    esi,0x1
    0x21fb22e: mov    rdi,r14
    0x21fb231: call   QWORD PTR [rax+0xe8]
    0x21fb237: mov    rdi,rbx
    0x21fb23a: mov    rsi,rax
    0x21fb23d: call   1e7a180 <GameCore::Definition::Government_SlotCount::SetGovernmentSlotType(char const*)@plt>
    0x21fb242: mov    rax,QWORD PTR [r14]
    0x21fb245: mov    esi,0x2
    0x21fb24a: mov    rdi,r14
    0x21fb24d: call   QWORD PTR [rax+0xe8]
    0x21fb253: mov    rdi,rbx
    0x21fb256: mov    rsi,rax
    0x21fb259: call   1f98ad0 <GameCore::Definition::Government_SlotCount::SetGovernmentType(char const*)@plt>
    0x21fb25e: mov    rax,QWORD PTR [r14]
    0x21fb261: mov    esi,0x3
    0x21fb266: mov    rdi,r14
    0x21fb269: call   QWORD PTR [rax+0xf8]
    0x21fb26f: mov    rdi,rbx
    0x21fb272: mov    esi,eax
    0x21fb274: call   1f899c0 <GameCore::Definition::Government_SlotCount::SetNumSlots(int)@plt>
    0x21fb279: mov    rax,rbx
    0x21fb27c: add    rsp,0x8
    0x21fb280: pop    rbx
    0x21fb281: pop    r14
    0x21fb283: ret
    0x21fb284: mov    r14,rax
    0x21fb287: mov    rdi,rbx
    0x21fb28a: call   1e79f60 <operator delete(void*)@plt>
    0x21fb28f: mov    rdi,r14
    0x21fb292: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb1e0";
}
// XP2 pending 0x21fb2a0
const char * GameCore::Definition::Government_SlotCountCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb2a0: lea    rax,[rip+0xc40683]        # 2e3b92a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5d0a>
    0x21fb2a7: ret
    */
    throw "TODO: reconstruct 0x21fb2a0";
}
// XP2 pending 0x21fb2b0
const char * GameCore::Definition::Government_SlotCountCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb2b0: lea    rax,[rip+0xc4069e]        # 2e3b955 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5d35>
    0x21fb2b7: ret
    */
    throw "TODO: reconstruct 0x21fb2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder
// XP2 pending 0x2294e20
const char * GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294e20: lea    rax,[rip+0xbb84c1]        # 2e4d2e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x176c8>
    0x2294e27: ret
    */
    throw "TODO: reconstruct 0x2294e20";
}
// XP2 pending 0x2294e50
void GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2294e50: jmp    1e15770 <GameCore::Definition::Government_SlotCount::SetGovernmentReference(GameCore::Definition::Government const*)@plt>
    */
    throw "TODO: reconstruct 0x2294e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder
// XP2 pending 0x2294e70
const char * GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294e70: lea    rax,[rip+0xbb8519]        # 2e4d390 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17770>
    0x2294e77: ret
    */
    throw "TODO: reconstruct 0x2294e70";
}
// XP2 pending 0x2294ed0
void GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x2294ed0: jmp    1f32a30 <GameCore::Definition::Government_SlotCount::SetSlotReference(GameCore::Definition::GovernmentSlot const*)@plt>
    */
    throw "TODO: reconstruct 0x2294ed0";
}
#endif // XP2 scaffold
