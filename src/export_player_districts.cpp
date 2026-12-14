
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerDistricts
// XP2 pending 0x2c8f200
GameCore::Exports::PlayerDistricts::PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts) {
    /* XP2 assembly
    0x2c8f200: push   r14
    0x2c8f202: push   rbx
    0x2c8f203: push   rax
    0x2c8f204: mov    r14,rsi
    0x2c8f207: mov    rbx,rdi
    0x2c8f20a: call   1eb0ae0 <GameCore::Interfaces::IPlayerDistricts1::IPlayerDistricts1()@plt>
    0x2c8f20f: mov    rax,QWORD PTR [rip+0xe8a03a]        # 3b19250 <vtable for GameCore::Exports::PlayerDistricts+0x29ee0>
    0x2c8f216: add    rax,0x10
    0x2c8f21a: mov    QWORD PTR [rbx],rax
    0x2c8f21d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8f221: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8f229: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8f230: add    rsp,0x8
    0x2c8f234: pop    rbx
    0x2c8f235: pop    r14
    0x2c8f237: ret
    */
    throw "TODO: reconstruct 0x2c8f200";
}
// XP2 pending 0x2c8f240
GameCore::Exports::PlayerDistricts::PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts) {
    /* XP2 assembly
    0x2c8f240: push   r14
    0x2c8f242: push   rbx
    0x2c8f243: push   rax
    0x2c8f244: mov    r14,rsi
    0x2c8f247: mov    rbx,rdi
    0x2c8f24a: call   1eb0ae0 <GameCore::Interfaces::IPlayerDistricts1::IPlayerDistricts1()@plt>
    0x2c8f24f: mov    rax,QWORD PTR [rip+0xe89ffa]        # 3b19250 <vtable for GameCore::Exports::PlayerDistricts+0x29ee0>
    0x2c8f256: add    rax,0x10
    0x2c8f25a: mov    QWORD PTR [rbx],rax
    0x2c8f25d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8f265: mov    QWORD PTR [rbx+0x10],r14
    0x2c8f269: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8f270: add    rsp,0x8
    0x2c8f274: pop    rbx
    0x2c8f275: pop    r14
    0x2c8f277: ret
    */
    throw "TODO: reconstruct 0x2c8f240";
}
// XP2 pending 0x2c8f280
GameCore::Exports::PlayerDistricts::~PlayerDistricts() {
    /* XP2 assembly
    0x2c8f280: ret
    */
    throw "TODO: reconstruct 0x2c8f280";
}
// XP2 pending 0x2c8f290
void * GameCore::Exports::PlayerDistricts::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8f290: push   r15
    0x2c8f292: push   r14
    0x2c8f294: push   rbx
    0x2c8f295: mov    r15,rdx
    0x2c8f298: mov    rbx,rsi
    0x2c8f29b: mov    r14,rdi
    0x2c8f29e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8f2a3: mov    rcx,rdx
    0x2c8f2a6: mov    rdi,rbx
    0x2c8f2a9: mov    rsi,r15
    0x2c8f2ac: mov    rdx,rax
    0x2c8f2af: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8f2b4: test   al,al
    0x2c8f2b6: jne    2c8f2d2
    0x2c8f2b8: call   1e18800 <GameCore::Interfaces::IPlayerDistricts1::GetInterfaceId()@plt>
    0x2c8f2bd: mov    rcx,rdx
    0x2c8f2c0: mov    rdi,rbx
    0x2c8f2c3: mov    rsi,r15
    0x2c8f2c6: mov    rdx,rax
    0x2c8f2c9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8f2ce: test   al,al
    0x2c8f2d0: je     2c8f2dc
    0x2c8f2d2: mov    rdi,r14
    0x2c8f2d5: call   1eb9d40 <GameCore::Exports::PlayerDistricts::IncrementReference()@plt>
    0x2c8f2da: jmp    2c8f2df
    0x2c8f2dc: xor    r14d,r14d
    0x2c8f2df: mov    rax,r14
    0x2c8f2e2: pop    rbx
    0x2c8f2e3: pop    r14
    0x2c8f2e5: pop    r15
    0x2c8f2e7: ret
    */
    throw "TODO: reconstruct 0x2c8f290";
}
// XP2 pending 0x2c8f300
uint GameCore::Exports::PlayerDistricts::GetSize() const {
    /* XP2 assembly
    0x2c8f300: push   rax
    0x2c8f301: mov    rax,rdi
    0x2c8f304: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8f308: test   rdi,rdi
    0x2c8f30b: je     2c8f31b
    0x2c8f30d: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x2c8f312: mov    rdi,rax
    0x2c8f315: pop    rax
    0x2c8f316: jmp    1f562d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Size() const@plt>
    0x2c8f31b: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8f31f: call   1f8c320 <GameCore::Cache::Player::Districts::GetList() const@plt>
    0x2c8f324: mov    rdi,rax
    0x2c8f327: pop    rax
    0x2c8f328: jmp    1eedab0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Size() const@plt>
    */
    throw "TODO: reconstruct 0x2c8f300";
}
// XP2 pending 0x2c8f330
GameCore::Interfaces::IDistrict1 * GameCore::Exports::PlayerDistricts::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x2c8f330: push   r15
    0x2c8f332: push   r14
    0x2c8f334: push   rbx
    0x2c8f335: mov    rax,rdi
    0x2c8f338: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8f33c: test   rdi,rdi
    0x2c8f33f: je     2c8f368
    0x2c8f341: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2c8f346: mov    rbx,rax
    0x2c8f349: test   rbx,rbx
    0x2c8f34c: je     2c8f393
    0x2c8f34e: mov    edi,0x20
    0x2c8f353: call   1e09230 <GameCore::Exports::District::operator new(unsigned long)@plt>
    0x2c8f358: mov    r15,rax
    0x2c8f35b: mov    rdi,r15
    0x2c8f35e: mov    rsi,rbx
    0x2c8f361: call   1e9eee0 <GameCore::Exports::District::District(GameCore::District::Instance*)@plt>
    0x2c8f366: jmp    2c8f396
    0x2c8f368: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8f36c: call   1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x2c8f371: mov    rbx,rax
    0x2c8f374: test   rbx,rbx
    0x2c8f377: je     2c8f393
    0x2c8f379: mov    edi,0x20
    0x2c8f37e: call   1e09230 <GameCore::Exports::District::operator new(unsigned long)@plt>
    0x2c8f383: mov    r15,rax
    0x2c8f386: mov    rdi,r15
    0x2c8f389: mov    rsi,rbx
    0x2c8f38c: call   1e73450 <GameCore::Exports::District::District(GameCore::Cache::District::Instance const*)@plt>
    0x2c8f391: jmp    2c8f396
    0x2c8f393: xor    r15d,r15d
    0x2c8f396: mov    rax,r15
    0x2c8f399: pop    rbx
    0x2c8f39a: pop    r14
    0x2c8f39c: pop    r15
    0x2c8f39e: ret
    0x2c8f39f: jmp    2c8f3a1
    0x2c8f3a1: mov    r14,rax
    0x2c8f3a4: mov    rdi,r15
    0x2c8f3a7: call   1f90a60 <GameCore::Exports::District::operator delete(void*)@plt>
    0x2c8f3ac: mov    rdi,r14
    0x2c8f3af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8f330";
}
// XP2 pending 0x2c8f3c0
GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator GameCore::Exports::PlayerDistricts::Begin() const {
    /* XP2 assembly
    0x2c8f3c0: push   rax
    0x2c8f3c1: mov    rax,rdi
    0x2c8f3c4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8f3c8: test   rdi,rdi
    0x2c8f3cb: je     2c8f3e0
    0x2c8f3cd: call   1ee8de0 <GameCore::Player::Districts::Begin()@plt>
    0x2c8f3d2: mov    QWORD PTR [rsp],rax
    0x2c8f3d6: mov    rdi,rsp
    0x2c8f3d9: call   1e51730 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c8f3de: pop    rcx
    0x2c8f3df: ret
    0x2c8f3e0: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8f3e4: call   1e5e3b0 <GameCore::Cache::Player::Districts::Begin() const@plt>
    0x2c8f3e9: mov    QWORD PTR [rsp],rax
    0x2c8f3ed: mov    rdi,rsp
    0x2c8f3f0: call   1f23580 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8f3f5: pop    rcx
    0x2c8f3f6: ret
    */
    throw "TODO: reconstruct 0x2c8f3c0";
}
// XP2 pending 0x2c8f440
GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator GameCore::Exports::PlayerDistricts::Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const {
    /* XP2 assembly
    0x2c8f440: push   rbx
    0x2c8f441: sub    rsp,0x10
    0x2c8f445: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c8f44a: je     2c8f46b
    0x2c8f44c: lea    rbx,[rsp+0x8]
    0x2c8f451: mov    rdi,rbx
    0x2c8f454: call   1e09880 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::const_iterator(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c8f459: mov    rdi,rbx
    0x2c8f45c: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8f461: mov    rdi,rbx
    0x2c8f464: call   1e76d50 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8f469: jmp    2c8f488
    0x2c8f46b: lea    rbx,[rsp+0x8]
    0x2c8f470: mov    rdi,rbx
    0x2c8f473: call   1e1ebc0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::const_iterator::const_iterator(ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c8f478: mov    rdi,rbx
    0x2c8f47b: call   1f194e0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8f480: mov    rdi,rbx
    0x2c8f483: call   1f23580 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8f488: add    rsp,0x10
    0x2c8f48c: pop    rbx
    0x2c8f48d: ret
    */
    throw "TODO: reconstruct 0x2c8f440";
}
// XP2 pending 0x2c8f400
GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator GameCore::Exports::PlayerDistricts::End() const {
    /* XP2 assembly
    0x2c8f400: push   rax
    0x2c8f401: mov    rax,rdi
    0x2c8f404: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8f408: test   rdi,rdi
    0x2c8f40b: je     2c8f420
    0x2c8f40d: call   1ee00d0 <GameCore::Player::Districts::End()@plt>
    0x2c8f412: mov    QWORD PTR [rsp],rax
    0x2c8f416: mov    rdi,rsp
    0x2c8f419: call   1e51730 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c8f41e: pop    rcx
    0x2c8f41f: ret
    0x2c8f420: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8f424: call   1f10460 <GameCore::Cache::Player::Districts::End() const@plt>
    0x2c8f429: mov    QWORD PTR [rsp],rax
    0x2c8f42d: mov    rdi,rsp
    0x2c8f430: call   1f23580 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8f435: pop    rcx
    0x2c8f436: ret
    */
    throw "TODO: reconstruct 0x2c8f400";
}
// XP2 pending 0x2c8f490
GameCore::Interfaces::IDistrict1 * GameCore::Exports::PlayerDistricts::Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const {
    /* XP2 assembly
    0x2c8f490: push   r14
    0x2c8f492: push   rbx
    0x2c8f493: push   rax
    0x2c8f494: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c8f499: je     2c8f4cb
    0x2c8f49b: mov    rbx,rsp
    0x2c8f49e: mov    rdi,rbx
    0x2c8f4a1: call   1eca050 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::iterator(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c8f4a6: mov    rdi,rbx
    0x2c8f4a9: call   1e379a0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c8f4ae: mov    r14,rax
    0x2c8f4b1: mov    edi,0x20
    0x2c8f4b6: call   1e09230 <GameCore::Exports::District::operator new(unsigned long)@plt>
    0x2c8f4bb: mov    rbx,rax
    0x2c8f4be: mov    rdi,rbx
    0x2c8f4c1: mov    rsi,r14
    0x2c8f4c4: call   1e9eee0 <GameCore::Exports::District::District(GameCore::District::Instance*)@plt>
    0x2c8f4c9: jmp    2c8f4f9
    0x2c8f4cb: mov    rbx,rsp
    0x2c8f4ce: mov    rdi,rbx
    0x2c8f4d1: call   1efb3b0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::iterator::iterator(ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c8f4d6: mov    rdi,rbx
    0x2c8f4d9: call   1f87a40 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c8f4de: mov    r14,rax
    0x2c8f4e1: mov    edi,0x20
    0x2c8f4e6: call   1e09230 <GameCore::Exports::District::operator new(unsigned long)@plt>
    0x2c8f4eb: mov    rbx,rax
    0x2c8f4ee: mov    rdi,rbx
    0x2c8f4f1: mov    rsi,r14
    0x2c8f4f4: call   1e73450 <GameCore::Exports::District::District(GameCore::Cache::District::Instance const*)@plt>
    0x2c8f4f9: mov    rax,rbx
    0x2c8f4fc: add    rsp,0x8
    0x2c8f500: pop    rbx
    0x2c8f501: pop    r14
    0x2c8f503: ret
    0x2c8f504: jmp    2c8f506
    0x2c8f506: mov    r14,rax
    0x2c8f509: mov    rdi,rbx
    0x2c8f50c: call   1f90a60 <GameCore::Exports::District::operator delete(void*)@plt>
    0x2c8f511: mov    rdi,r14
    0x2c8f514: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8f490";
}
// XP2 pending 0x2c8f2f0
void GameCore::Exports::PlayerDistricts::Destroy() {
    /* XP2 assembly
    0x2c8f2f0: jmp    1ed0c60 <GameCore::Exports::PlayerDistricts::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8f2f0";
}
// XP2 pending 0x2c8f560
unsigned int GameCore::Exports::PlayerDistricts::IncrementReference() {
    /* XP2 assembly
    0x2c8f560: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8f563: add    eax,0x1
    0x2c8f566: mov    DWORD PTR [rdi+0x18],eax
    0x2c8f569: ret
    */
    throw "TODO: reconstruct 0x2c8f560";
}
// XP2 pending 0x2c8f570
unsigned int GameCore::Exports::PlayerDistricts::DecrementReference() {
    /* XP2 assembly
    0x2c8f570: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8f573: cmp    eax,0x1
    0x2c8f576: jne    2c8f585
    0x2c8f578: push   rax
    0x2c8f579: call   1f19dd0 <GameCore::Exports::PlayerDistricts::operator delete(void*)@plt>
    0x2c8f57e: xor    eax,eax
    0x2c8f580: add    rsp,0x8
    0x2c8f584: ret
    0x2c8f585: add    eax,0xffffffff
    0x2c8f588: mov    DWORD PTR [rdi+0x18],eax
    0x2c8f58b: ret
    */
    throw "TODO: reconstruct 0x2c8f570";
}
// XP2 pending 0x2c8f1e0
void GameCore::Exports::PlayerDistricts::operator delete(void * p) {
    /* XP2 assembly
    0x2c8f1e0: push   rax
    0x2c8f1e1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8f1e6: pop    rax
    0x2c8f1e7: ret
    0x2c8f1e8: mov    rdi,rax
    0x2c8f1eb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8f1e0";
}
// XP2 pending 0x2c8f1f0
void * GameCore::Exports::PlayerDistricts::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8f1f0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8f1f0";
}
#endif // XP2 scaffold
