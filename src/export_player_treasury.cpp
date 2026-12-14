
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerTreasury
// XP2 pending 0x2c90dd0
GameCore::Exports::PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury * pkTreasury) {
    /* XP2 assembly
    0x2c90dd0: push   r14
    0x2c90dd2: push   rbx
    0x2c90dd3: push   rax
    0x2c90dd4: mov    r14,rsi
    0x2c90dd7: mov    rbx,rdi
    0x2c90dda: call   1e4e3e0 <GameCore::Interfaces::IPlayerTreasury1::IPlayerTreasury1()@plt>
    0x2c90ddf: mov    rax,QWORD PTR [rip+0xe9046a]        # 3b21250 <vtable for GameCore::Exports::PlayerTreasury+0x316a0>
    0x2c90de6: add    rax,0x10
    0x2c90dea: mov    QWORD PTR [rbx],rax
    0x2c90ded: mov    QWORD PTR [rbx+0x8],r14
    0x2c90df1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c90df9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c90e00: add    rsp,0x8
    0x2c90e04: pop    rbx
    0x2c90e05: pop    r14
    0x2c90e07: ret
    */
    throw "TODO: reconstruct 0x2c90dd0";
}
// XP2 pending 0x2c90e10
GameCore::Exports::PlayerTreasury::PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury) {
    /* XP2 assembly
    0x2c90e10: push   r14
    0x2c90e12: push   rbx
    0x2c90e13: push   rax
    0x2c90e14: mov    r14,rsi
    0x2c90e17: mov    rbx,rdi
    0x2c90e1a: call   1e4e3e0 <GameCore::Interfaces::IPlayerTreasury1::IPlayerTreasury1()@plt>
    0x2c90e1f: mov    rax,QWORD PTR [rip+0xe9042a]        # 3b21250 <vtable for GameCore::Exports::PlayerTreasury+0x316a0>
    0x2c90e26: add    rax,0x10
    0x2c90e2a: mov    QWORD PTR [rbx],rax
    0x2c90e2d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c90e35: mov    QWORD PTR [rbx+0x10],r14
    0x2c90e39: mov    DWORD PTR [rbx+0x18],0x1
    0x2c90e40: add    rsp,0x8
    0x2c90e44: pop    rbx
    0x2c90e45: pop    r14
    0x2c90e47: ret
    */
    throw "TODO: reconstruct 0x2c90e10";
}
// XP2 pending 0x2c90e50
GameCore::Exports::PlayerTreasury::~PlayerTreasury() {
    /* XP2 assembly
    0x2c90e50: ret
    */
    throw "TODO: reconstruct 0x2c90e50";
}
// XP2 pending 0x2c90e60
void * GameCore::Exports::PlayerTreasury::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c90e60: push   r15
    0x2c90e62: push   r14
    0x2c90e64: push   rbx
    0x2c90e65: mov    r15,rdx
    0x2c90e68: mov    rbx,rsi
    0x2c90e6b: mov    r14,rdi
    0x2c90e6e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c90e73: mov    rcx,rdx
    0x2c90e76: mov    rdi,rbx
    0x2c90e79: mov    rsi,r15
    0x2c90e7c: mov    rdx,rax
    0x2c90e7f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c90e84: test   al,al
    0x2c90e86: jne    2c90ea2
    0x2c90e88: call   1e803d0 <GameCore::Interfaces::IPlayerTreasury1::GetInterfaceId()@plt>
    0x2c90e8d: mov    rcx,rdx
    0x2c90e90: mov    rdi,rbx
    0x2c90e93: mov    rsi,r15
    0x2c90e96: mov    rdx,rax
    0x2c90e99: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c90e9e: test   al,al
    0x2c90ea0: je     2c90eac
    0x2c90ea2: mov    rdi,r14
    0x2c90ea5: call   1f78e10 <GameCore::Exports::PlayerTreasury::IncrementReference()@plt>
    0x2c90eaa: jmp    2c90eaf
    0x2c90eac: xor    r14d,r14d
    0x2c90eaf: mov    rax,r14
    0x2c90eb2: pop    rbx
    0x2c90eb3: pop    r14
    0x2c90eb5: pop    r15
    0x2c90eb7: ret
    */
    throw "TODO: reconstruct 0x2c90e60";
}
// XP2 pending 0x2c90ed0
GameCore::FixedPoint GameCore::Exports::PlayerTreasury::GetGoldYield() const {
    /* XP2 assembly
    0x2c90ed0: push   rbx
    0x2c90ed1: mov    rbx,rdi
    0x2c90ed4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c90ed8: test   rax,rax
    0x2c90edb: je     2c90eea
    0x2c90edd: mov    rdi,rbx
    0x2c90ee0: mov    rsi,rax
    0x2c90ee3: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x2c90ee8: jmp    2c90ef6
    0x2c90eea: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c90eee: mov    rdi,rbx
    0x2c90ef1: call   1fb8db8 <GameCore::Cache::Player::Treasury::GetGoldYield() const@plt>
    0x2c90ef6: mov    rax,rbx
    0x2c90ef9: pop    rbx
    0x2c90efa: ret
    */
    throw "TODO: reconstruct 0x2c90ed0";
}
// XP2 pending 0x2c90f00
GameCore::FixedPoint GameCore::Exports::PlayerTreasury::GetGoldBalance() const {
    /* XP2 assembly
    0x2c90f00: push   rbx
    0x2c90f01: mov    rbx,rdi
    0x2c90f04: mov    rax,QWORD PTR [rsi+0x8]
    0x2c90f08: test   rax,rax
    0x2c90f0b: je     2c90f1a
    0x2c90f0d: mov    rdi,rbx
    0x2c90f10: mov    rsi,rax
    0x2c90f13: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2c90f18: jmp    2c90f26
    0x2c90f1a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c90f1e: mov    rdi,rbx
    0x2c90f21: call   1fb8b80 <GameCore::Cache::Player::Treasury::GetGoldBalance() const@plt>
    0x2c90f26: mov    rax,rbx
    0x2c90f29: pop    rbx
    0x2c90f2a: ret
    */
    throw "TODO: reconstruct 0x2c90f00";
}
// XP2 pending 0x2c90ff0
bool GameCore::Exports::PlayerTreasury::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x2c90ff0: push   rbp
    0x2c90ff1: push   r15
    0x2c90ff3: push   r14
    0x2c90ff5: push   rbx
    0x2c90ff6: push   rax
    0x2c90ff7: mov    r14d,ecx
    0x2c90ffa: mov    ebp,edx
    0x2c90ffc: mov    r15d,esi
    0x2c90fff: mov    rbx,rdi
    0x2c91002: mov    rdi,rsp
    0x2c91005: mov    esi,ebp
    0x2c91007: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c9100c: cmp    QWORD PTR [rbx+0x8],0x0
    0x2c91011: je     2c91030
    0x2c91013: mov    edi,DWORD PTR [rsp]
    0x2c91016: call   1f45e20 <GameCore::BuildingTypes GameCore::Types::GetIndexT<GameCore::BuildingTypes>(GameCore::HashID)@plt>
    0x2c9101b: cmp    eax,0xffffffff
    0x2c9101e: je     2c91043
    0x2c91020: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91024: mov    esi,r15d
    0x2c91027: mov    edx,eax
    0x2c91029: call   1ed1730 <GameCore::Player::Treasury::CanAffordBuilding(unsigned int, GameCore::BuildingTypes) const@plt>
    0x2c9102e: jmp    2c91061
    0x2c91030: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c91034: mov    esi,r15d
    0x2c91037: mov    edx,ebp
    0x2c91039: mov    ecx,r14d
    0x2c9103c: call   1e94c90 <GameCore::Cache::Player::Treasury::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x2c91041: jmp    2c91061
    0x2c91043: mov    edi,DWORD PTR [rsp]
    0x2c91046: call   1ec9f00 <GameCore::UnitTypes GameCore::Types::GetIndexT<GameCore::UnitTypes>(GameCore::HashID)@plt>
    0x2c9104b: cmp    eax,0xffffffff
    0x2c9104e: je     2c9106c
    0x2c91050: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91054: mov    esi,r15d
    0x2c91057: mov    edx,eax
    0x2c91059: mov    ecx,r14d
    0x2c9105c: call   1e3d290 <GameCore::Player::Treasury::CanAffordUnit(unsigned int, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x2c91061: add    rsp,0x8
    0x2c91065: pop    rbx
    0x2c91066: pop    r14
    0x2c91068: pop    r15
    0x2c9106a: pop    rbp
    0x2c9106b: ret
    0x2c9106c: xor    eax,eax
    0x2c9106e: jmp    2c91061
    */
    throw "TODO: reconstruct 0x2c90ff0";
}
// XP2 pending 0x2c90f30
int GameCore::Exports::PlayerTreasury::GetTotalMaintenance() const {
    /* XP2 assembly
    0x2c90f30: push   rbx
    0x2c90f31: sub    rsp,0x10
    0x2c90f35: mov    rsi,QWORD PTR [rdi+0x8]
    0x2c90f39: test   rsi,rsi
    0x2c90f3c: je     2c90f59
    0x2c90f3e: lea    rbx,[rsp+0x8]
    0x2c90f43: mov    rdi,rbx
    0x2c90f46: call   1fb8cf8 <GameCore::Player::Treasury::GetTotalMaintenance() const@plt>
    0x2c90f4b: mov    rdi,rbx
    0x2c90f4e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c90f53: add    rsp,0x10
    0x2c90f57: pop    rbx
    0x2c90f58: ret
    0x2c90f59: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90f5d: add    rsp,0x10
    0x2c90f61: pop    rbx
    0x2c90f62: jmp    1fb9428 <GameCore::Cache::Player::Treasury::GetTotalMaintenance() const@plt>
    */
    throw "TODO: reconstruct 0x2c90f30";
}
// XP2 pending 0x2c90f70
int GameCore::Exports::PlayerTreasury::GetBuildingMaintenance() const {
    /* XP2 assembly
    0x2c90f70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90f74: test   rax,rax
    0x2c90f77: je     2c90f81
    0x2c90f79: mov    rdi,rax
    0x2c90f7c: jmp    1fb9330 <GameCore::Player::Treasury::GetBuildingMaintenance() const@plt>
    0x2c90f81: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90f85: jmp    1fb8e60 <GameCore::Cache::Player::Treasury::GetBuildingMaintenance() const@plt>
    */
    throw "TODO: reconstruct 0x2c90f70";
}
// XP2 pending 0x2c90f90
int GameCore::Exports::PlayerTreasury::GetDistrictMaintenance() const {
    /* XP2 assembly
    0x2c90f90: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90f94: test   rax,rax
    0x2c90f97: je     2c90fa1
    0x2c90f99: mov    rdi,rax
    0x2c90f9c: jmp    1fb8bf8 <GameCore::Player::Treasury::GetDistrictMaintenance() const@plt>
    0x2c90fa1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90fa5: jmp    1fb90f0 <GameCore::Cache::Player::Treasury::GetDistrictMaintenance() const@plt>
    */
    throw "TODO: reconstruct 0x2c90f90";
}
// XP2 pending 0x2c90fb0
int GameCore::Exports::PlayerTreasury::GetUnitMaintenance() const {
    /* XP2 assembly
    0x2c90fb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90fb4: test   rax,rax
    0x2c90fb7: je     2c90fc1
    0x2c90fb9: mov    rdi,rax
    0x2c90fbc: jmp    1fb8b10 <GameCore::Player::Treasury::GetUnitMaintenance() const@plt>
    0x2c90fc1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90fc5: jmp    1fb9780 <GameCore::Cache::Player::Treasury::GetUnitMaintenance() const@plt>
    */
    throw "TODO: reconstruct 0x2c90fb0";
}
// XP2 pending 0x2c90fd0
int GameCore::Exports::PlayerTreasury::GetWMDMaintenance() const {
    /* XP2 assembly
    0x2c90fd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90fd4: test   rax,rax
    0x2c90fd7: je     2c90fe1
    0x2c90fd9: mov    rdi,rax
    0x2c90fdc: jmp    1fb8b20 <GameCore::Player::Treasury::GetWMDMaintenance() const@plt>
    0x2c90fe1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90fe5: jmp    1fb9680 <GameCore::Cache::Player::Treasury::GetWMDMaintenance() const@plt>
    */
    throw "TODO: reconstruct 0x2c90fd0";
}
// XP2 pending 0x2c91070
void GameCore::Exports::PlayerTreasury::FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const {
    /* XP2 assembly
    0x2c91070: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c91074: jmp    1f45f80 <GameCore::Cache::Player::Treasury::Fill(GameCore::Player::Treasury const*, GameCore::PlayerTreasury::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c91070";
}
// XP2 pending 0x2c90ec0
void GameCore::Exports::PlayerTreasury::Destroy() {
    /* XP2 assembly
    0x2c90ec0: jmp    1f3af80 <GameCore::Exports::PlayerTreasury::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c90ec0";
}
// XP2 pending 0x2c910c0
unsigned int GameCore::Exports::PlayerTreasury::IncrementReference() {
    /* XP2 assembly
    0x2c910c0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c910c3: add    eax,0x1
    0x2c910c6: mov    DWORD PTR [rdi+0x18],eax
    0x2c910c9: ret
    */
    throw "TODO: reconstruct 0x2c910c0";
}
// XP2 pending 0x2c910d0
unsigned int GameCore::Exports::PlayerTreasury::DecrementReference() {
    /* XP2 assembly
    0x2c910d0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c910d3: cmp    eax,0x1
    0x2c910d6: jne    2c910e5
    0x2c910d8: push   rax
    0x2c910d9: call   1e50930 <GameCore::Exports::PlayerTreasury::operator delete(void*)@plt>
    0x2c910de: xor    eax,eax
    0x2c910e0: add    rsp,0x8
    0x2c910e4: ret
    0x2c910e5: add    eax,0xffffffff
    0x2c910e8: mov    DWORD PTR [rdi+0x18],eax
    0x2c910eb: ret
    */
    throw "TODO: reconstruct 0x2c910d0";
}
// XP2 pending 0x2c90db0
void GameCore::Exports::PlayerTreasury::operator delete(void * p) {
    /* XP2 assembly
    0x2c90db0: push   rax
    0x2c90db1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c90db6: pop    rax
    0x2c90db7: ret
    0x2c90db8: mov    rdi,rax
    0x2c90dbb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c90db0";
}
// XP2 pending 0x2c90dc0
void * GameCore::Exports::PlayerTreasury::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c90dc0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c90dc0";
}
#endif // XP2 scaffold
