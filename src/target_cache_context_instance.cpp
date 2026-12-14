
#if 0 // XP2 scaffold
// GameCore::XP2::Cache::Context::Instance
// XP2 pending 0x2d76570
GameCore::XP2::Cache::Context::Instance::~Instance() {
    /* XP2 assembly
    0x2d76570: push   rbx
    0x2d76571: mov    rbx,rdi
    0x2d76574: call   1e44320 <GameCore::Cache::Context::Instance::~Instance()@plt>
    0x2d76579: mov    rdi,rbx
    0x2d7657c: pop    rbx
    0x2d7657d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d76570";
}
// XP2 pending 0x2d76b30
GameCore::XP2::Cache::Context::Instance::Instance() {
    /* XP2 assembly
    0x2d76b30: push   rbx
    0x2d76b31: mov    rbx,rdi
    0x2d76b34: call   1ef1130 <GameCore::Cache::Context::Instance::Instance()@plt>
    0x2d76b39: mov    rax,QWORD PTR [rip+0xd99180]        # 3b0fcc0 <vtable for GameCore::XP2::Cache::Context::Instance+0x16c70>
    0x2d76b40: add    rax,0x10
    0x2d76b44: mov    QWORD PTR [rbx],rax
    0x2d76b47: pop    rbx
    0x2d76b48: ret
    */
    throw "TODO: reconstruct 0x2d76b30";
}
// XP2 pending 0x2d76300
void GameCore::XP2::Cache::Context::Instance::RegisterComponents(uint uiParentComponentType) {
    /* XP2 assembly
    0x2d76300: push   rbx
    0x2d76301: sub    rsp,0xf0
    0x2d76308: cmp    esi,0x9946ba81
    0x2d7630e: je     2d76387
    0x2d76310: cmp    esi,0xbd0269dd
    0x2d76316: jne    2d7640a
    0x2d7631c: mov    rsi,QWORD PTR [rip+0xda7f15]        # 3b1e238 <GameCore::Cache::Game::Climate::Manager::CreateComponent()+0x13ee268>
    0x2d76323: lea    rbx,[rsp+0xc0]
    0x2d7632b: mov    rdi,rbx
    0x2d7632e: call   1e27cb0 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function<GameCore::Cache::Game::Climate::Manager* (*)(), void>(GameCore::Cache::Game::Climate::Manager* (*)())@plt>
    0x2d76333: lea    rdi,[rip+0x192597]        # 2f088d1 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>+0x141>
    0x2d7633a: mov    rsi,rbx
    0x2d7633d: call   1f40000 <GameCore::Cache::Game::Climate::Manager::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2d76342: lea    rdi,[rsp+0xc0]
    0x2d7634a: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2d7634f: mov    rsi,QWORD PTR [rip+0xda1afa]        # 3b17e50 <GameCore::Cache::Congress::Manager::CreateComponent()+0x130c740>
    0x2d76356: lea    rbx,[rsp+0x90]
    0x2d7635e: mov    rdi,rbx
    0x2d76361: call   1ea7ae0 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function<GameCore::Cache::Congress::Manager* (*)(), void>(GameCore::Cache::Congress::Manager* (*)())@plt>
    0x2d76366: lea    rdi,[rip+0x1a072a]        # 2f16a97 <typeinfo name for GameCore::Cache::Lua::XP2::IGameFalloutManager+0x87>
    0x2d7636d: mov    rsi,rbx
    0x2d76370: call   1e69860 <GameCore::Cache::Congress::Manager::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2d76375: lea    rdi,[rsp+0x90]
    0x2d7637d: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2d76382: jmp    2d7640a
    0x2d76387: mov    rsi,QWORD PTR [rip+0xd94282]        # 3b0a610 <GameCore::Cache::Map::Terrain::Manager::CreateComponent(GameCore::Map::IInstance*)+0x12f31e0>
    0x2d7638e: lea    rbx,[rsp+0x60]
    0x2d76393: mov    rdi,rbx
    0x2d76396: call   1f6c1a0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function<GameCore::Cache::Map::Terrain::Manager* (*)(GameCore::Map::IInstance*), void>(GameCore::Cache::Map::Terrain::Manager* (*)(GameCore::Map::IInstance*))@plt>
    0x2d7639b: lea    rdi,[rip+0xb659d]        # 2e2c93f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4df>
    0x2d763a2: mov    rsi,rbx
    0x2d763a5: call   1f81cc0 <GameCore::Cache::Map::Terrain::Manager::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d763aa: lea    rdi,[rsp+0x60]
    0x2d763af: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d763b4: mov    rsi,QWORD PTR [rip+0xda2ccd]        # 3b19088 <GameCore::Cache::Map::River::Manager::CreateComponent(GameCore::Map::IInstance*)+0x1303e68>
    0x2d763bb: lea    rbx,[rsp+0x30]
    0x2d763c0: mov    rdi,rbx
    0x2d763c3: call   1e55d70 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function<GameCore::Cache::Map::River::Manager* (*)(GameCore::Map::IInstance*), void>(GameCore::Cache::Map::River::Manager* (*)(GameCore::Map::IInstance*))@plt>
    0x2d763c8: lea    rdi,[rip+0x20cc53]        # 2f83022 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x722>
    0x2d763cf: mov    rsi,rbx
    0x2d763d2: call   1fa1570 <GameCore::Cache::Map::River::Manager::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d763d7: lea    rdi,[rsp+0x30]
    0x2d763dc: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d763e1: mov    rsi,QWORD PTR [rip+0xd91408]        # 3b077f0 <GameCore::Cache::Map::Feature::Manager::CreateComponent(GameCore::Map::IInstance*)+0x12f2d30>
    0x2d763e8: mov    rbx,rsp
    0x2d763eb: mov    rdi,rbx
    0x2d763ee: call   1fa5430 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function<GameCore::Cache::Map::Feature::Manager* (*)(GameCore::Map::IInstance*), void>(GameCore::Cache::Map::Feature::Manager* (*)(GameCore::Map::IInstance*))@plt>
    0x2d763f3: lea    rdi,[rip+0x20cc38]        # 2f83032 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x732>
    0x2d763fa: mov    rsi,rbx
    0x2d763fd: call   1e1c2c0 <GameCore::Cache::Map::Feature::Manager::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d76402: mov    rdi,rsp
    0x2d76405: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d7640a: add    rsp,0xf0
    0x2d76411: pop    rbx
    0x2d76412: ret
    0x2d76413: mov    rbx,rax
    0x2d76416: mov    rdi,rsp
    0x2d76419: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d7641e: mov    rdi,rbx
    0x2d76421: call   1f76d40 <_Unwind_Resume@plt>
    0x2d76426: mov    rbx,rax
    0x2d76429: lea    rdi,[rsp+0x30]
    0x2d7642e: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d76433: mov    rdi,rbx
    0x2d76436: call   1f76d40 <_Unwind_Resume@plt>
    0x2d7643b: mov    rbx,rax
    0x2d7643e: lea    rdi,[rsp+0x60]
    0x2d76443: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d76448: mov    rdi,rbx
    0x2d7644b: call   1f76d40 <_Unwind_Resume@plt>
    0x2d76450: mov    rbx,rax
    0x2d76453: lea    rdi,[rsp+0x90]
    0x2d7645b: jmp    2d76468
    0x2d7645d: mov    rbx,rax
    0x2d76460: lea    rdi,[rsp+0xc0]
    0x2d76468: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2d7646d: mov    rdi,rbx
    0x2d76470: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d76300";
}
#endif // XP2 scaffold
