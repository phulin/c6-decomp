
#if 0 // XP2 scaffold
// GameCore::AI::Control::Handle
// XP2 pending 0x20182e0
GameCore::AI::Control::Handle::Handle() {
    /* XP2 assembly
    0x20182e0: mov    QWORD PTR [rdi],0x0
    0x20182e7: mov    QWORD PTR [rdi+0x8],0xffffffffffffffff
    0x20182ef: ret
    */
    throw "TODO: reconstruct 0x20182e0";
}
// XP2 pending 0x20182f0
GameCore::AI::Control::Handle::~Handle() {
    /* XP2 assembly
    0x20182f0: push   rbx
    0x20182f1: mov    rbx,rdi
    0x20182f4: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x20182f9: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x2018301: pop    rbx
    0x2018302: ret
    0x2018303: mov    rdi,rax
    0x2018306: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x20182f0";
}
// XP2 pending 0x20183c0
GameCore::AI::Control::Handle::Handle(GameCore::AI::Control::Handle && other) {
    /* XP2 assembly
    0x20183c0: mov    QWORD PTR [rdi],0x0
    0x20183c7: mov    QWORD PTR [rdi+0x8],0xffffffffffffffff
    0x20183cf: jmp    1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    */
    throw "TODO: reconstruct 0x20183c0";
}
// XP2 pending 0x20183e0
GameCore::AI::Control::Handle & GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle && rhs) {
    /* XP2 assembly
    0x20183e0: mov    rax,QWORD PTR [rdi]
    0x20183e3: mov    rcx,QWORD PTR [rsi]
    0x20183e6: mov    QWORD PTR [rdi],rcx
    0x20183e9: mov    QWORD PTR [rsi],rax
    0x20183ec: mov    eax,DWORD PTR [rdi+0x8]
    0x20183ef: mov    ecx,DWORD PTR [rsi+0x8]
    0x20183f2: mov    DWORD PTR [rdi+0x8],ecx
    0x20183f5: mov    DWORD PTR [rsi+0x8],eax
    0x20183f8: mov    eax,DWORD PTR [rdi+0xc]
    0x20183fb: mov    ecx,DWORD PTR [rsi+0xc]
    0x20183fe: mov    DWORD PTR [rdi+0xc],ecx
    0x2018401: mov    DWORD PTR [rsi+0xc],eax
    0x2018404: mov    rax,rdi
    0x2018407: ret
    */
    throw "TODO: reconstruct 0x20183e0";
}
// XP2 pending 0x2018410
GameCore::AI::Control::Handle::Handle(const GameCore::AI::Control::Handle & other) {
    /* XP2 assembly
    0x2018410: mov    QWORD PTR [rdi],0x0
    0x2018417: mov    eax,DWORD PTR [rsi+0x8]
    0x201841a: mov    DWORD PTR [rdi+0x8],eax
    0x201841d: mov    eax,DWORD PTR [rsi+0xc]
    0x2018420: mov    DWORD PTR [rdi+0xc],eax
    0x2018423: mov    rsi,QWORD PTR [rsi]
    0x2018426: jmp    1e06cc0 <GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract*)@plt>
    */
    throw "TODO: reconstruct 0x2018410";
}
// XP2 pending 0x2018470
GameCore::AI::Control::Handle & GameCore::AI::Control::Handle::operator=(const GameCore::AI::Control::Handle & rhs) {
    /* XP2 assembly
    0x2018470: push   rbx
    0x2018471: mov    rbx,rdi
    0x2018474: cmp    rbx,rsi
    0x2018477: je     2018490
    0x2018479: mov    eax,DWORD PTR [rsi+0x8]
    0x201847c: mov    DWORD PTR [rbx+0x8],eax
    0x201847f: mov    eax,DWORD PTR [rsi+0xc]
    0x2018482: mov    DWORD PTR [rbx+0xc],eax
    0x2018485: mov    rsi,QWORD PTR [rsi]
    0x2018488: mov    rdi,rbx
    0x201848b: call   1e06cc0 <GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract*)@plt>
    0x2018490: mov    rax,rbx
    0x2018493: pop    rbx
    0x2018494: ret
    */
    throw "TODO: reconstruct 0x2018470";
}
// XP2 pending 0x20184a0
void GameCore::AI::Control::Handle::InitializePostLoad() {
    /* XP2 assembly
    0x20184a0: cmp    QWORD PTR [rdi],0x0
    0x20184a4: je     20184a7
    0x20184a6: ret
    0x20184a7: mov    esi,DWORD PTR [rdi+0x8]
    0x20184aa: mov    edx,DWORD PTR [rdi+0xc]
    0x20184ad: jmp    1eb1c60 <GameCore::AI::Control::Handle::Subscribe(GameCore::PlayerTypes, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x20184a0";
}
// XP2 pending 0x2018510
GameCore::AI::Control::Contract * GameCore::AI::Control::Handle::get() {
    /* XP2 assembly
    0x2018510: push   rbx
    0x2018511: mov    rbx,rdi
    0x2018514: cmp    QWORD PTR [rbx],0x0
    0x2018518: jne    2018545
    0x201851a: mov    edi,DWORD PTR [rbx+0x8]
    0x201851d: cmp    edi,0xffffffff
    0x2018520: je     2018545
    0x2018522: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2018527: mov    rdi,rax
    0x201852a: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x201852f: mov    esi,DWORD PTR [rbx+0xc]
    0x2018532: mov    rdi,rax
    0x2018535: call   1ed1d60 <GameCore::AI::Control::Manager::FindContract(unsigned int)@plt>
    0x201853a: mov    rdi,rbx
    0x201853d: mov    rsi,rax
    0x2018540: call   1e06cc0 <GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract*)@plt>
    0x2018545: mov    rax,QWORD PTR [rbx]
    0x2018548: pop    rbx
    0x2018549: ret
    */
    throw "TODO: reconstruct 0x2018510";
}
// XP2 pending 0x2018550
const GameCore::AI::Control::Contract * GameCore::AI::Control::Handle::get() const {
    /* XP2 assembly
    0x2018550: mov    rax,QWORD PTR [rdi]
    0x2018553: ret
    */
    throw "TODO: reconstruct 0x2018550";
}
// XP2 pending 0x1fe3a80
GameCore::AI::Control::Contract * GameCore::AI::Control::Handle::operator->() {
    /* XP2 assembly
    0x1fe3a80: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    throw "TODO: reconstruct 0x1fe3a80";
}
// XP2 pending 0x1fe4900
const GameCore::AI::Control::Contract * GameCore::AI::Control::Handle::operator->() const {
    /* XP2 assembly
    0x1fe4900: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    throw "TODO: reconstruct 0x1fe4900";
}
// XP2 pending 0x1fe5960
GameCore::AI::Control::UnitRequestContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>() {
    /* XP2 assembly
    0x1fe5960: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    throw "TODO: reconstruct 0x1fe5960";
}
// XP2 pending 0x26d16b0
GameCore::AI::Control::TechResearchContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::TechResearchContract>() {
    /* XP2 assembly
    0x26d16b0: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    throw "TODO: reconstruct 0x26d16b0";
}
// XP2 pending 0x26d1760
GameCore::AI::Control::CivicResearchContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::CivicResearchContract>() {
    /* XP2 assembly
    0x26d1760: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    throw "TODO: reconstruct 0x26d1760";
}
// XP2 pending 0x26e0210
GameCore::AI::Control::PurchasePlotContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>() {
    /* XP2 assembly
    0x26e0210: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    throw "TODO: reconstruct 0x26e0210";
}
// XP2 pending 0x2702ed0
GameCore::AI::Control::DiplomaticActionContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::DiplomaticActionContract>() {
    /* XP2 assembly
    0x2702ed0: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    throw "TODO: reconstruct 0x2702ed0";
}
// XP2 pending 0x1fe4c00
const GameCore::AI::Control::UnitRequestContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>() const {
    /* XP2 assembly
    0x1fe4c00: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    throw "TODO: reconstruct 0x1fe4c00";
}
// XP2 pending 0x26d1670
const GameCore::AI::Control::TechResearchContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::TechResearchContract>() const {
    /* XP2 assembly
    0x26d1670: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    throw "TODO: reconstruct 0x26d1670";
}
// XP2 pending 0x26d1690
const GameCore::AI::Control::CivicResearchContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::CivicResearchContract>() const {
    /* XP2 assembly
    0x26d1690: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    throw "TODO: reconstruct 0x26d1690";
}
// XP2 pending 0x26e0200
const GameCore::AI::Control::PurchasePlotContract * GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>() const {
    /* XP2 assembly
    0x26e0200: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    throw "TODO: reconstruct 0x26e0200";
}
// XP2 pending 0x2018430
void GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract * contract) {
    /* XP2 assembly
    0x2018430: push   r14
    0x2018432: push   rbx
    0x2018433: push   rax
    0x2018434: mov    rbx,rsi
    0x2018437: mov    r14,rdi
    0x201843a: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x201843f: test   rbx,rbx
    0x2018442: je     2018467
    0x2018444: mov    rdi,rbx
    0x2018447: call   1e11700 <GameCore::AI::Control::Contract::AddHandle()@plt>
    0x201844c: mov    QWORD PTR [r14],rbx
    0x201844f: mov    rdi,rbx
    0x2018452: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x2018457: mov    DWORD PTR [r14+0x8],eax
    0x201845b: mov    rdi,rbx
    0x201845e: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x2018463: mov    DWORD PTR [r14+0xc],eax
    0x2018467: add    rsp,0x8
    0x201846b: pop    rbx
    0x201846c: pop    r14
    0x201846e: ret
    */
    throw "TODO: reconstruct 0x2018430";
}
// XP2 pending 0x20184c0
void GameCore::AI::Control::Handle::Subscribe(GameCore::PlayerTypes player, GameCore::IDType id) {
    /* XP2 assembly
    0x20184c0: push   rbp
    0x20184c1: push   r14
    0x20184c3: push   rbx
    0x20184c4: mov    r14d,edx
    0x20184c7: mov    ebp,esi
    0x20184c9: mov    rbx,rdi
    0x20184cc: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x20184d1: cmp    ebp,0xffffffff
    0x20184d4: je     2018504
    0x20184d6: mov    edi,ebp
    0x20184d8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20184dd: mov    rdi,rax
    0x20184e0: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x20184e5: mov    rdi,rax
    0x20184e8: mov    esi,r14d
    0x20184eb: call   1ed1d60 <GameCore::AI::Control::Manager::FindContract(unsigned int)@plt>
    0x20184f0: test   rax,rax
    0x20184f3: je     2018504
    0x20184f5: mov    rdi,rbx
    0x20184f8: mov    rsi,rax
    0x20184fb: pop    rbx
    0x20184fc: pop    r14
    0x20184fe: pop    rbp
    0x20184ff: jmp    1e06cc0 <GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract*)@plt>
    0x2018504: mov    DWORD PTR [rbx+0x8],ebp
    0x2018507: mov    DWORD PTR [rbx+0xc],r14d
    0x201850b: pop    rbx
    0x201850c: pop    r14
    0x201850e: pop    rbp
    0x201850f: ret
    */
    throw "TODO: reconstruct 0x20184c0";
}
// XP2 pending 0x2018310
void GameCore::AI::Control::Handle::Release() {
    /* XP2 assembly
    0x2018310: push   rbp
    0x2018311: push   r14
    0x2018313: push   rbx
    0x2018314: mov    rbx,rdi
    0x2018317: call   1f32080 <GameCore::Player::Manager::HasInstance()@plt>
    0x201831c: mov    ebp,eax
    0x201831e: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2018322: je     201833d
    0x2018324: test   bpl,bpl
    0x2018327: je     20183a6
    0x2018329: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x201832e: mov    esi,DWORD PTR [rbx+0x8]
    0x2018331: mov    rdi,rax
    0x2018334: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2018339: test   al,al
    0x201833b: je     20183a6
    0x201833d: mov    eax,ebp
    0x201833f: xor    al,0x1
    0x2018341: mov    edi,DWORD PTR [rbx+0x8]
    0x2018344: cmp    edi,0xffffffff
    0x2018347: sete   cl
    0x201834a: or     cl,al
    0x201834c: je     2018374
    0x201834e: test   bpl,bpl
    0x2018351: je     20183a6
    0x2018353: mov    rdi,QWORD PTR [rbx]
    0x2018356: test   rdi,rdi
    0x2018359: je     20183a6
    0x201835b: call   1e18d70 <GameCore::AI::Control::Contract::RemoveHandle()@plt>
    0x2018360: test   al,al
    0x2018362: je     20183a6
    0x2018364: mov    rdi,QWORD PTR [rbx]
    0x2018367: test   rdi,rdi
    0x201836a: je     201839f
    0x201836c: mov    rax,QWORD PTR [rdi]
    0x201836f: call   QWORD PTR [rax+0x8]
    0x2018372: jmp    201839f
    0x2018374: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2018379: mov    rdi,rax
    0x201837c: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2018381: mov    r14,rax
    0x2018384: mov    rdi,r14
    0x2018387: call   1ec7150 <GameCore::AI::Control::Manager::IsInitialized() const@plt>
    0x201838c: test   al,al
    0x201838e: je     20183a6
    0x2018390: mov    esi,DWORD PTR [rbx+0xc]
    0x2018393: mov    rdi,r14
    0x2018396: call   1f811c0 <GameCore::AI::Control::Manager::CheckContract(unsigned int) const@plt>
    0x201839b: test   al,al
    0x201839d: jne    201834e
    0x201839f: mov    QWORD PTR [rbx],0x0
    0x20183a6: mov    QWORD PTR [rbx],0x0
    0x20183ad: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x20183b5: pop    rbx
    0x20183b6: pop    r14
    0x20183b8: pop    rbp
    0x20183b9: ret
    */
    throw "TODO: reconstruct 0x2018310";
}
// XP2 pending 0x1fe48b0
bool GameCore::AI::Control::Handle::operator==(const GameCore::AI::Control::Contract * rhs) const {
    /* XP2 assembly
    0x1fe48b0: cmp    QWORD PTR [rdi],rsi
    0x1fe48b3: sete   al
    0x1fe48b6: ret
    */
    throw "TODO: reconstruct 0x1fe48b0";
}
// XP2 pending 0x1fe48d0
bool GameCore::AI::Control::Handle::operator!=(const GameCore::AI::Control::Contract * rhs) const {
    /* XP2 assembly
    0x1fe48d0: cmp    QWORD PTR [rdi],rsi
    0x1fe48d3: setne  al
    0x1fe48d6: ret
    */
    throw "TODO: reconstruct 0x1fe48d0";
}
// XP2 pending 0x2018560
AutoVariableString GameCore::AI::Control::Handle::toString() const {
    /* XP2 assembly
    0x2018560: push   r14
    0x2018562: push   rbx
    0x2018563: push   rax
    0x2018564: mov    r14,rsi
    0x2018567: mov    rbx,rdi
    0x201856a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x201856f: mov    esi,0x100
    0x2018574: mov    rdi,rbx
    0x2018577: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x201857c: mov    edx,DWORD PTR [r14+0x8]
    0x2018580: mov    ecx,DWORD PTR [r14+0xc]
    0x2018584: lea    rsi,[rip+0xde6709]        # 2dfec94 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x54>
    0x201858b: xor    eax,eax
    0x201858d: mov    rdi,rbx
    0x2018590: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2018595: mov    rax,rbx
    0x2018598: add    rsp,0x8
    0x201859c: pop    rbx
    0x201859d: pop    r14
    0x201859f: ret
    0x20185a0: mov    r14,rax
    0x20185a3: mov    rdi,rbx
    0x20185a6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20185ab: mov    rdi,r14
    0x20185ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2018560";
}
#endif // XP2 scaffold
