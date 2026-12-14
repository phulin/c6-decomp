
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::ClimateDataHandler
// XP2 pending 0x2730c20
GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler() {
    /* XP2 assembly
    0x2730c20: push   r14
    0x2730c22: push   rbx
    0x2730c23: push   rax
    0x2730c24: mov    r14,rdi
    0x2730c27: mov    rbx,QWORD PTR [rip+0x13d7e7a]        # 3b08aa8 <VTT for GameCore::Cache::Game::Climate::ClimateDataHandler+0x53bd8>
    0x2730c2e: mov    rsi,rbx
    0x2730c31: call   1e43670 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x2730c36: lea    rdi,[r14+0x3a0]
    0x2730c3d: lea    rsi,[rbx+0x98]
    0x2730c44: call   1f81bf0 <GameCore::Game::Climate::OneOffModel::~OneOffModel()@plt>
    0x2730c49: lea    rdi,[r14+0x398]
    0x2730c50: lea    rsi,[rbx+0x90]
    0x2730c57: call   1f98e50 <GameCore::Game::Climate::DroughtModel::~DroughtModel()@plt>
    0x2730c5c: lea    rdi,[r14+0x390]
    0x2730c63: lea    rsi,[rbx+0x88]
    0x2730c6a: call   1f37a80 <GameCore::Game::Climate::StormModel::~StormModel()@plt>
    0x2730c6f: lea    rdi,[r14+0x388]
    0x2730c76: mov    rsi,rbx
    0x2730c79: sub    rsi,0xffffffffffffff80
    0x2730c7d: call   1ea1310 <GameCore::Game::Climate::ResourceModel::~ResourceModel()@plt>
    0x2730c82: lea    rdi,[r14+0x380]
    0x2730c89: lea    rsi,[rbx+0x78]
    0x2730c8d: call   1f3dbe0 <GameCore::Game::Climate::AtmosphereModel::~AtmosphereModel()@plt>
    0x2730c92: add    rbx,0x70
    0x2730c96: mov    rdi,r14
    0x2730c99: mov    rsi,rbx
    0x2730c9c: call   1f1dfe0 <GameCore::Game::Climate::SeaLevelModel::~SeaLevelModel()@plt>
    0x2730ca1: add    r14,0x8
    0x2730ca5: mov    rdi,r14
    0x2730ca8: add    rsp,0x8
    0x2730cac: pop    rbx
    0x2730cad: pop    r14
    0x2730caf: jmp    1eb2830 <GameCore::Game::Climate::ClimateData::~ClimateData()@plt>
    */
    throw "TODO: reconstruct 0x2730c20";
}
// XP2 pending 0x273a870
GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler() {
    /* XP2 assembly
    0x273a870: add    rsi,0x8
    0x273a874: jmp    1f73590 <GameCore::Game::Climate::ClimateDataModel::~ClimateDataModel()@plt>
    */
    throw "TODO: reconstruct 0x273a870";
}
// XP2 pending 0x2730b30
GameCore::Cache::Game::Climate::ClimateDataHandler::ClimateDataHandler() {
    /* XP2 assembly
    0x2730b30: push   r14
    0x2730b32: push   rbx
    0x2730b33: push   rax
    0x2730b34: mov    rbx,rdi
    0x2730b37: lea    rdi,[rbx+0x8]
    0x2730b3b: call   1e1d370 <GameCore::Game::Climate::ClimateData::ClimateData()@plt>
    0x2730b40: mov    r14,QWORD PTR [rip+0x13d7f61]        # 3b08aa8 <VTT for GameCore::Cache::Game::Climate::ClimateDataHandler+0x53bd8>
    0x2730b47: lea    rsi,[r14+0x70]
    0x2730b4b: mov    rdi,rbx
    0x2730b4e: call   1f07a80 <GameCore::Game::Climate::SeaLevelModel::SeaLevelModel()@plt>
    0x2730b53: lea    rdi,[rbx+0x380]
    0x2730b5a: lea    rsi,[r14+0x78]
    0x2730b5e: call   1f6a8c0 <GameCore::Game::Climate::AtmosphereModel::AtmosphereModel()@plt>
    0x2730b63: lea    rdi,[rbx+0x388]
    0x2730b6a: mov    rsi,r14
    0x2730b6d: sub    rsi,0xffffffffffffff80
    0x2730b71: call   1f6a8d0 <GameCore::Game::Climate::ResourceModel::ResourceModel()@plt>
    0x2730b76: lea    rdi,[rbx+0x390]
    0x2730b7d: lea    rsi,[r14+0x88]
    0x2730b84: call   1e01420 <GameCore::Game::Climate::StormModel::StormModel()@plt>
    0x2730b89: lea    rdi,[rbx+0x398]
    0x2730b90: lea    rsi,[r14+0x90]
    0x2730b97: call   1f9b570 <GameCore::Game::Climate::DroughtModel::DroughtModel()@plt>
    0x2730b9c: lea    rdi,[rbx+0x3a0]
    0x2730ba3: lea    rsi,[r14+0x98]
    0x2730baa: call   1ec8630 <GameCore::Game::Climate::OneOffModel::OneOffModel()@plt>
    0x2730baf: add    r14,0x8
    0x2730bb3: mov    rdi,rbx
    0x2730bb6: mov    rsi,r14
    0x2730bb9: call   1e07a00 <GameCore::Game::Climate::ClimateDataModel::ClimateDataModel()@plt>
    0x2730bbe: mov    rax,QWORD PTR [rip+0x13dd3a3]        # 3b0df68 <vtable for GameCore::Cache::Game::Climate::ClimateDataHandler+0x59160>
    0x2730bc5: lea    rcx,[rax+0x48]
    0x2730bc9: mov    QWORD PTR [rbx],rcx
    0x2730bcc: lea    rcx,[rax+0x60]
    0x2730bd0: mov    QWORD PTR [rbx+0x380],rcx
    0x2730bd7: lea    rcx,[rax+0x78]
    0x2730bdb: mov    QWORD PTR [rbx+0x388],rcx
    0x2730be2: lea    rcx,[rax+0x90]
    0x2730be9: mov    QWORD PTR [rbx+0x390],rcx
    0x2730bf0: lea    rcx,[rax+0xa8]
    0x2730bf7: mov    QWORD PTR [rbx+0x398],rcx
    0x2730bfe: add    rax,0xc0
    0x2730c04: mov    QWORD PTR [rbx+0x3a0],rax
    0x2730c0b: add    rsp,0x8
    0x2730c0f: pop    rbx
    0x2730c10: pop    r14
    0x2730c12: ret
    */
    throw "TODO: reconstruct 0x2730b30";
}
// XP2 pending 0x272f130
void GameCore::Cache::Game::Climate::ClimateDataHandler::Update(const GameCore::Game::Climate::ClimateData & kSource) {
    /* XP2 assembly
    0x272f130: push   r14
    0x272f132: push   rbx
    0x272f133: push   rax
    0x272f134: mov    r14,rsi
    0x272f137: mov    rbx,rdi
    0x272f13a: mov    rax,QWORD PTR [rbx]
    0x272f13d: mov    rax,QWORD PTR [rax-0x18]
    0x272f141: lea    rdi,[rbx+rax*1]
    0x272f145: add    rdi,0x90
    0x272f14c: lea    rsi,[r14+0xa0]
    0x272f153: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f158: mov    rax,QWORD PTR [rbx]
    0x272f15b: mov    rax,QWORD PTR [rax-0x18]
    0x272f15f: lea    rdi,[rbx+rax*1]
    0x272f163: add    rdi,0xa8
    0x272f16a: lea    rsi,[r14+0xb8]
    0x272f171: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f176: mov    rax,QWORD PTR [rbx]
    0x272f179: mov    rdi,QWORD PTR [rax-0x18]
    0x272f17d: add    rdi,rbx
    0x272f180: lea    rsi,[r14+0x10]
    0x272f184: call   1eb7ba0 <void CopyAssignment<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData> >(FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>&, eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator> const&)@plt>
    0x272f189: mov    rax,QWORD PTR [rbx]
    0x272f18c: mov    rax,QWORD PTR [rax-0x18]
    0x272f190: lea    rdi,[rbx+rax*1]
    0x272f194: add    rdi,0x60
    0x272f198: lea    rsi,[r14+0x70]
    0x272f19c: call   1f630c0 <void CopyAssignment<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData> >(FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>&, eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator> const&)@plt>
    0x272f1a1: mov    rax,QWORD PTR [rbx]
    0x272f1a4: mov    rax,QWORD PTR [rax-0x18]
    0x272f1a8: lea    rdi,[rbx+rax*1]
    0x272f1ac: add    rdi,0xc0
    0x272f1b3: lea    rsi,[r14+0xd0]
    0x272f1ba: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f1bf: mov    rax,QWORD PTR [rbx]
    0x272f1c2: mov    rax,QWORD PTR [rax-0x18]
    0x272f1c6: lea    rdi,[rbx+rax*1]
    0x272f1ca: add    rdi,0xd8
    0x272f1d1: lea    rsi,[r14+0xe8]
    0x272f1d8: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f1dd: mov    rax,QWORD PTR [rbx]
    0x272f1e0: mov    rax,QWORD PTR [rax-0x18]
    0x272f1e4: lea    rdi,[rbx+rax*1]
    0x272f1e8: add    rdi,0xf0
    0x272f1ef: lea    rsi,[r14+0x100]
    0x272f1f6: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f1fb: mov    rax,QWORD PTR [rbx]
    0x272f1fe: mov    rax,QWORD PTR [rax-0x18]
    0x272f202: lea    rdi,[rbx+rax*1]
    0x272f206: add    rdi,0x108
    0x272f20d: lea    rsi,[r14+0x118]
    0x272f214: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f219: mov    rax,QWORD PTR [rbx]
    0x272f21c: mov    rax,QWORD PTR [rax-0x18]
    0x272f220: lea    rdi,[rbx+rax*1]
    0x272f224: add    rdi,0x120
    0x272f22b: lea    rsi,[r14+0x130]
    0x272f232: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f237: mov    rax,QWORD PTR [rbx]
    0x272f23a: mov    rax,QWORD PTR [rax-0x18]
    0x272f23e: lea    rdi,[rbx+rax*1]
    0x272f242: add    rdi,0x138
    0x272f249: lea    rsi,[r14+0x148]
    0x272f250: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f255: mov    rax,QWORD PTR [rbx]
    0x272f258: mov    rax,QWORD PTR [rax-0x18]
    0x272f25c: lea    rdi,[rbx+rax*1]
    0x272f260: add    rdi,0x150
    0x272f267: lea    rsi,[r14+0x160]
    0x272f26e: call   1ed5ce0 <void CopyAssignment<GameCore::DeforestationTypes, FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData> >(FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>&, GameCore::DeforestationTypes const&)@plt>
    0x272f273: mov    rax,QWORD PTR [rbx]
    0x272f276: mov    rax,QWORD PTR [rax-0x18]
    0x272f27a: lea    rdi,[rbx+rax*1]
    0x272f27e: add    rdi,0x168
    0x272f285: lea    rsi,[r14+0x178]
    0x272f28c: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f291: mov    rax,QWORD PTR [rbx]
    0x272f294: mov    rax,QWORD PTR [rax-0x18]
    0x272f298: lea    rdi,[rbx+rax*1]
    0x272f29c: add    rdi,0x180
    0x272f2a3: lea    rsi,[r14+0x190]
    0x272f2aa: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f2af: mov    rax,QWORD PTR [rbx]
    0x272f2b2: mov    rax,QWORD PTR [rax-0x18]
    0x272f2b6: lea    rdi,[rbx+rax*1]
    0x272f2ba: add    rdi,0x198
    0x272f2c1: lea    rsi,[r14+0x1a8]
    0x272f2c8: call   1f129a0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Game::Climate::ClimateData> >(FAutoVariable<bool, GameCore::Game::Climate::ClimateData>&, bool const&)@plt>
    0x272f2cd: mov    rax,QWORD PTR [rbx]
    0x272f2d0: mov    rax,QWORD PTR [rax-0x18]
    0x272f2d4: lea    rdi,[rbx+rax*1]
    0x272f2d8: add    rdi,0x1b0
    0x272f2df: lea    rsi,[r14+0x1c0]
    0x272f2e6: call   1f129a0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Game::Climate::ClimateData> >(FAutoVariable<bool, GameCore::Game::Climate::ClimateData>&, bool const&)@plt>
    0x272f2eb: mov    rax,QWORD PTR [rbx]
    0x272f2ee: mov    rax,QWORD PTR [rax-0x18]
    0x272f2f2: lea    rdi,[rbx+rax*1]
    0x272f2f6: add    rdi,0x1c8
    0x272f2fd: lea    rsi,[r14+0x1d8]
    0x272f304: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f309: mov    rax,QWORD PTR [rbx]
    0x272f30c: mov    rax,QWORD PTR [rax-0x18]
    0x272f310: lea    rdi,[rbx+rax*1]
    0x272f314: add    rdi,0x270
    0x272f31b: lea    rsi,[r14+0x280]
    0x272f322: call   1e409b0 <void CopyAssignment<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData> >(FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>&, eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator> const&)@plt>
    0x272f327: lea    rsi,[r14+0x2a0]
    0x272f32e: mov    rax,QWORD PTR [rbx]
    0x272f331: mov    rax,QWORD PTR [rax-0x18]
    0x272f335: lea    rdi,[rbx+rax*1]
    0x272f339: add    rdi,0x2a0
    0x272f340: call   1ecae80 <eastl::vector<GameCore::StormID, eastl::allocator>::operator=(eastl::vector<GameCore::StormID, eastl::allocator> const&)@plt>
    0x272f345: mov    rax,QWORD PTR [rbx]
    0x272f348: mov    rax,QWORD PTR [rax-0x18]
    0x272f34c: lea    rdi,[rbx+rax*1]
    0x272f350: add    rdi,0x2c0
    0x272f357: lea    rsi,[r14+0x2d0]
    0x272f35e: call   1e0b060 <void CopyAssignment<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData> >(FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>&, eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator> const&)@plt>
    0x272f363: lea    rsi,[r14+0x2f0]
    0x272f36a: mov    rax,QWORD PTR [rbx]
    0x272f36d: mov    rax,QWORD PTR [rax-0x18]
    0x272f371: lea    rdi,[rbx+rax*1]
    0x272f375: add    rdi,0x2f0
    0x272f37c: call   1ebaee0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::operator=(eastl::vector<GameCore::DroughtID, eastl::allocator> const&)@plt>
    0x272f381: mov    rax,QWORD PTR [rbx]
    0x272f384: mov    rax,QWORD PTR [rax-0x18]
    0x272f388: lea    rdi,[rbx+rax*1]
    0x272f38c: add    rdi,0x310
    0x272f393: add    r14,0x320
    0x272f39a: mov    rsi,r14
    0x272f39d: add    rsp,0x8
    0x272f3a1: pop    rbx
    0x272f3a2: pop    r14
    0x272f3a4: jmp    1e23640 <void CopyAssignment<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData> >(FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>&, eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x272f130";
}
// XP2 pending 0x272f3b0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Update(const GameCore::Cache::Game::Climate::ClimateEventUpdateData & kSource) {
    /* XP2 assembly
    0x272f3b0: push   r14
    0x272f3b2: push   rbx
    0x272f3b3: push   rax
    0x272f3b4: mov    r14,rsi
    0x272f3b7: mov    rbx,rdi
    0x272f3ba: mov    rax,QWORD PTR [rbx]
    0x272f3bd: mov    rax,QWORD PTR [rax-0x18]
    0x272f3c1: lea    rdi,[rbx+rax*1]
    0x272f3c5: add    rdi,0x90
    0x272f3cc: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f3d1: lea    rsi,[r14+0x4]
    0x272f3d5: mov    rax,QWORD PTR [rbx]
    0x272f3d8: mov    rax,QWORD PTR [rax-0x18]
    0x272f3dc: lea    rdi,[rbx+rax*1]
    0x272f3e0: add    rdi,0xa8
    0x272f3e7: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f3ec: lea    rsi,[r14+0x8]
    0x272f3f0: mov    rax,QWORD PTR [rbx]
    0x272f3f3: mov    rax,QWORD PTR [rax-0x18]
    0x272f3f7: lea    rdi,[rbx+rax*1]
    0x272f3fb: add    rdi,0xc0
    0x272f402: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f407: lea    rsi,[r14+0xc]
    0x272f40b: mov    rax,QWORD PTR [rbx]
    0x272f40e: mov    rax,QWORD PTR [rax-0x18]
    0x272f412: lea    rdi,[rbx+rax*1]
    0x272f416: add    rdi,0xd8
    0x272f41d: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f422: lea    rsi,[r14+0x10]
    0x272f426: mov    rax,QWORD PTR [rbx]
    0x272f429: mov    rax,QWORD PTR [rax-0x18]
    0x272f42d: lea    rdi,[rbx+rax*1]
    0x272f431: add    rdi,0xf0
    0x272f438: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f43d: lea    rsi,[r14+0x14]
    0x272f441: mov    rax,QWORD PTR [rbx]
    0x272f444: mov    rax,QWORD PTR [rax-0x18]
    0x272f448: lea    rdi,[rbx+rax*1]
    0x272f44c: add    rdi,0x108
    0x272f453: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f458: lea    rsi,[r14+0x18]
    0x272f45c: mov    rax,QWORD PTR [rbx]
    0x272f45f: mov    rax,QWORD PTR [rax-0x18]
    0x272f463: lea    rdi,[rbx+rax*1]
    0x272f467: add    rdi,0x120
    0x272f46e: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f473: lea    rsi,[r14+0x1c]
    0x272f477: mov    rax,QWORD PTR [rbx]
    0x272f47a: mov    rax,QWORD PTR [rax-0x18]
    0x272f47e: lea    rdi,[rbx+rax*1]
    0x272f482: add    rdi,0x138
    0x272f489: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f48e: lea    rsi,[r14+0x20]
    0x272f492: mov    rax,QWORD PTR [rbx]
    0x272f495: mov    rax,QWORD PTR [rax-0x18]
    0x272f499: lea    rdi,[rbx+rax*1]
    0x272f49d: add    rdi,0x150
    0x272f4a4: call   1ed5ce0 <void CopyAssignment<GameCore::DeforestationTypes, FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData> >(FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>&, GameCore::DeforestationTypes const&)@plt>
    0x272f4a9: lea    rsi,[r14+0x24]
    0x272f4ad: mov    rax,QWORD PTR [rbx]
    0x272f4b0: mov    rax,QWORD PTR [rax-0x18]
    0x272f4b4: lea    rdi,[rbx+rax*1]
    0x272f4b8: add    rdi,0x168
    0x272f4bf: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f4c4: lea    rsi,[r14+0x28]
    0x272f4c8: mov    rax,QWORD PTR [rbx]
    0x272f4cb: mov    rax,QWORD PTR [rax-0x18]
    0x272f4cf: lea    rdi,[rbx+rax*1]
    0x272f4d3: add    rdi,0x180
    0x272f4da: call   1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    0x272f4df: lea    rsi,[r14+0x2c]
    0x272f4e3: mov    rax,QWORD PTR [rbx]
    0x272f4e6: mov    rax,QWORD PTR [rax-0x18]
    0x272f4ea: lea    rdi,[rbx+rax*1]
    0x272f4ee: add    rdi,0x198
    0x272f4f5: call   1f129a0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Game::Climate::ClimateData> >(FAutoVariable<bool, GameCore::Game::Climate::ClimateData>&, bool const&)@plt>
    0x272f4fa: lea    rsi,[r14+0x2d]
    0x272f4fe: mov    rax,QWORD PTR [rbx]
    0x272f501: mov    rax,QWORD PTR [rax-0x18]
    0x272f505: lea    rdi,[rbx+rax*1]
    0x272f509: add    rdi,0x1b0
    0x272f510: call   1f129a0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Game::Climate::ClimateData> >(FAutoVariable<bool, GameCore::Game::Climate::ClimateData>&, bool const&)@plt>
    0x272f515: add    r14,0x30
    0x272f519: mov    rax,QWORD PTR [rbx]
    0x272f51c: mov    rax,QWORD PTR [rax-0x18]
    0x272f520: lea    rdi,[rbx+rax*1]
    0x272f524: add    rdi,0x1c8
    0x272f52b: mov    rsi,r14
    0x272f52e: add    rsp,0x8
    0x272f532: pop    rbx
    0x272f533: pop    r14
    0x272f535: jmp    1e7b470 <void CopyAssignment<int, FAutoVariable<int, GameCore::Game::Climate::ClimateData> >(FAutoVariable<int, GameCore::Game::Climate::ClimateData>&, int const&)@plt>
    */
    throw "TODO: reconstruct 0x272f3b0";
}
// XP2 pending 0x272f540
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(const GameCore::Cache::Game::Climate::ResourceConsumedUpdateData & kSource) {
    /* XP2 assembly
    0x272f540: push   rbx
    0x272f541: mov    rbx,rsi
    0x272f544: mov    rax,QWORD PTR [rdi]
    0x272f547: add    rdi,QWORD PTR [rax-0x18]
    0x272f54b: call   1e295e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f550: mov    rdi,rax
    0x272f553: mov    rsi,rbx
    0x272f556: pop    rbx
    0x272f557: jmp    1f8f630 <eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>::push_back(GameCore::Game::Climate::ResourceConsumed const&)@plt>
    */
    throw "TODO: reconstruct 0x272f540";
}
// XP2 pending 0x272f560
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(const GameCore::Cache::Game::Climate::StormUpdateData & kSource) {
    /* XP2 assembly
    0x272f560: push   r14
    0x272f562: push   rbx
    0x272f563: push   rax
    0x272f564: mov    r14,rsi
    0x272f567: mov    rbx,rdi
    0x272f56a: mov    rax,QWORD PTR [rbx]
    0x272f56d: mov    rax,QWORD PTR [rax-0x18]
    0x272f571: lea    rdi,[rbx+rax*1]
    0x272f575: add    rdi,0x270
    0x272f57c: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f581: lea    rsi,[r14+0x8]
    0x272f585: mov    rdi,rax
    0x272f588: call   1f65350 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::push_back(GameCore::Game::Climate::Storm const&)@plt>
    0x272f58d: mov    rax,QWORD PTR [rbx]
    0x272f590: mov    rax,QWORD PTR [rax-0x18]
    0x272f594: lea    rdi,[rbx+rax*1]
    0x272f598: add    rdi,0x270
    0x272f59f: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f5a4: mov    rdi,rax
    0x272f5a7: call   1e1e3e0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::back()@plt>
    0x272f5ac: cmp    BYTE PTR [rax+0x58],0x0
    0x272f5b0: je     272f5dc
    0x272f5b2: mov    rax,QWORD PTR [rbx]
    0x272f5b5: mov    rax,QWORD PTR [rax-0x18]
    0x272f5b9: add    rbx,rax
    0x272f5bc: add    rbx,0x2a0
    0x272f5c3: mov    esi,DWORD PTR [r14]
    0x272f5c6: mov    r14,rsp
    0x272f5c9: mov    rdi,r14
    0x272f5cc: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x272f5d1: mov    rdi,rbx
    0x272f5d4: mov    rsi,r14
    0x272f5d7: call   1e944d0 <eastl::vector<GameCore::StormID, eastl::allocator>::push_back(GameCore::StormID&&)@plt>
    0x272f5dc: add    rsp,0x8
    0x272f5e0: pop    rbx
    0x272f5e1: pop    r14
    0x272f5e3: ret
    */
    throw "TODO: reconstruct 0x272f560";
}
// XP2 pending 0x272f5f0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Cache::Game::Climate::StormUpdateData & kSource) {
    /* XP2 assembly
    0x272f5f0: push   r14
    0x272f5f2: push   rbx
    0x272f5f3: push   rax
    0x272f5f4: mov    r14,rsi
    0x272f5f7: mov    rbx,rdi
    0x272f5fa: mov    rax,QWORD PTR [rbx]
    0x272f5fd: mov    rax,QWORD PTR [rax-0x18]
    0x272f601: lea    rdi,[rbx+rax*1]
    0x272f605: add    rdi,0x270
    0x272f60c: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f611: lea    rsi,[r14+0x8]
    0x272f615: mov    rdi,rax
    0x272f618: call   1e16130 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::push_back(GameCore::Game::Climate::Storm&&)@plt>
    0x272f61d: mov    rax,QWORD PTR [rbx]
    0x272f620: mov    rax,QWORD PTR [rax-0x18]
    0x272f624: lea    rdi,[rbx+rax*1]
    0x272f628: add    rdi,0x270
    0x272f62f: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f634: mov    rdi,rax
    0x272f637: call   1e1e3e0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::back()@plt>
    0x272f63c: cmp    BYTE PTR [rax+0x58],0x0
    0x272f640: je     272f66c
    0x272f642: mov    rax,QWORD PTR [rbx]
    0x272f645: mov    rax,QWORD PTR [rax-0x18]
    0x272f649: add    rbx,rax
    0x272f64c: add    rbx,0x2a0
    0x272f653: mov    esi,DWORD PTR [r14]
    0x272f656: mov    r14,rsp
    0x272f659: mov    rdi,r14
    0x272f65c: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x272f661: mov    rdi,rbx
    0x272f664: mov    rsi,r14
    0x272f667: call   1e944d0 <eastl::vector<GameCore::StormID, eastl::allocator>::push_back(GameCore::StormID&&)@plt>
    0x272f66c: add    rsp,0x8
    0x272f670: pop    rbx
    0x272f671: pop    r14
    0x272f673: ret
    */
    throw "TODO: reconstruct 0x272f5f0";
}
// XP2 pending 0x272f680
void GameCore::Cache::Game::Climate::ClimateDataHandler::Update(const GameCore::Cache::Game::Climate::StormUpdateData & kSource) {
    /* XP2 assembly
    0x272f680: push   rbp
    0x272f681: push   r15
    0x272f683: push   r14
    0x272f685: push   rbx
    0x272f686: push   rax
    0x272f687: mov    r14,rsi
    0x272f68a: mov    rbx,rdi
    0x272f68d: mov    ebp,DWORD PTR [r14]
    0x272f690: mov    rax,QWORD PTR [rbx]
    0x272f693: mov    rax,QWORD PTR [rax-0x18]
    0x272f697: lea    rdi,[rbx+rax*1]
    0x272f69b: add    rdi,0x280
    0x272f6a2: call   1e5f5b0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::size() const@plt>
    0x272f6a7: cmp    ebp,eax
    0x272f6a9: jae    272f71d
    0x272f6ab: lea    r15,[r14+0x8]
    0x272f6af: mov    rax,QWORD PTR [rbx]
    0x272f6b2: mov    rax,QWORD PTR [rax-0x18]
    0x272f6b6: lea    rdi,[rbx+rax*1]
    0x272f6ba: add    rdi,0x270
    0x272f6c1: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f6c6: mov    esi,DWORD PTR [r14]
    0x272f6c9: mov    rdi,rax
    0x272f6cc: call   1e1ceb0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int)@plt>
    0x272f6d1: mov    rdi,rax
    0x272f6d4: mov    rsi,r15
    0x272f6d7: call   1ed7e70 <GameCore::Game::Climate::Storm::operator=(GameCore::Game::Climate::Storm const&)@plt>
    0x272f6dc: mov    rax,QWORD PTR [rbx]
    0x272f6df: mov    rax,QWORD PTR [rax-0x18]
    0x272f6e3: lea    rdi,[rbx+rax*1]
    0x272f6e7: add    rdi,0x270
    0x272f6ee: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f6f3: mov    esi,DWORD PTR [r14]
    0x272f6f6: mov    rdi,rax
    0x272f6f9: call   1e1ceb0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int)@plt>
    0x272f6fe: cmp    BYTE PTR [rax+0x58],0x0
    0x272f702: jne    272f71d
    0x272f704: mov    esi,DWORD PTR [r14]
    0x272f707: mov    r14,rsp
    0x272f70a: mov    rdi,r14
    0x272f70d: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x272f712: mov    rdi,rbx
    0x272f715: mov    rsi,r14
    0x272f718: call   1ea7c70 <GameCore::Cache::Game::Climate::ClimateDataHandler::RemoveActiveStorm(GameCore::StormID)@plt>
    0x272f71d: add    rsp,0x8
    0x272f721: pop    rbx
    0x272f722: pop    r14
    0x272f724: pop    r15
    0x272f726: pop    rbp
    0x272f727: ret
    */
    throw "TODO: reconstruct 0x272f680";
}
// XP2 pending 0x272f7c0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Cache::Game::Climate::StormUpdateData & kSource) {
    /* XP2 assembly
    0x272f7c0: push   rbp
    0x272f7c1: push   r15
    0x272f7c3: push   r14
    0x272f7c5: push   rbx
    0x272f7c6: push   rax
    0x272f7c7: mov    r14,rsi
    0x272f7ca: mov    rbx,rdi
    0x272f7cd: mov    ebp,DWORD PTR [r14]
    0x272f7d0: mov    rax,QWORD PTR [rbx]
    0x272f7d3: mov    rax,QWORD PTR [rax-0x18]
    0x272f7d7: lea    rdi,[rbx+rax*1]
    0x272f7db: add    rdi,0x280
    0x272f7e2: call   1e5f5b0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::size() const@plt>
    0x272f7e7: cmp    ebp,eax
    0x272f7e9: jae    272f85d
    0x272f7eb: lea    r15,[r14+0x8]
    0x272f7ef: mov    rax,QWORD PTR [rbx]
    0x272f7f2: mov    rax,QWORD PTR [rax-0x18]
    0x272f7f6: lea    rdi,[rbx+rax*1]
    0x272f7fa: add    rdi,0x270
    0x272f801: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f806: mov    esi,DWORD PTR [r14]
    0x272f809: mov    rdi,rax
    0x272f80c: call   1e1ceb0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int)@plt>
    0x272f811: mov    rdi,rax
    0x272f814: mov    rsi,r15
    0x272f817: call   1ee2a70 <GameCore::Game::Climate::Storm::operator=(GameCore::Game::Climate::Storm&&)@plt>
    0x272f81c: mov    rax,QWORD PTR [rbx]
    0x272f81f: mov    rax,QWORD PTR [rax-0x18]
    0x272f823: lea    rdi,[rbx+rax*1]
    0x272f827: add    rdi,0x270
    0x272f82e: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f833: mov    esi,DWORD PTR [r14]
    0x272f836: mov    rdi,rax
    0x272f839: call   1e1ceb0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int)@plt>
    0x272f83e: cmp    BYTE PTR [rax+0x58],0x0
    0x272f842: jne    272f85d
    0x272f844: mov    esi,DWORD PTR [r14]
    0x272f847: mov    r14,rsp
    0x272f84a: mov    rdi,r14
    0x272f84d: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x272f852: mov    rdi,rbx
    0x272f855: mov    rsi,r14
    0x272f858: call   1ea7c70 <GameCore::Cache::Game::Climate::ClimateDataHandler::RemoveActiveStorm(GameCore::StormID)@plt>
    0x272f85d: add    rsp,0x8
    0x272f861: pop    rbx
    0x272f862: pop    r14
    0x272f864: pop    r15
    0x272f866: pop    rbp
    0x272f867: ret
    */
    throw "TODO: reconstruct 0x272f7c0";
}
// XP2 pending 0x272f870
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource) {
    /* XP2 assembly
    0x272f870: push   r14
    0x272f872: push   rbx
    0x272f873: push   rax
    0x272f874: mov    r14,rsi
    0x272f877: mov    rbx,rdi
    0x272f87a: mov    rax,QWORD PTR [rbx]
    0x272f87d: mov    rax,QWORD PTR [rax-0x18]
    0x272f881: lea    rdi,[rbx+rax*1]
    0x272f885: add    rdi,0x2c0
    0x272f88c: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f891: lea    rsi,[r14+0x8]
    0x272f895: mov    rdi,rax
    0x272f898: call   1ee8d30 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::push_back(GameCore::Game::Climate::Drought const&)@plt>
    0x272f89d: mov    rax,QWORD PTR [rbx]
    0x272f8a0: mov    rax,QWORD PTR [rax-0x18]
    0x272f8a4: lea    rdi,[rbx+rax*1]
    0x272f8a8: add    rdi,0x2c0
    0x272f8af: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f8b4: mov    rdi,rax
    0x272f8b7: call   1f54750 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::back()@plt>
    0x272f8bc: cmp    BYTE PTR [rax+0x38],0x0
    0x272f8c0: je     272f8ec
    0x272f8c2: mov    rax,QWORD PTR [rbx]
    0x272f8c5: mov    rax,QWORD PTR [rax-0x18]
    0x272f8c9: add    rbx,rax
    0x272f8cc: add    rbx,0x2f0
    0x272f8d3: mov    esi,DWORD PTR [r14]
    0x272f8d6: mov    r14,rsp
    0x272f8d9: mov    rdi,r14
    0x272f8dc: call   1ee17d0 <GameCore::DroughtID::DroughtID(unsigned int)@plt>
    0x272f8e1: mov    rdi,rbx
    0x272f8e4: mov    rsi,r14
    0x272f8e7: call   1f2f4c0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::push_back(GameCore::DroughtID&&)@plt>
    0x272f8ec: add    rsp,0x8
    0x272f8f0: pop    rbx
    0x272f8f1: pop    r14
    0x272f8f3: ret
    */
    throw "TODO: reconstruct 0x272f870";
}
// XP2 pending 0x272f900
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource) {
    /* XP2 assembly
    0x272f900: push   r14
    0x272f902: push   rbx
    0x272f903: push   rax
    0x272f904: mov    r14,rsi
    0x272f907: mov    rbx,rdi
    0x272f90a: mov    rax,QWORD PTR [rbx]
    0x272f90d: mov    rax,QWORD PTR [rax-0x18]
    0x272f911: lea    rdi,[rbx+rax*1]
    0x272f915: add    rdi,0x2c0
    0x272f91c: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f921: lea    rsi,[r14+0x8]
    0x272f925: mov    rdi,rax
    0x272f928: call   1eaefc0 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::push_back(GameCore::Game::Climate::Drought&&)@plt>
    0x272f92d: mov    rax,QWORD PTR [rbx]
    0x272f930: mov    rax,QWORD PTR [rax-0x18]
    0x272f934: lea    rdi,[rbx+rax*1]
    0x272f938: add    rdi,0x2c0
    0x272f93f: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f944: mov    rdi,rax
    0x272f947: call   1f54750 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::back()@plt>
    0x272f94c: cmp    BYTE PTR [rax+0x38],0x0
    0x272f950: je     272f97c
    0x272f952: mov    rax,QWORD PTR [rbx]
    0x272f955: mov    rax,QWORD PTR [rax-0x18]
    0x272f959: add    rbx,rax
    0x272f95c: add    rbx,0x2f0
    0x272f963: mov    esi,DWORD PTR [r14]
    0x272f966: mov    r14,rsp
    0x272f969: mov    rdi,r14
    0x272f96c: call   1ee17d0 <GameCore::DroughtID::DroughtID(unsigned int)@plt>
    0x272f971: mov    rdi,rbx
    0x272f974: mov    rsi,r14
    0x272f977: call   1f2f4c0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::push_back(GameCore::DroughtID&&)@plt>
    0x272f97c: add    rsp,0x8
    0x272f980: pop    rbx
    0x272f981: pop    r14
    0x272f983: ret
    */
    throw "TODO: reconstruct 0x272f900";
}
// XP2 pending 0x272f990
void GameCore::Cache::Game::Climate::ClimateDataHandler::Update(const GameCore::Cache::Game::Climate::DroughtUpdateData & kSource) {
    /* XP2 assembly
    0x272f990: push   rbp
    0x272f991: push   r15
    0x272f993: push   r14
    0x272f995: push   rbx
    0x272f996: push   rax
    0x272f997: mov    r14,rsi
    0x272f99a: mov    rbx,rdi
    0x272f99d: mov    ebp,DWORD PTR [r14]
    0x272f9a0: mov    rax,QWORD PTR [rbx]
    0x272f9a3: mov    rax,QWORD PTR [rax-0x18]
    0x272f9a7: lea    rdi,[rbx+rax*1]
    0x272f9ab: add    rdi,0x2d0
    0x272f9b2: call   1eefe40 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::size() const@plt>
    0x272f9b7: cmp    ebp,eax
    0x272f9b9: jae    272fa2d
    0x272f9bb: lea    r15,[r14+0x8]
    0x272f9bf: mov    rax,QWORD PTR [rbx]
    0x272f9c2: mov    rax,QWORD PTR [rax-0x18]
    0x272f9c6: lea    rdi,[rbx+rax*1]
    0x272f9ca: add    rdi,0x2c0
    0x272f9d1: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272f9d6: mov    esi,DWORD PTR [r14]
    0x272f9d9: mov    rdi,rax
    0x272f9dc: call   1f22120 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int)@plt>
    0x272f9e1: mov    rdi,rax
    0x272f9e4: mov    rsi,r15
    0x272f9e7: call   1f74960 <GameCore::Game::Climate::Drought::operator=(GameCore::Game::Climate::Drought const&)@plt>
    0x272f9ec: mov    rax,QWORD PTR [rbx]
    0x272f9ef: mov    rax,QWORD PTR [rax-0x18]
    0x272f9f3: lea    rdi,[rbx+rax*1]
    0x272f9f7: add    rdi,0x2c0
    0x272f9fe: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272fa03: mov    esi,DWORD PTR [r14]
    0x272fa06: mov    rdi,rax
    0x272fa09: call   1f22120 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int)@plt>
    0x272fa0e: cmp    BYTE PTR [rax+0x38],0x0
    0x272fa12: jne    272fa2d
    0x272fa14: mov    esi,DWORD PTR [r14]
    0x272fa17: mov    r14,rsp
    0x272fa1a: mov    rdi,r14
    0x272fa1d: call   1ee17d0 <GameCore::DroughtID::DroughtID(unsigned int)@plt>
    0x272fa22: mov    rdi,rbx
    0x272fa25: mov    rsi,r14
    0x272fa28: call   1ea8bf0 <GameCore::Cache::Game::Climate::ClimateDataHandler::RemoveActiveDrought(GameCore::DroughtID)@plt>
    0x272fa2d: add    rsp,0x8
    0x272fa31: pop    rbx
    0x272fa32: pop    r14
    0x272fa34: pop    r15
    0x272fa36: pop    rbp
    0x272fa37: ret
    */
    throw "TODO: reconstruct 0x272f990";
}
// XP2 pending 0x272fad0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Cache::Game::Climate::DroughtUpdateData & kSource) {
    /* XP2 assembly
    0x272fad0: push   rbp
    0x272fad1: push   r15
    0x272fad3: push   r14
    0x272fad5: push   rbx
    0x272fad6: push   rax
    0x272fad7: mov    r14,rsi
    0x272fada: mov    rbx,rdi
    0x272fadd: mov    ebp,DWORD PTR [r14]
    0x272fae0: mov    rax,QWORD PTR [rbx]
    0x272fae3: mov    rax,QWORD PTR [rax-0x18]
    0x272fae7: lea    rdi,[rbx+rax*1]
    0x272faeb: add    rdi,0x2d0
    0x272faf2: call   1eefe40 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::size() const@plt>
    0x272faf7: cmp    ebp,eax
    0x272faf9: jae    272fb6d
    0x272fafb: lea    r15,[r14+0x8]
    0x272faff: mov    rax,QWORD PTR [rbx]
    0x272fb02: mov    rax,QWORD PTR [rax-0x18]
    0x272fb06: lea    rdi,[rbx+rax*1]
    0x272fb0a: add    rdi,0x2c0
    0x272fb11: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272fb16: mov    esi,DWORD PTR [r14]
    0x272fb19: mov    rdi,rax
    0x272fb1c: call   1f22120 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int)@plt>
    0x272fb21: mov    rdi,rax
    0x272fb24: mov    rsi,r15
    0x272fb27: call   1e709c0 <GameCore::Game::Climate::Drought::operator=(GameCore::Game::Climate::Drought&&)@plt>
    0x272fb2c: mov    rax,QWORD PTR [rbx]
    0x272fb2f: mov    rax,QWORD PTR [rax-0x18]
    0x272fb33: lea    rdi,[rbx+rax*1]
    0x272fb37: add    rdi,0x2c0
    0x272fb3e: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272fb43: mov    esi,DWORD PTR [r14]
    0x272fb46: mov    rdi,rax
    0x272fb49: call   1f22120 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int)@plt>
    0x272fb4e: cmp    BYTE PTR [rax+0x38],0x0
    0x272fb52: jne    272fb6d
    0x272fb54: mov    esi,DWORD PTR [r14]
    0x272fb57: mov    r14,rsp
    0x272fb5a: mov    rdi,r14
    0x272fb5d: call   1ee17d0 <GameCore::DroughtID::DroughtID(unsigned int)@plt>
    0x272fb62: mov    rdi,rbx
    0x272fb65: mov    rsi,r14
    0x272fb68: call   1ea8bf0 <GameCore::Cache::Game::Climate::ClimateDataHandler::RemoveActiveDrought(GameCore::DroughtID)@plt>
    0x272fb6d: add    rsp,0x8
    0x272fb71: pop    rbx
    0x272fb72: pop    r14
    0x272fb74: pop    r15
    0x272fb76: pop    rbp
    0x272fb77: ret
    */
    throw "TODO: reconstruct 0x272fad0";
}
// XP2 pending 0x272fb80
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(const GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData & kSource) {
    /* XP2 assembly
    0x272fb80: push   r15
    0x272fb82: push   r14
    0x272fb84: push   r12
    0x272fb86: push   rbx
    0x272fb87: push   rax
    0x272fb88: mov    r14,rsi
    0x272fb8b: mov    r15,rdi
    0x272fb8e: mov    rax,QWORD PTR [r15]
    0x272fb91: mov    rax,QWORD PTR [rax-0x18]
    0x272fb95: lea    rdi,[r15+rax*1]
    0x272fb99: add    rdi,0x60
    0x272fb9d: call   1e19d10 <FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272fba2: mov    r12,rax
    0x272fba5: mov    rdi,r12
    0x272fba8: call   1e72170 <eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>::begin()@plt>
    0x272fbad: mov    rbx,rax
    0x272fbb0: mov    rdi,r12
    0x272fbb3: call   1f25800 <eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>::end()@plt>
    0x272fbb8: cmp    rbx,rax
    0x272fbbb: je     272fbcd
    0x272fbbd: mov    ecx,DWORD PTR [r14]
    0x272fbc0: cmp    DWORD PTR [rbx],ecx
    0x272fbc2: je     272fbf7
    0x272fbc4: add    rbx,0x8
    0x272fbc8: cmp    rax,rbx
    0x272fbcb: jne    272fbc0
    0x272fbcd: mov    rax,QWORD PTR [r15]
    0x272fbd0: mov    rax,QWORD PTR [rax-0x18]
    0x272fbd4: lea    rdi,[r15+rax*1]
    0x272fbd8: add    rdi,0x60
    0x272fbdc: call   1e19d10 <FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272fbe1: mov    rdi,rax
    0x272fbe4: mov    rsi,r14
    0x272fbe7: add    rsp,0x8
    0x272fbeb: pop    rbx
    0x272fbec: pop    r12
    0x272fbee: pop    r14
    0x272fbf0: pop    r15
    0x272fbf2: jmp    1f65da0 <eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>::push_back(GameCore::Game::Climate::CarbonSequestered const&)@plt>
    0x272fbf7: mov    rax,QWORD PTR [r14]
    0x272fbfa: mov    QWORD PTR [rbx],rax
    0x272fbfd: add    rsp,0x8
    0x272fc01: pop    rbx
    0x272fc02: pop    r12
    0x272fc04: pop    r14
    0x272fc06: pop    r15
    0x272fc08: ret
    */
    throw "TODO: reconstruct 0x272fb80";
}
// XP2 pending 0x272fc10
void GameCore::Cache::Game::Climate::ClimateDataHandler::Add(const GameCore::Cache::Game::Climate::OneOffUpdateData & kSource) {
    /* XP2 assembly
    0x272fc10: push   rbx
    0x272fc11: mov    rbx,rsi
    0x272fc14: mov    rax,QWORD PTR [rdi]
    0x272fc17: mov    rax,QWORD PTR [rax-0x18]
    0x272fc1b: add    rdi,rax
    0x272fc1e: add    rdi,0x310
    0x272fc25: call   1e2b0d0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x272fc2a: mov    rdi,rax
    0x272fc2d: mov    rsi,rbx
    0x272fc30: pop    rbx
    0x272fc31: jmp    1eb22b0 <eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>::push_back(GameCore::Game::Climate::OneOff const&)@plt>
    */
    throw "TODO: reconstruct 0x272fc10";
}
// XP2 pending 0x272fc40
void GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::ClimateEventUpdateData * pkBuffer) const {
    /* XP2 assembly
    0x272fc40: push   rbx
    0x272fc41: mov    rbx,rsi
    0x272fc44: test   rbx,rbx
    0x272fc47: je     272fcdf
    0x272fc4d: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x272fc52: mov    rdi,rax
    0x272fc55: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x272fc5a: mov    rdi,rax
    0x272fc5d: call   1ed7270 <GameCore::Game::Climate::ClimateDataModel::GetValues() const@plt>
    0x272fc62: mov    ecx,DWORD PTR [rax+0xa0]
    0x272fc68: mov    DWORD PTR [rbx],ecx
    0x272fc6a: mov    ecx,DWORD PTR [rax+0xb8]
    0x272fc70: mov    DWORD PTR [rbx+0x4],ecx
    0x272fc73: mov    ecx,DWORD PTR [rax+0xd0]
    0x272fc79: mov    DWORD PTR [rbx+0x8],ecx
    0x272fc7c: mov    ecx,DWORD PTR [rax+0xe8]
    0x272fc82: mov    DWORD PTR [rbx+0xc],ecx
    0x272fc85: mov    ecx,DWORD PTR [rax+0x100]
    0x272fc8b: mov    DWORD PTR [rbx+0x10],ecx
    0x272fc8e: mov    ecx,DWORD PTR [rax+0x118]
    0x272fc94: mov    DWORD PTR [rbx+0x14],ecx
    0x272fc97: mov    ecx,DWORD PTR [rax+0x130]
    0x272fc9d: mov    DWORD PTR [rbx+0x18],ecx
    0x272fca0: mov    ecx,DWORD PTR [rax+0x148]
    0x272fca6: mov    DWORD PTR [rbx+0x1c],ecx
    0x272fca9: mov    ecx,DWORD PTR [rax+0x160]
    0x272fcaf: mov    DWORD PTR [rbx+0x20],ecx
    0x272fcb2: mov    ecx,DWORD PTR [rax+0x178]
    0x272fcb8: mov    DWORD PTR [rbx+0x24],ecx
    0x272fcbb: mov    ecx,DWORD PTR [rax+0x190]
    0x272fcc1: mov    DWORD PTR [rbx+0x28],ecx
    0x272fcc4: mov    cl,BYTE PTR [rax+0x1a8]
    0x272fcca: mov    BYTE PTR [rbx+0x2c],cl
    0x272fccd: mov    cl,BYTE PTR [rax+0x1c0]
    0x272fcd3: mov    BYTE PTR [rbx+0x2d],cl
    0x272fcd6: mov    eax,DWORD PTR [rax+0x1d8]
    0x272fcdc: mov    DWORD PTR [rbx+0x30],eax
    0x272fcdf: pop    rbx
    0x272fce0: ret
    */
    throw "TODO: reconstruct 0x272fc40";
}
// XP2 pending 0x272fcf0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::ResourceConsumedUpdateData * pkBuffer) const {
    /* XP2 assembly
    0x272fcf0: push   r14
    0x272fcf2: push   rbx
    0x272fcf3: push   rax
    0x272fcf4: mov    r14,rsi
    0x272fcf7: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x272fcfc: mov    rdi,rax
    0x272fcff: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x272fd04: mov    rdi,rax
    0x272fd07: call   1ed7270 <GameCore::Game::Climate::ClimateDataModel::GetValues() const@plt>
    0x272fd0c: mov    rbx,rax
    0x272fd0f: test   r14,r14
    0x272fd12: je     272fd37
    0x272fd14: add    rbx,0x10
    0x272fd18: mov    rdi,rbx
    0x272fd1b: call   1e10910 <eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>::empty() const@plt>
    0x272fd20: test   al,al
    0x272fd22: jne    272fd37
    0x272fd24: mov    rdi,rbx
    0x272fd27: call   1ebdab0 <eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>::back() const@plt>
    0x272fd2c: mov    rdi,r14
    0x272fd2f: mov    rsi,rax
    0x272fd32: call   1efa850 <GameCore::Game::Climate::ResourceConsumed::operator=(GameCore::Game::Climate::ResourceConsumed const&)@plt>
    0x272fd37: add    rsp,0x8
    0x272fd3b: pop    rbx
    0x272fd3c: pop    r14
    0x272fd3e: ret
    */
    throw "TODO: reconstruct 0x272fcf0";
}
// XP2 pending 0x272fd40
void GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::StormUpdateData * pkBuffer) const {
    /* XP2 assembly
    0x272fd40: push   rbp
    0x272fd41: push   r14
    0x272fd43: push   rbx
    0x272fd44: mov    r14,rsi
    0x272fd47: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x272fd4c: mov    rdi,rax
    0x272fd4f: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x272fd54: mov    rdi,rax
    0x272fd57: call   1ed7270 <GameCore::Game::Climate::ClimateDataModel::GetValues() const@plt>
    0x272fd5c: mov    rbx,rax
    0x272fd5f: test   r14,r14
    0x272fd62: je     272fdbe
    0x272fd64: add    rbx,0x280
    0x272fd6b: mov    rdi,rbx
    0x272fd6e: call   1e083f0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::empty() const@plt>
    0x272fd73: test   al,al
    0x272fd75: jne    272fdbe
    0x272fd77: mov    ebp,DWORD PTR [r14]
    0x272fd7a: mov    rdi,rbx
    0x272fd7d: call   1e5f5b0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::size() const@plt>
    0x272fd82: cmp    ebp,0xffffffff
    0x272fd85: je     272fd98
    0x272fd87: cmp    ebp,eax
    0x272fd89: jae    272fdb7
    0x272fd8b: mov    esi,DWORD PTR [r14]
    0x272fd8e: mov    rdi,rbx
    0x272fd91: call   1ef2ea0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int) const@plt>
    0x272fd96: jmp    272fda6
    0x272fd98: add    eax,0xffffffff
    0x272fd9b: mov    DWORD PTR [r14],eax
    0x272fd9e: mov    rdi,rbx
    0x272fda1: call   1e51cc0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::back() const@plt>
    0x272fda6: add    r14,0x8
    0x272fdaa: mov    rdi,r14
    0x272fdad: mov    rsi,rax
    0x272fdb0: call   1ed7e70 <GameCore::Game::Climate::Storm::operator=(GameCore::Game::Climate::Storm const&)@plt>
    0x272fdb5: jmp    272fdbe
    0x272fdb7: mov    DWORD PTR [r14],0xffffffff
    0x272fdbe: pop    rbx
    0x272fdbf: pop    r14
    0x272fdc1: pop    rbp
    0x272fdc2: ret
    */
    throw "TODO: reconstruct 0x272fd40";
}
// XP2 pending 0x272fdd0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::DroughtUpdateData * pkBuffer) const {
    /* XP2 assembly
    0x272fdd0: push   rbp
    0x272fdd1: push   r14
    0x272fdd3: push   rbx
    0x272fdd4: mov    r14,rsi
    0x272fdd7: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x272fddc: mov    rdi,rax
    0x272fddf: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x272fde4: mov    rdi,rax
    0x272fde7: call   1ed7270 <GameCore::Game::Climate::ClimateDataModel::GetValues() const@plt>
    0x272fdec: mov    rbx,rax
    0x272fdef: test   r14,r14
    0x272fdf2: je     272fe4e
    0x272fdf4: add    rbx,0x2d0
    0x272fdfb: mov    rdi,rbx
    0x272fdfe: call   1f7fa20 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::empty() const@plt>
    0x272fe03: test   al,al
    0x272fe05: jne    272fe4e
    0x272fe07: mov    ebp,DWORD PTR [r14]
    0x272fe0a: mov    rdi,rbx
    0x272fe0d: call   1eefe40 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::size() const@plt>
    0x272fe12: cmp    ebp,0xffffffff
    0x272fe15: je     272fe28
    0x272fe17: cmp    ebp,eax
    0x272fe19: jae    272fe47
    0x272fe1b: mov    esi,DWORD PTR [r14]
    0x272fe1e: mov    rdi,rbx
    0x272fe21: call   1f005c0 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int) const@plt>
    0x272fe26: jmp    272fe36
    0x272fe28: add    eax,0xffffffff
    0x272fe2b: mov    DWORD PTR [r14],eax
    0x272fe2e: mov    rdi,rbx
    0x272fe31: call   1f22710 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::back() const@plt>
    0x272fe36: add    r14,0x8
    0x272fe3a: mov    rdi,r14
    0x272fe3d: mov    rsi,rax
    0x272fe40: call   1f74960 <GameCore::Game::Climate::Drought::operator=(GameCore::Game::Climate::Drought const&)@plt>
    0x272fe45: jmp    272fe4e
    0x272fe47: mov    DWORD PTR [r14],0xffffffff
    0x272fe4e: pop    rbx
    0x272fe4f: pop    r14
    0x272fe51: pop    rbp
    0x272fe52: ret
    */
    throw "TODO: reconstruct 0x272fdd0";
}
// XP2 pending 0x272fe60
void GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData * pkBuffer) const {
    /* XP2 assembly
    0x272fe60: push   r14
    0x272fe62: push   rbx
    0x272fe63: push   rax
    0x272fe64: mov    r14,rsi
    0x272fe67: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x272fe6c: mov    rdi,rax
    0x272fe6f: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x272fe74: mov    rdi,rax
    0x272fe77: call   1ed7270 <GameCore::Game::Climate::ClimateDataModel::GetValues() const@plt>
    0x272fe7c: mov    rbx,rax
    0x272fe7f: test   r14,r14
    0x272fe82: je     272fea2
    0x272fe84: add    rbx,0x70
    0x272fe88: mov    rdi,rbx
    0x272fe8b: call   1f4d400 <eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>::empty() const@plt>
    0x272fe90: test   al,al
    0x272fe92: jne    272fea2
    0x272fe94: mov    rdi,rbx
    0x272fe97: call   1e68d90 <eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>::back() const@plt>
    0x272fe9c: mov    rax,QWORD PTR [rax]
    0x272fe9f: mov    QWORD PTR [r14],rax
    0x272fea2: add    rsp,0x8
    0x272fea6: pop    rbx
    0x272fea7: pop    r14
    0x272fea9: ret
    */
    throw "TODO: reconstruct 0x272fe60";
}
// XP2 pending 0x272feb0
void GameCore::Cache::Game::Climate::ClimateDataHandler::Fill(GameCore::Cache::Game::Climate::OneOffUpdateData * pkBuffer) const {
    /* XP2 assembly
    0x272feb0: push   r14
    0x272feb2: push   rbx
    0x272feb3: push   rax
    0x272feb4: mov    r14,rsi
    0x272feb7: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x272febc: mov    rdi,rax
    0x272febf: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x272fec4: mov    rdi,rax
    0x272fec7: call   1ed7270 <GameCore::Game::Climate::ClimateDataModel::GetValues() const@plt>
    0x272fecc: mov    rbx,rax
    0x272fecf: test   r14,r14
    0x272fed2: je     272fefa
    0x272fed4: add    rbx,0x320
    0x272fedb: mov    rdi,rbx
    0x272fede: call   1f89150 <eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>::empty() const@plt>
    0x272fee3: test   al,al
    0x272fee5: jne    272fefa
    0x272fee7: mov    rdi,rbx
    0x272feea: call   1e43ce0 <eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>::back() const@plt>
    0x272feef: mov    rdi,r14
    0x272fef2: mov    rsi,rax
    0x272fef5: call   1ee9320 <GameCore::Game::Climate::OneOff::operator=(GameCore::Game::Climate::OneOff const&)@plt>
    0x272fefa: add    rsp,0x8
    0x272fefe: pop    rbx
    0x272feff: pop    r14
    0x272ff01: ret
    */
    throw "TODO: reconstruct 0x272feb0";
}
// XP2 pending 0x272f730
void GameCore::Cache::Game::Climate::ClimateDataHandler::RemoveActiveStorm(GameCore::StormID kID) {
    /* XP2 assembly
    0x272f730: push   r15
    0x272f732: push   r14
    0x272f734: push   rbx
    0x272f735: mov    r14,rsi
    0x272f738: mov    r15,rdi
    0x272f73b: mov    rax,QWORD PTR [r15]
    0x272f73e: mov    rax,QWORD PTR [rax-0x18]
    0x272f742: lea    rdi,[r15+rax*1]
    0x272f746: add    rdi,0x2a0
    0x272f74d: call   1e5c160 <eastl::vector<GameCore::StormID, eastl::allocator>::begin()@plt>
    0x272f752: mov    rbx,rax
    0x272f755: jmp    272f764
    0x272f757: nop    WORD PTR [rax+rax*1+0x0]
    0x272f760: add    rbx,0x8
    0x272f764: mov    rax,QWORD PTR [r15]
    0x272f767: mov    rax,QWORD PTR [rax-0x18]
    0x272f76b: lea    rdi,[r15+rax*1]
    0x272f76f: add    rdi,0x2a0
    0x272f776: call   1f4ac10 <eastl::vector<GameCore::StormID, eastl::allocator>::end()@plt>
    0x272f77b: cmp    rbx,rax
    0x272f77e: je     272f7ae
    0x272f780: mov    rdi,rbx
    0x272f783: mov    rsi,r14
    0x272f786: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x272f78b: test   al,al
    0x272f78d: je     272f760
    0x272f78f: mov    rax,QWORD PTR [r15]
    0x272f792: mov    rax,QWORD PTR [rax-0x18]
    0x272f796: lea    rdi,[r15+rax*1]
    0x272f79a: add    rdi,0x2a0
    0x272f7a1: mov    rsi,rbx
    0x272f7a4: pop    rbx
    0x272f7a5: pop    r14
    0x272f7a7: pop    r15
    0x272f7a9: jmp    1e8a210 <eastl::vector<GameCore::StormID, eastl::allocator>::erase(GameCore::StormID*)@plt>
    0x272f7ae: pop    rbx
    0x272f7af: pop    r14
    0x272f7b1: pop    r15
    0x272f7b3: ret
    */
    throw "TODO: reconstruct 0x272f730";
}
// XP2 pending 0x272fa40
void GameCore::Cache::Game::Climate::ClimateDataHandler::RemoveActiveDrought(GameCore::DroughtID kID) {
    /* XP2 assembly
    0x272fa40: push   r15
    0x272fa42: push   r14
    0x272fa44: push   rbx
    0x272fa45: mov    r14,rsi
    0x272fa48: mov    r15,rdi
    0x272fa4b: mov    rax,QWORD PTR [r15]
    0x272fa4e: mov    rax,QWORD PTR [rax-0x18]
    0x272fa52: lea    rdi,[r15+rax*1]
    0x272fa56: add    rdi,0x2f0
    0x272fa5d: call   1f77ff0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::begin()@plt>
    0x272fa62: mov    rbx,rax
    0x272fa65: jmp    272fa74
    0x272fa67: nop    WORD PTR [rax+rax*1+0x0]
    0x272fa70: add    rbx,0x8
    0x272fa74: mov    rax,QWORD PTR [r15]
    0x272fa77: mov    rax,QWORD PTR [rax-0x18]
    0x272fa7b: lea    rdi,[r15+rax*1]
    0x272fa7f: add    rdi,0x2f0
    0x272fa86: call   1e580f0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::end()@plt>
    0x272fa8b: cmp    rbx,rax
    0x272fa8e: je     272fabe
    0x272fa90: mov    rdi,rbx
    0x272fa93: mov    rsi,r14
    0x272fa96: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x272fa9b: test   al,al
    0x272fa9d: je     272fa70
    0x272fa9f: mov    rax,QWORD PTR [r15]
    0x272faa2: mov    rax,QWORD PTR [rax-0x18]
    0x272faa6: lea    rdi,[r15+rax*1]
    0x272faaa: add    rdi,0x2f0
    0x272fab1: mov    rsi,rbx
    0x272fab4: pop    rbx
    0x272fab5: pop    r14
    0x272fab7: pop    r15
    0x272fab9: jmp    1f50410 <eastl::vector<GameCore::DroughtID, eastl::allocator>::erase(GameCore::DroughtID*)@plt>
    0x272fabe: pop    rbx
    0x272fabf: pop    r14
    0x272fac1: pop    r15
    0x272fac3: ret
    */
    throw "TODO: reconstruct 0x272fa40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::DroughtUpdateData
// XP2 pending 0x273ecb0
GameCore::Cache::Game::Climate::DroughtUpdateData::~DroughtUpdateData() {
    /* XP2 assembly
    0x273ecb0: add    rdi,0x8
    0x273ecb4: jmp    1e74e00 <GameCore::Game::Climate::Drought::~Drought()@plt>
    */
    throw "TODO: reconstruct 0x273ecb0";
}
// XP2 pending 0x27431b0
GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData &&) {
    /* XP2 assembly
    0x27431b0: mov    eax,DWORD PTR [rsi]
    0x27431b2: mov    DWORD PTR [rdi],eax
    0x27431b4: add    rdi,0x8
    0x27431b8: add    rsi,0x8
    0x27431bc: jmp    1f4bdb0 <GameCore::Game::Climate::Drought::Drought(GameCore::Game::Climate::Drought&&)@plt>
    */
    throw "TODO: reconstruct 0x27431b0";
}
// XP2 pending 0x27435c0
GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData(const GameCore::Cache::Game::Climate::DroughtUpdateData &) {
    /* XP2 assembly
    0x27435c0: mov    eax,DWORD PTR [rsi]
    0x27435c2: mov    DWORD PTR [rdi],eax
    0x27435c4: add    rdi,0x8
    0x27435c8: add    rsi,0x8
    0x27435cc: jmp    1f39280 <GameCore::Game::Climate::Drought::Drought(GameCore::Game::Climate::Drought const&)@plt>
    */
    throw "TODO: reconstruct 0x27435c0";
}
// XP2 pending 0x273eca0
GameCore::Cache::Game::Climate::DroughtUpdateData::DroughtUpdateData() {
    /* XP2 assembly
    0x273eca0: mov    DWORD PTR [rdi],0xffffffff
    0x273eca6: add    rdi,0x8
    0x273ecaa: jmp    1f2eba0 <GameCore::Game::Climate::Drought::Drought()@plt>
    */
    throw "TODO: reconstruct 0x273eca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::Manager
// XP2 pending 0x272ff10
const GameCore::Cache::Game::Climate::Manager & GameCore::Cache::Game::Climate::Manager::Get() {
    /* XP2 assembly
    0x272ff10: push   rax
    0x272ff11: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x272ff16: lea    rdi,[rax+0x8]
    0x272ff1a: mov    rax,QWORD PTR [rip+0x13e3ce7]        # 3b13c08 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentIndex-0xec0e8>
    0x272ff21: mov    esi,DWORD PTR [rax]
    0x272ff23: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x272ff28: pop    rcx
    0x272ff29: ret
    */
    throw "TODO: reconstruct 0x272ff10";
}
// XP2 pending 0x272ff30
GameCore::Cache::Game::Climate::Manager & GameCore::Cache::Game::Climate::Manager::Edit() {
    /* XP2 assembly
    0x272ff30: push   rax
    0x272ff31: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x272ff36: lea    rdi,[rax+0x8]
    0x272ff3a: mov    rax,QWORD PTR [rip+0x13e3cc7]        # 3b13c08 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentIndex-0xec0e8>
    0x272ff41: mov    esi,DWORD PTR [rax]
    0x272ff43: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x272ff48: pop    rcx
    0x272ff49: ret
    */
    throw "TODO: reconstruct 0x272ff30";
}
// XP2 pending 0x272ff50
void GameCore::Cache::Game::Climate::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x272ff50: push   r15
    0x272ff52: push   r14
    0x272ff54: push   r12
    0x272ff56: push   rbx
    0x272ff57: sub    rsp,0x38
    0x272ff5b: mov    rbx,rsi
    0x272ff5e: mov    r14,rdi
    0x272ff61: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x272ff66: mov    r15,rax
    0x272ff69: mov    r12,rsp
    0x272ff6c: mov    rdi,r12
    0x272ff6f: mov    rsi,rbx
    0x272ff72: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x272ff77: mov    rdi,r15
    0x272ff7a: mov    rsi,r14
    0x272ff7d: mov    rdx,r12
    0x272ff80: call   1e067b0 <GameCore::Cache::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x272ff85: mov    rcx,QWORD PTR [rip+0x13e3c7c]        # 3b13c08 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentIndex-0xec0e8>
    0x272ff8c: mov    DWORD PTR [rcx],eax
    0x272ff8e: mov    rdi,rsp
    0x272ff91: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x272ff96: mov    rdi,r14
    0x272ff99: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x272ff9e: mov    rcx,QWORD PTR [rip+0x13d6ebb]        # 3b06e60 <GameCore::Cache::Game::Climate::Manager::ms_uiComponentID-0xfb080>
    0x272ffa5: mov    DWORD PTR [rcx],eax
    0x272ffa7: add    rsp,0x38
    0x272ffab: pop    rbx
    0x272ffac: pop    r12
    0x272ffae: pop    r14
    0x272ffb0: pop    r15
    0x272ffb2: ret
    0x272ffb3: mov    rbx,rax
    0x272ffb6: mov    rdi,rsp
    0x272ffb9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x272ffbe: mov    rdi,rbx
    0x272ffc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272ff50";
}
// XP2 pending 0x272ffd0
GameCore::Cache::Game::Climate::Manager * GameCore::Cache::Game::Climate::Manager::CreateComponent() {
    /* XP2 assembly
    0x272ffd0: push   rbp
    0x272ffd1: push   r14
    0x272ffd3: push   rbx
    0x272ffd4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x272ffd9: mov    ebp,eax
    0x272ffdb: lea    rdx,[rip+0x7d8246]        # 2f08228 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x78>
    0x272ffe2: mov    edi,0x3c0
    0x272ffe7: mov    ecx,0x12e
    0x272ffec: mov    r8d,0x33
    0x272fff2: xor    r9d,r9d
    0x272fff5: mov    esi,ebp
    0x272fff7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x272fffc: mov    rbx,rax
    0x272ffff: mov    rdi,rbx
    0x2730002: call   1f88550 <GameCore::Cache::Game::Climate::Manager::Manager()@plt>
    0x2730007: mov    rax,rbx
    0x273000a: pop    rbx
    0x273000b: pop    r14
    0x273000d: pop    rbp
    0x273000e: ret
    0x273000f: mov    r14,rax
    0x2730012: lea    rdx,[rip+0x7d820f]        # 2f08228 <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x78>
    0x2730019: mov    ecx,0x12e
    0x273001e: mov    r8d,0x33
    0x2730024: xor    r9d,r9d
    0x2730027: mov    rdi,rbx
    0x273002a: mov    esi,ebp
    0x273002c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2730031: mov    rdi,r14
    0x2730034: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x272ffd0";
}
// XP2 pending 0x2730040
GameCore::Cache::Game::Climate::Manager::Manager() {
    /* XP2 assembly
    0x2730040: push   r14
    0x2730042: push   rbx
    0x2730043: push   rax
    0x2730044: mov    rbx,rdi
    0x2730047: call   1e56f70 <GameCore::Cache::Game::Component::IInstance::IInstance()@plt>
    0x273004c: mov    rax,QWORD PTR [rip+0x13d9fed]        # 3b0a040 <vtable for GameCore::Cache::Game::Climate::Manager+0x552e0>
    0x2730053: add    rax,0x10
    0x2730057: mov    QWORD PTR [rbx],rax
    0x273005a: lea    rdi,[rbx+0x18]
    0x273005e: call   1f51f10 <GameCore::Cache::Game::Climate::ClimateDataHandler::ClimateDataHandler()@plt>
    0x2730063: add    rsp,0x8
    0x2730067: pop    rbx
    0x2730068: pop    r14
    0x273006a: ret
    0x273006b: mov    r14,rax
    0x273006e: mov    rdi,rbx
    0x2730071: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2730076: mov    rdi,r14
    0x2730079: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2730040";
}
// XP2 pending 0x2730080
GameCore::Cache::Game::Climate::Manager::~Manager() {
    /* XP2 assembly
    0x2730080: push   rbx
    0x2730081: mov    rbx,rdi
    0x2730084: mov    rax,QWORD PTR [rip+0x13d9fb5]        # 3b0a040 <vtable for GameCore::Cache::Game::Climate::Manager+0x552e0>
    0x273008b: add    rax,0x10
    0x273008f: mov    QWORD PTR [rbx],rax
    0x2730092: lea    rdi,[rbx+0x18]
    0x2730096: call   1e54f00 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x273009b: mov    rdi,rbx
    0x273009e: pop    rbx
    0x273009f: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2730080";
}
// XP2 pending 0x27300b0
GameCore::Cache::Game::Climate::Manager::~Manager() {
    /* XP2 assembly
    0x27300b0: push   rbx
    0x27300b1: mov    rbx,rdi
    0x27300b4: call   1ee98c0 <GameCore::Cache::Game::Climate::Manager::~Manager()@plt>
    0x27300b9: mov    rdi,rbx
    0x27300bc: pop    rbx
    0x27300bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27300b0";
}
// XP2 pending 0x27300d0
void GameCore::Cache::Game::Climate::Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    /* XP2 assembly
    0x27300d0: mov    QWORD PTR [rdi+0x8],rsi
    0x27300d4: ret
    */
    throw "TODO: reconstruct 0x27300d0";
}
// XP2 pending 0x27300e0
void GameCore::Cache::Game::Climate::Manager::Uninitialize() {
    /* XP2 assembly
    0x27300e0: ret
    */
    throw "TODO: reconstruct 0x27300e0";
}
// XP2 pending 0x27300f0
void GameCore::Cache::Game::Climate::Manager::Reset() {
    /* XP2 assembly
    0x27300f0: ret
    */
    throw "TODO: reconstruct 0x27300f0";
}
// XP2 pending 0x2730100
void GameCore::Cache::Game::Climate::Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2730100: xor    esi,esi
    0x2730102: xor    edx,edx
    0x2730104: jmp    1f39f90 <GameCore::Cache::Game::Climate::Manager::UpdateCache(bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2730100";
}
// XP2 pending 0x2730110
void GameCore::Cache::Game::Climate::Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2730110: push   rbx
    0x2730111: sub    rsp,0x3b0
    0x2730118: mov    rbx,rdi
    0x273011b: test   edx,edx
    0x273011d: je     273014d
    0x273011f: lea    rdi,[rsp+0x8]
    0x2730124: call   1f51f10 <GameCore::Cache::Game::Climate::ClimateDataHandler::ClimateDataHandler()@plt>
    0x2730129: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x273012e: mov    rdi,rax
    0x2730131: call   1f7d540 <GameCore::Game::Climate::Manager::GetValues() const@plt>
    0x2730136: lea    rdi,[rsp+0x8]
    0x273013b: mov    rsi,rax
    0x273013e: call   1f38840 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Game::Climate::ClimateData const&)@plt>
    0x2730143: lea    rdi,[rsp+0x8]
    0x2730148: call   1e54f00 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x273014d: add    rbx,0x18
    0x2730151: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2730156: mov    rdi,rax
    0x2730159: call   1f7d540 <GameCore::Game::Climate::Manager::GetValues() const@plt>
    0x273015e: mov    rdi,rbx
    0x2730161: mov    rsi,rax
    0x2730164: call   1f38840 <GameCore::Cache::Game::Climate::ClimateDataHandler::Update(GameCore::Game::Climate::ClimateData const&)@plt>
    0x2730169: add    rsp,0x3b0
    0x2730170: pop    rbx
    0x2730171: ret
    0x2730172: mov    rbx,rax
    0x2730175: lea    rdi,[rsp+0x8]
    0x273017a: call   1e54f00 <GameCore::Cache::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x273017f: mov    rdi,rbx
    0x2730182: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2730110";
}
// XP2 pending 0x2c87e10
const GameCore::Cache::Game::Climate::ClimateDataModel & GameCore::Cache::Game::Climate::Manager::GetClimateModel() const {
    /* XP2 assembly
    0x2c87e10: lea    rax,[rdi+0x18]
    0x2c87e14: ret
    */
    throw "TODO: reconstruct 0x2c87e10";
}
// XP2 pending 0x2c87b60
const GameCore::Cache::Game::Climate::SeaLevelModel & GameCore::Cache::Game::Climate::Manager::GetSeaLevelModel() const {
    /* XP2 assembly
    0x2c87b60: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87b64: lea    rax,[rdi+0x18]
    0x2c87b68: add    rax,QWORD PTR [rcx-0x20]
    0x2c87b6c: ret
    */
    throw "TODO: reconstruct 0x2c87b60";
}
// XP2 pending 0x2c87bb0
const GameCore::Cache::Game::Climate::AtmosphereModel & GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const {
    /* XP2 assembly
    0x2c87bb0: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87bb4: lea    rax,[rdi+0x18]
    0x2c87bb8: add    rax,QWORD PTR [rcx-0x28]
    0x2c87bbc: ret
    */
    throw "TODO: reconstruct 0x2c87bb0";
}
// XP2 pending 0x2c87c40
const GameCore::Cache::Game::Climate::ResourceModel & GameCore::Cache::Game::Climate::Manager::GetResourceModel() const {
    /* XP2 assembly
    0x2c87c40: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87c44: lea    rax,[rdi+0x18]
    0x2c87c48: add    rax,QWORD PTR [rcx-0x30]
    0x2c87c4c: ret
    */
    throw "TODO: reconstruct 0x2c87c40";
}
// XP2 pending 0x2c87c80
const GameCore::Cache::Game::Climate::StormModel & GameCore::Cache::Game::Climate::Manager::GetStormModel() const {
    /* XP2 assembly
    0x2c87c80: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87c84: lea    rax,[rdi+0x18]
    0x2c87c88: add    rax,QWORD PTR [rcx-0x38]
    0x2c87c8c: ret
    */
    throw "TODO: reconstruct 0x2c87c80";
}
// XP2 pending 0x2c87d90
const GameCore::Cache::Game::Climate::DroughtModel & GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const {
    /* XP2 assembly
    0x2c87d90: mov    rcx,QWORD PTR [rdi+0x18]
    0x2c87d94: lea    rax,[rdi+0x18]
    0x2c87d98: add    rax,QWORD PTR [rcx-0x40]
    0x2c87d9c: ret
    */
    throw "TODO: reconstruct 0x2c87d90";
}
// XP2 pending 0x273df50
const GameCore::Cache::Game::Climate::ClimateDataHandler & GameCore::Cache::Game::Climate::Manager::GetClimateHandler() const {
    /* XP2 assembly
    0x273df50: lea    rax,[rdi+0x18]
    0x273df54: ret
    */
    throw "TODO: reconstruct 0x273df50";
}
// XP2 pending 0x273e2b0
GameCore::Cache::Game::Climate::ClimateDataHandler & GameCore::Cache::Game::Climate::Manager::EditClimateHandler() {
    /* XP2 assembly
    0x273e2b0: lea    rax,[rdi+0x18]
    0x273e2b4: ret
    */
    throw "TODO: reconstruct 0x273e2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::StormUpdateData
// XP2 pending 0x273ec90
GameCore::Cache::Game::Climate::StormUpdateData::~StormUpdateData() {
    /* XP2 assembly
    0x273ec90: add    rdi,0x8
    0x273ec94: jmp    1e03080 <GameCore::Game::Climate::Storm::~Storm()@plt>
    */
    throw "TODO: reconstruct 0x273ec90";
}
// XP2 pending 0x2742b70
GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData &&) {
    /* XP2 assembly
    0x2742b70: mov    eax,DWORD PTR [rsi]
    0x2742b72: mov    DWORD PTR [rdi],eax
    0x2742b74: add    rdi,0x8
    0x2742b78: add    rsi,0x8
    0x2742b7c: jmp    1f30c20 <GameCore::Game::Climate::Storm::Storm(GameCore::Game::Climate::Storm&&)@plt>
    */
    throw "TODO: reconstruct 0x2742b70";
}
// XP2 pending 0x2742f80
GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData(const GameCore::Cache::Game::Climate::StormUpdateData &) {
    /* XP2 assembly
    0x2742f80: mov    eax,DWORD PTR [rsi]
    0x2742f82: mov    DWORD PTR [rdi],eax
    0x2742f84: add    rdi,0x8
    0x2742f88: add    rsi,0x8
    0x2742f8c: jmp    1f34c30 <GameCore::Game::Climate::Storm::Storm(GameCore::Game::Climate::Storm const&)@plt>
    */
    throw "TODO: reconstruct 0x2742f80";
}
// XP2 pending 0x273ec80
GameCore::Cache::Game::Climate::StormUpdateData::StormUpdateData() {
    /* XP2 assembly
    0x273ec80: mov    DWORD PTR [rdi],0xffffffff
    0x273ec86: add    rdi,0x8
    0x273ec8a: jmp    1ea2a30 <GameCore::Game::Climate::Storm::Storm()@plt>
    */
    throw "TODO: reconstruct 0x273ec80";
}
#endif // XP2 scaffold
