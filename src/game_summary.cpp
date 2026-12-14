
#if 0 // XP2 scaffold
// GameCore::GameSummary::Instance
// XP2 pending 0x2a21ee0
GameCore::GameSummary::Instance::Instance(GameCore::Game::Instance * pkParent) {
    /* XP2 assembly
    0x2a21ee0: push   r14
    0x2a21ee2: push   rbx
    0x2a21ee3: push   rax
    0x2a21ee4: mov    rbx,rdi
    0x2a21ee7: mov    rax,QWORD PTR [rip+0x10f5cda]        # 3b17bc8 <vtable for GameCore::GameSummary::Instance+0x43d90>
    0x2a21eee: add    rax,0x10
    0x2a21ef2: mov    QWORD PTR [rbx],rax
    0x2a21ef5: mov    QWORD PTR [rbx+0x8],rsi
    0x2a21ef9: lea    r14,[rbx+0x70]
    0x2a21efd: lea    rdi,[rbx+0x90]
    0x2a21f04: xorps  xmm0,xmm0
    0x2a21f07: movups XMMWORD PTR [rbx+0x79],xmm0
    0x2a21f0b: movups XMMWORD PTR [rbx+0x70],xmm0
    0x2a21f0f: call   1e406b0 <GameCore::GameSummary::Repository::Repository()@plt>
    0x2a21f14: add    rbx,0x178
    0x2a21f1b: mov    rdi,rbx
    0x2a21f1e: add    rsp,0x8
    0x2a21f22: pop    rbx
    0x2a21f23: pop    r14
    0x2a21f25: jmp    1fae470 <GameCore::Shared::GameSummaryRepository::GameSummaryRepository()@plt>
    0x2a21f2a: mov    rbx,rax
    0x2a21f2d: mov    rdi,r14
    0x2a21f30: call   1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    0x2a21f35: mov    rdi,rbx
    0x2a21f38: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a21ee0";
}
// XP2 pending 0x2a25e90
GameCore::GameSummary::Instance::~Instance() {
    /* XP2 assembly
    0x2a25e90: push   rbx
    0x2a25e91: mov    rbx,rdi
    0x2a25e94: mov    rax,QWORD PTR [rip+0x10f1d2d]        # 3b17bc8 <vtable for GameCore::GameSummary::Instance+0x43d90>
    0x2a25e9b: add    rax,0x10
    0x2a25e9f: mov    QWORD PTR [rbx],rax
    0x2a25ea2: lea    rdi,[rbx+0x178]
    0x2a25ea9: call   1e09740 <GameCore::Shared::GameSummaryRepository::~GameSummaryRepository()@plt>
    0x2a25eae: lea    rdi,[rbx+0x90]
    0x2a25eb5: call   1ee6460 <GameCore::GameSummary::Repository::~Repository()@plt>
    0x2a25eba: add    rbx,0x70
    0x2a25ebe: mov    rdi,rbx
    0x2a25ec1: pop    rbx
    0x2a25ec2: jmp    1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2a25e90";
}
// XP2 pending 0x2a25ed0
GameCore::GameSummary::Instance::~Instance() {
    /* XP2 assembly
    0x2a25ed0: push   rbx
    0x2a25ed1: mov    rbx,rdi
    0x2a25ed4: call   1e99e50 <GameCore::GameSummary::Instance::~Instance()@plt>
    0x2a25ed9: mov    rdi,rbx
    0x2a25edc: pop    rbx
    0x2a25edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a25ed0";
}
// XP2 pending 0x2a21f40
void GameCore::GameSummary::Instance::Initialize() {
    /* XP2 assembly
    0x2a21f40: push   r15
    0x2a21f42: push   r14
    0x2a21f44: push   r12
    0x2a21f46: push   rbx
    0x2a21f47: sub    rsp,0x448
    0x2a21f4e: mov    r12,rdi
    0x2a21f51: mov    rdi,QWORD PTR [r12+0x8]
    0x2a21f56: test   rdi,rdi
    0x2a21f59: je     2a225c5
    0x2a21f5f: mov    BYTE PTR [r12+0x88],0x0
    0x2a21f68: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a21f6d: lea    r14,[rax+0xc18]
    0x2a21f74: lea    r15,[rsp+0x410]
    0x2a21f7c: mov    rdi,r15
    0x2a21f7f: mov    rsi,r12
    0x2a21f82: call   2a228c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::function<GameCore::GameSummary::Instance::Initialize()::$_0, void>(GameCore::GameSummary::Instance::Initialize()::$_0)>
    0x2a21f87: lea    rdi,[rsp+0x100]
    0x2a21f8f: mov    rsi,r14
    0x2a21f92: mov    rdx,r15
    0x2a21f95: call   1e66f70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>)@plt>
    0x2a21f9a: lea    rsi,[rsp+0x100]
    0x2a21fa2: mov    rdi,r12
    0x2a21fa5: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a21faa: lea    rdi,[rsp+0x100]
    0x2a21fb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a21fb7: lea    rdi,[rsp+0x410]
    0x2a21fbf: call   1f13d30 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::~function()@plt>
    0x2a21fc4: mov    rdi,QWORD PTR [r12+0x8]
    0x2a21fc9: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a21fce: lea    r14,[rax+0xc00]
    0x2a21fd5: lea    r15,[rsp+0x3e0]
    0x2a21fdd: mov    rdi,r15
    0x2a21fe0: mov    rsi,r12
    0x2a21fe3: call   2a228e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::function<GameCore::GameSummary::Instance::Initialize()::$_1, void>(GameCore::GameSummary::Instance::Initialize()::$_1)>
    0x2a21fe8: lea    rdi,[rsp+0xf0]
    0x2a21ff0: mov    rsi,r14
    0x2a21ff3: mov    rdx,r15
    0x2a21ff6: call   1eb4120 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>)@plt>
    0x2a21ffb: lea    rsi,[rsp+0xf0]
    0x2a22003: mov    rdi,r12
    0x2a22006: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2200b: lea    rdi,[rsp+0xf0]
    0x2a22013: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22018: lea    rdi,[rsp+0x3e0]
    0x2a22020: call   1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    0x2a22025: mov    rdi,QWORD PTR [r12+0x8]
    0x2a2202a: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a2202f: lea    r14,[rax+0x708]
    0x2a22036: lea    r15,[rsp+0x3b0]
    0x2a2203e: mov    rdi,r15
    0x2a22041: mov    rsi,r12
    0x2a22044: call   2a22900 <std::__1::function<void (unsigned int)>::function<GameCore::GameSummary::Instance::Initialize()::$_2, void>(GameCore::GameSummary::Instance::Initialize()::$_2)>
    0x2a22049: lea    rdi,[rsp+0xe0]
    0x2a22051: mov    rsi,r14
    0x2a22054: mov    rdx,r15
    0x2a22057: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2a2205c: lea    rsi,[rsp+0xe0]
    0x2a22064: mov    rdi,r12
    0x2a22067: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2206c: lea    rdi,[rsp+0xe0]
    0x2a22074: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22079: lea    rdi,[rsp+0x3b0]
    0x2a22081: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2a22086: mov    rdi,QWORD PTR [r12+0x8]
    0x2a2208b: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a22090: lea    r14,[rax+0x288]
    0x2a22097: lea    r15,[rsp+0x380]
    0x2a2209f: mov    rdi,r15
    0x2a220a2: mov    rsi,r12
    0x2a220a5: call   2a22920 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<GameCore::GameSummary::Instance::Initialize()::$_3, void>(GameCore::GameSummary::Instance::Initialize()::$_3)>
    0x2a220aa: lea    rdi,[rsp+0xd0]
    0x2a220b2: mov    rsi,r14
    0x2a220b5: mov    rdx,r15
    0x2a220b8: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x2a220bd: lea    rsi,[rsp+0xd0]
    0x2a220c5: mov    rdi,r12
    0x2a220c8: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a220cd: lea    rdi,[rsp+0xd0]
    0x2a220d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a220da: lea    rdi,[rsp+0x380]
    0x2a220e2: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x2a220e7: mov    rdi,QWORD PTR [r12+0x8]
    0x2a220ec: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a220f1: lea    r14,[rax+0x1f8]
    0x2a220f8: lea    r15,[rsp+0x350]
    0x2a22100: mov    rdi,r15
    0x2a22103: mov    rsi,r12
    0x2a22106: call   2a22940 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::GameSummary::Instance::Initialize()::$_4, void>(GameCore::GameSummary::Instance::Initialize()::$_4)>
    0x2a2210b: lea    rdi,[rsp+0xc0]
    0x2a22113: mov    rsi,r14
    0x2a22116: mov    rdx,r15
    0x2a22119: call   1ebb460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x2a2211e: lea    rsi,[rsp+0xc0]
    0x2a22126: mov    rdi,r12
    0x2a22129: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2212e: lea    rdi,[rsp+0xc0]
    0x2a22136: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2213b: lea    rdi,[rsp+0x350]
    0x2a22143: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2a22148: mov    rdi,QWORD PTR [r12+0x8]
    0x2a2214d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a22152: lea    r14,[rax+0x528]
    0x2a22159: lea    r15,[rsp+0x320]
    0x2a22161: mov    rdi,r15
    0x2a22164: mov    rsi,r12
    0x2a22167: call   2a22960 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::GameSummary::Instance::Initialize()::$_5, void>(GameCore::GameSummary::Instance::Initialize()::$_5)>
    0x2a2216c: lea    rdi,[rsp+0xb0]
    0x2a22174: mov    rsi,r14
    0x2a22177: mov    rdx,r15
    0x2a2217a: call   1ecd9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*, bool)>)@plt>
    0x2a2217f: lea    rsi,[rsp+0xb0]
    0x2a22187: mov    rdi,r12
    0x2a2218a: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2218f: lea    rdi,[rsp+0xb0]
    0x2a22197: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2219c: lea    rdi,[rsp+0x320]
    0x2a221a4: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2a221a9: mov    rdi,QWORD PTR [r12+0x8]
    0x2a221ae: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a221b3: lea    r14,[rax+0x2d0]
    0x2a221ba: lea    r15,[rsp+0x2f0]
    0x2a221c2: mov    rdi,r15
    0x2a221c5: mov    rsi,r12
    0x2a221c8: call   2a22980 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::GameSummary::Instance::Initialize()::$_6, void>(GameCore::GameSummary::Instance::Initialize()::$_6)>
    0x2a221cd: lea    rdi,[rsp+0xa0]
    0x2a221d5: mov    rsi,r14
    0x2a221d8: mov    rdx,r15
    0x2a221db: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2a221e0: lea    rsi,[rsp+0xa0]
    0x2a221e8: mov    rdi,r12
    0x2a221eb: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a221f0: lea    rdi,[rsp+0xa0]
    0x2a221f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a221fd: lea    rdi,[rsp+0x2f0]
    0x2a22205: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2a2220a: mov    rdi,QWORD PTR [r12+0x8]
    0x2a2220f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a22214: lea    r14,[rax+0x300]
    0x2a2221b: lea    r15,[rsp+0x2c0]
    0x2a22223: mov    rdi,r15
    0x2a22226: mov    rsi,r12
    0x2a22229: call   2a229a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::GameSummary::Instance::Initialize()::$_7, void>(GameCore::GameSummary::Instance::Initialize()::$_7)>
    0x2a2222e: lea    rdi,[rsp+0x90]
    0x2a22236: mov    rsi,r14
    0x2a22239: mov    rdx,r15
    0x2a2223c: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2a22241: lea    rsi,[rsp+0x90]
    0x2a22249: mov    rdi,r12
    0x2a2224c: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a22251: lea    rdi,[rsp+0x90]
    0x2a22259: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2225e: lea    rdi,[rsp+0x2c0]
    0x2a22266: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2a2226b: mov    rdi,QWORD PTR [r12+0x8]
    0x2a22270: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a22275: lea    r14,[rax+0x3a8]
    0x2a2227c: lea    r15,[rsp+0x290]
    0x2a22284: mov    rdi,r15
    0x2a22287: mov    rsi,r12
    0x2a2228a: call   2a229c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::function<GameCore::GameSummary::Instance::Initialize()::$_8, void>(GameCore::GameSummary::Instance::Initialize()::$_8)>
    0x2a2228f: lea    rdi,[rsp+0x80]
    0x2a22297: mov    rsi,r14
    0x2a2229a: mov    rdx,r15
    0x2a2229d: call   1ed63b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>)@plt>
    0x2a222a2: lea    rsi,[rsp+0x80]
    0x2a222aa: mov    rdi,r12
    0x2a222ad: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a222b2: lea    rdi,[rsp+0x80]
    0x2a222ba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a222bf: lea    rdi,[rsp+0x290]
    0x2a222c7: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x2a222cc: mov    rdi,QWORD PTR [r12+0x8]
    0x2a222d1: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a222d6: lea    r14,[rax+0xcc0]
    0x2a222dd: lea    r15,[rsp+0x260]
    0x2a222e5: mov    rdi,r15
    0x2a222e8: mov    rsi,r12
    0x2a222eb: call   2a229e0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::GameSummary::Instance::Initialize()::$_9, void>(GameCore::GameSummary::Instance::Initialize()::$_9)>
    0x2a222f0: lea    rdi,[rsp+0x70]
    0x2a222f5: mov    rsi,r14
    0x2a222f8: mov    rdx,r15
    0x2a222fb: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x2a22300: lea    rsi,[rsp+0x70]
    0x2a22305: mov    rdi,r12
    0x2a22308: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2230d: lea    rdi,[rsp+0x70]
    0x2a22312: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22317: lea    rdi,[rsp+0x260]
    0x2a2231f: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x2a22324: mov    rdi,QWORD PTR [r12+0x8]
    0x2a22329: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a2232e: lea    r14,[rax+0x4c8]
    0x2a22335: lea    r15,[rsp+0x230]
    0x2a2233d: mov    rdi,r15
    0x2a22340: mov    rsi,r12
    0x2a22343: call   2a22a00 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::GameSummary::Instance::Initialize()::$_10, void>(GameCore::GameSummary::Instance::Initialize()::$_10)>
    0x2a22348: lea    rdi,[rsp+0x60]
    0x2a2234d: mov    rsi,r14
    0x2a22350: mov    rdx,r15
    0x2a22353: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x2a22358: lea    rsi,[rsp+0x60]
    0x2a2235d: mov    rdi,r12
    0x2a22360: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a22365: lea    rdi,[rsp+0x60]
    0x2a2236a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2236f: lea    rdi,[rsp+0x230]
    0x2a22377: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2a2237c: mov    rdi,QWORD PTR [r12+0x8]
    0x2a22381: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a22386: lea    r14,[rax+0x1758]
    0x2a2238d: lea    r15,[rsp+0x200]
    0x2a22395: mov    rdi,r15
    0x2a22398: mov    rsi,r12
    0x2a2239b: call   2a22a20 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function<GameCore::GameSummary::Instance::Initialize()::$_11, void>(GameCore::GameSummary::Instance::Initialize()::$_11)>
    0x2a223a0: lea    rdi,[rsp+0x50]
    0x2a223a5: mov    rsi,r14
    0x2a223a8: mov    rdx,r15
    0x2a223ab: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x2a223b0: lea    rsi,[rsp+0x50]
    0x2a223b5: mov    rdi,r12
    0x2a223b8: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a223bd: lea    rdi,[rsp+0x50]
    0x2a223c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a223c7: lea    rdi,[rsp+0x200]
    0x2a223cf: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2a223d4: mov    rdi,QWORD PTR [r12+0x8]
    0x2a223d9: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a223de: lea    r14,[rax+0x1740]
    0x2a223e5: lea    r15,[rsp+0x1d0]
    0x2a223ed: mov    rdi,r15
    0x2a223f0: mov    rsi,r12
    0x2a223f3: call   2a22a40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::function<GameCore::GameSummary::Instance::Initialize()::$_12, void>(GameCore::GameSummary::Instance::Initialize()::$_12)>
    0x2a223f8: lea    rdi,[rsp+0x40]
    0x2a223fd: mov    rsi,r14
    0x2a22400: mov    rdx,r15
    0x2a22403: call   1ea6510 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>)@plt>
    0x2a22408: lea    rsi,[rsp+0x40]
    0x2a2240d: mov    rdi,r12
    0x2a22410: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a22415: lea    rdi,[rsp+0x40]
    0x2a2241a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2241f: lea    rdi,[rsp+0x1d0]
    0x2a22427: call   1e087f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x2a2242c: mov    rdi,QWORD PTR [r12+0x8]
    0x2a22431: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a22436: lea    r14,[rax+0x7b0]
    0x2a2243d: lea    r15,[rsp+0x1a0]
    0x2a22445: mov    rdi,r15
    0x2a22448: mov    rsi,r12
    0x2a2244b: call   2a22a60 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameCore::GameSummary::Instance::Initialize()::$_13, void>(GameCore::GameSummary::Instance::Initialize()::$_13)>
    0x2a22450: lea    rdi,[rsp+0x30]
    0x2a22455: mov    rsi,r14
    0x2a22458: mov    rdx,r15
    0x2a2245b: call   1f144a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>)@plt>
    0x2a22460: lea    rsi,[rsp+0x30]
    0x2a22465: mov    rdi,r12
    0x2a22468: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2246d: lea    rdi,[rsp+0x30]
    0x2a22472: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22477: lea    rdi,[rsp+0x1a0]
    0x2a2247f: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x2a22484: mov    rdi,QWORD PTR [r12+0x8]
    0x2a22489: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a2248e: lea    r14,[rax+0x1908]
    0x2a22495: lea    r15,[rsp+0x170]
    0x2a2249d: mov    rdi,r15
    0x2a224a0: mov    rsi,r12
    0x2a224a3: call   2a22a80 <std::__1::function<void (GameCore::City::Instance const&)>::function<GameCore::GameSummary::Instance::Initialize()::$_14, void>(GameCore::GameSummary::Instance::Initialize()::$_14)>
    0x2a224a8: lea    rdi,[rsp+0x20]
    0x2a224ad: mov    rsi,r14
    0x2a224b0: mov    rdx,r15
    0x2a224b3: call   1edeec0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const&)>)@plt>
    0x2a224b8: lea    rsi,[rsp+0x20]
    0x2a224bd: mov    rdi,r12
    0x2a224c0: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a224c5: lea    rdi,[rsp+0x20]
    0x2a224ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a224cf: lea    rdi,[rsp+0x170]
    0x2a224d7: call   1eea320 <std::__1::function<void (GameCore::City::Instance const&)>::~function()@plt>
    0x2a224dc: mov    rdi,QWORD PTR [r12+0x8]
    0x2a224e1: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a224e6: lea    r14,[rax+0x1800]
    0x2a224ed: lea    r15,[rsp+0x140]
    0x2a224f5: mov    rdi,r15
    0x2a224f8: mov    rsi,r12
    0x2a224fb: call   2a22aa0 <std::__1::function<void (GameCore::Governor::Instance const*)>::function<GameCore::GameSummary::Instance::Initialize()::$_15, void>(GameCore::GameSummary::Instance::Initialize()::$_15)>
    0x2a22500: lea    rdi,[rsp+0x10]
    0x2a22505: mov    rsi,r14
    0x2a22508: mov    rdx,r15
    0x2a2250b: call   1f959c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Governor::Instance const*)>)@plt>
    0x2a22510: lea    rsi,[rsp+0x10]
    0x2a22515: mov    rdi,r12
    0x2a22518: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a2251d: lea    rdi,[rsp+0x10]
    0x2a22522: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22527: lea    rdi,[rsp+0x140]
    0x2a2252f: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x2a22534: mov    rdi,QWORD PTR [r12+0x8]
    0x2a22539: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2a2253e: lea    r14,[rax+0x17e8]
    0x2a22545: lea    r15,[rsp+0x110]
    0x2a2254d: mov    rdi,r15
    0x2a22550: mov    rsi,r12
    0x2a22553: call   2a22ac0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::function<GameCore::GameSummary::Instance::Initialize()::$_16, void>(GameCore::GameSummary::Instance::Initialize()::$_16)>
    0x2a22558: mov    rdi,rsp
    0x2a2255b: mov    rsi,r14
    0x2a2255e: mov    rdx,r15
    0x2a22561: call   1efa220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>)@plt>
    0x2a22566: mov    rsi,rsp
    0x2a22569: mov    rdi,r12
    0x2a2256c: call   1e70c70 <GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle)@plt>
    0x2a22571: mov    rdi,rsp
    0x2a22574: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22579: lea    rdi,[rsp+0x110]
    0x2a22581: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x2a22586: mov    esi,0x1
    0x2a2258b: mov    rdi,r12
    0x2a2258e: call   1e0e5e0 <GameCore::GameSummary::Instance::InternalUpdateDataSetReferences(bool)@plt>
    0x2a22593: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2a22598: mov    rbx,QWORD PTR [rax]
    0x2a2259b: mov    r14,QWORD PTR [rax+0x8]
    0x2a2259f: cmp    rbx,r14
    0x2a225a2: je     2a225c5
    0x2a225a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a225b0: mov    rdi,QWORD PTR [rbx]
    0x2a225b3: mov    rax,QWORD PTR [rdi]
    0x2a225b6: mov    rsi,r12
    0x2a225b9: call   QWORD PTR [rax+0x10]
    0x2a225bc: add    rbx,0x8
    0x2a225c0: cmp    r14,rbx
    0x2a225c3: jne    2a225b0
    0x2a225c5: add    rsp,0x448
    0x2a225cc: pop    rbx
    0x2a225cd: pop    r12
    0x2a225cf: pop    r14
    0x2a225d1: pop    r15
    0x2a225d3: ret
    0x2a225d4: mov    rbx,rax
    0x2a225d7: mov    rdi,rsp
    0x2a225da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a225df: jmp    2a225e4
    0x2a225e1: mov    rbx,rax
    0x2a225e4: lea    rdi,[rsp+0x110]
    0x2a225ec: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x2a225f1: mov    rdi,rbx
    0x2a225f4: call   1f76d40 <_Unwind_Resume@plt>
    0x2a225f9: mov    rbx,rax
    0x2a225fc: lea    rdi,[rsp+0x10]
    0x2a22601: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22606: jmp    2a2260b
    0x2a22608: mov    rbx,rax
    0x2a2260b: lea    rdi,[rsp+0x140]
    0x2a22613: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x2a22618: mov    rdi,rbx
    0x2a2261b: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22620: mov    rbx,rax
    0x2a22623: lea    rdi,[rsp+0x20]
    0x2a22628: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2262d: jmp    2a22632
    0x2a2262f: mov    rbx,rax
    0x2a22632: lea    rdi,[rsp+0x170]
    0x2a2263a: call   1eea320 <std::__1::function<void (GameCore::City::Instance const&)>::~function()@plt>
    0x2a2263f: mov    rdi,rbx
    0x2a22642: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22647: mov    rbx,rax
    0x2a2264a: lea    rdi,[rsp+0x30]
    0x2a2264f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22654: jmp    2a22659
    0x2a22656: mov    rbx,rax
    0x2a22659: lea    rdi,[rsp+0x1a0]
    0x2a22661: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x2a22666: mov    rdi,rbx
    0x2a22669: call   1f76d40 <_Unwind_Resume@plt>
    0x2a2266e: mov    rbx,rax
    0x2a22671: lea    rdi,[rsp+0x40]
    0x2a22676: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2267b: jmp    2a22680
    0x2a2267d: mov    rbx,rax
    0x2a22680: lea    rdi,[rsp+0x1d0]
    0x2a22688: call   1e087f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x2a2268d: mov    rdi,rbx
    0x2a22690: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22695: mov    rbx,rax
    0x2a22698: lea    rdi,[rsp+0x50]
    0x2a2269d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a226a2: jmp    2a226a7
    0x2a226a4: mov    rbx,rax
    0x2a226a7: lea    rdi,[rsp+0x200]
    0x2a226af: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2a226b4: mov    rdi,rbx
    0x2a226b7: call   1f76d40 <_Unwind_Resume@plt>
    0x2a226bc: mov    rbx,rax
    0x2a226bf: lea    rdi,[rsp+0x60]
    0x2a226c4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a226c9: jmp    2a226ce
    0x2a226cb: mov    rbx,rax
    0x2a226ce: lea    rdi,[rsp+0x230]
    0x2a226d6: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2a226db: mov    rdi,rbx
    0x2a226de: call   1f76d40 <_Unwind_Resume@plt>
    0x2a226e3: mov    rbx,rax
    0x2a226e6: lea    rdi,[rsp+0x70]
    0x2a226eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a226f0: jmp    2a226f5
    0x2a226f2: mov    rbx,rax
    0x2a226f5: lea    rdi,[rsp+0x260]
    0x2a226fd: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x2a22702: mov    rdi,rbx
    0x2a22705: call   1f76d40 <_Unwind_Resume@plt>
    0x2a2270a: mov    rbx,rax
    0x2a2270d: lea    rdi,[rsp+0x80]
    0x2a22715: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2271a: jmp    2a2271f
    0x2a2271c: mov    rbx,rax
    0x2a2271f: lea    rdi,[rsp+0x290]
    0x2a22727: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x2a2272c: mov    rdi,rbx
    0x2a2272f: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22734: mov    rbx,rax
    0x2a22737: lea    rdi,[rsp+0x90]
    0x2a2273f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22744: jmp    2a22749
    0x2a22746: mov    rbx,rax
    0x2a22749: lea    rdi,[rsp+0x2c0]
    0x2a22751: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2a22756: mov    rdi,rbx
    0x2a22759: call   1f76d40 <_Unwind_Resume@plt>
    0x2a2275e: mov    rbx,rax
    0x2a22761: lea    rdi,[rsp+0xa0]
    0x2a22769: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2276e: jmp    2a22773
    0x2a22770: mov    rbx,rax
    0x2a22773: lea    rdi,[rsp+0x2f0]
    0x2a2277b: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2a22780: mov    rdi,rbx
    0x2a22783: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22788: mov    rbx,rax
    0x2a2278b: lea    rdi,[rsp+0xb0]
    0x2a22793: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22798: jmp    2a2279d
    0x2a2279a: mov    rbx,rax
    0x2a2279d: lea    rdi,[rsp+0x320]
    0x2a227a5: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2a227aa: mov    rdi,rbx
    0x2a227ad: call   1f76d40 <_Unwind_Resume@plt>
    0x2a227b2: mov    rbx,rax
    0x2a227b5: lea    rdi,[rsp+0xc0]
    0x2a227bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a227c2: jmp    2a227c7
    0x2a227c4: mov    rbx,rax
    0x2a227c7: lea    rdi,[rsp+0x350]
    0x2a227cf: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2a227d4: mov    rdi,rbx
    0x2a227d7: call   1f76d40 <_Unwind_Resume@plt>
    0x2a227dc: mov    rbx,rax
    0x2a227df: lea    rdi,[rsp+0xd0]
    0x2a227e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a227ec: jmp    2a227f1
    0x2a227ee: mov    rbx,rax
    0x2a227f1: lea    rdi,[rsp+0x380]
    0x2a227f9: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x2a227fe: mov    rdi,rbx
    0x2a22801: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22806: mov    rbx,rax
    0x2a22809: lea    rdi,[rsp+0xe0]
    0x2a22811: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22816: jmp    2a2281b
    0x2a22818: mov    rbx,rax
    0x2a2281b: lea    rdi,[rsp+0x3b0]
    0x2a22823: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2a22828: mov    rdi,rbx
    0x2a2282b: call   1f76d40 <_Unwind_Resume@plt>
    0x2a22830: mov    rbx,rax
    0x2a22833: lea    rdi,[rsp+0xf0]
    0x2a2283b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a22840: jmp    2a22845
    0x2a22842: mov    rbx,rax
    0x2a22845: lea    rdi,[rsp+0x3e0]
    0x2a2284d: call   1f257e0 <std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>::~function()@plt>
    0x2a22852: mov    rdi,rbx
    0x2a22855: call   1f76d40 <_Unwind_Resume@plt>
    0x2a2285a: mov    rbx,rax
    0x2a2285d: lea    rdi,[rsp+0x100]
    0x2a22865: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a2286a: jmp    2a2286f
    0x2a2286c: mov    rbx,rax
    0x2a2286f: lea    rdi,[rsp+0x410]
    0x2a22877: call   1f13d30 <std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>::~function()@plt>
    0x2a2287c: mov    rdi,rbx
    0x2a2287f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a21f40";
}
// XP2 pending 0x2a23a70
void GameCore::GameSummary::Instance::Uninitialize() {
    /* XP2 assembly
    0x2a23a70: push   r15
    0x2a23a72: push   r14
    0x2a23a74: push   rbx
    0x2a23a75: mov    r14,rdi
    0x2a23a78: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2a23a7d: mov    rbx,QWORD PTR [rax]
    0x2a23a80: mov    r15,QWORD PTR [rax+0x8]
    0x2a23a84: cmp    rbx,r15
    0x2a23a87: je     2a23aa2
    0x2a23a89: nop    DWORD PTR [rax+0x0]
    0x2a23a90: mov    rdi,QWORD PTR [rbx]
    0x2a23a93: mov    rax,QWORD PTR [rdi]
    0x2a23a96: call   QWORD PTR [rax+0x18]
    0x2a23a99: add    rbx,0x8
    0x2a23a9d: cmp    r15,rbx
    0x2a23aa0: jne    2a23a90
    0x2a23aa2: mov    rbx,QWORD PTR [r14+0x70]
    0x2a23aa6: mov    r15,QWORD PTR [r14+0x78]
    0x2a23aaa: cmp    rbx,r15
    0x2a23aad: je     2a23ac1
    0x2a23aaf: nop
    0x2a23ab0: mov    rdi,rbx
    0x2a23ab3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2a23ab8: add    rbx,0x10
    0x2a23abc: cmp    r15,rbx
    0x2a23abf: jne    2a23ab0
    0x2a23ac1: add    r14,0x178
    0x2a23ac8: mov    rdi,r14
    0x2a23acb: pop    rbx
    0x2a23acc: pop    r14
    0x2a23ace: pop    r15
    0x2a23ad0: jmp    1eb9860 <GameCore::Shared::GameSummaryRepository::ClearDataSets()@plt>
    */
    throw "TODO: reconstruct 0x2a23a70";
}
// XP2 pending 0x2a22ae0
void GameCore::GameSummary::Instance::InitializeExistingGame() {
    /* XP2 assembly
    0x2a22ae0: push   rbp
    0x2a22ae1: push   r14
    0x2a22ae3: push   rbx
    0x2a22ae4: mov    rbx,rdi
    0x2a22ae7: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a22aeb: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2a22af0: mov    ebp,eax
    0x2a22af2: cmp    ebp,0xffffffff
    0x2a22af5: je     2a22b5f
    0x2a22af7: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2a22afc: mov    rdi,rax
    0x2a22aff: call   1e0f3d0 <GameCore::Configuration::Game::Instance::IsPlayByCloud() const@plt>
    0x2a22b04: test   al,al
    0x2a22b06: je     2a22b5f
    0x2a22b08: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a22b0c: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2a22b11: mov    rdi,rax
    0x2a22b14: mov    esi,ebp
    0x2a22b16: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x2a22b1b: mov    rbp,rax
    0x2a22b1e: mov    rdi,rbp
    0x2a22b21: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2a22b26: mov    r14b,0x1
    0x2a22b29: test   al,al
    0x2a22b2b: je     2a22b44
    0x2a22b2d: mov    rdi,rbp
    0x2a22b30: call   1e29dc0 <GameCore::Player::Instance::WasEverAlive() const@plt>
    0x2a22b35: test   al,al
    0x2a22b37: je     2a22b44
    0x2a22b39: mov    rdi,rbp
    0x2a22b3c: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2a22b41: mov    r14d,eax
    0x2a22b44: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a22b48: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2a22b4d: mov    rdi,rax
    0x2a22b50: call   1f06c10 <GameCore::Game::VictoryManager::GetWinningTeam() const@plt>
    0x2a22b55: test   r14b,r14b
    0x2a22b58: je     2a22b64
    0x2a22b5a: cmp    eax,0xffffffff
    0x2a22b5d: jne    2a22b64
    0x2a22b5f: pop    rbx
    0x2a22b60: pop    r14
    0x2a22b62: pop    rbp
    0x2a22b63: ret
    0x2a22b64: mov    rdi,rbx
    0x2a22b67: pop    rbx
    0x2a22b68: pop    r14
    0x2a22b6a: pop    rbp
    0x2a22b6b: jmp    1f670c0 <GameCore::GameSummary::Instance::TransferDataToHallofFame()@plt>
    */
    throw "TODO: reconstruct 0x2a22ae0";
}
// XP2 pending 0x2a23e70
GameCore::FixedPoint GameCore::GameSummary::Instance::SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const {
    /* XP2 assembly
    0x2a23e70: push   rbx
    0x2a23e71: mov    eax,ecx
    0x2a23e73: mov    ecx,edx
    0x2a23e75: mov    rbx,rdi
    0x2a23e78: add    rsi,0x178
    0x2a23e7f: mov    edx,r8d
    0x2a23e82: mov    r8d,eax
    0x2a23e85: call   1f9c3b0 <GameCore::Shared::GameSummaryRepository::SumTurnDataForPlayer(unsigned int, unsigned int, unsigned int) const@plt>
    0x2a23e8a: mov    rax,rbx
    0x2a23e8d: pop    rbx
    0x2a23e8e: ret
    */
    throw "TODO: reconstruct 0x2a23e70";
}
// XP2 pending 0x2c891f0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetCulture() const {
    /* XP2 assembly
    0x2c891f0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c891f3: ret
    */
    throw "TODO: reconstruct 0x2c891f0";
}
// XP2 pending 0x2c89200
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalGold() const {
    /* XP2 assembly
    0x2c89200: mov    eax,DWORD PTR [rdi+0x14]
    0x2c89203: ret
    */
    throw "TODO: reconstruct 0x2c89200";
}
// XP2 pending 0x2c89210
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalCitiesBuilt() const {
    /* XP2 assembly
    0x2c89210: mov    eax,DWORD PTR [rdi+0x18]
    0x2c89213: ret
    */
    throw "TODO: reconstruct 0x2c89210";
}
// XP2 pending 0x2c89220
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalDistrictsBuilt() const {
    /* XP2 assembly
    0x2c89220: mov    eax,DWORD PTR [rdi+0x1c]
    0x2c89223: ret
    */
    throw "TODO: reconstruct 0x2c89220";
}
// XP2 pending 0x2c89230
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalWondersBuilt() const {
    /* XP2 assembly
    0x2c89230: mov    eax,DWORD PTR [rdi+0x20]
    0x2c89233: ret
    */
    throw "TODO: reconstruct 0x2c89230";
}
// XP2 pending 0x2c89240
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalBuildingsBuilt() const {
    /* XP2 assembly
    0x2c89240: mov    eax,DWORD PTR [rdi+0x24]
    0x2c89243: ret
    */
    throw "TODO: reconstruct 0x2c89240";
}
// XP2 pending 0x2c89250
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalCitiesCaptured() const {
    /* XP2 assembly
    0x2c89250: mov    eax,DWORD PTR [rdi+0x28]
    0x2c89253: ret
    */
    throw "TODO: reconstruct 0x2c89250";
}
// XP2 pending 0x2c89260
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalCitiesLost() const {
    /* XP2 assembly
    0x2c89260: mov    eax,DWORD PTR [rdi+0x2c]
    0x2c89263: ret
    */
    throw "TODO: reconstruct 0x2c89260";
}
// XP2 pending 0x2c89270
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalCitiesDestroyed() const {
    /* XP2 assembly
    0x2c89270: mov    eax,DWORD PTR [rdi+0x30]
    0x2c89273: ret
    */
    throw "TODO: reconstruct 0x2c89270";
}
// XP2 pending 0x2c89280
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalWarsDeclared() const {
    /* XP2 assembly
    0x2c89280: mov    eax,DWORD PTR [rdi+0x34]
    0x2c89283: ret
    */
    throw "TODO: reconstruct 0x2c89280";
}
// XP2 pending 0x2c89290
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalWarsAgainstPlayer() const {
    /* XP2 assembly
    0x2c89290: mov    eax,DWORD PTR [rdi+0x38]
    0x2c89293: ret
    */
    throw "TODO: reconstruct 0x2c89290";
}
// XP2 pending 0x2c892a0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalWarsWon() const {
    /* XP2 assembly
    0x2c892a0: mov    eax,DWORD PTR [rdi+0x3c]
    0x2c892a3: ret
    */
    throw "TODO: reconstruct 0x2c892a0";
}
// XP2 pending 0x2c892b0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalCombats() const {
    /* XP2 assembly
    0x2c892b0: mov    eax,DWORD PTR [rdi+0x40]
    0x2c892b3: ret
    */
    throw "TODO: reconstruct 0x2c892b0";
}
// XP2 pending 0x2c892c0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalUnitsDestroyed() const {
    /* XP2 assembly
    0x2c892c0: mov    eax,DWORD PTR [rdi+0x44]
    0x2c892c3: ret
    */
    throw "TODO: reconstruct 0x2c892c0";
}
// XP2 pending 0x2c892d0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalPlayerUnitsDestroyed() const {
    /* XP2 assembly
    0x2c892d0: mov    eax,DWORD PTR [rdi+0x48]
    0x2c892d3: ret
    */
    throw "TODO: reconstruct 0x2c892d0";
}
// XP2 pending 0x2c892e0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalReligionsFounded() const {
    /* XP2 assembly
    0x2c892e0: mov    eax,DWORD PTR [rdi+0x4c]
    0x2c892e3: ret
    */
    throw "TODO: reconstruct 0x2c892e0";
}
// XP2 pending 0x2c892f0
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetTotalPantheonsFounded() const {
    /* XP2 assembly
    0x2c892f0: mov    eax,DWORD PTR [rdi+0x50]
    0x2c892f3: ret
    */
    throw "TODO: reconstruct 0x2c892f0";
}
// XP2 pending 0x2c89300
GameCore::GameSummary::DataSetType GameCore::GameSummary::Instance::GetDataSetGreatPeopleEarned() const {
    /* XP2 assembly
    0x2c89300: mov    eax,DWORD PTR [rdi+0x54]
    0x2c89303: ret
    */
    throw "TODO: reconstruct 0x2c89300";
}
// XP2 pending 0x2a23ae0
int GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2a23ae0: push   r15
    0x2a23ae2: push   r14
    0x2a23ae4: push   rbx
    0x2a23ae5: sub    rsp,0x30
    0x2a23ae9: mov    rbx,rdi
    0x2a23aec: lea    r14,[rsp+0x18]
    0x2a23af1: xor    edx,edx
    0x2a23af3: mov    ecx,0x12
    0x2a23af8: mov    rdi,r14
    0x2a23afb: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2a23b00: add    rbx,0x90
    0x2a23b07: lea    r15,[rsp+0x28]
    0x2a23b0c: mov    rdi,r15
    0x2a23b0f: mov    rsi,r14
    0x2a23b12: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23b17: mov    QWORD PTR [rsp],0x0
    0x2a23b1f: lea    rsi,[rip+0x4cc105]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x2a23b26: mov    edx,0xffffffff
    0x2a23b2b: xor    ecx,ecx
    0x2a23b2d: mov    r9d,0xffffffff
    0x2a23b33: mov    r8,r15
    0x2a23b36: mov    rdi,rbx
    0x2a23b39: call   1ea5110 <GameCore::GameSummary::Repository::FindObjectId(char const*, GameCore::PlayerTypes, char const*, GameCore::Player::ComponentID, int, char const*)@plt>
    0x2a23b3e: test   eax,eax
    0x2a23b40: jne    2a23b7a
    0x2a23b42: lea    r14,[rsp+0x20]
    0x2a23b47: lea    rsi,[rsp+0x18]
    0x2a23b4c: mov    rdi,r14
    0x2a23b4f: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23b54: xorps  xmm0,xmm0
    0x2a23b57: movups XMMWORD PTR [rsp],xmm0
    0x2a23b5b: lea    rsi,[rip+0x4cc0c9]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x2a23b62: mov    edx,0xffffffff
    0x2a23b67: xor    ecx,ecx
    0x2a23b69: mov    r9d,0xffffffff
    0x2a23b6f: mov    rdi,rbx
    0x2a23b72: mov    r8,r14
    0x2a23b75: call   1ed7ba0 <GameCore::GameSummary::Repository::CreateObject(char const*, GameCore::PlayerTypes, char const*, GameCore::Player::ComponentID, int, char const*, char const*)@plt>
    0x2a23b7a: add    rsp,0x30
    0x2a23b7e: pop    rbx
    0x2a23b7f: pop    r14
    0x2a23b81: pop    r15
    0x2a23b83: ret
    */
    throw "TODO: reconstruct 0x2a23ae0";
}
// XP2 pending 0x2a23b90
int GameCore::GameSummary::Instance::GetCityObjectId(const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x2a23b90: push   rbp
    0x2a23b91: push   r15
    0x2a23b93: push   r14
    0x2a23b95: push   r13
    0x2a23b97: push   r12
    0x2a23b99: push   rbx
    0x2a23b9a: sub    rsp,0x28
    0x2a23b9e: mov    rbx,rsi
    0x2a23ba1: mov    r15,rdi
    0x2a23ba4: lea    r12,[rsp+0x10]
    0x2a23ba9: mov    rdi,r12
    0x2a23bac: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2a23bb1: lea    r14,[r15+0x90]
    0x2a23bb8: mov    rdi,rbx
    0x2a23bbb: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a23bc0: mov    ebp,eax
    0x2a23bc2: lea    r13,[rsp+0x20]
    0x2a23bc7: mov    rdi,r13
    0x2a23bca: mov    rsi,r12
    0x2a23bcd: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23bd2: lea    rsi,[rip+0x52f2a8]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2a23bd9: xor    r8d,r8d
    0x2a23bdc: mov    rdi,r14
    0x2a23bdf: mov    edx,ebp
    0x2a23be1: mov    rcx,r13
    0x2a23be4: call   1e2e870 <GameCore::GameSummary::Repository::FindFirstObjectId(char const*, GameCore::PlayerTypes, GameCore::Player::ComponentID, char const*)@plt>
    0x2a23be9: test   eax,eax
    0x2a23beb: jne    2a23c5a
    0x2a23bed: mov    rdi,rbx
    0x2a23bf0: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a23bf5: mov    rdi,r15
    0x2a23bf8: mov    esi,eax
    0x2a23bfa: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2a23bff: mov    rdi,rbx
    0x2a23c02: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a23c07: mov    r15d,eax
    0x2a23c0a: mov    rax,QWORD PTR [rbx]
    0x2a23c0d: mov    rdi,rbx
    0x2a23c10: call   QWORD PTR [rax+0x30]
    0x2a23c13: mov    rbp,rax
    0x2a23c16: lea    r12,[rsp+0x18]
    0x2a23c1b: lea    rsi,[rsp+0x10]
    0x2a23c20: mov    rdi,r12
    0x2a23c23: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23c28: mov    rdi,rbx
    0x2a23c2b: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2a23c30: mov    rdi,rax
    0x2a23c33: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2a23c38: xorps  xmm0,xmm0
    0x2a23c3b: movups XMMWORD PTR [rsp],xmm0
    0x2a23c3f: lea    rsi,[rip+0x52f23b]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2a23c46: mov    rdi,r14
    0x2a23c49: mov    edx,r15d
    0x2a23c4c: mov    rcx,rbp
    0x2a23c4f: mov    r8,r12
    0x2a23c52: mov    r9d,eax
    0x2a23c55: call   1ed7ba0 <GameCore::GameSummary::Repository::CreateObject(char const*, GameCore::PlayerTypes, char const*, GameCore::Player::ComponentID, int, char const*, char const*)@plt>
    0x2a23c5a: add    rsp,0x28
    0x2a23c5e: pop    rbx
    0x2a23c5f: pop    r12
    0x2a23c61: pop    r13
    0x2a23c63: pop    r14
    0x2a23c65: pop    r15
    0x2a23c67: pop    rbp
    0x2a23c68: ret
    */
    throw "TODO: reconstruct 0x2a23b90";
}
// XP2 pending 0x2a23c70
int GameCore::GameSummary::Instance::GetReligionObjectId(const GameCore::ReligionTypes eReligion) {
    /* XP2 assembly
    0x2a23c70: push   rbp
    0x2a23c71: push   r15
    0x2a23c73: push   r14
    0x2a23c75: push   r13
    0x2a23c77: push   r12
    0x2a23c79: push   rbx
    0x2a23c7a: sub    rsp,0x38
    0x2a23c7e: mov    ebx,esi
    0x2a23c80: mov    r15,rdi
    0x2a23c83: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2a23c88: xor    ebp,ebp
    0x2a23c8a: test   rax,rax
    0x2a23c8d: je     2a23d70
    0x2a23c93: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2a23c98: mov    rdi,rax
    0x2a23c9b: mov    esi,ebx
    0x2a23c9d: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2a23ca2: mov    r12,rax
    0x2a23ca5: test   r12,r12
    0x2a23ca8: je     2a23d70
    0x2a23cae: mov    esi,DWORD PTR [r12+0x4]
    0x2a23cb3: lea    rbp,[rsp+0x20]
    0x2a23cb8: mov    ecx,0x9
    0x2a23cbd: mov    rdi,rbp
    0x2a23cc0: mov    edx,ebx
    0x2a23cc2: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2a23cc7: lea    r14,[r15+0x90]
    0x2a23cce: mov    ebx,DWORD PTR [r12+0x4]
    0x2a23cd3: lea    r13,[rsp+0x30]
    0x2a23cd8: mov    rdi,r13
    0x2a23cdb: mov    rsi,rbp
    0x2a23cde: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23ce3: lea    rsi,[rip+0x410241]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2a23cea: xor    r8d,r8d
    0x2a23ced: mov    rdi,r14
    0x2a23cf0: mov    edx,ebx
    0x2a23cf2: mov    rcx,r13
    0x2a23cf5: call   1e2e870 <GameCore::GameSummary::Repository::FindFirstObjectId(char const*, GameCore::PlayerTypes, GameCore::Player::ComponentID, char const*)@plt>
    0x2a23cfa: mov    ebp,eax
    0x2a23cfc: test   ebp,ebp
    0x2a23cfe: jne    2a23d70
    0x2a23d00: mov    esi,DWORD PTR [r12+0x4]
    0x2a23d05: mov    rdi,r15
    0x2a23d08: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2a23d0d: mov    r15d,DWORD PTR [r12+0x4]
    0x2a23d12: lea    rbx,[rsp+0x18]
    0x2a23d17: mov    rdi,rbx
    0x2a23d1a: mov    rsi,r12
    0x2a23d1d: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2a23d22: mov    rdi,rbx
    0x2a23d25: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a23d2a: mov    rbx,rax
    0x2a23d2d: lea    rbp,[rsp+0x28]
    0x2a23d32: lea    rsi,[rsp+0x20]
    0x2a23d37: mov    rdi,rbp
    0x2a23d3a: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23d3f: xorps  xmm0,xmm0
    0x2a23d42: movups XMMWORD PTR [rsp],xmm0
    0x2a23d46: lea    rsi,[rip+0x4101de]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x2a23d4d: mov    r9d,0xffffffff
    0x2a23d53: mov    rdi,r14
    0x2a23d56: mov    edx,r15d
    0x2a23d59: mov    rcx,rbx
    0x2a23d5c: mov    r8,rbp
    0x2a23d5f: call   1ed7ba0 <GameCore::GameSummary::Repository::CreateObject(char const*, GameCore::PlayerTypes, char const*, GameCore::Player::ComponentID, int, char const*, char const*)@plt>
    0x2a23d64: mov    ebp,eax
    0x2a23d66: lea    rdi,[rsp+0x18]
    0x2a23d6b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a23d70: mov    eax,ebp
    0x2a23d72: add    rsp,0x38
    0x2a23d76: pop    rbx
    0x2a23d77: pop    r12
    0x2a23d79: pop    r13
    0x2a23d7b: pop    r14
    0x2a23d7d: pop    r15
    0x2a23d7f: pop    rbp
    0x2a23d80: ret
    0x2a23d81: mov    rbx,rax
    0x2a23d84: lea    rdi,[rsp+0x18]
    0x2a23d89: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a23d8e: mov    rdi,rbx
    0x2a23d91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a23c70";
}
// XP2 pending 0x2a23da0
void GameCore::GameSummary::Instance::ResolveObjectName(const GameCore::GameSummary::Object & object, std::__1::string & name) {
    /* XP2 assembly
    0x2a23da0: push   rbp
    0x2a23da1: push   r15
    0x2a23da3: push   r14
    0x2a23da5: push   rbx
    0x2a23da6: push   rax
    0x2a23da7: mov    r14,rdx
    0x2a23daa: mov    rbx,rsi
    0x2a23dad: lea    rdi,[rbx+0x8]
    0x2a23db1: lea    rsi,[rip+0x52f0c9]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2a23db8: call   1e35320 <GameCore::GameSummary::InternedString::matches(char const*) const@plt>
    0x2a23dbd: test   al,al
    0x2a23dbf: je     2a23e24
    0x2a23dc1: mov    ebp,DWORD PTR [rbx+0x4]
    0x2a23dc4: add    rbx,0x30
    0x2a23dc8: mov    r15,rsp
    0x2a23dcb: mov    rdi,r15
    0x2a23dce: mov    rsi,rbx
    0x2a23dd1: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2a23dd6: mov    edi,ebp
    0x2a23dd8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a23ddd: mov    rdi,rax
    0x2a23de0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a23de5: mov    rbx,rax
    0x2a23de8: mov    rdi,r15
    0x2a23deb: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a23df0: mov    rdi,rbx
    0x2a23df3: mov    esi,eax
    0x2a23df5: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2a23dfa: mov    rbx,rax
    0x2a23dfd: test   rbx,rbx
    0x2a23e00: je     2a23e24
    0x2a23e02: mov    rax,QWORD PTR [rbx]
    0x2a23e05: mov    rdi,rbx
    0x2a23e08: call   QWORD PTR [rax+0x30]
    0x2a23e0b: test   rax,rax
    0x2a23e0e: je     2a23e24
    0x2a23e10: mov    rax,QWORD PTR [rbx]
    0x2a23e13: mov    rdi,rbx
    0x2a23e16: call   QWORD PTR [rax+0x30]
    0x2a23e19: mov    rdi,r14
    0x2a23e1c: mov    rsi,rax
    0x2a23e1f: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2a23e24: add    rsp,0x8
    0x2a23e28: pop    rbx
    0x2a23e29: pop    r14
    0x2a23e2b: pop    r15
    0x2a23e2d: pop    rbp
    0x2a23e2e: ret
    */
    throw "TODO: reconstruct 0x2a23da0";
}
// XP2 pending 0x2a22b70
void GameCore::GameSummary::Instance::TransferDataToHallofFame() {
    /* XP2 assembly
    0x2a22b70: push   rbp
    0x2a22b71: push   r15
    0x2a22b73: push   r14
    0x2a22b75: push   r13
    0x2a22b77: push   r12
    0x2a22b79: push   rbx
    0x2a22b7a: sub    rsp,0x758
    0x2a22b81: mov    r13,rdi
    0x2a22b84: cmp    BYTE PTR [r13+0x88],0x0
    0x2a22b8c: je     2a22ba0
    0x2a22b8e: add    rsp,0x758
    0x2a22b95: pop    rbx
    0x2a22b96: pop    r12
    0x2a22b98: pop    r13
    0x2a22b9a: pop    r14
    0x2a22b9c: pop    r15
    0x2a22b9e: pop    rbp
    0x2a22b9f: ret
    0x2a22ba0: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2a22ba5: mov    rbx,QWORD PTR [rax]
    0x2a22ba8: mov    rbp,QWORD PTR [rax+0x8]
    0x2a22bac: cmp    rbx,rbp
    0x2a22baf: je     2a22bd2
    0x2a22bb1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a22bc0: mov    rdi,QWORD PTR [rbx]
    0x2a22bc3: mov    rax,QWORD PTR [rdi]
    0x2a22bc6: call   QWORD PTR [rax+0x20]
    0x2a22bc9: add    rbx,0x8
    0x2a22bcd: cmp    rbp,rbx
    0x2a22bd0: jne    2a22bc0
    0x2a22bd2: mov    BYTE PTR [r13+0x88],0x1
    0x2a22bda: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2a22bdf: test   rax,rax
    0x2a22be2: je     2a22b8e
    0x2a22be4: mov    rcx,QWORD PTR [rax]
    0x2a22be7: mov    rdi,rax
    0x2a22bea: call   QWORD PTR [rcx+0x28]
    0x2a22bed: mov    rbx,rax
    0x2a22bf0: test   rbx,rbx
    0x2a22bf3: je     2a22b8e
    0x2a22bf5: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2a22bfa: mov    r15,rax
    0x2a22bfd: test   r15,r15
    0x2a22c00: je     2a22b8e
    0x2a22c02: call   1fa67d0 <std::__1::chrono::system_clock::now()@plt>
    0x2a22c07: mov    QWORD PTR [rsp+0x338],rax
    0x2a22c0f: lea    rdi,[rsp+0x338]
    0x2a22c17: call   1ec9470 <std::__1::chrono::system_clock::to_time_t(std::__1::chrono::time_point<std::__1::chrono::system_clock, std::__1::chrono::duration<long long, std::__1::ratio<1l, 1000000l> > > const&)@plt>
    0x2a22c1c: mov    QWORD PTR [rsp+0x80],rax
    0x2a22c24: mov    rdi,r15
    0x2a22c27: call   1e909e0 <GameCore::Configuration::Game::Instance::GetGameMode() const@plt>
    0x2a22c2c: mov    DWORD PTR [rsp+0x48],eax
    0x2a22c30: mov    rdi,QWORD PTR [r13+0x8]
    0x2a22c34: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2a22c39: mov    rdi,rax
    0x2a22c3c: call   1f06c10 <GameCore::Game::VictoryManager::GetWinningTeam() const@plt>
    0x2a22c41: mov    QWORD PTR [rsp+0x78],rax
    0x2a22c46: mov    rdi,QWORD PTR [r13+0x8]
    0x2a22c4a: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2a22c4f: mov    rdi,rax
    0x2a22c52: call   1eaf3c0 <GameCore::Game::VictoryManager::GetWinningVictoryType() const@plt>
    0x2a22c57: mov    DWORD PTR [rsp+0x10],eax
    0x2a22c5b: mov    rdi,QWORD PTR [r13+0x8]
    0x2a22c5f: call   1f0ad90 <GameCore::Game::Instance::GetGameStartTurn() const@plt>
    0x2a22c64: mov    QWORD PTR [rsp+0x70],rax
    0x2a22c69: mov    QWORD PTR [rsp+0x40],r13
    0x2a22c6e: mov    rdi,QWORD PTR [r13+0x8]
    0x2a22c72: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a22c77: mov    DWORD PTR [rsp+0x68],eax
    0x2a22c7b: mov    rdi,r15
    0x2a22c7e: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x2a22c83: mov    r12d,eax
    0x2a22c86: mov    rdi,r15
    0x2a22c89: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x2a22c8e: mov    r13d,eax
    0x2a22c91: mov    rdi,r15
    0x2a22c94: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2a22c99: mov    rdi,rax
    0x2a22c9c: call   1e50740 <GameCore::Configuration::Map::Instance::GetMapSize() const@plt>
    0x2a22ca1: mov    r14d,eax
    0x2a22ca4: mov    rdi,r15
    0x2a22ca7: call   1f18aa0 <GameCore::Configuration::Game::Instance::GetRuleSet() const@plt>
    0x2a22cac: mov    rbp,rax
    0x2a22caf: mov    DWORD PTR [rsp+0x30],r13d
    0x2a22cb4: mov    edi,r13d
    0x2a22cb7: call   1f50f70 <GameCore::Types::GetName(GameCore::EraTypes)@plt>
    0x2a22cbc: mov    QWORD PTR [rsp+0x28],rax
    0x2a22cc1: mov    DWORD PTR [rsp+0x88],r12d
    0x2a22cc9: mov    edi,r12d
    0x2a22ccc: call   1e0edf0 <GameCore::Types::GetName(GameCore::GameSpeedTypes)@plt>
    0x2a22cd1: mov    QWORD PTR [rsp+0x20],rax
    0x2a22cd6: mov    DWORD PTR [rsp+0x4c],r14d
    0x2a22cdb: mov    edi,r14d
    0x2a22cde: call   1f3e320 <GameCore::Types::GetName(GameCore::MapSizeTypes)@plt>
    0x2a22ce3: mov    QWORD PTR [rsp+0x38],rax
    0x2a22ce8: mov    edi,DWORD PTR [rsp+0x10]
    0x2a22cec: cmp    edi,0xffffffff
    0x2a22cef: mov    QWORD PTR [rsp+0x8],rbx
    0x2a22cf4: mov    r14,rbp
    0x2a22cf7: je     2a22d00
    0x2a22cf9: call   1f4b380 <GameCore::Types::GetName(GameCore::VictoryTypes)@plt>
    0x2a22cfe: jmp    2a22d02
    0x2a22d00: xor    eax,eax
    0x2a22d02: mov    QWORD PTR [rsp+0x18],rax
    0x2a22d07: lea    r12,[rsp+0x338]
    0x2a22d0f: mov    rdi,r12
    0x2a22d12: call   1eaf870 <Path::FixedBuffer::FixedBuffer()@plt>
    0x2a22d17: mov    rdi,r15
    0x2a22d1a: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2a22d1f: mov    rbp,rax
    0x2a22d22: lea    rdi,[rsp+0x90]
    0x2a22d2a: mov    rsi,r12
    0x2a22d2d: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2a22d32: mov    r13,QWORD PTR [rsp+0x40]
    0x2a22d37: lea    rdi,[rsp+0x90]
    0x2a22d3f: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2a22d44: mov    rbx,rax
    0x2a22d47: lea    rdi,[rsp+0x338]
    0x2a22d4f: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2a22d54: mov    rdi,rbp
    0x2a22d57: mov    rsi,rbx
    0x2a22d5a: mov    edx,eax
    0x2a22d5c: call   1eeb850 <GameCore::Configuration::Map::Instance::GetScript(wchar_t*, unsigned int) const@plt>
    0x2a22d61: mov    r12,QWORD PTR [rsp+0x8]
    0x2a22d66: lea    rdi,[rsp+0x90]
    0x2a22d6e: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2a22d73: lea    rdi,[rsp+0x228]
    0x2a22d7b: call   1eec480 <String::Buffer<260u, (String::Encoding)1>::Buffer()@plt>
    0x2a22d80: mov    r15,r14
    0x2a22d83: lea    rdi,[rsp+0x338]
    0x2a22d8b: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2a22d90: mov    ebp,DWORD PTR [rsp+0x10]
    0x2a22d94: lea    rdi,[rsp+0x228]
    0x2a22d9c: mov    rsi,rax
    0x2a22d9f: call   1f65300 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)1>::TranslateFrom<(String::Encoding)4>(String::EncodingTraits<(String::Encoding)4>::CharacterType const*)@plt>
    0x2a22da4: mov    rax,QWORD PTR [r12]
    0x2a22da8: mov    rdi,r12
    0x2a22dab: mov    rsi,r15
    0x2a22dae: call   QWORD PTR [rax+0x10]
    0x2a22db1: test   al,al
    0x2a22db3: je     2a238c8
    0x2a22db9: mov    rax,QWORD PTR [r12]
    0x2a22dbd: mov    rbx,QWORD PTR [rax+0x28]
    0x2a22dc1: mov    edi,DWORD PTR [rsp+0x30]
    0x2a22dc5: call   1f20390 <GameCore::Types::GetDisplayName(GameCore::EraTypes)@plt>
    0x2a22dca: lea    rcx,[rip+0x4783ce]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x2a22dd1: xor    r9d,r9d
    0x2a22dd4: mov    rdi,r12
    0x2a22dd7: mov    rsi,r15
    0x2a22dda: mov    rdx,QWORD PTR [rsp+0x28]
    0x2a22ddf: mov    r8,rax
    0x2a22de2: call   rbx
    0x2a22de4: mov    rax,QWORD PTR [r12]
    0x2a22de8: mov    rbx,QWORD PTR [rax+0x28]
    0x2a22dec: mov    edi,DWORD PTR [rsp+0x88]
    0x2a22df3: call   1eb5360 <GameCore::Types::GetDisplayName(GameCore::GameSpeedTypes)@plt>
    0x2a22df8: lea    rcx,[rip+0x5314f7]        # 2f542f6 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x36>
    0x2a22dff: xor    r9d,r9d
    0x2a22e02: mov    rdi,r12
    0x2a22e05: mov    rsi,r15
    0x2a22e08: mov    rdx,QWORD PTR [rsp+0x20]
    0x2a22e0d: mov    r8,rax
    0x2a22e10: call   rbx
    0x2a22e12: mov    rax,QWORD PTR [r12]
    0x2a22e16: mov    rbx,QWORD PTR [rax+0x28]
    0x2a22e1a: mov    edi,DWORD PTR [rsp+0x4c]
    0x2a22e1e: call   1f24660 <GameCore::Types::GetDisplayName(GameCore::MapSizeTypes)@plt>
    0x2a22e23: lea    rcx,[rip+0x5314db]        # 2f54305 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x45>
    0x2a22e2a: xor    r9d,r9d
    0x2a22e2d: mov    rdi,r12
    0x2a22e30: mov    rsi,r15
    0x2a22e33: mov    rdx,QWORD PTR [rsp+0x38]
    0x2a22e38: mov    r8,rax
    0x2a22e3b: call   rbx
    0x2a22e3d: cmp    ebp,0xffffffff
    0x2a22e40: je     2a22e6b
    0x2a22e42: mov    rax,QWORD PTR [r12]
    0x2a22e46: mov    rbx,QWORD PTR [rax+0x28]
    0x2a22e4a: mov    edi,ebp
    0x2a22e4c: call   1e7d3c0 <GameCore::Types::GetDisplayName(GameCore::VictoryTypes)@plt>
    0x2a22e51: lea    rcx,[rip+0x5314ba]        # 2f54312 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x52>
    0x2a22e58: xor    r9d,r9d
    0x2a22e5b: mov    rdi,r12
    0x2a22e5e: mov    rsi,r15
    0x2a22e61: mov    rdx,QWORD PTR [rsp+0x18]
    0x2a22e66: mov    r8,rax
    0x2a22e69: call   rbx
    0x2a22e6b: mov    rbx,QWORD PTR [rsp+0x70]
    0x2a22e70: mov    ebp,DWORD PTR [rsp+0x68]
    0x2a22e74: sub    ebp,ebx
    0x2a22e76: mov    rax,QWORD PTR [r12]
    0x2a22e7a: mov    r14,QWORD PTR [rax+0x20]
    0x2a22e7e: lea    rdi,[rsp+0x228]
    0x2a22e86: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2a22e8b: mov    rdi,r12
    0x2a22e8e: mov    rsi,r15
    0x2a22e91: mov    edx,DWORD PTR [rsp+0x48]
    0x2a22e95: mov    ecx,ebp
    0x2a22e97: mov    r8,QWORD PTR [rsp+0x20]
    0x2a22e9c: mov    r9,QWORD PTR [rsp+0x38]
    0x2a22ea1: push   QWORD PTR [rsp+0x80]
    0x2a22ea8: push   QWORD PTR [rsp+0x20]
    0x2a22eac: push   QWORD PTR [rsp+0x88]
    0x2a22eb3: push   rbx
    0x2a22eb4: push   QWORD PTR [rsp+0x48]
    0x2a22eb8: push   rax
    0x2a22eb9: call   r14
    0x2a22ebc: add    rsp,0x30
    0x2a22ec0: mov    ebx,eax
    0x2a22ec2: test   ebx,ebx
    0x2a22ec4: je     2a238be
    0x2a22eca: lea    rdi,[rsp+0x118]
    0x2a22ed2: call   1e0ce70 <std::MSVC2012::unordered_map<int, int, std::MSVC2012::hash<int>, std::__1::equal_to<int>, std::__1::allocator<std::__1::pair<int const, int> > >::unordered_map()@plt>
    0x2a22ed7: mov    QWORD PTR [rsp+0x20],r15
    0x2a22edc: mov    DWORD PTR [rsp+0x38],ebx
    0x2a22ee0: lea    rdi,[rsp+0x1e0]
    0x2a22ee8: call   1e0ce70 <std::MSVC2012::unordered_map<int, int, std::MSVC2012::hash<int>, std::__1::equal_to<int>, std::__1::allocator<std::__1::pair<int const, int> > >::unordered_map()@plt>
    0x2a22eed: mov    rdi,QWORD PTR [r13+0x8]
    0x2a22ef1: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2a22ef6: mov    rdi,rax
    0x2a22ef9: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2a22efe: mov    rbx,rax
    0x2a22f01: mov    rdi,rbx
    0x2a22f04: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2a22f09: mov    rbp,rax
    0x2a22f0c: mov    rdi,rbx
    0x2a22f0f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2a22f14: mov    rbx,rax
    0x2a22f17: cmp    rbp,rbx
    0x2a22f1a: je     2a23161
    0x2a22f20: mov    QWORD PTR [rsp+0x18],rbx
    0x2a22f25: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a22f29: call   1f9fb30 <GameCore::Player::Instance::IsScratch() const@plt>
    0x2a22f2e: test   al,al
    0x2a22f30: jne    2a23154
    0x2a22f36: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a22f3a: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2a22f3f: test   al,al
    0x2a22f41: jne    2a23154
    0x2a22f47: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a22f4b: call   1f53080 <GameCore::Player::Instance::IsObserver() const@plt>
    0x2a22f50: test   al,al
    0x2a22f52: jne    2a23154
    0x2a22f58: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a22f5c: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2a22f61: mov    r15,rax
    0x2a22f64: mov    rdi,r15
    0x2a22f67: call   1fb8808 <GameCore::Configuration::Player::Instance::GetHandicapTypeID() const@plt>
    0x2a22f6c: mov    r14d,eax
    0x2a22f6f: mov    edi,r14d
    0x2a22f72: call   1e44de0 <GameCore::Types::GetName(GameCore::HandicapTypes)@plt>
    0x2a22f77: mov    QWORD PTR [rsp+0x10],rax
    0x2a22f7c: mov    rdi,QWORD PTR [r13+0x8]
    0x2a22f80: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2a22f85: mov    DWORD PTR [rsp+0x28],eax
    0x2a22f89: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a22f8d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a22f92: mov    DWORD PTR [rsp+0x30],eax
    0x2a22f96: mov    rax,QWORD PTR [r12]
    0x2a22f9a: mov    rbx,QWORD PTR [rax+0x28]
    0x2a22f9e: mov    edi,r14d
    0x2a22fa1: call   1eba150 <GameCore::Types::GetDisplayName(GameCore::HandicapTypes)@plt>
    0x2a22fa6: xor    r9d,r9d
    0x2a22fa9: mov    rdi,r12
    0x2a22fac: mov    rsi,QWORD PTR [rsp+0x20]
    0x2a22fb1: mov    rdx,QWORD PTR [rsp+0x10]
    0x2a22fb6: lea    rcx,[rip+0x531362]        # 2f5431f <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5f>
    0x2a22fbd: mov    r8,rax
    0x2a22fc0: call   rbx
    0x2a22fc2: mov    rax,QWORD PTR [r12]
    0x2a22fc6: mov    rax,QWORD PTR [rax+0x30]
    0x2a22fca: sub    rsp,0x10
    0x2a22fce: xorps  xmm0,xmm0
    0x2a22fd1: movups XMMWORD PTR [rsp],xmm0
    0x2a22fd5: xor    edx,edx
    0x2a22fd7: xor    r8d,r8d
    0x2a22fda: mov    r9d,0xffffffff
    0x2a22fe0: mov    rdi,r12
    0x2a22fe3: mov    esi,DWORD PTR [rsp+0x48]
    0x2a22fe7: lea    rcx,[rip+0x4ccc3d]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x2a22fee: call   rax
    0x2a22ff0: add    rsp,0x10
    0x2a22ff4: mov    DWORD PTR [rsp+0x50],eax
    0x2a22ff8: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a22ffc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a23001: lea    rbx,[rsp+0x98]
    0x2a23009: mov    DWORD PTR [rsp+0x98],eax
    0x2a23010: lea    rdi,[rsp+0x1e0]
    0x2a23018: mov    rsi,rbx
    0x2a2301b: lea    rdx,[rsp+0x50]
    0x2a23020: call   1ec1430 <std::__1::pair<std::__1::__list_iterator<std::__1::pair<int const, int>, void*>, bool> std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::emplace<GameCore::PlayerTypes, int&>(GameCore::PlayerTypes&&, int&)@plt>
    0x2a23025: mov    rdi,r15
    0x2a23028: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2a2302d: mov    rdi,rbx
    0x2a23030: mov    rsi,rax
    0x2a23033: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a23038: mov    rdi,r15
    0x2a2303b: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x2a23040: lea    rdi,[rsp+0x160]
    0x2a23048: mov    rsi,rax
    0x2a2304b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a23050: mov    rax,QWORD PTR [r12]
    0x2a23054: mov    rax,QWORD PTR [rax+0x38]
    0x2a23058: mov    QWORD PTR [rsp+0x88],rax
    0x2a23060: mov    eax,DWORD PTR [rsp+0x50]
    0x2a23064: mov    DWORD PTR [rsp+0x4c],eax
    0x2a23068: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a2306c: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2a23071: mov    BYTE PTR [rsp+0x80],al
    0x2a23078: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a2307c: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2a23081: mov    BYTE PTR [rsp+0x48],al
    0x2a23085: xor    esi,esi
    0x2a23087: mov    rdi,r15
    0x2a2308a: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x2a2308f: mov    QWORD PTR [rsp+0x78],rax
    0x2a23094: mov    rdi,rbx
    0x2a23097: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a2309c: mov    QWORD PTR [rsp+0x70],rax
    0x2a230a1: xor    esi,esi
    0x2a230a3: mov    rdi,r15
    0x2a230a6: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2a230ab: mov    QWORD PTR [rsp+0x68],rax
    0x2a230b0: lea    rdi,[rsp+0x160]
    0x2a230b8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a230bd: mov    r14,rax
    0x2a230c0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a230c4: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2a230c9: mov    r15d,eax
    0x2a230cc: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a230d0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a230d5: mov    r12d,eax
    0x2a230d8: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a230dc: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2a230e1: xor    edx,edx
    0x2a230e3: mov    ecx,DWORD PTR [rsp+0x30]
    0x2a230e7: cmp    DWORD PTR [rsp+0x28],ecx
    0x2a230eb: sete   dl
    0x2a230ee: sub    rsp,0x8
    0x2a230f2: movzx  ecx,BYTE PTR [rsp+0x88]
    0x2a230fa: movzx  r8d,BYTE PTR [rsp+0x50]
    0x2a23100: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a23105: mov    esi,DWORD PTR [rsp+0x54]
    0x2a23109: mov    r9,QWORD PTR [rsp+0x80]
    0x2a23111: push   rax
    0x2a23112: push   r12
    0x2a23114: push   r15
    0x2a23116: push   QWORD PTR [rsp+0x30]
    0x2a2311a: push   r14
    0x2a2311c: push   QWORD PTR [rsp+0x98]
    0x2a23123: push   QWORD PTR [rsp+0xa8]
    0x2a2312a: call   QWORD PTR [rsp+0xc8]
    0x2a23131: add    rsp,0x40
    0x2a23135: lea    rdi,[rsp+0x160]
    0x2a2313d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a23142: mov    rdi,rbx
    0x2a23145: call   1e2f960 <Localization::String::~String()@plt>
    0x2a2314a: mov    r12,QWORD PTR [rsp+0x8]
    0x2a2314f: mov    rbx,QWORD PTR [rsp+0x18]
    0x2a23154: add    rbp,0x8
    0x2a23158: cmp    rbx,rbp
    0x2a2315b: jne    2a22f25
    0x2a23161: add    r13,0x90
    0x2a23168: mov    QWORD PTR [rsp+0x40],r13
    0x2a2316d: mov    rdi,r13
    0x2a23170: call   1e8ed30 <GameCore::GameSummary::Repository::GetObjects() const@plt>
    0x2a23175: lea    rdi,[rsp+0x160]
    0x2a2317d: mov    rsi,rax
    0x2a23180: call   1e4cbf0 <std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::deque(std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > const&)@plt>
    0x2a23185: lea    rbx,[rsp+0x160]
    0x2a2318d: mov    rdi,rbx
    0x2a23190: call   1fb0620 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin()@plt>
    0x2a23195: mov    QWORD PTR [rsp+0x10],rax
    0x2a2319a: mov    r13,rdx
    0x2a2319d: mov    rdi,rbx
    0x2a231a0: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2a231a5: mov    QWORD PTR [rsp+0x28],rdx
    0x2a231aa: cmp    r13,rdx
    0x2a231ad: je     2a233e3
    0x2a231b3: lea    r15,[rsp+0x98]
    0x2a231bb: lea    rbp,[r13+0x30]
    0x2a231bf: mov    rdi,rbp
    0x2a231c2: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2a231c7: cmp    eax,0x12
    0x2a231ca: je     2a2320a
    0x2a231cc: mov    eax,DWORD PTR [r13+0x4]
    0x2a231d0: cmp    eax,0xffffffff
    0x2a231d3: je     2a2320a
    0x2a231d5: mov    DWORD PTR [rsp+0x98],eax
    0x2a231dc: mov    rsi,r15
    0x2a231df: lea    r15,[rsp+0x1e0]
    0x2a231e7: mov    rdi,r15
    0x2a231ea: call   1fa9df0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::find(int const&)@plt>
    0x2a231ef: mov    rbp,rax
    0x2a231f2: mov    rdi,r15
    0x2a231f5: call   1e13d90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::end()@plt>
    0x2a231fa: cmp    rbp,rax
    0x2a231fd: je     2a2326d
    0x2a231ff: mov    eax,DWORD PTR [rbp+0x14]
    0x2a23202: mov    DWORD PTR [rsp+0x18],eax
    0x2a23206: mov    bl,0x1
    0x2a23208: jmp    2a23277
    0x2a2320a: mov    r12,r13
    0x2a2320d: mov    rdi,rbp
    0x2a23210: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2a23215: mov    DWORD PTR [rsp+0x98],eax
    0x2a2321c: lea    rbx,[rsp+0x1e0]
    0x2a23224: mov    rdi,rbx
    0x2a23227: mov    r13,r15
    0x2a2322a: mov    rsi,r15
    0x2a2322d: call   1fa9df0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::find(int const&)@plt>
    0x2a23232: mov    rbp,rax
    0x2a23235: mov    rdi,rbx
    0x2a23238: call   1e13d90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::end()@plt>
    0x2a2323d: cmp    rbp,rax
    0x2a23240: mov    rbx,QWORD PTR [rsp+0x10]
    0x2a23245: mov    r15,r13
    0x2a23248: mov    r13,r12
    0x2a2324b: je     2a233b9
    0x2a23251: add    rbp,0x14
    0x2a23255: lea    rdi,[rsp+0x118]
    0x2a2325d: mov    rsi,r13
    0x2a23260: mov    rdx,rbp
    0x2a23263: call   1e02c90 <std::__1::pair<std::__1::__list_iterator<std::__1::pair<int const, int>, void*>, bool> std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::emplace<int const&, int&>(int const&, int&)@plt>
    0x2a23268: jmp    2a233b9
    0x2a2326d: mov    DWORD PTR [rsp+0x18],0x0
    0x2a23275: xor    ebx,ebx
    0x2a23277: lea    r15,[rsp+0x98]
    0x2a2327f: mov    r14,QWORD PTR [rsp+0x8]
    0x2a23284: xorps  xmm0,xmm0
    0x2a23287: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2a2328c: mov    QWORD PTR [rsp+0x60],0x0
    0x2a23295: lea    rbp,[r13+0x10]
    0x2a23299: mov    rdi,rbp
    0x2a2329c: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2a232a1: test   al,al
    0x2a232a3: jne    2a232ba
    0x2a232a5: mov    rdi,rbp
    0x2a232a8: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a232ad: lea    rdi,[rsp+0x50]
    0x2a232b2: mov    rsi,rax
    0x2a232b5: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2a232ba: mov    rsi,r13
    0x2a232bd: lea    rdx,[rsp+0x50]
    0x2a232c2: call   1e8ab90 <GameCore::GameSummary::Instance::ResolveObjectName(GameCore::GameSummary::Object const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&)@plt>
    0x2a232c7: movzx  eax,BYTE PTR [rsp+0x50]
    0x2a232cc: test   al,0x1
    0x2a232ce: je     2a232dc
    0x2a232d0: mov    rcx,QWORD PTR [rsp+0x58]
    0x2a232d5: test   rcx,rcx
    0x2a232d8: jne    2a232e8
    0x2a232da: jmp    2a2331d
    0x2a232dc: mov    ecx,eax
    0x2a232de: shr    cl,1
    0x2a232e0: movzx  ecx,cl
    0x2a232e3: test   rcx,rcx
    0x2a232e6: je     2a2331d
    0x2a232e8: test   al,0x1
    0x2a232ea: mov    rsi,QWORD PTR [rsp+0x60]
    0x2a232ef: lea    rax,[rsp+0x51]
    0x2a232f4: cmove  rsi,rax
    0x2a232f8: mov    rdi,r15
    0x2a232fb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a23300: mov    rdi,r15
    0x2a23303: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a23308: lea    rdi,[rsp+0x50]
    0x2a2330d: mov    rsi,rax
    0x2a23310: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2a23315: mov    rdi,r15
    0x2a23318: call   1e2f960 <Localization::String::~String()@plt>
    0x2a2331d: test   bl,bl
    0x2a2331f: mov    rbx,QWORD PTR [rsp+0x10]
    0x2a23324: je     2a233af
    0x2a2332a: mov    rax,QWORD PTR [r14]
    0x2a2332d: mov    r14,QWORD PTR [rax+0x30]
    0x2a23331: lea    rdi,[r13+0x8]
    0x2a23335: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a2333a: mov    rbp,rax
    0x2a2333d: lea    rdi,[rsp+0x50]
    0x2a23342: call   2a23e30 <GameCore::GameSummary::Instance::TransferDataToHallofFame()::$_17::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const>
    0x2a23347: mov    r12,rax
    0x2a2334a: mov    ebx,DWORD PTR [r13+0x18]
    0x2a2334e: lea    rdi,[r13+0x20]
    0x2a23352: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23357: mov    r15,rax
    0x2a2335a: lea    rdi,[r13+0x28]
    0x2a2335e: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23363: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a23368: mov    esi,DWORD PTR [rsp+0x38]
    0x2a2336c: mov    edx,DWORD PTR [rsp+0x18]
    0x2a23370: mov    rcx,rbp
    0x2a23373: mov    r8,r12
    0x2a23376: mov    r9d,ebx
    0x2a23379: push   rax
    0x2a2337a: push   r15
    0x2a2337c: call   r14
    0x2a2337f: add    rsp,0x10
    0x2a23383: mov    DWORD PTR [rsp+0x98],eax
    0x2a2338a: lea    rdi,[rsp+0x118]
    0x2a23392: mov    rsi,r13
    0x2a23395: lea    rdx,[rsp+0x98]
    0x2a2339d: call   1e02c90 <std::__1::pair<std::__1::__list_iterator<std::__1::pair<int const, int>, void*>, bool> std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::emplace<int const&, int&>(int const&, int&)@plt>
    0x2a233a2: mov    rbx,QWORD PTR [rsp+0x10]
    0x2a233a7: lea    r15,[rsp+0x98]
    0x2a233af: lea    rdi,[rsp+0x50]
    0x2a233b4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a233b9: add    r13,0x38
    0x2a233bd: mov    rax,r13
    0x2a233c0: sub    rax,QWORD PTR [rbx]
    0x2a233c3: cmp    rax,0xff8
    0x2a233c9: jne    2a233d3
    0x2a233cb: mov    r13,QWORD PTR [rbx+0x8]
    0x2a233cf: add    rbx,0x8
    0x2a233d3: mov    QWORD PTR [rsp+0x10],rbx
    0x2a233d8: cmp    QWORD PTR [rsp+0x28],r13
    0x2a233dd: jne    2a231bb
    0x2a233e3: lea    rdi,[rsp+0x160]
    0x2a233eb: call   1e388c0 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::~__deque_base()@plt>
    0x2a233f0: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a233f5: call   1f0d250 <GameCore::GameSummary::Repository::GetRulesetTypes() const@plt>
    0x2a233fa: mov    rbp,QWORD PTR [rsp+0x8]
    0x2a233ff: lea    rdi,[rsp+0x160]
    0x2a23407: mov    rsi,rax
    0x2a2340a: call   1ed34c0 <std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::deque(std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> > const&)@plt>
    0x2a2340f: lea    r14,[rsp+0x160]
    0x2a23417: mov    rdi,r14
    0x2a2341a: call   1fac480 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::begin()@plt>
    0x2a2341f: mov    r13,rax
    0x2a23422: mov    rbx,rdx
    0x2a23425: mov    rdi,r14
    0x2a23428: call   1e6ba60 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::end()@plt>
    0x2a2342d: mov    QWORD PTR [rsp+0x10],rdx
    0x2a23432: cmp    rbx,rdx
    0x2a23435: je     2a234dd
    0x2a2343b: lea    rdi,[rbx+0x10]
    0x2a2343f: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23444: lea    rdi,[rsp+0x98]
    0x2a2344c: mov    rsi,rax
    0x2a2344f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a23454: mov    rax,QWORD PTR [rbp+0x0]
    0x2a23458: mov    r14,QWORD PTR [rax+0x28]
    0x2a2345c: mov    rdi,rbx
    0x2a2345f: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23464: mov    rbp,rax
    0x2a23467: lea    rdi,[rbx+0x8]
    0x2a2346b: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23470: mov    r15,rax
    0x2a23473: lea    rdi,[rsp+0x98]
    0x2a2347b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2a23480: mov    r12,rax
    0x2a23483: lea    rdi,[rbx+0x18]
    0x2a23487: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a2348c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a23491: mov    rsi,QWORD PTR [rsp+0x20]
    0x2a23496: mov    rdx,rbp
    0x2a23499: mov    rcx,r15
    0x2a2349c: mov    r8,r12
    0x2a2349f: mov    r9,rax
    0x2a234a2: call   r14
    0x2a234a5: lea    rdi,[rsp+0x98]
    0x2a234ad: call   1e2f960 <Localization::String::~String()@plt>
    0x2a234b2: add    rbx,0x20
    0x2a234b6: mov    rax,rbx
    0x2a234b9: sub    rax,QWORD PTR [r13+0x0]
    0x2a234bd: cmp    rax,0x1000
    0x2a234c3: jne    2a234cd
    0x2a234c5: mov    rbx,QWORD PTR [r13+0x8]
    0x2a234c9: add    r13,0x8
    0x2a234cd: mov    rbp,QWORD PTR [rsp+0x8]
    0x2a234d2: cmp    QWORD PTR [rsp+0x10],rbx
    0x2a234d7: jne    2a2343b
    0x2a234dd: lea    rdi,[rsp+0x160]
    0x2a234e5: call   1f741d0 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::~__deque_base()@plt>
    0x2a234ea: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a234ef: call   1f63ab0 <GameCore::GameSummary::Repository::GetDataPoints() const@plt>
    0x2a234f4: lea    rdi,[rsp+0x98]
    0x2a234fc: mov    rsi,rax
    0x2a234ff: call   1ee23c0 <std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::deque(std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > const&)@plt>
    0x2a23504: lea    rbx,[rsp+0x98]
    0x2a2350c: mov    rdi,rbx
    0x2a2350f: call   1f8b9a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin()@plt>
    0x2a23514: mov    r15,rax
    0x2a23517: mov    r12,rdx
    0x2a2351a: mov    rdi,rbx
    0x2a2351d: call   1e7fd30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end()@plt>
    0x2a23522: mov    QWORD PTR [rsp+0x10],rdx
    0x2a23527: cmp    r12,rdx
    0x2a2352a: je     2a23700
    0x2a23530: mov    rdi,r12
    0x2a23533: call   1f53b00 <GameCore::Optional<GameCore::GameSummary::DataPoint>::IsValid() const@plt>
    0x2a23538: test   al,al
    0x2a2353a: je     2a236db
    0x2a23540: mov    rdi,r12
    0x2a23543: call   1f5bd40 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get() const@plt>
    0x2a23548: mov    rbx,rax
    0x2a2354b: cmp    DWORD PTR [rbx+0xc],0x0
    0x2a2354f: je     2a23582
    0x2a23551: lea    rsi,[rbx+0xc]
    0x2a23555: lea    r14,[rsp+0x118]
    0x2a2355d: mov    rdi,r14
    0x2a23560: call   1fa9df0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::find(int const&)@plt>
    0x2a23565: mov    rbp,rax
    0x2a23568: mov    rdi,r14
    0x2a2356b: call   1e13d90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::end()@plt>
    0x2a23570: cmp    rbp,rax
    0x2a23573: je     2a236db
    0x2a23579: mov    eax,DWORD PTR [rbp+0x14]
    0x2a2357c: mov    DWORD PTR [rsp+0x20],eax
    0x2a23580: jmp    2a2358a
    0x2a23582: mov    DWORD PTR [rsp+0x20],0x0
    0x2a2358a: lea    r14,[rsp+0x118]
    0x2a23592: lea    rax,[rbx+0x10]
    0x2a23596: mov    QWORD PTR [rsp+0x28],rax
    0x2a2359b: cmp    DWORD PTR [rbx+0x8],0x0
    0x2a2359f: je     2a23654
    0x2a235a5: lea    rsi,[rbx+0x8]
    0x2a235a9: mov    rdi,r14
    0x2a235ac: call   1fa9df0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::find(int const&)@plt>
    0x2a235b1: mov    rbp,rax
    0x2a235b4: mov    rdi,r14
    0x2a235b7: call   1e13d90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::end()@plt>
    0x2a235bc: cmp    rbp,rax
    0x2a235bf: je     2a236db
    0x2a235c5: mov    eax,DWORD PTR [rbp+0x14]
    0x2a235c8: mov    DWORD PTR [rsp+0x18],eax
    0x2a235cc: mov    rax,QWORD PTR [rsp+0x8]
    0x2a235d1: mov    rax,QWORD PTR [rax]
    0x2a235d4: mov    rbp,QWORD PTR [rax+0x48]
    0x2a235d8: mov    rdi,rbx
    0x2a235db: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a235e0: mov    r13,rax
    0x2a235e3: lea    rdi,[rbx+0x20]
    0x2a235e7: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a235ec: mov    r14,rax
    0x2a235ef: add    rbx,0x18
    0x2a235f3: mov    rdi,rbx
    0x2a235f6: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a235fb: mov    rbx,rax
    0x2a235fe: mov    QWORD PTR [rsp+0x30],rbp
    0x2a23603: mov    rbp,QWORD PTR [rsp+0x28]
    0x2a23608: mov    rdi,rbp
    0x2a2360b: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2a23610: xor    ecx,ecx
    0x2a23612: test   al,al
    0x2a23614: je     2a23620
    0x2a23616: mov    rdi,rbp
    0x2a23619: call   1f60670 <GameCore::Optional<int>::Get() const@plt>
    0x2a2361e: mov    ecx,DWORD PTR [rax]
    0x2a23620: mov    rdi,rbp
    0x2a23623: mov    rbp,rcx
    0x2a23626: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2a2362b: movzx  eax,al
    0x2a2362e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a23633: mov    rsi,r13
    0x2a23636: mov    edx,DWORD PTR [rsp+0x18]
    0x2a2363a: mov    rcx,r14
    0x2a2363d: mov    r8d,DWORD PTR [rsp+0x20]
    0x2a23642: mov    r9,rbx
    0x2a23645: push   rax
    0x2a23646: push   rbp
    0x2a23647: call   QWORD PTR [rsp+0x40]
    0x2a2364b: add    rsp,0x10
    0x2a2364f: jmp    2a236db
    0x2a23654: mov    rax,QWORD PTR [rsp+0x8]
    0x2a23659: mov    rax,QWORD PTR [rax]
    0x2a2365c: mov    r13,QWORD PTR [rax+0x40]
    0x2a23660: mov    rdi,rbx
    0x2a23663: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23668: mov    rbp,rax
    0x2a2366b: lea    rdi,[rbx+0x20]
    0x2a2366f: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23674: mov    r14,rax
    0x2a23677: add    rbx,0x18
    0x2a2367b: mov    rdi,rbx
    0x2a2367e: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a23683: mov    rbx,rax
    0x2a23686: mov    QWORD PTR [rsp+0x30],rbp
    0x2a2368b: mov    QWORD PTR [rsp+0x18],r13
    0x2a23690: mov    r13,QWORD PTR [rsp+0x28]
    0x2a23695: mov    rdi,r13
    0x2a23698: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2a2369d: xor    ebp,ebp
    0x2a2369f: test   al,al
    0x2a236a1: je     2a236ad
    0x2a236a3: mov    rdi,r13
    0x2a236a6: call   1f60670 <GameCore::Optional<int>::Get() const@plt>
    0x2a236ab: mov    ebp,DWORD PTR [rax]
    0x2a236ad: mov    rdi,r13
    0x2a236b0: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2a236b5: movzx  eax,al
    0x2a236b8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a236bd: mov    rsi,QWORD PTR [rsp+0x30]
    0x2a236c2: mov    edx,DWORD PTR [rsp+0x38]
    0x2a236c6: mov    rcx,r14
    0x2a236c9: mov    r8d,DWORD PTR [rsp+0x20]
    0x2a236ce: mov    r9,rbx
    0x2a236d1: push   rax
    0x2a236d2: push   rbp
    0x2a236d3: call   QWORD PTR [rsp+0x28]
    0x2a236d7: add    rsp,0x10
    0x2a236db: add    r12,0x30
    0x2a236df: mov    rax,r12
    0x2a236e2: sub    rax,QWORD PTR [r15]
    0x2a236e5: cmp    rax,0xff0
    0x2a236eb: jne    2a236f5
    0x2a236ed: mov    r12,QWORD PTR [r15+0x8]
    0x2a236f1: add    r15,0x8
    0x2a236f5: cmp    QWORD PTR [rsp+0x10],r12
    0x2a236fa: jne    2a23530
    0x2a23700: lea    rdi,[rsp+0x98]
    0x2a23708: call   1f1a2a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::~__deque_base()@plt>
    0x2a2370d: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a23712: call   1efe4f0 <GameCore::GameSummary::Repository::GetDataSets() const@plt>
    0x2a23717: lea    rdi,[rsp+0x98]
    0x2a2371f: mov    rsi,rax
    0x2a23722: call   1e304c0 <std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::deque(std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > const&)@plt>
    0x2a23727: lea    rbx,[rsp+0x98]
    0x2a2372f: mov    rdi,rbx
    0x2a23732: call   1ea90e0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::begin()@plt>
    0x2a23737: mov    rbp,rax
    0x2a2373a: mov    r14,rdx
    0x2a2373d: mov    rdi,rbx
    0x2a23740: call   1ee0840 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::end()@plt>
    0x2a23745: mov    QWORD PTR [rsp+0x40],rdx
    0x2a2374a: cmp    r14,rdx
    0x2a2374d: je     2a23892
    0x2a23753: mov    QWORD PTR [rsp+0x10],rbp
    0x2a23758: mov    rdi,r14
    0x2a2375b: call   1ebab70 <GameCore::Optional<GameCore::GameSummary::DataSet>::IsValid() const@plt>
    0x2a23760: test   al,al
    0x2a23762: je     2a23867
    0x2a23768: mov    rdi,r14
    0x2a2376b: call   1e32b10 <GameCore::Optional<GameCore::GameSummary::DataSet>::Get() const@plt>
    0x2a23770: mov    r13,rax
    0x2a23773: cmp    DWORD PTR [r13+0x8],0x0
    0x2a23778: je     2a237d9
    0x2a2377a: lea    rsi,[r13+0x8]
    0x2a2377e: lea    rbp,[rsp+0x118]
    0x2a23786: mov    rdi,rbp
    0x2a23789: call   1fa9df0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::find(int const&)@plt>
    0x2a2378e: mov    rbx,rax
    0x2a23791: mov    rdi,rbp
    0x2a23794: call   1e13d90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::end()@plt>
    0x2a23799: cmp    rbx,rax
    0x2a2379c: je     2a23867
    0x2a237a2: mov    r12d,DWORD PTR [rbx+0x14]
    0x2a237a6: mov    rbx,QWORD PTR [rsp+0x8]
    0x2a237ab: mov    rax,QWORD PTR [rbx]
    0x2a237ae: mov    r15,QWORD PTR [rax+0x58]
    0x2a237b2: mov    rdi,r13
    0x2a237b5: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a237ba: mov    rbp,rax
    0x2a237bd: lea    rdi,[r13+0x10]
    0x2a237c1: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a237c6: mov    rdi,rbx
    0x2a237c9: mov    rsi,rbp
    0x2a237cc: mov    edx,r12d
    0x2a237cf: mov    rcx,rax
    0x2a237d2: call   r15
    0x2a237d5: mov    ebx,eax
    0x2a237d7: jmp    2a2380c
    0x2a237d9: mov    rbp,QWORD PTR [rsp+0x8]
    0x2a237de: mov    rax,QWORD PTR [rbp+0x0]
    0x2a237e2: mov    r15,QWORD PTR [rax+0x50]
    0x2a237e6: mov    rdi,r13
    0x2a237e9: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a237ee: mov    rbx,rax
    0x2a237f1: lea    rdi,[r13+0x10]
    0x2a237f5: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2a237fa: mov    rdi,rbp
    0x2a237fd: mov    rsi,rbx
    0x2a23800: mov    edx,DWORD PTR [rsp+0x38]
    0x2a23804: mov    rcx,rax
    0x2a23807: call   r15
    0x2a2380a: mov    ebx,eax
    0x2a2380c: test   ebx,ebx
    0x2a2380e: je     2a23867
    0x2a23810: add    r13,0x18
    0x2a23814: mov    rdi,r13
    0x2a23817: call   1e49870 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::begin() const@plt>
    0x2a2381c: mov    r12,rax
    0x2a2381f: mov    r15,rdx
    0x2a23822: mov    rdi,r13
    0x2a23825: call   1f71960 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end() const@plt>
    0x2a2382a: mov    rbp,rdx
    0x2a2382d: cmp    r15,rbp
    0x2a23830: je     2a23867
    0x2a23832: mov    edx,DWORD PTR [r15]
    0x2a23835: mov    ecx,DWORD PTR [r15+0x4]
    0x2a23839: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a2383e: mov    rax,QWORD PTR [rdi]
    0x2a23841: mov    esi,ebx
    0x2a23843: call   QWORD PTR [rax+0x60]
    0x2a23846: add    r15,0x8
    0x2a2384a: mov    rax,r15
    0x2a2384d: sub    rax,QWORD PTR [r12]
    0x2a23851: cmp    rax,0x1000
    0x2a23857: jne    2a23862
    0x2a23859: mov    r15,QWORD PTR [r12+0x8]
    0x2a2385e: add    r12,0x8
    0x2a23862: cmp    rbp,r15
    0x2a23865: jne    2a23832
    0x2a23867: add    r14,0x50
    0x2a2386b: mov    rax,r14
    0x2a2386e: mov    rbp,QWORD PTR [rsp+0x10]
    0x2a23873: sub    rax,QWORD PTR [rbp+0x0]
    0x2a23877: cmp    rax,0xff0
    0x2a2387d: jne    2a23887
    0x2a2387f: mov    r14,QWORD PTR [rbp+0x8]
    0x2a23883: add    rbp,0x8
    0x2a23887: cmp    QWORD PTR [rsp+0x40],r14
    0x2a2388c: jne    2a23753
    0x2a23892: lea    rdi,[rsp+0x98]
    0x2a2389a: call   1e1ac30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::~__deque_base()@plt>
    0x2a2389f: lea    rdi,[rsp+0x1e0]
    0x2a238a7: call   1e1d980 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::~_Hash()@plt>
    0x2a238ac: lea    rdi,[rsp+0x118]
    0x2a238b4: call   1e1d980 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::~_Hash()@plt>
    0x2a238b9: mov    r12,QWORD PTR [rsp+0x8]
    0x2a238be: mov    rax,QWORD PTR [r12]
    0x2a238c2: mov    rdi,r12
    0x2a238c5: call   QWORD PTR [rax+0x18]
    0x2a238c8: lea    rdi,[rsp+0x228]
    0x2a238d0: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2a238d5: lea    rdi,[rsp+0x338]
    0x2a238dd: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2a238e2: jmp    2a22b8e
    0x2a238e7: mov    rbx,rax
    0x2a238ea: jmp    2a23a2b
    0x2a238ef: mov    rbx,rax
    0x2a238f2: jmp    2a23a2b
    0x2a238f7: mov    rbx,rax
    0x2a238fa: jmp    2a23a2b
    0x2a238ff: mov    rbx,rax
    0x2a23902: jmp    2a23a38
    0x2a23907: jmp    2a23938
    0x2a23909: mov    rbx,rax
    0x2a2390c: jmp    2a23a2b
    0x2a23911: jmp    2a23938
    0x2a23913: mov    rbx,rax
    0x2a23916: jmp    2a23a52
    0x2a2391b: mov    rbx,rax
    0x2a2391e: lea    rdi,[rsp+0x90]
    0x2a23926: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2a2392b: jmp    2a23a52
    0x2a23930: mov    rbx,rax
    0x2a23933: jmp    2a23a52
    0x2a23938: mov    rbx,rax
    0x2a2393b: jmp    2a23a45
    0x2a23940: jmp    2a23983
    0x2a23942: jmp    2a23983
    0x2a23944: jmp    2a23983
    0x2a23946: jmp    2a2394e
    0x2a23948: jmp    2a2394e
    0x2a2394a: jmp    2a239c9
    0x2a2394c: jmp    2a2394e
    0x2a2394e: mov    rbx,rax
    0x2a23951: lea    rdi,[rsp+0x98]
    0x2a23959: call   1f1a2a0 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::~__deque_base()@plt>
    0x2a2395e: jmp    2a23a2b
    0x2a23963: mov    rbx,rax
    0x2a23966: jmp    2a23a2b
    0x2a2396b: mov    rbx,rax
    0x2a2396e: jmp    2a23a2b
    0x2a23973: mov    rbx,rax
    0x2a23976: jmp    2a23a2b
    0x2a2397b: mov    rbx,rax
    0x2a2397e: jmp    2a23a2b
    0x2a23983: mov    rbx,rax
    0x2a23986: lea    rdi,[rsp+0x98]
    0x2a2398e: call   1e1ac30 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::~__deque_base()@plt>
    0x2a23993: jmp    2a23a2b
    0x2a23998: jmp    2a239c4
    0x2a2399a: mov    rbx,rax
    0x2a2399d: lea    rdi,[rsp+0x98]
    0x2a239a5: call   1e2f960 <Localization::String::~String()@plt>
    0x2a239aa: jmp    2a239cc
    0x2a239ac: mov    rbx,rax
    0x2a239af: jmp    2a23a1e
    0x2a239b1: mov    rbx,rax
    0x2a239b4: jmp    2a23a2b
    0x2a239b6: jmp    2a239c4
    0x2a239b8: mov    rbx,rax
    0x2a239bb: jmp    2a23a2b
    0x2a239bd: mov    rbx,rax
    0x2a239c0: jmp    2a239ff
    0x2a239c2: jmp    2a239c9
    0x2a239c4: mov    rbx,rax
    0x2a239c7: jmp    2a239d6
    0x2a239c9: mov    rbx,rax
    0x2a239cc: lea    rdi,[rsp+0x50]
    0x2a239d1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a239d6: lea    rdi,[rsp+0x160]
    0x2a239de: call   1e388c0 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::~__deque_base()@plt>
    0x2a239e3: jmp    2a23a2b
    0x2a239e5: mov    rbx,rax
    0x2a239e8: jmp    2a23a2b
    0x2a239ea: mov    rbx,rax
    0x2a239ed: jmp    2a23a2b
    0x2a239ef: mov    rbx,rax
    0x2a239f2: lea    rdi,[rsp+0x98]
    0x2a239fa: call   1e2f960 <Localization::String::~String()@plt>
    0x2a239ff: lea    rdi,[rsp+0x160]
    0x2a23a07: call   1f741d0 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::~__deque_base()@plt>
    0x2a23a0c: jmp    2a23a2b
    0x2a23a0e: mov    rbx,rax
    0x2a23a11: lea    rdi,[rsp+0x160]
    0x2a23a19: call   1e2f960 <Localization::String::~String()@plt>
    0x2a23a1e: lea    rdi,[rsp+0x98]
    0x2a23a26: call   1e2f960 <Localization::String::~String()@plt>
    0x2a23a2b: lea    rdi,[rsp+0x1e0]
    0x2a23a33: call   1e1d980 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::~_Hash()@plt>
    0x2a23a38: lea    rdi,[rsp+0x118]
    0x2a23a40: call   1e1d980 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<int, int, std::MSVC2012::Detail::_Uhash_compare<int, std::MSVC2012::hash<int>, std::__1::equal_to<int> >, std::__1::allocator<std::__1::pair<int const, int> >, false> >::~_Hash()@plt>
    0x2a23a45: lea    rdi,[rsp+0x228]
    0x2a23a4d: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2a23a52: lea    rdi,[rsp+0x338]
    0x2a23a5a: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2a23a5f: mov    rdi,rbx
    0x2a23a62: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a22b70";
}
// XP2 pending 0x2645830
GameCore::GameSummary::Repository & GameCore::GameSummary::Instance::EditRepository() {
    /* XP2 assembly
    0x2645830: lea    rax,[rdi+0x90]
    0x2645837: ret
    */
    throw "TODO: reconstruct 0x2645830";
}
// XP2 pending 0x2cc3220
GameCore::GameSummary::Repository & GameCore::GameSummary::Instance::GetRepository() {
    /* XP2 assembly
    0x2cc3220: lea    rax,[rdi+0x90]
    0x2cc3227: ret
    */
    throw "TODO: reconstruct 0x2cc3220";
}
// XP2 pending 0x2cc0300
const GameCore::Shared::GameSummaryRepository & GameCore::GameSummary::Instance::GetOldRepository() const {
    /* XP2 assembly
    0x2cc0300: lea    rax,[rdi+0x178]
    0x2cc0307: ret
    */
    throw "TODO: reconstruct 0x2cc0300";
}
// XP2 pending 0x2a22890
void GameCore::GameSummary::Instance::Listen(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x2a22890: push   rbx
    0x2a22891: mov    rbx,rdi
    0x2a22894: mov    rdi,QWORD PTR [rbx+0x78]
    0x2a22898: cmp    rdi,QWORD PTR [rbx+0x80]
    0x2a2289f: jae    2a228ad
    0x2a228a1: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x2a228a6: add    QWORD PTR [rbx+0x78],0x10
    0x2a228ab: pop    rbx
    0x2a228ac: ret
    0x2a228ad: add    rbx,0x70
    0x2a228b1: mov    rdi,rbx
    0x2a228b4: pop    rbx
    0x2a228b5: jmp    1ee4a30 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__push_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    */
    throw "TODO: reconstruct 0x2a22890";
}
// XP2 pending 0x2a1f6b0
void GameCore::GameSummary::Instance::InternalUpdateDataSetReferences(bool bFullCreate) {
    /* XP2 assembly
    0x2a1f6b0: push   rbp
    0x2a1f6b1: push   r15
    0x2a1f6b3: push   r14
    0x2a1f6b5: push   r13
    0x2a1f6b7: push   r12
    0x2a1f6b9: push   rbx
    0x2a1f6ba: sub    rsp,0xca8
    0x2a1f6c1: mov    r14d,esi
    0x2a1f6c4: mov    r13,rdi
    0x2a1f6c7: pcmpeqd xmm0,xmm0
    0x2a1f6cb: movdqu XMMWORD PTR [r13+0x60],xmm0
    0x2a1f6d1: movdqu XMMWORD PTR [r13+0x50],xmm0
    0x2a1f6d7: movdqu XMMWORD PTR [r13+0x40],xmm0
    0x2a1f6dd: movdqu XMMWORD PTR [r13+0x30],xmm0
    0x2a1f6e3: movdqu XMMWORD PTR [r13+0x20],xmm0
    0x2a1f6e9: movdqu XMMWORD PTR [r13+0x10],xmm0
    0x2a1f6ef: pxor   xmm0,xmm0
    0x2a1f6f3: movdqa XMMWORD PTR [rsp+0x10],xmm0
    0x2a1f6f9: mov    QWORD PTR [rsp+0x20],0x0
    0x2a1f702: lea    rbx,[rip+0x534c26]        # 2f5432f <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x6f>
    0x2a1f709: mov    rdi,rbx
    0x2a1f70c: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f711: lea    rdi,[rsp+0x10]
    0x2a1f716: mov    rsi,rbx
    0x2a1f719: mov    rdx,rax
    0x2a1f71c: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f721: lea    rbx,[r13+0x10]
    0x2a1f725: mov    rdi,rsp
    0x2a1f728: lea    rsi,[rsp+0x10]
    0x2a1f72d: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1f732: mov    QWORD PTR [rsp+0x340],rax
    0x2a1f73a: mov    QWORD PTR [rsp+0x348],rbx
    0x2a1f742: lea    r15,[rsp+0x350]
    0x2a1f74a: pxor   xmm0,xmm0
    0x2a1f74e: movdqu XMMWORD PTR [rsp+0x350],xmm0
    0x2a1f757: mov    QWORD PTR [rsp+0x360],0x0
    0x2a1f763: lea    rbx,[rip+0x534bc5]        # 2f5432f <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x6f>
    0x2a1f76a: mov    rdi,rbx
    0x2a1f76d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f772: mov    rdi,r15
    0x2a1f775: mov    rsi,rbx
    0x2a1f778: mov    rdx,rax
    0x2a1f77b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f780: lea    r12,[rsp+0x368]
    0x2a1f788: pxor   xmm0,xmm0
    0x2a1f78c: movdqu XMMWORD PTR [rsp+0x368],xmm0
    0x2a1f795: mov    QWORD PTR [rsp+0x378],0x0
    0x2a1f7a1: lea    rbp,[rip+0x534b9d]        # 2f54345 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x85>
    0x2a1f7a8: mov    rdi,rbp
    0x2a1f7ab: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f7b0: mov    rdi,r12
    0x2a1f7b3: mov    rsi,rbp
    0x2a1f7b6: mov    rdx,rax
    0x2a1f7b9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f7be: lea    rbp,[rsp+0x380]
    0x2a1f7c6: pxor   xmm0,xmm0
    0x2a1f7ca: movdqu XMMWORD PTR [rsp+0x380],xmm0
    0x2a1f7d3: mov    QWORD PTR [rsp+0x390],0x0
    0x2a1f7df: lea    rbx,[rip+0x3dd56c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1f7e6: mov    rdi,rbx
    0x2a1f7e9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f7ee: mov    rdi,rbp
    0x2a1f7f1: mov    rsi,rbx
    0x2a1f7f4: mov    rdx,rax
    0x2a1f7f7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f7fc: mov    BYTE PTR [rsp+0x398],0x1
    0x2a1f804: mov    DWORD PTR [rsp+0x39c],0x1
    0x2a1f80f: pxor   xmm0,xmm0
    0x2a1f813: movdqa XMMWORD PTR [rsp+0x310],xmm0
    0x2a1f81c: mov    QWORD PTR [rsp+0x320],0x0
    0x2a1f828: lea    rbx,[rip+0x534b33]        # 2f54362 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xa2>
    0x2a1f82f: mov    rdi,rbx
    0x2a1f832: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f837: lea    rdi,[rsp+0x310]
    0x2a1f83f: mov    rsi,rbx
    0x2a1f842: mov    rdx,rax
    0x2a1f845: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f84a: lea    rbx,[r13+0x14]
    0x2a1f84e: mov    rdi,rsp
    0x2a1f851: lea    rsi,[rsp+0x310]
    0x2a1f859: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1f85e: mov    QWORD PTR [rsp+0x3a0],rax
    0x2a1f866: mov    QWORD PTR [rsp+0x3a8],rbx
    0x2a1f86e: lea    r15,[rsp+0x3b0]
    0x2a1f876: pxor   xmm0,xmm0
    0x2a1f87a: movdqu XMMWORD PTR [rsp+0x3b0],xmm0
    0x2a1f883: mov    QWORD PTR [rsp+0x3c0],0x0
    0x2a1f88f: lea    rbx,[rip+0x534acc]        # 2f54362 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xa2>
    0x2a1f896: mov    rdi,rbx
    0x2a1f899: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f89e: mov    rdi,r15
    0x2a1f8a1: mov    rsi,rbx
    0x2a1f8a4: mov    rdx,rax
    0x2a1f8a7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f8ac: lea    r12,[rsp+0x3c8]
    0x2a1f8b4: pxor   xmm0,xmm0
    0x2a1f8b8: movdqu XMMWORD PTR [rsp+0x3c8],xmm0
    0x2a1f8c1: mov    QWORD PTR [rsp+0x3d8],0x0
    0x2a1f8cd: lea    rbp,[rip+0x534aa6]        # 2f5437a <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xba>
    0x2a1f8d4: mov    rdi,rbp
    0x2a1f8d7: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f8dc: mov    rdi,r12
    0x2a1f8df: mov    rsi,rbp
    0x2a1f8e2: mov    rdx,rax
    0x2a1f8e5: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f8ea: lea    rbp,[rsp+0x3e0]
    0x2a1f8f2: pxor   xmm0,xmm0
    0x2a1f8f6: movdqu XMMWORD PTR [rsp+0x3e0],xmm0
    0x2a1f8ff: mov    QWORD PTR [rsp+0x3f0],0x0
    0x2a1f90b: lea    rbx,[rip+0x3dd440]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1f912: mov    rdi,rbx
    0x2a1f915: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f91a: mov    rdi,rbp
    0x2a1f91d: mov    rsi,rbx
    0x2a1f920: mov    rdx,rax
    0x2a1f923: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f928: mov    BYTE PTR [rsp+0x3f8],0x1
    0x2a1f930: mov    DWORD PTR [rsp+0x3fc],0x1
    0x2a1f93b: pxor   xmm0,xmm0
    0x2a1f93f: movdqa XMMWORD PTR [rsp+0x2f0],xmm0
    0x2a1f948: mov    QWORD PTR [rsp+0x300],0x0
    0x2a1f954: lea    rbx,[rip+0x534a39]        # 2f54394 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xd4>
    0x2a1f95b: mov    rdi,rbx
    0x2a1f95e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f963: lea    rdi,[rsp+0x2f0]
    0x2a1f96b: mov    rsi,rbx
    0x2a1f96e: mov    rdx,rax
    0x2a1f971: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f976: lea    rbx,[r13+0x18]
    0x2a1f97a: mov    rdi,rsp
    0x2a1f97d: lea    rsi,[rsp+0x2f0]
    0x2a1f985: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1f98a: mov    QWORD PTR [rsp+0x400],rax
    0x2a1f992: mov    QWORD PTR [rsp+0x408],rbx
    0x2a1f99a: lea    r15,[rsp+0x410]
    0x2a1f9a2: pxor   xmm0,xmm0
    0x2a1f9a6: movdqu XMMWORD PTR [rsp+0x410],xmm0
    0x2a1f9af: mov    QWORD PTR [rsp+0x420],0x0
    0x2a1f9bb: lea    rbx,[rip+0x5349d2]        # 2f54394 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xd4>
    0x2a1f9c2: mov    rdi,rbx
    0x2a1f9c5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1f9ca: mov    rdi,r15
    0x2a1f9cd: mov    rsi,rbx
    0x2a1f9d0: mov    rdx,rax
    0x2a1f9d3: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1f9d8: lea    r12,[rsp+0x428]
    0x2a1f9e0: pxor   xmm0,xmm0
    0x2a1f9e4: movdqu XMMWORD PTR [rsp+0x428],xmm0
    0x2a1f9ed: mov    QWORD PTR [rsp+0x438],0x0
    0x2a1f9f9: lea    rbp,[rip+0x5349b3]        # 2f543b3 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xf3>
    0x2a1fa00: mov    rdi,rbp
    0x2a1fa03: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fa08: mov    rdi,r12
    0x2a1fa0b: mov    rsi,rbp
    0x2a1fa0e: mov    rdx,rax
    0x2a1fa11: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fa16: lea    rbp,[rsp+0x440]
    0x2a1fa1e: pxor   xmm0,xmm0
    0x2a1fa22: movdqu XMMWORD PTR [rsp+0x440],xmm0
    0x2a1fa2b: mov    QWORD PTR [rsp+0x450],0x0
    0x2a1fa37: lea    rbx,[rip+0x3dd314]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1fa3e: mov    rdi,rbx
    0x2a1fa41: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fa46: mov    rdi,rbp
    0x2a1fa49: mov    rsi,rbx
    0x2a1fa4c: mov    rdx,rax
    0x2a1fa4f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fa54: mov    BYTE PTR [rsp+0x458],0x1
    0x2a1fa5c: mov    DWORD PTR [rsp+0x45c],0x2
    0x2a1fa67: pxor   xmm0,xmm0
    0x2a1fa6b: movdqa XMMWORD PTR [rsp+0x2d0],xmm0
    0x2a1fa74: mov    QWORD PTR [rsp+0x2e0],0x0
    0x2a1fa80: lea    rbx,[rip+0x534950]        # 2f543d7 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x117>
    0x2a1fa87: mov    rdi,rbx
    0x2a1fa8a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fa8f: lea    rdi,[rsp+0x2d0]
    0x2a1fa97: mov    rsi,rbx
    0x2a1fa9a: mov    rdx,rax
    0x2a1fa9d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1faa2: lea    rbx,[r13+0x1c]
    0x2a1faa6: mov    rdi,rsp
    0x2a1faa9: lea    rsi,[rsp+0x2d0]
    0x2a1fab1: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1fab6: mov    QWORD PTR [rsp+0x460],rax
    0x2a1fabe: mov    QWORD PTR [rsp+0x468],rbx
    0x2a1fac6: lea    r15,[rsp+0x470]
    0x2a1face: pxor   xmm0,xmm0
    0x2a1fad2: movdqu XMMWORD PTR [rsp+0x470],xmm0
    0x2a1fadb: mov    QWORD PTR [rsp+0x480],0x0
    0x2a1fae7: lea    rbx,[rip+0x5348e9]        # 2f543d7 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x117>
    0x2a1faee: mov    rdi,rbx
    0x2a1faf1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1faf6: mov    rdi,r15
    0x2a1faf9: mov    rsi,rbx
    0x2a1fafc: mov    rdx,rax
    0x2a1faff: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fb04: lea    r12,[rsp+0x488]
    0x2a1fb0c: pxor   xmm0,xmm0
    0x2a1fb10: movdqu XMMWORD PTR [rsp+0x488],xmm0
    0x2a1fb19: mov    QWORD PTR [rsp+0x498],0x0
    0x2a1fb25: lea    rbp,[rip+0x5348cd]        # 2f543f9 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x139>
    0x2a1fb2c: mov    rdi,rbp
    0x2a1fb2f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fb34: mov    rdi,r12
    0x2a1fb37: mov    rsi,rbp
    0x2a1fb3a: mov    rdx,rax
    0x2a1fb3d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fb42: lea    rbp,[rsp+0x4a0]
    0x2a1fb4a: pxor   xmm0,xmm0
    0x2a1fb4e: movdqu XMMWORD PTR [rsp+0x4a0],xmm0
    0x2a1fb57: mov    QWORD PTR [rsp+0x4b0],0x0
    0x2a1fb63: lea    rbx,[rip+0x3dd1e8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1fb6a: mov    rdi,rbx
    0x2a1fb6d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fb72: mov    rdi,rbp
    0x2a1fb75: mov    rsi,rbx
    0x2a1fb78: mov    rdx,rax
    0x2a1fb7b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fb80: mov    BYTE PTR [rsp+0x4b8],0x1
    0x2a1fb88: mov    DWORD PTR [rsp+0x4bc],0x2
    0x2a1fb93: pxor   xmm0,xmm0
    0x2a1fb97: movdqa XMMWORD PTR [rsp+0x2b0],xmm0
    0x2a1fba0: mov    QWORD PTR [rsp+0x2c0],0x0
    0x2a1fbac: lea    rbx,[rip+0x534865]        # 2f54418 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x158>
    0x2a1fbb3: mov    rdi,rbx
    0x2a1fbb6: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fbbb: lea    rdi,[rsp+0x2b0]
    0x2a1fbc3: mov    rsi,rbx
    0x2a1fbc6: mov    rdx,rax
    0x2a1fbc9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fbce: lea    rbx,[r13+0x20]
    0x2a1fbd2: mov    rdi,rsp
    0x2a1fbd5: lea    rsi,[rsp+0x2b0]
    0x2a1fbdd: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1fbe2: mov    QWORD PTR [rsp+0x4c0],rax
    0x2a1fbea: mov    QWORD PTR [rsp+0x4c8],rbx
    0x2a1fbf2: lea    r15,[rsp+0x4d0]
    0x2a1fbfa: pxor   xmm0,xmm0
    0x2a1fbfe: movdqu XMMWORD PTR [rsp+0x4d0],xmm0
    0x2a1fc07: mov    QWORD PTR [rsp+0x4e0],0x0
    0x2a1fc13: lea    rbx,[rip+0x5347fe]        # 2f54418 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x158>
    0x2a1fc1a: mov    rdi,rbx
    0x2a1fc1d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fc22: mov    rdi,r15
    0x2a1fc25: mov    rsi,rbx
    0x2a1fc28: mov    rdx,rax
    0x2a1fc2b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fc30: lea    r12,[rsp+0x4e8]
    0x2a1fc38: pxor   xmm0,xmm0
    0x2a1fc3c: movdqu XMMWORD PTR [rsp+0x4e8],xmm0
    0x2a1fc45: mov    QWORD PTR [rsp+0x4f8],0x0
    0x2a1fc51: lea    rbp,[rip+0x5347e0]        # 2f54438 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x178>
    0x2a1fc58: mov    rdi,rbp
    0x2a1fc5b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fc60: mov    rdi,r12
    0x2a1fc63: mov    rsi,rbp
    0x2a1fc66: mov    rdx,rax
    0x2a1fc69: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fc6e: lea    rbp,[rsp+0x500]
    0x2a1fc76: pxor   xmm0,xmm0
    0x2a1fc7a: movdqu XMMWORD PTR [rsp+0x500],xmm0
    0x2a1fc83: mov    QWORD PTR [rsp+0x510],0x0
    0x2a1fc8f: lea    rbx,[rip+0x3dd0bc]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1fc96: mov    rdi,rbx
    0x2a1fc99: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fc9e: mov    rdi,rbp
    0x2a1fca1: mov    rsi,rbx
    0x2a1fca4: mov    rdx,rax
    0x2a1fca7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fcac: mov    BYTE PTR [rsp+0x518],0x1
    0x2a1fcb4: mov    DWORD PTR [rsp+0x51c],0x2
    0x2a1fcbf: pxor   xmm0,xmm0
    0x2a1fcc3: movdqa XMMWORD PTR [rsp+0x290],xmm0
    0x2a1fccc: mov    QWORD PTR [rsp+0x2a0],0x0
    0x2a1fcd8: lea    rbx,[rip+0x534776]        # 2f54455 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x195>
    0x2a1fcdf: mov    rdi,rbx
    0x2a1fce2: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fce7: lea    rdi,[rsp+0x290]
    0x2a1fcef: mov    rsi,rbx
    0x2a1fcf2: mov    rdx,rax
    0x2a1fcf5: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fcfa: lea    rbx,[r13+0x24]
    0x2a1fcfe: mov    rdi,rsp
    0x2a1fd01: lea    rsi,[rsp+0x290]
    0x2a1fd09: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1fd0e: mov    QWORD PTR [rsp+0x520],rax
    0x2a1fd16: mov    QWORD PTR [rsp+0x528],rbx
    0x2a1fd1e: lea    r15,[rsp+0x530]
    0x2a1fd26: pxor   xmm0,xmm0
    0x2a1fd2a: movdqu XMMWORD PTR [rsp+0x530],xmm0
    0x2a1fd33: mov    QWORD PTR [rsp+0x540],0x0
    0x2a1fd3f: lea    rbx,[rip+0x53470f]        # 2f54455 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x195>
    0x2a1fd46: mov    rdi,rbx
    0x2a1fd49: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fd4e: mov    rdi,r15
    0x2a1fd51: mov    rsi,rbx
    0x2a1fd54: mov    rdx,rax
    0x2a1fd57: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fd5c: lea    r12,[rsp+0x548]
    0x2a1fd64: pxor   xmm0,xmm0
    0x2a1fd68: movdqu XMMWORD PTR [rsp+0x548],xmm0
    0x2a1fd71: mov    QWORD PTR [rsp+0x558],0x0
    0x2a1fd7d: lea    rbp,[rip+0x5346f3]        # 2f54477 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x1b7>
    0x2a1fd84: mov    rdi,rbp
    0x2a1fd87: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fd8c: mov    rdi,r12
    0x2a1fd8f: mov    rsi,rbp
    0x2a1fd92: mov    rdx,rax
    0x2a1fd95: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fd9a: lea    rbp,[rsp+0x560]
    0x2a1fda2: pxor   xmm0,xmm0
    0x2a1fda6: movdqu XMMWORD PTR [rsp+0x560],xmm0
    0x2a1fdaf: mov    QWORD PTR [rsp+0x570],0x0
    0x2a1fdbb: lea    rbx,[rip+0x3dcf90]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1fdc2: mov    rdi,rbx
    0x2a1fdc5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fdca: mov    rdi,rbp
    0x2a1fdcd: mov    rsi,rbx
    0x2a1fdd0: mov    rdx,rax
    0x2a1fdd3: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fdd8: mov    BYTE PTR [rsp+0x578],0x1
    0x2a1fde0: mov    DWORD PTR [rsp+0x57c],0x2
    0x2a1fdeb: pxor   xmm0,xmm0
    0x2a1fdef: movdqa XMMWORD PTR [rsp+0x270],xmm0
    0x2a1fdf8: mov    QWORD PTR [rsp+0x280],0x0
    0x2a1fe04: lea    rbx,[rip+0x53468b]        # 2f54496 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x1d6>
    0x2a1fe0b: mov    rdi,rbx
    0x2a1fe0e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fe13: lea    rdi,[rsp+0x270]
    0x2a1fe1b: mov    rsi,rbx
    0x2a1fe1e: mov    rdx,rax
    0x2a1fe21: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fe26: lea    rbx,[r13+0x28]
    0x2a1fe2a: mov    rdi,rsp
    0x2a1fe2d: lea    rsi,[rsp+0x270]
    0x2a1fe35: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1fe3a: mov    QWORD PTR [rsp+0x580],rax
    0x2a1fe42: mov    QWORD PTR [rsp+0x588],rbx
    0x2a1fe4a: lea    r15,[rsp+0x590]
    0x2a1fe52: pxor   xmm0,xmm0
    0x2a1fe56: movdqu XMMWORD PTR [rsp+0x590],xmm0
    0x2a1fe5f: mov    QWORD PTR [rsp+0x5a0],0x0
    0x2a1fe6b: lea    rbx,[rip+0x534624]        # 2f54496 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x1d6>
    0x2a1fe72: mov    rdi,rbx
    0x2a1fe75: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fe7a: mov    rdi,r15
    0x2a1fe7d: mov    rsi,rbx
    0x2a1fe80: mov    rdx,rax
    0x2a1fe83: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fe88: lea    r12,[rsp+0x5a8]
    0x2a1fe90: pxor   xmm0,xmm0
    0x2a1fe94: movdqu XMMWORD PTR [rsp+0x5a8],xmm0
    0x2a1fe9d: mov    QWORD PTR [rsp+0x5b8],0x0
    0x2a1fea9: lea    rbp,[rip+0x534608]        # 2f544b8 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x1f8>
    0x2a1feb0: mov    rdi,rbp
    0x2a1feb3: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1feb8: mov    rdi,r12
    0x2a1febb: mov    rsi,rbp
    0x2a1febe: mov    rdx,rax
    0x2a1fec1: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fec6: lea    rbp,[rsp+0x5c0]
    0x2a1fece: pxor   xmm0,xmm0
    0x2a1fed2: movdqu XMMWORD PTR [rsp+0x5c0],xmm0
    0x2a1fedb: mov    QWORD PTR [rsp+0x5d0],0x0
    0x2a1fee7: lea    rbx,[rip+0x3dce64]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a1feee: mov    rdi,rbx
    0x2a1fef1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1fef6: mov    rdi,rbp
    0x2a1fef9: mov    rsi,rbx
    0x2a1fefc: mov    rdx,rax
    0x2a1feff: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1ff04: mov    BYTE PTR [rsp+0x5d8],0x1
    0x2a1ff0c: mov    DWORD PTR [rsp+0x5dc],0x2
    0x2a1ff17: pxor   xmm0,xmm0
    0x2a1ff1b: movdqa XMMWORD PTR [rsp+0x250],xmm0
    0x2a1ff24: mov    QWORD PTR [rsp+0x260],0x0
    0x2a1ff30: lea    rbx,[rip+0x5345a6]        # 2f544dd <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x21d>
    0x2a1ff37: mov    rdi,rbx
    0x2a1ff3a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1ff3f: lea    rdi,[rsp+0x250]
    0x2a1ff47: mov    rsi,rbx
    0x2a1ff4a: mov    rdx,rax
    0x2a1ff4d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1ff52: lea    rbx,[r13+0x2c]
    0x2a1ff56: mov    rdi,rsp
    0x2a1ff59: lea    rsi,[rsp+0x250]
    0x2a1ff61: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a1ff66: mov    QWORD PTR [rsp+0x5e0],rax
    0x2a1ff6e: mov    QWORD PTR [rsp+0x5e8],rbx
    0x2a1ff76: lea    r15,[rsp+0x5f0]
    0x2a1ff7e: pxor   xmm0,xmm0
    0x2a1ff82: movdqu XMMWORD PTR [rsp+0x5f0],xmm0
    0x2a1ff8b: mov    QWORD PTR [rsp+0x600],0x0
    0x2a1ff97: lea    rbx,[rip+0x53453f]        # 2f544dd <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x21d>
    0x2a1ff9e: mov    rdi,rbx
    0x2a1ffa1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1ffa6: mov    rdi,r15
    0x2a1ffa9: mov    rsi,rbx
    0x2a1ffac: mov    rdx,rax
    0x2a1ffaf: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1ffb4: lea    r12,[rsp+0x608]
    0x2a1ffbc: pxor   xmm0,xmm0
    0x2a1ffc0: movdqu XMMWORD PTR [rsp+0x608],xmm0
    0x2a1ffc9: mov    QWORD PTR [rsp+0x618],0x0
    0x2a1ffd5: lea    rbp,[rip+0x53451f]        # 2f544fb <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x23b>
    0x2a1ffdc: mov    rdi,rbp
    0x2a1ffdf: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a1ffe4: mov    rdi,r12
    0x2a1ffe7: mov    rsi,rbp
    0x2a1ffea: mov    rdx,rax
    0x2a1ffed: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a1fff2: lea    rbp,[rsp+0x620]
    0x2a1fffa: pxor   xmm0,xmm0
    0x2a1fffe: movdqu XMMWORD PTR [rsp+0x620],xmm0
    0x2a20007: mov    QWORD PTR [rsp+0x630],0x0
    0x2a20013: lea    rbx,[rip+0x3dcd38]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a2001a: mov    rdi,rbx
    0x2a2001d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20022: mov    rdi,rbp
    0x2a20025: mov    rsi,rbx
    0x2a20028: mov    rdx,rax
    0x2a2002b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20030: mov    BYTE PTR [rsp+0x638],0x1
    0x2a20038: mov    DWORD PTR [rsp+0x63c],0x2
    0x2a20043: pxor   xmm0,xmm0
    0x2a20047: movdqa XMMWORD PTR [rsp+0x230],xmm0
    0x2a20050: mov    QWORD PTR [rsp+0x240],0x0
    0x2a2005c: lea    rbx,[rip+0x5344b9]        # 2f5451c <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x25c>
    0x2a20063: mov    rdi,rbx
    0x2a20066: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2006b: lea    rdi,[rsp+0x230]
    0x2a20073: mov    rsi,rbx
    0x2a20076: mov    rdx,rax
    0x2a20079: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2007e: lea    rbx,[r13+0x30]
    0x2a20082: mov    rdi,rsp
    0x2a20085: lea    rsi,[rsp+0x230]
    0x2a2008d: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20092: mov    QWORD PTR [rsp+0x640],rax
    0x2a2009a: mov    QWORD PTR [rsp+0x648],rbx
    0x2a200a2: lea    r15,[rsp+0x650]
    0x2a200aa: pxor   xmm0,xmm0
    0x2a200ae: movdqu XMMWORD PTR [rsp+0x650],xmm0
    0x2a200b7: mov    QWORD PTR [rsp+0x660],0x0
    0x2a200c3: lea    rbx,[rip+0x534452]        # 2f5451c <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x25c>
    0x2a200ca: mov    rdi,rbx
    0x2a200cd: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a200d2: mov    rdi,r15
    0x2a200d5: mov    rsi,rbx
    0x2a200d8: mov    rdx,rax
    0x2a200db: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a200e0: lea    r12,[rsp+0x668]
    0x2a200e8: pxor   xmm0,xmm0
    0x2a200ec: movdqu XMMWORD PTR [rsp+0x668],xmm0
    0x2a200f5: mov    QWORD PTR [rsp+0x678],0x0
    0x2a20101: lea    rbp,[rip+0x534437]        # 2f5453f <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x27f>
    0x2a20108: mov    rdi,rbp
    0x2a2010b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20110: mov    rdi,r12
    0x2a20113: mov    rsi,rbp
    0x2a20116: mov    rdx,rax
    0x2a20119: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2011e: lea    rbp,[rsp+0x680]
    0x2a20126: pxor   xmm0,xmm0
    0x2a2012a: movdqu XMMWORD PTR [rsp+0x680],xmm0
    0x2a20133: mov    QWORD PTR [rsp+0x690],0x0
    0x2a2013f: lea    rbx,[rip+0x3dcc0c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20146: mov    rdi,rbx
    0x2a20149: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2014e: mov    rdi,rbp
    0x2a20151: mov    rsi,rbx
    0x2a20154: mov    rdx,rax
    0x2a20157: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2015c: mov    BYTE PTR [rsp+0x698],0x1
    0x2a20164: mov    DWORD PTR [rsp+0x69c],0x2
    0x2a2016f: pxor   xmm0,xmm0
    0x2a20173: movdqa XMMWORD PTR [rsp+0x210],xmm0
    0x2a2017c: mov    QWORD PTR [rsp+0x220],0x0
    0x2a20188: lea    rbx,[rip+0x5343dc]        # 2f5456b <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x2ab>
    0x2a2018f: mov    rdi,rbx
    0x2a20192: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20197: lea    rdi,[rsp+0x210]
    0x2a2019f: mov    rsi,rbx
    0x2a201a2: mov    rdx,rax
    0x2a201a5: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a201aa: lea    rbx,[r13+0x34]
    0x2a201ae: mov    rdi,rsp
    0x2a201b1: lea    rsi,[rsp+0x210]
    0x2a201b9: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a201be: mov    QWORD PTR [rsp+0x6a0],rax
    0x2a201c6: mov    QWORD PTR [rsp+0x6a8],rbx
    0x2a201ce: lea    r15,[rsp+0x6b0]
    0x2a201d6: pxor   xmm0,xmm0
    0x2a201da: movdqu XMMWORD PTR [rsp+0x6b0],xmm0
    0x2a201e3: mov    QWORD PTR [rsp+0x6c0],0x0
    0x2a201ef: lea    rbx,[rip+0x534375]        # 2f5456b <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x2ab>
    0x2a201f6: mov    rdi,rbx
    0x2a201f9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a201fe: mov    rdi,r15
    0x2a20201: mov    rsi,rbx
    0x2a20204: mov    rdx,rax
    0x2a20207: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2020c: lea    r12,[rsp+0x6c8]
    0x2a20214: pxor   xmm0,xmm0
    0x2a20218: movdqu XMMWORD PTR [rsp+0x6c8],xmm0
    0x2a20221: mov    QWORD PTR [rsp+0x6d8],0x0
    0x2a2022d: lea    rbp,[rip+0x534357]        # 2f5458b <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x2cb>
    0x2a20234: mov    rdi,rbp
    0x2a20237: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2023c: mov    rdi,r12
    0x2a2023f: mov    rsi,rbp
    0x2a20242: mov    rdx,rax
    0x2a20245: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2024a: lea    rbp,[rsp+0x6e0]
    0x2a20252: pxor   xmm0,xmm0
    0x2a20256: movdqu XMMWORD PTR [rsp+0x6e0],xmm0
    0x2a2025f: mov    QWORD PTR [rsp+0x6f0],0x0
    0x2a2026b: lea    rbx,[rip+0x3dcae0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20272: mov    rdi,rbx
    0x2a20275: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2027a: mov    rdi,rbp
    0x2a2027d: mov    rsi,rbx
    0x2a20280: mov    rdx,rax
    0x2a20283: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20288: mov    BYTE PTR [rsp+0x6f8],0x1
    0x2a20290: mov    DWORD PTR [rsp+0x6fc],0x2
    0x2a2029b: pxor   xmm0,xmm0
    0x2a2029f: movdqa XMMWORD PTR [rsp+0x1f0],xmm0
    0x2a202a8: mov    QWORD PTR [rsp+0x200],0x0
    0x2a202b4: lea    rbx,[rip+0x5342f3]        # 2f545ae <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x2ee>
    0x2a202bb: mov    rdi,rbx
    0x2a202be: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a202c3: lea    rdi,[rsp+0x1f0]
    0x2a202cb: mov    rsi,rbx
    0x2a202ce: mov    rdx,rax
    0x2a202d1: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a202d6: lea    rbx,[r13+0x38]
    0x2a202da: mov    rdi,rsp
    0x2a202dd: lea    rsi,[rsp+0x1f0]
    0x2a202e5: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a202ea: mov    QWORD PTR [rsp+0x700],rax
    0x2a202f2: mov    QWORD PTR [rsp+0x708],rbx
    0x2a202fa: lea    r15,[rsp+0x710]
    0x2a20302: pxor   xmm0,xmm0
    0x2a20306: movdqu XMMWORD PTR [rsp+0x710],xmm0
    0x2a2030f: mov    QWORD PTR [rsp+0x720],0x0
    0x2a2031b: lea    rbx,[rip+0x53428c]        # 2f545ae <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x2ee>
    0x2a20322: mov    rdi,rbx
    0x2a20325: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2032a: mov    rdi,r15
    0x2a2032d: mov    rsi,rbx
    0x2a20330: mov    rdx,rax
    0x2a20333: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20338: lea    r12,[rsp+0x728]
    0x2a20340: pxor   xmm0,xmm0
    0x2a20344: movdqu XMMWORD PTR [rsp+0x728],xmm0
    0x2a2034d: mov    QWORD PTR [rsp+0x738],0x0
    0x2a20359: lea    rbp,[rip+0x534273]        # 2f545d3 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x313>
    0x2a20360: mov    rdi,rbp
    0x2a20363: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20368: mov    rdi,r12
    0x2a2036b: mov    rsi,rbp
    0x2a2036e: mov    rdx,rax
    0x2a20371: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20376: lea    rbp,[rsp+0x740]
    0x2a2037e: pxor   xmm0,xmm0
    0x2a20382: movdqu XMMWORD PTR [rsp+0x740],xmm0
    0x2a2038b: mov    QWORD PTR [rsp+0x750],0x0
    0x2a20397: lea    rbx,[rip+0x3dc9b4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a2039e: mov    rdi,rbx
    0x2a203a1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a203a6: mov    rdi,rbp
    0x2a203a9: mov    rsi,rbx
    0x2a203ac: mov    rdx,rax
    0x2a203af: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a203b4: mov    BYTE PTR [rsp+0x758],0x1
    0x2a203bc: mov    DWORD PTR [rsp+0x75c],0x2
    0x2a203c7: pxor   xmm0,xmm0
    0x2a203cb: movdqa XMMWORD PTR [rsp+0x1d0],xmm0
    0x2a203d4: mov    QWORD PTR [rsp+0x1e0],0x0
    0x2a203e0: lea    rbx,[rip+0x53420f]        # 2f545f6 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x336>
    0x2a203e7: mov    rdi,rbx
    0x2a203ea: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a203ef: lea    rdi,[rsp+0x1d0]
    0x2a203f7: mov    rsi,rbx
    0x2a203fa: mov    rdx,rax
    0x2a203fd: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20402: lea    rbx,[r13+0x3c]
    0x2a20406: mov    rdi,rsp
    0x2a20409: lea    rsi,[rsp+0x1d0]
    0x2a20411: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20416: mov    QWORD PTR [rsp+0x760],rax
    0x2a2041e: mov    QWORD PTR [rsp+0x768],rbx
    0x2a20426: lea    r15,[rsp+0x770]
    0x2a2042e: pxor   xmm0,xmm0
    0x2a20432: movdqu XMMWORD PTR [rsp+0x770],xmm0
    0x2a2043b: mov    QWORD PTR [rsp+0x780],0x0
    0x2a20447: lea    rbx,[rip+0x5341a8]        # 2f545f6 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x336>
    0x2a2044e: mov    rdi,rbx
    0x2a20451: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20456: mov    rdi,r15
    0x2a20459: mov    rsi,rbx
    0x2a2045c: mov    rdx,rax
    0x2a2045f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20464: lea    r12,[rsp+0x788]
    0x2a2046c: pxor   xmm0,xmm0
    0x2a20470: movdqu XMMWORD PTR [rsp+0x788],xmm0
    0x2a20479: mov    QWORD PTR [rsp+0x798],0x0
    0x2a20485: lea    rbp,[rip+0x534185]        # 2f54611 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x351>
    0x2a2048c: mov    rdi,rbp
    0x2a2048f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20494: mov    rdi,r12
    0x2a20497: mov    rsi,rbp
    0x2a2049a: mov    rdx,rax
    0x2a2049d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a204a2: lea    rbp,[rsp+0x7a0]
    0x2a204aa: pxor   xmm0,xmm0
    0x2a204ae: movdqu XMMWORD PTR [rsp+0x7a0],xmm0
    0x2a204b7: mov    QWORD PTR [rsp+0x7b0],0x0
    0x2a204c3: lea    rbx,[rip+0x3dc888]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a204ca: mov    rdi,rbx
    0x2a204cd: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a204d2: mov    rdi,rbp
    0x2a204d5: mov    rsi,rbx
    0x2a204d8: mov    rdx,rax
    0x2a204db: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a204e0: mov    BYTE PTR [rsp+0x7b8],0x0
    0x2a204e8: mov    DWORD PTR [rsp+0x7bc],0x2
    0x2a204f3: pxor   xmm0,xmm0
    0x2a204f7: movdqa XMMWORD PTR [rsp+0x1b0],xmm0
    0x2a20500: mov    QWORD PTR [rsp+0x1c0],0x0
    0x2a2050c: lea    rbx,[rip+0x534122]        # 2f54635 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x375>
    0x2a20513: mov    rdi,rbx
    0x2a20516: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2051b: lea    rdi,[rsp+0x1b0]
    0x2a20523: mov    rsi,rbx
    0x2a20526: mov    rdx,rax
    0x2a20529: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2052e: lea    rbx,[r13+0x40]
    0x2a20532: mov    rdi,rsp
    0x2a20535: lea    rsi,[rsp+0x1b0]
    0x2a2053d: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20542: mov    QWORD PTR [rsp+0x7c0],rax
    0x2a2054a: mov    QWORD PTR [rsp+0x7c8],rbx
    0x2a20552: lea    r15,[rsp+0x7d0]
    0x2a2055a: pxor   xmm0,xmm0
    0x2a2055e: movdqu XMMWORD PTR [rsp+0x7d0],xmm0
    0x2a20567: mov    QWORD PTR [rsp+0x7e0],0x0
    0x2a20573: lea    rbx,[rip+0x5340bb]        # 2f54635 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x375>
    0x2a2057a: mov    rdi,rbx
    0x2a2057d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20582: mov    rdi,r15
    0x2a20585: mov    rsi,rbx
    0x2a20588: mov    rdx,rax
    0x2a2058b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20590: lea    r12,[rsp+0x7e8]
    0x2a20598: pxor   xmm0,xmm0
    0x2a2059c: movdqu XMMWORD PTR [rsp+0x7e8],xmm0
    0x2a205a5: mov    QWORD PTR [rsp+0x7f8],0x0
    0x2a205b1: lea    rbp,[rip+0x534098]        # 2f54650 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x390>
    0x2a205b8: mov    rdi,rbp
    0x2a205bb: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a205c0: mov    rdi,r12
    0x2a205c3: mov    rsi,rbp
    0x2a205c6: mov    rdx,rax
    0x2a205c9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a205ce: lea    rbp,[rsp+0x800]
    0x2a205d6: pxor   xmm0,xmm0
    0x2a205da: movdqu XMMWORD PTR [rsp+0x800],xmm0
    0x2a205e3: mov    QWORD PTR [rsp+0x810],0x0
    0x2a205ef: lea    rbx,[rip+0x3dc75c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a205f6: mov    rdi,rbx
    0x2a205f9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a205fe: mov    rdi,rbp
    0x2a20601: mov    rsi,rbx
    0x2a20604: mov    rdx,rax
    0x2a20607: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2060c: mov    BYTE PTR [rsp+0x818],0x1
    0x2a20614: mov    DWORD PTR [rsp+0x81c],0x2
    0x2a2061f: pxor   xmm0,xmm0
    0x2a20623: movdqa XMMWORD PTR [rsp+0x190],xmm0
    0x2a2062c: mov    QWORD PTR [rsp+0x1a0],0x0
    0x2a20638: lea    rbx,[rip+0x53402e]        # 2f5466d <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x3ad>
    0x2a2063f: mov    rdi,rbx
    0x2a20642: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20647: lea    rdi,[rsp+0x190]
    0x2a2064f: mov    rsi,rbx
    0x2a20652: mov    rdx,rax
    0x2a20655: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2065a: lea    rbx,[r13+0x44]
    0x2a2065e: mov    rdi,rsp
    0x2a20661: lea    rsi,[rsp+0x190]
    0x2a20669: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a2066e: mov    QWORD PTR [rsp+0x820],rax
    0x2a20676: mov    QWORD PTR [rsp+0x828],rbx
    0x2a2067e: lea    r15,[rsp+0x830]
    0x2a20686: pxor   xmm0,xmm0
    0x2a2068a: movdqu XMMWORD PTR [rsp+0x830],xmm0
    0x2a20693: mov    QWORD PTR [rsp+0x840],0x0
    0x2a2069f: lea    rbx,[rip+0x533fc7]        # 2f5466d <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x3ad>
    0x2a206a6: mov    rdi,rbx
    0x2a206a9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a206ae: mov    rdi,r15
    0x2a206b1: mov    rsi,rbx
    0x2a206b4: mov    rdx,rax
    0x2a206b7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a206bc: lea    r12,[rsp+0x848]
    0x2a206c4: pxor   xmm0,xmm0
    0x2a206c8: movdqu XMMWORD PTR [rsp+0x848],xmm0
    0x2a206d1: mov    QWORD PTR [rsp+0x858],0x0
    0x2a206dd: lea    rbp,[rip+0x533fab]        # 2f5468f <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x3cf>
    0x2a206e4: mov    rdi,rbp
    0x2a206e7: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a206ec: mov    rdi,r12
    0x2a206ef: mov    rsi,rbp
    0x2a206f2: mov    rdx,rax
    0x2a206f5: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a206fa: lea    rbp,[rsp+0x860]
    0x2a20702: pxor   xmm0,xmm0
    0x2a20706: movdqu XMMWORD PTR [rsp+0x860],xmm0
    0x2a2070f: mov    QWORD PTR [rsp+0x870],0x0
    0x2a2071b: lea    rbx,[rip+0x3dc630]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20722: mov    rdi,rbx
    0x2a20725: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2072a: mov    rdi,rbp
    0x2a2072d: mov    rsi,rbx
    0x2a20730: mov    rdx,rax
    0x2a20733: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20738: mov    BYTE PTR [rsp+0x878],0x1
    0x2a20740: mov    DWORD PTR [rsp+0x87c],0x2
    0x2a2074b: pxor   xmm0,xmm0
    0x2a2074f: movdqa XMMWORD PTR [rsp+0x170],xmm0
    0x2a20758: mov    QWORD PTR [rsp+0x180],0x0
    0x2a20764: lea    rbx,[rip+0x533f46]        # 2f546b1 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x3f1>
    0x2a2076b: mov    rdi,rbx
    0x2a2076e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20773: lea    rdi,[rsp+0x170]
    0x2a2077b: mov    rsi,rbx
    0x2a2077e: mov    rdx,rax
    0x2a20781: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20786: lea    rbx,[r13+0x48]
    0x2a2078a: mov    rdi,rsp
    0x2a2078d: lea    rsi,[rsp+0x170]
    0x2a20795: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a2079a: mov    QWORD PTR [rsp+0x880],rax
    0x2a207a2: mov    QWORD PTR [rsp+0x888],rbx
    0x2a207aa: lea    r15,[rsp+0x890]
    0x2a207b2: pxor   xmm0,xmm0
    0x2a207b6: movdqu XMMWORD PTR [rsp+0x890],xmm0
    0x2a207bf: mov    QWORD PTR [rsp+0x8a0],0x0
    0x2a207cb: lea    rbx,[rip+0x533edf]        # 2f546b1 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x3f1>
    0x2a207d2: mov    rdi,rbx
    0x2a207d5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a207da: mov    rdi,r15
    0x2a207dd: mov    rsi,rbx
    0x2a207e0: mov    rdx,rax
    0x2a207e3: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a207e8: lea    r12,[rsp+0x8a8]
    0x2a207f0: pxor   xmm0,xmm0
    0x2a207f4: movdqu XMMWORD PTR [rsp+0x8a8],xmm0
    0x2a207fd: mov    QWORD PTR [rsp+0x8b8],0x0
    0x2a20809: lea    rbp,[rip+0x533ec9]        # 2f546d9 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x419>
    0x2a20810: mov    rdi,rbp
    0x2a20813: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20818: mov    rdi,r12
    0x2a2081b: mov    rsi,rbp
    0x2a2081e: mov    rdx,rax
    0x2a20821: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20826: lea    rbp,[rsp+0x8c0]
    0x2a2082e: pxor   xmm0,xmm0
    0x2a20832: movdqu XMMWORD PTR [rsp+0x8c0],xmm0
    0x2a2083b: mov    QWORD PTR [rsp+0x8d0],0x0
    0x2a20847: lea    rbx,[rip+0x3dc504]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a2084e: mov    rdi,rbx
    0x2a20851: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20856: mov    rdi,rbp
    0x2a20859: mov    rsi,rbx
    0x2a2085c: mov    rdx,rax
    0x2a2085f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20864: mov    BYTE PTR [rsp+0x8d8],0x1
    0x2a2086c: mov    DWORD PTR [rsp+0x8dc],0x2
    0x2a20877: pxor   xmm0,xmm0
    0x2a2087b: movdqa XMMWORD PTR [rsp+0x150],xmm0
    0x2a20884: mov    QWORD PTR [rsp+0x160],0x0
    0x2a20890: lea    rbx,[rip+0x533e62]        # 2f546f9 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x439>
    0x2a20897: mov    rdi,rbx
    0x2a2089a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2089f: lea    rdi,[rsp+0x150]
    0x2a208a7: mov    rsi,rbx
    0x2a208aa: mov    rdx,rax
    0x2a208ad: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a208b2: lea    rbx,[r13+0x4c]
    0x2a208b6: mov    rdi,rsp
    0x2a208b9: lea    rsi,[rsp+0x150]
    0x2a208c1: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a208c6: mov    QWORD PTR [rsp+0x8e0],rax
    0x2a208ce: mov    QWORD PTR [rsp+0x8e8],rbx
    0x2a208d6: lea    r15,[rsp+0x8f0]
    0x2a208de: pxor   xmm0,xmm0
    0x2a208e2: movdqu XMMWORD PTR [rsp+0x8f0],xmm0
    0x2a208eb: mov    QWORD PTR [rsp+0x900],0x0
    0x2a208f7: lea    rbx,[rip+0x533dfb]        # 2f546f9 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x439>
    0x2a208fe: mov    rdi,rbx
    0x2a20901: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20906: mov    rdi,r15
    0x2a20909: mov    rsi,rbx
    0x2a2090c: mov    rdx,rax
    0x2a2090f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20914: lea    r12,[rsp+0x908]
    0x2a2091c: pxor   xmm0,xmm0
    0x2a20920: movdqu XMMWORD PTR [rsp+0x908],xmm0
    0x2a20929: mov    QWORD PTR [rsp+0x918],0x0
    0x2a20935: lea    rbp,[rip+0x533de1]        # 2f5471d <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x45d>
    0x2a2093c: mov    rdi,rbp
    0x2a2093f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20944: mov    rdi,r12
    0x2a20947: mov    rsi,rbp
    0x2a2094a: mov    rdx,rax
    0x2a2094d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20952: lea    rbp,[rsp+0x920]
    0x2a2095a: pxor   xmm0,xmm0
    0x2a2095e: movdqu XMMWORD PTR [rsp+0x920],xmm0
    0x2a20967: mov    QWORD PTR [rsp+0x930],0x0
    0x2a20973: lea    rbx,[rip+0x3dc3d8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a2097a: mov    rdi,rbx
    0x2a2097d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20982: mov    rdi,rbp
    0x2a20985: mov    rsi,rbx
    0x2a20988: mov    rdx,rax
    0x2a2098b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20990: mov    BYTE PTR [rsp+0x938],0x1
    0x2a20998: mov    DWORD PTR [rsp+0x93c],0x2
    0x2a209a3: pxor   xmm0,xmm0
    0x2a209a7: movdqa XMMWORD PTR [rsp+0x130],xmm0
    0x2a209b0: mov    QWORD PTR [rsp+0x140],0x0
    0x2a209bc: lea    rbx,[rip+0x533d87]        # 2f5474a <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x48a>
    0x2a209c3: mov    rdi,rbx
    0x2a209c6: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a209cb: lea    rdi,[rsp+0x130]
    0x2a209d3: mov    rsi,rbx
    0x2a209d6: mov    rdx,rax
    0x2a209d9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a209de: lea    rbx,[r13+0x50]
    0x2a209e2: mov    rdi,rsp
    0x2a209e5: lea    rsi,[rsp+0x130]
    0x2a209ed: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a209f2: mov    QWORD PTR [rsp+0x940],rax
    0x2a209fa: mov    QWORD PTR [rsp+0x948],rbx
    0x2a20a02: lea    r15,[rsp+0x950]
    0x2a20a0a: pxor   xmm0,xmm0
    0x2a20a0e: movdqu XMMWORD PTR [rsp+0x950],xmm0
    0x2a20a17: mov    QWORD PTR [rsp+0x960],0x0
    0x2a20a23: lea    rbx,[rip+0x533d20]        # 2f5474a <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x48a>
    0x2a20a2a: mov    rdi,rbx
    0x2a20a2d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20a32: mov    rdi,r15
    0x2a20a35: mov    rsi,rbx
    0x2a20a38: mov    rdx,rax
    0x2a20a3b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20a40: lea    r12,[rsp+0x968]
    0x2a20a48: pxor   xmm0,xmm0
    0x2a20a4c: movdqu XMMWORD PTR [rsp+0x968],xmm0
    0x2a20a55: mov    QWORD PTR [rsp+0x978],0x0
    0x2a20a61: lea    rbp,[rip+0x533d06]        # 2f5476e <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x4ae>
    0x2a20a68: mov    rdi,rbp
    0x2a20a6b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20a70: mov    rdi,r12
    0x2a20a73: mov    rsi,rbp
    0x2a20a76: mov    rdx,rax
    0x2a20a79: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20a7e: lea    rbp,[rsp+0x980]
    0x2a20a86: pxor   xmm0,xmm0
    0x2a20a8a: movdqu XMMWORD PTR [rsp+0x980],xmm0
    0x2a20a93: mov    QWORD PTR [rsp+0x990],0x0
    0x2a20a9f: lea    rbx,[rip+0x3dc2ac]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20aa6: mov    rdi,rbx
    0x2a20aa9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20aae: mov    rdi,rbp
    0x2a20ab1: mov    rsi,rbx
    0x2a20ab4: mov    rdx,rax
    0x2a20ab7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20abc: mov    BYTE PTR [rsp+0x998],0x0
    0x2a20ac4: mov    DWORD PTR [rsp+0x99c],0x2
    0x2a20acf: pxor   xmm0,xmm0
    0x2a20ad3: movdqa XMMWORD PTR [rsp+0x110],xmm0
    0x2a20adc: mov    QWORD PTR [rsp+0x120],0x0
    0x2a20ae8: lea    rbx,[rip+0x533cac]        # 2f5479b <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x4db>
    0x2a20aef: mov    rdi,rbx
    0x2a20af2: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20af7: lea    rdi,[rsp+0x110]
    0x2a20aff: mov    rsi,rbx
    0x2a20b02: mov    rdx,rax
    0x2a20b05: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20b0a: lea    rbx,[r13+0x54]
    0x2a20b0e: mov    rdi,rsp
    0x2a20b11: lea    rsi,[rsp+0x110]
    0x2a20b19: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20b1e: mov    QWORD PTR [rsp+0x9a0],rax
    0x2a20b26: mov    QWORD PTR [rsp+0x9a8],rbx
    0x2a20b2e: lea    r15,[rsp+0x9b0]
    0x2a20b36: pxor   xmm0,xmm0
    0x2a20b3a: movdqu XMMWORD PTR [rsp+0x9b0],xmm0
    0x2a20b43: mov    QWORD PTR [rsp+0x9c0],0x0
    0x2a20b4f: lea    rbx,[rip+0x533c45]        # 2f5479b <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x4db>
    0x2a20b56: mov    rdi,rbx
    0x2a20b59: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20b5e: mov    rdi,r15
    0x2a20b61: mov    rsi,rbx
    0x2a20b64: mov    rdx,rax
    0x2a20b67: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20b6c: lea    r12,[rsp+0x9c8]
    0x2a20b74: pxor   xmm0,xmm0
    0x2a20b78: movdqu XMMWORD PTR [rsp+0x9c8],xmm0
    0x2a20b81: mov    QWORD PTR [rsp+0x9d8],0x0
    0x2a20b8d: lea    rbp,[rip+0x533c27]        # 2f547bb <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x4fb>
    0x2a20b94: mov    rdi,rbp
    0x2a20b97: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20b9c: mov    rdi,r12
    0x2a20b9f: mov    rsi,rbp
    0x2a20ba2: mov    rdx,rax
    0x2a20ba5: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20baa: lea    rbp,[rsp+0x9e0]
    0x2a20bb2: pxor   xmm0,xmm0
    0x2a20bb6: movdqu XMMWORD PTR [rsp+0x9e0],xmm0
    0x2a20bbf: mov    QWORD PTR [rsp+0x9f0],0x0
    0x2a20bcb: lea    rbx,[rip+0x3dc180]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20bd2: mov    rdi,rbx
    0x2a20bd5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20bda: mov    rdi,rbp
    0x2a20bdd: mov    rsi,rbx
    0x2a20be0: mov    rdx,rax
    0x2a20be3: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20be8: mov    BYTE PTR [rsp+0x9f8],0x1
    0x2a20bf0: mov    DWORD PTR [rsp+0x9fc],0x2
    0x2a20bfb: pxor   xmm0,xmm0
    0x2a20bff: movdqa XMMWORD PTR [rsp+0xf0],xmm0
    0x2a20c08: mov    QWORD PTR [rsp+0x100],0x0
    0x2a20c14: lea    rbx,[rip+0x533bc2]        # 2f547dd <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x51d>
    0x2a20c1b: mov    rdi,rbx
    0x2a20c1e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20c23: lea    rdi,[rsp+0xf0]
    0x2a20c2b: mov    rsi,rbx
    0x2a20c2e: mov    rdx,rax
    0x2a20c31: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20c36: lea    rbx,[r13+0x58]
    0x2a20c3a: mov    rdi,rsp
    0x2a20c3d: lea    rsi,[rsp+0xf0]
    0x2a20c45: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20c4a: mov    QWORD PTR [rsp+0xa00],rax
    0x2a20c52: mov    QWORD PTR [rsp+0xa08],rbx
    0x2a20c5a: lea    r15,[rsp+0xa10]
    0x2a20c62: pxor   xmm0,xmm0
    0x2a20c66: movdqu XMMWORD PTR [rsp+0xa10],xmm0
    0x2a20c6f: mov    QWORD PTR [rsp+0xa20],0x0
    0x2a20c7b: lea    rbx,[rip+0x533b5b]        # 2f547dd <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x51d>
    0x2a20c82: mov    rdi,rbx
    0x2a20c85: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20c8a: mov    rdi,r15
    0x2a20c8d: mov    rsi,rbx
    0x2a20c90: mov    rdx,rax
    0x2a20c93: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20c98: lea    r12,[rsp+0xa28]
    0x2a20ca0: pxor   xmm0,xmm0
    0x2a20ca4: movdqu XMMWORD PTR [rsp+0xa28],xmm0
    0x2a20cad: mov    QWORD PTR [rsp+0xa38],0x0
    0x2a20cb9: lea    rbp,[rip+0x533b38]        # 2f547f8 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x538>
    0x2a20cc0: mov    rdi,rbp
    0x2a20cc3: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20cc8: mov    rdi,r12
    0x2a20ccb: mov    rsi,rbp
    0x2a20cce: mov    rdx,rax
    0x2a20cd1: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20cd6: lea    rbp,[rsp+0xa40]
    0x2a20cde: pxor   xmm0,xmm0
    0x2a20ce2: movdqu XMMWORD PTR [rsp+0xa40],xmm0
    0x2a20ceb: mov    QWORD PTR [rsp+0xa50],0x0
    0x2a20cf7: lea    rbx,[rip+0x3dc054]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20cfe: mov    rdi,rbx
    0x2a20d01: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20d06: mov    rdi,rbp
    0x2a20d09: mov    rsi,rbx
    0x2a20d0c: mov    rdx,rax
    0x2a20d0f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20d14: mov    BYTE PTR [rsp+0xa58],0x1
    0x2a20d1c: mov    DWORD PTR [rsp+0xa5c],0x1
    0x2a20d27: pxor   xmm0,xmm0
    0x2a20d2b: movdqa XMMWORD PTR [rsp+0xd0],xmm0
    0x2a20d34: mov    QWORD PTR [rsp+0xe0],0x0
    0x2a20d40: lea    rbx,[rip+0x533acc]        # 2f54813 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x553>
    0x2a20d47: mov    rdi,rbx
    0x2a20d4a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20d4f: lea    rdi,[rsp+0xd0]
    0x2a20d57: mov    rsi,rbx
    0x2a20d5a: mov    rdx,rax
    0x2a20d5d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20d62: lea    rbx,[r13+0x5c]
    0x2a20d66: mov    rdi,rsp
    0x2a20d69: lea    rsi,[rsp+0xd0]
    0x2a20d71: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20d76: mov    QWORD PTR [rsp+0xa60],rax
    0x2a20d7e: mov    QWORD PTR [rsp+0xa68],rbx
    0x2a20d86: lea    r15,[rsp+0xa70]
    0x2a20d8e: pxor   xmm0,xmm0
    0x2a20d92: movdqu XMMWORD PTR [rsp+0xa70],xmm0
    0x2a20d9b: mov    QWORD PTR [rsp+0xa80],0x0
    0x2a20da7: lea    rbx,[rip+0x533a65]        # 2f54813 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x553>
    0x2a20dae: mov    rdi,rbx
    0x2a20db1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20db6: mov    rdi,r15
    0x2a20db9: mov    rsi,rbx
    0x2a20dbc: mov    rdx,rax
    0x2a20dbf: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20dc4: lea    r12,[rsp+0xa88]
    0x2a20dcc: pxor   xmm0,xmm0
    0x2a20dd0: movdqu XMMWORD PTR [rsp+0xa88],xmm0
    0x2a20dd9: mov    QWORD PTR [rsp+0xa98],0x0
    0x2a20de5: lea    rbp,[rip+0x533a44]        # 2f54830 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x570>
    0x2a20dec: mov    rdi,rbp
    0x2a20def: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20df4: mov    rdi,r12
    0x2a20df7: mov    rsi,rbp
    0x2a20dfa: mov    rdx,rax
    0x2a20dfd: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20e02: lea    rbp,[rsp+0xaa0]
    0x2a20e0a: pxor   xmm0,xmm0
    0x2a20e0e: movdqu XMMWORD PTR [rsp+0xaa0],xmm0
    0x2a20e17: mov    QWORD PTR [rsp+0xab0],0x0
    0x2a20e23: lea    rbx,[rip+0x3dbf28]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20e2a: mov    rdi,rbx
    0x2a20e2d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20e32: mov    rdi,rbp
    0x2a20e35: mov    rsi,rbx
    0x2a20e38: mov    rdx,rax
    0x2a20e3b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20e40: mov    BYTE PTR [rsp+0xab8],0x1
    0x2a20e48: mov    DWORD PTR [rsp+0xabc],0x1
    0x2a20e53: pxor   xmm0,xmm0
    0x2a20e57: movdqa XMMWORD PTR [rsp+0xb0],xmm0
    0x2a20e60: mov    QWORD PTR [rsp+0xc0],0x0
    0x2a20e6c: lea    rbx,[rip+0x5339da]        # 2f5484d <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x58d>
    0x2a20e73: mov    rdi,rbx
    0x2a20e76: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20e7b: lea    rdi,[rsp+0xb0]
    0x2a20e83: mov    rsi,rbx
    0x2a20e86: mov    rdx,rax
    0x2a20e89: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20e8e: lea    rbx,[r13+0x60]
    0x2a20e92: mov    rdi,rsp
    0x2a20e95: lea    rsi,[rsp+0xb0]
    0x2a20e9d: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20ea2: mov    QWORD PTR [rsp+0xac0],rax
    0x2a20eaa: mov    QWORD PTR [rsp+0xac8],rbx
    0x2a20eb2: lea    r15,[rsp+0xad0]
    0x2a20eba: pxor   xmm0,xmm0
    0x2a20ebe: movdqu XMMWORD PTR [rsp+0xad0],xmm0
    0x2a20ec7: mov    QWORD PTR [rsp+0xae0],0x0
    0x2a20ed3: lea    rbx,[rip+0x533973]        # 2f5484d <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x58d>
    0x2a20eda: mov    rdi,rbx
    0x2a20edd: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20ee2: mov    rdi,r15
    0x2a20ee5: mov    rsi,rbx
    0x2a20ee8: mov    rdx,rax
    0x2a20eeb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20ef0: lea    r12,[rsp+0xae8]
    0x2a20ef8: pxor   xmm0,xmm0
    0x2a20efc: movdqu XMMWORD PTR [rsp+0xae8],xmm0
    0x2a20f05: mov    QWORD PTR [rsp+0xaf8],0x0
    0x2a20f11: lea    rbp,[rip+0x533950]        # 2f54868 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5a8>
    0x2a20f18: mov    rdi,rbp
    0x2a20f1b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20f20: mov    rdi,r12
    0x2a20f23: mov    rsi,rbp
    0x2a20f26: mov    rdx,rax
    0x2a20f29: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20f2e: lea    rbp,[rsp+0xb00]
    0x2a20f36: pxor   xmm0,xmm0
    0x2a20f3a: movdqu XMMWORD PTR [rsp+0xb00],xmm0
    0x2a20f43: mov    QWORD PTR [rsp+0xb10],0x0
    0x2a20f4f: lea    rbx,[rip+0x3dbdfc]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a20f56: mov    rdi,rbx
    0x2a20f59: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20f5e: mov    rdi,rbp
    0x2a20f61: mov    rsi,rbx
    0x2a20f64: mov    rdx,rax
    0x2a20f67: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20f6c: mov    BYTE PTR [rsp+0xb18],0x1
    0x2a20f74: mov    DWORD PTR [rsp+0xb1c],0x1
    0x2a20f7f: pxor   xmm0,xmm0
    0x2a20f83: movdqa XMMWORD PTR [rsp+0x90],xmm0
    0x2a20f8c: mov    QWORD PTR [rsp+0xa0],0x0
    0x2a20f98: lea    rbx,[rip+0x5338e4]        # 2f54883 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5c3>
    0x2a20f9f: mov    rdi,rbx
    0x2a20fa2: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a20fa7: lea    rdi,[rsp+0x90]
    0x2a20faf: mov    rsi,rbx
    0x2a20fb2: mov    rdx,rax
    0x2a20fb5: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a20fba: lea    rbx,[r13+0x64]
    0x2a20fbe: mov    rdi,rsp
    0x2a20fc1: lea    rsi,[rsp+0x90]
    0x2a20fc9: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a20fce: mov    QWORD PTR [rsp+0xb20],rax
    0x2a20fd6: mov    QWORD PTR [rsp+0xb28],rbx
    0x2a20fde: lea    r15,[rsp+0xb30]
    0x2a20fe6: pxor   xmm0,xmm0
    0x2a20fea: movdqu XMMWORD PTR [rsp+0xb30],xmm0
    0x2a20ff3: mov    QWORD PTR [rsp+0xb40],0x0
    0x2a20fff: lea    rbx,[rip+0x53387d]        # 2f54883 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5c3>
    0x2a21006: mov    rdi,rbx
    0x2a21009: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2100e: mov    rdi,r15
    0x2a21011: mov    rsi,rbx
    0x2a21014: mov    rdx,rax
    0x2a21017: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2101c: lea    r12,[rsp+0xb48]
    0x2a21024: pxor   xmm0,xmm0
    0x2a21028: movdqu XMMWORD PTR [rsp+0xb48],xmm0
    0x2a21031: mov    QWORD PTR [rsp+0xb58],0x0
    0x2a2103d: lea    rbp,[rip+0x533856]        # 2f5489a <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5da>
    0x2a21044: mov    rdi,rbp
    0x2a21047: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2104c: mov    rdi,r12
    0x2a2104f: mov    rsi,rbp
    0x2a21052: mov    rdx,rax
    0x2a21055: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2105a: lea    rbp,[rsp+0xb60]
    0x2a21062: pxor   xmm0,xmm0
    0x2a21066: movdqu XMMWORD PTR [rsp+0xb60],xmm0
    0x2a2106f: mov    QWORD PTR [rsp+0xb70],0x0
    0x2a2107b: lea    rbx,[rip+0x3dbcd0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a21082: mov    rdi,rbx
    0x2a21085: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2108a: mov    rdi,rbp
    0x2a2108d: mov    rsi,rbx
    0x2a21090: mov    rdx,rax
    0x2a21093: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a21098: mov    BYTE PTR [rsp+0xb78],0x1
    0x2a210a0: mov    DWORD PTR [rsp+0xb7c],0x1
    0x2a210ab: pxor   xmm0,xmm0
    0x2a210af: movdqa XMMWORD PTR [rsp+0x70],xmm0
    0x2a210b5: mov    QWORD PTR [rsp+0x80],0x0
    0x2a210c1: lea    rbx,[rip+0x5337f0]        # 2f548b8 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5f8>
    0x2a210c8: mov    rdi,rbx
    0x2a210cb: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a210d0: lea    rdi,[rsp+0x70]
    0x2a210d5: mov    rsi,rbx
    0x2a210d8: mov    rdx,rax
    0x2a210db: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a210e0: lea    rbx,[r13+0x68]
    0x2a210e4: mov    rdi,rsp
    0x2a210e7: lea    rsi,[rsp+0x70]
    0x2a210ec: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a210f1: mov    QWORD PTR [rsp+0xb80],rax
    0x2a210f9: mov    QWORD PTR [rsp+0xb88],rbx
    0x2a21101: lea    r15,[rsp+0xb90]
    0x2a21109: pxor   xmm0,xmm0
    0x2a2110d: movdqu XMMWORD PTR [rsp+0xb90],xmm0
    0x2a21116: mov    QWORD PTR [rsp+0xba0],0x0
    0x2a21122: lea    rbx,[rip+0x53378f]        # 2f548b8 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x5f8>
    0x2a21129: mov    rdi,rbx
    0x2a2112c: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a21131: mov    rdi,r15
    0x2a21134: mov    rsi,rbx
    0x2a21137: mov    rdx,rax
    0x2a2113a: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2113f: lea    r12,[rsp+0xba8]
    0x2a21147: pxor   xmm0,xmm0
    0x2a2114b: movdqu XMMWORD PTR [rsp+0xba8],xmm0
    0x2a21154: mov    QWORD PTR [rsp+0xbb8],0x0
    0x2a21160: lea    rbp,[rip+0x533769]        # 2f548d0 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x610>
    0x2a21167: mov    rdi,rbp
    0x2a2116a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2116f: mov    rdi,r12
    0x2a21172: mov    rsi,rbp
    0x2a21175: mov    rdx,rax
    0x2a21178: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2117d: lea    rbp,[rsp+0xbc0]
    0x2a21185: pxor   xmm0,xmm0
    0x2a21189: movdqu XMMWORD PTR [rsp+0xbc0],xmm0
    0x2a21192: mov    QWORD PTR [rsp+0xbd0],0x0
    0x2a2119e: lea    rbx,[rip+0x3dbbad]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a211a5: mov    rdi,rbx
    0x2a211a8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a211ad: mov    rdi,rbp
    0x2a211b0: mov    rsi,rbx
    0x2a211b3: mov    rdx,rax
    0x2a211b6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a211bb: mov    BYTE PTR [rsp+0xbd8],0x1
    0x2a211c3: mov    DWORD PTR [rsp+0xbdc],0x2
    0x2a211ce: pxor   xmm0,xmm0
    0x2a211d2: movdqa XMMWORD PTR [rsp+0x50],xmm0
    0x2a211d8: mov    QWORD PTR [rsp+0x60],0x0
    0x2a211e1: lea    rbx,[rip+0x533709]        # 2f548f1 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x631>
    0x2a211e8: mov    rdi,rbx
    0x2a211eb: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a211f0: lea    rdi,[rsp+0x50]
    0x2a211f5: mov    rsi,rbx
    0x2a211f8: mov    rdx,rax
    0x2a211fb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a21200: lea    rbx,[r13+0x6c]
    0x2a21204: mov    rdi,rsp
    0x2a21207: lea    rsi,[rsp+0x50]
    0x2a2120c: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a21211: mov    QWORD PTR [rsp+0xbe0],rax
    0x2a21219: mov    QWORD PTR [rsp+0xbe8],rbx
    0x2a21221: lea    r15,[rsp+0xbf0]
    0x2a21229: pxor   xmm0,xmm0
    0x2a2122d: movdqu XMMWORD PTR [rsp+0xbf0],xmm0
    0x2a21236: mov    QWORD PTR [rsp+0xc00],0x0
    0x2a21242: lea    rbx,[rip+0x5336a8]        # 2f548f1 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x631>
    0x2a21249: mov    rdi,rbx
    0x2a2124c: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a21251: mov    rdi,r15
    0x2a21254: mov    rsi,rbx
    0x2a21257: mov    rdx,rax
    0x2a2125a: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2125f: lea    r12,[rsp+0xc08]
    0x2a21267: pxor   xmm0,xmm0
    0x2a2126b: movdqu XMMWORD PTR [rsp+0xc08],xmm0
    0x2a21274: mov    QWORD PTR [rsp+0xc18],0x0
    0x2a21280: lea    rbp,[rip+0x533687]        # 2f5490e <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x64e>
    0x2a21287: mov    rdi,rbp
    0x2a2128a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a2128f: mov    rdi,r12
    0x2a21292: mov    rsi,rbp
    0x2a21295: mov    rdx,rax
    0x2a21298: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2129d: lea    rbp,[rsp+0xc20]
    0x2a212a5: pxor   xmm0,xmm0
    0x2a212a9: movdqu XMMWORD PTR [rsp+0xc20],xmm0
    0x2a212b2: mov    QWORD PTR [rsp+0xc30],0x0
    0x2a212be: lea    rbx,[rip+0x3dba8d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a212c5: mov    rdi,rbx
    0x2a212c8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a212cd: mov    rdi,rbp
    0x2a212d0: mov    rsi,rbx
    0x2a212d3: mov    rdx,rax
    0x2a212d6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a212db: lea    rbx,[rsp+0x340]
    0x2a212e3: mov    BYTE PTR [rsp+0xc38],0x1
    0x2a212eb: mov    DWORD PTR [rsp+0xc3c],0x2
    0x2a212f6: lea    r15,[rsp+0x38]
    0x2a212fb: lea    rsi,[rsp+0x8]
    0x2a21300: mov    rdi,r15
    0x2a21303: call   1e48dd0 <std::__1::__tree<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__map_value_compare<unsigned long, std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::less<unsigned long>, true>, std::__1::allocator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > > >::__tree(std::__1::__map_value_compare<unsigned long, std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::less<unsigned long>, true> const&)@plt>
    0x2a21308: lea    r12,[rsp+0x40]
    0x2a2130d: mov    ebp,0x900
    0x2a21312: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a21320: mov    rdi,r15
    0x2a21323: mov    rsi,r12
    0x2a21326: mov    rdx,rbx
    0x2a21329: mov    rcx,rbx
    0x2a2132c: call   1ef4d10 <std::__1::__tree_iterator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__tree_node<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, void*>*, long> std::__1::__tree<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__map_value_compare<unsigned long, std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::less<unsigned long>, true>, std::__1::allocator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > > >::__emplace_hint_unique_key_args<unsigned long, std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > const&>(std::__1::__tree_const_iterator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__tree_node<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, void*>*, long>, unsigned long const&, std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > const&)@plt>
    0x2a21331: add    rbx,0x60
    0x2a21335: add    rbp,0xffffffffffffffa0
    0x2a21339: jne    2a21320
    0x2a2133b: lea    rbx,[rsp+0xbe0]
    0x2a21343: mov    rbp,0xfffffffffffff700
    0x2a2134a: nop    WORD PTR [rax+rax*1+0x0]
    0x2a21350: mov    rdi,rbx
    0x2a21353: call   1f97890 <std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >::~pair()@plt>
    0x2a21358: add    rbx,0xffffffffffffffa0
    0x2a2135c: add    rbp,0x60
    0x2a21360: jne    2a21350
    0x2a21362: lea    rdi,[rsp+0x50]
    0x2a21367: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2136c: lea    rdi,[rsp+0x70]
    0x2a21371: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21376: lea    rdi,[rsp+0x90]
    0x2a2137e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21383: lea    rdi,[rsp+0xb0]
    0x2a2138b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21390: lea    rdi,[rsp+0xd0]
    0x2a21398: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2139d: lea    rdi,[rsp+0xf0]
    0x2a213a5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213aa: lea    rdi,[rsp+0x110]
    0x2a213b2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213b7: lea    rdi,[rsp+0x130]
    0x2a213bf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213c4: lea    rdi,[rsp+0x150]
    0x2a213cc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213d1: lea    rdi,[rsp+0x170]
    0x2a213d9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213de: lea    rdi,[rsp+0x190]
    0x2a213e6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213eb: lea    rdi,[rsp+0x1b0]
    0x2a213f3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a213f8: lea    rdi,[rsp+0x1d0]
    0x2a21400: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21405: lea    rdi,[rsp+0x1f0]
    0x2a2140d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21412: lea    rdi,[rsp+0x210]
    0x2a2141a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2141f: lea    rdi,[rsp+0x230]
    0x2a21427: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2142c: lea    rdi,[rsp+0x250]
    0x2a21434: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21439: lea    rdi,[rsp+0x270]
    0x2a21441: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21446: lea    rdi,[rsp+0x290]
    0x2a2144e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21453: lea    rdi,[rsp+0x2b0]
    0x2a2145b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21460: lea    rdi,[rsp+0x2d0]
    0x2a21468: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2146d: lea    rdi,[rsp+0x2f0]
    0x2a21475: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2147a: lea    rdi,[rsp+0x310]
    0x2a21482: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21487: lea    rdi,[rsp+0x10]
    0x2a2148c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21491: test   r14b,r14b
    0x2a21494: jne    2a215cf
    0x2a2149a: lea    rdi,[r13+0x178]
    0x2a214a1: mov    QWORD PTR [rsp+0x30],rdi
    0x2a214a6: call   1e3b830 <GameCore::Shared::GameSummaryRepository::GetDataSetCount() const@plt>
    0x2a214ab: mov    r15d,eax
    0x2a214ae: test   r15d,r15d
    0x2a214b1: je     2a215cf
    0x2a214b7: xor    r14d,r14d
    0x2a214ba: lea    rbx,[rsp+0x340]
    0x2a214c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a214d0: mov    rdi,QWORD PTR [rsp+0x30]
    0x2a214d5: mov    esi,r14d
    0x2a214d8: call   1f393a0 <GameCore::Shared::GameSummaryRepository::GetDataSetName(unsigned int) const@plt>
    0x2a214dd: mov    rbp,rax
    0x2a214e0: pxor   xmm0,xmm0
    0x2a214e4: movdqa XMMWORD PTR [rsp+0x340],xmm0
    0x2a214ed: mov    QWORD PTR [rsp+0x350],0x0
    0x2a214f9: mov    rdi,rbp
    0x2a214fc: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2a21501: mov    rdi,rbx
    0x2a21504: mov    rsi,rbp
    0x2a21507: mov    rdx,rax
    0x2a2150a: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2a2150f: mov    rbp,r13
    0x2a21512: mov    r13d,r15d
    0x2a21515: mov    rdi,rsp
    0x2a21518: mov    rsi,rbx
    0x2a2151b: call   1f2bab0 <std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::operator()(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2a21520: mov    QWORD PTR [rsp+0x10],rax
    0x2a21525: lea    rdi,[rsp+0x38]
    0x2a2152a: lea    rsi,[rsp+0x10]
    0x2a2152f: call   1ed2340 <std::__1::__tree_iterator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__tree_node<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, void*>*, long> std::__1::__tree<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__map_value_compare<unsigned long, std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::less<unsigned long>, true>, std::__1::allocator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > > >::find<unsigned long>(unsigned long const&)@plt>
    0x2a21534: mov    r15,rax
    0x2a21537: mov    rdi,rbx
    0x2a2153a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2153f: cmp    r15,r12
    0x2a21542: je     2a215b4
    0x2a21544: lea    rsi,[r15+0x48]
    0x2a21548: lea    rbx,[rsp+0xc48]
    0x2a21550: mov    rdi,rbx
    0x2a21553: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2a21558: lea    rsi,[r15+0x60]
    0x2a2155c: lea    rax,[rsp+0x328]
    0x2a21564: mov    rdi,rax
    0x2a21567: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2a2156c: mov    r9d,DWORD PTR [r15+0x7c]
    0x2a21570: movzx  r8d,BYTE PTR [r15+0x78]
    0x2a21575: mov    rdi,QWORD PTR [rsp+0x30]
    0x2a2157a: mov    esi,r14d
    0x2a2157d: mov    rdx,rbx
    0x2a21580: lea    rcx,[rsp+0x328]
    0x2a21588: call   1fa5630 <GameCore::Shared::GameSummaryRepository::UpdateDataSetDisplayInfo(unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType)@plt>
    0x2a2158d: mov    ebx,eax
    0x2a2158f: lea    rdi,[rsp+0x328]
    0x2a21597: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2159c: lea    rdi,[rsp+0xc48]
    0x2a215a4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a215a9: test   bl,bl
    0x2a215ab: je     2a215b4
    0x2a215ad: mov    rax,QWORD PTR [r15+0x28]
    0x2a215b1: mov    DWORD PTR [rax],r14d
    0x2a215b4: add    r14d,0x1
    0x2a215b8: mov    r15d,r13d
    0x2a215bb: cmp    r14d,r15d
    0x2a215be: mov    r13,rbp
    0x2a215c1: lea    rbx,[rsp+0x340]
    0x2a215c9: jb     2a214d0
    0x2a215cf: mov    QWORD PTR [rsp+0x28],r13
    0x2a215d4: mov    r14,QWORD PTR [rsp+0x38]
    0x2a215d9: cmp    r14,r12
    0x2a215dc: je     2a2170c
    0x2a215e2: add    QWORD PTR [rsp+0x28],0x178
    0x2a215eb: lea    rbx,[rsp+0x340]
    0x2a215f3: lea    r15,[rsp+0xc90]
    0x2a215fb: lea    r13,[rsp+0xc78]
    0x2a21603: lea    rbp,[rsp+0xc60]
    0x2a2160b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a21610: lea    rsi,[r14+0x20]
    0x2a21614: mov    rdi,rbx
    0x2a21617: call   1ef45d0 <std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >::pair(std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > const&)@plt>
    0x2a2161c: mov    rax,QWORD PTR [rsp+0x348]
    0x2a21624: cmp    DWORD PTR [rax],0xffffffff
    0x2a21627: jne    2a216b7
    0x2a2162d: mov    rdi,r15
    0x2a21630: lea    rsi,[rsp+0x350]
    0x2a21638: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2a2163d: mov    rdi,r13
    0x2a21640: lea    rsi,[rsp+0x368]
    0x2a21648: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2a2164d: mov    r12,rbx
    0x2a21650: mov    rbx,r15
    0x2a21653: mov    r15,rbp
    0x2a21656: mov    rdi,r15
    0x2a21659: lea    rsi,[rsp+0x380]
    0x2a21661: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2a21666: mov    r9d,DWORD PTR [rsp+0x39c]
    0x2a2166e: movzx  r8d,BYTE PTR [rsp+0x398]
    0x2a21677: mov    rdi,QWORD PTR [rsp+0x28]
    0x2a2167c: mov    rsi,rbx
    0x2a2167f: mov    rdx,r13
    0x2a21682: mov    rcx,r15
    0x2a21685: call   1e427a0 <GameCore::Shared::GameSummaryRepository::AddDataSet(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType)@plt>
    0x2a2168a: mov    rcx,QWORD PTR [rsp+0x348]
    0x2a21692: mov    DWORD PTR [rcx],eax
    0x2a21694: mov    rdi,r15
    0x2a21697: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a2169c: mov    rdi,r13
    0x2a2169f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a216a4: mov    rdi,rbx
    0x2a216a7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a216ac: mov    r15,rbx
    0x2a216af: mov    rbx,r12
    0x2a216b2: lea    r12,[rsp+0x40]
    0x2a216b7: mov    rdi,rbx
    0x2a216ba: call   1f97890 <std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >::~pair()@plt>
    0x2a216bf: mov    rcx,QWORD PTR [r14+0x8]
    0x2a216c3: test   rcx,rcx
    0x2a216c6: je     2a216e0
    0x2a216c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a216d0: mov    rax,rcx
    0x2a216d3: mov    rcx,QWORD PTR [rax]
    0x2a216d6: test   rcx,rcx
    0x2a216d9: jne    2a216d0
    0x2a216db: jmp    2a21700
    0x2a216dd: nop    DWORD PTR [rax]
    0x2a216e0: mov    rax,QWORD PTR [r14+0x10]
    0x2a216e4: cmp    QWORD PTR [rax],r14
    0x2a216e7: je     2a21700
    0x2a216e9: add    r14,0x10
    0x2a216ed: nop    DWORD PTR [rax]
    0x2a216f0: mov    rcx,QWORD PTR [r14]
    0x2a216f3: mov    rax,QWORD PTR [rcx+0x10]
    0x2a216f7: cmp    QWORD PTR [rax],rcx
    0x2a216fa: lea    r14,[rcx+0x10]
    0x2a216fe: jne    2a216f0
    0x2a21700: mov    r14,rax
    0x2a21703: cmp    rax,r12
    0x2a21706: jne    2a21610
    0x2a2170c: lea    rdi,[rsp+0x38]
    0x2a21711: call   1e48bd0 <std::__1::map<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::less<unsigned long>, std::__1::allocator<std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > > >::~map()@plt>
    0x2a21716: add    rsp,0xca8
    0x2a2171d: pop    rbx
    0x2a2171e: pop    r12
    0x2a21720: pop    r13
    0x2a21722: pop    r14
    0x2a21724: pop    r15
    0x2a21726: pop    rbp
    0x2a21727: ret
    0x2a21728: jmp    2a21d1d
    0x2a2172d: mov    r14,rax
    0x2a21730: mov    rdi,r12
    0x2a21733: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21738: jmp    2a2173d
    0x2a2173a: mov    r14,rax
    0x2a2173d: mov    rdi,r15
    0x2a21740: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21745: mov    bpl,0x1
    0x2a21748: jmp    2a21d64
    0x2a2174d: mov    r14,rax
    0x2a21750: mov    bpl,0x1
    0x2a21753: jmp    2a21d64
    0x2a21758: mov    r14,rax
    0x2a2175b: mov    bpl,0x1
    0x2a2175e: jmp    2a21d6e
    0x2a21763: mov    r14,rax
    0x2a21766: mov    rdi,r12
    0x2a21769: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a2176e: jmp    2a21773
    0x2a21770: mov    r14,rax
    0x2a21773: mov    rdi,r15
    0x2a21776: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a2177b: jmp    2a21780
    0x2a2177d: mov    r14,rax
    0x2a21780: mov    bpl,0x1
    0x2a21783: mov    ebx,0x16
    0x2a21788: jmp    2a21d73
    0x2a2178d: mov    r14,rax
    0x2a21790: mov    bpl,0x1
    0x2a21793: mov    ebx,0x16
    0x2a21798: jmp    2a21d7d
    0x2a2179d: mov    r14,rax
    0x2a217a0: mov    rdi,r12
    0x2a217a3: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a217a8: jmp    2a217ad
    0x2a217aa: mov    r14,rax
    0x2a217ad: mov    rdi,r15
    0x2a217b0: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a217b5: jmp    2a217ba
    0x2a217b7: mov    r14,rax
    0x2a217ba: mov    bpl,0x1
    0x2a217bd: mov    ebx,0x15
    0x2a217c2: jmp    2a21d7d
    0x2a217c7: mov    r14,rax
    0x2a217ca: mov    bpl,0x1
    0x2a217cd: mov    ebx,0x15
    0x2a217d2: jmp    2a21d8a
    0x2a217d7: mov    r14,rax
    0x2a217da: mov    rdi,r12
    0x2a217dd: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a217e2: jmp    2a217e7
    0x2a217e4: mov    r14,rax
    0x2a217e7: mov    rdi,r15
    0x2a217ea: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a217ef: jmp    2a217f4
    0x2a217f1: mov    r14,rax
    0x2a217f4: mov    bpl,0x1
    0x2a217f7: mov    ebx,0x14
    0x2a217fc: jmp    2a21d8a
    0x2a21801: mov    r14,rax
    0x2a21804: mov    bpl,0x1
    0x2a21807: mov    ebx,0x14
    0x2a2180c: jmp    2a21d97
    0x2a21811: mov    r14,rax
    0x2a21814: mov    rdi,r12
    0x2a21817: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a2181c: jmp    2a21821
    0x2a2181e: mov    r14,rax
    0x2a21821: mov    rdi,r15
    0x2a21824: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21829: jmp    2a2182e
    0x2a2182b: mov    r14,rax
    0x2a2182e: mov    bpl,0x1
    0x2a21831: mov    ebx,0x13
    0x2a21836: jmp    2a21d97
    0x2a2183b: mov    r14,rax
    0x2a2183e: mov    bpl,0x1
    0x2a21841: mov    ebx,0x13
    0x2a21846: jmp    2a21da4
    0x2a2184b: mov    r14,rax
    0x2a2184e: mov    rdi,r12
    0x2a21851: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21856: jmp    2a2185b
    0x2a21858: mov    r14,rax
    0x2a2185b: mov    rdi,r15
    0x2a2185e: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21863: jmp    2a21868
    0x2a21865: mov    r14,rax
    0x2a21868: mov    bpl,0x1
    0x2a2186b: mov    ebx,0x12
    0x2a21870: jmp    2a21da4
    0x2a21875: mov    r14,rax
    0x2a21878: mov    bpl,0x1
    0x2a2187b: mov    ebx,0x12
    0x2a21880: jmp    2a21db1
    0x2a21885: mov    r14,rax
    0x2a21888: mov    rdi,r12
    0x2a2188b: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21890: jmp    2a21895
    0x2a21892: mov    r14,rax
    0x2a21895: mov    rdi,r15
    0x2a21898: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a2189d: jmp    2a218a2
    0x2a2189f: mov    r14,rax
    0x2a218a2: mov    bpl,0x1
    0x2a218a5: mov    ebx,0x11
    0x2a218aa: jmp    2a21db1
    0x2a218af: mov    r14,rax
    0x2a218b2: mov    bpl,0x1
    0x2a218b5: mov    ebx,0x11
    0x2a218ba: jmp    2a21dbe
    0x2a218bf: mov    r14,rax
    0x2a218c2: mov    rdi,r12
    0x2a218c5: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a218ca: jmp    2a218cf
    0x2a218cc: mov    r14,rax
    0x2a218cf: mov    rdi,r15
    0x2a218d2: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a218d7: jmp    2a218dc
    0x2a218d9: mov    r14,rax
    0x2a218dc: mov    bpl,0x1
    0x2a218df: mov    ebx,0x10
    0x2a218e4: jmp    2a21dbe
    0x2a218e9: mov    r14,rax
    0x2a218ec: mov    bpl,0x1
    0x2a218ef: mov    ebx,0x10
    0x2a218f4: jmp    2a21dcb
    0x2a218f9: mov    r14,rax
    0x2a218fc: mov    rdi,r12
    0x2a218ff: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21904: jmp    2a21909
    0x2a21906: mov    r14,rax
    0x2a21909: mov    rdi,r15
    0x2a2190c: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21911: jmp    2a21916
    0x2a21913: mov    r14,rax
    0x2a21916: mov    bpl,0x1
    0x2a21919: mov    ebx,0xf
    0x2a2191e: jmp    2a21dcb
    0x2a21923: mov    r14,rax
    0x2a21926: mov    bpl,0x1
    0x2a21929: mov    ebx,0xf
    0x2a2192e: jmp    2a21dd8
    0x2a21933: mov    r14,rax
    0x2a21936: mov    rdi,r12
    0x2a21939: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a2193e: jmp    2a21943
    0x2a21940: mov    r14,rax
    0x2a21943: mov    rdi,r15
    0x2a21946: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a2194b: jmp    2a21950
    0x2a2194d: mov    r14,rax
    0x2a21950: mov    bpl,0x1
    0x2a21953: mov    ebx,0xe
    0x2a21958: jmp    2a21dd8
    0x2a2195d: mov    r14,rax
    0x2a21960: mov    bpl,0x1
    0x2a21963: mov    ebx,0xe
    0x2a21968: jmp    2a21de5
    0x2a2196d: mov    r14,rax
    0x2a21970: mov    rdi,r12
    0x2a21973: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21978: jmp    2a2197d
    0x2a2197a: mov    r14,rax
    0x2a2197d: mov    rdi,r15
    0x2a21980: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21985: jmp    2a2198a
    0x2a21987: mov    r14,rax
    0x2a2198a: mov    bpl,0x1
    0x2a2198d: mov    ebx,0xd
    0x2a21992: jmp    2a21de5
    0x2a21997: mov    r14,rax
    0x2a2199a: mov    bpl,0x1
    0x2a2199d: mov    ebx,0xd
    0x2a219a2: jmp    2a21df2
    0x2a219a7: mov    r14,rax
    0x2a219aa: mov    rdi,r12
    0x2a219ad: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a219b2: jmp    2a219b7
    0x2a219b4: mov    r14,rax
    0x2a219b7: mov    rdi,r15
    0x2a219ba: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a219bf: jmp    2a219c4
    0x2a219c1: mov    r14,rax
    0x2a219c4: mov    bpl,0x1
    0x2a219c7: mov    ebx,0xc
    0x2a219cc: jmp    2a21df2
    0x2a219d1: mov    r14,rax
    0x2a219d4: mov    bpl,0x1
    0x2a219d7: mov    ebx,0xc
    0x2a219dc: jmp    2a21dff
    0x2a219e1: mov    r14,rax
    0x2a219e4: mov    rdi,r12
    0x2a219e7: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a219ec: jmp    2a219f1
    0x2a219ee: mov    r14,rax
    0x2a219f1: mov    rdi,r15
    0x2a219f4: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a219f9: jmp    2a219fe
    0x2a219fb: mov    r14,rax
    0x2a219fe: mov    bpl,0x1
    0x2a21a01: mov    ebx,0xb
    0x2a21a06: jmp    2a21dff
    0x2a21a0b: mov    r14,rax
    0x2a21a0e: mov    bpl,0x1
    0x2a21a11: mov    ebx,0xb
    0x2a21a16: jmp    2a21e0c
    0x2a21a1b: mov    r14,rax
    0x2a21a1e: mov    rdi,r12
    0x2a21a21: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21a26: jmp    2a21a2b
    0x2a21a28: mov    r14,rax
    0x2a21a2b: mov    rdi,r15
    0x2a21a2e: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21a33: jmp    2a21a38
    0x2a21a35: mov    r14,rax
    0x2a21a38: mov    bpl,0x1
    0x2a21a3b: mov    ebx,0xa
    0x2a21a40: jmp    2a21e0c
    0x2a21a45: mov    r14,rax
    0x2a21a48: mov    bpl,0x1
    0x2a21a4b: mov    ebx,0xa
    0x2a21a50: jmp    2a21e19
    0x2a21a55: mov    r14,rax
    0x2a21a58: mov    rdi,r12
    0x2a21a5b: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21a60: jmp    2a21a65
    0x2a21a62: mov    r14,rax
    0x2a21a65: mov    rdi,r15
    0x2a21a68: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21a6d: jmp    2a21a72
    0x2a21a6f: mov    r14,rax
    0x2a21a72: mov    bpl,0x1
    0x2a21a75: mov    ebx,0x9
    0x2a21a7a: jmp    2a21e19
    0x2a21a7f: mov    r14,rax
    0x2a21a82: mov    bpl,0x1
    0x2a21a85: mov    ebx,0x9
    0x2a21a8a: jmp    2a21e26
    0x2a21a8f: mov    r14,rax
    0x2a21a92: mov    rdi,r12
    0x2a21a95: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21a9a: jmp    2a21a9f
    0x2a21a9c: mov    r14,rax
    0x2a21a9f: mov    rdi,r15
    0x2a21aa2: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21aa7: jmp    2a21aac
    0x2a21aa9: mov    r14,rax
    0x2a21aac: mov    bpl,0x1
    0x2a21aaf: mov    ebx,0x8
    0x2a21ab4: jmp    2a21e26
    0x2a21ab9: mov    r14,rax
    0x2a21abc: mov    bpl,0x1
    0x2a21abf: mov    ebx,0x8
    0x2a21ac4: jmp    2a21e33
    0x2a21ac9: mov    r14,rax
    0x2a21acc: mov    rdi,r12
    0x2a21acf: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21ad4: jmp    2a21ad9
    0x2a21ad6: mov    r14,rax
    0x2a21ad9: mov    rdi,r15
    0x2a21adc: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21ae1: jmp    2a21ae6
    0x2a21ae3: mov    r14,rax
    0x2a21ae6: mov    bpl,0x1
    0x2a21ae9: mov    ebx,0x7
    0x2a21aee: jmp    2a21e33
    0x2a21af3: mov    r14,rax
    0x2a21af6: mov    bpl,0x1
    0x2a21af9: mov    ebx,0x7
    0x2a21afe: jmp    2a21e40
    0x2a21b03: mov    r14,rax
    0x2a21b06: mov    rdi,r12
    0x2a21b09: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21b0e: jmp    2a21b13
    0x2a21b10: mov    r14,rax
    0x2a21b13: mov    rdi,r15
    0x2a21b16: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21b1b: jmp    2a21b20
    0x2a21b1d: mov    r14,rax
    0x2a21b20: mov    bpl,0x1
    0x2a21b23: mov    ebx,0x6
    0x2a21b28: jmp    2a21e40
    0x2a21b2d: mov    r14,rax
    0x2a21b30: mov    bpl,0x1
    0x2a21b33: mov    ebx,0x6
    0x2a21b38: jmp    2a21e4d
    0x2a21b3d: mov    r14,rax
    0x2a21b40: mov    rdi,r12
    0x2a21b43: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21b48: jmp    2a21b4d
    0x2a21b4a: mov    r14,rax
    0x2a21b4d: mov    rdi,r15
    0x2a21b50: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21b55: jmp    2a21b5a
    0x2a21b57: mov    r14,rax
    0x2a21b5a: mov    bpl,0x1
    0x2a21b5d: mov    ebx,0x5
    0x2a21b62: jmp    2a21e4d
    0x2a21b67: mov    r14,rax
    0x2a21b6a: mov    bpl,0x1
    0x2a21b6d: mov    ebx,0x5
    0x2a21b72: jmp    2a21e5a
    0x2a21b77: mov    r14,rax
    0x2a21b7a: mov    rdi,r12
    0x2a21b7d: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21b82: jmp    2a21b87
    0x2a21b84: mov    r14,rax
    0x2a21b87: mov    rdi,r15
    0x2a21b8a: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21b8f: jmp    2a21b94
    0x2a21b91: mov    r14,rax
    0x2a21b94: mov    bpl,0x1
    0x2a21b97: mov    ebx,0x4
    0x2a21b9c: jmp    2a21e5a
    0x2a21ba1: mov    r14,rax
    0x2a21ba4: mov    bpl,0x1
    0x2a21ba7: mov    ebx,0x4
    0x2a21bac: jmp    2a21e67
    0x2a21bb1: mov    r14,rax
    0x2a21bb4: mov    rdi,r12
    0x2a21bb7: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21bbc: jmp    2a21bc1
    0x2a21bbe: mov    r14,rax
    0x2a21bc1: mov    rdi,r15
    0x2a21bc4: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21bc9: jmp    2a21bce
    0x2a21bcb: mov    r14,rax
    0x2a21bce: mov    bpl,0x1
    0x2a21bd1: mov    ebx,0x3
    0x2a21bd6: jmp    2a21e67
    0x2a21bdb: mov    r14,rax
    0x2a21bde: mov    bpl,0x1
    0x2a21be1: mov    ebx,0x3
    0x2a21be6: jmp    2a21e74
    0x2a21beb: mov    r14,rax
    0x2a21bee: mov    rdi,r12
    0x2a21bf1: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21bf6: jmp    2a21bfb
    0x2a21bf8: mov    r14,rax
    0x2a21bfb: mov    rdi,r15
    0x2a21bfe: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21c03: jmp    2a21c08
    0x2a21c05: mov    r14,rax
    0x2a21c08: mov    bpl,0x1
    0x2a21c0b: mov    ebx,0x2
    0x2a21c10: jmp    2a21e74
    0x2a21c15: mov    r14,rax
    0x2a21c18: mov    bpl,0x1
    0x2a21c1b: mov    ebx,0x2
    0x2a21c20: jmp    2a21e81
    0x2a21c25: mov    r14,rax
    0x2a21c28: mov    rdi,r12
    0x2a21c2b: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21c30: jmp    2a21c35
    0x2a21c32: mov    r14,rax
    0x2a21c35: mov    rdi,r15
    0x2a21c38: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21c3d: jmp    2a21c42
    0x2a21c3f: mov    r14,rax
    0x2a21c42: mov    bpl,0x1
    0x2a21c45: mov    ebx,0x1
    0x2a21c4a: jmp    2a21e81
    0x2a21c4f: mov    r14,rax
    0x2a21c52: mov    bpl,0x1
    0x2a21c55: mov    ebx,0x1
    0x2a21c5a: jmp    2a21e8e
    0x2a21c5f: mov    r14,rax
    0x2a21c62: mov    rdi,r12
    0x2a21c65: call   1effa30 <std::__1::__tuple_leaf<2ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21c6a: jmp    2a21c6f
    0x2a21c6c: mov    r14,rax
    0x2a21c6f: mov    rdi,r15
    0x2a21c72: call   1f6c010 <std::__1::__tuple_leaf<1ul, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, false>::~__tuple_leaf()@plt>
    0x2a21c77: jmp    2a21c7c
    0x2a21c79: mov    r14,rax
    0x2a21c7c: lea    rdi,[rsp+0x10]
    0x2a21c81: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21c86: mov    rdi,r14
    0x2a21c89: call   1f76d40 <_Unwind_Resume@plt>
    0x2a21c8e: mov    r14,rax
    0x2a21c91: mov    rdi,r14
    0x2a21c94: call   1f76d40 <_Unwind_Resume@plt>
    0x2a21c99: mov    r14,rax
    0x2a21c9c: lea    rdi,[rsp+0x328]
    0x2a21ca4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21ca9: jmp    2a21cae
    0x2a21cab: mov    r14,rax
    0x2a21cae: lea    rdi,[rsp+0xc48]
    0x2a21cb6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21cbb: jmp    2a21d20
    0x2a21cbd: jmp    2a21d1d
    0x2a21cbf: mov    r14,rax
    0x2a21cc2: lea    rdi,[rsp+0xc60]
    0x2a21cca: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21ccf: jmp    2a21cd4
    0x2a21cd1: mov    r14,rax
    0x2a21cd4: lea    rdi,[rsp+0xc78]
    0x2a21cdc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21ce1: jmp    2a21ce6
    0x2a21ce3: mov    r14,rax
    0x2a21ce6: lea    rdi,[rsp+0xc90]
    0x2a21cee: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21cf3: jmp    2a21cf8
    0x2a21cf5: mov    r14,rax
    0x2a21cf8: lea    rdi,[rsp+0x340]
    0x2a21d00: call   1f97890 <std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >::~pair()@plt>
    0x2a21d05: jmp    2a21d20
    0x2a21d07: mov    r14,rax
    0x2a21d0a: lea    rdi,[rsp+0x340]
    0x2a21d12: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21d17: jmp    2a21d20
    0x2a21d19: jmp    2a21d1d
    0x2a21d1b: jmp    2a21d1d
    0x2a21d1d: mov    r14,rax
    0x2a21d20: lea    rdi,[rsp+0x38]
    0x2a21d25: call   1e48bd0 <std::__1::map<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::less<unsigned long>, std::__1::allocator<std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > > >::~map()@plt>
    0x2a21d2a: mov    rdi,r14
    0x2a21d2d: call   1f76d40 <_Unwind_Resume@plt>
    0x2a21d32: mov    r14,rax
    0x2a21d35: lea    rdi,[rsp+0x38]
    0x2a21d3a: call   1e94300 <std::__1::__tree<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::__map_value_compare<unsigned long, std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >, std::__1::less<unsigned long>, true>, std::__1::allocator<std::__1::__value_type<unsigned long, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> > > >::~__tree()@plt>
    0x2a21d3f: lea    rbx,[rsp+0xbe0]
    0x2a21d47: mov    rbp,0xfffffffffffff700
    0x2a21d4e: xchg   ax,ax
    0x2a21d50: mov    rdi,rbx
    0x2a21d53: call   1f97890 <std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >::~pair()@plt>
    0x2a21d58: add    rbx,0xffffffffffffffa0
    0x2a21d5c: add    rbp,0x60
    0x2a21d60: jne    2a21d50
    0x2a21d62: xor    ebp,ebp
    0x2a21d64: lea    rdi,[rsp+0x50]
    0x2a21d69: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21d6e: mov    ebx,0x17
    0x2a21d73: lea    rdi,[rsp+0x70]
    0x2a21d78: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21d7d: lea    rdi,[rsp+0x90]
    0x2a21d85: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21d8a: lea    rdi,[rsp+0xb0]
    0x2a21d92: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21d97: lea    rdi,[rsp+0xd0]
    0x2a21d9f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21da4: lea    rdi,[rsp+0xf0]
    0x2a21dac: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21db1: lea    rdi,[rsp+0x110]
    0x2a21db9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21dbe: lea    rdi,[rsp+0x130]
    0x2a21dc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21dcb: lea    rdi,[rsp+0x150]
    0x2a21dd3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21dd8: lea    rdi,[rsp+0x170]
    0x2a21de0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21de5: lea    rdi,[rsp+0x190]
    0x2a21ded: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21df2: lea    rdi,[rsp+0x1b0]
    0x2a21dfa: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21dff: lea    rdi,[rsp+0x1d0]
    0x2a21e07: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e0c: lea    rdi,[rsp+0x1f0]
    0x2a21e14: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e19: lea    rdi,[rsp+0x210]
    0x2a21e21: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e26: lea    rdi,[rsp+0x230]
    0x2a21e2e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e33: lea    rdi,[rsp+0x250]
    0x2a21e3b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e40: lea    rdi,[rsp+0x270]
    0x2a21e48: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e4d: lea    rdi,[rsp+0x290]
    0x2a21e55: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e5a: lea    rdi,[rsp+0x2b0]
    0x2a21e62: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e67: lea    rdi,[rsp+0x2d0]
    0x2a21e6f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e74: lea    rdi,[rsp+0x2f0]
    0x2a21e7c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e81: lea    rdi,[rsp+0x310]
    0x2a21e89: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e8e: lea    rdi,[rsp+0x10]
    0x2a21e93: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2a21e98: test   bpl,bpl
    0x2a21e9b: je     2a21ed2
    0x2a21e9d: imul   rbp,rbx,0xffffffffffffffa0
    0x2a21ea1: lea    rax,[rbx+rbx*2]
    0x2a21ea5: shl    rax,0x5
    0x2a21ea9: lea    rbx,[rsp+rax*1]
    0x2a21ead: add    rbx,0x2e0
    0x2a21eb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a21ec0: mov    rdi,rbx
    0x2a21ec3: call   1f97890 <std::__1::pair<unsigned long const, std::__1::tuple<unsigned int*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, bool, GameCore::Shared::GameSummaryRepository::CollectionType> >::~pair()@plt>
    0x2a21ec8: add    rbx,0xffffffffffffffa0
    0x2a21ecc: add    rbp,0x60
    0x2a21ed0: jne    2a21ec0
    0x2a21ed2: mov    rdi,r14
    0x2a21ed5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a1f6b0";
}
// XP2 pending 0x2a23e90
void GameCore::GameSummary::Instance::GatherPerTurnStatistics(uint turn) {
    /* XP2 assembly
    0x2a23e90: push   rbp
    0x2a23e91: push   r15
    0x2a23e93: push   r14
    0x2a23e95: push   rbx
    0x2a23e96: push   rax
    0x2a23e97: mov    r14d,esi
    0x2a23e9a: mov    r15,rdi
    0x2a23e9d: mov    rdi,QWORD PTR [r15+0x8]
    0x2a23ea1: test   rdi,rdi
    0x2a23ea4: je     2a23f19
    0x2a23ea6: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2a23eab: mov    rdi,rax
    0x2a23eae: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2a23eb3: mov    rbx,rax
    0x2a23eb6: mov    rdi,rbx
    0x2a23eb9: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2a23ebe: mov    rbp,rax
    0x2a23ec1: mov    rdi,rbx
    0x2a23ec4: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2a23ec9: mov    rbx,rax
    0x2a23ecc: cmp    rbp,rbx
    0x2a23ecf: je     2a23f19
    0x2a23ed1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a23ee0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a23ee4: test   rdi,rdi
    0x2a23ee7: je     2a23f10
    0x2a23ee9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2a23eee: test   al,al
    0x2a23ef0: je     2a23f10
    0x2a23ef2: mov    rdi,QWORD PTR [rbp+0x0]
    0x2a23ef6: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2a23efb: test   al,al
    0x2a23efd: jne    2a23f10
    0x2a23eff: mov    rdx,QWORD PTR [rbp+0x0]
    0x2a23f03: mov    rdi,r15
    0x2a23f06: mov    esi,r14d
    0x2a23f09: call   1ec17b0 <GameCore::GameSummary::Instance::GatherPerTurnPlayerStatistics(unsigned int, GameCore::Player::Instance const&)@plt>
    0x2a23f0e: xchg   ax,ax
    0x2a23f10: add    rbp,0x8
    0x2a23f14: cmp    rbx,rbp
    0x2a23f17: jne    2a23ee0
    0x2a23f19: add    rsp,0x8
    0x2a23f1d: pop    rbx
    0x2a23f1e: pop    r14
    0x2a23f20: pop    r15
    0x2a23f22: pop    rbp
    0x2a23f23: ret
    */
    throw "TODO: reconstruct 0x2a23e90";
}
// XP2 pending 0x2a23f30
void GameCore::GameSummary::Instance::GatherPerTurnPlayerStatistics(uint turn, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x2a23f30: push   rbp
    0x2a23f31: push   r15
    0x2a23f33: push   r14
    0x2a23f35: push   r13
    0x2a23f37: push   r12
    0x2a23f39: push   rbx
    0x2a23f3a: sub    rsp,0x58
    0x2a23f3e: mov    rbp,rdx
    0x2a23f41: mov    ebx,esi
    0x2a23f43: mov    r14,rdi
    0x2a23f46: mov    rdi,rbp
    0x2a23f49: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a23f4e: mov    r15d,eax
    0x2a23f51: mov    rdi,rbp
    0x2a23f54: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2a23f59: lea    rdi,[rsp+0x18]
    0x2a23f5e: mov    rsi,rax
    0x2a23f61: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2a23f66: mov    rdi,rbp
    0x2a23f69: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a23f6e: lea    rdi,[rsp+0x10]
    0x2a23f73: mov    rsi,rax
    0x2a23f76: call   1fb9620 <GameCore::Player::Culture::GetCultureYield() const@plt>
    0x2a23f7b: mov    rdi,rbp
    0x2a23f7e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2a23f83: lea    rdi,[rsp+0x8]
    0x2a23f88: mov    rsi,rax
    0x2a23f8b: call   1fb9070 <GameCore::Player::Techs::GetScienceYield() const@plt>
    0x2a23f90: mov    rdi,rbp
    0x2a23f93: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a23f98: mov    rdi,rsp
    0x2a23f9b: mov    rsi,rax
    0x2a23f9e: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x2a23fa3: mov    rdi,rbp
    0x2a23fa6: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2a23fab: mov    DWORD PTR [rsp+0x20],eax
    0x2a23faf: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x2a23fb4: mov    rdi,rax
    0x2a23fb7: mov    esi,r15d
    0x2a23fba: call   1eac0c0 <GameCore::Game::Eras::GetPlayerCurrentScore(GameCore::PlayerTypes) const@plt>
    0x2a23fbf: mov    DWORD PTR [rsp+0x24],eax
    0x2a23fc3: lea    rbp,[r14+0x178]
    0x2a23fca: mov    r12d,DWORD PTR [r14+0x14]
    0x2a23fce: lea    r13,[rsp+0x50]
    0x2a23fd3: mov    rdi,r13
    0x2a23fd6: lea    rsi,[rsp+0x18]
    0x2a23fdb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a23fe0: mov    rdi,rbp
    0x2a23fe3: mov    esi,r12d
    0x2a23fe6: mov    edx,r15d
    0x2a23fe9: mov    r12d,ebx
    0x2a23fec: mov    ecx,r12d
    0x2a23fef: mov    r8,r13
    0x2a23ff2: call   1f04a30 <GameCore::Shared::GameSummaryRepository::SetDataSetValue(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a23ff7: mov    ebx,DWORD PTR [r14+0x10]
    0x2a23ffb: lea    r13,[rsp+0x48]
    0x2a24000: mov    rdi,r13
    0x2a24003: lea    rsi,[rsp+0x10]
    0x2a24008: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a2400d: mov    rdi,rbp
    0x2a24010: mov    esi,ebx
    0x2a24012: mov    edx,r15d
    0x2a24015: mov    ecx,r12d
    0x2a24018: mov    ebx,r12d
    0x2a2401b: mov    r8,r13
    0x2a2401e: call   1f04a30 <GameCore::Shared::GameSummaryRepository::SetDataSetValue(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24023: mov    r13d,DWORD PTR [r14+0x5c]
    0x2a24027: lea    r12,[rsp+0x40]
    0x2a2402c: mov    rdi,r12
    0x2a2402f: lea    rsi,[rsp+0x8]
    0x2a24034: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a24039: mov    rdi,rbp
    0x2a2403c: mov    esi,r13d
    0x2a2403f: mov    edx,r15d
    0x2a24042: mov    ecx,ebx
    0x2a24044: mov    r8,r12
    0x2a24047: call   1f04a30 <GameCore::Shared::GameSummaryRepository::SetDataSetValue(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a2404c: mov    r13d,DWORD PTR [r14+0x60]
    0x2a24050: lea    r12,[rsp+0x38]
    0x2a24055: mov    rdi,r12
    0x2a24058: mov    rsi,rsp
    0x2a2405b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a24060: mov    rdi,rbp
    0x2a24063: mov    esi,r13d
    0x2a24066: mov    edx,r15d
    0x2a24069: mov    ecx,ebx
    0x2a2406b: mov    r8,r12
    0x2a2406e: call   1f04a30 <GameCore::Shared::GameSummaryRepository::SetDataSetValue(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24073: mov    r13d,DWORD PTR [r14+0x58]
    0x2a24077: lea    r12,[rsp+0x30]
    0x2a2407c: mov    rdi,r12
    0x2a2407f: mov    esi,DWORD PTR [rsp+0x20]
    0x2a24083: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24088: mov    rdi,rbp
    0x2a2408b: mov    esi,r13d
    0x2a2408e: mov    edx,r15d
    0x2a24091: mov    ecx,ebx
    0x2a24093: mov    r8,r12
    0x2a24096: call   1f04a30 <GameCore::Shared::GameSummaryRepository::SetDataSetValue(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a2409b: mov    r12d,DWORD PTR [r14+0x64]
    0x2a2409f: lea    r14,[rsp+0x28]
    0x2a240a4: mov    rdi,r14
    0x2a240a7: mov    esi,DWORD PTR [rsp+0x24]
    0x2a240ab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a240b0: mov    rdi,rbp
    0x2a240b3: mov    esi,r12d
    0x2a240b6: mov    edx,r15d
    0x2a240b9: mov    ecx,ebx
    0x2a240bb: mov    r8,r14
    0x2a240be: call   1f04a30 <GameCore::Shared::GameSummaryRepository::SetDataSetValue(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a240c3: add    rsp,0x58
    0x2a240c7: pop    rbx
    0x2a240c8: pop    r12
    0x2a240ca: pop    r13
    0x2a240cc: pop    r14
    0x2a240ce: pop    r15
    0x2a240d0: pop    rbp
    0x2a240d1: ret
    */
    throw "TODO: reconstruct 0x2a23f30";
}
// XP2 pending 0x2a240e0
void GameCore::GameSummary::Instance::OnCityBuilt(GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2a240e0: push   rbp
    0x2a240e1: push   r15
    0x2a240e3: push   r14
    0x2a240e5: push   r12
    0x2a240e7: push   rbx
    0x2a240e8: sub    rsp,0x10
    0x2a240ec: mov    rbp,rsi
    0x2a240ef: mov    rbx,rdi
    0x2a240f2: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a240f6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a240fb: mov    r14d,eax
    0x2a240fe: test   rbp,rbp
    0x2a24101: je     2a24153
    0x2a24103: mov    rax,QWORD PTR [rbx+0x8]
    0x2a24107: test   rax,rax
    0x2a2410a: je     2a24153
    0x2a2410c: mov    rdi,rbp
    0x2a2410f: call   1fa35e0 <GameCore::City::Instance::GetTurnCityFounded() const@plt>
    0x2a24114: cmp    r14d,eax
    0x2a24117: jne    2a24153
    0x2a24119: mov    r15d,DWORD PTR [rbx+0x18]
    0x2a2411d: add    rbx,0x178
    0x2a24124: mov    rdi,rbp
    0x2a24127: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a2412c: mov    ebp,eax
    0x2a2412e: lea    r12,[rsp+0x8]
    0x2a24133: mov    esi,0x1
    0x2a24138: mov    rdi,r12
    0x2a2413b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24140: mov    rdi,rbx
    0x2a24143: mov    esi,r15d
    0x2a24146: mov    edx,ebp
    0x2a24148: mov    ecx,r14d
    0x2a2414b: mov    r8,r12
    0x2a2414e: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24153: add    rsp,0x10
    0x2a24157: pop    rbx
    0x2a24158: pop    r12
    0x2a2415a: pop    r14
    0x2a2415c: pop    r15
    0x2a2415e: pop    rbp
    0x2a2415f: ret
    */
    throw "TODO: reconstruct 0x2a240e0";
}
// XP2 pending 0x2a24160
void GameCore::GameSummary::Instance::OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, int plotIndex, bool originalConstruction) {
    /* XP2 assembly
    0x2a24160: push   rbp
    0x2a24161: push   r15
    0x2a24163: push   r14
    0x2a24165: push   r13
    0x2a24167: push   r12
    0x2a24169: push   rbx
    0x2a2416a: sub    rsp,0x18
    0x2a2416e: mov    r14,rsi
    0x2a24171: mov    rbx,rdi
    0x2a24174: test   r14,r14
    0x2a24177: je     2a2422b
    0x2a2417d: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24181: test   rdi,rdi
    0x2a24184: je     2a2422b
    0x2a2418a: test   r8b,r8b
    0x2a2418d: je     2a2422b
    0x2a24193: mov    DWORD PTR [rsp+0x4],edx
    0x2a24197: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a2419c: mov    r12d,eax
    0x2a2419f: lea    r13,[rbx+0x178]
    0x2a241a6: mov    ebp,DWORD PTR [rbx+0x24]
    0x2a241a9: mov    rdi,r14
    0x2a241ac: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a241b1: mov    r15d,eax
    0x2a241b4: mov    rdi,rsp
    0x2a241b7: mov    esi,0x1
    0x2a241bc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a241c1: mov    QWORD PTR [rsp+0x8],r13
    0x2a241c6: mov    rdi,r13
    0x2a241c9: mov    esi,ebp
    0x2a241cb: mov    edx,r15d
    0x2a241ce: mov    ecx,r12d
    0x2a241d1: mov    r8,rsp
    0x2a241d4: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a241d9: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a241de: mov    rdi,rax
    0x2a241e1: mov    esi,DWORD PTR [rsp+0x4]
    0x2a241e5: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2a241ea: mov    rdi,rax
    0x2a241ed: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x2a241f2: test   al,al
    0x2a241f4: je     2a2422b
    0x2a241f6: mov    r15d,DWORD PTR [rbx+0x20]
    0x2a241fa: mov    rdi,r14
    0x2a241fd: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a24202: mov    ebx,eax
    0x2a24204: lea    r14,[rsp+0x10]
    0x2a24209: mov    esi,0x1
    0x2a2420e: mov    rdi,r14
    0x2a24211: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24216: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a2421b: mov    esi,r15d
    0x2a2421e: mov    edx,ebx
    0x2a24220: mov    ecx,r12d
    0x2a24223: mov    r8,r14
    0x2a24226: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a2422b: add    rsp,0x18
    0x2a2422f: pop    rbx
    0x2a24230: pop    r12
    0x2a24232: pop    r13
    0x2a24234: pop    r14
    0x2a24236: pop    r15
    0x2a24238: pop    rbp
    0x2a24239: ret
    */
    throw "TODO: reconstruct 0x2a24160";
}
// XP2 pending 0x2a24240
void GameCore::GameSummary::Instance::OnDistrictConstructed(GameCore::District::Instance * district) {
    /* XP2 assembly
    0x2a24240: push   rbp
    0x2a24241: push   r15
    0x2a24243: push   r14
    0x2a24245: push   r12
    0x2a24247: push   rbx
    0x2a24248: sub    rsp,0x10
    0x2a2424c: mov    rbx,rsi
    0x2a2424f: mov    r14,rdi
    0x2a24252: test   rbx,rbx
    0x2a24255: je     2a242b2
    0x2a24257: mov    rax,QWORD PTR [r14+0x8]
    0x2a2425b: test   rax,rax
    0x2a2425e: je     2a242b2
    0x2a24260: mov    rdi,rbx
    0x2a24263: call   1f5e960 <GameCore::District::Instance::IsSpecialty() const@plt>
    0x2a24268: test   al,al
    0x2a2426a: je     2a242b2
    0x2a2426c: mov    r15d,DWORD PTR [r14+0x1c]
    0x2a24270: mov    rdi,rbx
    0x2a24273: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2a24278: mov    r12d,eax
    0x2a2427b: mov    rdi,QWORD PTR [r14+0x8]
    0x2a2427f: lea    rbp,[r14+0x178]
    0x2a24286: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a2428b: mov    ebx,eax
    0x2a2428d: lea    r14,[rsp+0x8]
    0x2a24292: mov    esi,0x1
    0x2a24297: mov    rdi,r14
    0x2a2429a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a2429f: mov    rdi,rbp
    0x2a242a2: mov    esi,r15d
    0x2a242a5: mov    edx,r12d
    0x2a242a8: mov    ecx,ebx
    0x2a242aa: mov    r8,r14
    0x2a242ad: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a242b2: add    rsp,0x10
    0x2a242b6: pop    rbx
    0x2a242b7: pop    r12
    0x2a242b9: pop    r14
    0x2a242bb: pop    r15
    0x2a242bd: pop    rbp
    0x2a242be: ret
    */
    throw "TODO: reconstruct 0x2a24240";
}
// XP2 pending 0x2a24440
void GameCore::GameSummary::Instance::OnWarDeclared(GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2a24440: push   rbp
    0x2a24441: push   r15
    0x2a24443: push   r14
    0x2a24445: push   r13
    0x2a24447: push   r12
    0x2a24449: push   rbx
    0x2a2444a: sub    rsp,0x18
    0x2a2444e: mov    r14,rdx
    0x2a24451: mov    rbx,rdi
    0x2a24454: cmp    QWORD PTR [rbx+0x8],0x0
    0x2a24459: je     2a244f4
    0x2a2445f: test   rsi,rsi
    0x2a24462: je     2a244a9
    0x2a24464: lea    r15,[rbx+0x178]
    0x2a2446b: mov    r12d,DWORD PTR [rbx+0x34]
    0x2a2446f: mov    rdi,rsi
    0x2a24472: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a24477: mov    r13d,eax
    0x2a2447a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a2447e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a24483: mov    ebp,eax
    0x2a24485: lea    rdi,[rsp+0x8]
    0x2a2448a: mov    esi,0x1
    0x2a2448f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24494: mov    rdi,r15
    0x2a24497: mov    esi,r12d
    0x2a2449a: mov    edx,r13d
    0x2a2449d: mov    ecx,ebp
    0x2a2449f: lea    r8,[rsp+0x8]
    0x2a244a4: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a244a9: test   r14,r14
    0x2a244ac: je     2a244f4
    0x2a244ae: mov    r15d,DWORD PTR [rbx+0x38]
    0x2a244b2: mov    rdi,r14
    0x2a244b5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a244ba: mov    r14d,eax
    0x2a244bd: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a244c1: lea    rbx,[rbx+0x178]
    0x2a244c8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a244cd: mov    ebp,eax
    0x2a244cf: lea    r12,[rsp+0x10]
    0x2a244d4: mov    esi,0x1
    0x2a244d9: mov    rdi,r12
    0x2a244dc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a244e1: mov    rdi,rbx
    0x2a244e4: mov    esi,r15d
    0x2a244e7: mov    edx,r14d
    0x2a244ea: mov    ecx,ebp
    0x2a244ec: mov    r8,r12
    0x2a244ef: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a244f4: add    rsp,0x18
    0x2a244f8: pop    rbx
    0x2a244f9: pop    r12
    0x2a244fb: pop    r13
    0x2a244fd: pop    r14
    0x2a244ff: pop    r15
    0x2a24501: pop    rbp
    0x2a24502: ret
    */
    throw "TODO: reconstruct 0x2a24440";
}
// XP2 pending 0x2a24510
void GameCore::GameSummary::Instance::OnCombatOccurred(const GameCore::Combat::Results & combatResult) {
    /* XP2 assembly
    0x2a24510: push   rbp
    0x2a24511: push   r15
    0x2a24513: push   r14
    0x2a24515: push   r13
    0x2a24517: push   r12
    0x2a24519: push   rbx
    0x2a2451a: sub    rsp,0x48
    0x2a2451e: mov    rbp,rsi
    0x2a24521: mov    rbx,rdi
    0x2a24524: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24528: test   rdi,rdi
    0x2a2452b: je     2a2470d
    0x2a24531: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a24536: mov    r13d,eax
    0x2a24539: xor    esi,esi
    0x2a2453b: mov    rdi,rbp
    0x2a2453e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2a24543: mov    QWORD PTR [rsp+0x10],rax
    0x2a24548: mov    esi,0x1
    0x2a2454d: mov    rdi,rbp
    0x2a24550: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2a24555: mov    QWORD PTR [rsp+0x8],rax
    0x2a2455a: xor    esi,esi
    0x2a2455c: mov    rdi,rbp
    0x2a2455f: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2a24564: test   rax,rax
    0x2a24567: je     2a245aa
    0x2a24569: mov    r12d,r13d
    0x2a2456c: lea    r13,[rbx+0x178]
    0x2a24573: mov    r14d,DWORD PTR [rbx+0x40]
    0x2a24577: mov    rdi,rax
    0x2a2457a: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x2a2457f: mov    r15d,eax
    0x2a24582: lea    rdi,[rsp+0x18]
    0x2a24587: mov    esi,0x1
    0x2a2458c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24591: mov    rdi,r13
    0x2a24594: mov    r13d,r12d
    0x2a24597: mov    esi,r14d
    0x2a2459a: mov    edx,r15d
    0x2a2459d: mov    ecx,r13d
    0x2a245a0: lea    r8,[rsp+0x18]
    0x2a245a5: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a245aa: mov    esi,0x1
    0x2a245af: mov    rdi,rbp
    0x2a245b2: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2a245b7: test   rax,rax
    0x2a245ba: je     2a245f6
    0x2a245bc: lea    r15,[rbx+0x178]
    0x2a245c3: mov    r14d,DWORD PTR [rbx+0x40]
    0x2a245c7: mov    rdi,rax
    0x2a245ca: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x2a245cf: mov    ebp,eax
    0x2a245d1: lea    r12,[rsp+0x40]
    0x2a245d6: mov    esi,0x1
    0x2a245db: mov    rdi,r12
    0x2a245de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a245e3: mov    rdi,r15
    0x2a245e6: mov    esi,r14d
    0x2a245e9: mov    edx,ebp
    0x2a245eb: mov    ecx,r13d
    0x2a245ee: mov    r8,r12
    0x2a245f1: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a245f6: mov    rbp,QWORD PTR [rsp+0x10]
    0x2a245fb: test   rbp,rbp
    0x2a245fe: je     2a2470d
    0x2a24604: cmp    QWORD PTR [rsp+0x8],0x0
    0x2a2460a: je     2a2470d
    0x2a24610: mov    rdi,rbp
    0x2a24613: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2a24618: test   al,al
    0x2a2461a: je     2a24692
    0x2a2461c: lea    r15,[rbx+0x178]
    0x2a24623: mov    r14d,DWORD PTR [rbx+0x44]
    0x2a24627: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a2462c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2a24631: mov    ebp,eax
    0x2a24633: lea    r12,[rsp+0x38]
    0x2a24638: mov    esi,0x1
    0x2a2463d: mov    rdi,r12
    0x2a24640: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24645: mov    rdi,r15
    0x2a24648: mov    esi,r14d
    0x2a2464b: mov    edx,ebp
    0x2a2464d: mov    ecx,r13d
    0x2a24650: mov    r8,r12
    0x2a24653: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24658: mov    r14d,DWORD PTR [rbx+0x48]
    0x2a2465c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a24661: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2a24666: mov    ebp,eax
    0x2a24668: lea    r12,[rsp+0x30]
    0x2a2466d: mov    esi,0x1
    0x2a24672: mov    rdi,r12
    0x2a24675: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a2467a: mov    rdi,r15
    0x2a2467d: mov    esi,r14d
    0x2a24680: mov    edx,ebp
    0x2a24682: mov    rbp,QWORD PTR [rsp+0x10]
    0x2a24687: mov    ecx,r13d
    0x2a2468a: mov    r8,r12
    0x2a2468d: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24692: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a24697: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2a2469c: test   al,al
    0x2a2469e: je     2a2470d
    0x2a246a0: lea    r15,[rbx+0x178]
    0x2a246a7: mov    r14d,DWORD PTR [rbx+0x44]
    0x2a246ab: mov    rdi,rbp
    0x2a246ae: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2a246b3: mov    ebp,eax
    0x2a246b5: lea    r12,[rsp+0x28]
    0x2a246ba: mov    esi,0x1
    0x2a246bf: mov    rdi,r12
    0x2a246c2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a246c7: mov    rdi,r15
    0x2a246ca: mov    esi,r14d
    0x2a246cd: mov    edx,ebp
    0x2a246cf: mov    ecx,r13d
    0x2a246d2: mov    r8,r12
    0x2a246d5: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a246da: mov    ebx,DWORD PTR [rbx+0x48]
    0x2a246dd: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a246e2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2a246e7: mov    ebp,eax
    0x2a246e9: lea    r14,[rsp+0x20]
    0x2a246ee: mov    esi,0x1
    0x2a246f3: mov    rdi,r14
    0x2a246f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a246fb: mov    rdi,r15
    0x2a246fe: mov    esi,ebx
    0x2a24700: mov    edx,ebp
    0x2a24702: mov    ecx,r13d
    0x2a24705: mov    r8,r14
    0x2a24708: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a2470d: add    rsp,0x48
    0x2a24711: pop    rbx
    0x2a24712: pop    r12
    0x2a24714: pop    r13
    0x2a24716: pop    r14
    0x2a24718: pop    r15
    0x2a2471a: pop    rbp
    0x2a2471b: ret
    */
    throw "TODO: reconstruct 0x2a24510";
}
// XP2 pending 0x2a24720
void GameCore::GameSummary::Instance::OnReligionFounded(GameCore::PlayerTypes player, GameCore::ReligionTypes religionType) {
    /* XP2 assembly
    0x2a24720: push   rbp
    0x2a24721: push   r15
    0x2a24723: push   r14
    0x2a24725: push   r12
    0x2a24727: push   rbx
    0x2a24728: sub    rsp,0x10
    0x2a2472c: mov    r15d,esi
    0x2a2472f: mov    rbx,rdi
    0x2a24732: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24736: test   rdi,rdi
    0x2a24739: je     2a24772
    0x2a2473b: mov    r14d,DWORD PTR [rbx+0x4c]
    0x2a2473f: add    rbx,0x178
    0x2a24746: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a2474b: mov    ebp,eax
    0x2a2474d: lea    r12,[rsp+0x8]
    0x2a24752: mov    esi,0x1
    0x2a24757: mov    rdi,r12
    0x2a2475a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a2475f: mov    rdi,rbx
    0x2a24762: mov    esi,r14d
    0x2a24765: mov    edx,r15d
    0x2a24768: mov    ecx,ebp
    0x2a2476a: mov    r8,r12
    0x2a2476d: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24772: add    rsp,0x10
    0x2a24776: pop    rbx
    0x2a24777: pop    r12
    0x2a24779: pop    r14
    0x2a2477b: pop    r15
    0x2a2477d: pop    rbp
    0x2a2477e: ret
    */
    throw "TODO: reconstruct 0x2a24720";
}
// XP2 pending 0x2a24780
void GameCore::GameSummary::Instance::OnPantheonFounded(GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
    /* XP2 assembly
    0x2a24780: push   rbp
    0x2a24781: push   r15
    0x2a24783: push   r14
    0x2a24785: push   r12
    0x2a24787: push   rbx
    0x2a24788: sub    rsp,0x10
    0x2a2478c: mov    r15d,esi
    0x2a2478f: mov    rbx,rdi
    0x2a24792: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24796: test   rdi,rdi
    0x2a24799: je     2a247d2
    0x2a2479b: mov    r14d,DWORD PTR [rbx+0x50]
    0x2a2479f: add    rbx,0x178
    0x2a247a6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a247ab: mov    ebp,eax
    0x2a247ad: lea    r12,[rsp+0x8]
    0x2a247b2: mov    esi,0x1
    0x2a247b7: mov    rdi,r12
    0x2a247ba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a247bf: mov    rdi,rbx
    0x2a247c2: mov    esi,r14d
    0x2a247c5: mov    edx,r15d
    0x2a247c8: mov    ecx,ebp
    0x2a247ca: mov    r8,r12
    0x2a247cd: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a247d2: add    rsp,0x10
    0x2a247d6: pop    rbx
    0x2a247d7: pop    r12
    0x2a247d9: pop    r14
    0x2a247db: pop    r15
    0x2a247dd: pop    rbp
    0x2a247de: ret
    */
    throw "TODO: reconstruct 0x2a24780";
}
// XP2 pending 0x2a247e0
void GameCore::GameSummary::Instance::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType) {
    /* XP2 assembly
    0x2a247e0: push   rbp
    0x2a247e1: push   r15
    0x2a247e3: push   r14
    0x2a247e5: push   r12
    0x2a247e7: push   rbx
    0x2a247e8: sub    rsp,0x10
    0x2a247ec: mov    rbx,rdi
    0x2a247ef: test   rsi,rsi
    0x2a247f2: je     2a24843
    0x2a247f4: mov    rax,QWORD PTR [rbx+0x8]
    0x2a247f8: test   rax,rax
    0x2a247fb: je     2a24843
    0x2a247fd: mov    r14d,DWORD PTR [rbx+0x54]
    0x2a24801: mov    rdi,rsi
    0x2a24804: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2a24809: mov    r15d,eax
    0x2a2480c: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24810: lea    rbx,[rbx+0x178]
    0x2a24817: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a2481c: mov    ebp,eax
    0x2a2481e: lea    r12,[rsp+0x8]
    0x2a24823: mov    esi,0x1
    0x2a24828: mov    rdi,r12
    0x2a2482b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24830: mov    rdi,rbx
    0x2a24833: mov    esi,r14d
    0x2a24836: mov    edx,r15d
    0x2a24839: mov    ecx,ebp
    0x2a2483b: mov    r8,r12
    0x2a2483e: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24843: add    rsp,0x10
    0x2a24847: pop    rbx
    0x2a24848: pop    r12
    0x2a2484a: pop    r14
    0x2a2484c: pop    r15
    0x2a2484e: pop    rbp
    0x2a2484f: ret
    */
    throw "TODO: reconstruct 0x2a247e0";
}
// XP2 pending 0x2a242c0
void GameCore::GameSummary::Instance::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2a242c0: push   rbp
    0x2a242c1: push   r15
    0x2a242c3: push   r14
    0x2a242c5: push   r13
    0x2a242c7: push   r12
    0x2a242c9: push   rbx
    0x2a242ca: sub    rsp,0x18
    0x2a242ce: mov    rbp,rdx
    0x2a242d1: mov    rbx,rdi
    0x2a242d4: test   rbp,rbp
    0x2a242d7: je     2a24351
    0x2a242d9: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a242dd: test   rdi,rdi
    0x2a242e0: je     2a24351
    0x2a242e2: mov    DWORD PTR [rsp+0x4],esi
    0x2a242e6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a242eb: mov    r15d,eax
    0x2a242ee: lea    r12,[rbx+0x178]
    0x2a242f5: mov    r13d,DWORD PTR [rbx+0x28]
    0x2a242f9: mov    rdi,rbp
    0x2a242fc: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a24301: mov    ebp,eax
    0x2a24303: lea    r14,[rsp+0x10]
    0x2a24308: mov    esi,0x1
    0x2a2430d: mov    rdi,r14
    0x2a24310: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24315: mov    rdi,r12
    0x2a24318: mov    esi,r13d
    0x2a2431b: mov    edx,ebp
    0x2a2431d: mov    ecx,r15d
    0x2a24320: mov    r8,r14
    0x2a24323: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24328: mov    ebx,DWORD PTR [rbx+0x2c]
    0x2a2432b: lea    rbp,[rsp+0x8]
    0x2a24330: mov    esi,0x1
    0x2a24335: mov    rdi,rbp
    0x2a24338: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a2433d: mov    rdi,r12
    0x2a24340: mov    esi,ebx
    0x2a24342: mov    edx,DWORD PTR [rsp+0x4]
    0x2a24346: mov    ecx,r15d
    0x2a24349: mov    r8,rbp
    0x2a2434c: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24351: add    rsp,0x18
    0x2a24355: pop    rbx
    0x2a24356: pop    r12
    0x2a24358: pop    r13
    0x2a2435a: pop    r14
    0x2a2435c: pop    r15
    0x2a2435e: pop    rbp
    0x2a2435f: ret
    */
    throw "TODO: reconstruct 0x2a242c0";
}
// XP2 pending 0x2a24360
void GameCore::GameSummary::Instance::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2a24360: push   rbp
    0x2a24361: push   r15
    0x2a24363: push   r14
    0x2a24365: push   r12
    0x2a24367: push   rbx
    0x2a24368: sub    rsp,0x10
    0x2a2436c: mov    rbx,rdi
    0x2a2436f: test   rdx,rdx
    0x2a24372: je     2a243c3
    0x2a24374: mov    rax,QWORD PTR [rbx+0x8]
    0x2a24378: test   rax,rax
    0x2a2437b: je     2a243c3
    0x2a2437d: mov    r14d,DWORD PTR [rbx+0x2c]
    0x2a24381: mov    rdi,rdx
    0x2a24384: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2a24389: mov    r15d,eax
    0x2a2438c: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24390: lea    rbx,[rbx+0x178]
    0x2a24397: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a2439c: mov    ebp,eax
    0x2a2439e: lea    r12,[rsp+0x8]
    0x2a243a3: mov    esi,0xffffffff
    0x2a243a8: mov    rdi,r12
    0x2a243ab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a243b0: mov    rdi,rbx
    0x2a243b3: mov    esi,r14d
    0x2a243b6: mov    edx,r15d
    0x2a243b9: mov    ecx,ebp
    0x2a243bb: mov    r8,r12
    0x2a243be: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a243c3: add    rsp,0x10
    0x2a243c7: pop    rbx
    0x2a243c8: pop    r12
    0x2a243ca: pop    r14
    0x2a243cc: pop    r15
    0x2a243ce: pop    rbp
    0x2a243cf: ret
    */
    throw "TODO: reconstruct 0x2a24360";
}
// XP2 pending 0x2a243d0
void GameCore::GameSummary::Instance::OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2a243d0: push   rbp
    0x2a243d1: push   r15
    0x2a243d3: push   r14
    0x2a243d5: push   r12
    0x2a243d7: push   rbx
    0x2a243d8: sub    rsp,0x10
    0x2a243dc: mov    ebp,esi
    0x2a243de: mov    rbx,rdi
    0x2a243e1: test   rdx,rdx
    0x2a243e4: je     2a24427
    0x2a243e6: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a243ea: test   rdi,rdi
    0x2a243ed: je     2a24427
    0x2a243ef: mov    r14d,DWORD PTR [rbx+0x30]
    0x2a243f3: add    rbx,0x178
    0x2a243fa: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a243ff: mov    r15d,eax
    0x2a24402: lea    r12,[rsp+0x8]
    0x2a24407: mov    esi,0x1
    0x2a2440c: mov    rdi,r12
    0x2a2440f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24414: mov    rdi,rbx
    0x2a24417: mov    esi,r14d
    0x2a2441a: mov    edx,ebp
    0x2a2441c: mov    ecx,r15d
    0x2a2441f: mov    r8,r12
    0x2a24422: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24427: add    rsp,0x10
    0x2a2442b: pop    rbx
    0x2a2442c: pop    r12
    0x2a2442e: pop    r14
    0x2a24430: pop    r15
    0x2a24432: pop    rbp
    0x2a24433: ret
    */
    throw "TODO: reconstruct 0x2a243d0";
}
// XP2 pending 0x2a24850
void GameCore::GameSummary::Instance::OnCityNameChanged(const GameCore::City::Instance & city) {
    /* XP2 assembly
    0x2a24850: push   rbp
    0x2a24851: push   r15
    0x2a24853: push   r14
    0x2a24855: push   r13
    0x2a24857: push   r12
    0x2a24859: push   rbx
    0x2a2485a: sub    rsp,0x48
    0x2a2485e: mov    r15,rsi
    0x2a24861: add    rdi,0x90
    0x2a24868: mov    QWORD PTR [rsp+0x8],rdi
    0x2a2486d: call   1e8ed30 <GameCore::GameSummary::Repository::GetObjects() const@plt>
    0x2a24872: lea    rbp,[rsp+0x18]
    0x2a24877: mov    rdi,rbp
    0x2a2487a: mov    rsi,rax
    0x2a2487d: call   1e4cbf0 <std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::deque(std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > const&)@plt>
    0x2a24882: mov    rdi,rbp
    0x2a24885: call   1fb0620 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin()@plt>
    0x2a2488a: mov    r12,rax
    0x2a2488d: mov    rbx,rdx
    0x2a24890: mov    rdi,rbp
    0x2a24893: call   1ea6d20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end()@plt>
    0x2a24898: mov    r13,rdx
    0x2a2489b: cmp    rbx,r13
    0x2a2489e: je     2a2491b
    0x2a248a0: lea    r14,[rip+0x52e5da]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2a248a7: nop    WORD PTR [rax+rax*1+0x0]
    0x2a248b0: lea    rdi,[rbx+0x8]
    0x2a248b4: mov    rsi,r14
    0x2a248b7: call   1e35320 <GameCore::GameSummary::InternedString::matches(char const*) const@plt>
    0x2a248bc: test   al,al
    0x2a248be: je     2a248fa
    0x2a248c0: lea    rbp,[rsp+0x10]
    0x2a248c5: mov    rdi,rbp
    0x2a248c8: mov    rsi,r15
    0x2a248cb: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2a248d0: lea    rdi,[rbx+0x30]
    0x2a248d4: mov    rsi,rbp
    0x2a248d7: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2a248dc: test   al,al
    0x2a248de: je     2a248fa
    0x2a248e0: mov    rax,QWORD PTR [r15]
    0x2a248e3: mov    rdi,r15
    0x2a248e6: call   QWORD PTR [rax+0x30]
    0x2a248e9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a248ee: mov    rsi,rax
    0x2a248f1: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2a248f6: mov    QWORD PTR [rbx+0x10],rax
    0x2a248fa: add    rbx,0x38
    0x2a248fe: mov    rax,rbx
    0x2a24901: sub    rax,QWORD PTR [r12]
    0x2a24905: cmp    rax,0xff8
    0x2a2490b: jne    2a24916
    0x2a2490d: mov    rbx,QWORD PTR [r12+0x8]
    0x2a24912: add    r12,0x8
    0x2a24916: cmp    r13,rbx
    0x2a24919: jne    2a248b0
    0x2a2491b: lea    rdi,[rsp+0x18]
    0x2a24920: call   1e388c0 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::~__deque_base()@plt>
    0x2a24925: add    rsp,0x48
    0x2a24929: pop    rbx
    0x2a2492a: pop    r12
    0x2a2492c: pop    r13
    0x2a2492e: pop    r14
    0x2a24930: pop    r15
    0x2a24932: pop    rbp
    0x2a24933: ret
    0x2a24934: jmp    2a24938
    0x2a24936: jmp    2a24938
    0x2a24938: mov    rbx,rax
    0x2a2493b: lea    rdi,[rsp+0x18]
    0x2a24940: call   1e388c0 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::~__deque_base()@plt>
    0x2a24945: mov    rdi,rbx
    0x2a24948: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a24850";
}
// XP2 pending 0x2a24950
void GameCore::GameSummary::Instance::OnGovernorAppointed(const GameCore::Governor::Instance * governor) {
    /* XP2 assembly
    0x2a24950: push   rbp
    0x2a24951: push   r15
    0x2a24953: push   r14
    0x2a24955: push   r12
    0x2a24957: push   rbx
    0x2a24958: sub    rsp,0x10
    0x2a2495c: mov    rbx,rdi
    0x2a2495f: test   rsi,rsi
    0x2a24962: je     2a249b3
    0x2a24964: mov    rax,QWORD PTR [rbx+0x8]
    0x2a24968: test   rax,rax
    0x2a2496b: je     2a249b3
    0x2a2496d: mov    r14d,DWORD PTR [rbx+0x68]
    0x2a24971: mov    rdi,rsi
    0x2a24974: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x2a24979: mov    r15d,eax
    0x2a2497c: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a24980: lea    rbx,[rbx+0x178]
    0x2a24987: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a2498c: mov    ebp,eax
    0x2a2498e: lea    r12,[rsp+0x8]
    0x2a24993: mov    esi,0x1
    0x2a24998: mov    rdi,r12
    0x2a2499b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a249a0: mov    rdi,rbx
    0x2a249a3: mov    esi,r14d
    0x2a249a6: mov    edx,r15d
    0x2a249a9: mov    ecx,ebp
    0x2a249ab: mov    r8,r12
    0x2a249ae: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a249b3: add    rsp,0x10
    0x2a249b7: pop    rbx
    0x2a249b8: pop    r12
    0x2a249ba: pop    r14
    0x2a249bc: pop    r15
    0x2a249be: pop    rbp
    0x2a249bf: ret
    */
    throw "TODO: reconstruct 0x2a24950";
}
// XP2 pending 0x2a249c0
void GameCore::GameSummary::Instance::OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion) {
    /* XP2 assembly
    0x2a249c0: push   rbp
    0x2a249c1: push   r15
    0x2a249c3: push   r14
    0x2a249c5: push   r12
    0x2a249c7: push   rbx
    0x2a249c8: sub    rsp,0x10
    0x2a249cc: mov    rbx,rdi
    0x2a249cf: test   rsi,rsi
    0x2a249d2: je     2a24a23
    0x2a249d4: mov    rax,QWORD PTR [rbx+0x8]
    0x2a249d8: test   rax,rax
    0x2a249db: je     2a24a23
    0x2a249dd: mov    r14d,DWORD PTR [rbx+0x6c]
    0x2a249e1: mov    rdi,rsi
    0x2a249e4: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x2a249e9: mov    r15d,eax
    0x2a249ec: mov    rdi,QWORD PTR [rbx+0x8]
    0x2a249f0: lea    rbx,[rbx+0x178]
    0x2a249f7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a249fc: mov    ebp,eax
    0x2a249fe: lea    r12,[rsp+0x8]
    0x2a24a03: mov    esi,0x1
    0x2a24a08: mov    rdi,r12
    0x2a24a0b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a24a10: mov    rdi,rbx
    0x2a24a13: mov    esi,r14d
    0x2a24a16: mov    edx,r15d
    0x2a24a19: mov    ecx,ebp
    0x2a24a1b: mov    r8,r12
    0x2a24a1e: call   1e7e1d0 <GameCore::Shared::GameSummaryRepository::AddValueToDataSet(unsigned int, unsigned int, unsigned int, FixedPointT<8u>)@plt>
    0x2a24a23: add    rsp,0x10
    0x2a24a27: pop    rbx
    0x2a24a28: pop    r12
    0x2a24a2a: pop    r14
    0x2a24a2c: pop    r15
    0x2a24a2e: pop    rbp
    0x2a24a2f: ret
    */
    throw "TODO: reconstruct 0x2a249c0";
}
#endif // XP2 scaffold
