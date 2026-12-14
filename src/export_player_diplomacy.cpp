
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerDiplomacy
// XP2 pending 0x2c8eca0
GameCore::Exports::PlayerDiplomacy::PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy) {
    /* XP2 assembly
    0x2c8eca0: push   r14
    0x2c8eca2: push   rbx
    0x2c8eca3: push   rax
    0x2c8eca4: mov    r14,rsi
    0x2c8eca7: mov    rbx,rdi
    0x2c8ecaa: call   1e20820 <GameCore::Interfaces::IPlayerDiplomacy1::IPlayerDiplomacy1()@plt>
    0x2c8ecaf: lea    rdi,[rbx+0x8]
    0x2c8ecb3: call   1e754e0 <GameCore::Interfaces::IPlayerDiplomacy2::IPlayerDiplomacy2()@plt>
    0x2c8ecb8: mov    rax,QWORD PTR [rip+0xe8b8c1]        # 3b1a580 <vtable for GameCore::Exports::PlayerDiplomacy+0x2b390>
    0x2c8ecbf: lea    rcx,[rax+0x10]
    0x2c8ecc3: mov    QWORD PTR [rbx],rcx
    0x2c8ecc6: add    rax,0x60
    0x2c8ecca: mov    QWORD PTR [rbx+0x8],rax
    0x2c8ecce: mov    QWORD PTR [rbx+0x10],r14
    0x2c8ecd2: mov    QWORD PTR [rbx+0x18],0x0
    0x2c8ecda: mov    DWORD PTR [rbx+0x20],0x1
    0x2c8ece1: add    rsp,0x8
    0x2c8ece5: pop    rbx
    0x2c8ece6: pop    r14
    0x2c8ece8: ret
    */
    throw "TODO: reconstruct 0x2c8eca0";
}
// XP2 pending 0x2c8ecf0
GameCore::Exports::PlayerDiplomacy::PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy) {
    /* XP2 assembly
    0x2c8ecf0: push   r14
    0x2c8ecf2: push   rbx
    0x2c8ecf3: push   rax
    0x2c8ecf4: mov    r14,rsi
    0x2c8ecf7: mov    rbx,rdi
    0x2c8ecfa: call   1e20820 <GameCore::Interfaces::IPlayerDiplomacy1::IPlayerDiplomacy1()@plt>
    0x2c8ecff: lea    rdi,[rbx+0x8]
    0x2c8ed03: call   1e754e0 <GameCore::Interfaces::IPlayerDiplomacy2::IPlayerDiplomacy2()@plt>
    0x2c8ed08: mov    rax,QWORD PTR [rip+0xe8b871]        # 3b1a580 <vtable for GameCore::Exports::PlayerDiplomacy+0x2b390>
    0x2c8ed0f: lea    rcx,[rax+0x10]
    0x2c8ed13: mov    QWORD PTR [rbx],rcx
    0x2c8ed16: add    rax,0x60
    0x2c8ed1a: mov    QWORD PTR [rbx+0x8],rax
    0x2c8ed1e: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8ed26: mov    QWORD PTR [rbx+0x18],r14
    0x2c8ed2a: mov    DWORD PTR [rbx+0x20],0x1
    0x2c8ed31: add    rsp,0x8
    0x2c8ed35: pop    rbx
    0x2c8ed36: pop    r14
    0x2c8ed38: ret
    */
    throw "TODO: reconstruct 0x2c8ecf0";
}
// XP2 pending 0x2c8ed40
void * GameCore::Exports::PlayerDiplomacy::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8ed40: push   r15
    0x2c8ed42: push   r14
    0x2c8ed44: push   rbx
    0x2c8ed45: mov    r15,rdx
    0x2c8ed48: mov    rbx,rsi
    0x2c8ed4b: mov    r14,rdi
    0x2c8ed4e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8ed53: mov    rcx,rdx
    0x2c8ed56: mov    rdi,rbx
    0x2c8ed59: mov    rsi,r15
    0x2c8ed5c: mov    rdx,rax
    0x2c8ed5f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8ed64: test   al,al
    0x2c8ed66: jne    2c8ed82
    0x2c8ed68: call   1e604f0 <GameCore::Interfaces::IPlayerDiplomacy1::GetInterfaceId()@plt>
    0x2c8ed6d: mov    rcx,rdx
    0x2c8ed70: mov    rdi,rbx
    0x2c8ed73: mov    rsi,r15
    0x2c8ed76: mov    rdx,rax
    0x2c8ed79: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8ed7e: test   al,al
    0x2c8ed80: je     2c8ed93
    0x2c8ed82: mov    rdi,r14
    0x2c8ed85: call   1e155d0 <GameCore::Exports::PlayerDiplomacy::IncrementReference()@plt>
    0x2c8ed8a: mov    rax,r14
    0x2c8ed8d: pop    rbx
    0x2c8ed8e: pop    r14
    0x2c8ed90: pop    r15
    0x2c8ed92: ret
    0x2c8ed93: call   1edc2e0 <GameCore::Interfaces::IPlayerDiplomacy2::GetInterfaceId()@plt>
    0x2c8ed98: mov    rcx,rdx
    0x2c8ed9b: mov    rdi,rbx
    0x2c8ed9e: mov    rsi,r15
    0x2c8eda1: mov    rdx,rax
    0x2c8eda4: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8eda9: test   al,al
    0x2c8edab: je     2c8edbb
    0x2c8edad: mov    rdi,r14
    0x2c8edb0: call   1e155d0 <GameCore::Exports::PlayerDiplomacy::IncrementReference()@plt>
    0x2c8edb5: add    r14,0x8
    0x2c8edb9: jmp    2c8ed8a
    0x2c8edbb: xor    r14d,r14d
    0x2c8edbe: jmp    2c8ed8a
    */
    throw "TODO: reconstruct 0x2c8ed40";
}
// XP2 pending 0x2c8edf0
bool GameCore::Exports::PlayerDiplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c8edf0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8edf4: test   rax,rax
    0x2c8edf7: je     2c8ee01
    0x2c8edf9: mov    rdi,rax
    0x2c8edfc: jmp    1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2c8ee01: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c8ee05: jmp    1fb8ee0 <GameCore::Cache::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8edf0";
}
// XP2 pending 0x2c8ee10
bool GameCore::Exports::PlayerDiplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c8ee10: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8ee14: test   rax,rax
    0x2c8ee17: je     2c8ee21
    0x2c8ee19: mov    rdi,rax
    0x2c8ee1c: jmp    1f928c0 <GameCore::Player::Diplomacy::IsEnforcingBorders(GameCore::PlayerTypes) const@plt>
    0x2c8ee21: mov    rdi,QWORD PTR [rdi+0x18]
    0x2c8ee25: jmp    1e94c80 <GameCore::Cache::Player::Diplomacy::IsEnforcingBorders(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8ee10";
}
// XP2 pending 0x2c8ee30
void GameCore::Exports::PlayerDiplomacy::FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c8ee30: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8ee34: jmp    1ecb010 <GameCore::Cache::Player::Diplomacy::Fill(GameCore::Player::Diplomacy const*, GameCore::PlayerDiplomacy::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c8ee30";
}
// XP2 pending 0x2c8ee40
int GameCore::Exports::PlayerDiplomacy::GetMinAllianceLevel() const {
    /* XP2 assembly
    0x2c8ee40: push   rbp
    0x2c8ee41: push   r15
    0x2c8ee43: push   r14
    0x2c8ee45: push   r13
    0x2c8ee47: push   r12
    0x2c8ee49: push   rbx
    0x2c8ee4a: push   rax
    0x2c8ee4b: mov    r14,rdi
    0x2c8ee4e: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8ee52: test   rdi,rdi
    0x2c8ee55: je     2c8ef0e
    0x2c8ee5b: mov    DWORD PTR [rsp],0x0
    0x2c8ee62: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2c8ee67: mov    rdi,rax
    0x2c8ee6a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8ee6f: mov    r15d,eax
    0x2c8ee72: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2c8ee77: mov    rdi,rax
    0x2c8ee7a: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2c8ee7f: mov    rbp,rax
    0x2c8ee82: mov    rdi,rbp
    0x2c8ee85: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2c8ee8a: mov    rbx,rax
    0x2c8ee8d: mov    rdi,rbp
    0x2c8ee90: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2c8ee95: mov    rbp,rax
    0x2c8ee98: cmp    rbx,rbp
    0x2c8ee9b: je     2c8ef09
    0x2c8ee9d: lea    r13,[rsp+0x4]
    0x2c8eea2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c8eeb0: mov    rdi,QWORD PTR [rbx]
    0x2c8eeb3: test   rdi,rdi
    0x2c8eeb6: je     2c8ef00
    0x2c8eeb8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8eebd: cmp    eax,r15d
    0x2c8eec0: je     2c8ef00
    0x2c8eec2: mov    r12,QWORD PTR [r14+0x10]
    0x2c8eec6: mov    rdi,QWORD PTR [rbx]
    0x2c8eec9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8eece: mov    rdi,r12
    0x2c8eed1: mov    esi,eax
    0x2c8eed3: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2c8eed8: mov    DWORD PTR [rsp+0x4],eax
    0x2c8eedc: test   eax,eax
    0x2c8eede: je     2c8ef00
    0x2c8eee0: cmp    DWORD PTR [rsp],0x0
    0x2c8eee4: je     2c8eef3
    0x2c8eee6: mov    rdi,rsp
    0x2c8eee9: mov    rsi,r13
    0x2c8eeec: call   1e25dd0 <int const& Platform::Min<int>(int const&, int const&)@plt>
    0x2c8eef1: mov    eax,DWORD PTR [rax]
    0x2c8eef3: mov    DWORD PTR [rsp],eax
    0x2c8eef6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c8ef00: add    rbx,0x8
    0x2c8ef04: cmp    rbp,rbx
    0x2c8ef07: jne    2c8eeb0
    0x2c8ef09: mov    eax,DWORD PTR [rsp]
    0x2c8ef0c: jmp    2c8ef10
    0x2c8ef0e: xor    eax,eax
    0x2c8ef10: add    rsp,0x8
    0x2c8ef14: pop    rbx
    0x2c8ef15: pop    r12
    0x2c8ef17: pop    r13
    0x2c8ef19: pop    r14
    0x2c8ef1b: pop    r15
    0x2c8ef1d: pop    rbp
    0x2c8ef1e: ret
    */
    throw "TODO: reconstruct 0x2c8ee40";
}
// XP2 pending 0x2c8ef30
int GameCore::Exports::PlayerDiplomacy::GetMaxAllianceLevel() const {
    /* XP2 assembly
    0x2c8ef30: push   rbp
    0x2c8ef31: push   r15
    0x2c8ef33: push   r14
    0x2c8ef35: push   r13
    0x2c8ef37: push   r12
    0x2c8ef39: push   rbx
    0x2c8ef3a: push   rax
    0x2c8ef3b: mov    r14,rdi
    0x2c8ef3e: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8ef42: test   rdi,rdi
    0x2c8ef45: je     2c8effe
    0x2c8ef4b: mov    DWORD PTR [rsp],0x0
    0x2c8ef52: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2c8ef57: mov    rdi,rax
    0x2c8ef5a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8ef5f: mov    r15d,eax
    0x2c8ef62: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2c8ef67: mov    rdi,rax
    0x2c8ef6a: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2c8ef6f: mov    rbp,rax
    0x2c8ef72: mov    rdi,rbp
    0x2c8ef75: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2c8ef7a: mov    rbx,rax
    0x2c8ef7d: mov    rdi,rbp
    0x2c8ef80: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2c8ef85: mov    rbp,rax
    0x2c8ef88: cmp    rbx,rbp
    0x2c8ef8b: je     2c8eff9
    0x2c8ef8d: lea    r13,[rsp+0x4]
    0x2c8ef92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c8efa0: mov    rdi,QWORD PTR [rbx]
    0x2c8efa3: test   rdi,rdi
    0x2c8efa6: je     2c8eff0
    0x2c8efa8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8efad: cmp    eax,r15d
    0x2c8efb0: je     2c8eff0
    0x2c8efb2: mov    r12,QWORD PTR [r14+0x10]
    0x2c8efb6: mov    rdi,QWORD PTR [rbx]
    0x2c8efb9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8efbe: mov    rdi,r12
    0x2c8efc1: mov    esi,eax
    0x2c8efc3: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2c8efc8: mov    DWORD PTR [rsp+0x4],eax
    0x2c8efcc: test   eax,eax
    0x2c8efce: je     2c8eff0
    0x2c8efd0: cmp    DWORD PTR [rsp],0x0
    0x2c8efd4: je     2c8efe3
    0x2c8efd6: mov    rdi,rsp
    0x2c8efd9: mov    rsi,r13
    0x2c8efdc: call   1f3f3a0 <int const& Platform::Max<int>(int const&, int const&)@plt>
    0x2c8efe1: mov    eax,DWORD PTR [rax]
    0x2c8efe3: mov    DWORD PTR [rsp],eax
    0x2c8efe6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c8eff0: add    rbx,0x8
    0x2c8eff4: cmp    rbp,rbx
    0x2c8eff7: jne    2c8efa0
    0x2c8eff9: mov    eax,DWORD PTR [rsp]
    0x2c8effc: jmp    2c8f000
    0x2c8effe: xor    eax,eax
    0x2c8f000: add    rsp,0x8
    0x2c8f004: pop    rbx
    0x2c8f005: pop    r12
    0x2c8f007: pop    r13
    0x2c8f009: pop    r14
    0x2c8f00b: pop    r15
    0x2c8f00d: pop    rbp
    0x2c8f00e: ret
    */
    throw "TODO: reconstruct 0x2c8ef30";
}
// XP2 pending 0x2c8f020
float GameCore::Exports::PlayerDiplomacy::GetAverageAllianceLevel() const {
    /* XP2 assembly
    0x2c8f020: push   rbp
    0x2c8f021: push   r15
    0x2c8f023: push   r14
    0x2c8f025: push   r13
    0x2c8f027: push   r12
    0x2c8f029: push   rbx
    0x2c8f02a: push   rax
    0x2c8f02b: mov    r14,rdi
    0x2c8f02e: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8f032: xorps  xmm0,xmm0
    0x2c8f035: test   rdi,rdi
    0x2c8f038: je     2c8f102
    0x2c8f03e: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2c8f043: mov    rdi,rax
    0x2c8f046: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8f04b: mov    r15d,eax
    0x2c8f04e: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2c8f053: mov    rdi,rax
    0x2c8f056: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2c8f05b: mov    rbp,rax
    0x2c8f05e: mov    rdi,rbp
    0x2c8f061: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2c8f066: mov    rbx,rax
    0x2c8f069: mov    rdi,rbp
    0x2c8f06c: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2c8f071: xorps  xmm0,xmm0
    0x2c8f074: mov    r12,rax
    0x2c8f077: cmp    rbx,r12
    0x2c8f07a: je     2c8f102
    0x2c8f080: xor    r13d,r13d
    0x2c8f083: xorps  xmm1,xmm1
    0x2c8f086: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c8f090: mov    rdi,QWORD PTR [rbx]
    0x2c8f093: test   rdi,rdi
    0x2c8f096: je     2c8f0e3
    0x2c8f098: movss  DWORD PTR [rsp+0x4],xmm1
    0x2c8f09e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8f0a3: cmp    eax,r15d
    0x2c8f0a6: jne    2c8f0b0
    0x2c8f0a8: movss  xmm1,DWORD PTR [rsp+0x4]
    0x2c8f0ae: jmp    2c8f0e3
    0x2c8f0b0: mov    rbp,QWORD PTR [r14+0x10]
    0x2c8f0b4: mov    rdi,QWORD PTR [rbx]
    0x2c8f0b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2c8f0bc: mov    rdi,rbp
    0x2c8f0bf: mov    esi,eax
    0x2c8f0c1: call   1e1cb80 <GameCore::Player::Diplomacy::GetAllianceLevelWithPlayer(GameCore::PlayerTypes) const@plt>
    0x2c8f0c6: test   eax,eax
    0x2c8f0c8: je     2c8f0da
    0x2c8f0ca: movss  xmm1,DWORD PTR [rsp+0x4]
    0x2c8f0d0: addss  xmm1,DWORD PTR [rip+0x16bb94]        # 2dfac6c <_fini+0xc98>
    0x2c8f0d8: jmp    2c8f0e0
    0x2c8f0da: movss  xmm1,DWORD PTR [rsp+0x4]
    0x2c8f0e0: add    r13d,eax
    0x2c8f0e3: add    rbx,0x8
    0x2c8f0e7: cmp    r12,rbx
    0x2c8f0ea: jne    2c8f090
    0x2c8f0ec: xorps  xmm0,xmm0
    0x2c8f0ef: ucomiss xmm1,xmm0
    0x2c8f0f2: jne    2c8f0f6
    0x2c8f0f4: jnp    2c8f102
    0x2c8f0f6: xorps  xmm0,xmm0
    0x2c8f0f9: cvtsi2ss xmm0,r13d
    0x2c8f0fe: divss  xmm0,xmm1
    0x2c8f102: add    rsp,0x8
    0x2c8f106: pop    rbx
    0x2c8f107: pop    r12
    0x2c8f109: pop    r13
    0x2c8f10b: pop    r14
    0x2c8f10d: pop    r15
    0x2c8f10f: pop    rbp
    0x2c8f110: ret
    */
    throw "TODO: reconstruct 0x2c8f020";
}
// XP2 pending 0x2c8edd0
void GameCore::Exports::PlayerDiplomacy::Destroy() {
    /* XP2 assembly
    0x2c8edd0: jmp    1ef2d80 <GameCore::Exports::PlayerDiplomacy::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8edd0";
}
// XP2 pending 0x2c8f190
unsigned int GameCore::Exports::PlayerDiplomacy::IncrementReference() {
    /* XP2 assembly
    0x2c8f190: mov    eax,DWORD PTR [rdi+0x20]
    0x2c8f193: add    eax,0x1
    0x2c8f196: mov    DWORD PTR [rdi+0x20],eax
    0x2c8f199: ret
    */
    throw "TODO: reconstruct 0x2c8f190";
}
// XP2 pending 0x2c8f1c0
unsigned int GameCore::Exports::PlayerDiplomacy::DecrementReference() {
    /* XP2 assembly
    0x2c8f1c0: mov    eax,DWORD PTR [rdi+0x20]
    0x2c8f1c3: cmp    eax,0x1
    0x2c8f1c6: jne    2c8f1d5
    0x2c8f1c8: push   rax
    0x2c8f1c9: call   1f7a5b0 <GameCore::Exports::PlayerDiplomacy::operator delete(void*)@plt>
    0x2c8f1ce: xor    eax,eax
    0x2c8f1d0: add    rsp,0x8
    0x2c8f1d4: ret
    0x2c8f1d5: add    eax,0xffffffff
    0x2c8f1d8: mov    DWORD PTR [rdi+0x20],eax
    0x2c8f1db: ret
    */
    throw "TODO: reconstruct 0x2c8f1c0";
}
// XP2 pending 0x2c8ec80
void GameCore::Exports::PlayerDiplomacy::operator delete(void * p) {
    /* XP2 assembly
    0x2c8ec80: push   rax
    0x2c8ec81: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8ec86: pop    rax
    0x2c8ec87: ret
    0x2c8ec88: mov    rdi,rax
    0x2c8ec8b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8ec80";
}
// XP2 pending 0x2c8ec90
void * GameCore::Exports::PlayerDiplomacy::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8ec90: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8ec90";
}
#endif // XP2 scaffold
