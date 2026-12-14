
#if 0 // XP2 scaffold
// GameCore::GameSummary::GeneralPlayerDataProvider
// XP2 pending 0x26458a0
GameCore::GameSummary::GeneralPlayerDataProvider::~GeneralPlayerDataProvider() {
    /* XP2 assembly
    0x26458a0: push   rbx
    0x26458a1: mov    rbx,rdi
    0x26458a4: call   1ed04c0 <GameCore::GameSummary::TurnDataProvider::~TurnDataProvider()@plt>
    0x26458a9: mov    rdi,rbx
    0x26458ac: pop    rbx
    0x26458ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26458a0";
}
// XP2 pending 0x26459e0
GameCore::GameSummary::GeneralPlayerDataProvider::GeneralPlayerDataProvider() {
    /* XP2 assembly
    0x26459e0: push   rbx
    0x26459e1: mov    rbx,rdi
    0x26459e4: call   1f6e210 <GameCore::GameSummary::TurnDataProvider::TurnDataProvider()@plt>
    0x26459e9: mov    rax,QWORD PTR [rip+0x14da700]        # 3b200f0 <vtable for GameCore::GameSummary::GeneralPlayerDataProvider+0x76920>
    0x26459f0: add    rax,0x10
    0x26459f4: mov    QWORD PTR [rbx],rax
    0x26459f7: pop    rbx
    0x26459f8: ret
    */
    throw "TODO: reconstruct 0x26459e0";
}
// XP2 pending 0x2642c80
void GameCore::GameSummary::GeneralPlayerDataProvider::ProvideData() {
    /* XP2 assembly
    0x2642c80: push   r15
    0x2642c82: push   r14
    0x2642c84: push   rbx
    0x2642c85: mov    r14,rdi
    0x2642c88: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2642c8d: mov    rbx,rax
    0x2642c90: test   rbx,rbx
    0x2642c93: je     2642cf8
    0x2642c95: mov    rdi,r14
    0x2642c98: mov    rsi,rbx
    0x2642c9b: call   1ed4c80 <GameCore::GameSummary::GeneralPlayerDataProvider::ProvideGameData(GameCore::Game::Instance&)@plt>
    0x2642ca0: mov    rdi,rbx
    0x2642ca3: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2642ca8: mov    rdi,rax
    0x2642cab: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2642cb0: mov    r15,rax
    0x2642cb3: mov    rdi,r15
    0x2642cb6: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2642cbb: mov    rbx,rax
    0x2642cbe: mov    rdi,r15
    0x2642cc1: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2642cc6: mov    r15,rax
    0x2642cc9: cmp    rbx,r15
    0x2642ccc: je     2642cf8
    0x2642cce: xchg   ax,ax
    0x2642cd0: mov    rsi,QWORD PTR [rbx]
    0x2642cd3: test   rsi,rsi
    0x2642cd6: je     2642cef
    0x2642cd8: mov    rdi,r14
    0x2642cdb: call   1e79c00 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::Player::Instance const&) const@plt>
    0x2642ce0: test   al,al
    0x2642ce2: je     2642cef
    0x2642ce4: mov    rsi,QWORD PTR [rbx]
    0x2642ce7: mov    rdi,r14
    0x2642cea: call   1efa660 <GameCore::GameSummary::GeneralPlayerDataProvider::ProvidePlayerData(GameCore::Player::Instance&)@plt>
    0x2642cef: add    rbx,0x8
    0x2642cf3: cmp    r15,rbx
    0x2642cf6: jne    2642cd0
    0x2642cf8: pop    rbx
    0x2642cf9: pop    r14
    0x2642cfb: pop    r15
    0x2642cfd: ret
    */
    throw "TODO: reconstruct 0x2642c80";
}
// XP2 pending 0x2642e40
bool GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2642e40: push   r15
    0x2642e42: push   r14
    0x2642e44: push   r12
    0x2642e46: push   rbx
    0x2642e47: sub    rsp,0x2e8
    0x2642e4e: mov    r14,rsi
    0x2642e51: mov    r15,rdi
    0x2642e54: mov    rdi,r14
    0x2642e57: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2642e5c: lea    rbx,[rax+0x1f8]
    0x2642e63: lea    r12,[rsp+0x2b0]
    0x2642e6b: mov    rdi,r12
    0x2642e6e: mov    rsi,r15
    0x2642e71: call   2643530 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_0, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_0)>
    0x2642e76: mov    rdi,rsp
    0x2642e79: mov    rsi,rbx
    0x2642e7c: mov    rdx,r12
    0x2642e7f: call   1ebb460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x2642e84: mov    rsi,rsp
    0x2642e87: mov    rdi,r15
    0x2642e8a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2642e8f: mov    rdi,rsp
    0x2642e92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2642e97: lea    rdi,[rsp+0x2b0]
    0x2642e9f: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2642ea4: mov    rdi,r14
    0x2642ea7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2642eac: lea    rbx,[rax+0x288]
    0x2642eb3: lea    r12,[rsp+0x280]
    0x2642ebb: mov    rdi,r12
    0x2642ebe: mov    rsi,r15
    0x2642ec1: call   2643550 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_1, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_1)>
    0x2642ec6: mov    rdi,rsp
    0x2642ec9: mov    rsi,rbx
    0x2642ecc: mov    rdx,r12
    0x2642ecf: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x2642ed4: mov    rsi,rsp
    0x2642ed7: mov    rdi,r15
    0x2642eda: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2642edf: mov    rdi,rsp
    0x2642ee2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2642ee7: lea    rdi,[rsp+0x280]
    0x2642eef: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x2642ef4: mov    rdi,r14
    0x2642ef7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2642efc: lea    rbx,[rax+0x2d0]
    0x2642f03: lea    r12,[rsp+0x250]
    0x2642f0b: mov    rdi,r12
    0x2642f0e: mov    rsi,r15
    0x2642f11: call   2643570 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_2, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_2)>
    0x2642f16: mov    rdi,rsp
    0x2642f19: mov    rsi,rbx
    0x2642f1c: mov    rdx,r12
    0x2642f1f: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2642f24: mov    rsi,rsp
    0x2642f27: mov    rdi,r15
    0x2642f2a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2642f2f: mov    rdi,rsp
    0x2642f32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2642f37: lea    rdi,[rsp+0x250]
    0x2642f3f: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2642f44: mov    rdi,r14
    0x2642f47: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2642f4c: lea    rbx,[rax+0x300]
    0x2642f53: lea    r12,[rsp+0x220]
    0x2642f5b: mov    rdi,r12
    0x2642f5e: mov    rsi,r15
    0x2642f61: call   2643590 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_3, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_3)>
    0x2642f66: mov    rdi,rsp
    0x2642f69: mov    rsi,rbx
    0x2642f6c: mov    rdx,r12
    0x2642f6f: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2642f74: mov    rsi,rsp
    0x2642f77: mov    rdi,r15
    0x2642f7a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2642f7f: mov    rdi,rsp
    0x2642f82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2642f87: lea    rdi,[rsp+0x220]
    0x2642f8f: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2642f94: mov    rdi,r14
    0x2642f97: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2642f9c: lea    rbx,[rax+0x3a8]
    0x2642fa3: lea    r12,[rsp+0x1f0]
    0x2642fab: mov    rdi,r12
    0x2642fae: mov    rsi,r15
    0x2642fb1: call   26435b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_4, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_4)>
    0x2642fb6: mov    rdi,rsp
    0x2642fb9: mov    rsi,rbx
    0x2642fbc: mov    rdx,r12
    0x2642fbf: call   1ed63b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>)@plt>
    0x2642fc4: mov    rsi,rsp
    0x2642fc7: mov    rdi,r15
    0x2642fca: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2642fcf: mov    rdi,rsp
    0x2642fd2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2642fd7: lea    rdi,[rsp+0x1f0]
    0x2642fdf: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x2642fe4: mov    rdi,r14
    0x2642fe7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2642fec: lea    rbx,[rax+0x4c8]
    0x2642ff3: lea    r12,[rsp+0x1c0]
    0x2642ffb: mov    rdi,r12
    0x2642ffe: mov    rsi,r15
    0x2643001: call   26435d0 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_5, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_5)>
    0x2643006: mov    rdi,rsp
    0x2643009: mov    rsi,rbx
    0x264300c: mov    rdx,r12
    0x264300f: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x2643014: mov    rsi,rsp
    0x2643017: mov    rdi,r15
    0x264301a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x264301f: mov    rdi,rsp
    0x2643022: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643027: lea    rdi,[rsp+0x1c0]
    0x264302f: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2643034: mov    rdi,r14
    0x2643037: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x264303c: lea    rbx,[rax+0x528]
    0x2643043: lea    r12,[rsp+0x190]
    0x264304b: mov    rdi,r12
    0x264304e: mov    rsi,r15
    0x2643051: call   26435f0 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_6, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_6)>
    0x2643056: mov    rdi,rsp
    0x2643059: mov    rsi,rbx
    0x264305c: mov    rdx,r12
    0x264305f: call   1ecd9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*, bool)>)@plt>
    0x2643064: mov    rsi,rsp
    0x2643067: mov    rdi,r15
    0x264306a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x264306f: mov    rdi,rsp
    0x2643072: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643077: lea    rdi,[rsp+0x190]
    0x264307f: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2643084: mov    rdi,r14
    0x2643087: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x264308c: lea    rbx,[rax+0x678]
    0x2643093: lea    r12,[rsp+0x160]
    0x264309b: mov    rdi,r12
    0x264309e: mov    rsi,r15
    0x26430a1: call   2643610 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_7, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_7)>
    0x26430a6: mov    rdi,rsp
    0x26430a9: mov    rsi,rbx
    0x26430ac: mov    rdx,r12
    0x26430af: call   1ed14c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>)@plt>
    0x26430b4: mov    rsi,rsp
    0x26430b7: mov    rdi,r15
    0x26430ba: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x26430bf: mov    rdi,rsp
    0x26430c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26430c7: lea    rdi,[rsp+0x160]
    0x26430cf: call   1f454b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x26430d4: mov    rdi,r14
    0x26430d7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26430dc: lea    rbx,[rax+0x7b0]
    0x26430e3: lea    r12,[rsp+0x130]
    0x26430eb: mov    rdi,r12
    0x26430ee: mov    rsi,r15
    0x26430f1: call   2643630 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_8, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_8)>
    0x26430f6: mov    rdi,rsp
    0x26430f9: mov    rsi,rbx
    0x26430fc: mov    rdx,r12
    0x26430ff: call   1f144a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>)@plt>
    0x2643104: mov    rsi,rsp
    0x2643107: mov    rdi,r15
    0x264310a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x264310f: mov    rdi,rsp
    0x2643112: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643117: lea    rdi,[rsp+0x130]
    0x264311f: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x2643124: mov    rdi,r14
    0x2643127: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x264312c: lea    rbx,[rax+0xf18]
    0x2643133: lea    r12,[rsp+0x100]
    0x264313b: mov    rdi,r12
    0x264313e: mov    rsi,r15
    0x2643141: call   2643650 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_9, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_9)>
    0x2643146: mov    rdi,rsp
    0x2643149: mov    rsi,rbx
    0x264314c: mov    rdx,r12
    0x264314f: call   1f88630 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>)@plt>
    0x2643154: mov    rsi,rsp
    0x2643157: mov    rdi,r15
    0x264315a: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x264315f: mov    rdi,rsp
    0x2643162: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643167: lea    rdi,[rsp+0x100]
    0x264316f: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x2643174: mov    rdi,r14
    0x2643177: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x264317c: lea    rbx,[rax+0x1500]
    0x2643183: lea    r12,[rsp+0xd0]
    0x264318b: mov    rdi,r12
    0x264318e: mov    rsi,r15
    0x2643191: call   2643670 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_10, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_10)>
    0x2643196: mov    rdi,rsp
    0x2643199: mov    rsi,rbx
    0x264319c: mov    rdx,r12
    0x264319f: call   1f171c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>)@plt>
    0x26431a4: mov    rsi,rsp
    0x26431a7: mov    rdi,r15
    0x26431aa: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x26431af: mov    rdi,rsp
    0x26431b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26431b7: lea    rdi,[rsp+0xd0]
    0x26431bf: call   1e74170 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x26431c4: mov    rdi,r14
    0x26431c7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26431cc: lea    rbx,[rax+0x1758]
    0x26431d3: lea    r12,[rsp+0xa0]
    0x26431db: mov    rdi,r12
    0x26431de: mov    rsi,r15
    0x26431e1: call   2643690 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_11, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_11)>
    0x26431e6: mov    rdi,rsp
    0x26431e9: mov    rsi,rbx
    0x26431ec: mov    rdx,r12
    0x26431ef: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x26431f4: mov    rsi,rsp
    0x26431f7: mov    rdi,r15
    0x26431fa: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x26431ff: mov    rdi,rsp
    0x2643202: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643207: lea    rdi,[rsp+0xa0]
    0x264320f: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2643214: mov    rdi,r14
    0x2643217: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x264321c: lea    rbx,[rax+0x1428]
    0x2643223: lea    r12,[rsp+0x70]
    0x2643228: mov    rdi,r12
    0x264322b: mov    rsi,r15
    0x264322e: call   26436b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_12, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_12)>
    0x2643233: mov    rdi,rsp
    0x2643236: mov    rsi,rbx
    0x2643239: mov    rdx,r12
    0x264323c: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2643241: mov    rsi,rsp
    0x2643244: mov    rdi,r15
    0x2643247: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x264324c: mov    rdi,rsp
    0x264324f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643254: lea    rdi,[rsp+0x70]
    0x2643259: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x264325e: mov    rdi,r14
    0x2643261: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2643266: lea    rbx,[rax+0x14e8]
    0x264326d: lea    r12,[rsp+0x40]
    0x2643272: mov    rdi,r12
    0x2643275: mov    rsi,r15
    0x2643278: call   26436d0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_13, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_13)>
    0x264327d: mov    rdi,rsp
    0x2643280: mov    rsi,rbx
    0x2643283: mov    rdx,r12
    0x2643286: call   1e5f2f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>)@plt>
    0x264328b: mov    rsi,rsp
    0x264328e: mov    rdi,r15
    0x2643291: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2643296: mov    rdi,rsp
    0x2643299: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x264329e: lea    rdi,[rsp+0x40]
    0x26432a3: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x26432a8: mov    rdi,r14
    0x26432ab: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26432b0: lea    rbx,[rax+0xcc0]
    0x26432b7: lea    r14,[rsp+0x10]
    0x26432bc: mov    rdi,r14
    0x26432bf: mov    rsi,r15
    0x26432c2: call   26436f0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_14, void>(GameCore::GameSummary::GeneralPlayerDataProvider::Initialize(GameCore::Game::Instance&)::$_14)>
    0x26432c7: mov    rdi,rsp
    0x26432ca: mov    rsi,rbx
    0x26432cd: mov    rdx,r14
    0x26432d0: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x26432d5: mov    rsi,rsp
    0x26432d8: mov    rdi,r15
    0x26432db: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x26432e0: mov    rdi,rsp
    0x26432e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26432e8: lea    rdi,[rsp+0x10]
    0x26432ed: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x26432f2: mov    al,0x1
    0x26432f4: add    rsp,0x2e8
    0x26432fb: pop    rbx
    0x26432fc: pop    r12
    0x26432fe: pop    r14
    0x2643300: pop    r15
    0x2643302: ret
    0x2643303: mov    rbx,rax
    0x2643306: mov    rdi,rsp
    0x2643309: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x264330e: jmp    2643313
    0x2643310: mov    rbx,rax
    0x2643313: lea    rdi,[rsp+0x10]
    0x2643318: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x264331d: mov    rdi,rbx
    0x2643320: call   1f76d40 <_Unwind_Resume@plt>
    0x2643325: mov    rbx,rax
    0x2643328: mov    rdi,rsp
    0x264332b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643330: jmp    2643335
    0x2643332: mov    rbx,rax
    0x2643335: lea    rdi,[rsp+0x40]
    0x264333a: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x264333f: mov    rdi,rbx
    0x2643342: call   1f76d40 <_Unwind_Resume@plt>
    0x2643347: mov    rbx,rax
    0x264334a: mov    rdi,rsp
    0x264334d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643352: jmp    2643357
    0x2643354: mov    rbx,rax
    0x2643357: lea    rdi,[rsp+0x70]
    0x264335c: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2643361: mov    rdi,rbx
    0x2643364: call   1f76d40 <_Unwind_Resume@plt>
    0x2643369: mov    rbx,rax
    0x264336c: mov    rdi,rsp
    0x264336f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643374: jmp    2643379
    0x2643376: mov    rbx,rax
    0x2643379: lea    rdi,[rsp+0xa0]
    0x2643381: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2643386: mov    rdi,rbx
    0x2643389: call   1f76d40 <_Unwind_Resume@plt>
    0x264338e: mov    rbx,rax
    0x2643391: mov    rdi,rsp
    0x2643394: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643399: jmp    264339e
    0x264339b: mov    rbx,rax
    0x264339e: lea    rdi,[rsp+0xd0]
    0x26433a6: call   1e74170 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x26433ab: mov    rdi,rbx
    0x26433ae: call   1f76d40 <_Unwind_Resume@plt>
    0x26433b3: mov    rbx,rax
    0x26433b6: mov    rdi,rsp
    0x26433b9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26433be: jmp    26433c3
    0x26433c0: mov    rbx,rax
    0x26433c3: lea    rdi,[rsp+0x100]
    0x26433cb: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x26433d0: mov    rdi,rbx
    0x26433d3: call   1f76d40 <_Unwind_Resume@plt>
    0x26433d8: mov    rbx,rax
    0x26433db: mov    rdi,rsp
    0x26433de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26433e3: jmp    26433e8
    0x26433e5: mov    rbx,rax
    0x26433e8: lea    rdi,[rsp+0x130]
    0x26433f0: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x26433f5: mov    rdi,rbx
    0x26433f8: call   1f76d40 <_Unwind_Resume@plt>
    0x26433fd: mov    rbx,rax
    0x2643400: mov    rdi,rsp
    0x2643403: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643408: jmp    264340d
    0x264340a: mov    rbx,rax
    0x264340d: lea    rdi,[rsp+0x160]
    0x2643415: call   1f454b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x264341a: mov    rdi,rbx
    0x264341d: call   1f76d40 <_Unwind_Resume@plt>
    0x2643422: mov    rbx,rax
    0x2643425: mov    rdi,rsp
    0x2643428: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x264342d: jmp    2643432
    0x264342f: mov    rbx,rax
    0x2643432: lea    rdi,[rsp+0x190]
    0x264343a: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x264343f: mov    rdi,rbx
    0x2643442: call   1f76d40 <_Unwind_Resume@plt>
    0x2643447: mov    rbx,rax
    0x264344a: mov    rdi,rsp
    0x264344d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643452: jmp    2643457
    0x2643454: mov    rbx,rax
    0x2643457: lea    rdi,[rsp+0x1c0]
    0x264345f: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2643464: mov    rdi,rbx
    0x2643467: call   1f76d40 <_Unwind_Resume@plt>
    0x264346c: mov    rbx,rax
    0x264346f: mov    rdi,rsp
    0x2643472: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2643477: jmp    264347c
    0x2643479: mov    rbx,rax
    0x264347c: lea    rdi,[rsp+0x1f0]
    0x2643484: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x2643489: mov    rdi,rbx
    0x264348c: call   1f76d40 <_Unwind_Resume@plt>
    0x2643491: mov    rbx,rax
    0x2643494: mov    rdi,rsp
    0x2643497: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x264349c: jmp    26434a1
    0x264349e: mov    rbx,rax
    0x26434a1: lea    rdi,[rsp+0x220]
    0x26434a9: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x26434ae: mov    rdi,rbx
    0x26434b1: call   1f76d40 <_Unwind_Resume@plt>
    0x26434b6: mov    rbx,rax
    0x26434b9: mov    rdi,rsp
    0x26434bc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26434c1: jmp    26434c6
    0x26434c3: mov    rbx,rax
    0x26434c6: lea    rdi,[rsp+0x250]
    0x26434ce: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x26434d3: mov    rdi,rbx
    0x26434d6: call   1f76d40 <_Unwind_Resume@plt>
    0x26434db: mov    rbx,rax
    0x26434de: mov    rdi,rsp
    0x26434e1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26434e6: jmp    26434eb
    0x26434e8: mov    rbx,rax
    0x26434eb: lea    rdi,[rsp+0x280]
    0x26434f3: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x26434f8: mov    rdi,rbx
    0x26434fb: call   1f76d40 <_Unwind_Resume@plt>
    0x2643500: mov    rbx,rax
    0x2643503: mov    rdi,rsp
    0x2643506: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x264350b: jmp    2643510
    0x264350d: mov    rbx,rax
    0x2643510: lea    rdi,[rsp+0x2b0]
    0x2643518: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x264351d: mov    rdi,rbx
    0x2643520: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2642e40";
}
// XP2 pending 0x2643710
void GameCore::GameSummary::GeneralPlayerDataProvider::CollectGameTurnData(GameCore::Game::Instance & game, int iTurn) {
    /* XP2 assembly
    0x2643710: push   rbp
    0x2643711: push   r15
    0x2643713: push   r14
    0x2643715: push   r13
    0x2643717: push   r12
    0x2643719: push   rbx
    0x264371a: sub    rsp,0x18
    0x264371e: mov    r15d,edx
    0x2643721: mov    rbx,rsi
    0x2643724: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2643729: mov    QWORD PTR [rsp+0x10],rax
    0x264372e: mov    rdi,rax
    0x2643731: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2643736: mov    r12,rax
    0x2643739: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x264373e: mov    rdi,rax
    0x2643741: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x2643746: mov    r14,rax
    0x2643749: mov    rdi,r14
    0x264374c: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2643751: mov    rbp,rax
    0x2643754: mov    rdi,r14
    0x2643757: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x264375c: cmp    rbp,rax
    0x264375f: je     2643825
    0x2643765: mov    QWORD PTR [rsp+0x8],rax
    0x264376a: nop    WORD PTR [rax+rax*1+0x0]
    0x2643770: mov    esi,DWORD PTR [rbp+0x4]
    0x2643773: mov    rdi,rbx
    0x2643776: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x264377b: mov    r13d,r15d
    0x264377e: mov    r15,rax
    0x2643781: mov    esi,DWORD PTR [rbp+0x0]
    0x2643784: mov    rdi,QWORD PTR [rsp+0x10]
    0x2643789: call   1f210e0 <GameCore::GameSummary::Instance::GetReligionObjectId(GameCore::ReligionTypes)@plt>
    0x264378e: mov    r14d,eax
    0x2643791: mov    rdi,rbp
    0x2643794: call   1e63410 <GameCore::Game::ReligionData::GetNumBeliefs() const@plt>
    0x2643799: mov    rdi,r12
    0x264379c: lea    rsi,[rip+0x7f34de]        # 2e36c81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1061>
    0x26437a3: mov    edx,r14d
    0x26437a6: mov    ecx,r13d
    0x26437a9: mov    r8d,eax
    0x26437ac: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x26437b1: mov    rdi,r15
    0x26437b4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x26437b9: mov    esi,0x1
    0x26437be: xor    edx,edx
    0x26437c0: mov    rdi,rax
    0x26437c3: call   1f6ccd0 <GameCore::Player::Stats::GetNumFollowers(bool, bool) const@plt>
    0x26437c8: mov    rdi,r12
    0x26437cb: lea    rsi,[rip+0x937eda]        # 2f7b6ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x4c>
    0x26437d2: mov    edx,r14d
    0x26437d5: mov    ecx,r13d
    0x26437d8: mov    r8d,eax
    0x26437db: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x26437e0: mov    rdi,r15
    0x26437e3: mov    r15d,r13d
    0x26437e6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x26437eb: mov    esi,0x1
    0x26437f0: mov    rdi,rax
    0x26437f3: call   1fa3f50 <GameCore::Player::Stats::GetNumCitiesFollowingReligion(bool) const@plt>
    0x26437f8: mov    rdi,r12
    0x26437fb: lea    rsi,[rip+0x7f073e]        # 2e33f40 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x160>
    0x2643802: mov    edx,r14d
    0x2643805: mov    ecx,r15d
    0x2643808: mov    r8d,eax
    0x264380b: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643810: mov    rax,QWORD PTR [rsp+0x8]
    0x2643815: add    rbp,0x90
    0x264381c: cmp    rax,rbp
    0x264381f: jne    2643770
    0x2643825: add    rsp,0x18
    0x2643829: pop    rbx
    0x264382a: pop    r12
    0x264382c: pop    r13
    0x264382e: pop    r14
    0x2643830: pop    r15
    0x2643832: pop    rbp
    0x2643833: ret
    */
    throw "TODO: reconstruct 0x2643710";
}
// XP2 pending 0x2643840
void GameCore::GameSummary::GeneralPlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int turn) {
    /* XP2 assembly
    0x2643840: push   rbp
    0x2643841: push   r15
    0x2643843: push   r14
    0x2643845: push   r13
    0x2643847: push   r12
    0x2643849: push   rbx
    0x264384a: sub    rsp,0x38
    0x264384e: mov    r13d,edx
    0x2643851: mov    r15,rsi
    0x2643854: mov    r14,rdi
    0x2643857: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x264385c: mov    rbp,rax
    0x264385f: mov    rdi,rbp
    0x2643862: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2643867: mov    r12,rax
    0x264386a: mov    rdi,r15
    0x264386d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2643872: mov    ebx,eax
    0x2643874: mov    rdi,r15
    0x2643877: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x264387c: lea    rdi,[rsp+0x20]
    0x2643881: mov    rsi,rax
    0x2643884: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2643889: mov    rdi,r15
    0x264388c: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2643891: lea    rdi,[rsp+0x18]
    0x2643896: mov    rsi,rax
    0x2643899: call   1fb9620 <GameCore::Player::Culture::GetCultureYield() const@plt>
    0x264389e: mov    rdi,r15
    0x26438a1: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26438a6: lea    rdi,[rsp+0x10]
    0x26438ab: mov    rsi,rax
    0x26438ae: call   1fb9070 <GameCore::Player::Techs::GetScienceYield() const@plt>
    0x26438b3: mov    rdi,r15
    0x26438b6: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x26438bb: lea    rdi,[rsp+0x8]
    0x26438c0: mov    rsi,rax
    0x26438c3: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x26438c8: mov    rdi,r15
    0x26438cb: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x26438d0: mov    DWORD PTR [rsp],eax
    0x26438d3: mov    rdi,rbp
    0x26438d6: mov    esi,ebx
    0x26438d8: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x26438dd: mov    ebp,eax
    0x26438df: lea    rdi,[rsp+0x20]
    0x26438e4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26438e9: lea    rsi,[rip+0x948c3b]        # 2f8c52b <rapidjson::internal::Pow10(int)::e+0xa1b>
    0x26438f0: mov    rdi,r12
    0x26438f3: mov    edx,ebp
    0x26438f5: mov    ecx,r13d
    0x26438f8: mov    r8d,eax
    0x26438fb: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643900: lea    rdi,[rsp+0x18]
    0x2643905: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x264390a: lea    rsi,[rip+0x7f064d]        # 2e33f5e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x17e>
    0x2643911: mov    rdi,r12
    0x2643914: mov    edx,ebp
    0x2643916: mov    ecx,r13d
    0x2643919: mov    r8d,eax
    0x264391c: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643921: lea    rdi,[rsp+0x10]
    0x2643926: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x264392b: lea    rsi,[rip+0x8aae1d]        # 2eee74f <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x7f>
    0x2643932: mov    rdi,r12
    0x2643935: mov    edx,ebp
    0x2643937: mov    ecx,r13d
    0x264393a: mov    r8d,eax
    0x264393d: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643942: lea    rdi,[rsp+0x8]
    0x2643947: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x264394c: lea    rsi,[rip+0x91df7c]        # 2f618cf <Serialization::CurrentVersion+0x10b>
    0x2643953: mov    rdi,r12
    0x2643956: mov    edx,ebp
    0x2643958: mov    ecx,r13d
    0x264395b: mov    r8d,eax
    0x264395e: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643963: lea    rsi,[rip+0x7e9b99]        # 2e2d503 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b3>
    0x264396a: mov    rdi,r12
    0x264396d: mov    edx,ebp
    0x264396f: mov    ecx,r13d
    0x2643972: mov    r8d,DWORD PTR [rsp]
    0x2643976: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x264397b: mov    rdi,r15
    0x264397e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2643983: mov    rdi,rax
    0x2643986: call   1e72710 <GameCore::Player::Stats::GetBarbariansKilled() const@plt>
    0x264398b: lea    rsi,[rip+0x92400d]        # 2f6799f <Serialization::CurrentVersion+0xd3>
    0x2643992: mov    rdi,r12
    0x2643995: mov    edx,ebp
    0x2643997: mov    ecx,r13d
    0x264399a: mov    r8d,eax
    0x264399d: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x26439a2: mov    rdi,r15
    0x26439a5: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x26439aa: mov    rdi,rax
    0x26439ad: call   1f16530 <GameCore::Player::Stats::GetBarbarianCampsCleared() const@plt>
    0x26439b2: lea    rsi,[rip+0x923ffa]        # 2f679b3 <Serialization::CurrentVersion+0xe7>
    0x26439b9: mov    rdi,r12
    0x26439bc: mov    edx,ebp
    0x26439be: mov    ecx,r13d
    0x26439c1: mov    r8d,eax
    0x26439c4: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x26439c9: mov    rdi,r15
    0x26439cc: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x26439d1: mov    rdi,rax
    0x26439d4: call   1f82050 <GameCore::Player::Stats::GetNumCivicsCompleted() const@plt>
    0x26439d9: lea    rsi,[rip+0x8aad77]        # 2eee757 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x87>
    0x26439e0: mov    rdi,r12
    0x26439e3: mov    edx,ebp
    0x26439e5: mov    ecx,r13d
    0x26439e8: mov    r8d,eax
    0x26439eb: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x26439f0: mov    rdi,r15
    0x26439f3: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x26439f8: mov    rdi,rax
    0x26439fb: call   1f0d930 <GameCore::Player::Stats::GetNumTechsResearched() const@plt>
    0x2643a00: lea    rsi,[rip+0x8aad5f]        # 2eee766 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x96>
    0x2643a07: mov    rdi,r12
    0x2643a0a: mov    edx,ebp
    0x2643a0c: mov    ecx,r13d
    0x2643a0f: mov    r8d,eax
    0x2643a12: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643a17: mov    rdi,r15
    0x2643a1a: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2643a1f: mov    rdi,rax
    0x2643a22: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x2643a27: mov    ebx,eax
    0x2643a29: cmp    ebx,0xffffffff
    0x2643a2c: je     2643a9b
    0x2643a2e: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2643a33: mov    rdi,rax
    0x2643a36: mov    esi,ebx
    0x2643a38: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2643a3d: test   rax,rax
    0x2643a40: je     2643a9b
    0x2643a42: mov    rdi,rax
    0x2643a45: call   1f2c3c0 <GameCore::Definition::Government::GetGovernmentType() const@plt>
    0x2643a4a: mov    rbx,rax
    0x2643a4d: test   rbx,rbx
    0x2643a50: je     2643a9b
    0x2643a52: lea    rsi,[rip+0x91451b]        # 2f57f74 <Serialization::CurrentVersion+0x18>
    0x2643a59: mov    rdi,r12
    0x2643a5c: mov    edx,ebp
    0x2643a5e: call   1e40ed0 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int)@plt>
    0x2643a63: mov    QWORD PTR [rsp],rdx
    0x2643a67: mov    rdi,r12
    0x2643a6a: mov    rsi,rbx
    0x2643a6d: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2643a72: mov    rcx,QWORD PTR [rsp]
    0x2643a76: mov    QWORD PTR [rcx+0x20],rax
    0x2643a7a: lea    rsi,[rip+0x8aacf3]        # 2eee774 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xa4>
    0x2643a81: mov    rdi,r12
    0x2643a84: mov    edx,ebp
    0x2643a86: mov    rcx,rbx
    0x2643a89: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2643a8e: mov    esi,0x1
    0x2643a93: mov    rdi,rdx
    0x2643a96: call   1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x2643a9b: mov    rdi,r15
    0x2643a9e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2643aa3: mov    rbx,rax
    0x2643aa6: mov    rdi,rbx
    0x2643aa9: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2643aae: mov    QWORD PTR [rsp+0x30],rax
    0x2643ab3: mov    rdi,rbx
    0x2643ab6: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2643abb: mov    QWORD PTR [rsp+0x28],rax
    0x2643ac0: lea    rdi,[rsp+0x30]
    0x2643ac5: lea    rsi,[rsp+0x28]
    0x2643aca: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2643acf: test   al,al
    0x2643ad1: je     2643b0d
    0x2643ad3: lea    rbp,[rsp+0x30]
    0x2643ad8: lea    rbx,[rsp+0x28]
    0x2643add: nop    DWORD PTR [rax]
    0x2643ae0: mov    rdi,rbp
    0x2643ae3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2643ae8: mov    rdi,r14
    0x2643aeb: mov    rsi,rax
    0x2643aee: mov    edx,r13d
    0x2643af1: call   1f3b070 <GameCore::GameSummary::GeneralPlayerDataProvider::CollectCityTurnData(GameCore::City::Instance const&, int)@plt>
    0x2643af6: mov    rdi,rbp
    0x2643af9: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2643afe: mov    rdi,rbp
    0x2643b01: mov    rsi,rbx
    0x2643b04: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2643b09: test   al,al
    0x2643b0b: jne    2643ae0
    0x2643b0d: add    rsp,0x38
    0x2643b11: pop    rbx
    0x2643b12: pop    r12
    0x2643b14: pop    r13
    0x2643b16: pop    r14
    0x2643b18: pop    r15
    0x2643b1a: pop    rbp
    0x2643b1b: ret
    */
    throw "TODO: reconstruct 0x2643840";
}
// XP2 pending 0x2643b20
void GameCore::GameSummary::GeneralPlayerDataProvider::CollectCityTurnData(const GameCore::City::Instance & city, int turn) {
    /* XP2 assembly
    0x2643b20: push   rbp
    0x2643b21: push   r15
    0x2643b23: push   r14
    0x2643b25: push   r13
    0x2643b27: push   r12
    0x2643b29: push   rbx
    0x2643b2a: sub    rsp,0x78
    0x2643b2e: mov    r14d,edx
    0x2643b31: mov    rbp,rsi
    0x2643b34: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2643b39: mov    rbx,rax
    0x2643b3c: mov    rdi,rbx
    0x2643b3f: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2643b44: mov    r15,rax
    0x2643b47: mov    rdi,rbx
    0x2643b4a: mov    rsi,rbp
    0x2643b4d: call   1f21d10 <GameCore::GameSummary::Instance::GetCityObjectId(GameCore::City::Instance const&)@plt>
    0x2643b52: mov    r12d,eax
    0x2643b55: mov    rax,QWORD PTR [rip+0x14c8cfc]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x2643b5c: mov    edx,DWORD PTR [rax]
    0x2643b5e: lea    rbx,[rsp+0x18]
    0x2643b63: xor    ecx,ecx
    0x2643b65: mov    rdi,rbx
    0x2643b68: mov    rsi,rbp
    0x2643b6b: call   1e915d0 <GameCore::City::Instance::CalculateYield(GameCore::YieldTypes, bool) const@plt>
    0x2643b70: mov    rdi,rsp
    0x2643b73: mov    rsi,rbx
    0x2643b76: call   1f54110 <GameAttribute::Value() const@plt>
    0x2643b7b: mov    rdi,rsp
    0x2643b7e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2643b83: mov    r13d,eax
    0x2643b86: lea    rdi,[rsp+0x18]
    0x2643b8b: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643b90: mov    rax,QWORD PTR [rip+0x14d9359]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x2643b97: mov    edx,DWORD PTR [rax]
    0x2643b99: lea    rbx,[rsp+0x18]
    0x2643b9e: xor    ecx,ecx
    0x2643ba0: mov    rdi,rbx
    0x2643ba3: mov    rsi,rbp
    0x2643ba6: call   1e915d0 <GameCore::City::Instance::CalculateYield(GameCore::YieldTypes, bool) const@plt>
    0x2643bab: mov    rdi,rsp
    0x2643bae: mov    rsi,rbx
    0x2643bb1: call   1f54110 <GameAttribute::Value() const@plt>
    0x2643bb6: mov    rdi,rsp
    0x2643bb9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2643bbe: mov    DWORD PTR [rsp+0x14],eax
    0x2643bc2: lea    rdi,[rsp+0x18]
    0x2643bc7: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643bcc: mov    rax,QWORD PTR [rip+0x14cbea5]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2643bd3: mov    edx,DWORD PTR [rax]
    0x2643bd5: lea    rbx,[rsp+0x18]
    0x2643bda: xor    ecx,ecx
    0x2643bdc: mov    rdi,rbx
    0x2643bdf: mov    rsi,rbp
    0x2643be2: call   1e915d0 <GameCore::City::Instance::CalculateYield(GameCore::YieldTypes, bool) const@plt>
    0x2643be7: mov    rdi,rsp
    0x2643bea: mov    rsi,rbx
    0x2643bed: call   1f54110 <GameAttribute::Value() const@plt>
    0x2643bf2: mov    rdi,rsp
    0x2643bf5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2643bfa: mov    DWORD PTR [rsp+0x10],eax
    0x2643bfe: lea    rdi,[rsp+0x18]
    0x2643c03: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643c08: mov    rax,QWORD PTR [rip+0x14c8df1]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2643c0f: mov    edx,DWORD PTR [rax]
    0x2643c11: lea    rbx,[rsp+0x18]
    0x2643c16: xor    ecx,ecx
    0x2643c18: mov    rdi,rbx
    0x2643c1b: mov    rsi,rbp
    0x2643c1e: call   1e915d0 <GameCore::City::Instance::CalculateYield(GameCore::YieldTypes, bool) const@plt>
    0x2643c23: mov    rdi,rsp
    0x2643c26: mov    rsi,rbx
    0x2643c29: call   1f54110 <GameAttribute::Value() const@plt>
    0x2643c2e: mov    rdi,rsp
    0x2643c31: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2643c36: mov    DWORD PTR [rsp+0xc],eax
    0x2643c3a: lea    rdi,[rsp+0x18]
    0x2643c3f: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643c44: mov    rax,QWORD PTR [rip+0x14d2b65]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x2643c4b: mov    edx,DWORD PTR [rax]
    0x2643c4d: lea    rbx,[rsp+0x18]
    0x2643c52: xor    ecx,ecx
    0x2643c54: mov    rdi,rbx
    0x2643c57: mov    rsi,rbp
    0x2643c5a: call   1e915d0 <GameCore::City::Instance::CalculateYield(GameCore::YieldTypes, bool) const@plt>
    0x2643c5f: mov    rdi,rsp
    0x2643c62: mov    rsi,rbx
    0x2643c65: call   1f54110 <GameAttribute::Value() const@plt>
    0x2643c6a: mov    rdi,rsp
    0x2643c6d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2643c72: mov    DWORD PTR [rsp+0x8],eax
    0x2643c76: lea    rdi,[rsp+0x18]
    0x2643c7b: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643c80: mov    rax,QWORD PTR [rip+0x14cfdc1]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x2643c87: mov    edx,DWORD PTR [rax]
    0x2643c89: lea    rbx,[rsp+0x18]
    0x2643c8e: xor    ecx,ecx
    0x2643c90: mov    rdi,rbx
    0x2643c93: mov    rsi,rbp
    0x2643c96: call   1e915d0 <GameCore::City::Instance::CalculateYield(GameCore::YieldTypes, bool) const@plt>
    0x2643c9b: mov    rdi,rsp
    0x2643c9e: mov    rsi,rbx
    0x2643ca1: call   1f54110 <GameAttribute::Value() const@plt>
    0x2643ca6: mov    rdi,rsp
    0x2643ca9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2643cae: mov    ebx,eax
    0x2643cb0: lea    rdi,[rsp+0x18]
    0x2643cb5: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643cba: lea    rsi,[rip+0x8c0a10]        # 2f046d1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x191>
    0x2643cc1: mov    rdi,r15
    0x2643cc4: mov    edx,r12d
    0x2643cc7: mov    ecx,r14d
    0x2643cca: mov    r8d,r13d
    0x2643ccd: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643cd2: lea    rsi,[rip+0x7f0285]        # 2e33f5e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x17e>
    0x2643cd9: mov    rdi,r15
    0x2643cdc: mov    edx,r12d
    0x2643cdf: mov    ecx,r14d
    0x2643ce2: mov    r8d,DWORD PTR [rsp+0x14]
    0x2643ce7: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643cec: lea    rsi,[rip+0x91dbdc]        # 2f618cf <Serialization::CurrentVersion+0x10b>
    0x2643cf3: mov    rdi,r15
    0x2643cf6: mov    edx,r12d
    0x2643cf9: mov    ecx,r14d
    0x2643cfc: mov    r8d,DWORD PTR [rsp+0x10]
    0x2643d01: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643d06: lea    rsi,[rip+0x94881e]        # 2f8c52b <rapidjson::internal::Pow10(int)::e+0xa1b>
    0x2643d0d: mov    rdi,r15
    0x2643d10: mov    edx,r12d
    0x2643d13: mov    ecx,r14d
    0x2643d16: mov    r8d,DWORD PTR [rsp+0xc]
    0x2643d1b: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643d20: lea    rsi,[rip+0x92416d]        # 2f67e94 <Serialization::CurrentVersion+0x5c8>
    0x2643d27: mov    rdi,r15
    0x2643d2a: mov    edx,r12d
    0x2643d2d: mov    ecx,r14d
    0x2643d30: mov    r8d,DWORD PTR [rsp+0x8]
    0x2643d35: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643d3a: lea    rsi,[rip+0x8aaa0e]        # 2eee74f <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x7f>
    0x2643d41: mov    rdi,r15
    0x2643d44: mov    edx,r12d
    0x2643d47: mov    ecx,r14d
    0x2643d4a: mov    r8d,ebx
    0x2643d4d: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643d52: mov    rdi,rbp
    0x2643d55: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2643d5a: lea    rsi,[rip+0x943a53]        # 2f877b4 <GameSummaryRepository_CurrentVersion+0x144>
    0x2643d61: mov    rdi,r15
    0x2643d64: mov    edx,r12d
    0x2643d67: mov    ecx,r14d
    0x2643d6a: mov    r8d,eax
    0x2643d6d: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643d72: mov    rdi,rbp
    0x2643d75: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2643d7a: mov    rdi,rax
    0x2643d7d: call   1eaaef0 <GameCore::City::Culture::GetTourism() const@plt>
    0x2643d82: lea    rsi,[rip+0x7f95a1]        # 2e3d32a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x770a>
    0x2643d89: mov    rdi,r15
    0x2643d8c: mov    edx,r12d
    0x2643d8f: mov    ecx,r14d
    0x2643d92: mov    r8d,eax
    0x2643d95: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643d9a: mov    rdi,rbp
    0x2643d9d: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2643da2: mov    rdi,rax
    0x2643da5: call   1f00430 <GameCore::City::Buildings::GetNumBuildings() const@plt>
    0x2643daa: lea    rsi,[rip+0x8aa9d9]        # 2eee78a <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xba>
    0x2643db1: mov    rdi,r15
    0x2643db4: mov    edx,r12d
    0x2643db7: mov    ecx,r14d
    0x2643dba: mov    r8d,eax
    0x2643dbd: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643dc2: mov    rdi,rbp
    0x2643dc5: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2643dca: mov    rdi,rax
    0x2643dcd: call   1f35b00 <GameCore::City::Districts::size() const@plt>
    0x2643dd2: lea    rsi,[rip+0x8aa9c6]        # 2eee79f <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xcf>
    0x2643dd9: mov    rdi,r15
    0x2643ddc: mov    edx,r12d
    0x2643ddf: mov    ecx,r14d
    0x2643de2: mov    r8d,eax
    0x2643de5: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643dea: mov    rdi,rbp
    0x2643ded: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2643df2: mov    rdi,rax
    0x2643df5: call   1f909a0 <GameCore::City::Buildings::GetNumWonders() const@plt>
    0x2643dfa: lea    rsi,[rip+0x8aa9b3]        # 2eee7b4 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xe4>
    0x2643e01: mov    rdi,r15
    0x2643e04: mov    edx,r12d
    0x2643e07: mov    ecx,r14d
    0x2643e0a: mov    r8d,eax
    0x2643e0d: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2643e12: add    rsp,0x78
    0x2643e16: pop    rbx
    0x2643e17: pop    r12
    0x2643e19: pop    r13
    0x2643e1b: pop    r14
    0x2643e1d: pop    r15
    0x2643e1f: pop    rbp
    0x2643e20: ret
    0x2643e21: jmp    2643e2b
    0x2643e23: jmp    2643e2b
    0x2643e25: jmp    2643e2b
    0x2643e27: jmp    2643e2b
    0x2643e29: jmp    2643e2b
    0x2643e2b: mov    rbx,rax
    0x2643e2e: lea    rdi,[rsp+0x18]
    0x2643e33: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2643e38: mov    rdi,rbx
    0x2643e3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2643b20";
}
// XP2 pending 0x2642d00
void GameCore::GameSummary::GeneralPlayerDataProvider::ProvideGameData(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2642d00: push   r15
    0x2642d02: push   r14
    0x2642d04: push   r13
    0x2642d06: push   r12
    0x2642d08: push   rbx
    0x2642d09: mov    r14,rsi
    0x2642d0c: mov    rbx,rdi
    0x2642d0f: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x2642d14: mov    rdi,rbx
    0x2642d17: mov    rsi,r14
    0x2642d1a: mov    edx,eax
    0x2642d1c: call   1e5d3c0 <GameCore::GameSummary::GeneralPlayerDataProvider::CollectGameTurnData(GameCore::Game::Instance&, int)@plt>
    0x2642d21: mov    rdi,rbx
    0x2642d24: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2642d29: mov    rdi,rax
    0x2642d2c: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2642d31: mov    r14,rax
    0x2642d34: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2642d39: mov    r15,rax
    0x2642d3c: mov    rdi,r15
    0x2642d3f: call   1ebacd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin() const@plt>
    0x2642d44: mov    rbx,rax
    0x2642d47: mov    rdi,r15
    0x2642d4a: call   1f1b4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end() const@plt>
    0x2642d4f: mov    r15,rax
    0x2642d52: cmp    rbx,r15
    0x2642d55: je     2642d90
    0x2642d57: lea    r12,[rip+0x8aba69]        # 2eee7c7 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xf7>
    0x2642d5e: xchg   ax,ax
    0x2642d60: mov    rdi,QWORD PTR [rbx]
    0x2642d63: call   1f39c40 <GameCore::Definition::Government::GetTypeName() const@plt>
    0x2642d68: mov    r13,rax
    0x2642d6b: mov    rdi,QWORD PTR [rbx]
    0x2642d6e: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2642d73: xor    r8d,r8d
    0x2642d76: mov    rdi,r14
    0x2642d79: mov    rsi,r13
    0x2642d7c: mov    rdx,r12
    0x2642d7f: mov    rcx,rax
    0x2642d82: call   1f2ec60 <GameCore::GameSummary::Repository::AddRulesetType(char const*, char const*, char const*, char const*)@plt>
    0x2642d87: add    rbx,0x8
    0x2642d8b: cmp    r15,rbx
    0x2642d8e: jne    2642d60
    0x2642d90: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2642d95: mov    r15,rax
    0x2642d98: mov    rdi,r15
    0x2642d9b: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2642da0: mov    rbx,rax
    0x2642da3: mov    rdi,r15
    0x2642da6: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2642dab: mov    r15,rax
    0x2642dae: cmp    rbx,r15
    0x2642db1: je     2642df0
    0x2642db3: lea    r12,[rip+0x85855f]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x2642dba: nop    WORD PTR [rax+rax*1+0x0]
    0x2642dc0: mov    rdi,QWORD PTR [rbx]
    0x2642dc3: call   1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x2642dc8: mov    r13,rax
    0x2642dcb: mov    rdi,QWORD PTR [rbx]
    0x2642dce: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2642dd3: xor    r8d,r8d
    0x2642dd6: mov    rdi,r14
    0x2642dd9: mov    rsi,r13
    0x2642ddc: mov    rdx,r12
    0x2642ddf: mov    rcx,rax
    0x2642de2: call   1f2ec60 <GameCore::GameSummary::Repository::AddRulesetType(char const*, char const*, char const*, char const*)@plt>
    0x2642de7: add    rbx,0x8
    0x2642deb: cmp    r15,rbx
    0x2642dee: jne    2642dc0
    0x2642df0: pop    rbx
    0x2642df1: pop    r12
    0x2642df3: pop    r13
    0x2642df5: pop    r14
    0x2642df7: pop    r15
    0x2642df9: ret
    */
    throw "TODO: reconstruct 0x2642d00";
}
// XP2 pending 0x2642e00
void GameCore::GameSummary::GeneralPlayerDataProvider::ProvidePlayerData(GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x2642e00: push   r14
    0x2642e02: push   rbx
    0x2642e03: push   rax
    0x2642e04: mov    rbx,rsi
    0x2642e07: mov    r14,rdi
    0x2642e0a: mov    rdi,rbx
    0x2642e0d: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2642e12: test   al,al
    0x2642e14: je     2642e32
    0x2642e16: mov    rdi,r14
    0x2642e19: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x2642e1e: mov    rdi,r14
    0x2642e21: mov    rsi,rbx
    0x2642e24: mov    edx,eax
    0x2642e26: add    rsp,0x8
    0x2642e2a: pop    rbx
    0x2642e2b: pop    r14
    0x2642e2d: jmp    1ea9540 <GameCore::GameSummary::GeneralPlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance&, int)@plt>
    0x2642e32: add    rsp,0x8
    0x2642e36: pop    rbx
    0x2642e37: pop    r14
    0x2642e39: ret
    */
    throw "TODO: reconstruct 0x2642e00";
}
// XP2 pending 0x2643e40
void GameCore::GameSummary::GeneralPlayerDataProvider::OnBuildingConstructed(const GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, bool originalConstruction) {
    /* XP2 assembly
    0x2643e40: push   rbp
    0x2643e41: push   r15
    0x2643e43: push   r14
    0x2643e45: push   r13
    0x2643e47: push   r12
    0x2643e49: push   rbx
    0x2643e4a: push   rax
    0x2643e4b: mov    ebp,ecx
    0x2643e4d: mov    r13d,edx
    0x2643e50: mov    r14,rsi
    0x2643e53: mov    rbx,rdi
    0x2643e56: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2643e5b: mov    r15,rax
    0x2643e5e: mov    rdi,r15
    0x2643e61: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2643e66: mov    r12,rax
    0x2643e69: test   ebp,ebp
    0x2643e6b: je     2643f3e
    0x2643e71: mov    rdi,r14
    0x2643e74: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2643e79: mov    rdi,rbx
    0x2643e7c: mov    esi,eax
    0x2643e7e: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2643e83: test   al,al
    0x2643e85: je     2643f3e
    0x2643e8b: mov    rdi,rbx
    0x2643e8e: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x2643e93: mov    DWORD PTR [rsp+0x4],eax
    0x2643e97: mov    rdi,r14
    0x2643e9a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2643e9f: mov    rdi,r15
    0x2643ea2: mov    esi,eax
    0x2643ea4: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2643ea9: mov    DWORD PTR [rsp],eax
    0x2643eac: mov    rdi,r15
    0x2643eaf: mov    rsi,r14
    0x2643eb2: call   1f21d10 <GameCore::GameSummary::Instance::GetCityObjectId(GameCore::City::Instance const&)@plt>
    0x2643eb7: mov    r14d,eax
    0x2643eba: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2643ebf: mov    rdi,rax
    0x2643ec2: mov    esi,r13d
    0x2643ec5: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2643eca: mov    rbp,rax
    0x2643ecd: mov    rdi,rbp
    0x2643ed0: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x2643ed5: mov    ebx,eax
    0x2643ed7: mov    rdi,rbp
    0x2643eda: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x2643edf: test   bl,bl
    0x2643ee1: je     2643f07
    0x2643ee3: lea    rsi,[rip+0x8aa8ed]        # 2eee7d7 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x107>
    0x2643eea: mov    r8d,0x1
    0x2643ef0: mov    rdi,r12
    0x2643ef3: mov    edx,r14d
    0x2643ef6: mov    rcx,rax
    0x2643ef9: call   1e2a390 <GameCore::GameSummary::Repository::SetDataPoint(char const*, int, char const*, int)@plt>
    0x2643efe: lea    rsi,[rip+0x8aa8af]        # 2eee7b4 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xe4>
    0x2643f05: jmp    2643f29
    0x2643f07: lea    rsi,[rip+0x8aa8dc]        # 2eee7ea <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x11a>
    0x2643f0e: mov    r8d,0x1
    0x2643f14: mov    rdi,r12
    0x2643f17: mov    edx,r14d
    0x2643f1a: mov    rcx,rax
    0x2643f1d: call   1e2a390 <GameCore::GameSummary::Repository::SetDataPoint(char const*, int, char const*, int)@plt>
    0x2643f22: lea    rsi,[rip+0x8aa861]        # 2eee78a <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xba>
    0x2643f29: mov    r8d,0x1
    0x2643f2f: mov    rdi,r12
    0x2643f32: mov    edx,DWORD PTR [rsp]
    0x2643f35: mov    ecx,DWORD PTR [rsp+0x4]
    0x2643f39: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2643f3e: add    rsp,0x8
    0x2643f42: pop    rbx
    0x2643f43: pop    r12
    0x2643f45: pop    r13
    0x2643f47: pop    r14
    0x2643f49: pop    r15
    0x2643f4b: pop    rbp
    0x2643f4c: ret
    */
    throw "TODO: reconstruct 0x2643e40";
}
// XP2 pending 0x2643f50
void GameCore::GameSummary::GeneralPlayerDataProvider::OnCityBuilt(const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2643f50: push   rbp
    0x2643f51: push   r15
    0x2643f53: push   r14
    0x2643f55: push   rbx
    0x2643f56: push   rax
    0x2643f57: mov    rbx,rsi
    0x2643f5a: mov    rbp,rdi
    0x2643f5d: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x2643f62: mov    r14d,eax
    0x2643f65: mov    rdi,rbx
    0x2643f68: call   1fa35e0 <GameCore::City::Instance::GetTurnCityFounded() const@plt>
    0x2643f6d: cmp    r14d,eax
    0x2643f70: jne    2643ff7
    0x2643f76: mov    rdi,rbx
    0x2643f79: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2643f7e: mov    rdi,rbp
    0x2643f81: mov    esi,eax
    0x2643f83: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2643f88: test   al,al
    0x2643f8a: je     2643ff7
    0x2643f8c: mov    rdi,rbp
    0x2643f8f: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2643f94: mov    rbp,rax
    0x2643f97: mov    rdi,rbp
    0x2643f9a: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2643f9f: mov    r15,rax
    0x2643fa2: mov    rdi,rbx
    0x2643fa5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2643faa: mov    rdi,rbp
    0x2643fad: mov    esi,eax
    0x2643faf: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2643fb4: lea    rsi,[rip+0x8aa844]        # 2eee7ff <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x12f>
    0x2643fbb: mov    r8d,0x1
    0x2643fc1: mov    rdi,r15
    0x2643fc4: mov    edx,eax
    0x2643fc6: mov    ecx,r14d
    0x2643fc9: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2643fce: mov    rdi,rbp
    0x2643fd1: mov    rsi,rbx
    0x2643fd4: call   1f21d10 <GameCore::GameSummary::Instance::GetCityObjectId(GameCore::City::Instance const&)@plt>
    0x2643fd9: lea    rsi,[rip+0x8aa82d]        # 2eee80d <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x13d>
    0x2643fe0: mov    rdi,r15
    0x2643fe3: mov    edx,eax
    0x2643fe5: mov    ecx,r14d
    0x2643fe8: add    rsp,0x8
    0x2643fec: pop    rbx
    0x2643fed: pop    r14
    0x2643fef: pop    r15
    0x2643ff1: pop    rbp
    0x2643ff2: jmp    1eb4180 <GameCore::GameSummary::Repository::SetDataPoint(char const*, int, int)@plt>
    0x2643ff7: add    rsp,0x8
    0x2643ffb: pop    rbx
    0x2643ffc: pop    r14
    0x2643ffe: pop    r15
    0x2644000: pop    rbp
    0x2644001: ret
    */
    throw "TODO: reconstruct 0x2643f50";
}
// XP2 pending 0x2644010
void GameCore::GameSummary::GeneralPlayerDataProvider::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2644010: push   rbp
    0x2644011: push   r15
    0x2644013: push   r14
    0x2644015: push   r13
    0x2644017: push   r12
    0x2644019: push   rbx
    0x264401a: push   rax
    0x264401b: mov    rbp,rdx
    0x264401e: mov    r12d,esi
    0x2644021: mov    rbx,rdi
    0x2644024: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2644029: mov    r13,rax
    0x264402c: mov    rdi,r13
    0x264402f: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644034: mov    r14,rax
    0x2644037: mov    rdi,rbx
    0x264403a: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x264403f: mov    r15d,eax
    0x2644042: mov    rdi,rbp
    0x2644045: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x264404a: mov    rdi,rbx
    0x264404d: mov    esi,eax
    0x264404f: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644054: test   al,al
    0x2644056: je     2644084
    0x2644058: mov    rdi,rbp
    0x264405b: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2644060: mov    rdi,r13
    0x2644063: mov    esi,eax
    0x2644065: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x264406a: lea    rsi,[rip+0x8aa7a8]        # 2eee819 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x149>
    0x2644071: mov    r8d,0x1
    0x2644077: mov    rdi,r14
    0x264407a: mov    edx,eax
    0x264407c: mov    ecx,r15d
    0x264407f: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644084: mov    rdi,rbx
    0x2644087: mov    esi,r12d
    0x264408a: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x264408f: test   al,al
    0x2644091: je     26440b8
    0x2644093: mov    rdi,r13
    0x2644096: mov    esi,r12d
    0x2644099: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x264409e: lea    rsi,[rip+0x8aa784]        # 2eee829 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x159>
    0x26440a5: mov    r8d,0x1
    0x26440ab: mov    rdi,r14
    0x26440ae: mov    edx,eax
    0x26440b0: mov    ecx,r15d
    0x26440b3: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26440b8: add    rsp,0x8
    0x26440bc: pop    rbx
    0x26440bd: pop    r12
    0x26440bf: pop    r13
    0x26440c1: pop    r14
    0x26440c3: pop    r15
    0x26440c5: pop    rbp
    0x26440c6: ret
    */
    throw "TODO: reconstruct 0x2644010";
}
// XP2 pending 0x26440d0
void GameCore::GameSummary::GeneralPlayerDataProvider::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x26440d0: push   r15
    0x26440d2: push   r14
    0x26440d4: push   r12
    0x26440d6: push   rbx
    0x26440d7: push   rax
    0x26440d8: mov    r14,rdx
    0x26440db: mov    rbx,rdi
    0x26440de: mov    rdi,r14
    0x26440e1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x26440e6: mov    rdi,rbx
    0x26440e9: mov    esi,eax
    0x26440eb: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x26440f0: test   al,al
    0x26440f2: je     264413f
    0x26440f4: mov    rdi,rbx
    0x26440f7: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x26440fc: mov    r15,rax
    0x26440ff: mov    rdi,r15
    0x2644102: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644107: mov    r12,rax
    0x264410a: mov    rdi,rbx
    0x264410d: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x2644112: mov    ebx,eax
    0x2644114: mov    rdi,r14
    0x2644117: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x264411c: mov    rdi,r15
    0x264411f: mov    esi,eax
    0x2644121: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2644126: lea    rsi,[rip+0x8aa6fc]        # 2eee829 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x159>
    0x264412d: mov    r8d,0xffffffff
    0x2644133: mov    rdi,r12
    0x2644136: mov    edx,eax
    0x2644138: mov    ecx,ebx
    0x264413a: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x264413f: add    rsp,0x8
    0x2644143: pop    rbx
    0x2644144: pop    r12
    0x2644146: pop    r14
    0x2644148: pop    r15
    0x264414a: ret
    */
    throw "TODO: reconstruct 0x26440d0";
}
// XP2 pending 0x2644150
void GameCore::GameSummary::GeneralPlayerDataProvider::OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2644150: push   rbp
    0x2644151: push   r15
    0x2644153: push   r14
    0x2644155: push   r12
    0x2644157: push   rbx
    0x2644158: mov    r14,rdx
    0x264415b: mov    rbx,rdi
    0x264415e: mov    rdi,r14
    0x2644161: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2644166: mov    rdi,rbx
    0x2644169: mov    esi,eax
    0x264416b: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644170: test   al,al
    0x2644172: je     26441bf
    0x2644174: mov    rdi,rbx
    0x2644177: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x264417c: mov    r15,rax
    0x264417f: mov    rdi,r15
    0x2644182: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644187: mov    r12,rax
    0x264418a: mov    rdi,r14
    0x264418d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2644192: mov    rdi,r15
    0x2644195: mov    esi,eax
    0x2644197: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x264419c: mov    ebp,eax
    0x264419e: mov    rdi,rbx
    0x26441a1: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x26441a6: lea    rsi,[rip+0x915a12]        # 2f59bbf <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x12f>
    0x26441ad: mov    r8d,0x1
    0x26441b3: mov    rdi,r12
    0x26441b6: mov    edx,ebp
    0x26441b8: mov    ecx,eax
    0x26441ba: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26441bf: pop    rbx
    0x26441c0: pop    r12
    0x26441c2: pop    r14
    0x26441c4: pop    r15
    0x26441c6: pop    rbp
    0x26441c7: ret
    */
    throw "TODO: reconstruct 0x2644150";
}
// XP2 pending 0x26441d0
void GameCore::GameSummary::GeneralPlayerDataProvider::OnCombatOccurred(const GameCore::Combat::Results & combatResult) {
    /* XP2 assembly
    0x26441d0: push   rbp
    0x26441d1: push   r15
    0x26441d3: push   r14
    0x26441d5: push   r13
    0x26441d7: push   r12
    0x26441d9: push   rbx
    0x26441da: sub    rsp,0x28
    0x26441de: mov    r12,rsi
    0x26441e1: mov    r13,rdi
    0x26441e4: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x26441e9: mov    r14,rax
    0x26441ec: mov    rdi,r14
    0x26441ef: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x26441f4: mov    QWORD PTR [rsp+0x10],rax
    0x26441f9: mov    rdi,r13
    0x26441fc: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x2644201: mov    DWORD PTR [rsp+0xc],eax
    0x2644205: xor    esi,esi
    0x2644207: mov    rdi,r12
    0x264420a: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x264420f: mov    QWORD PTR [rsp+0x20],rax
    0x2644214: mov    esi,0x1
    0x2644219: mov    rdi,r12
    0x264421c: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2644221: mov    QWORD PTR [rsp+0x18],rax
    0x2644226: xor    esi,esi
    0x2644228: mov    rdi,r12
    0x264422b: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2644230: mov    r15,rax
    0x2644233: mov    ebp,0x0
    0x2644238: test   r15,r15
    0x264423b: je     2644289
    0x264423d: mov    rdi,r15
    0x2644240: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x2644245: mov    rdi,r13
    0x2644248: mov    esi,eax
    0x264424a: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x264424f: mov    ebp,0x0
    0x2644254: test   al,al
    0x2644256: je     2644289
    0x2644258: mov    rdi,r15
    0x264425b: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x2644260: mov    rdi,r14
    0x2644263: mov    esi,eax
    0x2644265: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x264426a: lea    rsi,[rip+0x8aa5c3]        # 2eee834 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x164>
    0x2644271: mov    r8d,0x1
    0x2644277: mov    rdi,QWORD PTR [rsp+0x10]
    0x264427c: mov    ebp,eax
    0x264427e: mov    edx,eax
    0x2644280: mov    ecx,DWORD PTR [rsp+0xc]
    0x2644284: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644289: mov    esi,0x1
    0x264428e: mov    rdi,r12
    0x2644291: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2644296: mov    rbx,rax
    0x2644299: test   rbx,rbx
    0x264429c: je     26442ef
    0x264429e: mov    rdi,rbx
    0x26442a1: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x26442a6: mov    rdi,r13
    0x26442a9: mov    esi,eax
    0x26442ab: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x26442b0: test   al,al
    0x26442b2: mov    r15d,ebp
    0x26442b5: mov    ebp,0x0
    0x26442ba: je     26442f4
    0x26442bc: mov    rdi,rbx
    0x26442bf: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x26442c4: mov    rdi,r14
    0x26442c7: mov    esi,eax
    0x26442c9: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x26442ce: mov    ebp,eax
    0x26442d0: lea    rsi,[rip+0x8aa55d]        # 2eee834 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x164>
    0x26442d7: mov    r8d,0x1
    0x26442dd: mov    rdi,QWORD PTR [rsp+0x10]
    0x26442e2: mov    edx,ebp
    0x26442e4: mov    ecx,DWORD PTR [rsp+0xc]
    0x26442e8: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26442ed: jmp    26442f4
    0x26442ef: mov    r15d,ebp
    0x26442f2: xor    ebp,ebp
    0x26442f4: mov    r14,QWORD PTR [rsp+0x20]
    0x26442f9: test   r14,r14
    0x26442fc: mov    rbx,QWORD PTR [rsp+0x18]
    0x2644301: je     26443a2
    0x2644307: mov    rdi,r14
    0x264430a: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x264430f: test   al,al
    0x2644311: je     26443a2
    0x2644317: test   r15d,r15d
    0x264431a: je     2644381
    0x264431c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2644321: mov    r12,rax
    0x2644324: mov    rdi,r14
    0x2644327: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x264432c: mov    rdi,r12
    0x264432f: mov    esi,eax
    0x2644331: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2644336: mov    rdi,rax
    0x2644339: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x264433e: lea    rsi,[rip+0x8aa4f7]        # 2eee83c <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x16c>
    0x2644345: mov    r12,QWORD PTR [rsp+0x10]
    0x264434a: mov    rdi,r12
    0x264434d: mov    edx,r15d
    0x2644350: mov    rcx,rax
    0x2644353: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2644358: mov    esi,0x1
    0x264435d: mov    rdi,rdx
    0x2644360: call   1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x2644365: lea    rsi,[rip+0x8aa4e0]        # 2eee84c <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x17c>
    0x264436c: mov    r8d,0x1
    0x2644372: mov    rdi,r12
    0x2644375: mov    edx,r15d
    0x2644378: mov    ecx,DWORD PTR [rsp+0xc]
    0x264437c: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644381: test   ebp,ebp
    0x2644383: je     26443a2
    0x2644385: lea    rsi,[rip+0x90ee3e]        # 2f531ca <typeinfo name for GameCore::Game::Stats+0x13a>
    0x264438c: mov    r8d,0x1
    0x2644392: mov    rdi,QWORD PTR [rsp+0x10]
    0x2644397: mov    edx,ebp
    0x2644399: mov    ecx,DWORD PTR [rsp+0xc]
    0x264439d: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26443a2: test   rbx,rbx
    0x26443a5: je     2644511
    0x26443ab: mov    rdi,rbx
    0x26443ae: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x26443b3: test   al,al
    0x26443b5: je     2644445
    0x26443bb: test   ebp,ebp
    0x26443bd: je     2644422
    0x26443bf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26443c4: mov    r12,rax
    0x26443c7: mov    rdi,rbx
    0x26443ca: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26443cf: mov    rdi,r12
    0x26443d2: mov    esi,eax
    0x26443d4: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26443d9: mov    rdi,rax
    0x26443dc: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26443e1: lea    rsi,[rip+0x8aa454]        # 2eee83c <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x16c>
    0x26443e8: mov    r12,QWORD PTR [rsp+0x10]
    0x26443ed: mov    rdi,r12
    0x26443f0: mov    edx,ebp
    0x26443f2: mov    rcx,rax
    0x26443f5: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x26443fa: mov    esi,0x1
    0x26443ff: mov    rdi,rdx
    0x2644402: call   1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x2644407: lea    rsi,[rip+0x8aa43e]        # 2eee84c <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x17c>
    0x264440e: mov    r8d,0x1
    0x2644414: mov    rdi,r12
    0x2644417: mov    edx,ebp
    0x2644419: mov    ecx,DWORD PTR [rsp+0xc]
    0x264441d: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644422: test   r15d,r15d
    0x2644425: je     2644445
    0x2644427: lea    rsi,[rip+0x90ed9c]        # 2f531ca <typeinfo name for GameCore::Game::Stats+0x13a>
    0x264442e: mov    r8d,0x1
    0x2644434: mov    rdi,QWORD PTR [rsp+0x10]
    0x2644439: mov    edx,r15d
    0x264443c: mov    ecx,DWORD PTR [rsp+0xc]
    0x2644440: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644445: test   r14,r14
    0x2644448: je     2644511
    0x264444e: test   rbx,rbx
    0x2644451: je     2644511
    0x2644457: test   ebp,ebp
    0x2644459: je     26444ac
    0x264445b: mov    rdi,r14
    0x264445e: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2644463: test   al,al
    0x2644465: je     26444ac
    0x2644467: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x264446c: mov    r12,rax
    0x264446f: mov    rdi,rbx
    0x2644472: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2644477: mov    rdi,r12
    0x264447a: mov    esi,eax
    0x264447c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2644481: mov    rdi,rax
    0x2644484: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2644489: lea    rsi,[rip+0x8aa3c6]        # 2eee856 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x186>
    0x2644490: mov    rdi,QWORD PTR [rsp+0x10]
    0x2644495: mov    edx,ebp
    0x2644497: mov    rcx,rax
    0x264449a: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x264449f: mov    esi,0x1
    0x26444a4: mov    rdi,rdx
    0x26444a7: call   1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x26444ac: test   r15d,r15d
    0x26444af: je     2644511
    0x26444b1: mov    rdi,rbx
    0x26444b4: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x26444b9: test   al,al
    0x26444bb: je     2644511
    0x26444bd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26444c2: mov    rbx,rax
    0x26444c5: mov    rdi,r14
    0x26444c8: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26444cd: mov    rdi,rbx
    0x26444d0: mov    esi,eax
    0x26444d2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26444d7: mov    rdi,rax
    0x26444da: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26444df: lea    rsi,[rip+0x8aa370]        # 2eee856 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x186>
    0x26444e6: mov    rdi,QWORD PTR [rsp+0x10]
    0x26444eb: mov    edx,r15d
    0x26444ee: mov    rcx,rax
    0x26444f1: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x26444f6: mov    esi,0x1
    0x26444fb: mov    rdi,rdx
    0x26444fe: add    rsp,0x28
    0x2644502: pop    rbx
    0x2644503: pop    r12
    0x2644505: pop    r13
    0x2644507: pop    r14
    0x2644509: pop    r15
    0x264450b: pop    rbp
    0x264450c: jmp    1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x2644511: add    rsp,0x28
    0x2644515: pop    rbx
    0x2644516: pop    r12
    0x2644518: pop    r13
    0x264451a: pop    r14
    0x264451c: pop    r15
    0x264451e: pop    rbp
    0x264451f: ret
    */
    throw "TODO: reconstruct 0x26441d0";
}
// XP2 pending 0x2644520
void GameCore::GameSummary::GeneralPlayerDataProvider::OnDistrictConstructed(const GameCore::District::Instance * district) {
    /* XP2 assembly
    0x2644520: push   rbp
    0x2644521: push   r15
    0x2644523: push   r14
    0x2644525: push   r13
    0x2644527: push   r12
    0x2644529: push   rbx
    0x264452a: push   rax
    0x264452b: mov    r13,rsi
    0x264452e: mov    r12,rdi
    0x2644531: mov    rdi,r13
    0x2644534: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2644539: mov    ebx,eax
    0x264453b: mov    rdi,r12
    0x264453e: mov    esi,ebx
    0x2644540: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644545: test   al,al
    0x2644547: je     26445db
    0x264454d: mov    rdi,r12
    0x2644550: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2644555: mov    rbp,rax
    0x2644558: mov    rdi,rbp
    0x264455b: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644560: mov    r14,rax
    0x2644563: mov    rdi,rbp
    0x2644566: mov    esi,ebx
    0x2644568: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x264456d: mov    r15d,eax
    0x2644570: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2644575: mov    rbx,rax
    0x2644578: mov    rdi,r13
    0x264457b: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2644580: mov    rdi,rbx
    0x2644583: mov    esi,eax
    0x2644585: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x264458a: test   rax,rax
    0x264458d: je     26445b9
    0x264458f: mov    rdi,rax
    0x2644592: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x2644597: lea    rsi,[rip+0x8aa2ca]        # 2eee868 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x198>
    0x264459e: mov    rdi,r14
    0x26445a1: mov    edx,r15d
    0x26445a4: mov    rcx,rax
    0x26445a7: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x26445ac: mov    esi,0x1
    0x26445b1: mov    rdi,rdx
    0x26445b4: call   1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x26445b9: mov    rdi,r12
    0x26445bc: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x26445c1: lea    rsi,[rip+0x8aa1d7]        # 2eee79f <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0xcf>
    0x26445c8: mov    r8d,0x1
    0x26445ce: mov    rdi,r14
    0x26445d1: mov    edx,r15d
    0x26445d4: mov    ecx,eax
    0x26445d6: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26445db: add    rsp,0x8
    0x26445df: pop    rbx
    0x26445e0: pop    r12
    0x26445e2: pop    r13
    0x26445e4: pop    r14
    0x26445e6: pop    r15
    0x26445e8: pop    rbp
    0x26445e9: ret
    */
    throw "TODO: reconstruct 0x2644520";
}
// XP2 pending 0x26445f0
void GameCore::GameSummary::GeneralPlayerDataProvider::OnFindWonder(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x26445f0: push   rbp
    0x26445f1: push   r15
    0x26445f3: push   r14
    0x26445f5: push   rbx
    0x26445f6: push   rax
    0x26445f7: mov    ebp,esi
    0x26445f9: mov    rbx,rdi
    0x26445fc: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644601: test   al,al
    0x2644603: je     2644648
    0x2644605: mov    rdi,rbx
    0x2644608: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x264460d: mov    r14,rax
    0x2644610: mov    rdi,r14
    0x2644613: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644618: mov    r15,rax
    0x264461b: mov    rdi,r14
    0x264461e: mov    esi,ebp
    0x2644620: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2644625: mov    ebp,eax
    0x2644627: mov    rdi,rbx
    0x264462a: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x264462f: lea    rsi,[rip+0x8aa247]        # 2eee87d <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x1ad>
    0x2644636: mov    r8d,0x1
    0x264463c: mov    rdi,r15
    0x264463f: mov    edx,ebp
    0x2644641: mov    ecx,eax
    0x2644643: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644648: add    rsp,0x8
    0x264464c: pop    rbx
    0x264464d: pop    r14
    0x264464f: pop    r15
    0x2644651: pop    rbp
    0x2644652: ret
    */
    throw "TODO: reconstruct 0x26445f0";
}
// XP2 pending 0x2644660
void GameCore::GameSummary::GeneralPlayerDataProvider::OnGreatPersonCreated(const GameCore::Unit::Instance * greatPerson) {
    /* XP2 assembly
    0x2644660: push   rbp
    0x2644661: push   r15
    0x2644663: push   r14
    0x2644665: push   r12
    0x2644667: push   rbx
    0x2644668: mov    r14,rsi
    0x264466b: mov    rbx,rdi
    0x264466e: mov    rdi,r14
    0x2644671: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2644676: mov    rdi,rbx
    0x2644679: mov    esi,eax
    0x264467b: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644680: test   al,al
    0x2644682: je     26446cf
    0x2644684: mov    rdi,rbx
    0x2644687: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x264468c: mov    r15,rax
    0x264468f: mov    rdi,r15
    0x2644692: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644697: mov    r12,rax
    0x264469a: mov    rdi,r14
    0x264469d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26446a2: mov    rdi,r15
    0x26446a5: mov    esi,eax
    0x26446a7: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x26446ac: mov    ebp,eax
    0x26446ae: mov    rdi,rbx
    0x26446b1: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x26446b6: lea    rsi,[rip+0x8aa1d9]        # 2eee896 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x1c6>
    0x26446bd: mov    r8d,0x1
    0x26446c3: mov    rdi,r12
    0x26446c6: mov    edx,ebp
    0x26446c8: mov    ecx,eax
    0x26446ca: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26446cf: pop    rbx
    0x26446d0: pop    r12
    0x26446d2: pop    r14
    0x26446d4: pop    r15
    0x26446d6: pop    rbp
    0x26446d7: ret
    */
    throw "TODO: reconstruct 0x2644660";
}
// XP2 pending 0x26446e0
void GameCore::GameSummary::GeneralPlayerDataProvider::OnNuclearWeaponDetonated(const GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x26446e0: push   rbp
    0x26446e1: push   r15
    0x26446e3: push   r14
    0x26446e5: push   rbx
    0x26446e6: push   rax
    0x26446e7: mov    rbx,rdi
    0x26446ea: mov    rdi,rsi
    0x26446ed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26446f2: mov    ebp,eax
    0x26446f4: mov    rdi,rbx
    0x26446f7: mov    esi,ebp
    0x26446f9: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x26446fe: test   al,al
    0x2644700: je     2644745
    0x2644702: mov    rdi,rbx
    0x2644705: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x264470a: mov    r14,rax
    0x264470d: mov    rdi,r14
    0x2644710: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644715: mov    r15,rax
    0x2644718: mov    rdi,r14
    0x264471b: mov    esi,ebp
    0x264471d: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2644722: mov    ebp,eax
    0x2644724: mov    rdi,rbx
    0x2644727: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x264472c: lea    rsi,[rip+0x8aa175]        # 2eee8a8 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x1d8>
    0x2644733: mov    r8d,0x1
    0x2644739: mov    rdi,r15
    0x264473c: mov    edx,ebp
    0x264473e: mov    ecx,eax
    0x2644740: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x2644745: add    rsp,0x8
    0x2644749: pop    rbx
    0x264474a: pop    r14
    0x264474c: pop    r15
    0x264474e: pop    rbp
    0x264474f: ret
    */
    throw "TODO: reconstruct 0x26446e0";
}
// XP2 pending 0x2644750
void GameCore::GameSummary::GeneralPlayerDataProvider::OnPlayerTriggerGoodyHut(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2644750: push   rbp
    0x2644751: push   r15
    0x2644753: push   r14
    0x2644755: push   rbx
    0x2644756: push   rax
    0x2644757: mov    ebp,esi
    0x2644759: mov    rbx,rdi
    0x264475c: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644761: test   al,al
    0x2644763: je     26447a8
    0x2644765: mov    rdi,rbx
    0x2644768: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x264476d: mov    r14,rax
    0x2644770: mov    rdi,r14
    0x2644773: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644778: mov    r15,rax
    0x264477b: mov    rdi,r14
    0x264477e: mov    esi,ebp
    0x2644780: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2644785: mov    ebp,eax
    0x2644787: mov    rdi,rbx
    0x264478a: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x264478f: lea    rsi,[rip+0x8aa120]        # 2eee8b6 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x1e6>
    0x2644796: mov    r8d,0x1
    0x264479c: mov    rdi,r15
    0x264479f: mov    edx,ebp
    0x26447a1: mov    ecx,eax
    0x26447a3: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26447a8: add    rsp,0x8
    0x26447ac: pop    rbx
    0x26447ad: pop    r14
    0x26447af: pop    r15
    0x26447b1: pop    rbp
    0x26447b2: ret
    */
    throw "TODO: reconstruct 0x2644750";
}
// XP2 pending 0x26447c0
void GameCore::GameSummary::GeneralPlayerDataProvider::OnReligionFounded(GameCore::PlayerTypes eFounder, GameCore::ReligionTypes eReligion) {
    /* XP2 assembly
    0x26447c0: push   rbp
    0x26447c1: push   r15
    0x26447c3: push   r14
    0x26447c5: push   r13
    0x26447c7: push   r12
    0x26447c9: push   rbx
    0x26447ca: push   rax
    0x26447cb: mov    r12d,edx
    0x26447ce: mov    r15d,esi
    0x26447d1: mov    rbp,rdi
    0x26447d4: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x26447d9: mov    r13,rax
    0x26447dc: mov    rdi,r13
    0x26447df: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x26447e4: mov    r14,rax
    0x26447e7: mov    rdi,r13
    0x26447ea: mov    esi,r15d
    0x26447ed: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x26447f2: mov    ebx,eax
    0x26447f4: mov    rdi,r13
    0x26447f7: mov    esi,r12d
    0x26447fa: call   1f210e0 <GameCore::GameSummary::Instance::GetReligionObjectId(GameCore::ReligionTypes)@plt>
    0x26447ff: mov    r12d,eax
    0x2644802: lea    rsi,[rip+0x90e64d]        # 2f52e56 <typeinfo name for GameCore::Game::Religion+0x1a6>
    0x2644809: mov    rdi,r14
    0x264480c: mov    edx,r12d
    0x264480f: call   1e40ed0 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int)@plt>
    0x2644814: mov    DWORD PTR [rdx+0xc],ebx
    0x2644817: mov    rdi,rbp
    0x264481a: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x264481f: lea    rsi,[rip+0x8a9fe7]        # 2eee80d <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x13d>
    0x2644826: mov    rdi,r14
    0x2644829: mov    edx,r12d
    0x264482c: mov    ecx,eax
    0x264482e: call   1eb4180 <GameCore::GameSummary::Repository::SetDataPoint(char const*, int, int)@plt>
    0x2644833: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2644838: mov    rdi,rax
    0x264483b: mov    esi,r15d
    0x264483e: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2644843: mov    rdi,rax
    0x2644846: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x264484b: mov    rdi,rax
    0x264484e: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2644853: test   rax,rax
    0x2644856: je     264487a
    0x2644858: mov    rdi,r13
    0x264485b: mov    rsi,rax
    0x264485e: call   1f21d10 <GameCore::GameSummary::Instance::GetCityObjectId(GameCore::City::Instance const&)@plt>
    0x2644863: mov    ebx,eax
    0x2644865: lea    rsi,[rip+0x922120]        # 2f6698c <Serialization::CurrentVersion+0x328>
    0x264486c: mov    rdi,r14
    0x264486f: mov    edx,r12d
    0x2644872: call   1e40ed0 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int)@plt>
    0x2644877: mov    DWORD PTR [rdx+0xc],ebx
    0x264487a: add    rsp,0x8
    0x264487e: pop    rbx
    0x264487f: pop    r12
    0x2644881: pop    r13
    0x2644883: pop    r14
    0x2644885: pop    r15
    0x2644887: pop    rbp
    0x2644888: ret
    */
    throw "TODO: reconstruct 0x26447c0";
}
// XP2 pending 0x2644890
void GameCore::GameSummary::GeneralPlayerDataProvider::OnUnitCreated(const GameCore::Unit::Instance * pUnit) {
    /* XP2 assembly
    0x2644890: push   rbp
    0x2644891: push   r15
    0x2644893: push   r14
    0x2644895: push   rbx
    0x2644896: push   rax
    0x2644897: mov    r14,rsi
    0x264489a: mov    rbx,rdi
    0x264489d: mov    rdi,r14
    0x26448a0: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26448a5: mov    ebp,eax
    0x26448a7: mov    rdi,rbx
    0x26448aa: mov    esi,ebp
    0x26448ac: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x26448b1: test   al,al
    0x26448b3: je     2644924
    0x26448b5: mov    rdi,rbx
    0x26448b8: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x26448bd: mov    rbx,rax
    0x26448c0: mov    rdi,rbx
    0x26448c3: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x26448c8: mov    r15,rax
    0x26448cb: mov    rdi,rbx
    0x26448ce: mov    esi,ebp
    0x26448d0: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x26448d5: mov    ebx,eax
    0x26448d7: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26448dc: mov    rbp,rax
    0x26448df: mov    rdi,r14
    0x26448e2: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26448e7: mov    rdi,rbp
    0x26448ea: mov    esi,eax
    0x26448ec: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26448f1: mov    rdi,rax
    0x26448f4: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26448f9: lea    rsi,[rip+0x8a9fc6]        # 2eee8c6 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x1f6>
    0x2644900: mov    rdi,r15
    0x2644903: mov    edx,ebx
    0x2644905: mov    rcx,rax
    0x2644908: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x264490d: mov    esi,0x1
    0x2644912: mov    rdi,rdx
    0x2644915: add    rsp,0x8
    0x2644919: pop    rbx
    0x264491a: pop    r14
    0x264491c: pop    r15
    0x264491e: pop    rbp
    0x264491f: jmp    1e5ae20 <GameCore::GameSummary::DataPoint::AdjustValue(int)@plt>
    0x2644924: add    rsp,0x8
    0x2644928: pop    rbx
    0x2644929: pop    r14
    0x264492b: pop    r15
    0x264492d: pop    rbp
    0x264492e: ret
    */
    throw "TODO: reconstruct 0x2644890";
}
// XP2 pending 0x2644930
void GameCore::GameSummary::GeneralPlayerDataProvider::OnWarDeclared(const GameCore::Player::Instance * attacker, const GameCore::Player::Instance * defender) {
    /* XP2 assembly
    0x2644930: push   rbp
    0x2644931: push   r15
    0x2644933: push   r14
    0x2644935: push   r13
    0x2644937: push   r12
    0x2644939: push   rbx
    0x264493a: push   rax
    0x264493b: mov    r13,rdx
    0x264493e: mov    rbx,rsi
    0x2644941: mov    rbp,rdi
    0x2644944: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2644949: mov    r12,rax
    0x264494c: mov    rdi,r12
    0x264494f: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2644954: mov    r14,rax
    0x2644957: mov    rdi,rbp
    0x264495a: call   1fa1770 <GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const@plt>
    0x264495f: mov    r15d,eax
    0x2644962: test   rbx,rbx
    0x2644965: je     26449a9
    0x2644967: mov    rdi,rbx
    0x264496a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x264496f: mov    rdi,rbp
    0x2644972: mov    esi,eax
    0x2644974: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2644979: test   al,al
    0x264497b: je     26449a9
    0x264497d: mov    rdi,rbx
    0x2644980: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2644985: mov    rdi,r12
    0x2644988: mov    esi,eax
    0x264498a: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x264498f: lea    rsi,[rip+0x9156c2]        # 2f5a058 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x5c8>
    0x2644996: mov    r8d,0x1
    0x264499c: mov    rdi,r14
    0x264499f: mov    edx,eax
    0x26449a1: mov    ecx,r15d
    0x26449a4: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26449a9: test   r13,r13
    0x26449ac: je     26449f0
    0x26449ae: mov    rdi,r13
    0x26449b1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26449b6: mov    rdi,rbp
    0x26449b9: mov    esi,eax
    0x26449bb: call   1f8ca60 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes) const@plt>
    0x26449c0: test   al,al
    0x26449c2: je     26449f0
    0x26449c4: mov    rdi,r13
    0x26449c7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26449cc: mov    rdi,r12
    0x26449cf: mov    esi,eax
    0x26449d1: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x26449d6: lea    rsi,[rip+0x8a9efc]        # 2eee8d9 <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x209>
    0x26449dd: mov    r8d,0x1
    0x26449e3: mov    rdi,r14
    0x26449e6: mov    edx,eax
    0x26449e8: mov    ecx,r15d
    0x26449eb: call   1f775e0 <GameCore::GameSummary::Repository::AdjustDataSetValue(char const*, int, int, int)@plt>
    0x26449f0: add    rsp,0x8
    0x26449f4: pop    rbx
    0x26449f5: pop    r12
    0x26449f7: pop    r13
    0x26449f9: pop    r14
    0x26449fb: pop    r15
    0x26449fd: pop    rbp
    0x26449fe: ret
    */
    throw "TODO: reconstruct 0x2644930";
}
#endif // XP2 scaffold
