
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerUnits
// XP2 pending 0x2c91110
GameCore::Exports::PlayerUnits::PlayerUnits(GameCore::Player::Units * pkPlayerUnits) {
    /* XP2 assembly
    0x2c91110: push   r14
    0x2c91112: push   rbx
    0x2c91113: push   rax
    0x2c91114: mov    r14,rsi
    0x2c91117: mov    rbx,rdi
    0x2c9111a: call   1f1e200 <GameCore::Interfaces::IPlayerUnits1::IPlayerUnits1()@plt>
    0x2c9111f: mov    rax,QWORD PTR [rip+0xe768aa]        # 3b079d0 <vtable for GameCore::Exports::PlayerUnits+0x17d10>
    0x2c91126: add    rax,0x10
    0x2c9112a: mov    QWORD PTR [rbx],rax
    0x2c9112d: mov    QWORD PTR [rbx+0x8],r14
    0x2c91131: mov    QWORD PTR [rbx+0x10],0x0
    0x2c91139: mov    DWORD PTR [rbx+0x18],0x1
    0x2c91140: add    rsp,0x8
    0x2c91144: pop    rbx
    0x2c91145: pop    r14
    0x2c91147: ret
    */
    throw "TODO: reconstruct 0x2c91110";
}
// XP2 pending 0x2c91150
GameCore::Exports::PlayerUnits::PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits) {
    /* XP2 assembly
    0x2c91150: push   r14
    0x2c91152: push   rbx
    0x2c91153: push   rax
    0x2c91154: mov    r14,rsi
    0x2c91157: mov    rbx,rdi
    0x2c9115a: call   1f1e200 <GameCore::Interfaces::IPlayerUnits1::IPlayerUnits1()@plt>
    0x2c9115f: mov    rax,QWORD PTR [rip+0xe7686a]        # 3b079d0 <vtable for GameCore::Exports::PlayerUnits+0x17d10>
    0x2c91166: add    rax,0x10
    0x2c9116a: mov    QWORD PTR [rbx],rax
    0x2c9116d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c91175: mov    QWORD PTR [rbx+0x10],r14
    0x2c91179: mov    DWORD PTR [rbx+0x18],0x1
    0x2c91180: add    rsp,0x8
    0x2c91184: pop    rbx
    0x2c91185: pop    r14
    0x2c91187: ret
    */
    throw "TODO: reconstruct 0x2c91150";
}
// XP2 pending 0x2c91190
GameCore::Exports::PlayerUnits::~PlayerUnits() {
    /* XP2 assembly
    0x2c91190: ret
    */
    throw "TODO: reconstruct 0x2c91190";
}
// XP2 pending 0x2c911a0
void * GameCore::Exports::PlayerUnits::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c911a0: push   r15
    0x2c911a2: push   r14
    0x2c911a4: push   rbx
    0x2c911a5: mov    r15,rdx
    0x2c911a8: mov    rbx,rsi
    0x2c911ab: mov    r14,rdi
    0x2c911ae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c911b3: mov    rcx,rdx
    0x2c911b6: mov    rdi,rbx
    0x2c911b9: mov    rsi,r15
    0x2c911bc: mov    rdx,rax
    0x2c911bf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c911c4: test   al,al
    0x2c911c6: jne    2c911e2
    0x2c911c8: call   1e9c3f0 <GameCore::Interfaces::IPlayerUnits1::GetInterfaceId()@plt>
    0x2c911cd: mov    rcx,rdx
    0x2c911d0: mov    rdi,rbx
    0x2c911d3: mov    rsi,r15
    0x2c911d6: mov    rdx,rax
    0x2c911d9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c911de: test   al,al
    0x2c911e0: je     2c911ec
    0x2c911e2: mov    rdi,r14
    0x2c911e5: call   1dff200 <GameCore::Exports::PlayerUnits::IncrementReference()@plt>
    0x2c911ea: jmp    2c911ef
    0x2c911ec: xor    r14d,r14d
    0x2c911ef: mov    rax,r14
    0x2c911f2: pop    rbx
    0x2c911f3: pop    r14
    0x2c911f5: pop    r15
    0x2c911f7: ret
    */
    throw "TODO: reconstruct 0x2c911a0";
}
// XP2 pending 0x2c91210
GameCore::Interfaces::IUnit1 * GameCore::Exports::PlayerUnits::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x2c91210: push   r15
    0x2c91212: push   r14
    0x2c91214: push   rbx
    0x2c91215: mov    rax,rdi
    0x2c91218: mov    rdi,QWORD PTR [rax+0x8]
    0x2c9121c: test   rdi,rdi
    0x2c9121f: je     2c91248
    0x2c91221: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2c91226: mov    rbx,rax
    0x2c91229: test   rbx,rbx
    0x2c9122c: je     2c91273
    0x2c9122e: mov    edi,0x28
    0x2c91233: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c91238: mov    r15,rax
    0x2c9123b: mov    rdi,r15
    0x2c9123e: mov    rsi,rbx
    0x2c91241: call   1efef30 <GameCore::Exports::Unit::Unit(GameCore::Unit::Instance*)@plt>
    0x2c91246: jmp    2c91276
    0x2c91248: mov    rdi,QWORD PTR [rax+0x10]
    0x2c9124c: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2c91251: mov    rbx,rax
    0x2c91254: test   rbx,rbx
    0x2c91257: je     2c91273
    0x2c91259: mov    edi,0x28
    0x2c9125e: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c91263: mov    r15,rax
    0x2c91266: mov    rdi,r15
    0x2c91269: mov    rsi,rbx
    0x2c9126c: call   1e5a220 <GameCore::Exports::Unit::Unit(GameCore::Cache::Unit::Instance const*)@plt>
    0x2c91271: jmp    2c91276
    0x2c91273: xor    r15d,r15d
    0x2c91276: mov    rax,r15
    0x2c91279: pop    rbx
    0x2c9127a: pop    r14
    0x2c9127c: pop    r15
    0x2c9127e: ret
    0x2c9127f: jmp    2c91281
    0x2c91281: mov    r14,rax
    0x2c91284: mov    rdi,r15
    0x2c91287: call   1ec3980 <GameCore::Exports::Unit::operator delete(void*)@plt>
    0x2c9128c: mov    rdi,r14
    0x2c9128f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c91210";
}
// XP2 pending 0x2c912a0
uint GameCore::Exports::PlayerUnits::GetSize() const {
    /* XP2 assembly
    0x2c912a0: push   rax
    0x2c912a1: mov    rax,rdi
    0x2c912a4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c912a8: test   rdi,rdi
    0x2c912ab: je     2c912bb
    0x2c912ad: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2c912b2: mov    rdi,rax
    0x2c912b5: pop    rax
    0x2c912b6: jmp    1e72c70 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x2c912bb: mov    rdi,QWORD PTR [rax+0x10]
    0x2c912bf: call   1eee880 <GameCore::Cache::Player::Units::GetList() const@plt>
    0x2c912c4: mov    rdi,rax
    0x2c912c7: pop    rax
    0x2c912c8: jmp    1ed8f90 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Size() const@plt>
    */
    throw "TODO: reconstruct 0x2c912a0";
}
// XP2 pending 0x2c912d0
GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator GameCore::Exports::PlayerUnits::Begin() const {
    /* XP2 assembly
    0x2c912d0: push   rax
    0x2c912d1: mov    rax,rdi
    0x2c912d4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c912d8: test   rdi,rdi
    0x2c912db: je     2c912f0
    0x2c912dd: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2c912e2: mov    QWORD PTR [rsp],rax
    0x2c912e6: mov    rdi,rsp
    0x2c912e9: call   1f4e840 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c912ee: pop    rcx
    0x2c912ef: ret
    0x2c912f0: mov    rdi,QWORD PTR [rax+0x10]
    0x2c912f4: call   1f4f1d0 <GameCore::Cache::Player::Units::Begin() const@plt>
    0x2c912f9: mov    QWORD PTR [rsp],rax
    0x2c912fd: mov    rdi,rsp
    0x2c91300: call   1ea97f0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91305: pop    rcx
    0x2c91306: ret
    */
    throw "TODO: reconstruct 0x2c912d0";
}
// XP2 pending 0x2c91350
GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator GameCore::Exports::PlayerUnits::Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const {
    /* XP2 assembly
    0x2c91350: push   rbx
    0x2c91351: sub    rsp,0x10
    0x2c91355: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c9135a: je     2c9137b
    0x2c9135c: lea    rbx,[rsp+0x8]
    0x2c91361: mov    rdi,rbx
    0x2c91364: call   1eb7350 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::const_iterator(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c91369: mov    rdi,rbx
    0x2c9136c: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c91371: mov    rdi,rbx
    0x2c91374: call   1f35ef0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91379: jmp    2c91398
    0x2c9137b: lea    rbx,[rsp+0x8]
    0x2c91380: mov    rdi,rbx
    0x2c91383: call   1ee2380 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::const_iterator(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c91388: mov    rdi,rbx
    0x2c9138b: call   1f77590 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c91390: mov    rdi,rbx
    0x2c91393: call   1ea97f0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91398: add    rsp,0x10
    0x2c9139c: pop    rbx
    0x2c9139d: ret
    */
    throw "TODO: reconstruct 0x2c91350";
}
// XP2 pending 0x2c91310
GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator GameCore::Exports::PlayerUnits::End() const {
    /* XP2 assembly
    0x2c91310: push   rax
    0x2c91311: mov    rax,rdi
    0x2c91314: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91318: test   rdi,rdi
    0x2c9131b: je     2c91330
    0x2c9131d: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2c91322: mov    QWORD PTR [rsp],rax
    0x2c91326: mov    rdi,rsp
    0x2c91329: call   1f4e840 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c9132e: pop    rcx
    0x2c9132f: ret
    0x2c91330: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91334: call   1e1d150 <GameCore::Cache::Player::Units::End() const@plt>
    0x2c91339: mov    QWORD PTR [rsp],rax
    0x2c9133d: mov    rdi,rsp
    0x2c91340: call   1ea97f0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c91345: pop    rcx
    0x2c91346: ret
    */
    throw "TODO: reconstruct 0x2c91310";
}
// XP2 pending 0x2c913a0
GameCore::Interfaces::IUnit1 * GameCore::Exports::PlayerUnits::Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const {
    /* XP2 assembly
    0x2c913a0: push   r14
    0x2c913a2: push   rbx
    0x2c913a3: push   rax
    0x2c913a4: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c913a9: je     2c913db
    0x2c913ab: mov    rbx,rsp
    0x2c913ae: mov    rdi,rbx
    0x2c913b1: call   1f84b50 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::iterator(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c913b6: mov    rdi,rbx
    0x2c913b9: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c913be: mov    r14,rax
    0x2c913c1: mov    edi,0x28
    0x2c913c6: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c913cb: mov    rbx,rax
    0x2c913ce: mov    rdi,rbx
    0x2c913d1: mov    rsi,r14
    0x2c913d4: call   1efef30 <GameCore::Exports::Unit::Unit(GameCore::Unit::Instance*)@plt>
    0x2c913d9: jmp    2c91409
    0x2c913db: mov    rbx,rsp
    0x2c913de: mov    rdi,rbx
    0x2c913e1: call   1f9ab20 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::iterator(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c913e6: mov    rdi,rbx
    0x2c913e9: call   1fa37a0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c913ee: mov    r14,rax
    0x2c913f1: mov    edi,0x28
    0x2c913f6: call   1eb5ea0 <GameCore::Exports::Unit::operator new(unsigned long)@plt>
    0x2c913fb: mov    rbx,rax
    0x2c913fe: mov    rdi,rbx
    0x2c91401: mov    rsi,r14
    0x2c91404: call   1e5a220 <GameCore::Exports::Unit::Unit(GameCore::Cache::Unit::Instance const*)@plt>
    0x2c91409: mov    rax,rbx
    0x2c9140c: add    rsp,0x8
    0x2c91410: pop    rbx
    0x2c91411: pop    r14
    0x2c91413: ret
    0x2c91414: jmp    2c91416
    0x2c91416: mov    r14,rax
    0x2c91419: mov    rdi,rbx
    0x2c9141c: call   1ec3980 <GameCore::Exports::Unit::operator delete(void*)@plt>
    0x2c91421: mov    rdi,r14
    0x2c91424: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c913a0";
}
// XP2 pending 0x2c91200
void GameCore::Exports::PlayerUnits::Destroy() {
    /* XP2 assembly
    0x2c91200: jmp    1f24130 <GameCore::Exports::PlayerUnits::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c91200";
}
// XP2 pending 0x2c91470
unsigned int GameCore::Exports::PlayerUnits::IncrementReference() {
    /* XP2 assembly
    0x2c91470: mov    eax,DWORD PTR [rdi+0x18]
    0x2c91473: add    eax,0x1
    0x2c91476: mov    DWORD PTR [rdi+0x18],eax
    0x2c91479: ret
    */
    throw "TODO: reconstruct 0x2c91470";
}
// XP2 pending 0x2c91480
unsigned int GameCore::Exports::PlayerUnits::DecrementReference() {
    /* XP2 assembly
    0x2c91480: mov    eax,DWORD PTR [rdi+0x18]
    0x2c91483: cmp    eax,0x1
    0x2c91486: jne    2c91495
    0x2c91488: push   rax
    0x2c91489: call   1f116c0 <GameCore::Exports::PlayerUnits::operator delete(void*)@plt>
    0x2c9148e: xor    eax,eax
    0x2c91490: add    rsp,0x8
    0x2c91494: ret
    0x2c91495: add    eax,0xffffffff
    0x2c91498: mov    DWORD PTR [rdi+0x18],eax
    0x2c9149b: ret
    */
    throw "TODO: reconstruct 0x2c91480";
}
// XP2 pending 0x2c910f0
void GameCore::Exports::PlayerUnits::operator delete(void * p) {
    /* XP2 assembly
    0x2c910f0: push   rax
    0x2c910f1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c910f6: pop    rax
    0x2c910f7: ret
    0x2c910f8: mov    rdi,rax
    0x2c910fb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c910f0";
}
// XP2 pending 0x2c91100
void * GameCore::Exports::PlayerUnits::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c91100: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c91100";
}
#endif // XP2 scaffold
