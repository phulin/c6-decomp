
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerVisibilityManager
// XP2 pending 0x2c91970
GameCore::Exports::PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager) {
    /* XP2 assembly
    0x2c91970: push   r14
    0x2c91972: push   rbx
    0x2c91973: push   rax
    0x2c91974: mov    r14,rsi
    0x2c91977: mov    rbx,rdi
    0x2c9197a: call   1f006e0 <GameCore::Interfaces::IPlayerVisibilityManager1::IPlayerVisibilityManager1()@plt>
    0x2c9197f: mov    rax,QWORD PTR [rip+0xe8dd12]        # 3b1f698 <vtable for GameCore::Exports::PlayerVisibilityManager+0x2f798>
    0x2c91986: add    rax,0x10
    0x2c9198a: mov    QWORD PTR [rbx],rax
    0x2c9198d: mov    QWORD PTR [rbx+0x8],r14
    0x2c91991: mov    QWORD PTR [rbx+0x10],0x0
    0x2c91999: mov    DWORD PTR [rbx+0x18],0x1
    0x2c919a0: add    rsp,0x8
    0x2c919a4: pop    rbx
    0x2c919a5: pop    r14
    0x2c919a7: ret
    */
    throw "TODO: reconstruct 0x2c91970";
}
// XP2 pending 0x2c919b0
GameCore::Exports::PlayerVisibilityManager::PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager) {
    /* XP2 assembly
    0x2c919b0: push   r14
    0x2c919b2: push   rbx
    0x2c919b3: push   rax
    0x2c919b4: mov    r14,rsi
    0x2c919b7: mov    rbx,rdi
    0x2c919ba: call   1f006e0 <GameCore::Interfaces::IPlayerVisibilityManager1::IPlayerVisibilityManager1()@plt>
    0x2c919bf: mov    rax,QWORD PTR [rip+0xe8dcd2]        # 3b1f698 <vtable for GameCore::Exports::PlayerVisibilityManager+0x2f798>
    0x2c919c6: add    rax,0x10
    0x2c919ca: mov    QWORD PTR [rbx],rax
    0x2c919cd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c919d5: mov    QWORD PTR [rbx+0x10],r14
    0x2c919d9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c919e0: add    rsp,0x8
    0x2c919e4: pop    rbx
    0x2c919e5: pop    r14
    0x2c919e7: ret
    */
    throw "TODO: reconstruct 0x2c919b0";
}
// XP2 pending 0x2c919f0
GameCore::Exports::PlayerVisibilityManager::~PlayerVisibilityManager() {
    /* XP2 assembly
    0x2c919f0: ret
    */
    throw "TODO: reconstruct 0x2c919f0";
}
// XP2 pending 0x2c91a00
void * GameCore::Exports::PlayerVisibilityManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c91a00: push   r15
    0x2c91a02: push   r14
    0x2c91a04: push   rbx
    0x2c91a05: mov    r15,rdx
    0x2c91a08: mov    rbx,rsi
    0x2c91a0b: mov    r14,rdi
    0x2c91a0e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c91a13: mov    rcx,rdx
    0x2c91a16: mov    rdi,rbx
    0x2c91a19: mov    rsi,r15
    0x2c91a1c: mov    rdx,rax
    0x2c91a1f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c91a24: test   al,al
    0x2c91a26: jne    2c91a42
    0x2c91a28: call   1e76d60 <GameCore::Interfaces::IPlayerVisibilityManager1::GetInterfaceId()@plt>
    0x2c91a2d: mov    rcx,rdx
    0x2c91a30: mov    rdi,rbx
    0x2c91a33: mov    rsi,r15
    0x2c91a36: mov    rdx,rax
    0x2c91a39: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c91a3e: test   al,al
    0x2c91a40: je     2c91a4c
    0x2c91a42: mov    rdi,r14
    0x2c91a45: call   1eb7790 <GameCore::Exports::PlayerVisibilityManager::IncrementReference()@plt>
    0x2c91a4a: jmp    2c91a4f
    0x2c91a4c: xor    r14d,r14d
    0x2c91a4f: mov    rax,r14
    0x2c91a52: pop    rbx
    0x2c91a53: pop    r14
    0x2c91a55: pop    r15
    0x2c91a57: ret
    */
    throw "TODO: reconstruct 0x2c91a00";
}
// XP2 pending 0x2c91c30
GameCore::Interfaces::IPlayerVisibility1 * GameCore::Exports::PlayerVisibilityManager::GetVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2c91c30: push   rbp
    0x2c91c31: push   r15
    0x2c91c33: push   r14
    0x2c91c35: push   rbx
    0x2c91c36: push   rax
    0x2c91c37: mov    r15d,esi
    0x2c91c3a: mov    rbx,rdi
    0x2c91c3d: mov    rbp,QWORD PTR [rbx+0x8]
    0x2c91c41: mov    edi,0x20
    0x2c91c46: call   1ea86d0 <GameCore::Exports::PlayerVisibility::operator new(unsigned long)@plt>
    0x2c91c4b: mov    r14,rax
    0x2c91c4e: cmp    rbp,0x0
    0x2c91c52: je     2c91c6d
    0x2c91c54: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91c58: mov    esi,r15d
    0x2c91c5b: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91c60: mov    rdi,r14
    0x2c91c63: mov    rsi,rax
    0x2c91c66: call   1f4b000 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance*)@plt>
    0x2c91c6b: jmp    2c91c84
    0x2c91c6d: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c91c71: mov    esi,r15d
    0x2c91c74: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91c79: mov    rdi,r14
    0x2c91c7c: mov    rsi,rax
    0x2c91c7f: call   1f94a90 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Cache::Map::Player::Visibility::Instance const*)@plt>
    0x2c91c84: mov    rax,r14
    0x2c91c87: add    rsp,0x8
    0x2c91c8b: pop    rbx
    0x2c91c8c: pop    r14
    0x2c91c8e: pop    r15
    0x2c91c90: pop    rbp
    0x2c91c91: ret
    0x2c91c92: jmp    2c91c94
    0x2c91c94: mov    rbp,rax
    0x2c91c97: mov    rdi,r14
    0x2c91c9a: call   1ec61c0 <GameCore::Exports::PlayerVisibility::operator delete(void*)@plt>
    0x2c91c9f: mov    rdi,rbp
    0x2c91ca2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c91c30";
}
// XP2 pending 0x2c91cb0
const GameCore::Interfaces::IPlayerVisibility1 * GameCore::Exports::PlayerVisibilityManager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c91cb0: push   rbp
    0x2c91cb1: push   r15
    0x2c91cb3: push   r14
    0x2c91cb5: push   rbx
    0x2c91cb6: push   rax
    0x2c91cb7: mov    r15d,esi
    0x2c91cba: mov    rbx,rdi
    0x2c91cbd: mov    rbp,QWORD PTR [rbx+0x8]
    0x2c91cc1: mov    edi,0x20
    0x2c91cc6: call   1ea86d0 <GameCore::Exports::PlayerVisibility::operator new(unsigned long)@plt>
    0x2c91ccb: mov    r14,rax
    0x2c91cce: cmp    rbp,0x0
    0x2c91cd2: je     2c91ced
    0x2c91cd4: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91cd8: mov    esi,r15d
    0x2c91cdb: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91ce0: mov    rdi,r14
    0x2c91ce3: mov    rsi,rax
    0x2c91ce6: call   1f4b000 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance*)@plt>
    0x2c91ceb: jmp    2c91d04
    0x2c91ced: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c91cf1: mov    esi,r15d
    0x2c91cf4: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91cf9: mov    rdi,r14
    0x2c91cfc: mov    rsi,rax
    0x2c91cff: call   1f94a90 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Cache::Map::Player::Visibility::Instance const*)@plt>
    0x2c91d04: mov    rax,r14
    0x2c91d07: add    rsp,0x8
    0x2c91d0b: pop    rbx
    0x2c91d0c: pop    r14
    0x2c91d0e: pop    r15
    0x2c91d10: pop    rbp
    0x2c91d11: ret
    0x2c91d12: jmp    2c91d14
    0x2c91d14: mov    rbp,rax
    0x2c91d17: mov    rdi,r14
    0x2c91d1a: call   1ec61c0 <GameCore::Exports::PlayerVisibility::operator delete(void*)@plt>
    0x2c91d1f: mov    rdi,rbp
    0x2c91d22: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c91cb0";
}
// XP2 pending 0x2c91a70
bool GameCore::Exports::PlayerVisibilityManager::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c91a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91a74: test   rax,rax
    0x2c91a77: je     2c91a81
    0x2c91a79: mov    rdi,rax
    0x2c91a7c: jmp    1e1c5c0 <GameCore::Map::Player::Visibility::Manager::IsValid(int, int) const@plt>
    0x2c91a81: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91a85: jmp    1ea7cc0 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91a70";
}
// XP2 pending 0x2c91a90
bool GameCore::Exports::PlayerVisibilityManager::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91a90: push   r14
    0x2c91a92: push   rbx
    0x2c91a93: sub    rsp,0x18
    0x2c91a97: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c91a9b: test   rbx,rbx
    0x2c91a9e: je     2c91aba
    0x2c91aa0: lea    r14,[rsp+0x10]
    0x2c91aa5: mov    rdi,r14
    0x2c91aa8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c91aad: mov    rdi,rbx
    0x2c91ab0: mov    rsi,r14
    0x2c91ab3: call   1ecee40 <GameCore::Map::Player::Visibility::Manager::IsValid(GameCore::PlotCoord) const@plt>
    0x2c91ab8: jmp    2c91ad6
    0x2c91aba: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c91abe: lea    r14,[rsp+0x8]
    0x2c91ac3: mov    rdi,r14
    0x2c91ac6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c91acb: mov    rdi,rbx
    0x2c91ace: mov    rsi,r14
    0x2c91ad1: call   1e0d6b0 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(GameCore::PlotCoord) const@plt>
    0x2c91ad6: add    rsp,0x18
    0x2c91ada: pop    rbx
    0x2c91adb: pop    r14
    0x2c91add: ret
    */
    throw "TODO: reconstruct 0x2c91a90";
}
// XP2 pending 0x2c91ae0
bool GameCore::Exports::PlayerVisibilityManager::IsValid(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2c91ae0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91ae4: test   rax,rax
    0x2c91ae7: je     2c91af1
    0x2c91ae9: mov    rdi,rax
    0x2c91aec: jmp    1ef79c0 <GameCore::Map::Player::Visibility::Manager::IsValid(unsigned int) const@plt>
    0x2c91af1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91af5: jmp    1ee81d0 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91ae0";
}
// XP2 pending 0x2c91b00
bool GameCore::Exports::PlayerVisibilityManager::IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    /* XP2 assembly
    0x2c91b00: push   rbp
    0x2c91b01: push   rbx
    0x2c91b02: push   rax
    0x2c91b03: mov    ebx,ecx
    0x2c91b05: mov    ebp,edx
    0x2c91b07: mov    rax,rdi
    0x2c91b0a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91b0e: test   rdi,rdi
    0x2c91b11: je     2c91b2a
    0x2c91b13: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b18: mov    rdi,rax
    0x2c91b1b: mov    esi,ebp
    0x2c91b1d: mov    edx,ebx
    0x2c91b1f: add    rsp,0x8
    0x2c91b23: pop    rbx
    0x2c91b24: pop    rbp
    0x2c91b25: jmp    1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2c91b2a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91b2e: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b33: mov    rdi,rax
    0x2c91b36: mov    esi,ebp
    0x2c91b38: mov    edx,ebx
    0x2c91b3a: add    rsp,0x8
    0x2c91b3e: pop    rbx
    0x2c91b3f: pop    rbp
    0x2c91b40: jmp    1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91b00";
}
// XP2 pending 0x2c91b50
bool GameCore::Exports::PlayerVisibilityManager::IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    /* XP2 assembly
    0x2c91b50: push   rbp
    0x2c91b51: push   rbx
    0x2c91b52: push   rax
    0x2c91b53: mov    ebx,ecx
    0x2c91b55: mov    ebp,edx
    0x2c91b57: mov    rax,rdi
    0x2c91b5a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91b5e: test   rdi,rdi
    0x2c91b61: je     2c91b7a
    0x2c91b63: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b68: mov    rdi,rax
    0x2c91b6b: mov    esi,ebp
    0x2c91b6d: mov    edx,ebx
    0x2c91b6f: add    rsp,0x8
    0x2c91b73: pop    rbx
    0x2c91b74: pop    rbp
    0x2c91b75: jmp    1f60d20 <GameCore::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2c91b7a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91b7e: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b83: mov    rdi,rax
    0x2c91b86: mov    esi,ebp
    0x2c91b88: mov    edx,ebx
    0x2c91b8a: add    rsp,0x8
    0x2c91b8e: pop    rbx
    0x2c91b8f: pop    rbp
    0x2c91b90: jmp    1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91b50";
}
// XP2 pending 0x2c91ba0
bool GameCore::Exports::PlayerVisibilityManager::IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c91ba0: push   rbp
    0x2c91ba1: push   r14
    0x2c91ba3: push   rbx
    0x2c91ba4: mov    r14d,r8d
    0x2c91ba7: mov    ebp,ecx
    0x2c91ba9: mov    ebx,edx
    0x2c91bab: mov    rax,rdi
    0x2c91bae: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91bb2: test   rdi,rdi
    0x2c91bb5: je     2c91bcf
    0x2c91bb7: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91bbc: mov    rdi,rax
    0x2c91bbf: mov    esi,ebx
    0x2c91bc1: mov    edx,ebp
    0x2c91bc3: mov    ecx,r14d
    0x2c91bc6: pop    rbx
    0x2c91bc7: pop    r14
    0x2c91bc9: pop    rbp
    0x2c91bca: jmp    1f2b9a0 <GameCore::Map::Player::Visibility::Instance::IsLayerVisible(int, int, unsigned int) const@plt>
    0x2c91bcf: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91bd3: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91bd8: mov    rdi,rax
    0x2c91bdb: mov    esi,ebx
    0x2c91bdd: mov    edx,ebp
    0x2c91bdf: mov    ecx,r14d
    0x2c91be2: pop    rbx
    0x2c91be3: pop    r14
    0x2c91be5: pop    rbp
    0x2c91be6: jmp    1f6d890 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(int, int, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91ba0";
}
// XP2 pending 0x2c91bf0
bool GameCore::Exports::PlayerVisibilityManager::IsVisibleToAnyHuman(int iX, int iY) const {
    /* XP2 assembly
    0x2c91bf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91bf4: test   rax,rax
    0x2c91bf7: je     2c91c01
    0x2c91bf9: mov    rdi,rax
    0x2c91bfc: jmp    1e32a50 <GameCore::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int, int) const@plt>
    0x2c91c01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91c05: jmp    1e934d0 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91bf0";
}
// XP2 pending 0x2c91c10
bool GameCore::Exports::PlayerVisibilityManager::IsVisibleToAnyPlayer(int iX, int iY) const {
    /* XP2 assembly
    0x2c91c10: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91c14: test   rax,rax
    0x2c91c17: je     2c91c21
    0x2c91c19: mov    rdi,rax
    0x2c91c1c: jmp    1ed0560 <GameCore::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int, int) const@plt>
    0x2c91c21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91c25: jmp    1eb7dc0 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91c10";
}
// XP2 pending 0x2c91d30
uint GameCore::Exports::PlayerVisibilityManager::GetLayerCount() const {
    /* XP2 assembly
    0x2c91d30: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91d34: test   rax,rax
    0x2c91d37: je     2c91d41
    0x2c91d39: mov    rdi,rax
    0x2c91d3c: jmp    1f00930 <GameCore::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    0x2c91d41: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91d45: jmp    1f51e90 <GameCore::Cache::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    */
    throw "TODO: reconstruct 0x2c91d30";
}
// XP2 pending 0x2c91d50
uint GameCore::Exports::PlayerVisibilityManager::GetLayerIndexID(uint uiIndex) const {
    /* XP2 assembly
    0x2c91d50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91d54: test   rax,rax
    0x2c91d57: je     2c91d61
    0x2c91d59: mov    rdi,rax
    0x2c91d5c: jmp    1ec95f0 <GameCore::Map::Player::Visibility::Manager::GetLayerIndexID(unsigned int) const@plt>
    0x2c91d61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91d65: jmp    1faa180 <GameCore::Cache::Map::Player::Visibility::Manager::GetLayerIndexID(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91d50";
}
// XP2 pending 0x2c91d70
int GameCore::Exports::PlayerVisibilityManager::GetLayerValue(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c91d70: push   rbp
    0x2c91d71: push   rbx
    0x2c91d72: push   rax
    0x2c91d73: mov    ebx,ecx
    0x2c91d75: mov    ebp,edx
    0x2c91d77: mov    rax,rdi
    0x2c91d7a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91d7e: test   rdi,rdi
    0x2c91d81: je     2c91d96
    0x2c91d83: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91d88: mov    rdi,rax
    0x2c91d8b: mov    esi,ebp
    0x2c91d8d: mov    edx,ebx
    0x2c91d8f: call   1f511e0 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x2c91d94: jmp    2c91dab
    0x2c91d96: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91d9a: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91d9f: mov    rdi,rax
    0x2c91da2: mov    esi,ebp
    0x2c91da4: mov    edx,ebx
    0x2c91da6: call   1e54a30 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x2c91dab: cwde
    0x2c91dac: add    rsp,0x8
    0x2c91db0: pop    rbx
    0x2c91db1: pop    rbp
    0x2c91db2: ret
    */
    throw "TODO: reconstruct 0x2c91d70";
}
// XP2 pending 0x2c91dc0
int GameCore::Exports::PlayerVisibilityManager::ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, int iDelta) {
    /* XP2 assembly
    0x2c91dc0: push   rbp
    0x2c91dc1: push   r15
    0x2c91dc3: push   r14
    0x2c91dc5: push   r12
    0x2c91dc7: push   rbx
    0x2c91dc8: sub    rsp,0x10
    0x2c91dcc: mov    r14d,ecx
    0x2c91dcf: mov    r15d,edx
    0x2c91dd2: mov    ebx,esi
    0x2c91dd4: mov    rbp,QWORD PTR [rdi+0x8]
    0x2c91dd8: test   rbp,rbp
    0x2c91ddb: je     2c91e14
    0x2c91ddd: lea    r12,[rsp+0x8]
    0x2c91de2: mov    rdi,r12
    0x2c91de5: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2c91dea: mov    r8d,0xffffffff
    0x2c91df0: mov    r9d,0x0
    0x2c91df6: mov    rdi,rbp
    0x2c91df9: mov    esi,ebx
    0x2c91dfb: mov    edx,r15d
    0x2c91dfe: mov    ecx,r14d
    0x2c91e01: push   r12
    0x2c91e03: push   0x1
    0x2c91e05: push   0xffffffffffffffff
    0x2c91e07: push   0x0
    0x2c91e09: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x2c91e0e: add    rsp,0x20
    0x2c91e12: jmp    2c91e16
    0x2c91e14: xor    eax,eax
    0x2c91e16: add    rsp,0x10
    0x2c91e1a: pop    rbx
    0x2c91e1b: pop    r12
    0x2c91e1d: pop    r14
    0x2c91e1f: pop    r15
    0x2c91e21: pop    rbp
    0x2c91e22: ret
    */
    throw "TODO: reconstruct 0x2c91dc0";
}
// XP2 pending 0x2c91a60
void GameCore::Exports::PlayerVisibilityManager::Destroy() {
    /* XP2 assembly
    0x2c91a60: jmp    1faca50 <GameCore::Exports::PlayerVisibilityManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c91a60";
}
// XP2 pending 0x2c91e70
unsigned int GameCore::Exports::PlayerVisibilityManager::IncrementReference() {
    /* XP2 assembly
    0x2c91e70: mov    eax,DWORD PTR [rdi+0x18]
    0x2c91e73: add    eax,0x1
    0x2c91e76: mov    DWORD PTR [rdi+0x18],eax
    0x2c91e79: ret
    */
    throw "TODO: reconstruct 0x2c91e70";
}
// XP2 pending 0x2c91e80
unsigned int GameCore::Exports::PlayerVisibilityManager::DecrementReference() {
    /* XP2 assembly
    0x2c91e80: mov    eax,DWORD PTR [rdi+0x18]
    0x2c91e83: cmp    eax,0x1
    0x2c91e86: jne    2c91e95
    0x2c91e88: push   rax
    0x2c91e89: call   1ee7a90 <GameCore::Exports::PlayerVisibilityManager::operator delete(void*)@plt>
    0x2c91e8e: xor    eax,eax
    0x2c91e90: add    rsp,0x8
    0x2c91e94: ret
    0x2c91e95: add    eax,0xffffffff
    0x2c91e98: mov    DWORD PTR [rdi+0x18],eax
    0x2c91e9b: ret
    */
    throw "TODO: reconstruct 0x2c91e80";
}
// XP2 pending 0x2c91950
void GameCore::Exports::PlayerVisibilityManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c91950: push   rax
    0x2c91951: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c91956: pop    rax
    0x2c91957: ret
    0x2c91958: mov    rdi,rax
    0x2c9195b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c91950";
}
// XP2 pending 0x2c91960
void * GameCore::Exports::PlayerVisibilityManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c91960: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c91960";
}
#endif // XP2 scaffold
