
#if 0 // XP2 scaffold
// GameCore::Exports::CityGold
// XP2 pending 0x2c7ba30
GameCore::Exports::CityGold::CityGold(GameCore::City::Gold * pkGold) {
    /* XP2 assembly
    0x2c7ba30: push   r14
    0x2c7ba32: push   rbx
    0x2c7ba33: push   rax
    0x2c7ba34: mov    r14,rsi
    0x2c7ba37: mov    rbx,rdi
    0x2c7ba3a: call   1e1e280 <GameCore::Interfaces::ICityGold1::ICityGold1()@plt>
    0x2c7ba3f: mov    rax,QWORD PTR [rip+0xea1232]        # 3b1cc78 <vtable for GameCore::Exports::CityGold+0x31688>
    0x2c7ba46: add    rax,0x10
    0x2c7ba4a: mov    QWORD PTR [rbx],rax
    0x2c7ba4d: mov    QWORD PTR [rbx+0x8],r14
    0x2c7ba51: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7ba59: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7ba60: add    rsp,0x8
    0x2c7ba64: pop    rbx
    0x2c7ba65: pop    r14
    0x2c7ba67: ret
    */
    throw "TODO: reconstruct 0x2c7ba30";
}
// XP2 pending 0x2c7ba70
GameCore::Exports::CityGold::CityGold(const GameCore::Cache::City::Gold * pkGold) {
    /* XP2 assembly
    0x2c7ba70: push   r14
    0x2c7ba72: push   rbx
    0x2c7ba73: push   rax
    0x2c7ba74: mov    r14,rsi
    0x2c7ba77: mov    rbx,rdi
    0x2c7ba7a: call   1e1e280 <GameCore::Interfaces::ICityGold1::ICityGold1()@plt>
    0x2c7ba7f: mov    rax,QWORD PTR [rip+0xea11f2]        # 3b1cc78 <vtable for GameCore::Exports::CityGold+0x31688>
    0x2c7ba86: add    rax,0x10
    0x2c7ba8a: mov    QWORD PTR [rbx],rax
    0x2c7ba8d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7ba95: mov    QWORD PTR [rbx+0x10],r14
    0x2c7ba99: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7baa0: add    rsp,0x8
    0x2c7baa4: pop    rbx
    0x2c7baa5: pop    r14
    0x2c7baa7: ret
    */
    throw "TODO: reconstruct 0x2c7ba70";
}
// XP2 pending 0x2c7bab0
GameCore::Exports::CityGold::~CityGold() {
    /* XP2 assembly
    0x2c7bab0: ret
    */
    throw "TODO: reconstruct 0x2c7bab0";
}
// XP2 pending 0x2c7bac0
void * GameCore::Exports::CityGold::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7bac0: push   r15
    0x2c7bac2: push   r14
    0x2c7bac4: push   rbx
    0x2c7bac5: mov    r15,rdx
    0x2c7bac8: mov    rbx,rsi
    0x2c7bacb: mov    r14,rdi
    0x2c7bace: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7bad3: mov    rcx,rdx
    0x2c7bad6: mov    rdi,rbx
    0x2c7bad9: mov    rsi,r15
    0x2c7badc: mov    rdx,rax
    0x2c7badf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7bae4: test   al,al
    0x2c7bae6: jne    2c7bb02
    0x2c7bae8: call   1f30120 <GameCore::Interfaces::ICityGold1::GetInterfaceId()@plt>
    0x2c7baed: mov    rcx,rdx
    0x2c7baf0: mov    rdi,rbx
    0x2c7baf3: mov    rsi,r15
    0x2c7baf6: mov    rdx,rax
    0x2c7baf9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7bafe: test   al,al
    0x2c7bb00: je     2c7bb0c
    0x2c7bb02: mov    rdi,r14
    0x2c7bb05: call   1f4b3c0 <GameCore::Exports::CityGold::IncrementReference()@plt>
    0x2c7bb0a: jmp    2c7bb0f
    0x2c7bb0c: xor    r14d,r14d
    0x2c7bb0f: mov    rax,r14
    0x2c7bb12: pop    rbx
    0x2c7bb13: pop    r14
    0x2c7bb15: pop    r15
    0x2c7bb17: ret
    */
    throw "TODO: reconstruct 0x2c7bac0";
}
// XP2 pending 0x2c7bb30
int GameCore::Exports::CityGold::GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, uint itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) {
    /* XP2 assembly
    0x2c7bb30: push   rbp
    0x2c7bb31: push   r14
    0x2c7bb33: push   rbx
    0x2c7bb34: sub    rsp,0x10
    0x2c7bb38: mov    r14d,ecx
    0x2c7bb3b: mov    ebp,esi
    0x2c7bb3d: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c7bb41: test   rbx,rbx
    0x2c7bb44: je     2c7bb6c
    0x2c7bb46: lea    rdi,[rsp+0x8]
    0x2c7bb4b: mov    esi,edx
    0x2c7bb4d: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c7bb52: mov    edx,DWORD PTR [rsp+0x8]
    0x2c7bb56: mov    rdi,rbx
    0x2c7bb59: mov    esi,ebp
    0x2c7bb5b: mov    ecx,r14d
    0x2c7bb5e: call   1f23900 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const@plt>
    0x2c7bb63: add    rsp,0x10
    0x2c7bb67: pop    rbx
    0x2c7bb68: pop    r14
    0x2c7bb6a: pop    rbp
    0x2c7bb6b: ret
    0x2c7bb6c: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7bb70: mov    esi,ebp
    0x2c7bb72: mov    ecx,r14d
    0x2c7bb75: add    rsp,0x10
    0x2c7bb79: pop    rbx
    0x2c7bb7a: pop    r14
    0x2c7bb7c: pop    rbp
    0x2c7bb7d: jmp    1edd220 <GameCore::Cache::City::Gold::GetPurchaseCost(GameCore::YieldTypes, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7bb30";
}
// XP2 pending 0x2c7bb90
int GameCore::Exports::CityGold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord) {
    /* XP2 assembly
    0x2c7bb90: push   r14
    0x2c7bb92: push   rbx
    0x2c7bb93: sub    rsp,0x18
    0x2c7bb97: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c7bb9b: test   rbx,rbx
    0x2c7bb9e: je     2c7bbbc
    0x2c7bba0: lea    r14,[rsp+0x10]
    0x2c7bba5: mov    rdi,r14
    0x2c7bba8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c7bbad: xor    edx,edx
    0x2c7bbaf: mov    rdi,rbx
    0x2c7bbb2: mov    rsi,r14
    0x2c7bbb5: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x2c7bbba: jmp    2c7bbd8
    0x2c7bbbc: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c7bbc0: lea    r14,[rsp+0x8]
    0x2c7bbc5: mov    rdi,r14
    0x2c7bbc8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c7bbcd: mov    rdi,rbx
    0x2c7bbd0: mov    rsi,r14
    0x2c7bbd3: call   1f67bf0 <GameCore::Cache::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord) const@plt>
    0x2c7bbd8: add    rsp,0x18
    0x2c7bbdc: pop    rbx
    0x2c7bbdd: pop    r14
    0x2c7bbdf: ret
    */
    throw "TODO: reconstruct 0x2c7bb90";
}
// XP2 pending 0x2c7bbe0
bool GameCore::Exports::CityGold::CanPlaceUnit(uint unitHash) {
    /* XP2 assembly
    0x2c7bbe0: push   rbx
    0x2c7bbe1: sub    rsp,0x10
    0x2c7bbe5: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c7bbe9: test   rbx,rbx
    0x2c7bbec: je     2c7bc0a
    0x2c7bbee: lea    rdi,[rsp+0x8]
    0x2c7bbf3: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c7bbf8: mov    esi,DWORD PTR [rsp+0x8]
    0x2c7bbfc: mov    rdi,rbx
    0x2c7bbff: call   1dfe7d0 <GameCore::City::Gold::CanPlaceUnitByHash(GameCore::HashID) const@plt>
    0x2c7bc04: add    rsp,0x10
    0x2c7bc08: pop    rbx
    0x2c7bc09: ret
    0x2c7bc0a: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7bc0e: add    rsp,0x10
    0x2c7bc12: pop    rbx
    0x2c7bc13: jmp    1e650a0 <GameCore::Cache::City::Gold::CanPlaceUnit(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7bbe0";
}
// XP2 pending 0x2c7bc20
void GameCore::Exports::CityGold::FillCache(GameCore::CityGold::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7bc20: ret
    */
    throw "TODO: reconstruct 0x2c7bc20";
}
// XP2 pending 0x2c7bc30
void GameCore::Exports::CityGold::FillCache(GameCore::CityGold::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7bc30: ret
    */
    throw "TODO: reconstruct 0x2c7bc30";
}
// XP2 pending 0x2c7bb20
void GameCore::Exports::CityGold::Destroy() {
    /* XP2 assembly
    0x2c7bb20: jmp    1f901c0 <GameCore::Exports::CityGold::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7bb20";
}
// XP2 pending 0x2c7bc80
unsigned int GameCore::Exports::CityGold::IncrementReference() {
    /* XP2 assembly
    0x2c7bc80: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7bc83: add    eax,0x1
    0x2c7bc86: mov    DWORD PTR [rdi+0x18],eax
    0x2c7bc89: ret
    */
    throw "TODO: reconstruct 0x2c7bc80";
}
// XP2 pending 0x2c7bc90
unsigned int GameCore::Exports::CityGold::DecrementReference() {
    /* XP2 assembly
    0x2c7bc90: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7bc93: cmp    eax,0x1
    0x2c7bc96: jne    2c7bca5
    0x2c7bc98: push   rax
    0x2c7bc99: call   1f14500 <GameCore::Exports::CityGold::operator delete(void*)@plt>
    0x2c7bc9e: xor    eax,eax
    0x2c7bca0: add    rsp,0x8
    0x2c7bca4: ret
    0x2c7bca5: add    eax,0xffffffff
    0x2c7bca8: mov    DWORD PTR [rdi+0x18],eax
    0x2c7bcab: ret
    */
    throw "TODO: reconstruct 0x2c7bc90";
}
// XP2 pending 0x2c7ba10
void GameCore::Exports::CityGold::operator delete(void * p) {
    /* XP2 assembly
    0x2c7ba10: push   rax
    0x2c7ba11: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7ba16: pop    rax
    0x2c7ba17: ret
    0x2c7ba18: mov    rdi,rax
    0x2c7ba1b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7ba10";
}
// XP2 pending 0x2c7ba20
void * GameCore::Exports::CityGold::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7ba20: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7ba20";
}
#endif // XP2 scaffold
