
#if 0 // XP2 scaffold
// GameCore::Cache::Context::Instance
// XP2 pending 0x27220b0
GameCore::Cache::Context::Instance::Instance() {
    /* XP2 assembly
    0x27220b0: mov    rax,QWORD PTR [rip+0x13efb39]        # 3b11bf0 <vtable for GameCore::Cache::Context::Instance+0x5d038>
    0x27220b7: add    rax,0x10
    0x27220bb: mov    QWORD PTR [rdi],rax
    0x27220be: mov    QWORD PTR [rdi+0x8],0x0
    0x27220c6: mov    QWORD PTR [rip+0x14dfbc3],rdi        # 3c01c90 <GameCore::Cache::Context::ms_pkInstance>
    0x27220cd: ret
    */
    throw "TODO: reconstruct 0x27220b0";
}
// XP2 pending 0x27220d0
GameCore::Cache::Context::Instance::~Instance() {
    /* XP2 assembly
    0x27220d0: push   rax
    0x27220d1: mov    rax,QWORD PTR [rip+0x13efb18]        # 3b11bf0 <vtable for GameCore::Cache::Context::Instance+0x5d038>
    0x27220d8: add    rax,0x10
    0x27220dc: mov    QWORD PTR [rdi],rax
    0x27220df: call   1e5eb50 <GameCore::Cache::Context::Instance::Uninitialize()@plt>
    0x27220e4: mov    QWORD PTR [rip+0x14dfba1],0x0        # 3c01c90 <GameCore::Cache::Context::ms_pkInstance>
    0x27220ef: pop    rax
    0x27220f0: ret
    0x27220f1: mov    rdi,rax
    0x27220f4: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x27220d0";
}
// XP2 pending 0x2722100
GameCore::Cache::Context::Instance::~Instance() {
    /* XP2 assembly
    0x2722100: push   rbx
    0x2722101: mov    rbx,rdi
    0x2722104: call   1e44320 <GameCore::Cache::Context::Instance::~Instance()@plt>
    0x2722109: mov    rdi,rbx
    0x272210c: pop    rbx
    0x272210d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2722100";
}
// XP2 pending 0x2722120
void GameCore::Cache::Context::Instance::Initialize(const GameCore::Context::Instance * pkContext) {
    /* XP2 assembly
    0x2722120: push   rbx
    0x2722121: mov    rbx,rdi
    0x2722124: cmp    QWORD PTR [rbx+0x8],0x0
    0x2722129: je     272212d
    0x272212b: pop    rbx
    0x272212c: ret
    0x272212d: mov    rax,QWORD PTR [rbx]
    0x2722130: mov    rdi,rbx
    0x2722133: call   QWORD PTR [rax+0xc0]
    0x2722139: mov    QWORD PTR [rbx+0x8],rax
    0x272213d: mov    rcx,QWORD PTR [rax]
    0x2722140: mov    rdi,rax
    0x2722143: call   QWORD PTR [rcx+0x20]
    0x2722146: mov    rdi,QWORD PTR [rbx+0x8]
    0x272214a: mov    rax,QWORD PTR [rdi]
    0x272214d: pop    rbx
    0x272214e: jmp    QWORD PTR [rax+0x28]
    */
    throw "TODO: reconstruct 0x2722120";
}
// XP2 pending 0x2722160
void GameCore::Cache::Context::Instance::Uninitialize() {
    /* XP2 assembly
    0x2722160: push   rbx
    0x2722161: mov    rbx,rdi
    0x2722164: mov    rdi,QWORD PTR [rbx+0x8]
    0x2722168: test   rdi,rdi
    0x272216b: je     2722189
    0x272216d: call   1e10330 <GameCore::Cache::Game::Instance::Uninitialize()@plt>
    0x2722172: mov    rdi,QWORD PTR [rbx+0x8]
    0x2722176: test   rdi,rdi
    0x2722179: je     2722181
    0x272217b: mov    rax,QWORD PTR [rdi]
    0x272217e: call   QWORD PTR [rax+0x8]
    0x2722181: mov    QWORD PTR [rbx+0x8],0x0
    0x2722189: pop    rbx
    0x272218a: ret
    */
    throw "TODO: reconstruct 0x2722160";
}
// XP2 pending 0x2722190
bool GameCore::Cache::Context::Instance::IsInitialized() const {
    /* XP2 assembly
    0x2722190: cmp    QWORD PTR [rdi+0x8],0x0
    0x2722195: setne  al
    0x2722198: ret
    */
    throw "TODO: reconstruct 0x2722190";
}
// XP2 pending 0x27221a0
void GameCore::Cache::Context::Instance::Update(const GameCore::Context::Instance * pkContext, bool bSyncCheck) {
    /* XP2 assembly
    0x27221a0: push   rbp
    0x27221a1: push   rbx
    0x27221a2: push   rax
    0x27221a3: mov    ebp,edx
    0x27221a5: mov    rbx,QWORD PTR [rdi+0x8]
    0x27221a9: mov    rdi,rsi
    0x27221ac: call   1eac550 <GameCore::Context::Instance::GetGame() const@plt>
    0x27221b1: mov    edx,0x1
    0x27221b6: mov    rdi,rbx
    0x27221b9: mov    rsi,rax
    0x27221bc: mov    ecx,ebp
    0x27221be: add    rsp,0x8
    0x27221c2: pop    rbx
    0x27221c3: pop    rbp
    0x27221c4: jmp    1f99730 <GameCore::Cache::Game::Instance::Update(GameCore::Game::Instance const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27221a0";
}
// XP2 pending 0x27221d0
const GameCore::Cache::Game::Instance & GameCore::Cache::Context::Instance::GetGame() const {
    /* XP2 assembly
    0x27221d0: mov    rax,QWORD PTR [rdi+0x8]
    0x27221d4: ret
    */
    throw "TODO: reconstruct 0x27221d0";
}
// XP2 pending 0x27221e0
const GameCore::Cache::Map::Instance & GameCore::Cache::Context::Instance::GetMap() const {
    /* XP2 assembly
    0x27221e0: push   rax
    0x27221e1: mov    rax,QWORD PTR [rdi]
    0x27221e4: call   QWORD PTR [rax+0x30]
    0x27221e7: mov    rdi,rax
    0x27221ea: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x27221ef: pop    rcx
    0x27221f0: ret
    */
    throw "TODO: reconstruct 0x27221e0";
}
// XP2 pending 0x2722200
const GameCore::Cache::Player::Instance & GameCore::Cache::Context::Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2722200: push   rbx
    0x2722201: mov    ebx,esi
    0x2722203: mov    rax,QWORD PTR [rdi]
    0x2722206: call   QWORD PTR [rax+0x30]
    0x2722209: mov    rdi,rax
    0x272220c: mov    esi,ebx
    0x272220e: call   1e156e0 <GameCore::Cache::Game::Instance::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x2722213: pop    rbx
    0x2722214: ret
    */
    throw "TODO: reconstruct 0x2722200";
}
// XP2 pending 0x2722220
const GameCore::Cache::Player::Instance * GameCore::Cache::Context::Instance::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2722220: push   rbp
    0x2722221: push   rbx
    0x2722222: push   rax
    0x2722223: mov    ebp,esi
    0x2722225: mov    rbx,rdi
    0x2722228: mov    rax,QWORD PTR [rbx]
    0x272222b: call   QWORD PTR [rax+0x20]
    0x272222e: test   al,al
    0x2722230: je     2722253
    0x2722232: mov    rax,QWORD PTR [rbx]
    0x2722235: mov    rdi,rbx
    0x2722238: call   QWORD PTR [rax+0x30]
    0x272223b: mov    rdi,rax
    0x272223e: call   1ea8ef0 <GameCore::Cache::Game::Instance::GetPlayerManager() const@plt>
    0x2722243: mov    rdi,rax
    0x2722246: mov    esi,ebp
    0x2722248: add    rsp,0x8
    0x272224c: pop    rbx
    0x272224d: pop    rbp
    0x272224e: jmp    1e516c0 <GameCore::Cache::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2722253: xor    eax,eax
    0x2722255: add    rsp,0x8
    0x2722259: pop    rbx
    0x272225a: pop    rbp
    0x272225b: ret
    */
    throw "TODO: reconstruct 0x2722220";
}
// XP2 pending 0x27222a0
const GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Context::Instance::GetLocalPlayerVisibility() const {
    /* XP2 assembly
    0x27222a0: push   rbp
    0x27222a1: push   rbx
    0x27222a2: push   rax
    0x27222a3: mov    rbx,rdi
    0x27222a6: mov    rax,QWORD PTR [rbx]
    0x27222a9: call   QWORD PTR [rax+0x70]
    0x27222ac: mov    ebp,eax
    0x27222ae: cmp    ebp,0xffffffff
    0x27222b1: jne    27222be
    0x27222b3: mov    rax,QWORD PTR [rbx]
    0x27222b6: mov    rdi,rbx
    0x27222b9: call   QWORD PTR [rax+0x78]
    0x27222bc: mov    ebp,eax
    0x27222be: mov    rax,QWORD PTR [rbx]
    0x27222c1: mov    rdi,rbx
    0x27222c4: call   QWORD PTR [rax+0x30]
    0x27222c7: mov    rdi,rax
    0x27222ca: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x27222cf: mov    rdi,rax
    0x27222d2: mov    esi,ebp
    0x27222d4: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x27222d9: add    rsp,0x8
    0x27222dd: pop    rbx
    0x27222de: pop    rbp
    0x27222df: ret
    */
    throw "TODO: reconstruct 0x27222a0";
}
// XP2 pending 0x27222e0
const GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Context::Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27222e0: push   rbx
    0x27222e1: mov    ebx,esi
    0x27222e3: mov    rax,QWORD PTR [rdi]
    0x27222e6: call   QWORD PTR [rax+0x30]
    0x27222e9: mov    rdi,rax
    0x27222ec: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x27222f1: mov    rdi,rax
    0x27222f4: mov    esi,ebx
    0x27222f6: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x27222fb: pop    rbx
    0x27222fc: ret
    */
    throw "TODO: reconstruct 0x27222e0";
}
// XP2 pending 0x2722300
const GameCore::Cache::Map::Player::Visibility::Manager & GameCore::Cache::Context::Instance::GetPlayerVisibility() const {
    /* XP2 assembly
    0x2722300: push   rax
    0x2722301: mov    rax,QWORD PTR [rdi]
    0x2722304: call   QWORD PTR [rax+0x30]
    0x2722307: mov    rdi,rax
    0x272230a: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x272230f: mov    rdi,rax
    0x2722312: call   1eaea10 <GameCore::Cache::Map::Instance::GetPlayerVisibility() const@plt>
    0x2722317: pop    rcx
    0x2722318: ret
    */
    throw "TODO: reconstruct 0x2722300";
}
// XP2 pending 0x2722260
const GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Context::Instance::GetLocalObserverVisibility() const {
    /* XP2 assembly
    0x2722260: push   r14
    0x2722262: push   rbx
    0x2722263: push   rax
    0x2722264: mov    rbx,rdi
    0x2722267: mov    rax,QWORD PTR [rbx]
    0x272226a: call   QWORD PTR [rax+0x30]
    0x272226d: mov    rdi,rax
    0x2722270: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x2722275: mov    r14,rax
    0x2722278: mov    rax,QWORD PTR [rbx]
    0x272227b: mov    rdi,rbx
    0x272227e: call   QWORD PTR [rax+0x78]
    0x2722281: mov    rdi,r14
    0x2722284: mov    esi,eax
    0x2722286: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x272228b: add    rsp,0x8
    0x272228f: pop    rbx
    0x2722290: pop    r14
    0x2722292: ret
    */
    throw "TODO: reconstruct 0x2722260";
}
// XP2 pending 0x2722320
GameCore::PlayerTypes GameCore::Cache::Context::Instance::GetLocalPlayer() const {
    /* XP2 assembly
    0x2722320: push   rbx
    0x2722321: mov    rbx,rdi
    0x2722324: mov    rax,QWORD PTR [rbx]
    0x2722327: call   QWORD PTR [rax+0x20]
    0x272232a: test   al,al
    0x272232c: je     2722340
    0x272232e: mov    rax,QWORD PTR [rbx]
    0x2722331: mov    rdi,rbx
    0x2722334: call   QWORD PTR [rax+0x30]
    0x2722337: mov    rdi,rax
    0x272233a: pop    rbx
    0x272233b: jmp    1fb8998 <GameCore::Cache::Game::Instance::GetLocalPlayer() const@plt>
    0x2722340: mov    eax,0xffffffff
    0x2722345: pop    rbx
    0x2722346: ret
    */
    throw "TODO: reconstruct 0x2722320";
}
// XP2 pending 0x2722350
GameCore::PlayerTypes GameCore::Cache::Context::Instance::GetLocalObserver() const {
    /* XP2 assembly
    0x2722350: push   rbx
    0x2722351: mov    rbx,rdi
    0x2722354: mov    rax,QWORD PTR [rbx]
    0x2722357: call   QWORD PTR [rax+0x20]
    0x272235a: test   al,al
    0x272235c: je     2722370
    0x272235e: mov    rax,QWORD PTR [rbx]
    0x2722361: mov    rdi,rbx
    0x2722364: call   QWORD PTR [rax+0x30]
    0x2722367: mov    rdi,rax
    0x272236a: pop    rbx
    0x272236b: jmp    1fb87e0 <GameCore::Cache::Game::Instance::GetLocalObserver() const@plt>
    0x2722370: mov    eax,0xffffffff
    0x2722375: pop    rbx
    0x2722376: ret
    */
    throw "TODO: reconstruct 0x2722350";
}
// XP2 pending 0x2722380
bool GameCore::Cache::Context::Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2722380: push   rbp
    0x2722381: push   rbx
    0x2722382: push   rax
    0x2722383: mov    ebp,esi
    0x2722385: mov    rbx,rdi
    0x2722388: mov    rax,QWORD PTR [rbx]
    0x272238b: call   QWORD PTR [rax+0x20]
    0x272238e: test   al,al
    0x2722390: je     27223ab
    0x2722392: mov    rax,QWORD PTR [rbx]
    0x2722395: mov    rdi,rbx
    0x2722398: call   QWORD PTR [rax+0x30]
    0x272239b: mov    rdi,rax
    0x272239e: mov    esi,ebp
    0x27223a0: add    rsp,0x8
    0x27223a4: pop    rbx
    0x27223a5: pop    rbp
    0x27223a6: jmp    1fb8f98 <GameCore::Cache::Game::Instance::ObserverCanSeePlayer(GameCore::PlayerTypes) const@plt>
    0x27223ab: xor    eax,eax
    0x27223ad: add    rsp,0x8
    0x27223b1: pop    rbx
    0x27223b2: pop    rbp
    0x27223b3: ret
    */
    throw "TODO: reconstruct 0x2722380";
}
// XP2 pending 0x27223c0
GameCore::Cache::Game::Instance & GameCore::Cache::Context::Instance::EditGame() {
    /* XP2 assembly
    0x27223c0: mov    rax,QWORD PTR [rdi+0x8]
    0x27223c4: ret
    */
    throw "TODO: reconstruct 0x27223c0";
}
// XP2 pending 0x27223d0
GameCore::Cache::Map::Instance & GameCore::Cache::Context::Instance::EditMap() {
    /* XP2 assembly
    0x27223d0: push   rax
    0x27223d1: mov    rax,QWORD PTR [rdi]
    0x27223d4: call   QWORD PTR [rax+0x88]
    0x27223da: mov    rdi,rax
    0x27223dd: call   1f07790 <GameCore::Cache::Game::Instance::EditMap()@plt>
    0x27223e2: pop    rcx
    0x27223e3: ret
    */
    throw "TODO: reconstruct 0x27223d0";
}
// XP2 pending 0x27223f0
GameCore::Cache::Player::Instance & GameCore::Cache::Context::Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27223f0: push   rbx
    0x27223f1: mov    ebx,esi
    0x27223f3: mov    rax,QWORD PTR [rdi]
    0x27223f6: call   QWORD PTR [rax+0x88]
    0x27223fc: mov    rdi,rax
    0x27223ff: mov    esi,ebx
    0x2722401: call   1f0e6e0 <GameCore::Cache::Game::Instance::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2722406: pop    rbx
    0x2722407: ret
    */
    throw "TODO: reconstruct 0x27223f0";
}
// XP2 pending 0x2722410
GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Context::Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722410: push   rbx
    0x2722411: mov    ebx,esi
    0x2722413: mov    rax,QWORD PTR [rdi]
    0x2722416: call   QWORD PTR [rax+0x88]
    0x272241c: mov    rdi,rax
    0x272241f: call   1f07790 <GameCore::Cache::Game::Instance::EditMap()@plt>
    0x2722424: mov    rdi,rax
    0x2722427: mov    esi,ebx
    0x2722429: call   1eb8000 <GameCore::Cache::Map::Instance::EditPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x272242e: pop    rbx
    0x272242f: ret
    */
    throw "TODO: reconstruct 0x2722410";
}
// XP2 pending 0x2722430
GameCore::Cache::Map::Player::Visibility::Manager & GameCore::Cache::Context::Instance::EditPlayerVisibility() {
    /* XP2 assembly
    0x2722430: push   rax
    0x2722431: mov    rax,QWORD PTR [rdi]
    0x2722434: call   QWORD PTR [rax+0x88]
    0x272243a: mov    rdi,rax
    0x272243d: call   1f07790 <GameCore::Cache::Game::Instance::EditMap()@plt>
    0x2722442: mov    rdi,rax
    0x2722445: call   1eff130 <GameCore::Cache::Map::Instance::EditPlayerVisibility()@plt>
    0x272244a: pop    rcx
    0x272244b: ret
    */
    throw "TODO: reconstruct 0x2722430";
}
// XP2 pending 0x2722450
void GameCore::Cache::Context::Instance::UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren) {
    /* XP2 assembly
    0x2722450: push   rbp
    0x2722451: push   r15
    0x2722453: push   r14
    0x2722455: push   r12
    0x2722457: push   rbx
    0x2722458: mov    r14d,edx
    0x272245b: mov    rbx,rsi
    0x272245e: mov    rbp,rdi
    0x2722461: mov    rdi,rbx
    0x2722464: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2722469: cmp    eax,0x4
    0x272246c: jne    272249c
    0x272246e: mov    rax,QWORD PTR [rbp+0x0]
    0x2722472: mov    rdi,rbp
    0x2722475: call   QWORD PTR [rax+0x88]
    0x272247b: mov    rbx,rax
    0x272247e: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2722483: movzx  edx,r14b
    0x2722487: xor    ecx,ecx
    0x2722489: mov    rdi,rbx
    0x272248c: mov    rsi,rax
    0x272248f: pop    rbx
    0x2722490: pop    r12
    0x2722492: pop    r14
    0x2722494: pop    r15
    0x2722496: pop    rbp
    0x2722497: jmp    1f99730 <GameCore::Cache::Game::Instance::Update(GameCore::Game::Instance const*, bool, bool)@plt>
    0x272249c: mov    rdi,rbx
    0x272249f: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x27224a4: cmp    eax,0x49
    0x27224a7: jne    27224e7
    0x27224a9: mov    rax,QWORD PTR [rbp+0x0]
    0x27224ad: mov    rdi,rbp
    0x27224b0: call   QWORD PTR [rax+0x88]
    0x27224b6: mov    rdi,rax
    0x27224b9: call   1f12090 <GameCore::Cache::Game::Instance::EditPlayerManager()@plt>
    0x27224be: mov    rbx,rax
    0x27224c1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x27224c6: mov    rdi,rax
    0x27224c9: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x27224ce: movzx  edx,r14b
    0x27224d2: xor    ecx,ecx
    0x27224d4: mov    rdi,rbx
    0x27224d7: mov    rsi,rax
    0x27224da: pop    rbx
    0x27224db: pop    r12
    0x27224dd: pop    r14
    0x27224df: pop    r15
    0x27224e1: pop    rbp
    0x27224e2: jmp    1e94080 <GameCore::Cache::Player::Manager::Update(GameCore::Player::Manager const*, bool, bool)@plt>
    0x27224e7: mov    rdi,rbx
    0x27224ea: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x27224ef: cmp    eax,0x25
    0x27224f2: jne    27225bb
    0x27224f8: mov    rdi,rbx
    0x27224fb: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2722500: mov    r12d,eax
    0x2722503: mov    rax,QWORD PTR [rbp+0x0]
    0x2722507: mov    rdi,rbp
    0x272250a: call   QWORD PTR [rax+0xa8]
    0x2722510: mov    r15,rax
    0x2722513: cmp    r12d,0xffffffff
    0x2722517: je     27225c4
    0x272251d: mov    rdi,rbx
    0x2722520: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2722525: mov    rdi,r15
    0x2722528: mov    esi,eax
    0x272252a: call   1e9cb10 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x272252f: test   al,al
    0x2722531: je     27225bb
    0x2722537: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x272253c: mov    rdi,rax
    0x272253f: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2722544: mov    r15,rax
    0x2722547: mov    rdi,rbx
    0x272254a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x272254f: mov    rdi,r15
    0x2722552: mov    esi,eax
    0x2722554: call   1ea8270 <GameCore::Map::Player::Visibility::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2722559: test   al,al
    0x272255b: je     27225bb
    0x272255d: mov    rax,QWORD PTR [rbp+0x0]
    0x2722561: mov    rdi,rbp
    0x2722564: call   QWORD PTR [rax+0xa8]
    0x272256a: mov    rbp,rax
    0x272256d: mov    rdi,rbx
    0x2722570: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2722575: mov    rdi,rbp
    0x2722578: mov    esi,eax
    0x272257a: call   1ef8320 <GameCore::Cache::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    0x272257f: mov    r15,rax
    0x2722582: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2722587: mov    rdi,rax
    0x272258a: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x272258f: mov    rbp,rax
    0x2722592: mov    rdi,rbx
    0x2722595: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x272259a: mov    rdi,rbp
    0x272259d: mov    esi,eax
    0x272259f: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27225a4: movzx  edx,r14b
    0x27225a8: mov    rdi,r15
    0x27225ab: mov    rsi,rax
    0x27225ae: pop    rbx
    0x27225af: pop    r12
    0x27225b1: pop    r14
    0x27225b3: pop    r15
    0x27225b5: pop    rbp
    0x27225b6: jmp    1eee7d0 <GameCore::Cache::Map::Player::Visibility::Instance::Update(GameCore::Map::Player::Visibility::Instance const*, bool)@plt>
    0x27225bb: pop    rbx
    0x27225bc: pop    r12
    0x27225be: pop    r14
    0x27225c0: pop    r15
    0x27225c2: pop    rbp
    0x27225c3: ret
    0x27225c4: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x27225c9: mov    rdi,rax
    0x27225cc: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x27225d1: movzx  edx,r14b
    0x27225d5: mov    rdi,r15
    0x27225d8: mov    rsi,rax
    0x27225db: pop    rbx
    0x27225dc: pop    r12
    0x27225de: pop    r14
    0x27225e0: pop    r15
    0x27225e2: pop    rbp
    0x27225e3: jmp    1efc690 <GameCore::Cache::Map::Player::Visibility::Manager::Update(GameCore::Map::Player::Visibility::Manager const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2722450";
}
// XP2 pending 0x2722670
void GameCore::Cache::Context::Instance::RegisterComponents(uint uiParentComponentType) {
    /* XP2 assembly
    0x2722670: ret
    */
    throw "TODO: reconstruct 0x2722670";
}
// XP2 pending 0x27225f0
GameCore::Cache::Game::Instance * GameCore::Cache::Context::Instance::CreateGame() {
    /* XP2 assembly
    0x27225f0: push   rbp
    0x27225f1: push   r14
    0x27225f3: push   rbx
    0x27225f4: mov    rbp,rdi
    0x27225f7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27225fc: mov    r14d,eax
    0x27225ff: lea    rdx,[rip+0x7e59c0]        # 2f07fc6 <typeinfo name for GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)::$_1+0x46>
    0x2722606: mov    edi,0xabf8
    0x272260b: mov    ecx,0xe3
    0x2722610: mov    r8d,0x33
    0x2722616: xor    r9d,r9d
    0x2722619: mov    esi,r14d
    0x272261c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2722621: mov    rbx,rax
    0x2722624: mov    rdi,rbx
    0x2722627: mov    rsi,rbp
    0x272262a: call   1fa5520 <GameCore::Cache::Game::Instance::Instance(GameCore::Cache::Context::Instance*)@plt>
    0x272262f: mov    rax,rbx
    0x2722632: pop    rbx
    0x2722633: pop    r14
    0x2722635: pop    rbp
    0x2722636: ret
    0x2722637: mov    rbp,rax
    0x272263a: lea    rdx,[rip+0x7e5985]        # 2f07fc6 <typeinfo name for GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)::$_1+0x46>
    0x2722641: mov    ecx,0xe3
    0x2722646: mov    r8d,0x33
    0x272264c: xor    r9d,r9d
    0x272264f: mov    rdi,rbx
    0x2722652: mov    esi,r14d
    0x2722655: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x272265a: mov    rdi,rbp
    0x272265d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27225f0";
}
#endif // XP2 scaffold
