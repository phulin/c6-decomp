
#if 0 // XP2 scaffold
// GameCore::Context::Globals
// XP2 pending 0x206d4f0
GameCore::Context::Instance * GameCore::Context::Globals::GetContext() {
    /* XP2 assembly
    0x206d4f0: mov    rax,QWORD PTR [rip+0x1a99191]        # 3b06688 <GameCore::Context::Globals::ms_pkCurrentContext-0xfeb18>
    0x206d4f7: mov    rax,QWORD PTR [rax]
    0x206d4fa: ret
    */
    throw "TODO: reconstruct 0x206d4f0";
}
// XP2 pending 0x263d880
GameCore::Context::Instance * GameCore::Context::Globals::EditContext() {
    /* XP2 assembly
    0x263d880: mov    rax,QWORD PTR [rip+0x14c8e01]        # 3b06688 <GameCore::Context::Globals::ms_pkCurrentContext-0xfeb18>
    0x263d887: mov    rax,QWORD PTR [rax]
    0x263d88a: ret
    */
    throw "TODO: reconstruct 0x263d880";
}
// XP2 pending 0x1fcc320
GameCore::Game::Instance * GameCore::Context::Globals::GetGame() {
    /* XP2 assembly
    0x1fcc320: mov    rax,QWORD PTR [rip+0x1b42bf1]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x1fcc327: mov    rax,QWORD PTR [rax]
    0x1fcc32a: ret
    */
    throw "TODO: reconstruct 0x1fcc320";
}
// XP2 pending 0x21e3ef0
GameCore::Game::Instance * GameCore::Context::Globals::EditGame() {
    /* XP2 assembly
    0x21e3ef0: mov    rax,QWORD PTR [rip+0x192b021]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x21e3ef7: mov    rax,QWORD PTR [rax]
    0x21e3efa: ret
    */
    throw "TODO: reconstruct 0x21e3ef0";
}
// XP2 pending 0x290b8a0
const GameCore::Map::Instance * GameCore::Context::Globals::GetMap() {
    /* XP2 assembly
    0x290b8a0: push   rax
    0x290b8a1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x290b8a6: mov    rdi,rax
    0x290b8a9: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x290b8ae: pop    rcx
    0x290b8af: ret
    */
    throw "TODO: reconstruct 0x290b8a0";
}
// XP2 pending 0x290b8b0
GameCore::Map::Instance * GameCore::Context::Globals::EditMap() {
    /* XP2 assembly
    0x290b8b0: push   rax
    0x290b8b1: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x290b8b6: mov    rdi,rax
    0x290b8b9: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x290b8be: pop    rcx
    0x290b8bf: ret
    */
    throw "TODO: reconstruct 0x290b8b0";
}
// XP2 pending 0x1fe4cb0
const GameCore::Game::GlobalParameters * GameCore::Context::Globals::GetParameters() {
    /* XP2 assembly
    0x1fe4cb0: mov    rax,QWORD PTR [rip+0x1b3c311]        # 3b20fc8 <GameCore::Context::Globals::ms_pkParameters-0xe41e8>
    0x1fe4cb7: mov    rax,QWORD PTR [rax]
    0x1fe4cba: ret
    */
    throw "TODO: reconstruct 0x1fe4cb0";
}
// XP2 pending 0x2103fb0
GameCore::Interfaces::IEngineUtility1 * GameCore::Context::Globals::GetEngineUtility() {
    /* XP2 assembly
    0x2103fb0: mov    rax,QWORD PTR [rip+0x1a0f891]        # 3b13848 <GameCore::Context::Globals::ms_pkEngineUtility-0xf1970>
    0x2103fb7: mov    rax,QWORD PTR [rax]
    0x2103fba: ret
    */
    throw "TODO: reconstruct 0x2103fb0";
}
// XP2 pending 0x2171660
GameCore::Interfaces::IScriptSystem1 * GameCore::Context::Globals::GetScriptSystem() {
    /* XP2 assembly
    0x2171660: mov    rax,QWORD PTR [rip+0x19a1789]        # 3b12df0 <GameCore::Context::Globals::ms_pkScriptSystem-0xf23d0>
    0x2171667: mov    rax,QWORD PTR [rax]
    0x217166a: ret
    */
    throw "TODO: reconstruct 0x2171660";
}
// XP2 pending 0x1fe31d0
GameCore::Interfaces::ILoggingManager1 * GameCore::Context::Globals::GetLogging() {
    /* XP2 assembly
    0x1fe31d0: mov    rax,QWORD PTR [rip+0x1b30e61]        # 3b14038 <GameCore::Context::Globals::ms_pkLoggingManager-0xf1190>
    0x1fe31d7: mov    rax,QWORD PTR [rax]
    0x1fe31da: ret
    */
    throw "TODO: reconstruct 0x1fe31d0";
}
// XP2 pending 0x290b8c0
GameCore::Interfaces::ILogFile1 * GameCore::Context::Globals::GetLogFile() {
    /* XP2 assembly
    0x290b8c0: mov    rax,QWORD PTR [rip+0x1208771]        # 3b14038 <GameCore::Context::Globals::ms_pkLoggingManager-0xf1190>
    0x290b8c7: mov    rdi,QWORD PTR [rax]
    0x290b8ca: test   rdi,rdi
    0x290b8cd: je     290b8dd
    0x290b8cf: mov    rax,QWORD PTR [rdi]
    0x290b8d2: mov    rax,QWORD PTR [rax+0x48]
    0x290b8d6: mov    esi,0x2a318542
    0x290b8db: jmp    rax
    0x290b8dd: xor    eax,eax
    0x290b8df: ret
    */
    throw "TODO: reconstruct 0x290b8c0";
}
// XP2 pending 0x290b8e0
Database::IDatabaseConnection1 * GameCore::Context::Globals::GetConfigurationDatabase() {
    /* XP2 assembly
    0x290b8e0: push   rax
    0x290b8e1: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x290b8e6: mov    rdi,rax
    0x290b8e9: pop    rax
    0x290b8ea: jmp    1ec0080 <GameCore::Context::Instance::GetConfigurationDatabase()@plt>
    */
    throw "TODO: reconstruct 0x290b8e0";
}
// XP2 pending 0x290b8f0
Database::IDatabaseConnection1 * GameCore::Context::Globals::GetGameplayDatabase() {
    /* XP2 assembly
    0x290b8f0: push   rax
    0x290b8f1: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x290b8f6: mov    rdi,rax
    0x290b8f9: pop    rax
    0x290b8fa: jmp    1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    */
    throw "TODO: reconstruct 0x290b8f0";
}
// XP2 pending 0x290b900
const GameCore::Definition::Repository * GameCore::Context::Globals::GetDefinitions() {
    /* XP2 assembly
    0x290b900: push   rax
    0x290b901: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x290b906: mov    rdi,rax
    0x290b909: pop    rax
    0x290b90a: jmp    1ecdb10 <GameCore::Context::Instance::GetDefinitions() const@plt>
    */
    throw "TODO: reconstruct 0x290b900";
}
// XP2 pending 0x290b910
const GameCore::Tag::Repository * GameCore::Context::Globals::GetTags() {
    /* XP2 assembly
    0x290b910: push   rax
    0x290b911: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x290b916: mov    rdi,rax
    0x290b919: pop    rax
    0x290b91a: jmp    1e33070 <GameCore::Context::Instance::GetTags() const@plt>
    */
    throw "TODO: reconstruct 0x290b910";
}
// XP2 pending 0x290b950
GameCore::Player::Instance & GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x290b950: push   rax
    0x290b951: mov    eax,edi
    0x290b953: mov    rcx,QWORD PTR [rip+0x12035be]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290b95a: mov    rdi,QWORD PTR [rcx]
    0x290b95d: mov    esi,eax
    0x290b95f: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x290b964: pop    rcx
    0x290b965: ret
    */
    throw "TODO: reconstruct 0x290b950";
}
// XP2 pending 0x290b970
bool GameCore::Context::Globals::IsPlayerHuman(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x290b970: push   rax
    0x290b971: mov    eax,edi
    0x290b973: mov    rcx,QWORD PTR [rip+0x120359e]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290b97a: mov    rdi,QWORD PTR [rcx]
    0x290b97d: mov    esi,eax
    0x290b97f: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x290b984: mov    rdi,rax
    0x290b987: pop    rax
    0x290b988: jmp    1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    */
    throw "TODO: reconstruct 0x290b970";
}
// XP2 pending 0x290b920
GameCore::Player::Manager & GameCore::Context::Globals::GetPlayerManager() {
    /* XP2 assembly
    0x290b920: mov    rax,QWORD PTR [rip+0x12035f1]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290b927: mov    rdi,QWORD PTR [rax]
    0x290b92a: jmp    1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    */
    throw "TODO: reconstruct 0x290b920";
}
// XP2 pending 0x290b9b0
const GameCore::Map::Player::Visibility::Instance & GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x290b9b0: push   rbx
    0x290b9b1: mov    ebx,edi
    0x290b9b3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x290b9b8: mov    rdi,rax
    0x290b9bb: mov    esi,ebx
    0x290b9bd: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x290b9c2: pop    rbx
    0x290b9c3: ret
    */
    throw "TODO: reconstruct 0x290b9b0";
}
// XP2 pending 0x290b9d0
const GameCore::Map::Player::Visibility::Manager & GameCore::Context::Globals::GetPlayerVisibility() {
    /* XP2 assembly
    0x290b9d0: push   rax
    0x290b9d1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x290b9d6: mov    rdi,rax
    0x290b9d9: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x290b9de: pop    rcx
    0x290b9df: ret
    */
    throw "TODO: reconstruct 0x290b9d0";
}
// XP2 pending 0x290b9e0
GameCore::Map::Player::Visibility::Manager & GameCore::Context::Globals::EditPlayerVisibility() {
    /* XP2 assembly
    0x290b9e0: push   rax
    0x290b9e1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x290b9e6: mov    rdi,rax
    0x290b9e9: call   1f71d70 <GameCore::Map::Instance::GetPlayerVisibility()@plt>
    0x290b9ee: pop    rcx
    0x290b9ef: ret
    */
    throw "TODO: reconstruct 0x290b9e0";
}
// XP2 pending 0x290ba20
GameCore::PlayerTypes GameCore::Context::Globals::GetLocalPlayer() {
    /* XP2 assembly
    0x290ba20: mov    rax,QWORD PTR [rip+0x12034f1]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290ba27: mov    rdi,QWORD PTR [rax]
    0x290ba2a: jmp    1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x290ba20";
}
// XP2 pending 0x290ba30
GameCore::PlayerTypes GameCore::Context::Globals::GetLocalObserver() {
    /* XP2 assembly
    0x290ba30: mov    rax,QWORD PTR [rip+0x12034e1]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290ba37: mov    rdi,QWORD PTR [rax]
    0x290ba3a: jmp    1fb8d88 <GameCore::Game::Instance::GetLocalObserver() const@plt>
    */
    throw "TODO: reconstruct 0x290ba30";
}
// XP2 pending 0x290ba40
const GameCore::Map::Player::Visibility::Instance & GameCore::Context::Globals::GetLocalObserverVisibility() {
    /* XP2 assembly
    0x290ba40: push   rbx
    0x290ba41: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x290ba46: mov    rbx,rax
    0x290ba49: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x290ba4e: mov    rdi,rbx
    0x290ba51: mov    esi,eax
    0x290ba53: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x290ba58: pop    rbx
    0x290ba59: ret
    */
    throw "TODO: reconstruct 0x290ba40";
}
// XP2 pending 0x2003e60
const GameCore::Configuration::Game::Instance * GameCore::Context::Globals::GetConfiguration() {
    /* XP2 assembly
    0x2003e60: mov    rax,QWORD PTR [rip+0x1b033a9]        # 3b07210 <GameCore::Context::Globals::ms_pkConfiguration-0xfdfc0>
    0x2003e67: mov    rax,QWORD PTR [rax]
    0x2003e6a: ret
    */
    throw "TODO: reconstruct 0x2003e60";
}
// XP2 pending 0x263d820
GameCore::Configuration::Game::Instance * GameCore::Context::Globals::EditConfiguration() {
    /* XP2 assembly
    0x263d820: mov    rax,QWORD PTR [rip+0x14c99e9]        # 3b07210 <GameCore::Context::Globals::ms_pkConfiguration-0xfdfc0>
    0x263d827: mov    rax,QWORD PTR [rax]
    0x263d82a: ret
    */
    throw "TODO: reconstruct 0x263d820";
}
// XP2 pending 0x290ba80
void GameCore::Context::Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    /* XP2 assembly
    0x290ba80: push   r15
    0x290ba82: push   r14
    0x290ba84: push   rbx
    0x290ba85: mov    rbx,rdi
    0x290ba88: mov    r14,QWORD PTR [rip+0x1207db9]        # 3b13848 <GameCore::Context::Globals::ms_pkEngineUtility-0xf1970>
    0x290ba8f: mov    rdi,QWORD PTR [r14]
    0x290ba92: test   rdi,rdi
    0x290ba95: je     290ba9c
    0x290ba97: call   1ee1800 <GameCore::Interfaces::ICvUnknown::operator delete(void*)@plt>
    0x290ba9c: test   rbx,rbx
    0x290ba9f: je     290bae0
    0x290baa1: mov    rax,QWORD PTR [rbx]
    0x290baa4: mov    r15,QWORD PTR [rax]
    0x290baa7: call   1f57ad0 <GameCore::Interfaces::IEngineUtility1::GetInterfaceId()@plt>
    0x290baac: mov    rdi,rbx
    0x290baaf: mov    rsi,rax
    0x290bab2: call   r15
    0x290bab5: mov    QWORD PTR [r14],rax
    0x290bab8: test   rax,rax
    0x290babb: je     290bae7
    0x290babd: mov    rcx,QWORD PTR [rax]
    0x290bac0: mov    rdi,rax
    0x290bac3: call   QWORD PTR [rcx+0x10]
    0x290bac6: mov    rdi,QWORD PTR [r14]
    0x290bac9: mov    rcx,QWORD PTR [rip+0x1207320]        # 3b12df0 <GameCore::Context::Globals::ms_pkScriptSystem-0xf23d0>
    0x290bad0: mov    QWORD PTR [rcx],rax
    0x290bad3: test   rdi,rdi
    0x290bad6: je     290bb11
    0x290bad8: mov    rax,QWORD PTR [rdi]
    0x290badb: call   QWORD PTR [rax+0x18]
    0x290bade: jmp    290baf7
    0x290bae0: mov    QWORD PTR [r14],0x0
    0x290bae7: mov    rax,QWORD PTR [rip+0x1207302]        # 3b12df0 <GameCore::Context::Globals::ms_pkScriptSystem-0xf23d0>
    0x290baee: mov    QWORD PTR [rax],0x0
    0x290baf5: xor    eax,eax
    0x290baf7: mov    rcx,QWORD PTR [rip+0x120853a]        # 3b14038 <GameCore::Context::Globals::ms_pkLoggingManager-0xf1190>
    0x290bafe: mov    QWORD PTR [rcx],rax
    0x290bb01: cmp    QWORD PTR [r14],0x0
    0x290bb05: je     290bb1f
    0x290bb07: pop    rbx
    0x290bb08: pop    r14
    0x290bb0a: pop    r15
    0x290bb0c: jmp    1f98160 <GameCore::Events::Register()@plt>
    0x290bb11: mov    rax,QWORD PTR [rip+0x1208520]        # 3b14038 <GameCore::Context::Globals::ms_pkLoggingManager-0xf1190>
    0x290bb18: mov    QWORD PTR [rax],0x0
    0x290bb1f: pop    rbx
    0x290bb20: pop    r14
    0x290bb22: pop    r15
    0x290bb24: ret
    */
    throw "TODO: reconstruct 0x290ba80";
}
// XP2 pending 0x290bb30
bool GameCore::Context::Globals::IsUnserializing() {
    /* XP2 assembly
    0x290bb30: push   rbx
    0x290bb31: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x290bb36: mov    rdi,rax
    0x290bb39: call   1e29e70 <GameCore::WorldBuilder::Manager::IsUnserializing() const@plt>
    0x290bb3e: mov    ebx,eax
    0x290bb40: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x290bb45: test   rax,rax
    0x290bb48: je     290bb59
    0x290bb4a: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x290bb4f: mov    rdi,rax
    0x290bb52: call   1f5dbc0 <GameCore::Context::Instance::IsLoading() const@plt>
    0x290bb57: or     bl,al
    0x290bb59: mov    eax,ebx
    0x290bb5b: pop    rbx
    0x290bb5c: ret
    */
    throw "TODO: reconstruct 0x290bb30";
}
// XP2 pending 0x290bb60
bool GameCore::Context::Globals::IsGenerating() {
    /* XP2 assembly
    0x290bb60: push   rbx
    0x290bb61: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x290bb66: mov    rdi,rax
    0x290bb69: call   1ea25e0 <GameCore::WorldBuilder::Manager::IsGenerating() const@plt>
    0x290bb6e: mov    ebx,eax
    0x290bb70: call   1e0a140 <GameCore::Game::Initializer::IsGenerating()@plt>
    0x290bb75: or     al,bl
    0x290bb77: pop    rbx
    0x290bb78: ret
    */
    throw "TODO: reconstruct 0x290bb60";
}
// XP2 pending 0x290bb80
bool GameCore::Context::Globals::IsShuttingDown() {
    /* XP2 assembly
    0x290bb80: push   rax
    0x290bb81: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x290bb86: test   rax,rax
    0x290bb89: je     290bb94
    0x290bb8b: mov    rdi,rax
    0x290bb8e: pop    rax
    0x290bb8f: jmp    1f4ba10 <GameCore::Game::Instance::IsUninitializing() const@plt>
    0x290bb94: mov    al,0x1
    0x290bb96: pop    rcx
    0x290bb97: ret
    */
    throw "TODO: reconstruct 0x290bb80";
}
#endif // XP2 scaffold
