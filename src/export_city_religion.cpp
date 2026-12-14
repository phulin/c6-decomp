
#if 0 // XP2 scaffold
// GameCore::Exports::CityReligion
// XP2 pending 0x2c7c400
GameCore::Exports::CityReligion::CityReligion(GameCore::City::Religion * pkInstance) {
    /* XP2 assembly
    0x2c7c400: push   r14
    0x2c7c402: push   rbx
    0x2c7c403: push   rax
    0x2c7c404: mov    r14,rsi
    0x2c7c407: mov    rbx,rdi
    0x2c7c40a: call   1e2a370 <GameCore::Interfaces::ICityReligion1::ICityReligion1()@plt>
    0x2c7c40f: mov    rax,QWORD PTR [rip+0xe90d42]        # 3b0d158 <vtable for GameCore::Exports::CityReligion+0x21888>
    0x2c7c416: add    rax,0x10
    0x2c7c41a: mov    QWORD PTR [rbx],rax
    0x2c7c41d: mov    QWORD PTR [rbx+0x8],r14
    0x2c7c421: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7c429: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7c430: add    rsp,0x8
    0x2c7c434: pop    rbx
    0x2c7c435: pop    r14
    0x2c7c437: ret
    */
    throw "TODO: reconstruct 0x2c7c400";
}
// XP2 pending 0x2c7c440
GameCore::Exports::CityReligion::CityReligion(const GameCore::Cache::City::Religion * pkInstance) {
    /* XP2 assembly
    0x2c7c440: push   r14
    0x2c7c442: push   rbx
    0x2c7c443: push   rax
    0x2c7c444: mov    r14,rsi
    0x2c7c447: mov    rbx,rdi
    0x2c7c44a: call   1e2a370 <GameCore::Interfaces::ICityReligion1::ICityReligion1()@plt>
    0x2c7c44f: mov    rax,QWORD PTR [rip+0xe90d02]        # 3b0d158 <vtable for GameCore::Exports::CityReligion+0x21888>
    0x2c7c456: add    rax,0x10
    0x2c7c45a: mov    QWORD PTR [rbx],rax
    0x2c7c45d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7c465: mov    QWORD PTR [rbx+0x10],r14
    0x2c7c469: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7c470: add    rsp,0x8
    0x2c7c474: pop    rbx
    0x2c7c475: pop    r14
    0x2c7c477: ret
    */
    throw "TODO: reconstruct 0x2c7c440";
}
// XP2 pending 0x2c7c480
GameCore::Exports::CityReligion::~CityReligion() {
    /* XP2 assembly
    0x2c7c480: ret
    */
    throw "TODO: reconstruct 0x2c7c480";
}
// XP2 pending 0x2c7c490
void * GameCore::Exports::CityReligion::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7c490: push   r15
    0x2c7c492: push   r14
    0x2c7c494: push   rbx
    0x2c7c495: mov    r15,rdx
    0x2c7c498: mov    rbx,rsi
    0x2c7c49b: mov    r14,rdi
    0x2c7c49e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7c4a3: mov    rcx,rdx
    0x2c7c4a6: mov    rdi,rbx
    0x2c7c4a9: mov    rsi,r15
    0x2c7c4ac: mov    rdx,rax
    0x2c7c4af: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7c4b4: test   al,al
    0x2c7c4b6: jne    2c7c4d2
    0x2c7c4b8: call   1e40150 <GameCore::Interfaces::ICityReligion1::GetInterfaceId()@plt>
    0x2c7c4bd: mov    rcx,rdx
    0x2c7c4c0: mov    rdi,rbx
    0x2c7c4c3: mov    rsi,r15
    0x2c7c4c6: mov    rdx,rax
    0x2c7c4c9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7c4ce: test   al,al
    0x2c7c4d0: je     2c7c4dc
    0x2c7c4d2: mov    rdi,r14
    0x2c7c4d5: call   1ea8cd0 <GameCore::Exports::CityReligion::IncrementReference()@plt>
    0x2c7c4da: jmp    2c7c4df
    0x2c7c4dc: xor    r14d,r14d
    0x2c7c4df: mov    rax,r14
    0x2c7c4e2: pop    rbx
    0x2c7c4e3: pop    r14
    0x2c7c4e5: pop    r15
    0x2c7c4e7: ret
    */
    throw "TODO: reconstruct 0x2c7c490";
}
// XP2 pending 0x2c7c500
GameCore::ReligionTypes GameCore::Exports::CityReligion::GetMajorityReligion() const {
    /* XP2 assembly
    0x2c7c500: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c504: test   rax,rax
    0x2c7c507: je     2c7c511
    0x2c7c509: mov    rdi,rax
    0x2c7c50c: jmp    1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x2c7c511: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c515: jmp    1fb8d40 <GameCore::Cache::City::Religion::GetMajorityReligion() const@plt>
    */
    throw "TODO: reconstruct 0x2c7c500";
}
// XP2 pending 0x2c7c520
GameCore::BeliefTypes GameCore::Exports::CityReligion::GetActivePantheon() const {
    /* XP2 assembly
    0x2c7c520: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c524: test   rax,rax
    0x2c7c527: je     2c7c531
    0x2c7c529: mov    rdi,rax
    0x2c7c52c: jmp    1fb8bb8 <GameCore::City::Religion::GetActivePantheon() const@plt>
    0x2c7c531: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c535: jmp    1fb9278 <GameCore::Cache::City::Religion::GetActivePantheon() const@plt>
    */
    throw "TODO: reconstruct 0x2c7c520";
}
// XP2 pending 0x2c7c540
GameCore::FixedPoint GameCore::Exports::CityReligion::GetPressureFromCity() const {
    /* XP2 assembly
    0x2c7c540: push   rbx
    0x2c7c541: mov    rbx,rdi
    0x2c7c544: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c548: test   rax,rax
    0x2c7c54b: je     2c7c55a
    0x2c7c54d: mov    rdi,rbx
    0x2c7c550: mov    rsi,rax
    0x2c7c553: call   1ebc560 <GameCore::City::Religion::GetPressureFromCity() const@plt>
    0x2c7c558: jmp    2c7c566
    0x2c7c55a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c55e: mov    rdi,rbx
    0x2c7c561: call   1fb9578 <GameCore::Cache::City::Religion::GetPressureFromCity() const@plt>
    0x2c7c566: mov    rax,rbx
    0x2c7c569: pop    rbx
    0x2c7c56a: ret
    */
    throw "TODO: reconstruct 0x2c7c540";
}
// XP2 pending 0x2c7c570
GameCore::FixedPoint GameCore::Exports::CityReligion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c7c570: push   rbx
    0x2c7c571: mov    rbx,rdi
    0x2c7c574: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c578: test   rax,rax
    0x2c7c57b: je     2c7c58a
    0x2c7c57d: mov    rdi,rbx
    0x2c7c580: mov    rsi,rax
    0x2c7c583: call   1e3f4c0 <GameCore::City::Religion::GetTotalPressureOnCity(GameCore::ReligionTypes) const@plt>
    0x2c7c588: jmp    2c7c596
    0x2c7c58a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c58e: mov    rdi,rbx
    0x2c7c591: call   1fb97d8 <GameCore::Cache::City::Religion::GetTotalPressureOnCity(GameCore::ReligionTypes) const@plt>
    0x2c7c596: mov    rax,rbx
    0x2c7c599: pop    rbx
    0x2c7c59a: ret
    */
    throw "TODO: reconstruct 0x2c7c570";
}
// XP2 pending 0x2c7c5a0
GameCore::FixedPoint GameCore::Exports::CityReligion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    /* XP2 assembly
    0x2c7c5a0: push   rbx
    0x2c7c5a1: mov    rbx,rdi
    0x2c7c5a4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c7c5a8: test   rax,rax
    0x2c7c5ab: je     2c7c5ba
    0x2c7c5ad: mov    rdi,rbx
    0x2c7c5b0: mov    rsi,rax
    0x2c7c5b3: call   1e28830 <GameCore::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::Player::ComponentID const&) const@plt>
    0x2c7c5b8: jmp    2c7c5c6
    0x2c7c5ba: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c7c5be: mov    rdi,rbx
    0x2c7c5c1: call   1f5c2d0 <GameCore::Cache::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::Player::ComponentID const&) const@plt>
    0x2c7c5c6: mov    rax,rbx
    0x2c7c5c9: pop    rbx
    0x2c7c5ca: ret
    */
    throw "TODO: reconstruct 0x2c7c5a0";
}
// XP2 pending 0x2c7c5d0
GameCore::ReligionTypes GameCore::Exports::CityReligion::GetNextReligion() const {
    /* XP2 assembly
    0x2c7c5d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c5d4: test   rax,rax
    0x2c7c5d7: je     2c7c5e1
    0x2c7c5d9: mov    rdi,rax
    0x2c7c5dc: jmp    1f69fd0 <GameCore::City::Religion::GetNextReligion() const@plt>
    0x2c7c5e1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c5e5: jmp    1fb8890 <GameCore::Cache::City::Religion::GetNextReligion() const@plt>
    */
    throw "TODO: reconstruct 0x2c7c5d0";
}
// XP2 pending 0x2c7c5f0
int GameCore::Exports::CityReligion::GetTurnsToNextReligion() const {
    /* XP2 assembly
    0x2c7c5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7c5f4: test   rax,rax
    0x2c7c5f7: je     2c7c601
    0x2c7c5f9: mov    rdi,rax
    0x2c7c5fc: jmp    1f7ff30 <GameCore::City::Religion::GetTurnsToNextReligion() const@plt>
    0x2c7c601: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7c605: jmp    1fb9170 <GameCore::Cache::City::Religion::GetTurnsToNextReligion() const@plt>
    */
    throw "TODO: reconstruct 0x2c7c5f0";
}
// XP2 pending 0x2c7c4f0
void GameCore::Exports::CityReligion::Destroy() {
    /* XP2 assembly
    0x2c7c4f0: jmp    1ead7a0 <GameCore::Exports::CityReligion::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7c4f0";
}
// XP2 pending 0x2c7c650
unsigned int GameCore::Exports::CityReligion::IncrementReference() {
    /* XP2 assembly
    0x2c7c650: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7c653: add    eax,0x1
    0x2c7c656: mov    DWORD PTR [rdi+0x18],eax
    0x2c7c659: ret
    */
    throw "TODO: reconstruct 0x2c7c650";
}
// XP2 pending 0x2c7c660
unsigned int GameCore::Exports::CityReligion::DecrementReference() {
    /* XP2 assembly
    0x2c7c660: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7c663: cmp    eax,0x1
    0x2c7c666: jne    2c7c675
    0x2c7c668: push   rax
    0x2c7c669: call   1f38d60 <GameCore::Exports::CityReligion::operator delete(void*)@plt>
    0x2c7c66e: xor    eax,eax
    0x2c7c670: add    rsp,0x8
    0x2c7c674: ret
    0x2c7c675: add    eax,0xffffffff
    0x2c7c678: mov    DWORD PTR [rdi+0x18],eax
    0x2c7c67b: ret
    */
    throw "TODO: reconstruct 0x2c7c660";
}
// XP2 pending 0x2c7c3e0
void GameCore::Exports::CityReligion::operator delete(void * p) {
    /* XP2 assembly
    0x2c7c3e0: push   rax
    0x2c7c3e1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7c3e6: pop    rax
    0x2c7c3e7: ret
    0x2c7c3e8: mov    rdi,rax
    0x2c7c3eb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7c3e0";
}
// XP2 pending 0x2c7c3f0
void * GameCore::Exports::CityReligion::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7c3f0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7c3f0";
}
#endif // XP2 scaffold
