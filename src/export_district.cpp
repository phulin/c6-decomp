
#if 0 // XP2 scaffold
// GameCore::Exports::District
// XP2 pending 0x2c85770
GameCore::Exports::District::District(GameCore::District::Instance * pkDistrict) {
    /* XP2 assembly
    0x2c85770: push   r14
    0x2c85772: push   rbx
    0x2c85773: push   rax
    0x2c85774: mov    r14,rsi
    0x2c85777: mov    rbx,rdi
    0x2c8577a: call   1f8d890 <GameCore::Interfaces::IDistrict1::IDistrict1()@plt>
    0x2c8577f: mov    rax,QWORD PTR [rip+0xe8bfb2]        # 3b11738 <vtable for GameCore::Exports::District+0x24a08>
    0x2c85786: add    rax,0x10
    0x2c8578a: mov    QWORD PTR [rbx],rax
    0x2c8578d: mov    QWORD PTR [rbx+0x8],r14
    0x2c85791: mov    QWORD PTR [rbx+0x10],0x0
    0x2c85799: mov    DWORD PTR [rbx+0x18],0x1
    0x2c857a0: add    rsp,0x8
    0x2c857a4: pop    rbx
    0x2c857a5: pop    r14
    0x2c857a7: ret
    */
    throw "TODO: reconstruct 0x2c85770";
}
// XP2 pending 0x2c857b0
GameCore::Exports::District::District(const GameCore::Cache::District::Instance * pkDistrict) {
    /* XP2 assembly
    0x2c857b0: push   r14
    0x2c857b2: push   rbx
    0x2c857b3: push   rax
    0x2c857b4: mov    r14,rsi
    0x2c857b7: mov    rbx,rdi
    0x2c857ba: call   1f8d890 <GameCore::Interfaces::IDistrict1::IDistrict1()@plt>
    0x2c857bf: mov    rax,QWORD PTR [rip+0xe8bf72]        # 3b11738 <vtable for GameCore::Exports::District+0x24a08>
    0x2c857c6: add    rax,0x10
    0x2c857ca: mov    QWORD PTR [rbx],rax
    0x2c857cd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c857d5: mov    QWORD PTR [rbx+0x10],r14
    0x2c857d9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c857e0: add    rsp,0x8
    0x2c857e4: pop    rbx
    0x2c857e5: pop    r14
    0x2c857e7: ret
    */
    throw "TODO: reconstruct 0x2c857b0";
}
// XP2 pending 0x2c857f0
GameCore::Exports::District::~District() {
    /* XP2 assembly
    0x2c857f0: ret
    */
    throw "TODO: reconstruct 0x2c857f0";
}
// XP2 pending 0x2c85800
void * GameCore::Exports::District::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c85800: push   r15
    0x2c85802: push   r14
    0x2c85804: push   rbx
    0x2c85805: mov    r15,rdx
    0x2c85808: mov    rbx,rsi
    0x2c8580b: mov    r14,rdi
    0x2c8580e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c85813: mov    rcx,rdx
    0x2c85816: mov    rdi,rbx
    0x2c85819: mov    rsi,r15
    0x2c8581c: mov    rdx,rax
    0x2c8581f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85824: test   al,al
    0x2c85826: jne    2c85842
    0x2c85828: call   1f3d200 <GameCore::Interfaces::IDistrict1::GetInterfaceId()@plt>
    0x2c8582d: mov    rcx,rdx
    0x2c85830: mov    rdi,rbx
    0x2c85833: mov    rsi,r15
    0x2c85836: mov    rdx,rax
    0x2c85839: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8583e: test   al,al
    0x2c85840: je     2c8584c
    0x2c85842: mov    rdi,r14
    0x2c85845: call   1eddf50 <GameCore::Exports::District::IncrementReference()@plt>
    0x2c8584a: jmp    2c8584f
    0x2c8584c: xor    r14d,r14d
    0x2c8584f: mov    rax,r14
    0x2c85852: pop    rbx
    0x2c85853: pop    r14
    0x2c85855: pop    r15
    0x2c85857: ret
    */
    throw "TODO: reconstruct 0x2c85800";
}
// XP2 pending 0x2c85870
uint GameCore::Exports::District::GetID() const {
    /* XP2 assembly
    0x2c85870: mov    rax,QWORD PTR [rdi+0x8]
    0x2c85874: test   rax,rax
    0x2c85877: je     2c85881
    0x2c85879: mov    rdi,rax
    0x2c8587c: jmp    1fb96d0 <GameCore::District::Instance::GetID() const@plt>
    0x2c85881: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c85885: jmp    1fb89e8 <GameCore::Cache::District::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x2c85870";
}
// XP2 pending 0x2c85890
GameCore::Player::DistrictID GameCore::Exports::District::GetComponentID() const {
    /* XP2 assembly
    0x2c85890: push   rbx
    0x2c85891: mov    rbx,rdi
    0x2c85894: mov    rax,QWORD PTR [rsi+0x8]
    0x2c85898: test   rax,rax
    0x2c8589b: je     2c858aa
    0x2c8589d: mov    rdi,rbx
    0x2c858a0: mov    rsi,rax
    0x2c858a3: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2c858a8: jmp    2c858b6
    0x2c858aa: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c858ae: mov    rdi,rbx
    0x2c858b1: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2c858b6: mov    rax,rbx
    0x2c858b9: pop    rbx
    0x2c858ba: ret
    */
    throw "TODO: reconstruct 0x2c85890";
}
// XP2 pending 0x2c85930
GameCore::DistrictTypes GameCore::Exports::District::GetType() const {
    /* XP2 assembly
    0x2c85930: mov    rax,QWORD PTR [rdi+0x8]
    0x2c85934: test   rax,rax
    0x2c85937: je     2c85941
    0x2c85939: mov    rdi,rax
    0x2c8593c: jmp    1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2c85941: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c85945: jmp    1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    */
    throw "TODO: reconstruct 0x2c85930";
}
// XP2 pending 0x2c858c0
GameCore::PlayerTypes GameCore::Exports::District::GetOwner() const {
    /* XP2 assembly
    0x2c858c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c858c4: test   rax,rax
    0x2c858c7: je     2c858d1
    0x2c858c9: mov    rdi,rax
    0x2c858cc: jmp    1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2c858d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c858d5: jmp    1fb8b78 <GameCore::Cache::District::Instance::GetOwner() const@plt>
    */
    throw "TODO: reconstruct 0x2c858c0";
}
// XP2 pending 0x2c858e0
GameCore::Player::CityID GameCore::Exports::District::GetCityID() const {
    /* XP2 assembly
    0x2c858e0: push   rbp
    0x2c858e1: push   r14
    0x2c858e3: push   rbx
    0x2c858e4: mov    rbx,rsi
    0x2c858e7: mov    r14,rdi
    0x2c858ea: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c858ee: test   rdi,rdi
    0x2c858f1: je     2c85911
    0x2c858f3: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2c858f8: mov    ebp,eax
    0x2c858fa: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c858fe: call   1f66ec0 <GameCore::District::Instance::GetCityID() const@plt>
    0x2c85903: mov    rdi,r14
    0x2c85906: mov    esi,ebp
    0x2c85908: mov    edx,eax
    0x2c8590a: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c8590f: jmp    2c8591d
    0x2c85911: mov    rsi,QWORD PTR [rbx+0x10]
    0x2c85915: mov    rdi,r14
    0x2c85918: call   1e789a0 <GameCore::Cache::District::Instance::GetCityID() const@plt>
    0x2c8591d: mov    rax,r14
    0x2c85920: pop    rbx
    0x2c85921: pop    r14
    0x2c85923: pop    rbp
    0x2c85924: ret
    */
    throw "TODO: reconstruct 0x2c858e0";
}
// XP2 pending 0x2c85950
GameCore::PlotCoord GameCore::Exports::District::GetLocation() const {
    /* XP2 assembly
    0x2c85950: push   rbx
    0x2c85951: mov    rbx,rdi
    0x2c85954: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c85958: test   rdi,rdi
    0x2c8595b: je     2c8596f
    0x2c8595d: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2c85962: mov    rdi,rbx
    0x2c85965: mov    rsi,rax
    0x2c85968: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8596d: jmp    2c8597b
    0x2c8596f: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c85973: mov    rdi,rbx
    0x2c85976: call   1eadfa0 <GameCore::Cache::District::Instance::GetLocation() const@plt>
    0x2c8597b: mov    rax,rbx
    0x2c8597e: pop    rbx
    0x2c8597f: ret
    */
    throw "TODO: reconstruct 0x2c85950";
}
// XP2 pending 0x2c85980
bool GameCore::Exports::District::IsCityCenter() const {
    /* XP2 assembly
    0x2c85980: mov    rax,QWORD PTR [rdi+0x8]
    0x2c85984: test   rax,rax
    0x2c85987: je     2c85991
    0x2c85989: mov    rdi,rax
    0x2c8598c: jmp    1eb3f80 <GameCore::District::Instance::IsCityCenter() const@plt>
    0x2c85991: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c85995: jmp    1f411a0 <GameCore::Cache::District::Instance::IsCityCenter() const@plt>
    */
    throw "TODO: reconstruct 0x2c85980";
}
// XP2 pending 0x2c859a0
bool GameCore::Exports::District::IsComplete() const {
    /* XP2 assembly
    0x2c859a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c859a4: test   rax,rax
    0x2c859a7: je     2c859b1
    0x2c859a9: mov    rdi,rax
    0x2c859ac: jmp    1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2c859b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c859b5: jmp    1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    */
    throw "TODO: reconstruct 0x2c859a0";
}
// XP2 pending 0x2c859c0
bool GameCore::Exports::District::IsPillaged() const {
    /* XP2 assembly
    0x2c859c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c859c4: test   rax,rax
    0x2c859c7: je     2c859d1
    0x2c859c9: mov    rdi,rax
    0x2c859cc: jmp    1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2c859d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c859d5: jmp    1fb9418 <GameCore::Cache::District::Instance::IsPillaged() const@plt>
    */
    throw "TODO: reconstruct 0x2c859c0";
}
// XP2 pending 0x2c859e0
int GameCore::Exports::District::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    /* XP2 assembly
    0x2c859e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c859e4: test   rax,rax
    0x2c859e7: je     2c859f1
    0x2c859e9: mov    rdi,rax
    0x2c859ec: jmp    1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x2c859f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c859f5: jmp    1fb9210 <GameCore::Cache::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c859e0";
}
// XP2 pending 0x2c85a00
GameCore::FixedPoint GameCore::Exports::District::GetDefenseStrength() const {
    /* XP2 assembly
    0x2c85a00: push   rbx
    0x2c85a01: mov    rax,rsi
    0x2c85a04: mov    rbx,rdi
    0x2c85a07: mov    rsi,QWORD PTR [rax+0x8]
    0x2c85a0b: test   rsi,rsi
    0x2c85a0e: je     2c85a1c
    0x2c85a10: xor    edx,edx
    0x2c85a12: mov    rdi,rbx
    0x2c85a15: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2c85a1a: jmp    2c85a28
    0x2c85a1c: mov    rsi,QWORD PTR [rax+0x10]
    0x2c85a20: mov    rdi,rbx
    0x2c85a23: call   1fb8920 <GameCore::Cache::District::Instance::GetDefenseStrength() const@plt>
    0x2c85a28: mov    rax,rbx
    0x2c85a2b: pop    rbx
    0x2c85a2c: ret
    */
    throw "TODO: reconstruct 0x2c85a00";
}
// XP2 pending 0x2c85a30
GameCore::FixedPoint GameCore::Exports::District::GetYield(GameCore::YieldTypes eYieldType) const {
    /* XP2 assembly
    0x2c85a30: push   rbx
    0x2c85a31: mov    rbx,rdi
    0x2c85a34: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c85a38: test   rdi,rdi
    0x2c85a3b: je     2c85a50
    0x2c85a3d: mov    esi,edx
    0x2c85a3f: call   1fb9358 <GameCore::District::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2c85a44: mov    rdi,rbx
    0x2c85a47: mov    esi,eax
    0x2c85a49: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c85a4e: jmp    2c85a5c
    0x2c85a50: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c85a54: mov    rdi,rbx
    0x2c85a57: call   1fb9010 <GameCore::Cache::District::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2c85a5c: mov    rax,rbx
    0x2c85a5f: pop    rbx
    0x2c85a60: ret
    */
    throw "TODO: reconstruct 0x2c85a30";
}
// XP2 pending 0x2c85a70
void GameCore::Exports::District::FillCache(GameCore::District::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c85a70: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85a74: jmp    1ec8490 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Constants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c85a70";
}
// XP2 pending 0x2c85a80
void GameCore::Exports::District::FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c85a80: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85a84: xor    edx,edx
    0x2c85a86: jmp    1fb4a80 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Variants1*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2c85a80";
}
// XP2 pending 0x2c85a90
void GameCore::Exports::District::Push(lua_State * L) const {
    /* XP2 assembly
    0x2c85a90: mov    rax,QWORD PTR [rdi+0x10]
    0x2c85a94: mov    rdi,rsi
    0x2c85a97: mov    rsi,rax
    0x2c85a9a: jmp    1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2c85a90";
}
// XP2 pending 0x2c85860
void GameCore::Exports::District::Destroy() {
    /* XP2 assembly
    0x2c85860: jmp    1e7e4a0 <GameCore::Exports::District::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c85860";
}
// XP2 pending 0x2c85ae0
unsigned int GameCore::Exports::District::IncrementReference() {
    /* XP2 assembly
    0x2c85ae0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c85ae3: add    eax,0x1
    0x2c85ae6: mov    DWORD PTR [rdi+0x18],eax
    0x2c85ae9: ret
    */
    throw "TODO: reconstruct 0x2c85ae0";
}
// XP2 pending 0x2c85af0
unsigned int GameCore::Exports::District::DecrementReference() {
    /* XP2 assembly
    0x2c85af0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c85af3: cmp    eax,0x1
    0x2c85af6: jne    2c85b05
    0x2c85af8: push   rax
    0x2c85af9: call   1f90a60 <GameCore::Exports::District::operator delete(void*)@plt>
    0x2c85afe: xor    eax,eax
    0x2c85b00: add    rsp,0x8
    0x2c85b04: ret
    0x2c85b05: add    eax,0xffffffff
    0x2c85b08: mov    DWORD PTR [rdi+0x18],eax
    0x2c85b0b: ret
    */
    throw "TODO: reconstruct 0x2c85af0";
}
// XP2 pending 0x2c85750
void GameCore::Exports::District::operator delete(void * p) {
    /* XP2 assembly
    0x2c85750: push   rax
    0x2c85751: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c85756: pop    rax
    0x2c85757: ret
    0x2c85758: mov    rdi,rax
    0x2c8575b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c85750";
}
// XP2 pending 0x2c85760
void * GameCore::Exports::District::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c85760: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c85760";
}
#endif // XP2 scaffold
