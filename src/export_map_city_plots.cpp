
#if 0 // XP2 scaffold
// GameCore::Exports::MapCityPlots
// XP2 pending 0x2c8ab00
GameCore::Exports::MapCityPlots::MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots) {
    /* XP2 assembly
    0x2c8ab00: push   r14
    0x2c8ab02: push   rbx
    0x2c8ab03: push   rax
    0x2c8ab04: mov    r14,rsi
    0x2c8ab07: mov    rbx,rdi
    0x2c8ab0a: call   1e71dc0 <GameCore::Interfaces::IMapCityPlots1::IMapCityPlots1()@plt>
    0x2c8ab0f: mov    rax,QWORD PTR [rip+0xe7c982]        # 3b07498 <vtable for GameCore::Exports::MapCityPlots+0x191e8>
    0x2c8ab16: add    rax,0x10
    0x2c8ab1a: mov    QWORD PTR [rbx],rax
    0x2c8ab1d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8ab21: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8ab29: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8ab30: add    rsp,0x8
    0x2c8ab34: pop    rbx
    0x2c8ab35: pop    r14
    0x2c8ab37: ret
    */
    throw "TODO: reconstruct 0x2c8ab00";
}
// XP2 pending 0x2c8ab40
GameCore::Exports::MapCityPlots::MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots) {
    /* XP2 assembly
    0x2c8ab40: push   r14
    0x2c8ab42: push   rbx
    0x2c8ab43: push   rax
    0x2c8ab44: mov    r14,rsi
    0x2c8ab47: mov    rbx,rdi
    0x2c8ab4a: call   1e71dc0 <GameCore::Interfaces::IMapCityPlots1::IMapCityPlots1()@plt>
    0x2c8ab4f: mov    rax,QWORD PTR [rip+0xe7c942]        # 3b07498 <vtable for GameCore::Exports::MapCityPlots+0x191e8>
    0x2c8ab56: add    rax,0x10
    0x2c8ab5a: mov    QWORD PTR [rbx],rax
    0x2c8ab5d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8ab65: mov    QWORD PTR [rbx+0x10],r14
    0x2c8ab69: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8ab70: add    rsp,0x8
    0x2c8ab74: pop    rbx
    0x2c8ab75: pop    r14
    0x2c8ab77: ret
    */
    throw "TODO: reconstruct 0x2c8ab40";
}
// XP2 pending 0x2c8ab80
GameCore::Exports::MapCityPlots::~MapCityPlots() {
    /* XP2 assembly
    0x2c8ab80: ret
    */
    throw "TODO: reconstruct 0x2c8ab80";
}
// XP2 pending 0x2c8ab90
void * GameCore::Exports::MapCityPlots::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8ab90: push   r15
    0x2c8ab92: push   r14
    0x2c8ab94: push   rbx
    0x2c8ab95: mov    r15,rdx
    0x2c8ab98: mov    rbx,rsi
    0x2c8ab9b: mov    r14,rdi
    0x2c8ab9e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8aba3: mov    rcx,rdx
    0x2c8aba6: mov    rdi,rbx
    0x2c8aba9: mov    rsi,r15
    0x2c8abac: mov    rdx,rax
    0x2c8abaf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8abb4: test   al,al
    0x2c8abb6: jne    2c8abd2
    0x2c8abb8: call   1f7eda0 <GameCore::Interfaces::IMapCityPlots1::GetInterfaceId()@plt>
    0x2c8abbd: mov    rcx,rdx
    0x2c8abc0: mov    rdi,rbx
    0x2c8abc3: mov    rsi,r15
    0x2c8abc6: mov    rdx,rax
    0x2c8abc9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8abce: test   al,al
    0x2c8abd0: je     2c8abdc
    0x2c8abd2: mov    rdi,r14
    0x2c8abd5: call   1e71b80 <GameCore::Exports::MapCityPlots::IncrementReference()@plt>
    0x2c8abda: jmp    2c8abdf
    0x2c8abdc: xor    r14d,r14d
    0x2c8abdf: mov    rax,r14
    0x2c8abe2: pop    rbx
    0x2c8abe3: pop    r14
    0x2c8abe5: pop    r15
    0x2c8abe7: ret
    */
    throw "TODO: reconstruct 0x2c8ab90";
}
// XP2 pending 0x2c8ac00
GameCore::Player::CityID GameCore::Exports::MapCityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c8ac00: push   r15
    0x2c8ac02: push   r14
    0x2c8ac04: push   rbx
    0x2c8ac05: sub    rsp,0x10
    0x2c8ac09: mov    r14,rdi
    0x2c8ac0c: mov    rbx,QWORD PTR [rsi+0x8]
    0x2c8ac10: test   rbx,rbx
    0x2c8ac13: je     2c8ac35
    0x2c8ac15: lea    r15,[rsp+0x8]
    0x2c8ac1a: mov    rdi,r15
    0x2c8ac1d: mov    rsi,rdx
    0x2c8ac20: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8ac25: mov    rdi,r14
    0x2c8ac28: mov    rsi,rbx
    0x2c8ac2b: mov    rdx,r15
    0x2c8ac2e: call   1f0fd10 <GameCore::Map::CityPlots::GetWorkingCityID(GameCore::PlotCoord) const@plt>
    0x2c8ac33: jmp    2c8ac4d
    0x2c8ac35: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8ac39: mov    rdi,r14
    0x2c8ac3c: test   rsi,rsi
    0x2c8ac3f: je     2c8ac48
    0x2c8ac41: call   1e4ec50 <GameCore::Cache::Map::CityPlots::GetWorkingCityID(GameCore::PlotCoord const&) const@plt>
    0x2c8ac46: jmp    2c8ac4d
    0x2c8ac48: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2c8ac4d: mov    rax,r14
    0x2c8ac50: add    rsp,0x10
    0x2c8ac54: pop    rbx
    0x2c8ac55: pop    r14
    0x2c8ac57: pop    r15
    0x2c8ac59: ret
    */
    throw "TODO: reconstruct 0x2c8ac00";
}
// XP2 pending 0x2c8ac60
GameCore::Player::CityID GameCore::Exports::MapCityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c8ac60: push   r15
    0x2c8ac62: push   r14
    0x2c8ac64: push   rbx
    0x2c8ac65: sub    rsp,0x10
    0x2c8ac69: mov    r14,rdi
    0x2c8ac6c: mov    rbx,QWORD PTR [rsi+0x8]
    0x2c8ac70: test   rbx,rbx
    0x2c8ac73: je     2c8ac95
    0x2c8ac75: lea    r15,[rsp+0x8]
    0x2c8ac7a: mov    rdi,r15
    0x2c8ac7d: mov    rsi,rdx
    0x2c8ac80: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8ac85: mov    rdi,r14
    0x2c8ac88: mov    rsi,rbx
    0x2c8ac8b: mov    rdx,r15
    0x2c8ac8e: call   1e99170 <GameCore::Map::CityPlots::GetPurchasedByCityID(GameCore::PlotCoord) const@plt>
    0x2c8ac93: jmp    2c8acad
    0x2c8ac95: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8ac99: mov    rdi,r14
    0x2c8ac9c: test   rsi,rsi
    0x2c8ac9f: je     2c8aca8
    0x2c8aca1: call   1fb05b0 <GameCore::Cache::Map::CityPlots::GetPurchasedByCityID(GameCore::PlotCoord const&) const@plt>
    0x2c8aca6: jmp    2c8acad
    0x2c8aca8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2c8acad: mov    rax,r14
    0x2c8acb0: add    rsp,0x10
    0x2c8acb4: pop    rbx
    0x2c8acb5: pop    r14
    0x2c8acb7: pop    r15
    0x2c8acb9: ret
    */
    throw "TODO: reconstruct 0x2c8ac60";
}
// XP2 pending 0x2c8acc0
uint GameCore::Exports::MapCityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const {
    /* XP2 assembly
    0x2c8acc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8acc4: test   rax,rax
    0x2c8acc7: je     2c8acd1
    0x2c8acc9: mov    rdi,rax
    0x2c8accc: jmp    1ec8090 <GameCore::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c8acd1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8acd5: test   rdi,rdi
    0x2c8acd8: je     2c8acdf
    0x2c8acda: jmp    1f5da10 <GameCore::Cache::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c8acdf: xor    eax,eax
    0x2c8ace1: ret
    */
    throw "TODO: reconstruct 0x2c8acc0";
}
// XP2 pending 0x2c8abf0
void GameCore::Exports::MapCityPlots::Destroy() {
    /* XP2 assembly
    0x2c8abf0: jmp    1f59ae0 <GameCore::Exports::MapCityPlots::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8abf0";
}
// XP2 pending 0x2c8ad10
unsigned int GameCore::Exports::MapCityPlots::IncrementReference() {
    /* XP2 assembly
    0x2c8ad10: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8ad13: add    eax,0x1
    0x2c8ad16: mov    DWORD PTR [rdi+0x18],eax
    0x2c8ad19: ret
    */
    throw "TODO: reconstruct 0x2c8ad10";
}
// XP2 pending 0x2c8ad20
unsigned int GameCore::Exports::MapCityPlots::DecrementReference() {
    /* XP2 assembly
    0x2c8ad20: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8ad23: cmp    eax,0x1
    0x2c8ad26: jne    2c8ad35
    0x2c8ad28: push   rax
    0x2c8ad29: call   1e22d90 <GameCore::Exports::MapCityPlots::operator delete(void*)@plt>
    0x2c8ad2e: xor    eax,eax
    0x2c8ad30: add    rsp,0x8
    0x2c8ad34: ret
    0x2c8ad35: add    eax,0xffffffff
    0x2c8ad38: mov    DWORD PTR [rdi+0x18],eax
    0x2c8ad3b: ret
    */
    throw "TODO: reconstruct 0x2c8ad20";
}
// XP2 pending 0x2c8aae0
void GameCore::Exports::MapCityPlots::operator delete(void * p) {
    /* XP2 assembly
    0x2c8aae0: push   rax
    0x2c8aae1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8aae6: pop    rax
    0x2c8aae7: ret
    0x2c8aae8: mov    rdi,rax
    0x2c8aaeb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8aae0";
}
// XP2 pending 0x2c8aaf0
void * GameCore::Exports::MapCityPlots::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8aaf0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8aaf0";
}
#endif // XP2 scaffold
