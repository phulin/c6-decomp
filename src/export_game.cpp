
#if 0 // XP2 scaffold
// GameCore::Exports::Game
// XP2 pending 0x2c85ce0
GameCore::Exports::Game::Game(GameCore::Game::Instance * pkGame) {
    /* XP2 assembly
    0x2c85ce0: push   r14
    0x2c85ce2: push   rbx
    0x2c85ce3: push   rax
    0x2c85ce4: mov    r14,rsi
    0x2c85ce7: mov    rbx,rdi
    0x2c85cea: call   1e78b60 <GameCore::Interfaces::IGame1::IGame1()@plt>
    0x2c85cef: mov    rax,QWORD PTR [rip+0xe94302]        # 3b19ff8 <vtable for GameCore::Exports::Game+0x2d0a8>
    0x2c85cf6: add    rax,0x10
    0x2c85cfa: mov    QWORD PTR [rbx],rax
    0x2c85cfd: mov    QWORD PTR [rbx+0x8],r14
    0x2c85d01: mov    QWORD PTR [rbx+0x10],0x0
    0x2c85d09: mov    DWORD PTR [rbx+0x18],0x1
    0x2c85d10: test   r14,r14
    0x2c85d13: je     2c85d34
    0x2c85d15: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c85d1a: test   rax,rax
    0x2c85d1d: je     2c85d34
    0x2c85d1f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c85d24: mov    rcx,QWORD PTR [rax]
    0x2c85d27: mov    rdi,rax
    0x2c85d2a: add    rsp,0x8
    0x2c85d2e: pop    rbx
    0x2c85d2f: pop    r14
    0x2c85d31: jmp    QWORD PTR [rcx+0x40]
    0x2c85d34: add    rsp,0x8
    0x2c85d38: pop    rbx
    0x2c85d39: pop    r14
    0x2c85d3b: ret
    */
    throw "TODO: reconstruct 0x2c85ce0";
}
// XP2 pending 0x2c85d40
GameCore::Exports::Game::Game(const GameCore::Cache::Game::Instance * pkGame) {
    /* XP2 assembly
    0x2c85d40: push   r14
    0x2c85d42: push   rbx
    0x2c85d43: push   rax
    0x2c85d44: mov    r14,rsi
    0x2c85d47: mov    rbx,rdi
    0x2c85d4a: call   1e78b60 <GameCore::Interfaces::IGame1::IGame1()@plt>
    0x2c85d4f: mov    rax,QWORD PTR [rip+0xe942a2]        # 3b19ff8 <vtable for GameCore::Exports::Game+0x2d0a8>
    0x2c85d56: add    rax,0x10
    0x2c85d5a: mov    QWORD PTR [rbx],rax
    0x2c85d5d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c85d65: mov    QWORD PTR [rbx+0x10],r14
    0x2c85d69: mov    DWORD PTR [rbx+0x18],0x1
    0x2c85d70: add    rsp,0x8
    0x2c85d74: pop    rbx
    0x2c85d75: pop    r14
    0x2c85d77: ret
    */
    throw "TODO: reconstruct 0x2c85d40";
}
// XP2 pending 0x2c85d80
GameCore::Exports::Game::~Game() {
    /* XP2 assembly
    0x2c85d80: push   rax
    0x2c85d81: mov    rax,QWORD PTR [rip+0xe94270]        # 3b19ff8 <vtable for GameCore::Exports::Game+0x2d0a8>
    0x2c85d88: add    rax,0x10
    0x2c85d8c: mov    QWORD PTR [rdi],rax
    0x2c85d8f: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c85d94: je     2c85dae
    0x2c85d96: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c85d9b: test   rax,rax
    0x2c85d9e: je     2c85dae
    0x2c85da0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2c85da5: mov    rcx,QWORD PTR [rax]
    0x2c85da8: mov    rdi,rax
    0x2c85dab: call   QWORD PTR [rcx+0x38]
    0x2c85dae: pop    rax
    0x2c85daf: ret
    0x2c85db0: mov    rdi,rax
    0x2c85db3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c85d80";
}
// XP2 pending 0x2c85dc0
void * GameCore::Exports::Game::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c85dc0: push   r15
    0x2c85dc2: push   r14
    0x2c85dc4: push   rbx
    0x2c85dc5: mov    r15,rdx
    0x2c85dc8: mov    rbx,rsi
    0x2c85dcb: mov    r14,rdi
    0x2c85dce: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c85dd3: mov    rcx,rdx
    0x2c85dd6: mov    rdi,rbx
    0x2c85dd9: mov    rsi,r15
    0x2c85ddc: mov    rdx,rax
    0x2c85ddf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85de4: test   al,al
    0x2c85de6: jne    2c85e02
    0x2c85de8: call   1e93530 <GameCore::Interfaces::IGame1::GetInterfaceId()@plt>
    0x2c85ded: mov    rcx,rdx
    0x2c85df0: mov    rdi,rbx
    0x2c85df3: mov    rsi,r15
    0x2c85df6: mov    rdx,rax
    0x2c85df9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85dfe: test   al,al
    0x2c85e00: je     2c85e13
    0x2c85e02: mov    rdi,r14
    0x2c85e05: call   1f6ffb0 <GameCore::Exports::Game::IncrementReference()@plt>
    0x2c85e0a: mov    rax,r14
    0x2c85e0d: pop    rbx
    0x2c85e0e: pop    r14
    0x2c85e10: pop    r15
    0x2c85e12: ret
    0x2c85e13: call   1f10c20 <GameCore::Interfaces::IGameEras1::GetInterfaceId()@plt>
    0x2c85e18: mov    rcx,rdx
    0x2c85e1b: mov    rdi,rbx
    0x2c85e1e: mov    rsi,r15
    0x2c85e21: mov    rdx,rax
    0x2c85e24: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85e29: test   al,al
    0x2c85e2b: je     2c85e57
    0x2c85e2d: cmp    QWORD PTR [r14+0x8],0x0
    0x2c85e32: je     2c85f6b
    0x2c85e38: mov    edi,0x18
    0x2c85e3d: call   1ea3780 <GameCore::Exports::GameEras::operator new(unsigned long)@plt>
    0x2c85e42: mov    r14,rax
    0x2c85e45: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x2c85e4a: mov    rdi,r14
    0x2c85e4d: mov    rsi,rax
    0x2c85e50: call   1ef8eb0 <GameCore::Exports::GameEras::GameEras(GameCore::Game::Eras const&)@plt>
    0x2c85e55: jmp    2c85e0a
    0x2c85e57: call   1e7eb50 <GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()@plt>
    0x2c85e5c: mov    rcx,rdx
    0x2c85e5f: mov    rdi,rbx
    0x2c85e62: mov    rsi,r15
    0x2c85e65: mov    rdx,rax
    0x2c85e68: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85e6d: test   al,al
    0x2c85e6f: je     2c85e9e
    0x2c85e71: cmp    QWORD PTR [r14+0x8],0x0
    0x2c85e76: je     2c85f6b
    0x2c85e7c: mov    edi,0x18
    0x2c85e81: call   1f92580 <GameCore::Exports::GameHistoryManager::operator new(unsigned long)@plt>
    0x2c85e86: mov    r14,rax
    0x2c85e89: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x2c85e8e: mov    rdi,r14
    0x2c85e91: mov    rsi,rax
    0x2c85e94: call   1ef2fa0 <GameCore::Exports::GameHistoryManager::GameHistoryManager(GameCore::Game::History::Manager const&)@plt>
    0x2c85e99: jmp    2c85e0a
    0x2c85e9e: call   1e53070 <GameCore::Interfaces::IGameStats1::GetInterfaceId()@plt>
    0x2c85ea3: mov    rcx,rdx
    0x2c85ea6: mov    rdi,rbx
    0x2c85ea9: mov    rsi,r15
    0x2c85eac: mov    rdx,rax
    0x2c85eaf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85eb4: test   al,al
    0x2c85eb6: je     2c85ee5
    0x2c85eb8: cmp    QWORD PTR [r14+0x8],0x0
    0x2c85ebd: je     2c85f6b
    0x2c85ec3: mov    edi,0x18
    0x2c85ec8: call   1f80cd0 <GameCore::Exports::GameStats::operator new(unsigned long)@plt>
    0x2c85ecd: mov    r14,rax
    0x2c85ed0: call   1e15c20 <GameCore::Game::Stats::Get()@plt>
    0x2c85ed5: mov    rdi,r14
    0x2c85ed8: mov    rsi,rax
    0x2c85edb: call   1dfe4a0 <GameCore::Exports::GameStats::GameStats(GameCore::Game::Stats const&)@plt>
    0x2c85ee0: jmp    2c85e0a
    0x2c85ee5: call   1efb320 <GameCore::Interfaces::IGameTechs1::GetInterfaceId()@plt>
    0x2c85eea: mov    rcx,rdx
    0x2c85eed: mov    rdi,rbx
    0x2c85ef0: mov    rsi,r15
    0x2c85ef3: mov    rdx,rax
    0x2c85ef6: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85efb: test   al,al
    0x2c85efd: je     2c85f28
    0x2c85eff: cmp    QWORD PTR [r14+0x8],0x0
    0x2c85f04: je     2c85f6b
    0x2c85f06: mov    edi,0x20
    0x2c85f0b: call   1f59b50 <GameCore::Exports::GameTechs::operator new(unsigned long)@plt>
    0x2c85f10: mov    r14,rax
    0x2c85f13: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x2c85f18: mov    rdi,r14
    0x2c85f1b: mov    rsi,rax
    0x2c85f1e: call   1f53240 <GameCore::Exports::GameTechs::GameTechs(GameCore::Game::Techs const&)@plt>
    0x2c85f23: jmp    2c85e0a
    0x2c85f28: call   1f0f830 <GameCore::Interfaces::IGameCulture1::GetInterfaceId()@plt>
    0x2c85f2d: mov    rcx,rdx
    0x2c85f30: mov    rdi,rbx
    0x2c85f33: mov    rsi,r15
    0x2c85f36: mov    rdx,rax
    0x2c85f39: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c85f3e: test   al,al
    0x2c85f40: je     2c85f6b
    0x2c85f42: cmp    QWORD PTR [r14+0x8],0x0
    0x2c85f47: je     2c85f6b
    0x2c85f49: mov    edi,0x20
    0x2c85f4e: call   1efe8a0 <GameCore::Exports::GameCulture::operator new(unsigned long)@plt>
    0x2c85f53: mov    r14,rax
    0x2c85f56: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c85f5b: mov    rdi,r14
    0x2c85f5e: mov    rsi,rax
    0x2c85f61: call   1efa350 <GameCore::Exports::GameCulture::GameCulture(GameCore::Game::Culture const&)@plt>
    0x2c85f66: jmp    2c85e0a
    0x2c85f6b: xor    r14d,r14d
    0x2c85f6e: jmp    2c85e0a
    0x2c85f73: mov    rbx,rax
    0x2c85f76: mov    rdi,r14
    0x2c85f79: call   1f30880 <GameCore::Exports::GameCulture::operator delete(void*)@plt>
    0x2c85f7e: mov    rdi,rbx
    0x2c85f81: call   1f76d40 <_Unwind_Resume@plt>
    0x2c85f86: mov    rbx,rax
    0x2c85f89: mov    rdi,r14
    0x2c85f8c: call   1ec46d0 <GameCore::Exports::GameTechs::operator delete(void*)@plt>
    0x2c85f91: mov    rdi,rbx
    0x2c85f94: call   1f76d40 <_Unwind_Resume@plt>
    0x2c85f99: mov    rbx,rax
    0x2c85f9c: mov    rdi,r14
    0x2c85f9f: call   1f273c0 <GameCore::Exports::GameStats::operator delete(void*)@plt>
    0x2c85fa4: mov    rdi,rbx
    0x2c85fa7: call   1f76d40 <_Unwind_Resume@plt>
    0x2c85fac: mov    rbx,rax
    0x2c85faf: mov    rdi,r14
    0x2c85fb2: call   1e4c250 <GameCore::Exports::GameHistoryManager::operator delete(void*)@plt>
    0x2c85fb7: mov    rdi,rbx
    0x2c85fba: call   1f76d40 <_Unwind_Resume@plt>
    0x2c85fbf: mov    rbx,rax
    0x2c85fc2: mov    rdi,r14
    0x2c85fc5: call   1f6e5d0 <GameCore::Exports::GameEras::operator delete(void*)@plt>
    0x2c85fca: mov    rdi,rbx
    0x2c85fcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c85dc0";
}
// XP2 pending 0x2c85fe0
void GameCore::Exports::Game::Initialize() {
    /* XP2 assembly
    0x2c85fe0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85fe4: jmp    1f1d070 <GameCore::Game::Instance::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x2c85fe0";
}
// XP2 pending 0x2c85ff0
void GameCore::Exports::Game::Uninitialize() {
    /* XP2 assembly
    0x2c85ff0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c85ff4: jmp    1f87810 <GameCore::Game::Instance::Uninitialize()@plt>
    */
    throw "TODO: reconstruct 0x2c85ff0";
}
// XP2 pending 0x2c86000
GameCore::Interfaces::ICvUnknown * GameCore::Exports::Game::EditComponent(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c86000: xor    eax,eax
    0x2c86002: ret
    */
    throw "TODO: reconstruct 0x2c86000";
}
// XP2 pending 0x2c86010
const GameCore::Interfaces::ICvUnknown * GameCore::Exports::Game::GetComponent(Types::GUID guidInterface) const {
    /* XP2 assembly
    0x2c86010: push   r15
    0x2c86012: push   r14
    0x2c86014: push   rbx
    0x2c86015: mov    r14,rdx
    0x2c86018: mov    r15,rsi
    0x2c8601b: mov    rbx,rdi
    0x2c8601e: cmp    QWORD PTR [rbx+0x8],0x0
    0x2c86023: je     2c86061
    0x2c86025: call   1e03680 <GameCore::Interfaces::IGameClimateManager1::GetInterfaceId()@plt>
    0x2c8602a: mov    rcx,rdx
    0x2c8602d: mov    rdi,r15
    0x2c86030: mov    rsi,r14
    0x2c86033: mov    rdx,rax
    0x2c86036: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8603b: test   al,al
    0x2c8603d: je     2c860ac
    0x2c8603f: mov    edi,0x20
    0x2c86044: call   1ec4e30 <GameCore::Exports::GameClimateManager::operator new(unsigned long)@plt>
    0x2c86049: mov    r14,rax
    0x2c8604c: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2c86051: mov    rdi,r14
    0x2c86054: mov    rsi,rax
    0x2c86057: call   1e2b660 <GameCore::Exports::GameClimateManager::GameClimateManager(GameCore::Game::Climate::Manager const*)@plt>
    0x2c8605c: jmp    2c86256
    0x2c86061: cmp    QWORD PTR [rbx+0x10],0x0
    0x2c86066: je     2c86253
    0x2c8606c: call   1e03680 <GameCore::Interfaces::IGameClimateManager1::GetInterfaceId()@plt>
    0x2c86071: mov    rcx,rdx
    0x2c86074: mov    rdi,r15
    0x2c86077: mov    rsi,r14
    0x2c8607a: mov    rdx,rax
    0x2c8607d: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c86082: test   al,al
    0x2c86084: je     2c86124
    0x2c8608a: mov    edi,0x20
    0x2c8608f: call   1ec4e30 <GameCore::Exports::GameClimateManager::operator new(unsigned long)@plt>
    0x2c86094: mov    r14,rax
    0x2c86097: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x2c8609c: mov    rdi,r14
    0x2c8609f: mov    rsi,rax
    0x2c860a2: call   1e31150 <GameCore::Exports::GameClimateManager::GameClimateManager(GameCore::Cache::Game::Climate::Manager const*)@plt>
    0x2c860a7: jmp    2c86256
    0x2c860ac: call   1f10c20 <GameCore::Interfaces::IGameEras1::GetInterfaceId()@plt>
    0x2c860b1: mov    rcx,rdx
    0x2c860b4: mov    rdi,r15
    0x2c860b7: mov    rsi,r14
    0x2c860ba: mov    rdx,rax
    0x2c860bd: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c860c2: test   al,al
    0x2c860c4: je     2c860e8
    0x2c860c6: mov    edi,0x18
    0x2c860cb: call   1ea3780 <GameCore::Exports::GameEras::operator new(unsigned long)@plt>
    0x2c860d0: mov    r14,rax
    0x2c860d3: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x2c860d8: mov    rdi,r14
    0x2c860db: mov    rsi,rax
    0x2c860de: call   1ef8eb0 <GameCore::Exports::GameEras::GameEras(GameCore::Game::Eras const&)@plt>
    0x2c860e3: jmp    2c86256
    0x2c860e8: call   1e7eb50 <GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()@plt>
    0x2c860ed: mov    rcx,rdx
    0x2c860f0: mov    rdi,r15
    0x2c860f3: mov    rsi,r14
    0x2c860f6: mov    rdx,rax
    0x2c860f9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c860fe: test   al,al
    0x2c86100: je     2c86164
    0x2c86102: mov    edi,0x18
    0x2c86107: call   1f92580 <GameCore::Exports::GameHistoryManager::operator new(unsigned long)@plt>
    0x2c8610c: mov    r14,rax
    0x2c8610f: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x2c86114: mov    rdi,r14
    0x2c86117: mov    rsi,rax
    0x2c8611a: call   1ef2fa0 <GameCore::Exports::GameHistoryManager::GameHistoryManager(GameCore::Game::History::Manager const&)@plt>
    0x2c8611f: jmp    2c86256
    0x2c86124: call   1efb320 <GameCore::Interfaces::IGameTechs1::GetInterfaceId()@plt>
    0x2c86129: mov    rcx,rdx
    0x2c8612c: mov    rdi,r15
    0x2c8612f: mov    rsi,r14
    0x2c86132: mov    rdx,rax
    0x2c86135: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8613a: test   al,al
    0x2c8613c: je     2c861a0
    0x2c8613e: mov    edi,0x20
    0x2c86143: call   1f59b50 <GameCore::Exports::GameTechs::operator new(unsigned long)@plt>
    0x2c86148: mov    r14,rax
    0x2c8614b: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8614f: call   1fb1d50 <GameCore::Cache::Game::Instance::GetTechs() const@plt>
    0x2c86154: mov    rdi,r14
    0x2c86157: mov    rsi,rax
    0x2c8615a: call   1ea1b20 <GameCore::Exports::GameTechs::GameTechs(GameCore::Cache::Game::Techs const&)@plt>
    0x2c8615f: jmp    2c86256
    0x2c86164: call   1e53070 <GameCore::Interfaces::IGameStats1::GetInterfaceId()@plt>
    0x2c86169: mov    rcx,rdx
    0x2c8616c: mov    rdi,r15
    0x2c8616f: mov    rsi,r14
    0x2c86172: mov    rdx,rax
    0x2c86175: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8617a: test   al,al
    0x2c8617c: je     2c861e1
    0x2c8617e: mov    edi,0x18
    0x2c86183: call   1f80cd0 <GameCore::Exports::GameStats::operator new(unsigned long)@plt>
    0x2c86188: mov    r14,rax
    0x2c8618b: call   1e15c20 <GameCore::Game::Stats::Get()@plt>
    0x2c86190: mov    rdi,r14
    0x2c86193: mov    rsi,rax
    0x2c86196: call   1dfe4a0 <GameCore::Exports::GameStats::GameStats(GameCore::Game::Stats const&)@plt>
    0x2c8619b: jmp    2c86256
    0x2c861a0: call   1f0f830 <GameCore::Interfaces::IGameCulture1::GetInterfaceId()@plt>
    0x2c861a5: mov    rcx,rdx
    0x2c861a8: mov    rdi,r15
    0x2c861ab: mov    rsi,r14
    0x2c861ae: mov    rdx,rax
    0x2c861b1: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c861b6: test   al,al
    0x2c861b8: je     2c86253
    0x2c861be: mov    edi,0x20
    0x2c861c3: call   1efe8a0 <GameCore::Exports::GameCulture::operator new(unsigned long)@plt>
    0x2c861c8: mov    r14,rax
    0x2c861cb: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c861cf: call   1f781c0 <GameCore::Cache::Game::Instance::GetCulture() const@plt>
    0x2c861d4: mov    rdi,r14
    0x2c861d7: mov    rsi,rax
    0x2c861da: call   1fb1870 <GameCore::Exports::GameCulture::GameCulture(GameCore::Cache::Game::Culture const&)@plt>
    0x2c861df: jmp    2c86256
    0x2c861e1: call   1efb320 <GameCore::Interfaces::IGameTechs1::GetInterfaceId()@plt>
    0x2c861e6: mov    rcx,rdx
    0x2c861e9: mov    rdi,r15
    0x2c861ec: mov    rsi,r14
    0x2c861ef: mov    rdx,rax
    0x2c861f2: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c861f7: test   al,al
    0x2c861f9: je     2c8621a
    0x2c861fb: mov    edi,0x20
    0x2c86200: call   1f59b50 <GameCore::Exports::GameTechs::operator new(unsigned long)@plt>
    0x2c86205: mov    r14,rax
    0x2c86208: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x2c8620d: mov    rdi,r14
    0x2c86210: mov    rsi,rax
    0x2c86213: call   1f53240 <GameCore::Exports::GameTechs::GameTechs(GameCore::Game::Techs const&)@plt>
    0x2c86218: jmp    2c86256
    0x2c8621a: call   1f0f830 <GameCore::Interfaces::IGameCulture1::GetInterfaceId()@plt>
    0x2c8621f: mov    rcx,rdx
    0x2c86222: mov    rdi,r15
    0x2c86225: mov    rsi,r14
    0x2c86228: mov    rdx,rax
    0x2c8622b: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c86230: test   al,al
    0x2c86232: je     2c86253
    0x2c86234: mov    edi,0x20
    0x2c86239: call   1efe8a0 <GameCore::Exports::GameCulture::operator new(unsigned long)@plt>
    0x2c8623e: mov    r14,rax
    0x2c86241: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c86246: mov    rdi,r14
    0x2c86249: mov    rsi,rax
    0x2c8624c: call   1efa350 <GameCore::Exports::GameCulture::GameCulture(GameCore::Game::Culture const&)@plt>
    0x2c86251: jmp    2c86256
    0x2c86253: xor    r14d,r14d
    0x2c86256: mov    rax,r14
    0x2c86259: pop    rbx
    0x2c8625a: pop    r14
    0x2c8625c: pop    r15
    0x2c8625e: ret
    0x2c8625f: jmp    2c86261
    0x2c86261: mov    rbx,rax
    0x2c86264: mov    rdi,r14
    0x2c86267: call   1f30880 <GameCore::Exports::GameCulture::operator delete(void*)@plt>
    0x2c8626c: mov    rdi,rbx
    0x2c8626f: call   1f76d40 <_Unwind_Resume@plt>
    0x2c86274: jmp    2c86276
    0x2c86276: mov    rbx,rax
    0x2c86279: mov    rdi,r14
    0x2c8627c: call   1ec46d0 <GameCore::Exports::GameTechs::operator delete(void*)@plt>
    0x2c86281: mov    rdi,rbx
    0x2c86284: call   1f76d40 <_Unwind_Resume@plt>
    0x2c86289: mov    rbx,rax
    0x2c8628c: mov    rdi,r14
    0x2c8628f: call   1f273c0 <GameCore::Exports::GameStats::operator delete(void*)@plt>
    0x2c86294: mov    rdi,rbx
    0x2c86297: call   1f76d40 <_Unwind_Resume@plt>
    0x2c8629c: mov    rbx,rax
    0x2c8629f: mov    rdi,r14
    0x2c862a2: call   1e4c250 <GameCore::Exports::GameHistoryManager::operator delete(void*)@plt>
    0x2c862a7: mov    rdi,rbx
    0x2c862aa: call   1f76d40 <_Unwind_Resume@plt>
    0x2c862af: jmp    2c862c4
    0x2c862b1: mov    rbx,rax
    0x2c862b4: mov    rdi,r14
    0x2c862b7: call   1f6e5d0 <GameCore::Exports::GameEras::operator delete(void*)@plt>
    0x2c862bc: mov    rdi,rbx
    0x2c862bf: call   1f76d40 <_Unwind_Resume@plt>
    0x2c862c4: mov    rbx,rax
    0x2c862c7: mov    rdi,r14
    0x2c862ca: call   1fb39a0 <GameCore::Exports::GameClimateManager::operator delete(void*)@plt>
    0x2c862cf: mov    rdi,rbx
    0x2c862d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86010";
}
// XP2 pending 0x2c862e0
void GameCore::Exports::Game::Update() {
    /* XP2 assembly
    0x2c862e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c862e4: jmp    1f906b0 <GameCore::Game::Instance::Update()@plt>
    */
    throw "TODO: reconstruct 0x2c862e0";
}
// XP2 pending 0x2c862f0
void GameCore::Exports::Game::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2c862f0: push   rbp
    0x2c862f1: push   rbx
    0x2c862f2: push   rax
    0x2c862f3: mov    ebp,esi
    0x2c862f5: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c862f9: test   rbx,rbx
    0x2c862fc: je     2c86318
    0x2c862fe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c86303: movzx  edx,bpl
    0x2c86307: mov    rdi,rbx
    0x2c8630a: mov    rsi,rax
    0x2c8630d: add    rsp,0x8
    0x2c86311: pop    rbx
    0x2c86312: pop    rbp
    0x2c86313: jmp    1f68260 <GameCore::Cache::Game::Instance::Initialize(GameCore::Game::Instance const*, bool)@plt>
    0x2c86318: add    rsp,0x8
    0x2c8631c: pop    rbx
    0x2c8631d: pop    rbp
    0x2c8631e: ret
    */
    throw "TODO: reconstruct 0x2c862f0";
}
// XP2 pending 0x2c86320
void GameCore::Exports::Game::UninitializeCache() {
    /* XP2 assembly
    0x2c86320: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86324: test   rdi,rdi
    0x2c86327: je     2c8632e
    0x2c86329: jmp    1e10330 <GameCore::Cache::Game::Instance::Uninitialize()@plt>
    0x2c8632e: ret
    */
    throw "TODO: reconstruct 0x2c86320";
}
// XP2 pending 0x2c86330
void GameCore::Exports::Game::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2c86330: push   rbp
    0x2c86331: push   r14
    0x2c86333: push   rbx
    0x2c86334: mov    r14d,edx
    0x2c86337: mov    ebp,esi
    0x2c86339: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c8633d: test   rbx,rbx
    0x2c86340: je     2c8635e
    0x2c86342: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c86347: movzx  edx,bpl
    0x2c8634b: movzx  ecx,r14b
    0x2c8634f: mov    rdi,rbx
    0x2c86352: mov    rsi,rax
    0x2c86355: pop    rbx
    0x2c86356: pop    r14
    0x2c86358: pop    rbp
    0x2c86359: jmp    1f99730 <GameCore::Cache::Game::Instance::Update(GameCore::Game::Instance const*, bool, bool)@plt>
    0x2c8635e: pop    rbx
    0x2c8635f: pop    r14
    0x2c86361: pop    rbp
    0x2c86362: ret
    */
    throw "TODO: reconstruct 0x2c86330";
}
// XP2 pending 0x2c86a60
bool GameCore::Exports::Game::NeedsUpdate() const {
    /* XP2 assembly
    0x2c86a60: jmp    1f94480 <GameCore::Game::Processor::NeedsUpdate()@plt>
    */
    throw "TODO: reconstruct 0x2c86a60";
}
// XP2 pending 0x2c863c0
const GameCore::Interfaces::ITradeManager1 * GameCore::Exports::Game::GetTradeManager() const {
    /* XP2 assembly
    0x2c863c0: push   r14
    0x2c863c2: push   rbx
    0x2c863c3: push   rax
    0x2c863c4: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2c863c9: mov    r14,rax
    0x2c863cc: mov    edi,0x18
    0x2c863d1: call   1f1d6e0 <GameCore::Exports::TradeManager::operator new(unsigned long)@plt>
    0x2c863d6: mov    rbx,rax
    0x2c863d9: mov    rdi,rbx
    0x2c863dc: mov    rsi,r14
    0x2c863df: call   1f835e0 <GameCore::Exports::TradeManager::TradeManager(GameCore::Trade::Manager*)@plt>
    0x2c863e4: mov    rax,rbx
    0x2c863e7: add    rsp,0x8
    0x2c863eb: pop    rbx
    0x2c863ec: pop    r14
    0x2c863ee: ret
    0x2c863ef: mov    r14,rax
    0x2c863f2: mov    rdi,rbx
    0x2c863f5: call   1e4a710 <GameCore::Exports::TradeManager::operator delete(void*)@plt>
    0x2c863fa: mov    rdi,r14
    0x2c863fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c863c0";
}
// XP2 pending 0x2c86410
const GameCore::Interfaces::IGameGreatPeople1 * GameCore::Exports::Game::GetGreatPeople() const {
    /* XP2 assembly
    0x2c86410: push   r14
    0x2c86412: push   rbx
    0x2c86413: push   rax
    0x2c86414: call   1fb77b0 <GameCore::Game::GreatPeople::Edit()@plt>
    0x2c86419: mov    r14,rax
    0x2c8641c: mov    edi,0x18
    0x2c86421: call   1f3f4b0 <GameCore::Exports::GameGreatPeople::operator new(unsigned long)@plt>
    0x2c86426: mov    rbx,rax
    0x2c86429: mov    rdi,rbx
    0x2c8642c: mov    rsi,r14
    0x2c8642f: call   1f45c60 <GameCore::Exports::GameGreatPeople::GameGreatPeople(GameCore::Game::GreatPeople*)@plt>
    0x2c86434: mov    rax,rbx
    0x2c86437: add    rsp,0x8
    0x2c8643b: pop    rbx
    0x2c8643c: pop    r14
    0x2c8643e: ret
    0x2c8643f: mov    r14,rax
    0x2c86442: mov    rdi,rbx
    0x2c86445: call   1ead5e0 <GameCore::Exports::GameGreatPeople::operator delete(void*)@plt>
    0x2c8644a: mov    rdi,r14
    0x2c8644d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86410";
}
// XP2 pending 0x2c86460
const GameCore::Interfaces::IGameNationalParks1 * GameCore::Exports::Game::GetNationalParks() const {
    /* XP2 assembly
    0x2c86460: push   r14
    0x2c86462: push   rbx
    0x2c86463: push   rax
    0x2c86464: call   1ebc660 <GameCore::Game::NationalParks::Edit()@plt>
    0x2c86469: mov    r14,rax
    0x2c8646c: mov    edi,0x20
    0x2c86471: call   1f3c130 <GameCore::Exports::GameNationalParks::operator new(unsigned long)@plt>
    0x2c86476: mov    rbx,rax
    0x2c86479: mov    rdi,rbx
    0x2c8647c: mov    rsi,r14
    0x2c8647f: call   1e4a650 <GameCore::Exports::GameNationalParks::GameNationalParks(GameCore::Game::NationalParks*)@plt>
    0x2c86484: mov    rax,rbx
    0x2c86487: add    rsp,0x8
    0x2c8648b: pop    rbx
    0x2c8648c: pop    r14
    0x2c8648e: ret
    0x2c8648f: mov    r14,rax
    0x2c86492: mov    rdi,rbx
    0x2c86495: call   1e56560 <GameCore::Exports::GameNationalParks::operator delete(void*)@plt>
    0x2c8649a: mov    rdi,r14
    0x2c8649d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86460";
}
// XP2 pending 0x2c864b0
const GameCore::Interfaces::IQuestsManager1 * GameCore::Exports::Game::GetQuestsManager() const {
    /* XP2 assembly
    0x2c864b0: push   r14
    0x2c864b2: push   rbx
    0x2c864b3: push   rax
    0x2c864b4: call   1edb1f0 <GameCore::Quests::Manager::Edit()@plt>
    0x2c864b9: mov    r14,rax
    0x2c864bc: mov    edi,0x18
    0x2c864c1: call   1f3a350 <GameCore::Exports::QuestsManager::operator new(unsigned long)@plt>
    0x2c864c6: mov    rbx,rax
    0x2c864c9: mov    rdi,rbx
    0x2c864cc: mov    rsi,r14
    0x2c864cf: call   1e27890 <GameCore::Exports::QuestsManager::QuestsManager(GameCore::Quests::Manager*)@plt>
    0x2c864d4: mov    rax,rbx
    0x2c864d7: add    rsp,0x8
    0x2c864db: pop    rbx
    0x2c864dc: pop    r14
    0x2c864de: ret
    0x2c864df: mov    r14,rax
    0x2c864e2: mov    rdi,rbx
    0x2c864e5: call   1f433a0 <GameCore::Exports::QuestsManager::operator delete(void*)@plt>
    0x2c864ea: mov    rdi,r14
    0x2c864ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c864b0";
}
// XP2 pending 0x2c86500
const GameCore::Interfaces::IGameReligion1 * GameCore::Exports::Game::GetReligion() const {
    /* XP2 assembly
    0x2c86500: push   r14
    0x2c86502: push   rbx
    0x2c86503: push   rax
    0x2c86504: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x2c86509: mov    r14,rax
    0x2c8650c: mov    edi,0x18
    0x2c86511: call   1f34c10 <GameCore::Exports::GameReligion::operator new(unsigned long)@plt>
    0x2c86516: mov    rbx,rax
    0x2c86519: mov    rdi,rbx
    0x2c8651c: mov    rsi,r14
    0x2c8651f: call   1f61d80 <GameCore::Exports::GameReligion::GameReligion(GameCore::Game::Religion*)@plt>
    0x2c86524: mov    rax,rbx
    0x2c86527: add    rsp,0x8
    0x2c8652b: pop    rbx
    0x2c8652c: pop    r14
    0x2c8652e: ret
    0x2c8652f: mov    r14,rax
    0x2c86532: mov    rdi,rbx
    0x2c86535: call   1f176b0 <GameCore::Exports::GameReligion::operator delete(void*)@plt>
    0x2c8653a: mov    rdi,r14
    0x2c8653d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86500";
}
// XP2 pending 0x2c86550
GameCore::Interfaces::IMap1 * GameCore::Exports::Game::GetMap() {
    /* XP2 assembly
    0x2c86550: push   r14
    0x2c86552: push   rbx
    0x2c86553: push   rax
    0x2c86554: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86558: test   rdi,rdi
    0x2c8655b: je     2c8657f
    0x2c8655d: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2c86562: mov    r14,rax
    0x2c86565: mov    edi,0x20
    0x2c8656a: call   1e0b630 <GameCore::Exports::Map::operator new(unsigned long)@plt>
    0x2c8656f: mov    rbx,rax
    0x2c86572: mov    rdi,rbx
    0x2c86575: mov    rsi,r14
    0x2c86578: call   1e5f110 <GameCore::Exports::Map::Map(GameCore::Map::Instance*)@plt>
    0x2c8657d: jmp    2c86581
    0x2c8657f: xor    ebx,ebx
    0x2c86581: mov    rax,rbx
    0x2c86584: add    rsp,0x8
    0x2c86588: pop    rbx
    0x2c86589: pop    r14
    0x2c8658b: ret
    0x2c8658c: mov    r14,rax
    0x2c8658f: mov    rdi,rbx
    0x2c86592: call   1fb7f20 <GameCore::Exports::Map::operator delete(void*)@plt>
    0x2c86597: mov    rdi,r14
    0x2c8659a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86550";
}
// XP2 pending 0x2c865a0
const GameCore::Interfaces::IMap1 * GameCore::Exports::Game::GetMap() const {
    /* XP2 assembly
    0x2c865a0: push   r15
    0x2c865a2: push   r14
    0x2c865a4: push   rbx
    0x2c865a5: mov    rbx,rdi
    0x2c865a8: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c865ac: test   rdi,rdi
    0x2c865af: je     2c865d3
    0x2c865b1: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2c865b6: mov    rbx,rax
    0x2c865b9: mov    edi,0x20
    0x2c865be: call   1e0b630 <GameCore::Exports::Map::operator new(unsigned long)@plt>
    0x2c865c3: mov    r15,rax
    0x2c865c6: mov    rdi,r15
    0x2c865c9: mov    rsi,rbx
    0x2c865cc: call   1e5f110 <GameCore::Exports::Map::Map(GameCore::Map::Instance*)@plt>
    0x2c865d1: jmp    2c865f4
    0x2c865d3: mov    edi,0x20
    0x2c865d8: call   1e0b630 <GameCore::Exports::Map::operator new(unsigned long)@plt>
    0x2c865dd: mov    r15,rax
    0x2c865e0: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c865e4: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x2c865e9: mov    rdi,r15
    0x2c865ec: mov    rsi,rax
    0x2c865ef: call   1ea99b0 <GameCore::Exports::Map::Map(GameCore::Cache::Map::Instance const*)@plt>
    0x2c865f4: mov    rax,r15
    0x2c865f7: pop    rbx
    0x2c865f8: pop    r14
    0x2c865fa: pop    r15
    0x2c865fc: ret
    0x2c865fd: jmp    2c865ff
    0x2c865ff: mov    r14,rax
    0x2c86602: mov    rdi,r15
    0x2c86605: call   1fb7f20 <GameCore::Exports::Map::operator delete(void*)@plt>
    0x2c8660a: mov    rdi,r14
    0x2c8660d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c865a0";
}
// XP2 pending 0x2c86620
GameCore::Interfaces::IPlayer1 * GameCore::Exports::Game::GetPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2c86620: push   rbp
    0x2c86621: push   r14
    0x2c86623: push   rbx
    0x2c86624: mov    ebp,esi
    0x2c86626: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8662a: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2c8662f: mov    rbx,rax
    0x2c86632: mov    rdi,rbx
    0x2c86635: mov    esi,ebp
    0x2c86637: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c8663c: test   al,al
    0x2c8663e: je     2c86664
    0x2c86640: mov    edi,0x20
    0x2c86645: call   1faacf0 <GameCore::Exports::Player::operator new(unsigned long)@plt>
    0x2c8664a: mov    r14,rax
    0x2c8664d: mov    rdi,rbx
    0x2c86650: mov    esi,ebp
    0x2c86652: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c86657: mov    rdi,r14
    0x2c8665a: mov    rsi,rax
    0x2c8665d: call   1e097e0 <GameCore::Exports::Player::Player(GameCore::Player::Instance*)@plt>
    0x2c86662: jmp    2c86667
    0x2c86664: xor    r14d,r14d
    0x2c86667: mov    rax,r14
    0x2c8666a: pop    rbx
    0x2c8666b: pop    r14
    0x2c8666d: pop    rbp
    0x2c8666e: ret
    0x2c8666f: mov    rbx,rax
    0x2c86672: mov    rdi,r14
    0x2c86675: call   1f0efa0 <GameCore::Exports::Player::operator delete(void*)@plt>
    0x2c8667a: mov    rdi,rbx
    0x2c8667d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86620";
}
// XP2 pending 0x2c86690
const GameCore::Interfaces::IPlayer1 * GameCore::Exports::Game::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86690: push   rbp
    0x2c86691: push   r14
    0x2c86693: push   rbx
    0x2c86694: mov    ebp,esi
    0x2c86696: mov    rax,rdi
    0x2c86699: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8669d: test   rdi,rdi
    0x2c866a0: je     2c866dc
    0x2c866a2: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2c866a7: mov    rbx,rax
    0x2c866aa: mov    rdi,rbx
    0x2c866ad: mov    esi,ebp
    0x2c866af: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c866b4: test   al,al
    0x2c866b6: je     2c8671a
    0x2c866b8: mov    edi,0x20
    0x2c866bd: call   1faacf0 <GameCore::Exports::Player::operator new(unsigned long)@plt>
    0x2c866c2: mov    r14,rax
    0x2c866c5: mov    rdi,rbx
    0x2c866c8: mov    esi,ebp
    0x2c866ca: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c866cf: mov    rdi,r14
    0x2c866d2: mov    rsi,rax
    0x2c866d5: call   1e097e0 <GameCore::Exports::Player::Player(GameCore::Player::Instance*)@plt>
    0x2c866da: jmp    2c8671d
    0x2c866dc: mov    rdi,QWORD PTR [rax+0x10]
    0x2c866e0: call   1ea8ef0 <GameCore::Cache::Game::Instance::GetPlayerManager() const@plt>
    0x2c866e5: mov    rbx,rax
    0x2c866e8: mov    rdi,rbx
    0x2c866eb: mov    esi,ebp
    0x2c866ed: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c866f2: test   al,al
    0x2c866f4: je     2c8671a
    0x2c866f6: mov    edi,0x20
    0x2c866fb: call   1faacf0 <GameCore::Exports::Player::operator new(unsigned long)@plt>
    0x2c86700: mov    r14,rax
    0x2c86703: mov    rdi,rbx
    0x2c86706: mov    esi,ebp
    0x2c86708: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x2c8670d: mov    rdi,r14
    0x2c86710: mov    rsi,rax
    0x2c86713: call   1e26df0 <GameCore::Exports::Player::Player(GameCore::Cache::Player::Instance const*)@plt>
    0x2c86718: jmp    2c8671d
    0x2c8671a: xor    r14d,r14d
    0x2c8671d: mov    rax,r14
    0x2c86720: pop    rbx
    0x2c86721: pop    r14
    0x2c86723: pop    rbp
    0x2c86724: ret
    0x2c86725: jmp    2c86727
    0x2c86727: mov    rbx,rax
    0x2c8672a: mov    rdi,r14
    0x2c8672d: call   1f0efa0 <GameCore::Exports::Player::operator delete(void*)@plt>
    0x2c86732: mov    rdi,rbx
    0x2c86735: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86690";
}
// XP2 pending 0x2c86740
GameCore::Interfaces::IGameSummary1 * GameCore::Exports::Game::GetGameSummary() {
    /* XP2 assembly
    0x2c86740: push   r14
    0x2c86742: push   rbx
    0x2c86743: push   rax
    0x2c86744: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86748: test   rdi,rdi
    0x2c8674b: je     2c8676f
    0x2c8674d: call   1f80c20 <GameCore::Game::Instance::GetGameSummary()@plt>
    0x2c86752: mov    r14,rax
    0x2c86755: mov    edi,0x18
    0x2c8675a: call   1ea33f0 <GameCore::Exports::GameSummary::operator new(unsigned long)@plt>
    0x2c8675f: mov    rbx,rax
    0x2c86762: mov    rdi,rbx
    0x2c86765: mov    rsi,r14
    0x2c86768: call   1f4fab0 <GameCore::Exports::GameSummary::GameSummary(GameCore::GameSummary::Instance*)@plt>
    0x2c8676d: jmp    2c86771
    0x2c8676f: xor    ebx,ebx
    0x2c86771: mov    rax,rbx
    0x2c86774: add    rsp,0x8
    0x2c86778: pop    rbx
    0x2c86779: pop    r14
    0x2c8677b: ret
    0x2c8677c: mov    r14,rax
    0x2c8677f: mov    rdi,rbx
    0x2c86782: call   1e4bd90 <GameCore::Exports::GameSummary::operator delete(void*)@plt>
    0x2c86787: mov    rdi,r14
    0x2c8678a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86740";
}
// XP2 pending 0x2c86790
const GameCore::Interfaces::IGameSummary1 * GameCore::Exports::Game::GetGameSummary() const {
    /* XP2 assembly
    0x2c86790: push   r14
    0x2c86792: push   rbx
    0x2c86793: push   rax
    0x2c86794: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86798: test   rdi,rdi
    0x2c8679b: je     2c867bf
    0x2c8679d: call   1f80c20 <GameCore::Game::Instance::GetGameSummary()@plt>
    0x2c867a2: mov    r14,rax
    0x2c867a5: mov    edi,0x18
    0x2c867aa: call   1ea33f0 <GameCore::Exports::GameSummary::operator new(unsigned long)@plt>
    0x2c867af: mov    rbx,rax
    0x2c867b2: mov    rdi,rbx
    0x2c867b5: mov    rsi,r14
    0x2c867b8: call   1f4fab0 <GameCore::Exports::GameSummary::GameSummary(GameCore::GameSummary::Instance*)@plt>
    0x2c867bd: jmp    2c867c1
    0x2c867bf: xor    ebx,ebx
    0x2c867c1: mov    rax,rbx
    0x2c867c4: add    rsp,0x8
    0x2c867c8: pop    rbx
    0x2c867c9: pop    r14
    0x2c867cb: ret
    0x2c867cc: mov    r14,rax
    0x2c867cf: mov    rdi,rbx
    0x2c867d2: call   1e4bd90 <GameCore::Exports::GameSummary::operator delete(void*)@plt>
    0x2c867d7: mov    rdi,r14
    0x2c867da: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86790";
}
// XP2 pending 0x2c867e0
bool GameCore::Exports::Game::IsAiProcessing() const {
    /* XP2 assembly
    0x2c867e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c867e4: test   rdi,rdi
    0x2c867e7: je     2c867ee
    0x2c867e9: jmp    1e4e460 <GameCore::Game::Instance::IsAiProcessing() const@plt>
    0x2c867ee: xor    eax,eax
    0x2c867f0: ret
    */
    throw "TODO: reconstruct 0x2c867e0";
}
// XP2 pending 0x2c86800
bool GameCore::Exports::Game::IsTurnProcessing() const {
    /* XP2 assembly
    0x2c86800: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86804: test   rdi,rdi
    0x2c86807: je     2c8680e
    0x2c86809: jmp    1e4cfd0 <GameCore::Game::Instance::IsTurnProcessing() const@plt>
    0x2c8680e: xor    eax,eax
    0x2c86810: ret
    */
    throw "TODO: reconstruct 0x2c86800";
}
// XP2 pending 0x2c86820
bool GameCore::Exports::Game::IsHumanFirstActivated() const {
    /* XP2 assembly
    0x2c86820: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86824: test   rdi,rdi
    0x2c86827: je     2c8682e
    0x2c86829: jmp    1e0e450 <GameCore::Game::Instance::IsHumanFirstActivated() const@plt>
    0x2c8682e: xor    eax,eax
    0x2c86830: ret
    */
    throw "TODO: reconstruct 0x2c86820";
}
// XP2 pending 0x2c86840
GameCore::PlayerTypes GameCore::Exports::Game::GetPlayerProcessingAutomation() const {
    /* XP2 assembly
    0x2c86840: jmp    1f6dae0 <GameCore::Player::Processor::GetPlayerProcessingAutomation()@plt>
    */
    throw "TODO: reconstruct 0x2c86840";
}
// XP2 pending 0x2c86850
int GameCore::Exports::Game::GetCurrentPhase() const {
    /* XP2 assembly
    0x2c86850: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86854: test   rdi,rdi
    0x2c86857: je     2c8685e
    0x2c86859: jmp    1fb90c0 <GameCore::Game::Instance::GetCurrentTurnPhase() const@plt>
    0x2c8685e: xor    eax,eax
    0x2c86860: ret
    */
    throw "TODO: reconstruct 0x2c86850";
}
// XP2 pending 0x2c86870
bool GameCore::Exports::Game::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86870: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86874: test   rdi,rdi
    0x2c86877: je     2c8687e
    0x2c86879: jmp    1fb9050 <GameCore::Game::Instance::IsAllowStrategicCommands(GameCore::PlayerTypes)@plt>
    0x2c8687e: xor    eax,eax
    0x2c86880: ret
    */
    throw "TODO: reconstruct 0x2c86870";
}
// XP2 pending 0x2c86890
bool GameCore::Exports::Game::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86890: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86894: test   rdi,rdi
    0x2c86897: je     2c8689e
    0x2c86899: jmp    1fb9528 <GameCore::Game::Instance::IsAllowTacticalCommands(GameCore::PlayerTypes)@plt>
    0x2c8689e: xor    eax,eax
    0x2c868a0: ret
    */
    throw "TODO: reconstruct 0x2c86890";
}
// XP2 pending 0x2c868b0
int GameCore::Exports::Game::GetCurrentTurn() const {
    /* XP2 assembly
    0x2c868b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c868b4: test   rax,rax
    0x2c868b7: je     2c868c1
    0x2c868b9: mov    rdi,rax
    0x2c868bc: jmp    1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c868c1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c868c5: jmp    1fb8fb0 <GameCore::Cache::Game::Instance::GetCurrentGameTurn() const@plt>
    */
    throw "TODO: reconstruct 0x2c868b0";
}
// XP2 pending 0x2c869f0
bool GameCore::Exports::Game::NeedsTurnAdvance() const {
    /* XP2 assembly
    0x2c869f0: jmp    1f9bf70 <GameCore::Game::Processor::NeedsTurnAdvance()@plt>
    */
    throw "TODO: reconstruct 0x2c869f0";
}
// XP2 pending 0x2c868d0
int GameCore::Exports::Game::GetMaxTurns() const {
    /* XP2 assembly
    0x2c868d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c868d4: test   rax,rax
    0x2c868d7: je     2c868e1
    0x2c868d9: mov    rdi,rax
    0x2c868dc: jmp    1ef4700 <GameCore::Game::Instance::GetMaxGameTurns() const@plt>
    0x2c868e1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c868e5: jmp    1fb8848 <GameCore::Cache::Game::Instance::GetMaxGameTurns() const@plt>
    */
    throw "TODO: reconstruct 0x2c868d0";
}
// XP2 pending 0x2c868f0
void GameCore::Exports::Game::SetMaxTurns(int iMaxTurns) {
    /* XP2 assembly
    0x2c868f0: push   rax
    0x2c868f1: mov    DWORD PTR [rsp+0x4],esi
    0x2c868f5: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c868f9: test   rdi,rdi
    0x2c868fc: je     2c8690f
    0x2c868fe: add    rdi,0xd0
    0x2c86905: lea    rsi,[rsp+0x4]
    0x2c8690a: call   1eda980 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Instance> >(FAutoVariable<int, GameCore::Game::Instance>&, int const&)@plt>
    0x2c8690f: pop    rax
    0x2c86910: ret
    */
    throw "TODO: reconstruct 0x2c868f0";
}
// XP2 pending 0x2c86920
int GameCore::Exports::Game::GetEndTurn() const {
    /* XP2 assembly
    0x2c86920: mov    rax,QWORD PTR [rdi+0x8]
    0x2c86924: test   rax,rax
    0x2c86927: je     2c86931
    0x2c86929: mov    rdi,rax
    0x2c8692c: jmp    1f98630 <GameCore::Game::Instance::GetGameEndTurn() const@plt>
    0x2c86931: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86935: jmp    1fb91b8 <GameCore::Cache::Game::Instance::GetGameEndTurn() const@plt>
    */
    throw "TODO: reconstruct 0x2c86920";
}
// XP2 pending 0x2c86940
const Data::TypedVariantMap & GameCore::Exports::Game::GetDynamicProperties() const {
    /* XP2 assembly
    0x2c86940: push   rax
    0x2c86941: mov    rax,rdi
    0x2c86944: mov    rdi,QWORD PTR [rax+0x8]
    0x2c86948: test   rdi,rdi
    0x2c8694b: je     2c86954
    0x2c8694d: call   1efa8c0 <GameCore::Game::Instance::GetDynamicProperties() const@plt>
    0x2c86952: pop    rcx
    0x2c86953: ret
    0x2c86954: mov    rdi,QWORD PTR [rax+0x10]
    0x2c86958: call   1ea2b40 <GameCore::Cache::Game::Instance::GetProperties() const@plt>
    0x2c8695d: pop    rcx
    0x2c8695e: ret
    */
    throw "TODO: reconstruct 0x2c86940";
}
// XP2 pending 0x2c86960
Data::TypedVariantMap & GameCore::Exports::Game::EditDynamicProperties() {
    /* XP2 assembly
    0x2c86960: push   rbx
    0x2c86961: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86965: test   rdi,rdi
    0x2c86968: je     2c86974
    0x2c8696a: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x2c8696f: mov    rbx,rax
    0x2c86972: jmp    2c86985
    0x2c86974: mov    al,BYTE PTR [rip+0xf803de]        # 3c06d58 <guard variable for GameCore::Exports::Game::EditDynamicProperties()::msDummy>
    0x2c8697a: lea    rbx,[rip+0xf8037f]        # 3c06d00 <GameCore::Exports::Game::EditDynamicProperties()::msDummy>
    0x2c86981: test   al,al
    0x2c86983: je     2c8698a
    0x2c86985: mov    rax,rbx
    0x2c86988: pop    rbx
    0x2c86989: ret
    0x2c8698a: lea    rdi,[rip+0xf803c7]        # 3c06d58 <guard variable for GameCore::Exports::Game::EditDynamicProperties()::msDummy>
    0x2c86991: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x2c86996: test   eax,eax
    0x2c86998: je     2c86985
    0x2c8699a: lea    rbx,[rip+0xf8035f]        # 3c06d00 <GameCore::Exports::Game::EditDynamicProperties()::msDummy>
    0x2c869a1: mov    rdi,rbx
    0x2c869a4: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2c869a9: mov    rdi,QWORD PTR [rip+0xe86aa8]        # 3b0d458 <Data::TypedVariantMap::~TypedVariantMap()>
    0x2c869b0: lea    rdx,[rip+0xf78909]        # 3bff2c0 <__dso_handle>
    0x2c869b7: mov    rsi,rbx
    0x2c869ba: call   1f47140 <__cxa_atexit@plt>
    0x2c869bf: lea    rdi,[rip+0xf80392]        # 3c06d58 <guard variable for GameCore::Exports::Game::EditDynamicProperties()::msDummy>
    0x2c869c6: call   1fb1160 <__cxa_guard_release@plt>
    0x2c869cb: jmp    2c86985
    0x2c869cd: mov    rbx,rax
    0x2c869d0: lea    rdi,[rip+0xf80381]        # 3c06d58 <guard variable for GameCore::Exports::Game::EditDynamicProperties()::msDummy>
    0x2c869d7: call   1ee9f90 <__cxa_guard_abort@plt>
    0x2c869dc: mov    rdi,rbx
    0x2c869df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c86960";
}
// XP2 pending 0x2c86a00
uint32 GameCore::Exports::Game::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    /* XP2 assembly
    0x2c86a00: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86a04: test   rdi,rdi
    0x2c86a07: je     2c86a11
    0x2c86a09: movzx  edx,dl
    0x2c86a0c: jmp    1e619b0 <GameCore::Game::Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool)@plt>
    0x2c86a11: xor    eax,eax
    0x2c86a13: ret
    */
    throw "TODO: reconstruct 0x2c86a00";
}
// XP2 pending 0x2c86380
GameCore::PlayerTypes GameCore::Exports::Game::GetLocalPlayer() const {
    /* XP2 assembly
    0x2c86380: mov    rax,QWORD PTR [rdi+0x8]
    0x2c86384: test   rax,rax
    0x2c86387: je     2c86391
    0x2c86389: mov    rdi,rax
    0x2c8638c: jmp    1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2c86391: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86395: jmp    1fb8998 <GameCore::Cache::Game::Instance::GetLocalPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2c86380";
}
// XP2 pending 0x2c863a0
bool GameCore::Exports::Game::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c863a0: push   rbx
    0x2c863a1: mov    ebx,esi
    0x2c863a3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c863a8: mov    rdi,rax
    0x2c863ab: mov    esi,ebx
    0x2c863ad: pop    rbx
    0x2c863ae: jmp    1e53b90 <GameCore::Player::Manager::ObserverCanSeePlayer(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c863a0";
}
// XP2 pending 0x2c86a20
void GameCore::Exports::Game::FillCache(GameCore::Game::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c86a20: push   rbx
    0x2c86a21: mov    rbx,rsi
    0x2c86a24: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86a28: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2c86a2d: mov    DWORD PTR [rbx],eax
    0x2c86a2f: pop    rbx
    0x2c86a30: ret
    */
    throw "TODO: reconstruct 0x2c86a20";
}
// XP2 pending 0x2c86a40
void GameCore::Exports::Game::FillCache(GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c86a40: push   rbx
    0x2c86a41: mov    rbx,rsi
    0x2c86a44: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86a48: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c86a4d: mov    DWORD PTR [rbx],eax
    0x2c86a4f: pop    rbx
    0x2c86a50: ret
    */
    throw "TODO: reconstruct 0x2c86a40";
}
// XP2 pending 0x2c86370
void GameCore::Exports::Game::Destroy() {
    /* XP2 assembly
    0x2c86370: jmp    1f98880 <GameCore::Exports::Game::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c86370";
}
// XP2 pending 0x2c86ab0
unsigned int GameCore::Exports::Game::IncrementReference() {
    /* XP2 assembly
    0x2c86ab0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c86ab3: add    eax,0x1
    0x2c86ab6: mov    DWORD PTR [rdi+0x18],eax
    0x2c86ab9: ret
    */
    throw "TODO: reconstruct 0x2c86ab0";
}
// XP2 pending 0x2c86b80
unsigned int GameCore::Exports::Game::DecrementReference() {
    /* XP2 assembly
    0x2c86b80: push   rbx
    0x2c86b81: mov    rbx,rdi
    0x2c86b84: mov    eax,DWORD PTR [rbx+0x18]
    0x2c86b87: cmp    eax,0x1
    0x2c86b8a: jne    2c86ba0
    0x2c86b8c: mov    rdi,rbx
    0x2c86b8f: call   1e126e0 <GameCore::Exports::Game::~Game()@plt>
    0x2c86b94: mov    rdi,rbx
    0x2c86b97: call   1f7af70 <GameCore::Exports::Game::operator delete(void*)@plt>
    0x2c86b9c: xor    eax,eax
    0x2c86b9e: pop    rbx
    0x2c86b9f: ret
    0x2c86ba0: add    eax,0xffffffff
    0x2c86ba3: mov    DWORD PTR [rbx+0x18],eax
    0x2c86ba6: pop    rbx
    0x2c86ba7: ret
    */
    throw "TODO: reconstruct 0x2c86b80";
}
// XP2 pending 0x2c85cc0
void GameCore::Exports::Game::operator delete(void * p) {
    /* XP2 assembly
    0x2c85cc0: push   rax
    0x2c85cc1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c85cc6: pop    rax
    0x2c85cc7: ret
    0x2c85cc8: mov    rdi,rax
    0x2c85ccb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c85cc0";
}
// XP2 pending 0x2c85cd0
void * GameCore::Exports::Game::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c85cd0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c85cd0";
}
#endif // XP2 scaffold
