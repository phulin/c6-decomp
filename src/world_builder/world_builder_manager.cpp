
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Manager
// XP2 pending 0x2d5dfc0
GameCore::WorldBuilder::Manager::Manager() {
    /* XP2 assembly
    0x2d5dfc0: push   rbp
    0x2d5dfc1: push   r15
    0x2d5dfc3: push   r14
    0x2d5dfc5: push   r13
    0x2d5dfc7: push   r12
    0x2d5dfc9: push   rbx
    0x2d5dfca: sub    rsp,0x18
    0x2d5dfce: mov    rbx,rdi
    0x2d5dfd1: mov    WORD PTR [rbx],0x0
    0x2d5dfd6: mov    BYTE PTR [rbx+0x2],0x1
    0x2d5dfda: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d5dfe1: lea    rdi,[rbx+0x18]
    0x2d5dfe5: mov    QWORD PTR [rsp+0x10],rdi
    0x2d5dfea: call   1ef0850 <GameCore::WorldBuilder::Player::Manager::Manager()@plt>
    0x2d5dfef: lea    r14,[rbx+0x19]
    0x2d5dff3: mov    rdi,r14
    0x2d5dff6: call   1e090d0 <GameCore::WorldBuilder::Unit::Manager::Manager()@plt>
    0x2d5dffb: lea    rbp,[rbx+0x20]
    0x2d5dfff: mov    rdi,rbp
    0x2d5e002: mov    QWORD PTR [rsp+0x8],r14
    0x2d5e007: call   1e26ec0 <GameCore::WorldBuilder::City::Manager::Manager()@plt>
    0x2d5e00c: lea    r12,[rbx+0xf8]
    0x2d5e013: mov    rdi,r12
    0x2d5e016: mov    QWORD PTR [rsp],rbp
    0x2d5e01a: call   1f56100 <GameCore::WorldBuilder::Map::Manager::Manager()@plt>
    0x2d5e01f: lea    r13,[rbx+0x188]
    0x2d5e026: mov    rdi,r13
    0x2d5e029: call   1f2dde0 <GameCore::WorldBuilder::Mod::Manager::Manager()@plt>
    0x2d5e02e: lea    r14,[rbx+0x220]
    0x2d5e035: mov    rdi,r14
    0x2d5e038: call   1e63460 <GameCore::WorldBuilder::Command::Manager::Manager()@plt>
    0x2d5e03d: lea    r15,[rbx+0x258]
    0x2d5e044: mov    rdi,r15
    0x2d5e047: call   1f46490 <GameCore::WorldBuilder::Configuration::Manager::Manager()@plt>
    0x2d5e04c: lea    rdi,[rbx+0x4]
    0x2d5e050: call   1e43730 <Platform::ClearGUID(Types::guid_t&)@plt>
    0x2d5e055: mov    QWORD PTR [rip+0xea9b7c],rbx        # 3c07bd8 <GameCore::WorldBuilder::ms_pkInstance>
    0x2d5e05c: add    rsp,0x18
    0x2d5e060: pop    rbx
    0x2d5e061: pop    r12
    0x2d5e063: pop    r13
    0x2d5e065: pop    r14
    0x2d5e067: pop    r15
    0x2d5e069: pop    rbp
    0x2d5e06a: ret
    0x2d5e06b: mov    rbx,rax
    0x2d5e06e: mov    rdi,r15
    0x2d5e071: call   1eda140 <GameCore::WorldBuilder::Configuration::Manager::~Manager()@plt>
    0x2d5e076: jmp    2d5e07b
    0x2d5e078: mov    rbx,rax
    0x2d5e07b: mov    rdi,r14
    0x2d5e07e: call   1f668b0 <GameCore::WorldBuilder::Command::Manager::~Manager()@plt>
    0x2d5e083: jmp    2d5e088
    0x2d5e085: mov    rbx,rax
    0x2d5e088: mov    rdi,r13
    0x2d5e08b: call   1edc9c0 <GameCore::WorldBuilder::Mod::Manager::~Manager()@plt>
    0x2d5e090: jmp    2d5e095
    0x2d5e092: mov    rbx,rax
    0x2d5e095: mov    rdi,r12
    0x2d5e098: call   1e9ddf0 <GameCore::WorldBuilder::Map::Manager::~Manager()@plt>
    0x2d5e09d: jmp    2d5e0a2
    0x2d5e09f: mov    rbx,rax
    0x2d5e0a2: mov    rdi,QWORD PTR [rsp]
    0x2d5e0a6: call   1e0e160 <GameCore::WorldBuilder::City::Manager::~Manager()@plt>
    0x2d5e0ab: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d5e0b0: call   1e3aed0 <GameCore::WorldBuilder::Unit::Manager::~Manager()@plt>
    0x2d5e0b5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5e0ba: call   1f72530 <GameCore::WorldBuilder::Player::Manager::~Manager()@plt>
    0x2d5e0bf: mov    rdi,rbx
    0x2d5e0c2: call   1f76d40 <_Unwind_Resume@plt>
    0x2d5e0c7: mov    rbx,rax
    0x2d5e0ca: jmp    2d5e0ab
    0x2d5e0cc: mov    rbx,rax
    0x2d5e0cf: jmp    2d5e0b5
    */
    throw "TODO: reconstruct 0x2d5dfc0";
}
// XP2 pending 0x290d890
GameCore::WorldBuilder::Manager::~Manager() {
    /* XP2 assembly
    0x290d890: push   rbx
    0x290d891: mov    rbx,rdi
    0x290d894: lea    rdi,[rbx+0x258]
    0x290d89b: call   1eda140 <GameCore::WorldBuilder::Configuration::Manager::~Manager()@plt>
    0x290d8a0: lea    rdi,[rbx+0x220]
    0x290d8a7: call   1f668b0 <GameCore::WorldBuilder::Command::Manager::~Manager()@plt>
    0x290d8ac: lea    rdi,[rbx+0x188]
    0x290d8b3: call   1edc9c0 <GameCore::WorldBuilder::Mod::Manager::~Manager()@plt>
    0x290d8b8: lea    rdi,[rbx+0xf8]
    0x290d8bf: call   1e9ddf0 <GameCore::WorldBuilder::Map::Manager::~Manager()@plt>
    0x290d8c4: lea    rdi,[rbx+0x20]
    0x290d8c8: call   1e0e160 <GameCore::WorldBuilder::City::Manager::~Manager()@plt>
    0x290d8cd: lea    rdi,[rbx+0x19]
    0x290d8d1: call   1e3aed0 <GameCore::WorldBuilder::Unit::Manager::~Manager()@plt>
    0x290d8d6: add    rbx,0x18
    0x290d8da: mov    rdi,rbx
    0x290d8dd: pop    rbx
    0x290d8de: jmp    1f72530 <GameCore::WorldBuilder::Player::Manager::~Manager()@plt>
    */
    throw "TODO: reconstruct 0x290d890";
}
// XP2 pending 0x2d5e0e0
void GameCore::WorldBuilder::Manager::Initialize() {
    /* XP2 assembly
    0x2d5e0e0: push   r14
    0x2d5e0e2: push   rbx
    0x2d5e0e3: sub    rsp,0x18
    0x2d5e0e7: mov    rbx,rdi
    0x2d5e0ea: lea    r14,[rsp+0x8]
    0x2d5e0ef: mov    rdi,r14
    0x2d5e0f2: call   1e07600 <Platform::CreateGUID(Types::guid_t&)@plt>
    0x2d5e0f7: mov    rdi,rbx
    0x2d5e0fa: mov    rsi,r14
    0x2d5e0fd: call   1f7e1a0 <GameCore::WorldBuilder::Manager::SetID(Types::guid_t&)@plt>
    0x2d5e102: mov    WORD PTR [rbx+0x2],0x1
    0x2d5e108: lea    rdi,[rbx+0xf8]
    0x2d5e10f: call   1ed5bb0 <GameCore::WorldBuilder::Map::Manager::Initialize()@plt>
    0x2d5e114: lea    rdi,[rbx+0x18]
    0x2d5e118: call   1e4e630 <GameCore::WorldBuilder::Player::Manager::Initialize()@plt>
    0x2d5e11d: lea    rdi,[rbx+0x20]
    0x2d5e121: call   1e2bfe0 <GameCore::WorldBuilder::City::Manager::Initialize()@plt>
    0x2d5e126: lea    rdi,[rbx+0x19]
    0x2d5e12a: call   1f39000 <GameCore::WorldBuilder::Unit::Manager::Initialize()@plt>
    0x2d5e12f: lea    rdi,[rbx+0x188]
    0x2d5e136: call   1e98ec0 <GameCore::WorldBuilder::Mod::Manager::Initialize()@plt>
    0x2d5e13b: lea    rdi,[rbx+0x220]
    0x2d5e142: call   1f19fc0 <GameCore::WorldBuilder::Command::Manager::Initialize()@plt>
    0x2d5e147: add    rbx,0x258
    0x2d5e14e: mov    rdi,rbx
    0x2d5e151: call   1e9cc30 <GameCore::WorldBuilder::Configuration::Manager::Initialize()@plt>
    0x2d5e156: add    rsp,0x18
    0x2d5e15a: pop    rbx
    0x2d5e15b: pop    r14
    0x2d5e15d: ret
    */
    throw "TODO: reconstruct 0x2d5e0e0";
}
// XP2 pending 0x2d5e170
void GameCore::WorldBuilder::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d5e170: jmp    1e2b320 <GameCore::WorldBuilder::Manager::ShutdownGame()@plt>
    */
    throw "TODO: reconstruct 0x2d5e170";
}
// XP2 pending 0x2d5e1f0
void GameCore::WorldBuilder::Manager::StartupGame() {
    /* XP2 assembly
    0x2d5e1f0: ret
    */
    throw "TODO: reconstruct 0x2d5e1f0";
}
// XP2 pending 0x2d5e180
void GameCore::WorldBuilder::Manager::ShutdownGame() {
    /* XP2 assembly
    0x2d5e180: push   rbx
    0x2d5e181: mov    rbx,rdi
    0x2d5e184: lea    rdi,[rbx+0x258]
    0x2d5e18b: call   1e93e60 <GameCore::WorldBuilder::Configuration::Manager::Uninitialize()@plt>
    0x2d5e190: lea    rdi,[rbx+0x220]
    0x2d5e197: call   1ea19b0 <GameCore::WorldBuilder::Command::Manager::Uninitialize()@plt>
    0x2d5e19c: lea    rdi,[rbx+0x188]
    0x2d5e1a3: call   1f64e40 <GameCore::WorldBuilder::Mod::Manager::Uninitialize()@plt>
    0x2d5e1a8: lea    rdi,[rbx+0x19]
    0x2d5e1ac: call   1f7c100 <GameCore::WorldBuilder::Unit::Manager::Uninitialize()@plt>
    0x2d5e1b1: lea    rdi,[rbx+0x20]
    0x2d5e1b5: call   1f06aa0 <GameCore::WorldBuilder::City::Manager::Uninitialize()@plt>
    0x2d5e1ba: lea    rdi,[rbx+0x18]
    0x2d5e1be: call   1f11c20 <GameCore::WorldBuilder::Player::Manager::Uninitialize()@plt>
    0x2d5e1c3: lea    rdi,[rbx+0xf8]
    0x2d5e1ca: call   1e62630 <GameCore::WorldBuilder::Map::Manager::Uninitialize()@plt>
    0x2d5e1cf: mov    WORD PTR [rbx],0x0
    0x2d5e1d4: mov    BYTE PTR [rbx+0x2],0x1
    0x2d5e1d8: add    rbx,0x4
    0x2d5e1dc: mov    rdi,rbx
    0x2d5e1df: pop    rbx
    0x2d5e1e0: jmp    1e43730 <Platform::ClearGUID(Types::guid_t&)@plt>
    */
    throw "TODO: reconstruct 0x2d5e180";
}
// XP2 pending 0x2d5ea40
bool GameCore::WorldBuilder::Manager::IsUnserializing() const {
    /* XP2 assembly
    0x2d5ea40: mov    al,BYTE PTR [rdi]
    0x2d5ea42: ret
    */
    throw "TODO: reconstruct 0x2d5ea40";
}
// XP2 pending 0x2d5ea50
bool GameCore::WorldBuilder::Manager::IsGenerating() const {
    /* XP2 assembly
    0x2d5ea50: mov    al,BYTE PTR [rdi+0x1]
    0x2d5ea53: ret
    */
    throw "TODO: reconstruct 0x2d5ea50";
}
// XP2 pending 0x2d5e200
bool GameCore::WorldBuilder::Manager::IsMod() const {
    /* XP2 assembly
    0x2d5e200: mov    al,BYTE PTR [rdi+0x2]
    0x2d5e203: ret
    */
    throw "TODO: reconstruct 0x2d5e200";
}
// XP2 pending 0x2d5e210
void GameCore::WorldBuilder::Manager::SetMod(bool bState) {
    /* XP2 assembly
    0x2d5e210: mov    BYTE PTR [rdi+0x2],sil
    0x2d5e214: ret
    */
    throw "TODO: reconstruct 0x2d5e210";
}
// XP2 pending 0x2d5e220
bool GameCore::WorldBuilder::Manager::IsAdvancedMode() const {
    /* XP2 assembly
    0x2d5e220: mov    al,BYTE PTR [rdi+0x3]
    0x2d5e223: ret
    */
    throw "TODO: reconstruct 0x2d5e220";
}
// XP2 pending 0x2d5e230
void GameCore::WorldBuilder::Manager::SetAdvancedMode(bool bNewValue) {
    /* XP2 assembly
    0x2d5e230: mov    BYTE PTR [rdi+0x3],sil
    0x2d5e234: ret
    */
    throw "TODO: reconstruct 0x2d5e230";
}
// XP2 pending 0x2d5e240
const Types::GUID & GameCore::WorldBuilder::Manager::GetID() const {
    /* XP2 assembly
    0x2d5e240: lea    rax,[rdi+0x4]
    0x2d5e244: ret
    */
    throw "TODO: reconstruct 0x2d5e240";
}
// XP2 pending 0x2d5e160
void GameCore::WorldBuilder::Manager::SetID(Types::GUID & kID) {
    /* XP2 assembly
    0x2d5e160: movups xmm0,XMMWORD PTR [rsi]
    0x2d5e163: movups XMMWORD PTR [rdi+0x4],xmm0
    0x2d5e167: ret
    */
    throw "TODO: reconstruct 0x2d5e160";
}
// XP2 pending 0x2d414b0
GameCore::WorldBuilder::Player::Manager & GameCore::WorldBuilder::Manager::GetPlayerManager() {
    /* XP2 assembly
    0x2d414b0: lea    rax,[rdi+0x18]
    0x2d414b4: ret
    */
    throw "TODO: reconstruct 0x2d414b0";
}
// XP2 pending 0x2d41710
GameCore::WorldBuilder::Unit::Manager & GameCore::WorldBuilder::Manager::GetUnitManager() {
    /* XP2 assembly
    0x2d41710: lea    rax,[rdi+0x19]
    0x2d41714: ret
    */
    throw "TODO: reconstruct 0x2d41710";
}
// XP2 pending 0x2d41970
GameCore::WorldBuilder::City::Manager & GameCore::WorldBuilder::Manager::GetCityManager() {
    /* XP2 assembly
    0x2d41970: lea    rax,[rdi+0x20]
    0x2d41974: ret
    */
    throw "TODO: reconstruct 0x2d41970";
}
// XP2 pending 0x2d41bd0
GameCore::WorldBuilder::Map::Manager & GameCore::WorldBuilder::Manager::GetMapManager() {
    /* XP2 assembly
    0x2d41bd0: lea    rax,[rdi+0xf8]
    0x2d41bd7: ret
    */
    throw "TODO: reconstruct 0x2d41bd0";
}
// XP2 pending 0x2d420a0
GameCore::WorldBuilder::Command::Manager & GameCore::WorldBuilder::Manager::GetCommandManager() {
    /* XP2 assembly
    0x2d420a0: lea    rax,[rdi+0x220]
    0x2d420a7: ret
    */
    throw "TODO: reconstruct 0x2d420a0";
}
// XP2 pending 0x2d41e30
GameCore::WorldBuilder::Mod::Manager & GameCore::WorldBuilder::Manager::GetModManager() {
    /* XP2 assembly
    0x2d41e30: lea    rax,[rdi+0x188]
    0x2d41e37: ret
    */
    throw "TODO: reconstruct 0x2d41e30";
}
// XP2 pending 0x2d42090
GameCore::WorldBuilder::Configuration::Manager & GameCore::WorldBuilder::Manager::GetConfigurationManager() {
    /* XP2 assembly
    0x2d42090: lea    rax,[rdi+0x258]
    0x2d42097: ret
    */
    throw "TODO: reconstruct 0x2d42090";
}
// XP2 pending 0x2d5e270
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::CreateSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    /* XP2 assembly
    0x2d5e270: push   r14
    0x2d5e272: push   rbx
    0x2d5e273: push   rax
    0x2d5e274: mov    rbx,rdx
    0x2d5e277: mov    r14,rsi
    0x2d5e27a: mov    DWORD PTR [rsp+0x4],0x0
    0x2d5e282: lea    rdi,[rip+0xea9937]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e289: call   1e9f380 <GameCore::WorldBuilder::SerializationDatabase::IsIntialized() const@plt>
    0x2d5e28e: xor    ecx,ecx
    0x2d5e290: test   al,al
    0x2d5e292: jne    2d5e2ac
    0x2d5e294: lea    rdi,[rip+0xea9925]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e29b: lea    rdx,[rsp+0x4]
    0x2d5e2a0: mov    rsi,r14
    0x2d5e2a3: call   1ee2bb0 <GameCore::WorldBuilder::SerializationDatabase::Create(wchar_t const*, GameCore::WorldBuilder::SerializationDatabase::ErrorCode*)@plt>
    0x2d5e2a8: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d5e2ac: test   rbx,rbx
    0x2d5e2af: je     2d5e2b3
    0x2d5e2b1: mov    DWORD PTR [rbx],ecx
    0x2d5e2b3: test   ecx,ecx
    0x2d5e2b5: je     2d5e2bc
    0x2d5e2b7: call   1f9b410 <GameCore::WorldBuilder::Manager::CloseSerializationDatabase()@plt>
    0x2d5e2bc: lea    rdi,[rip+0xea98fd]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e2c3: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e2c8: add    rsp,0x8
    0x2d5e2cc: pop    rbx
    0x2d5e2cd: pop    r14
    0x2d5e2cf: ret
    */
    throw "TODO: reconstruct 0x2d5e270";
}
// XP2 pending 0x2d5e2f0
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::OpenSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    /* XP2 assembly
    0x2d5e2f0: push   r14
    0x2d5e2f2: push   rbx
    0x2d5e2f3: push   rax
    0x2d5e2f4: mov    rbx,rdx
    0x2d5e2f7: mov    r14,rsi
    0x2d5e2fa: mov    DWORD PTR [rsp+0x4],0x0
    0x2d5e302: lea    rdi,[rip+0xea98b7]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e309: call   1e9f380 <GameCore::WorldBuilder::SerializationDatabase::IsIntialized() const@plt>
    0x2d5e30e: xor    ecx,ecx
    0x2d5e310: test   al,al
    0x2d5e312: jne    2d5e32c
    0x2d5e314: lea    rdi,[rip+0xea98a5]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e31b: lea    rdx,[rsp+0x4]
    0x2d5e320: mov    rsi,r14
    0x2d5e323: call   1eb8050 <GameCore::WorldBuilder::SerializationDatabase::Open(wchar_t const*, GameCore::WorldBuilder::SerializationDatabase::ErrorCode*)@plt>
    0x2d5e328: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d5e32c: test   rbx,rbx
    0x2d5e32f: je     2d5e333
    0x2d5e331: mov    DWORD PTR [rbx],ecx
    0x2d5e333: test   ecx,ecx
    0x2d5e335: je     2d5e33c
    0x2d5e337: call   1f9b410 <GameCore::WorldBuilder::Manager::CloseSerializationDatabase()@plt>
    0x2d5e33c: lea    rdi,[rip+0xea987d]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e343: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e348: add    rsp,0x8
    0x2d5e34c: pop    rbx
    0x2d5e34d: pop    r14
    0x2d5e34f: ret
    */
    throw "TODO: reconstruct 0x2d5e2f0";
}
// XP2 pending 0x2d5e9f0
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::GetSerializationDatabase() {
    /* XP2 assembly
    0x2d5e9f0: push   rax
    0x2d5e9f1: lea    rdi,[rip+0xea91c8]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e9f8: call   1e9f380 <GameCore::WorldBuilder::SerializationDatabase::IsIntialized() const@plt>
    0x2d5e9fd: test   al,al
    0x2d5e9ff: je     2d5ea0e
    0x2d5ea01: lea    rdi,[rip+0xea91b8]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5ea08: pop    rax
    0x2d5ea09: jmp    1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5ea0e: xor    eax,eax
    0x2d5ea10: pop    rcx
    0x2d5ea11: ret
    */
    throw "TODO: reconstruct 0x2d5e9f0";
}
// XP2 pending 0x2d5e350
bool GameCore::WorldBuilder::Manager::ReadFromSerializationDatabase() {
    /* XP2 assembly
    0x2d5e350: push   rbp
    0x2d5e351: push   r15
    0x2d5e353: push   r14
    0x2d5e355: push   r13
    0x2d5e357: push   r12
    0x2d5e359: push   rbx
    0x2d5e35a: push   rax
    0x2d5e35b: mov    r14,rdi
    0x2d5e35e: lea    rdi,[rip+0xea985b]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e365: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e36a: mov    rbp,rax
    0x2d5e36d: test   rbp,rbp
    0x2d5e370: je     2d5e420
    0x2d5e376: mov    BYTE PTR [r14],0x1
    0x2d5e37a: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x2d5e37f: mov    r12,rax
    0x2d5e382: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x2d5e387: mov    rdi,r12
    0x2d5e38a: mov    rsi,rax
    0x2d5e38d: call   1e89310 <GameCore::Game::Initializer::InitializeGameInstance(GameCore::Game::Instance*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d5e392: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2d5e397: mov    esi,0x1
    0x2d5e39c: mov    rdi,rax
    0x2d5e39f: call   1f88d10 <GameCore::Map::Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool)@plt>
    0x2d5e3a4: mov    r15d,eax
    0x2d5e3a7: mov    rdi,r14
    0x2d5e3aa: mov    rsi,rbp
    0x2d5e3ad: call   1e2bbb0 <GameCore::WorldBuilder::Manager::ReadMetaData(Database::IDatabaseConnection1*)@plt>
    0x2d5e3b2: mov    rdi,rbp
    0x2d5e3b5: call   1f4df30 <GameCore::WorldBuilder::Player::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e3ba: mov    ebx,eax
    0x2d5e3bc: mov    rdi,rbp
    0x2d5e3bf: call   1f8c200 <GameCore::WorldBuilder::Map::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e3c4: mov    r13d,eax
    0x2d5e3c7: and    r13b,bl
    0x2d5e3ca: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d5e3cf: test   al,al
    0x2d5e3d1: jne    2d5e3db
    0x2d5e3d3: mov    rdi,r12
    0x2d5e3d6: call   1e31ad0 <GameCore::Game::Initializer::InitializeAISystems(GameCore::Game::Instance*)@plt>
    0x2d5e3db: mov    rdi,r12
    0x2d5e3de: call   1eaede0 <GameCore::Game::Initializer::InitializeVictoryConditions(GameCore::Game::Instance*)@plt>
    0x2d5e3e3: mov    rdi,rbp
    0x2d5e3e6: call   1e42440 <GameCore::WorldBuilder::City::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e3eb: and    r13b,al
    0x2d5e3ee: mov    rdi,rbp
    0x2d5e3f1: call   1e377d0 <GameCore::WorldBuilder::Unit::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e3f6: mov    r12d,eax
    0x2d5e3f9: mov    rdi,rbp
    0x2d5e3fc: call   1f2fc90 <GameCore::WorldBuilder::Mod::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e401: mov    ebx,eax
    0x2d5e403: and    bl,r12b
    0x2d5e406: and    bl,r13b
    0x2d5e409: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2d5e40e: movzx  esi,r15b
    0x2d5e412: mov    rdi,rax
    0x2d5e415: call   1f88d10 <GameCore::Map::Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool)@plt>
    0x2d5e41a: mov    BYTE PTR [r14],0x0
    0x2d5e41e: jmp    2d5e422
    0x2d5e420: mov    bl,0x1
    0x2d5e422: mov    eax,ebx
    0x2d5e424: add    rsp,0x8
    0x2d5e428: pop    rbx
    0x2d5e429: pop    r12
    0x2d5e42b: pop    r13
    0x2d5e42d: pop    r14
    0x2d5e42f: pop    r15
    0x2d5e431: pop    rbp
    0x2d5e432: ret
    */
    throw "TODO: reconstruct 0x2d5e350";
}
// XP2 pending 0x2d5e4f0
bool GameCore::WorldBuilder::Manager::ReadGameStateFromSerializationDatabase() {
    /* XP2 assembly
    0x2d5e4f0: push   rbp
    0x2d5e4f1: push   r15
    0x2d5e4f3: push   r14
    0x2d5e4f5: push   r13
    0x2d5e4f7: push   r12
    0x2d5e4f9: push   rbx
    0x2d5e4fa: push   rax
    0x2d5e4fb: mov    r14,rdi
    0x2d5e4fe: lea    rdi,[rip+0xea96bb]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e505: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e50a: mov    rbp,rax
    0x2d5e50d: test   rbp,rbp
    0x2d5e510: je     2d5e585
    0x2d5e512: mov    BYTE PTR [r14+0x1],0x1
    0x2d5e517: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2d5e51c: mov    esi,0x1
    0x2d5e521: mov    rdi,rax
    0x2d5e524: call   1f88d10 <GameCore::Map::Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool)@plt>
    0x2d5e529: mov    r13d,eax
    0x2d5e52c: mov    rdi,rbp
    0x2d5e52f: call   1f4e930 <GameCore::WorldBuilder::Player::Serializer::ReadGameStateAttributes(Database::IDatabaseConnection1*)@plt>
    0x2d5e534: mov    r15d,eax
    0x2d5e537: mov    rdi,rbp
    0x2d5e53a: call   1f8c200 <GameCore::WorldBuilder::Map::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e53f: mov    r12d,eax
    0x2d5e542: and    r12b,r15b
    0x2d5e545: mov    rdi,rbp
    0x2d5e548: call   1e42440 <GameCore::WorldBuilder::City::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e54d: mov    r15d,eax
    0x2d5e550: mov    rdi,rbp
    0x2d5e553: call   1e377d0 <GameCore::WorldBuilder::Unit::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e558: mov    ebx,eax
    0x2d5e55a: and    bl,r15b
    0x2d5e55d: and    bl,r12b
    0x2d5e560: mov    rdi,rbp
    0x2d5e563: call   1f2fc90 <GameCore::WorldBuilder::Mod::Serializer::Read(Database::IDatabaseConnection1*)@plt>
    0x2d5e568: mov    ebp,eax
    0x2d5e56a: and    bpl,bl
    0x2d5e56d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2d5e572: movzx  esi,r13b
    0x2d5e576: mov    rdi,rax
    0x2d5e579: call   1f88d10 <GameCore::Map::Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool)@plt>
    0x2d5e57e: mov    BYTE PTR [r14+0x1],0x0
    0x2d5e583: jmp    2d5e587
    0x2d5e585: xor    ebp,ebp
    0x2d5e587: mov    eax,ebp
    0x2d5e589: add    rsp,0x8
    0x2d5e58d: pop    rbx
    0x2d5e58e: pop    r12
    0x2d5e590: pop    r13
    0x2d5e592: pop    r14
    0x2d5e594: pop    r15
    0x2d5e596: pop    rbp
    0x2d5e597: ret
    */
    throw "TODO: reconstruct 0x2d5e4f0";
}
// XP2 pending 0x2d5e5a0
bool GameCore::WorldBuilder::Manager::ReadConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig) {
    /* XP2 assembly
    0x2d5e5a0: push   rbp
    0x2d5e5a1: push   r14
    0x2d5e5a3: push   rbx
    0x2d5e5a4: mov    r14,rsi
    0x2d5e5a7: lea    rdi,[rip+0xea9612]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e5ae: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e5b3: mov    rbx,rax
    0x2d5e5b6: test   rbx,rbx
    0x2d5e5b9: je     2d5e5d8
    0x2d5e5bb: mov    rdi,rbx
    0x2d5e5be: mov    rsi,r14
    0x2d5e5c1: call   1e27820 <GameCore::WorldBuilder::Player::Serializer::ReadConfiguration(Database::IDatabaseConnection1*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d5e5c6: mov    ebp,eax
    0x2d5e5c8: mov    rdi,rbx
    0x2d5e5cb: mov    rsi,r14
    0x2d5e5ce: call   1e6d670 <GameCore::WorldBuilder::Map::Serializer::ReadConfiguration(Database::IDatabaseConnection1*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d5e5d3: and    al,bpl
    0x2d5e5d6: jmp    2d5e5da
    0x2d5e5d8: xor    eax,eax
    0x2d5e5da: pop    rbx
    0x2d5e5db: pop    r14
    0x2d5e5dd: pop    rbp
    0x2d5e5de: ret
    */
    throw "TODO: reconstruct 0x2d5e5a0";
}
// XP2 pending 0x2d5e5e0
bool GameCore::WorldBuilder::Manager::ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig) {
    /* XP2 assembly
    0x2d5e5e0: push   rbp
    0x2d5e5e1: push   r14
    0x2d5e5e3: push   rbx
    0x2d5e5e4: mov    r14,rsi
    0x2d5e5e7: lea    rdi,[rip+0xea95d2]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e5ee: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e5f3: mov    rbx,rax
    0x2d5e5f6: test   rbx,rbx
    0x2d5e5f9: je     2d5e618
    0x2d5e5fb: mov    rdi,rbx
    0x2d5e5fe: mov    rsi,r14
    0x2d5e601: call   1e8f410 <GameCore::WorldBuilder::Player::Serializer::ReadRequiredConfiguration(Database::IDatabaseConnection1*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d5e606: mov    ebp,eax
    0x2d5e608: mov    rdi,rbx
    0x2d5e60b: mov    rsi,r14
    0x2d5e60e: call   1e53af0 <GameCore::WorldBuilder::Map::Serializer::ReadRequiredConfiguration(Database::IDatabaseConnection1*, GameCore::Configuration::Game::Instance&)@plt>
    0x2d5e613: and    al,bpl
    0x2d5e616: jmp    2d5e61a
    0x2d5e618: xor    eax,eax
    0x2d5e61a: pop    rbx
    0x2d5e61b: pop    r14
    0x2d5e61d: pop    rbp
    0x2d5e61e: ret
    */
    throw "TODO: reconstruct 0x2d5e5e0";
}
// XP2 pending 0x2d5e620
bool GameCore::WorldBuilder::Manager::ResolvePlayerRemapping(GameCore::Configuration::Game::Instance & kConfig) {
    /* XP2 assembly
    0x2d5e620: push   rbp
    0x2d5e621: push   r14
    0x2d5e623: push   rbx
    0x2d5e624: mov    r14,rsi
    0x2d5e627: call   1e66080 <GameCore::WorldBuilder::Player::Remapping::Manager::ClearList()@plt>
    0x2d5e62c: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2d5e631: mov    bl,0x1
    0x2d5e633: test   al,al
    0x2d5e635: jne    2d5e65f
    0x2d5e637: lea    rdi,[rip+0xea9582]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e63e: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e643: test   rax,rax
    0x2d5e646: je     2d5e65f
    0x2d5e648: mov    rdi,rax
    0x2d5e64b: call   1e91c30 <GameCore::WorldBuilder::Player::Remapping::Manager::ReadFromSerializationDatabase(Database::IDatabaseConnection1*)@plt>
    0x2d5e650: mov    ebp,eax
    0x2d5e652: mov    rdi,r14
    0x2d5e655: call   1fb7020 <GameCore::WorldBuilder::Player::Remapping::Manager::ResolveRemapping(GameCore::Configuration::Game::Instance const&)@plt>
    0x2d5e65a: mov    ebx,eax
    0x2d5e65c: and    bl,bpl
    0x2d5e65f: mov    eax,ebx
    0x2d5e661: pop    rbx
    0x2d5e662: pop    r14
    0x2d5e664: pop    rbp
    0x2d5e665: ret
    */
    throw "TODO: reconstruct 0x2d5e620";
}
// XP2 pending 0x2d5e960
bool GameCore::WorldBuilder::Manager::WriteToSerializationDatabase() {
    /* XP2 assembly
    0x2d5e960: push   rbp
    0x2d5e961: push   r15
    0x2d5e963: push   r14
    0x2d5e965: push   rbx
    0x2d5e966: push   rax
    0x2d5e967: mov    r14,rdi
    0x2d5e96a: lea    rdi,[rip+0xea924f]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e971: call   1ed33d0 <GameCore::WorldBuilder::SerializationDatabase::GetDatabaseConnection()@plt>
    0x2d5e976: mov    rbx,rax
    0x2d5e979: test   rbx,rbx
    0x2d5e97c: je     2d5e9d5
    0x2d5e97e: mov    rdi,r14
    0x2d5e981: mov    rsi,rbx
    0x2d5e984: call   1f54ea0 <GameCore::WorldBuilder::Manager::WriteMetaData(Database::IDatabaseConnection1*)@plt>
    0x2d5e989: mov    rdi,rbx
    0x2d5e98c: call   1e94120 <GameCore::WorldBuilder::Map::Serializer::Write(Database::IDatabaseConnection1*)@plt>
    0x2d5e991: mov    ebp,eax
    0x2d5e993: mov    rdi,r14
    0x2d5e996: call   1e9e370 <GameCore::WorldBuilder::Manager::IsAdvancedMode() const@plt>
    0x2d5e99b: test   al,al
    0x2d5e99d: je     2d5e9c3
    0x2d5e99f: mov    rdi,rbx
    0x2d5e9a2: call   1eab240 <GameCore::WorldBuilder::Player::Serializer::Write(Database::IDatabaseConnection1*)@plt>
    0x2d5e9a7: and    bpl,al
    0x2d5e9aa: mov    rdi,rbx
    0x2d5e9ad: call   1f37630 <GameCore::WorldBuilder::City::Serializer::Write(Database::IDatabaseConnection1*)@plt>
    0x2d5e9b2: mov    r15d,eax
    0x2d5e9b5: mov    rdi,rbx
    0x2d5e9b8: call   1f93df0 <GameCore::WorldBuilder::Unit::Serializer::Write(Database::IDatabaseConnection1*)@plt>
    0x2d5e9bd: and    al,r15b
    0x2d5e9c0: and    bpl,al
    0x2d5e9c3: movzx  esi,BYTE PTR [r14+0x2]
    0x2d5e9c8: mov    rdi,rbx
    0x2d5e9cb: call   1e74c60 <GameCore::WorldBuilder::Mod::Serializer::Write(Database::IDatabaseConnection1*, bool)@plt>
    0x2d5e9d0: and    al,bpl
    0x2d5e9d3: jmp    2d5e9d7
    0x2d5e9d5: mov    al,0x1
    0x2d5e9d7: add    rsp,0x8
    0x2d5e9db: pop    rbx
    0x2d5e9dc: pop    r14
    0x2d5e9de: pop    r15
    0x2d5e9e0: pop    rbp
    0x2d5e9e1: ret
    */
    throw "TODO: reconstruct 0x2d5e960";
}
// XP2 pending 0x2d5e2d0
void GameCore::WorldBuilder::Manager::CloseSerializationDatabase() {
    /* XP2 assembly
    0x2d5e2d0: push   rax
    0x2d5e2d1: lea    rdi,[rip+0xea98e8]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e2d8: call   1e9f380 <GameCore::WorldBuilder::SerializationDatabase::IsIntialized() const@plt>
    0x2d5e2dd: test   al,al
    0x2d5e2df: je     2d5e2ed
    0x2d5e2e1: lea    rdi,[rip+0xea98d8]        # 3c07bc0 <GameCore::WorldBuilder::ms_kSerializationDatabase>
    0x2d5e2e8: call   1f056a0 <GameCore::WorldBuilder::SerializationDatabase::Uninitialize()@plt>
    0x2d5e2ed: pop    rax
    0x2d5e2ee: ret
    */
    throw "TODO: reconstruct 0x2d5e2d0";
}
// XP2 pending 0x2d5ea20
void GameCore::WorldBuilder::Manager::PreSave() {
    /* XP2 assembly
    0x2d5ea20: push   rax
    0x2d5ea21: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5ea26: mov    rdi,rax
    0x2d5ea29: call   1ea6060 <GameCore::WorldBuilder::Rivers::FixupRiverFlow(GameCore::Map::Instance&)@plt>
    0x2d5ea2e: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5ea33: mov    rdi,rax
    0x2d5ea36: pop    rax
    0x2d5ea37: jmp    1f0fed0 <GameCore::WorldBuilder::Rivers::FixupRiverPlotOrdering(GameCore::Map::Instance&)@plt>
    */
    throw "TODO: reconstruct 0x2d5ea20";
}
// XP2 pending 0x2d5ea60
void GameCore::WorldBuilder::Manager::SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d5ea60: push   rbx
    0x2d5ea61: mov    ebx,esi
    0x2d5ea63: cmp    DWORD PTR [rdi+0x14],ebx
    0x2d5ea66: je     2d5ea89
    0x2d5ea68: mov    DWORD PTR [rdi+0x14],ebx
    0x2d5ea6b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d5ea70: cmp    ebx,0xffffffff
    0x2d5ea73: je     2d5ea7c
    0x2d5ea75: mov    rdi,rax
    0x2d5ea78: mov    esi,ebx
    0x2d5ea7a: jmp    2d5ea84
    0x2d5ea7c: mov    esi,0x3e8
    0x2d5ea81: mov    rdi,rax
    0x2d5ea84: call   1e93490 <GameCore::Player::Manager::SetLocalObserverTo(GameCore::PlayerTypes)@plt>
    0x2d5ea89: pop    rbx
    0x2d5ea8a: ret
    */
    throw "TODO: reconstruct 0x2d5ea60";
}
// XP2 pending 0x2d420b0
void GameCore::WorldBuilder::Manager::ClearVisibilityPreviewPlayer() {
    /* XP2 assembly
    0x2d420b0: mov    esi,0xffffffff
    0x2d420b5: jmp    1f54130 <GameCore::WorldBuilder::Manager::SetVisibilityPreviewPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2d420b0";
}
// XP2 pending 0x2d5ea90
void GameCore::WorldBuilder::Manager::OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed) {
    /* XP2 assembly
    0x2d5ea90: push   rbp
    0x2d5ea91: push   r14
    0x2d5ea93: push   rbx
    0x2d5ea94: mov    r14d,edx
    0x2d5ea97: mov    rbx,rdi
    0x2d5ea9a: cmp    DWORD PTR [rbx+0x14],esi
    0x2d5ea9d: jne    2d5eae0
    0x2d5ea9f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5eaa4: mov    rdi,rax
    0x2d5eaa7: call   1f71d70 <GameCore::Map::Instance::GetPlayerVisibility()@plt>
    0x2d5eaac: mov    rbp,rax
    0x2d5eaaf: mov    ebx,DWORD PTR [rbx+0x14]
    0x2d5eab2: mov    rdi,rbp
    0x2d5eab5: mov    esi,ebx
    0x2d5eab7: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d5eabc: mov    rdi,rax
    0x2d5eabf: mov    esi,r14d
    0x2d5eac2: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x2d5eac7: mov    r8d,0xff
    0x2d5eacd: mov    rdi,rbp
    0x2d5ead0: mov    esi,ebx
    0x2d5ead2: mov    edx,r14d
    0x2d5ead5: mov    ecx,eax
    0x2d5ead7: pop    rbx
    0x2d5ead8: pop    r14
    0x2d5eada: pop    rbp
    0x2d5eadb: jmp    1f476c0 <GameCore::Map::Player::Visibility::Manager::RefreshVisibility(GameCore::PlayerTypes, int, GameCore::RevealedState, GameCore::Map::Player::Visibility::VisibilityMask)@plt>
    0x2d5eae0: pop    rbx
    0x2d5eae1: pop    r14
    0x2d5eae3: pop    rbp
    0x2d5eae4: ret
    */
    throw "TODO: reconstruct 0x2d5ea90";
}
// XP2 pending 0x2d5e6f0
bool GameCore::WorldBuilder::Manager::GetBoolean(const char * pszValue) {
    /* XP2 assembly
    0x2d5e6f0: push   rbp
    0x2d5e6f1: push   rbx
    0x2d5e6f2: push   rax
    0x2d5e6f3: mov    rbx,rdi
    0x2d5e6f6: test   rbx,rbx
    0x2d5e6f9: je     2d5e724
    0x2d5e6fb: lea    rsi,[rip+0x13e838]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x2d5e702: mov    rdi,rbx
    0x2d5e705: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d5e70a: mov    bpl,0x1
    0x2d5e70d: test   eax,eax
    0x2d5e70f: je     2d5e726
    0x2d5e711: lea    rsi,[rip+0x14328e]        # 2ea19a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc276>
    0x2d5e718: mov    rdi,rbx
    0x2d5e71b: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d5e720: test   eax,eax
    0x2d5e722: je     2d5e726
    0x2d5e724: xor    ebp,ebp
    0x2d5e726: mov    eax,ebp
    0x2d5e728: add    rsp,0x8
    0x2d5e72c: pop    rbx
    0x2d5e72d: pop    rbp
    0x2d5e72e: ret
    */
    throw "TODO: reconstruct 0x2d5e6f0";
}
// XP2 pending 0x2d5e4e0
GameCore::WorldBuilder::Manager & GameCore::WorldBuilder::Manager::GetInstance() {
    /* XP2 assembly
    0x2d5e4e0: mov    rax,QWORD PTR [rip+0xea96f1]        # 3c07bd8 <GameCore::WorldBuilder::ms_pkInstance>
    0x2d5e4e7: ret
    */
    throw "TODO: reconstruct 0x2d5e4e0";
}
// XP2 pending 0x2d5e440
bool GameCore::WorldBuilder::Manager::ReadMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d5e440: push   r15
    0x2d5e442: push   r14
    0x2d5e444: push   rbx
    0x2d5e445: mov    r14,rdi
    0x2d5e448: mov    rcx,QWORD PTR [rsi]
    0x2d5e44b: lea    rax,[rip+0x22b6f2]        # 2f89b44 <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0x34>
    0x2d5e452: mov    edx,0xffffffff
    0x2d5e457: mov    rdi,rsi
    0x2d5e45a: mov    rsi,rax
    0x2d5e45d: call   QWORD PTR [rcx+0x18]
    0x2d5e460: mov    r15,rax
    0x2d5e463: test   r15,r15
    0x2d5e466: je     2d5e4b7
    0x2d5e468: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d5e470: mov    rax,QWORD PTR [r15]
    0x2d5e473: mov    rdi,r15
    0x2d5e476: call   QWORD PTR [rax+0x20]
    0x2d5e479: test   al,al
    0x2d5e47b: je     2d5e4af
    0x2d5e47d: mov    rax,QWORD PTR [r15]
    0x2d5e480: xor    esi,esi
    0x2d5e482: mov    rdi,r15
    0x2d5e485: call   QWORD PTR [rax+0xe8]
    0x2d5e48b: mov    rbx,rax
    0x2d5e48e: mov    rax,QWORD PTR [r15]
    0x2d5e491: mov    esi,0x1
    0x2d5e496: mov    rdi,r15
    0x2d5e499: call   QWORD PTR [rax+0xe8]
    0x2d5e49f: mov    rdi,r14
    0x2d5e4a2: mov    rsi,rbx
    0x2d5e4a5: mov    rdx,rax
    0x2d5e4a8: call   1f67180 <GameCore::WorldBuilder::Manager::ApplyMetaDataAttribute(char const*, char const*)@plt>
    0x2d5e4ad: jmp    2d5e470
    0x2d5e4af: mov    rdi,r15
    0x2d5e4b2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5e4b7: mov    al,0x1
    0x2d5e4b9: pop    rbx
    0x2d5e4ba: pop    r14
    0x2d5e4bc: pop    r15
    0x2d5e4be: ret
    0x2d5e4bf: mov    rbx,rax
    0x2d5e4c2: mov    rdi,r15
    0x2d5e4c5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5e4ca: mov    rdi,rbx
    0x2d5e4cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5e440";
}
// XP2 pending 0x2d5e730
bool GameCore::WorldBuilder::Manager::WriteMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d5e730: push   r15
    0x2d5e732: push   r14
    0x2d5e734: push   r12
    0x2d5e736: push   rbx
    0x2d5e737: sub    rsp,0x98
    0x2d5e73e: mov    r14,rdi
    0x2d5e741: mov    rcx,QWORD PTR [rsi]
    0x2d5e744: lea    rax,[rip+0x22b41a]        # 2f89b65 <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0x55>
    0x2d5e74b: mov    edx,0xffffffff
    0x2d5e750: mov    rdi,rsi
    0x2d5e753: mov    rsi,rax
    0x2d5e756: call   QWORD PTR [rcx+0x18]
    0x2d5e759: mov    rbx,rax
    0x2d5e75c: test   rbx,rbx
    0x2d5e75f: je     2d5e918
    0x2d5e765: lea    r15,[r14+0x4]
    0x2d5e769: mov    rdi,r15
    0x2d5e76c: call   1f0b8a0 <Platform::IsEmptyGUID(Types::guid_t const&)@plt>
    0x2d5e771: test   al,al
    0x2d5e773: jne    2d5e81f
    0x2d5e779: lea    rdi,[rsp+0x8]
    0x2d5e77e: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2d5e783: mov    rdi,rsp
    0x2d5e786: lea    rsi,[rsp+0x8]
    0x2d5e78b: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d5e790: mov    rdi,rsp
    0x2d5e793: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d5e798: mov    r12,rax
    0x2d5e79b: lea    rdi,[rsp+0x8]
    0x2d5e7a0: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d5e7a5: mov    ecx,0x1
    0x2d5e7aa: mov    rdi,r12
    0x2d5e7ad: mov    esi,eax
    0x2d5e7af: mov    rdx,r15
    0x2d5e7b2: call   1f0b080 <Platform::GUIDToString(char*, unsigned int, Types::guid_t const&, bool)@plt>
    0x2d5e7b7: mov    rdi,rsp
    0x2d5e7ba: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d5e7bf: mov    rax,QWORD PTR [rbx]
    0x2d5e7c2: lea    rdx,[rip+0x22940e]        # 2f87bd7 <GameSummaryRepository_CurrentVersion+0x567>
    0x2d5e7c9: mov    esi,0x1
    0x2d5e7ce: mov    ecx,0xffffffff
    0x2d5e7d3: mov    rdi,rbx
    0x2d5e7d6: call   QWORD PTR [rax+0x90]
    0x2d5e7dc: mov    rax,QWORD PTR [rbx]
    0x2d5e7df: mov    r15,QWORD PTR [rax+0x90]
    0x2d5e7e6: lea    rdi,[rsp+0x8]
    0x2d5e7eb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d5e7f0: mov    esi,0x2
    0x2d5e7f5: mov    ecx,0xffffffff
    0x2d5e7fa: mov    rdi,rbx
    0x2d5e7fd: mov    rdx,rax
    0x2d5e800: call   r15
    0x2d5e803: mov    rax,QWORD PTR [rbx]
    0x2d5e806: mov    rdi,rbx
    0x2d5e809: call   QWORD PTR [rax+0x10]
    0x2d5e80c: mov    rax,QWORD PTR [rbx]
    0x2d5e80f: mov    rdi,rbx
    0x2d5e812: call   QWORD PTR [rax+0x38]
    0x2d5e815: lea    rdi,[rsp+0x8]
    0x2d5e81a: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d5e81f: mov    rax,QWORD PTR [rbx]
    0x2d5e822: lea    rdx,[rip+0x2292f4]        # 2f87b1d <GameSummaryRepository_CurrentVersion+0x4ad>
    0x2d5e829: mov    esi,0x1
    0x2d5e82e: mov    ecx,0xffffffff
    0x2d5e833: mov    rdi,rbx
    0x2d5e836: call   QWORD PTR [rax+0x90]
    0x2d5e83c: mov    rax,QWORD PTR [rbx]
    0x2d5e83f: movzx  edx,BYTE PTR [r14+0x2]
    0x2d5e844: mov    esi,0x2
    0x2d5e849: mov    rdi,rbx
    0x2d5e84c: call   QWORD PTR [rax+0x68]
    0x2d5e84f: mov    rax,QWORD PTR [rbx]
    0x2d5e852: mov    rdi,rbx
    0x2d5e855: call   QWORD PTR [rax+0x10]
    0x2d5e858: mov    rax,QWORD PTR [rbx]
    0x2d5e85b: mov    rdi,rbx
    0x2d5e85e: call   QWORD PTR [rax+0x38]
    0x2d5e861: mov    rdi,r14
    0x2d5e864: call   1e9e370 <GameCore::WorldBuilder::Manager::IsAdvancedMode() const@plt>
    0x2d5e869: test   al,al
    0x2d5e86b: jne    2d5e8af
    0x2d5e86d: mov    rax,QWORD PTR [rbx]
    0x2d5e870: lea    rdx,[rip+0x22b31e]        # 2f89b95 <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0x85>
    0x2d5e877: mov    esi,0x1
    0x2d5e87c: mov    ecx,0xffffffff
    0x2d5e881: mov    rdi,rbx
    0x2d5e884: call   QWORD PTR [rax+0x90]
    0x2d5e88a: mov    rax,QWORD PTR [rbx]
    0x2d5e88d: mov    esi,0x2
    0x2d5e892: mov    edx,0x1
    0x2d5e897: mov    rdi,rbx
    0x2d5e89a: call   QWORD PTR [rax+0x68]
    0x2d5e89d: mov    rax,QWORD PTR [rbx]
    0x2d5e8a0: mov    rdi,rbx
    0x2d5e8a3: call   QWORD PTR [rax+0x10]
    0x2d5e8a6: mov    rax,QWORD PTR [rbx]
    0x2d5e8a9: mov    rdi,rbx
    0x2d5e8ac: call   QWORD PTR [rax+0x38]
    0x2d5e8af: xor    edi,edi
    0x2d5e8b1: call   1f6cd70 <time@plt>
    0x2d5e8b6: mov    QWORD PTR [rsp+0x8],rax
    0x2d5e8bb: lea    rdi,[rsp+0x8]
    0x2d5e8c0: call   1f43990 <gmtime@plt>
    0x2d5e8c5: mov    rdi,rax
    0x2d5e8c8: call   1e20de0 <mktime@plt>
    0x2d5e8cd: mov    r14,rax
    0x2d5e8d0: mov    rax,QWORD PTR [rbx]
    0x2d5e8d3: lea    rdx,[rip+0x22b2c3]        # 2f89b9d <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0x8d>
    0x2d5e8da: mov    esi,0x1
    0x2d5e8df: mov    ecx,0xffffffff
    0x2d5e8e4: mov    rdi,rbx
    0x2d5e8e7: call   QWORD PTR [rax+0x90]
    0x2d5e8ed: mov    rax,QWORD PTR [rbx]
    0x2d5e8f0: mov    esi,0x2
    0x2d5e8f5: mov    rdi,rbx
    0x2d5e8f8: mov    rdx,r14
    0x2d5e8fb: call   QWORD PTR [rax+0x70]
    0x2d5e8fe: mov    rax,QWORD PTR [rbx]
    0x2d5e901: mov    rdi,rbx
    0x2d5e904: call   QWORD PTR [rax+0x10]
    0x2d5e907: mov    rax,QWORD PTR [rbx]
    0x2d5e90a: mov    rdi,rbx
    0x2d5e90d: call   QWORD PTR [rax+0x38]
    0x2d5e910: mov    rdi,rbx
    0x2d5e913: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5e918: mov    al,0x1
    0x2d5e91a: add    rsp,0x98
    0x2d5e921: pop    rbx
    0x2d5e922: pop    r12
    0x2d5e924: pop    r14
    0x2d5e926: pop    r15
    0x2d5e928: ret
    0x2d5e929: mov    r14,rax
    0x2d5e92c: mov    rdi,rsp
    0x2d5e92f: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d5e934: jmp    2d5e93b
    0x2d5e936: jmp    2d5e949
    0x2d5e938: mov    r14,rax
    0x2d5e93b: lea    rdi,[rsp+0x8]
    0x2d5e940: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d5e945: jmp    2d5e94c
    0x2d5e947: jmp    2d5e949
    0x2d5e949: mov    r14,rax
    0x2d5e94c: mov    rdi,rbx
    0x2d5e94f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d5e954: mov    rdi,r14
    0x2d5e957: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5e730";
}
// XP2 pending 0x2d5e670
bool GameCore::WorldBuilder::Manager::ApplyMetaDataAttribute(const char * pszName, const char * pszValue) {
    /* XP2 assembly
    0x2d5e670: push   r15
    0x2d5e672: push   r14
    0x2d5e674: push   rbx
    0x2d5e675: sub    rsp,0x10
    0x2d5e679: mov    r15,rdx
    0x2d5e67c: mov    rbx,rsi
    0x2d5e67f: mov    r14,rdi
    0x2d5e682: lea    rsi,[rip+0x229494]        # 2f87b1d <GameSummaryRepository_CurrentVersion+0x4ad>
    0x2d5e689: mov    rdi,rbx
    0x2d5e68c: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d5e691: test   eax,eax
    0x2d5e693: je     2d5e6c4
    0x2d5e695: lea    rsi,[rip+0x22953b]        # 2f87bd7 <GameSummaryRepository_CurrentVersion+0x567>
    0x2d5e69c: mov    rdi,rbx
    0x2d5e69f: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d5e6a4: test   eax,eax
    0x2d5e6a6: jne    2d5e6d7
    0x2d5e6a8: mov    rdi,rsp
    0x2d5e6ab: mov    rsi,r15
    0x2d5e6ae: call   1ed1e80 <Platform::StringToGUID(Types::guid_t*, char const*)@plt>
    0x2d5e6b3: test   al,al
    0x2d5e6b5: je     2d5e6d7
    0x2d5e6b7: mov    rsi,rsp
    0x2d5e6ba: mov    rdi,r14
    0x2d5e6bd: call   1f7e1a0 <GameCore::WorldBuilder::Manager::SetID(Types::guid_t&)@plt>
    0x2d5e6c2: jmp    2d5e6d7
    0x2d5e6c4: mov    rdi,r15
    0x2d5e6c7: call   1eb5b00 <GameCore::WorldBuilder::Manager::GetBoolean(char const*)@plt>
    0x2d5e6cc: movzx  esi,al
    0x2d5e6cf: mov    rdi,r14
    0x2d5e6d2: call   1fb9648 <GameCore::WorldBuilder::Manager::SetMod(bool)@plt>
    0x2d5e6d7: mov    al,0x1
    0x2d5e6d9: add    rsp,0x10
    0x2d5e6dd: pop    rbx
    0x2d5e6de: pop    r14
    0x2d5e6e0: pop    r15
    0x2d5e6e2: ret
    */
    throw "TODO: reconstruct 0x2d5e670";
}
#endif // XP2 scaffold
