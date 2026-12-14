
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCities
// XP2 pending 0x2c8d280
GameCore::Exports::PlayerCities::PlayerCities(GameCore::Player::Cities * pkPlayerCities) {
    /* XP2 assembly
    0x2c8d280: push   r14
    0x2c8d282: push   rbx
    0x2c8d283: push   rax
    0x2c8d284: mov    r14,rsi
    0x2c8d287: mov    rbx,rdi
    0x2c8d28a: call   1f41b30 <GameCore::Interfaces::IPlayerCities1::IPlayerCities1()@plt>
    0x2c8d28f: mov    rax,QWORD PTR [rip+0xe90d92]        # 3b1e028 <vtable for GameCore::Exports::PlayerCities+0x2f308>
    0x2c8d296: add    rax,0x10
    0x2c8d29a: mov    QWORD PTR [rbx],rax
    0x2c8d29d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8d2a1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8d2a9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8d2b0: add    rsp,0x8
    0x2c8d2b4: pop    rbx
    0x2c8d2b5: pop    r14
    0x2c8d2b7: ret
    */
    throw "TODO: reconstruct 0x2c8d280";
}
// XP2 pending 0x2c8d2c0
GameCore::Exports::PlayerCities::PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities) {
    /* XP2 assembly
    0x2c8d2c0: push   r14
    0x2c8d2c2: push   rbx
    0x2c8d2c3: push   rax
    0x2c8d2c4: mov    r14,rsi
    0x2c8d2c7: mov    rbx,rdi
    0x2c8d2ca: call   1f41b30 <GameCore::Interfaces::IPlayerCities1::IPlayerCities1()@plt>
    0x2c8d2cf: mov    rax,QWORD PTR [rip+0xe90d52]        # 3b1e028 <vtable for GameCore::Exports::PlayerCities+0x2f308>
    0x2c8d2d6: add    rax,0x10
    0x2c8d2da: mov    QWORD PTR [rbx],rax
    0x2c8d2dd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8d2e5: mov    QWORD PTR [rbx+0x10],r14
    0x2c8d2e9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8d2f0: add    rsp,0x8
    0x2c8d2f4: pop    rbx
    0x2c8d2f5: pop    r14
    0x2c8d2f7: ret
    */
    throw "TODO: reconstruct 0x2c8d2c0";
}
// XP2 pending 0x2c8d300
GameCore::Exports::PlayerCities::~PlayerCities() {
    /* XP2 assembly
    0x2c8d300: ret
    */
    throw "TODO: reconstruct 0x2c8d300";
}
// XP2 pending 0x2c8d310
void * GameCore::Exports::PlayerCities::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8d310: push   r15
    0x2c8d312: push   r14
    0x2c8d314: push   rbx
    0x2c8d315: mov    r15,rdx
    0x2c8d318: mov    rbx,rsi
    0x2c8d31b: mov    r14,rdi
    0x2c8d31e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8d323: mov    rcx,rdx
    0x2c8d326: mov    rdi,rbx
    0x2c8d329: mov    rsi,r15
    0x2c8d32c: mov    rdx,rax
    0x2c8d32f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8d334: test   al,al
    0x2c8d336: jne    2c8d352
    0x2c8d338: call   1e21830 <GameCore::Interfaces::IPlayerCities1::GetInterfaceId()@plt>
    0x2c8d33d: mov    rcx,rdx
    0x2c8d340: mov    rdi,rbx
    0x2c8d343: mov    rsi,r15
    0x2c8d346: mov    rdx,rax
    0x2c8d349: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8d34e: test   al,al
    0x2c8d350: je     2c8d35c
    0x2c8d352: mov    rdi,r14
    0x2c8d355: call   1e5bfc0 <GameCore::Exports::PlayerCities::IncrementReference()@plt>
    0x2c8d35a: jmp    2c8d35f
    0x2c8d35c: xor    r14d,r14d
    0x2c8d35f: mov    rax,r14
    0x2c8d362: pop    rbx
    0x2c8d363: pop    r14
    0x2c8d365: pop    r15
    0x2c8d367: ret
    */
    throw "TODO: reconstruct 0x2c8d310";
}
// XP2 pending 0x2c8d380
int GameCore::Exports::PlayerCities::GetNetAmenities() const {
    /* XP2 assembly
    0x2c8d380: push   rbp
    0x2c8d381: push   r15
    0x2c8d383: push   r14
    0x2c8d385: push   r13
    0x2c8d387: push   r12
    0x2c8d389: push   rbx
    0x2c8d38a: sub    rsp,0x18
    0x2c8d38e: mov    r14,rdi
    0x2c8d391: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8d395: test   rdi,rdi
    0x2c8d398: je     2c8d437
    0x2c8d39e: call   1f11760 <GameCore::Player::Cities::begin()@plt>
    0x2c8d3a3: mov    QWORD PTR [rsp+0x10],rax
    0x2c8d3a8: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8d3ac: call   1e8e6c0 <GameCore::Player::Cities::end()@plt>
    0x2c8d3b1: mov    QWORD PTR [rsp+0x8],rax
    0x2c8d3b6: lea    rdi,[rsp+0x10]
    0x2c8d3bb: lea    rsi,[rsp+0x8]
    0x2c8d3c0: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2c8d3c5: xor    ebp,ebp
    0x2c8d3c7: test   al,al
    0x2c8d3c9: je     2c8d4d6
    0x2c8d3cf: xor    r13d,r13d
    0x2c8d3d2: lea    r12,[rsp+0x10]
    0x2c8d3d7: lea    r15,[rsp+0x8]
    0x2c8d3dc: nop    DWORD PTR [rax+0x0]
    0x2c8d3e0: mov    rdi,r12
    0x2c8d3e3: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2c8d3e8: mov    rdi,rax
    0x2c8d3eb: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x2c8d3f0: mov    rbx,rax
    0x2c8d3f3: mov    rdi,rbx
    0x2c8d3f6: call   1fb87b0 <GameCore::City::Growth::GetAmenities() const@plt>
    0x2c8d3fb: mov    ebp,eax
    0x2c8d3fd: mov    rdi,rbx
    0x2c8d400: call   1f736d0 <GameCore::City::Growth::GetAmenitiesNeeded() const@plt>
    0x2c8d405: add    ebp,r13d
    0x2c8d408: sub    ebp,eax
    0x2c8d40a: mov    rdi,r12
    0x2c8d40d: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2c8d412: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8d416: call   1e8e6c0 <GameCore::Player::Cities::end()@plt>
    0x2c8d41b: mov    QWORD PTR [rsp+0x8],rax
    0x2c8d420: mov    rdi,r12
    0x2c8d423: mov    rsi,r15
    0x2c8d426: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2c8d42b: mov    r13d,ebp
    0x2c8d42e: test   al,al
    0x2c8d430: jne    2c8d3e0
    0x2c8d432: jmp    2c8d4d6
    0x2c8d437: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8d43b: test   rdi,rdi
    0x2c8d43e: je     2c8d4d4
    0x2c8d444: call   1e866c0 <GameCore::Cache::Player::Cities::begin() const@plt>
    0x2c8d449: mov    QWORD PTR [rsp+0x10],rax
    0x2c8d44e: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8d452: call   1f14f80 <GameCore::Cache::Player::Cities::end() const@plt>
    0x2c8d457: mov    QWORD PTR [rsp+0x8],rax
    0x2c8d45c: lea    rdi,[rsp+0x10]
    0x2c8d461: lea    rsi,[rsp+0x8]
    0x2c8d466: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8d46b: xor    ebp,ebp
    0x2c8d46d: test   al,al
    0x2c8d46f: je     2c8d4d6
    0x2c8d471: xor    r13d,r13d
    0x2c8d474: lea    r12,[rsp+0x10]
    0x2c8d479: lea    r15,[rsp+0x8]
    0x2c8d47e: xchg   ax,ax
    0x2c8d480: mov    rdi,r12
    0x2c8d483: call   1e61a50 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator->()@plt>
    0x2c8d488: mov    rdi,rax
    0x2c8d48b: call   1e54e50 <GameCore::Cache::City::Instance::GetGrowth() const@plt>
    0x2c8d490: mov    rbx,rax
    0x2c8d493: mov    rdi,rbx
    0x2c8d496: call   1fb9778 <GameCore::Cache::City::Growth::GetAmenities() const@plt>
    0x2c8d49b: mov    ebp,eax
    0x2c8d49d: mov    rdi,rbx
    0x2c8d4a0: call   1fb8aa8 <GameCore::Cache::City::Growth::GetAmenitiesNeeded() const@plt>
    0x2c8d4a5: add    ebp,r13d
    0x2c8d4a8: sub    ebp,eax
    0x2c8d4aa: mov    rdi,r12
    0x2c8d4ad: call   1eda7d0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8d4b2: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8d4b6: call   1f14f80 <GameCore::Cache::Player::Cities::end() const@plt>
    0x2c8d4bb: mov    QWORD PTR [rsp+0x8],rax
    0x2c8d4c0: mov    rdi,r12
    0x2c8d4c3: mov    rsi,r15
    0x2c8d4c6: call   1e58a70 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2c8d4cb: mov    r13d,ebp
    0x2c8d4ce: test   al,al
    0x2c8d4d0: jne    2c8d480
    0x2c8d4d2: jmp    2c8d4d6
    0x2c8d4d4: xor    ebp,ebp
    0x2c8d4d6: mov    eax,ebp
    0x2c8d4d8: add    rsp,0x18
    0x2c8d4dc: pop    rbx
    0x2c8d4dd: pop    r12
    0x2c8d4df: pop    r13
    0x2c8d4e1: pop    r14
    0x2c8d4e3: pop    r15
    0x2c8d4e5: pop    rbp
    0x2c8d4e6: ret
    */
    throw "TODO: reconstruct 0x2c8d380";
}
// XP2 pending 0x2c8d4f0
GameCore::Interfaces::ICity1 * GameCore::Exports::PlayerCities::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x2c8d4f0: push   r15
    0x2c8d4f2: push   r14
    0x2c8d4f4: push   rbx
    0x2c8d4f5: mov    rax,rdi
    0x2c8d4f8: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8d4fc: test   rdi,rdi
    0x2c8d4ff: je     2c8d528
    0x2c8d501: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2c8d506: mov    rbx,rax
    0x2c8d509: test   rbx,rbx
    0x2c8d50c: je     2c8d553
    0x2c8d50e: mov    edi,0x20
    0x2c8d513: call   1f7c910 <GameCore::Exports::City::operator new(unsigned long)@plt>
    0x2c8d518: mov    r15,rax
    0x2c8d51b: mov    rdi,r15
    0x2c8d51e: mov    rsi,rbx
    0x2c8d521: call   1e45eb0 <GameCore::Exports::City::City(GameCore::City::Instance*)@plt>
    0x2c8d526: jmp    2c8d556
    0x2c8d528: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8d52c: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x2c8d531: mov    rbx,rax
    0x2c8d534: test   rbx,rbx
    0x2c8d537: je     2c8d553
    0x2c8d539: mov    edi,0x20
    0x2c8d53e: call   1f7c910 <GameCore::Exports::City::operator new(unsigned long)@plt>
    0x2c8d543: mov    r15,rax
    0x2c8d546: mov    rdi,r15
    0x2c8d549: mov    rsi,rbx
    0x2c8d54c: call   1dffbb0 <GameCore::Exports::City::City(GameCore::Cache::City::Instance const*)@plt>
    0x2c8d551: jmp    2c8d556
    0x2c8d553: xor    r15d,r15d
    0x2c8d556: mov    rax,r15
    0x2c8d559: pop    rbx
    0x2c8d55a: pop    r14
    0x2c8d55c: pop    r15
    0x2c8d55e: ret
    0x2c8d55f: jmp    2c8d561
    0x2c8d561: mov    r14,rax
    0x2c8d564: mov    rdi,r15
    0x2c8d567: call   1e340d0 <GameCore::Exports::City::operator delete(void*)@plt>
    0x2c8d56c: mov    rdi,r14
    0x2c8d56f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8d4f0";
}
// XP2 pending 0x2c8d580
uint GameCore::Exports::PlayerCities::GetSize() const {
    /* XP2 assembly
    0x2c8d580: push   rax
    0x2c8d581: mov    rax,rdi
    0x2c8d584: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8d588: test   rdi,rdi
    0x2c8d58b: je     2c8d59b
    0x2c8d58d: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2c8d592: mov    rdi,rax
    0x2c8d595: pop    rax
    0x2c8d596: jmp    1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x2c8d59b: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8d59f: call   1ebe530 <GameCore::Cache::Player::Cities::GetList() const@plt>
    0x2c8d5a4: mov    rdi,rax
    0x2c8d5a7: pop    rax
    0x2c8d5a8: jmp    1e44730 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Size() const@plt>
    */
    throw "TODO: reconstruct 0x2c8d580";
}
// XP2 pending 0x2c8d5b0
GameCore::Interfaces::IPlayerCities1::CityListConstIterator GameCore::Exports::PlayerCities::Begin() const {
    /* XP2 assembly
    0x2c8d5b0: push   rax
    0x2c8d5b1: mov    rax,rdi
    0x2c8d5b4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8d5b8: test   rdi,rdi
    0x2c8d5bb: je     2c8d5d0
    0x2c8d5bd: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2c8d5c2: mov    QWORD PTR [rsp],rax
    0x2c8d5c6: mov    rdi,rsp
    0x2c8d5c9: call   1f53cd0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c8d5ce: pop    rcx
    0x2c8d5cf: ret
    0x2c8d5d0: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8d5d4: call   1e71040 <GameCore::Cache::Player::Cities::Begin() const@plt>
    0x2c8d5d9: mov    QWORD PTR [rsp],rax
    0x2c8d5dd: mov    rdi,rsp
    0x2c8d5e0: call   1ed2ba0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8d5e5: pop    rcx
    0x2c8d5e6: ret
    */
    throw "TODO: reconstruct 0x2c8d5b0";
}
// XP2 pending 0x2c8d630
GameCore::Interfaces::IPlayerCities1::CityListConstIterator GameCore::Exports::PlayerCities::Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const {
    /* XP2 assembly
    0x2c8d630: push   rbx
    0x2c8d631: sub    rsp,0x10
    0x2c8d635: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c8d63a: je     2c8d65b
    0x2c8d63c: lea    rbx,[rsp+0x8]
    0x2c8d641: mov    rdi,rbx
    0x2c8d644: call   1fa29a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::const_iterator(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c8d649: mov    rdi,rbx
    0x2c8d64c: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8d651: mov    rdi,rbx
    0x2c8d654: call   1fa0680 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8d659: jmp    2c8d678
    0x2c8d65b: lea    rbx,[rsp+0x8]
    0x2c8d660: mov    rdi,rbx
    0x2c8d663: call   1ebe7d0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::const_iterator(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::BlockEntry const*)@plt>
    0x2c8d668: mov    rdi,rbx
    0x2c8d66b: call   1eda7d0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2c8d670: mov    rdi,rbx
    0x2c8d673: call   1ed2ba0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8d678: add    rsp,0x10
    0x2c8d67c: pop    rbx
    0x2c8d67d: ret
    */
    throw "TODO: reconstruct 0x2c8d630";
}
// XP2 pending 0x2c8d5f0
GameCore::Interfaces::IPlayerCities1::CityListConstIterator GameCore::Exports::PlayerCities::End() const {
    /* XP2 assembly
    0x2c8d5f0: push   rax
    0x2c8d5f1: mov    rax,rdi
    0x2c8d5f4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8d5f8: test   rdi,rdi
    0x2c8d5fb: je     2c8d610
    0x2c8d5fd: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2c8d602: mov    QWORD PTR [rsp],rax
    0x2c8d606: mov    rdi,rsp
    0x2c8d609: call   1f53cd0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::data() const@plt>
    0x2c8d60e: pop    rcx
    0x2c8d60f: ret
    0x2c8d610: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8d614: call   1e5f300 <GameCore::Cache::Player::Cities::End() const@plt>
    0x2c8d619: mov    QWORD PTR [rsp],rax
    0x2c8d61d: mov    rdi,rsp
    0x2c8d620: call   1ed2ba0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::const_iterator::data() const@plt>
    0x2c8d625: pop    rcx
    0x2c8d626: ret
    */
    throw "TODO: reconstruct 0x2c8d5f0";
}
// XP2 pending 0x2c8d680
GameCore::Interfaces::ICity1 * GameCore::Exports::PlayerCities::Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const {
    /* XP2 assembly
    0x2c8d680: push   r14
    0x2c8d682: push   rbx
    0x2c8d683: push   rax
    0x2c8d684: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c8d689: je     2c8d6bb
    0x2c8d68b: mov    rbx,rsp
    0x2c8d68e: mov    rdi,rbx
    0x2c8d691: call   1e23f90 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::iterator(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c8d696: mov    rdi,rbx
    0x2c8d699: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c8d69e: mov    r14,rax
    0x2c8d6a1: mov    edi,0x20
    0x2c8d6a6: call   1f7c910 <GameCore::Exports::City::operator new(unsigned long)@plt>
    0x2c8d6ab: mov    rbx,rax
    0x2c8d6ae: mov    rdi,rbx
    0x2c8d6b1: mov    rsi,r14
    0x2c8d6b4: call   1e45eb0 <GameCore::Exports::City::City(GameCore::City::Instance*)@plt>
    0x2c8d6b9: jmp    2c8d6e9
    0x2c8d6bb: mov    rbx,rsp
    0x2c8d6be: mov    rdi,rbx
    0x2c8d6c1: call   1e30fe0 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator::iterator(ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::BlockEntry*)@plt>
    0x2c8d6c6: mov    rdi,rbx
    0x2c8d6c9: call   1e11590 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2c8d6ce: mov    r14,rax
    0x2c8d6d1: mov    edi,0x20
    0x2c8d6d6: call   1f7c910 <GameCore::Exports::City::operator new(unsigned long)@plt>
    0x2c8d6db: mov    rbx,rax
    0x2c8d6de: mov    rdi,rbx
    0x2c8d6e1: mov    rsi,r14
    0x2c8d6e4: call   1dffbb0 <GameCore::Exports::City::City(GameCore::Cache::City::Instance const*)@plt>
    0x2c8d6e9: mov    rax,rbx
    0x2c8d6ec: add    rsp,0x8
    0x2c8d6f0: pop    rbx
    0x2c8d6f1: pop    r14
    0x2c8d6f3: ret
    0x2c8d6f4: jmp    2c8d6f6
    0x2c8d6f6: mov    r14,rax
    0x2c8d6f9: mov    rdi,rbx
    0x2c8d6fc: call   1e340d0 <GameCore::Exports::City::operator delete(void*)@plt>
    0x2c8d701: mov    rdi,r14
    0x2c8d704: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8d680";
}
// XP2 pending 0x2c8d370
void GameCore::Exports::PlayerCities::Destroy() {
    /* XP2 assembly
    0x2c8d370: jmp    1e31e70 <GameCore::Exports::PlayerCities::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8d370";
}
// XP2 pending 0x2c8d750
unsigned int GameCore::Exports::PlayerCities::IncrementReference() {
    /* XP2 assembly
    0x2c8d750: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8d753: add    eax,0x1
    0x2c8d756: mov    DWORD PTR [rdi+0x18],eax
    0x2c8d759: ret
    */
    throw "TODO: reconstruct 0x2c8d750";
}
// XP2 pending 0x2c8d760
unsigned int GameCore::Exports::PlayerCities::DecrementReference() {
    /* XP2 assembly
    0x2c8d760: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8d763: cmp    eax,0x1
    0x2c8d766: jne    2c8d775
    0x2c8d768: push   rax
    0x2c8d769: call   1f7c5e0 <GameCore::Exports::PlayerCities::operator delete(void*)@plt>
    0x2c8d76e: xor    eax,eax
    0x2c8d770: add    rsp,0x8
    0x2c8d774: ret
    0x2c8d775: add    eax,0xffffffff
    0x2c8d778: mov    DWORD PTR [rdi+0x18],eax
    0x2c8d77b: ret
    */
    throw "TODO: reconstruct 0x2c8d760";
}
// XP2 pending 0x2c8d260
void GameCore::Exports::PlayerCities::operator delete(void * p) {
    /* XP2 assembly
    0x2c8d260: push   rax
    0x2c8d261: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8d266: pop    rax
    0x2c8d267: ret
    0x2c8d268: mov    rdi,rax
    0x2c8d26b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8d260";
}
// XP2 pending 0x2c8d270
void * GameCore::Exports::PlayerCities::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8d270: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8d270";
}
#endif // XP2 scaffold
