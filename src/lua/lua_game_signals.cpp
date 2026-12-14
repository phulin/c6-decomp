
#if 0 // XP2 scaffold
// GameCore::Lua::GameSignals
// XP2 pending 0x2c9b320
void GameCore::Lua::GameSignals::Subscribe() {
    /* XP2 assembly
    0x2c9b320: push   r15
    0x2c9b322: push   r14
    0x2c9b324: push   rbx
    0x2c9b325: sub    rsp,0x640
    0x2c9b32c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c9b331: test   rax,rax
    0x2c9b334: je     2c9bc9c
    0x2c9b33a: mov    rdi,rax
    0x2c9b33d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2c9b342: mov    r14,rax
    0x2c9b345: lea    rbx,[r14+0x708]
    0x2c9b34c: lea    r15,[rsp+0x610]
    0x2c9b354: mov    rdi,r15
    0x2c9b357: call   2c9c160 <std::__1::function<void (unsigned int)>::function<GameCore::Lua::GameSignals::Subscribe()::$_0, void>(GameCore::Lua::GameSignals::Subscribe()::$_0)>
    0x2c9b35c: mov    rdi,rsp
    0x2c9b35f: mov    rsi,rbx
    0x2c9b362: mov    rdx,r15
    0x2c9b365: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2c9b36a: mov    rdi,QWORD PTR [rip+0xe763ff]        # 3b11770 <g_OnGameTurnStarted-0xf5798>
    0x2c9b371: mov    rsi,rsp
    0x2c9b374: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b379: mov    rdi,rsp
    0x2c9b37c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b381: lea    rdi,[rsp+0x610]
    0x2c9b389: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2c9b38e: lea    rbx,[r14+0x750]
    0x2c9b395: lea    r15,[rsp+0x5e0]
    0x2c9b39d: mov    rdi,r15
    0x2c9b3a0: call   2c9c170 <std::__1::function<void (unsigned int)>::function<GameCore::Lua::GameSignals::Subscribe()::$_1, void>(GameCore::Lua::GameSignals::Subscribe()::$_1)>
    0x2c9b3a5: mov    rdi,rsp
    0x2c9b3a8: mov    rsi,rbx
    0x2c9b3ab: mov    rdx,r15
    0x2c9b3ae: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2c9b3b3: mov    rdi,QWORD PTR [rip+0xe7063e]        # 3b0b9f8 <g_OnGameTurnEnded-0xfb520>
    0x2c9b3ba: mov    rsi,rsp
    0x2c9b3bd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b3c2: mov    rdi,rsp
    0x2c9b3c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b3ca: lea    rdi,[rsp+0x5e0]
    0x2c9b3d2: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2c9b3d7: lea    rbx,[r14+0x990]
    0x2c9b3de: lea    r15,[rsp+0x5b0]
    0x2c9b3e6: mov    rdi,r15
    0x2c9b3e9: call   2c9c180 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_2, void>(GameCore::Lua::GameSignals::Subscribe()::$_2)>
    0x2c9b3ee: mov    rdi,rsp
    0x2c9b3f1: mov    rsi,rbx
    0x2c9b3f4: mov    rdx,r15
    0x2c9b3f7: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2c9b3fc: mov    rdi,QWORD PTR [rip+0xe779ad]        # 3b12db0 <g_OnPlayerTurnActivated-0xf4118>
    0x2c9b403: mov    rsi,rsp
    0x2c9b406: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b40b: mov    rdi,rsp
    0x2c9b40e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b413: lea    rdi,[rsp+0x5b0]
    0x2c9b41b: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2c9b420: lea    rbx,[r14+0x9d8]
    0x2c9b427: lea    r15,[rsp+0x580]
    0x2c9b42f: mov    rdi,r15
    0x2c9b432: call   2c9c190 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_3, void>(GameCore::Lua::GameSignals::Subscribe()::$_3)>
    0x2c9b437: mov    rdi,rsp
    0x2c9b43a: mov    rsi,rbx
    0x2c9b43d: mov    rdx,r15
    0x2c9b440: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2c9b445: mov    rdi,QWORD PTR [rip+0xe6dcf4]        # 3b09140 <g_OnPlayerTurnStartComplete-0xfdd98>
    0x2c9b44c: mov    rsi,rsp
    0x2c9b44f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b454: mov    rdi,rsp
    0x2c9b457: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b45c: lea    rdi,[rsp+0x580]
    0x2c9b464: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2c9b469: lea    rbx,[r14+0x288]
    0x2c9b470: lea    r15,[rsp+0x550]
    0x2c9b478: mov    rdi,r15
    0x2c9b47b: call   2c9c1a0 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<GameCore::Lua::GameSignals::Subscribe()::$_4, void>(GameCore::Lua::GameSignals::Subscribe()::$_4)>
    0x2c9b480: mov    rdi,rsp
    0x2c9b483: mov    rsi,rbx
    0x2c9b486: mov    rdx,r15
    0x2c9b489: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x2c9b48e: mov    rdi,QWORD PTR [rip+0xe75eeb]        # 3b11380 <g_OnCityAddedToMap-0xf5b68>
    0x2c9b495: mov    rsi,rsp
    0x2c9b498: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b49d: mov    rdi,rsp
    0x2c9b4a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b4a5: lea    rdi,[rsp+0x550]
    0x2c9b4ad: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x2c9b4b2: lea    rbx,[r14+0x2d0]
    0x2c9b4b9: lea    r15,[rsp+0x520]
    0x2c9b4c1: mov    rdi,r15
    0x2c9b4c4: call   2c9c1b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_5, void>(GameCore::Lua::GameSignals::Subscribe()::$_5)>
    0x2c9b4c9: mov    rdi,rsp
    0x2c9b4cc: mov    rsi,rbx
    0x2c9b4cf: mov    rdx,r15
    0x2c9b4d2: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2c9b4d7: mov    rdi,QWORD PTR [rip+0xe6bba2]        # 3b07080 <g_OnCityConquered-0xffe78>
    0x2c9b4de: mov    rsi,rsp
    0x2c9b4e1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b4e6: mov    rdi,rsp
    0x2c9b4e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b4ee: lea    rdi,[rsp+0x520]
    0x2c9b4f6: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2c9b4fb: lea    rbx,[r14+0x7c8]
    0x2c9b502: lea    r15,[rsp+0x4f0]
    0x2c9b50a: mov    rdi,r15
    0x2c9b50d: call   2c9c1c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_6, void>(GameCore::Lua::GameSignals::Subscribe()::$_6)>
    0x2c9b512: mov    rdi,rsp
    0x2c9b515: mov    rsi,rbx
    0x2c9b518: mov    rdx,r15
    0x2c9b51b: call   1e5f030 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>)@plt>
    0x2c9b520: mov    rdi,QWORD PTR [rip+0xe78941]        # 3b13e68 <g_OnGreatPersonActivated-0xf30c0>
    0x2c9b527: mov    rsi,rsp
    0x2c9b52a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b52f: mov    rdi,rsp
    0x2c9b532: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b537: lea    rdi,[rsp+0x4f0]
    0x2c9b53f: call   1e776b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::~function()@plt>
    0x2c9b544: lea    rbx,[r14+0x8d0]
    0x2c9b54b: lea    r15,[rsp+0x4c0]
    0x2c9b553: mov    rdi,r15
    0x2c9b556: call   2c9c1d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::function<GameCore::Lua::GameSignals::Subscribe()::$_7, void>(GameCore::Lua::GameSignals::Subscribe()::$_7)>
    0x2c9b55b: mov    rdi,rsp
    0x2c9b55e: mov    rsi,rbx
    0x2c9b561: mov    rdx,r15
    0x2c9b564: call   1e0d7c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>)@plt>
    0x2c9b569: mov    rdi,QWORD PTR [rip+0xe7da70]        # 3b18fe0 <g_OnPillage-0xedf58>
    0x2c9b570: mov    rsi,rsp
    0x2c9b573: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b578: mov    rdi,rsp
    0x2c9b57b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b580: lea    rdi,[rsp+0x4c0]
    0x2c9b588: call   1eae450 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::~function()@plt>
    0x2c9b58d: lea    rbx,[r14+0x390]
    0x2c9b594: lea    r15,[rsp+0x490]
    0x2c9b59c: mov    rdi,r15
    0x2c9b59f: call   2c9c1e0 <std::__1::function<void (GameCore::City::Instance const*, int)>::function<GameCore::Lua::GameSignals::Subscribe()::$_8, void>(GameCore::Lua::GameSignals::Subscribe()::$_8)>
    0x2c9b5a4: mov    rdi,rsp
    0x2c9b5a7: mov    rsi,rbx
    0x2c9b5aa: mov    rdx,r15
    0x2c9b5ad: call   1e4b670 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, int)>)@plt>
    0x2c9b5b2: mov    rdi,QWORD PTR [rip+0xe83077]        # 3b1e630 <g_OnCityPopulationChanged-0xe8918>
    0x2c9b5b9: mov    rsi,rsp
    0x2c9b5bc: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b5c1: mov    rdi,rsp
    0x2c9b5c4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b5c9: lea    rdi,[rsp+0x490]
    0x2c9b5d1: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x2c9b5d6: lea    rbx,[r14+0x8b8]
    0x2c9b5dd: lea    r15,[rsp+0x460]
    0x2c9b5e5: mov    rdi,r15
    0x2c9b5e8: call   2c9c1f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_9, void>(GameCore::Lua::GameSignals::Subscribe()::$_9)>
    0x2c9b5ed: mov    rdi,rsp
    0x2c9b5f0: mov    rsi,rbx
    0x2c9b5f3: mov    rdx,r15
    0x2c9b5f6: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x2c9b5fb: mov    rdi,QWORD PTR [rip+0xe79fe6]        # 3b155e8 <g_OnNewMajorityReligion-0xf1970>
    0x2c9b602: mov    rsi,rsp
    0x2c9b605: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b60a: mov    rdi,rsp
    0x2c9b60d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b612: lea    rdi,[rsp+0x460]
    0x2c9b61a: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2c9b61f: lea    rbx,[r14+0x600]
    0x2c9b626: lea    r15,[rsp+0x430]
    0x2c9b62e: mov    rdi,r15
    0x2c9b631: call   2c9c200 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::function<GameCore::Lua::GameSignals::Subscribe()::$_10, void>(GameCore::Lua::GameSignals::Subscribe()::$_10)>
    0x2c9b636: mov    rdi,rsp
    0x2c9b639: mov    rsi,rbx
    0x2c9b63c: mov    rdx,r15
    0x2c9b63f: call   1ee3f60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>)@plt>
    0x2c9b644: mov    rdi,QWORD PTR [rip+0xe7731d]        # 3b12968 <g_OnFaithEarned-0xf4600>
    0x2c9b64b: mov    rsi,rsp
    0x2c9b64e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b653: mov    rdi,rsp
    0x2c9b656: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b65b: lea    rdi,[rsp+0x430]
    0x2c9b663: call   1e57550 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::~function()@plt>
    0x2c9b668: lea    rbx,[r14+0x1428]
    0x2c9b66f: lea    r15,[rsp+0x400]
    0x2c9b677: mov    rdi,r15
    0x2c9b67a: call   2c9c210 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_11, void>(GameCore::Lua::GameSignals::Subscribe()::$_11)>
    0x2c9b67f: mov    rdi,rsp
    0x2c9b682: mov    rsi,rbx
    0x2c9b685: mov    rdx,r15
    0x2c9b688: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2c9b68d: mov    rdi,QWORD PTR [rip+0xe7d814]        # 3b18ea8 <g_OnUnitCreated-0xee0d0>
    0x2c9b694: mov    rsi,rsp
    0x2c9b697: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b69c: mov    rdi,rsp
    0x2c9b69f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b6a4: lea    rdi,[rsp+0x400]
    0x2c9b6ac: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2c9b6b1: lea    rbx,[r14+0x1440]
    0x2c9b6b8: lea    r15,[rsp+0x3d0]
    0x2c9b6c0: mov    rdi,r15
    0x2c9b6c3: call   2c9c220 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_12, void>(GameCore::Lua::GameSignals::Subscribe()::$_12)>
    0x2c9b6c8: mov    rdi,rsp
    0x2c9b6cb: mov    rsi,rbx
    0x2c9b6ce: mov    rdx,r15
    0x2c9b6d1: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2c9b6d6: mov    rdi,QWORD PTR [rip+0xe7c153]        # 3b17830 <g_OnUnitInitialized-0xef758>
    0x2c9b6dd: mov    rsi,rsp
    0x2c9b6e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b6e5: mov    rdi,rsp
    0x2c9b6e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b6ed: lea    rdi,[rsp+0x3d0]
    0x2c9b6f5: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2c9b6fa: lea    rbx,[r14+0x14b8]
    0x2c9b701: lea    r15,[rsp+0x3a0]
    0x2c9b709: mov    rdi,r15
    0x2c9b70c: call   2c9c230 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_13, void>(GameCore::Lua::GameSignals::Subscribe()::$_13)>
    0x2c9b711: mov    rdi,rsp
    0x2c9b714: mov    rsi,rbx
    0x2c9b717: mov    rdx,r15
    0x2c9b71a: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x2c9b71f: mov    rdi,QWORD PTR [rip+0xe73c12]        # 3b0f338 <g_OnUnitRetreated-0xf7c60>
    0x2c9b726: mov    rsi,rsp
    0x2c9b729: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b72e: mov    rdi,rsp
    0x2c9b731: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b736: lea    rdi,[rsp+0x3a0]
    0x2c9b73e: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2c9b743: lea    rbx,[r14+0x528]
    0x2c9b74a: lea    r15,[rsp+0x370]
    0x2c9b752: mov    rdi,r15
    0x2c9b755: call   2c9c240 <std::__1::function<void (GameCore::District::Instance*, bool)>::function<GameCore::Lua::GameSignals::Subscribe()::$_14, void>(GameCore::Lua::GameSignals::Subscribe()::$_14)>
    0x2c9b75a: mov    rdi,rsp
    0x2c9b75d: mov    rsi,rbx
    0x2c9b760: mov    rdx,r15
    0x2c9b763: call   1ecd9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*, bool)>)@plt>
    0x2c9b768: mov    rdi,QWORD PTR [rip+0xe77c39]        # 3b133a8 <g_OnDistrictConstructed-0xf3c00>
    0x2c9b76f: mov    rsi,rsp
    0x2c9b772: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b777: mov    rdi,rsp
    0x2c9b77a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b77f: lea    rdi,[rsp+0x370]
    0x2c9b787: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2c9b78c: lea    rbx,[r14+0x12f0]
    0x2c9b793: lea    r15,[rsp+0x340]
    0x2c9b79b: mov    rdi,r15
    0x2c9b79e: call   2c9c250 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_15, void>(GameCore::Lua::GameSignals::Subscribe()::$_15)>
    0x2c9b7a3: mov    rdi,rsp
    0x2c9b7a6: mov    rsi,rbx
    0x2c9b7a9: mov    rdx,r15
    0x2c9b7ac: call   1f10490 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>)@plt>
    0x2c9b7b1: mov    rdi,QWORD PTR [rip+0xe81950]        # 3b1d108 <g_OnTechResearched-0xe9eb0>
    0x2c9b7b8: mov    rsi,rsp
    0x2c9b7bb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b7c0: mov    rdi,rsp
    0x2c9b7c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b7c8: lea    rdi,[rsp+0x340]
    0x2c9b7d0: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x2c9b7d5: lea    rbx,[r14+0x498]
    0x2c9b7dc: lea    r15,[rsp+0x310]
    0x2c9b7e4: mov    rdi,r15
    0x2c9b7e7: call   2c9c260 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_16, void>(GameCore::Lua::GameSignals::Subscribe()::$_16)>
    0x2c9b7ec: mov    rdi,rsp
    0x2c9b7ef: mov    rsi,rbx
    0x2c9b7f2: mov    rdx,r15
    0x2c9b7f5: call   1ec0c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>)@plt>
    0x2c9b7fa: mov    rdi,QWORD PTR [rip+0xe6cb7f]        # 3b08380 <g_OnCivicCulturevated-0xfec48>
    0x2c9b801: mov    rsi,rsp
    0x2c9b804: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b809: mov    rdi,rsp
    0x2c9b80c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b811: lea    rdi,[rsp+0x310]
    0x2c9b819: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x2c9b81e: lea    rbx,[r14+0xc90]
    0x2c9b825: lea    r15,[rsp+0x2e0]
    0x2c9b82d: mov    rdi,r15
    0x2c9b830: call   2c9c270 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::function<GameCore::Lua::GameSignals::Subscribe()::$_17, void>(GameCore::Lua::GameSignals::Subscribe()::$_17)>
    0x2c9b835: mov    rdi,rsp
    0x2c9b838: mov    rsi,rbx
    0x2c9b83b: mov    rdx,r15
    0x2c9b83e: call   1ec0b60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>)@plt>
    0x2c9b843: mov    rdi,QWORD PTR [rip+0xe80fde]        # 3b1c828 <g_OnPlayerGaveInfluenceToken-0xea7b0>
    0x2c9b84a: mov    rsi,rsp
    0x2c9b84d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b852: mov    rdi,rsp
    0x2c9b855: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b85a: lea    rdi,[rsp+0x2e0]
    0x2c9b862: call   1e15de0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2c9b867: lea    rbx,[r14+0x228]
    0x2c9b86e: lea    r15,[rsp+0x2b0]
    0x2c9b876: mov    rdi,r15
    0x2c9b879: call   2c9c280 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function<GameCore::Lua::GameSignals::Subscribe()::$_18, void>(GameCore::Lua::GameSignals::Subscribe()::$_18)>
    0x2c9b87e: mov    rdi,rsp
    0x2c9b881: mov    rsi,rbx
    0x2c9b884: mov    rdx,r15
    0x2c9b887: call   1f97610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>)@plt>
    0x2c9b88c: mov    rdi,QWORD PTR [rip+0xe6f255]        # 3b0aae8 <g_OnBuildingPillageChanged-0xfc500>
    0x2c9b893: mov    rsi,rsp
    0x2c9b896: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b89b: mov    rdi,rsp
    0x2c9b89e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b8a3: lea    rdi,[rsp+0x2b0]
    0x2c9b8ab: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x2c9b8b0: lea    rbx,[r14+0x1f8]
    0x2c9b8b7: lea    r15,[rsp+0x280]
    0x2c9b8bf: mov    rdi,r15
    0x2c9b8c2: call   2c9c290 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameCore::Lua::GameSignals::Subscribe()::$_19, void>(GameCore::Lua::GameSignals::Subscribe()::$_19)>
    0x2c9b8c7: mov    rdi,rsp
    0x2c9b8ca: mov    rsi,rbx
    0x2c9b8cd: mov    rdx,r15
    0x2c9b8d0: call   1ebb460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x2c9b8d5: mov    rdi,QWORD PTR [rip+0xe76074]        # 3b11950 <g_OnBuildingConstructed-0xf56a8>
    0x2c9b8dc: mov    rsi,rsp
    0x2c9b8df: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b8e4: mov    rdi,rsp
    0x2c9b8e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b8ec: lea    rdi,[rsp+0x280]
    0x2c9b8f4: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2c9b8f9: lea    rbx,[r14+0x11a0]
    0x2c9b900: lea    r15,[rsp+0x250]
    0x2c9b908: mov    rdi,r15
    0x2c9b90b: call   2c9c2a0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_20, void>(GameCore::Lua::GameSignals::Subscribe()::$_20)>
    0x2c9b910: mov    rdi,rsp
    0x2c9b913: mov    rsi,rbx
    0x2c9b916: mov    rdx,r15
    0x2c9b919: call   1e98570 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>)@plt>
    0x2c9b91e: mov    rdi,QWORD PTR [rip+0xe6e9a3]        # 3b0a2c8 <g_OnPolicyEnacted-0xfcd40>
    0x2c9b925: mov    rsi,rsp
    0x2c9b928: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b92d: mov    rdi,rsp
    0x2c9b930: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b935: lea    rdi,[rsp+0x250]
    0x2c9b93d: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x2c9b942: lea    rbx,[r14+0x11b8]
    0x2c9b949: lea    r15,[rsp+0x220]
    0x2c9b951: mov    rdi,r15
    0x2c9b954: call   2c9c2b0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_21, void>(GameCore::Lua::GameSignals::Subscribe()::$_21)>
    0x2c9b959: mov    rdi,rsp
    0x2c9b95c: mov    rsi,rbx
    0x2c9b95f: mov    rdx,r15
    0x2c9b962: call   1e98570 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>)@plt>
    0x2c9b967: mov    rdi,QWORD PTR [rip+0xe76eda]        # 3b12848 <g_OnPolicyRetracted-0xf47d0>
    0x2c9b96e: mov    rsi,rsp
    0x2c9b971: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b976: mov    rdi,rsp
    0x2c9b979: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b97e: lea    rdi,[rsp+0x220]
    0x2c9b986: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x2c9b98b: lea    rbx,[r14+0x11d0]
    0x2c9b992: lea    r15,[rsp+0x1f0]
    0x2c9b99a: mov    rdi,r15
    0x2c9b99d: call   2c9c2c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_22, void>(GameCore::Lua::GameSignals::Subscribe()::$_22)>
    0x2c9b9a2: mov    rdi,rsp
    0x2c9b9a5: mov    rsi,rbx
    0x2c9b9a8: mov    rdx,r15
    0x2c9b9ab: call   1e98570 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>)@plt>
    0x2c9b9b0: mov    rdi,QWORD PTR [rip+0xe6af31]        # 3b068e8 <g_OnPolicyObsoleted-0x100740>
    0x2c9b9b7: mov    rsi,rsp
    0x2c9b9ba: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9b9bf: mov    rdi,rsp
    0x2c9b9c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9b9c7: lea    rdi,[rsp+0x1f0]
    0x2c9b9cf: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x2c9b9d4: lea    rbx,[r14+0x1140]
    0x2c9b9db: lea    r15,[rsp+0x1c0]
    0x2c9b9e3: mov    rdi,r15
    0x2c9b9e6: call   2c9c2d0 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::function<GameCore::Lua::GameSignals::Subscribe()::$_23, void>(GameCore::Lua::GameSignals::Subscribe()::$_23)>
    0x2c9b9eb: mov    rdi,rsp
    0x2c9b9ee: mov    rsi,rbx
    0x2c9b9f1: mov    rdx,r15
    0x2c9b9f4: call   1f93ba0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>)@plt>
    0x2c9b9f9: mov    rdi,QWORD PTR [rip+0xe78138]        # 3b13b38 <g_OnPlotPropertyChanged-0xf3500>
    0x2c9ba00: mov    rsi,rsp
    0x2c9ba03: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9ba08: mov    rdi,rsp
    0x2c9ba0b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9ba10: lea    rdi,[rsp+0x1c0]
    0x2c9ba18: call   1e76460 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::~function()@plt>
    0x2c9ba1d: lea    rbx,[r14+0xf18]
    0x2c9ba24: lea    r15,[rsp+0x190]
    0x2c9ba2c: mov    rdi,r15
    0x2c9ba2f: call   2c9c2e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_24, void>(GameCore::Lua::GameSignals::Subscribe()::$_24)>
    0x2c9ba34: mov    rdi,rsp
    0x2c9ba37: mov    rsi,rbx
    0x2c9ba3a: mov    rdx,r15
    0x2c9ba3d: call   1f88630 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>)@plt>
    0x2c9ba42: mov    rdi,QWORD PTR [rip+0xe7bbe7]        # 3b17630 <g_OnNuclearWeaponDetonated-0xefa18>
    0x2c9ba49: mov    rsi,rsp
    0x2c9ba4c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9ba51: mov    rdi,rsp
    0x2c9ba54: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9ba59: lea    rdi,[rsp+0x190]
    0x2c9ba61: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x2c9ba66: lea    rbx,[r14+0xf30]
    0x2c9ba6d: lea    r15,[rsp+0x160]
    0x2c9ba75: mov    rdi,r15
    0x2c9ba78: call   2c9c2f0 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::function<GameCore::Lua::GameSignals::Subscribe()::$_25, void>(GameCore::Lua::GameSignals::Subscribe()::$_25)>
    0x2c9ba7d: mov    rdi,rsp
    0x2c9ba80: mov    rsi,rbx
    0x2c9ba83: mov    rdx,r15
    0x2c9ba86: call   1e21450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, int, int)>)@plt>
    0x2c9ba8b: mov    rdi,QWORD PTR [rip+0xe7138e]        # 3b0ce20 <g_OnWMDCountChanged-0xfa238>
    0x2c9ba92: mov    rsi,rsp
    0x2c9ba95: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9ba9a: mov    rdi,rsp
    0x2c9ba9d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9baa2: lea    rdi,[rsp+0x160]
    0x2c9baaa: call   1fae330 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::~function()@plt>
    0x2c9baaf: lea    rbx,[r14+0x16e0]
    0x2c9bab6: lea    r15,[rsp+0x130]
    0x2c9babe: mov    rdi,r15
    0x2c9bac1: call   2c9c300 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::function<GameCore::Lua::GameSignals::Subscribe()::$_26, void>(GameCore::Lua::GameSignals::Subscribe()::$_26)>
    0x2c9bac6: mov    rdi,rsp
    0x2c9bac9: mov    rsi,rbx
    0x2c9bacc: mov    rdx,r15
    0x2c9bacf: call   1e0ae90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>)@plt>
    0x2c9bad4: mov    rdi,QWORD PTR [rip+0xe70fbd]        # 3b0ca98 <g_OnUnitMoved-0xfa5d0>
    0x2c9badb: mov    rsi,rsp
    0x2c9bade: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bae3: mov    rdi,rsp
    0x2c9bae6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9baeb: lea    rdi,[rsp+0x130]
    0x2c9baf3: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x2c9baf8: lea    rbx,[r14+0x14e8]
    0x2c9baff: lea    r15,[rsp+0x100]
    0x2c9bb07: mov    rdi,r15
    0x2c9bb0a: call   2c9c310 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_27, void>(GameCore::Lua::GameSignals::Subscribe()::$_27)>
    0x2c9bb0f: mov    rdi,rsp
    0x2c9bb12: mov    rsi,rbx
    0x2c9bb15: mov    rdx,r15
    0x2c9bb18: call   1e5f2f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>)@plt>
    0x2c9bb1d: mov    rdi,QWORD PTR [rip+0xe7783c]        # 3b13360 <g_OnUnitTriggerGoodyHut-0xf3d18>
    0x2c9bb24: mov    rsi,rsp
    0x2c9bb27: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bb2c: mov    rdi,rsp
    0x2c9bb2f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bb34: lea    rdi,[rsp+0x100]
    0x2c9bb3c: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x2c9bb41: lea    rbx,[r14+0x1650]
    0x2c9bb48: lea    r15,[rsp+0xd0]
    0x2c9bb50: mov    rdi,r15
    0x2c9bb53: call   2c9c320 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_28, void>(GameCore::Lua::GameSignals::Subscribe()::$_28)>
    0x2c9bb58: mov    rdi,rsp
    0x2c9bb5b: mov    rsi,rbx
    0x2c9bb5e: mov    rdx,r15
    0x2c9bb61: call   1f2d0c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>)@plt>
    0x2c9bb66: mov    rdi,QWORD PTR [rip+0xe8455b]        # 3b200c8 <g_PostUnitPromotionEarned-0xe6fc0>
    0x2c9bb6d: mov    rsi,rsp
    0x2c9bb70: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bb75: mov    rdi,rsp
    0x2c9bb78: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bb7d: lea    rdi,[rsp+0xd0]
    0x2c9bb85: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x2c9bb8a: lea    rbx,[r14+0x4c8]
    0x2c9bb91: lea    r15,[rsp+0xa0]
    0x2c9bb99: mov    rdi,r15
    0x2c9bb9c: call   2c9c330 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::Lua::GameSignals::Subscribe()::$_29, void>(GameCore::Lua::GameSignals::Subscribe()::$_29)>
    0x2c9bba1: mov    rdi,rsp
    0x2c9bba4: mov    rsi,rbx
    0x2c9bba7: mov    rdx,r15
    0x2c9bbaa: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x2c9bbaf: mov    rdi,QWORD PTR [rip+0xe8633a]        # 3b21ef0 <g_OnCombatOccurred-0xe51a8>
    0x2c9bbb6: mov    rsi,rsp
    0x2c9bbb9: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bbbe: mov    rdi,rsp
    0x2c9bbc1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bbc6: lea    rdi,[rsp+0xa0]
    0x2c9bbce: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2c9bbd3: lea    rbx,[r14+0x1368]
    0x2c9bbda: lea    r15,[rsp+0x70]
    0x2c9bbdf: mov    rdi,r15
    0x2c9bbe2: call   2c9c340 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::function<GameCore::Lua::GameSignals::Subscribe()::$_30, void>(GameCore::Lua::GameSignals::Subscribe()::$_30)>
    0x2c9bbe7: mov    rdi,rsp
    0x2c9bbea: mov    rsi,rbx
    0x2c9bbed: mov    rdx,r15
    0x2c9bbf0: call   1e60b70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>)@plt>
    0x2c9bbf5: mov    rdi,QWORD PTR [rip+0xe7e7e4]        # 3b1a3e0 <g_OnTradeRoutePlundered-0xeccc8>
    0x2c9bbfc: mov    rsi,rsp
    0x2c9bbff: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bc04: mov    rdi,rsp
    0x2c9bc07: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bc0c: lea    rdi,[rsp+0x70]
    0x2c9bc11: call   1e96ca0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::~function()@plt>
    0x2c9bc16: lea    rbx,[r14+0x810]
    0x2c9bc1d: lea    r15,[rsp+0x40]
    0x2c9bc22: mov    rdi,r15
    0x2c9bc25: call   2c9c350 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::Lua::GameSignals::Subscribe()::$_31, void>(GameCore::Lua::GameSignals::Subscribe()::$_31)>
    0x2c9bc2a: mov    rdi,rsp
    0x2c9bc2d: mov    rsi,rbx
    0x2c9bc30: mov    rdx,r15
    0x2c9bc33: call   1f40640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>)@plt>
    0x2c9bc38: mov    rdi,QWORD PTR [rip+0xe7a539]        # 3b16178 <g_OnImprovementPillaged-0xf0f40>
    0x2c9bc3f: mov    rsi,rsp
    0x2c9bc42: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bc47: mov    rdi,rsp
    0x2c9bc4a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bc4f: lea    rdi,[rsp+0x40]
    0x2c9bc54: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2c9bc59: add    r14,0x9a8
    0x2c9bc60: lea    rbx,[rsp+0x10]
    0x2c9bc65: mov    rdi,rbx
    0x2c9bc68: call   2c9c360 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::Lua::GameSignals::Subscribe()::$_32, void>(GameCore::Lua::GameSignals::Subscribe()::$_32)>
    0x2c9bc6d: mov    rdi,rsp
    0x2c9bc70: mov    rsi,r14
    0x2c9bc73: mov    rdx,rbx
    0x2c9bc76: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2c9bc7b: mov    rdi,QWORD PTR [rip+0xe79efe]        # 3b15b80 <g_OnPlayerTurnEnded-0xf1548>
    0x2c9bc82: mov    rsi,rsp
    0x2c9bc85: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2c9bc8a: mov    rdi,rsp
    0x2c9bc8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bc92: lea    rdi,[rsp+0x10]
    0x2c9bc97: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2c9bc9c: add    rsp,0x640
    0x2c9bca3: pop    rbx
    0x2c9bca4: pop    r14
    0x2c9bca6: pop    r15
    0x2c9bca8: ret
    0x2c9bca9: mov    rbx,rax
    0x2c9bcac: mov    rdi,rsp
    0x2c9bcaf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bcb4: jmp    2c9bcb9
    0x2c9bcb6: mov    rbx,rax
    0x2c9bcb9: lea    rdi,[rsp+0x10]
    0x2c9bcbe: jmp    2c9c103
    0x2c9bcc3: mov    rbx,rax
    0x2c9bcc6: mov    rdi,rsp
    0x2c9bcc9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bcce: jmp    2c9bcd3
    0x2c9bcd0: mov    rbx,rax
    0x2c9bcd3: lea    rdi,[rsp+0x40]
    0x2c9bcd8: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2c9bcdd: mov    rdi,rbx
    0x2c9bce0: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bce5: mov    rbx,rax
    0x2c9bce8: mov    rdi,rsp
    0x2c9bceb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bcf0: jmp    2c9bcf5
    0x2c9bcf2: mov    rbx,rax
    0x2c9bcf5: lea    rdi,[rsp+0x70]
    0x2c9bcfa: call   1e96ca0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>::~function()@plt>
    0x2c9bcff: mov    rdi,rbx
    0x2c9bd02: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bd07: mov    rbx,rax
    0x2c9bd0a: mov    rdi,rsp
    0x2c9bd0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bd12: jmp    2c9bd17
    0x2c9bd14: mov    rbx,rax
    0x2c9bd17: lea    rdi,[rsp+0xa0]
    0x2c9bd1f: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2c9bd24: mov    rdi,rbx
    0x2c9bd27: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bd2c: mov    rbx,rax
    0x2c9bd2f: mov    rdi,rsp
    0x2c9bd32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bd37: jmp    2c9bd3c
    0x2c9bd39: mov    rbx,rax
    0x2c9bd3c: lea    rdi,[rsp+0xd0]
    0x2c9bd44: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x2c9bd49: mov    rdi,rbx
    0x2c9bd4c: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bd51: mov    rbx,rax
    0x2c9bd54: mov    rdi,rsp
    0x2c9bd57: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bd5c: jmp    2c9bd61
    0x2c9bd5e: mov    rbx,rax
    0x2c9bd61: lea    rdi,[rsp+0x100]
    0x2c9bd69: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x2c9bd6e: mov    rdi,rbx
    0x2c9bd71: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bd76: mov    rbx,rax
    0x2c9bd79: mov    rdi,rsp
    0x2c9bd7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bd81: jmp    2c9bd86
    0x2c9bd83: mov    rbx,rax
    0x2c9bd86: lea    rdi,[rsp+0x130]
    0x2c9bd8e: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x2c9bd93: mov    rdi,rbx
    0x2c9bd96: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bd9b: mov    rbx,rax
    0x2c9bd9e: mov    rdi,rsp
    0x2c9bda1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bda6: jmp    2c9bdab
    0x2c9bda8: mov    rbx,rax
    0x2c9bdab: lea    rdi,[rsp+0x160]
    0x2c9bdb3: call   1fae330 <std::__1::function<void (GameCore::Player::Instance const*, int, int)>::~function()@plt>
    0x2c9bdb8: mov    rdi,rbx
    0x2c9bdbb: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bdc0: mov    rbx,rax
    0x2c9bdc3: mov    rdi,rsp
    0x2c9bdc6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bdcb: jmp    2c9bdd0
    0x2c9bdcd: mov    rbx,rax
    0x2c9bdd0: lea    rdi,[rsp+0x190]
    0x2c9bdd8: call   1f56e40 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes)>::~function()@plt>
    0x2c9bddd: mov    rdi,rbx
    0x2c9bde0: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bde5: mov    rbx,rax
    0x2c9bde8: mov    rdi,rsp
    0x2c9bdeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bdf0: jmp    2c9bdf5
    0x2c9bdf2: mov    rbx,rax
    0x2c9bdf5: lea    rdi,[rsp+0x1c0]
    0x2c9bdfd: call   1e76460 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::~function()@plt>
    0x2c9be02: mov    rdi,rbx
    0x2c9be05: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9be0a: mov    rbx,rax
    0x2c9be0d: mov    rdi,rsp
    0x2c9be10: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9be15: jmp    2c9be1a
    0x2c9be17: mov    rbx,rax
    0x2c9be1a: lea    rdi,[rsp+0x1f0]
    0x2c9be22: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x2c9be27: mov    rdi,rbx
    0x2c9be2a: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9be2f: mov    rbx,rax
    0x2c9be32: mov    rdi,rsp
    0x2c9be35: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9be3a: jmp    2c9be3f
    0x2c9be3c: mov    rbx,rax
    0x2c9be3f: lea    rdi,[rsp+0x220]
    0x2c9be47: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x2c9be4c: mov    rdi,rbx
    0x2c9be4f: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9be54: mov    rbx,rax
    0x2c9be57: mov    rdi,rsp
    0x2c9be5a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9be5f: jmp    2c9be64
    0x2c9be61: mov    rbx,rax
    0x2c9be64: lea    rdi,[rsp+0x250]
    0x2c9be6c: call   1e0c570 <std::__1::function<void (GameCore::Player::Instance*, GameCore::PolicyTypes)>::~function()@plt>
    0x2c9be71: mov    rdi,rbx
    0x2c9be74: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9be79: mov    rbx,rax
    0x2c9be7c: mov    rdi,rsp
    0x2c9be7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9be84: jmp    2c9be89
    0x2c9be86: mov    rbx,rax
    0x2c9be89: lea    rdi,[rsp+0x280]
    0x2c9be91: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x2c9be96: mov    rdi,rbx
    0x2c9be99: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9be9e: mov    rbx,rax
    0x2c9bea1: mov    rdi,rsp
    0x2c9bea4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bea9: jmp    2c9beae
    0x2c9beab: mov    rbx,rax
    0x2c9beae: lea    rdi,[rsp+0x2b0]
    0x2c9beb6: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x2c9bebb: mov    rdi,rbx
    0x2c9bebe: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bec3: mov    rbx,rax
    0x2c9bec6: mov    rdi,rsp
    0x2c9bec9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bece: jmp    2c9bed3
    0x2c9bed0: mov    rbx,rax
    0x2c9bed3: lea    rdi,[rsp+0x2e0]
    0x2c9bedb: call   1e15de0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2c9bee0: mov    rdi,rbx
    0x2c9bee3: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bee8: mov    rbx,rax
    0x2c9beeb: mov    rdi,rsp
    0x2c9beee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bef3: jmp    2c9bef8
    0x2c9bef5: mov    rbx,rax
    0x2c9bef8: lea    rdi,[rsp+0x310]
    0x2c9bf00: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x2c9bf05: mov    rdi,rbx
    0x2c9bf08: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bf0d: mov    rbx,rax
    0x2c9bf10: mov    rdi,rsp
    0x2c9bf13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bf18: jmp    2c9bf1d
    0x2c9bf1a: mov    rbx,rax
    0x2c9bf1d: lea    rdi,[rsp+0x340]
    0x2c9bf25: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x2c9bf2a: mov    rdi,rbx
    0x2c9bf2d: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bf32: mov    rbx,rax
    0x2c9bf35: mov    rdi,rsp
    0x2c9bf38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bf3d: jmp    2c9bf42
    0x2c9bf3f: mov    rbx,rax
    0x2c9bf42: lea    rdi,[rsp+0x370]
    0x2c9bf4a: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2c9bf4f: mov    rdi,rbx
    0x2c9bf52: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bf57: mov    rbx,rax
    0x2c9bf5a: mov    rdi,rsp
    0x2c9bf5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bf62: jmp    2c9bf67
    0x2c9bf64: mov    rbx,rax
    0x2c9bf67: lea    rdi,[rsp+0x3a0]
    0x2c9bf6f: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2c9bf74: mov    rdi,rbx
    0x2c9bf77: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bf7c: mov    rbx,rax
    0x2c9bf7f: mov    rdi,rsp
    0x2c9bf82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bf87: jmp    2c9bf8c
    0x2c9bf89: mov    rbx,rax
    0x2c9bf8c: lea    rdi,[rsp+0x3d0]
    0x2c9bf94: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2c9bf99: mov    rdi,rbx
    0x2c9bf9c: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bfa1: mov    rbx,rax
    0x2c9bfa4: mov    rdi,rsp
    0x2c9bfa7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bfac: jmp    2c9bfb1
    0x2c9bfae: mov    rbx,rax
    0x2c9bfb1: lea    rdi,[rsp+0x400]
    0x2c9bfb9: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2c9bfbe: mov    rdi,rbx
    0x2c9bfc1: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bfc6: mov    rbx,rax
    0x2c9bfc9: mov    rdi,rsp
    0x2c9bfcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bfd1: jmp    2c9bfd6
    0x2c9bfd3: mov    rbx,rax
    0x2c9bfd6: lea    rdi,[rsp+0x430]
    0x2c9bfde: call   1e57550 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>)>::~function()@plt>
    0x2c9bfe3: mov    rdi,rbx
    0x2c9bfe6: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9bfeb: mov    rbx,rax
    0x2c9bfee: mov    rdi,rsp
    0x2c9bff1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9bff6: jmp    2c9bffb
    0x2c9bff8: mov    rbx,rax
    0x2c9bffb: lea    rdi,[rsp+0x460]
    0x2c9c003: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2c9c008: mov    rdi,rbx
    0x2c9c00b: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c010: mov    rbx,rax
    0x2c9c013: mov    rdi,rsp
    0x2c9c016: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c01b: jmp    2c9c020
    0x2c9c01d: mov    rbx,rax
    0x2c9c020: lea    rdi,[rsp+0x490]
    0x2c9c028: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x2c9c02d: mov    rdi,rbx
    0x2c9c030: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c035: mov    rbx,rax
    0x2c9c038: mov    rdi,rsp
    0x2c9c03b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c040: jmp    2c9c045
    0x2c9c042: mov    rbx,rax
    0x2c9c045: lea    rdi,[rsp+0x4c0]
    0x2c9c04d: call   1eae450 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>::~function()@plt>
    0x2c9c052: mov    rdi,rbx
    0x2c9c055: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c05a: mov    rbx,rax
    0x2c9c05d: mov    rdi,rsp
    0x2c9c060: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c065: jmp    2c9c06a
    0x2c9c067: mov    rbx,rax
    0x2c9c06a: lea    rdi,[rsp+0x4f0]
    0x2c9c072: call   1e776b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::~function()@plt>
    0x2c9c077: mov    rdi,rbx
    0x2c9c07a: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c07f: mov    rbx,rax
    0x2c9c082: mov    rdi,rsp
    0x2c9c085: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c08a: jmp    2c9c08f
    0x2c9c08c: mov    rbx,rax
    0x2c9c08f: lea    rdi,[rsp+0x520]
    0x2c9c097: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2c9c09c: mov    rdi,rbx
    0x2c9c09f: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c0a4: mov    rbx,rax
    0x2c9c0a7: mov    rdi,rsp
    0x2c9c0aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c0af: jmp    2c9c0b4
    0x2c9c0b1: mov    rbx,rax
    0x2c9c0b4: lea    rdi,[rsp+0x550]
    0x2c9c0bc: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x2c9c0c1: mov    rdi,rbx
    0x2c9c0c4: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c0c9: mov    rbx,rax
    0x2c9c0cc: mov    rdi,rsp
    0x2c9c0cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c0d4: lea    rdi,[rsp+0x580]
    0x2c9c0dc: jmp    2c9c103
    0x2c9c0de: mov    rbx,rax
    0x2c9c0e1: lea    rdi,[rsp+0x580]
    0x2c9c0e9: jmp    2c9c103
    0x2c9c0eb: mov    rbx,rax
    0x2c9c0ee: mov    rdi,rsp
    0x2c9c0f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c0f6: jmp    2c9c0fb
    0x2c9c0f8: mov    rbx,rax
    0x2c9c0fb: lea    rdi,[rsp+0x5b0]
    0x2c9c103: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2c9c108: mov    rdi,rbx
    0x2c9c10b: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c110: mov    rbx,rax
    0x2c9c113: mov    rdi,rsp
    0x2c9c116: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c11b: jmp    2c9c120
    0x2c9c11d: mov    rbx,rax
    0x2c9c120: lea    rdi,[rsp+0x5e0]
    0x2c9c128: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2c9c12d: mov    rdi,rbx
    0x2c9c130: call   1f76d40 <_Unwind_Resume@plt>
    0x2c9c135: mov    rbx,rax
    0x2c9c138: mov    rdi,rsp
    0x2c9c13b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9c140: jmp    2c9c145
    0x2c9c142: mov    rbx,rax
    0x2c9c145: lea    rdi,[rsp+0x610]
    0x2c9c14d: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2c9c152: mov    rdi,rbx
    0x2c9c155: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c9b320";
}
// XP2 pending 0x2c9c370
void GameCore::Lua::GameSignals::Unsubscribe() {
    /* XP2 assembly
    0x2c9c370: push   rax
    0x2c9c371: mov    rdi,QWORD PTR [rip+0xe753f8]        # 3b11770 <g_OnGameTurnStarted-0xf5798>
    0x2c9c378: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c37d: mov    rdi,QWORD PTR [rip+0xe6f674]        # 3b0b9f8 <g_OnGameTurnEnded-0xfb520>
    0x2c9c384: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c389: mov    rdi,QWORD PTR [rip+0xe76a20]        # 3b12db0 <g_OnPlayerTurnActivated-0xf4118>
    0x2c9c390: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c395: mov    rdi,QWORD PTR [rip+0xe6cda4]        # 3b09140 <g_OnPlayerTurnStartComplete-0xfdd98>
    0x2c9c39c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3a1: mov    rdi,QWORD PTR [rip+0xe74fd8]        # 3b11380 <g_OnCityAddedToMap-0xf5b68>
    0x2c9c3a8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3ad: mov    rdi,QWORD PTR [rip+0xe6accc]        # 3b07080 <g_OnCityConquered-0xffe78>
    0x2c9c3b4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3b9: mov    rdi,QWORD PTR [rip+0xe77aa8]        # 3b13e68 <g_OnGreatPersonActivated-0xf30c0>
    0x2c9c3c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3c5: mov    rdi,QWORD PTR [rip+0xe7cc14]        # 3b18fe0 <g_OnPillage-0xedf58>
    0x2c9c3cc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3d1: mov    rdi,QWORD PTR [rip+0xe82258]        # 3b1e630 <g_OnCityPopulationChanged-0xe8918>
    0x2c9c3d8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3dd: mov    rdi,QWORD PTR [rip+0xe79204]        # 3b155e8 <g_OnNewMajorityReligion-0xf1970>
    0x2c9c3e4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3e9: mov    rdi,QWORD PTR [rip+0xe76578]        # 3b12968 <g_OnFaithEarned-0xf4600>
    0x2c9c3f0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c3f5: mov    rdi,QWORD PTR [rip+0xe7caac]        # 3b18ea8 <g_OnUnitCreated-0xee0d0>
    0x2c9c3fc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c401: mov    rdi,QWORD PTR [rip+0xe7b428]        # 3b17830 <g_OnUnitInitialized-0xef758>
    0x2c9c408: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c40d: mov    rdi,QWORD PTR [rip+0xe72f24]        # 3b0f338 <g_OnUnitRetreated-0xf7c60>
    0x2c9c414: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c419: mov    rdi,QWORD PTR [rip+0xe76f88]        # 3b133a8 <g_OnDistrictConstructed-0xf3c00>
    0x2c9c420: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c425: mov    rdi,QWORD PTR [rip+0xe6bf54]        # 3b08380 <g_OnCivicCulturevated-0xfec48>
    0x2c9c42c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c431: mov    rdi,QWORD PTR [rip+0xe80cd0]        # 3b1d108 <g_OnTechResearched-0xe9eb0>
    0x2c9c438: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c43d: mov    rdi,QWORD PTR [rip+0xe803e4]        # 3b1c828 <g_OnPlayerGaveInfluenceToken-0xea7b0>
    0x2c9c444: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c449: mov    rdi,QWORD PTR [rip+0xe6e698]        # 3b0aae8 <g_OnBuildingPillageChanged-0xfc500>
    0x2c9c450: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c455: mov    rdi,QWORD PTR [rip+0xe754f4]        # 3b11950 <g_OnBuildingConstructed-0xf56a8>
    0x2c9c45c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c461: mov    rdi,QWORD PTR [rip+0xe6de60]        # 3b0a2c8 <g_OnPolicyEnacted-0xfcd40>
    0x2c9c468: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c46d: mov    rdi,QWORD PTR [rip+0xe763d4]        # 3b12848 <g_OnPolicyRetracted-0xf47d0>
    0x2c9c474: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c479: mov    rdi,QWORD PTR [rip+0xe6a468]        # 3b068e8 <g_OnPolicyObsoleted-0x100740>
    0x2c9c480: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c485: mov    rdi,QWORD PTR [rip+0xe776ac]        # 3b13b38 <g_OnPlotPropertyChanged-0xf3500>
    0x2c9c48c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c491: mov    rdi,QWORD PTR [rip+0xe7b198]        # 3b17630 <g_OnNuclearWeaponDetonated-0xefa18>
    0x2c9c498: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c49d: mov    rdi,QWORD PTR [rip+0xe7097c]        # 3b0ce20 <g_OnWMDCountChanged-0xfa238>
    0x2c9c4a4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4a9: mov    rdi,QWORD PTR [rip+0xe705e8]        # 3b0ca98 <g_OnUnitMoved-0xfa5d0>
    0x2c9c4b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4b5: mov    rdi,QWORD PTR [rip+0xe76ea4]        # 3b13360 <g_OnUnitTriggerGoodyHut-0xf3d18>
    0x2c9c4bc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4c1: mov    rdi,QWORD PTR [rip+0xe83c00]        # 3b200c8 <g_PostUnitPromotionEarned-0xe6fc0>
    0x2c9c4c8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4cd: mov    rdi,QWORD PTR [rip+0xe85a1c]        # 3b21ef0 <g_OnCombatOccurred-0xe51a8>
    0x2c9c4d4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4d9: mov    rdi,QWORD PTR [rip+0xe7df00]        # 3b1a3e0 <g_OnTradeRoutePlundered-0xeccc8>
    0x2c9c4e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4e5: mov    rdi,QWORD PTR [rip+0xe79c8c]        # 3b16178 <g_OnImprovementPillaged-0xf0f40>
    0x2c9c4ec: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9c4f1: mov    rdi,QWORD PTR [rip+0xe79688]        # 3b15b80 <g_OnPlayerTurnEnded-0xf1548>
    0x2c9c4f8: pop    rax
    0x2c9c4f9: jmp    1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    */
    throw "TODO: reconstruct 0x2c9c370";
}
#endif // XP2 scaffold
