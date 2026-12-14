
#if 0 // XP2 scaffold
// GameCore::Exports::GameNationalParks
// XP2 pending 0x2c88740
GameCore::Exports::GameNationalParks::GameNationalParks(GameCore::Game::NationalParks * pkGameNationalParks) {
    /* XP2 assembly
    0x2c88740: push   r14
    0x2c88742: push   rbx
    0x2c88743: push   rax
    0x2c88744: mov    r14,rsi
    0x2c88747: mov    rbx,rdi
    0x2c8874a: call   1ee4a40 <GameCore::Interfaces::IGameNationalParks1::IGameNationalParks1()@plt>
    0x2c8874f: mov    rax,QWORD PTR [rip+0xe9102a]        # 3b19780 <vtable for GameCore::Exports::GameNationalParks+0x2bda0>
    0x2c88756: add    rax,0x10
    0x2c8875a: mov    QWORD PTR [rbx],rax
    0x2c8875d: mov    QWORD PTR [rbx+0x8],r14
    0x2c88761: mov    QWORD PTR [rbx+0x10],0x0
    0x2c88769: mov    DWORD PTR [rbx+0x18],0x1
    0x2c88770: add    rsp,0x8
    0x2c88774: pop    rbx
    0x2c88775: pop    r14
    0x2c88777: ret
    */
    throw "TODO: reconstruct 0x2c88740";
}
// XP2 pending 0x2c88780
GameCore::Exports::GameNationalParks::GameNationalParks(GameCore::Cache::Game::NationalParks * pkGameNationalParks) {
    /* XP2 assembly
    0x2c88780: push   r14
    0x2c88782: push   rbx
    0x2c88783: push   rax
    0x2c88784: mov    r14,rsi
    0x2c88787: mov    rbx,rdi
    0x2c8878a: call   1ee4a40 <GameCore::Interfaces::IGameNationalParks1::IGameNationalParks1()@plt>
    0x2c8878f: mov    rax,QWORD PTR [rip+0xe90fea]        # 3b19780 <vtable for GameCore::Exports::GameNationalParks+0x2bda0>
    0x2c88796: add    rax,0x10
    0x2c8879a: mov    QWORD PTR [rbx],rax
    0x2c8879d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c887a5: mov    QWORD PTR [rbx+0x10],r14
    0x2c887a9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c887b0: add    rsp,0x8
    0x2c887b4: pop    rbx
    0x2c887b5: pop    r14
    0x2c887b7: ret
    */
    throw "TODO: reconstruct 0x2c88780";
}
// XP2 pending 0x2c887c0
GameCore::Exports::GameNationalParks::~GameNationalParks() {
    /* XP2 assembly
    0x2c887c0: ret
    */
    throw "TODO: reconstruct 0x2c887c0";
}
// XP2 pending 0x2c887d0
void * GameCore::Exports::GameNationalParks::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c887d0: push   r15
    0x2c887d2: push   r14
    0x2c887d4: push   rbx
    0x2c887d5: mov    r15,rdx
    0x2c887d8: mov    rbx,rsi
    0x2c887db: mov    r14,rdi
    0x2c887de: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c887e3: mov    rcx,rdx
    0x2c887e6: mov    rdi,rbx
    0x2c887e9: mov    rsi,r15
    0x2c887ec: mov    rdx,rax
    0x2c887ef: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c887f4: test   al,al
    0x2c887f6: jne    2c88812
    0x2c887f8: call   1e6c180 <GameCore::Interfaces::IGameNationalParks1::GetInterfaceId()@plt>
    0x2c887fd: mov    rcx,rdx
    0x2c88800: mov    rdi,rbx
    0x2c88803: mov    rsi,r15
    0x2c88806: mov    rdx,rax
    0x2c88809: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8880e: test   al,al
    0x2c88810: je     2c8881c
    0x2c88812: mov    rdi,r14
    0x2c88815: call   1f831a0 <GameCore::Exports::GameNationalParks::IncrementReference()@plt>
    0x2c8881a: jmp    2c8881f
    0x2c8881c: xor    r14d,r14d
    0x2c8881f: mov    rax,r14
    0x2c88822: pop    rbx
    0x2c88823: pop    r14
    0x2c88825: pop    r15
    0x2c88827: ret
    */
    throw "TODO: reconstruct 0x2c887d0";
}
// XP2 pending 0x2c88840
uint GameCore::Exports::GameNationalParks::GetCount() const {
    /* XP2 assembly
    0x2c88840: mov    rax,QWORD PTR [rdi+0x8]
    0x2c88844: test   rax,rax
    0x2c88847: je     2c88851
    0x2c88849: mov    rdi,rax
    0x2c8884c: jmp    1e9f0f0 <GameCore::Game::NationalParks::GetCount() const@plt>
    0x2c88851: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88855: test   rdi,rdi
    0x2c88858: je     2c8885f
    0x2c8885a: jmp    1f82e20 <GameCore::Cache::Game::NationalParks::GetCount() const@plt>
    0x2c8885f: xor    eax,eax
    0x2c88861: ret
    */
    throw "TODO: reconstruct 0x2c88840";
}
// XP2 pending 0x2c88870
void GameCore::Exports::GameNationalParks::GetAtIndex(uint uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const {
    /* XP2 assembly
    0x2c88870: push   rbx
    0x2c88871: mov    rbx,rdx
    0x2c88874: test   rbx,rbx
    0x2c88877: je     2c888be
    0x2c88879: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8887d: test   rax,rax
    0x2c88880: je     2c888a0
    0x2c88882: mov    rdi,rax
    0x2c88885: call   1ed1b60 <GameCore::Game::NationalParks::GetAtIndex(unsigned int) const@plt>
    0x2c8888a: test   rax,rax
    0x2c8888d: je     2c888be
    0x2c8888f: mov    edx,0x1
    0x2c88894: mov    rdi,rax
    0x2c88897: mov    rsi,rbx
    0x2c8889a: pop    rbx
    0x2c8889b: jmp    1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2c888a0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c888a4: test   rdi,rdi
    0x2c888a7: je     2c888be
    0x2c888a9: call   1ec3220 <GameCore::Cache::Game::NationalParks::GetAtIndex(unsigned int) const@plt>
    0x2c888ae: test   rax,rax
    0x2c888b1: je     2c888be
    0x2c888b3: mov    rdi,rbx
    0x2c888b6: mov    rsi,rax
    0x2c888b9: call   1ea5c10 <GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 const&)@plt>
    0x2c888be: pop    rbx
    0x2c888bf: ret
    */
    throw "TODO: reconstruct 0x2c88870";
}
// XP2 pending 0x2c888c0
bool GameCore::Exports::GameNationalParks::GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const {
    /* XP2 assembly
    0x2c888c0: push   r15
    0x2c888c2: push   r14
    0x2c888c4: push   rbx
    0x2c888c5: sub    rsp,0x10
    0x2c888c9: mov    r14,rdx
    0x2c888cc: test   r14,r14
    0x2c888cf: je     2c8893c
    0x2c888d1: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c888d5: test   rbx,rbx
    0x2c888d8: je     2c88909
    0x2c888da: lea    r15,[rsp+0x8]
    0x2c888df: mov    rdi,r15
    0x2c888e2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c888e7: mov    rdi,rbx
    0x2c888ea: mov    rsi,r15
    0x2c888ed: call   1e009b0 <GameCore::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c888f2: test   rax,rax
    0x2c888f5: je     2c8893c
    0x2c888f7: mov    edx,0x1
    0x2c888fc: mov    rdi,rax
    0x2c888ff: mov    rsi,r14
    0x2c88902: call   1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2c88907: jmp    2c88938
    0x2c88909: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8890d: test   rbx,rbx
    0x2c88910: je     2c8893c
    0x2c88912: mov    r15,rsp
    0x2c88915: mov    rdi,r15
    0x2c88918: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8891d: mov    rdi,rbx
    0x2c88920: mov    rsi,r15
    0x2c88923: call   1f4e1e0 <GameCore::Cache::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c88928: test   rax,rax
    0x2c8892b: je     2c8893c
    0x2c8892d: mov    rdi,r14
    0x2c88930: mov    rsi,rax
    0x2c88933: call   1ea5c10 <GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 const&)@plt>
    0x2c88938: mov    al,0x1
    0x2c8893a: jmp    2c8893e
    0x2c8893c: xor    eax,eax
    0x2c8893e: add    rsp,0x10
    0x2c88942: pop    rbx
    0x2c88943: pop    r14
    0x2c88945: pop    r15
    0x2c88947: ret
    */
    throw "TODO: reconstruct 0x2c888c0";
}
// XP2 pending 0x2c88950
bool GameCore::Exports::GameNationalParks::FindParkID(GameCore::NationalParkID kID, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const {
    /* XP2 assembly
    0x2c88950: push   r15
    0x2c88952: push   r14
    0x2c88954: push   rbx
    0x2c88955: sub    rsp,0x10
    0x2c88959: mov    r14,rdx
    0x2c8895c: test   r14,r14
    0x2c8895f: je     2c889cc
    0x2c88961: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c88965: test   rbx,rbx
    0x2c88968: je     2c88999
    0x2c8896a: lea    r15,[rsp+0x8]
    0x2c8896f: mov    rdi,r15
    0x2c88972: call   1f1ba00 <GameCore::NationalParkID::NationalParkID(GameCore::NationalParkID const&)@plt>
    0x2c88977: mov    rdi,rbx
    0x2c8897a: mov    rsi,r15
    0x2c8897d: call   1ed4720 <GameCore::Game::NationalParks::FindParkID(GameCore::NationalParkID) const@plt>
    0x2c88982: test   rax,rax
    0x2c88985: je     2c889cc
    0x2c88987: mov    edx,0x1
    0x2c8898c: mov    rdi,rax
    0x2c8898f: mov    rsi,r14
    0x2c88992: call   1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2c88997: jmp    2c889c8
    0x2c88999: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8899d: test   rbx,rbx
    0x2c889a0: je     2c889cc
    0x2c889a2: mov    r15,rsp
    0x2c889a5: mov    rdi,r15
    0x2c889a8: call   1f1ba00 <GameCore::NationalParkID::NationalParkID(GameCore::NationalParkID const&)@plt>
    0x2c889ad: mov    rdi,rbx
    0x2c889b0: mov    rsi,r15
    0x2c889b3: call   1eb8c70 <GameCore::Cache::Game::NationalParks::FindParkID(GameCore::NationalParkID) const@plt>
    0x2c889b8: test   rax,rax
    0x2c889bb: je     2c889cc
    0x2c889bd: mov    rdi,r14
    0x2c889c0: mov    rsi,rax
    0x2c889c3: call   1ea5c10 <GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 const&)@plt>
    0x2c889c8: mov    al,0x1
    0x2c889ca: jmp    2c889ce
    0x2c889cc: xor    eax,eax
    0x2c889ce: add    rsp,0x10
    0x2c889d2: pop    rbx
    0x2c889d3: pop    r14
    0x2c889d5: pop    r15
    0x2c889d7: ret
    */
    throw "TODO: reconstruct 0x2c88950";
}
// XP2 pending 0x2c889e0
bool GameCore::Exports::GameNationalParks::HasParkAtLocation(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c889e0: push   r14
    0x2c889e2: push   rbx
    0x2c889e3: sub    rsp,0x18
    0x2c889e7: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c889eb: test   rbx,rbx
    0x2c889ee: je     2c88a0a
    0x2c889f0: lea    r14,[rsp+0x10]
    0x2c889f5: mov    rdi,r14
    0x2c889f8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c889fd: mov    rdi,rbx
    0x2c88a00: mov    rsi,r14
    0x2c88a03: call   1e009b0 <GameCore::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c88a08: jmp    2c88a2b
    0x2c88a0a: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c88a0e: test   rbx,rbx
    0x2c88a11: je     2c88a39
    0x2c88a13: lea    r14,[rsp+0x8]
    0x2c88a18: mov    rdi,r14
    0x2c88a1b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c88a20: mov    rdi,rbx
    0x2c88a23: mov    rsi,r14
    0x2c88a26: call   1f4e1e0 <GameCore::Cache::Game::NationalParks::GetAtLocation(GameCore::PlotCoord) const@plt>
    0x2c88a2b: test   rax,rax
    0x2c88a2e: setne  al
    0x2c88a31: add    rsp,0x18
    0x2c88a35: pop    rbx
    0x2c88a36: pop    r14
    0x2c88a38: ret
    0x2c88a39: xor    eax,eax
    0x2c88a3b: jmp    2c88a31
    */
    throw "TODO: reconstruct 0x2c889e0";
}
// XP2 pending 0x2c88830
void GameCore::Exports::GameNationalParks::Destroy() {
    /* XP2 assembly
    0x2c88830: jmp    1f530b0 <GameCore::Exports::GameNationalParks::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c88830";
}
// XP2 pending 0x2c88a80
unsigned int GameCore::Exports::GameNationalParks::IncrementReference() {
    /* XP2 assembly
    0x2c88a80: mov    eax,DWORD PTR [rdi+0x18]
    0x2c88a83: add    eax,0x1
    0x2c88a86: mov    DWORD PTR [rdi+0x18],eax
    0x2c88a89: ret
    */
    throw "TODO: reconstruct 0x2c88a80";
}
// XP2 pending 0x2c88a90
unsigned int GameCore::Exports::GameNationalParks::DecrementReference() {
    /* XP2 assembly
    0x2c88a90: mov    eax,DWORD PTR [rdi+0x18]
    0x2c88a93: cmp    eax,0x1
    0x2c88a96: jne    2c88aa5
    0x2c88a98: push   rax
    0x2c88a99: call   1e56560 <GameCore::Exports::GameNationalParks::operator delete(void*)@plt>
    0x2c88a9e: xor    eax,eax
    0x2c88aa0: add    rsp,0x8
    0x2c88aa4: ret
    0x2c88aa5: add    eax,0xffffffff
    0x2c88aa8: mov    DWORD PTR [rdi+0x18],eax
    0x2c88aab: ret
    */
    throw "TODO: reconstruct 0x2c88a90";
}
// XP2 pending 0x2c88720
void GameCore::Exports::GameNationalParks::operator delete(void * p) {
    /* XP2 assembly
    0x2c88720: push   rax
    0x2c88721: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c88726: pop    rax
    0x2c88727: ret
    0x2c88728: mov    rdi,rax
    0x2c8872b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c88720";
}
// XP2 pending 0x2c88730
void * GameCore::Exports::GameNationalParks::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c88730: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c88730";
}
#endif // XP2 scaffold
