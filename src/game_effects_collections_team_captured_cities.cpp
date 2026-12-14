
#if 0 // XP2 scaffold
// GameEffects::Collections::TeamCapturedCities
// XP2 pending 0x24663e0
GameEffects::Collections::TeamCapturedCities::TeamCapturedCities() {
    /* XP2 assembly
    0x24663e0: push   r14
    0x24663e2: push   rbx
    0x24663e3: push   rax
    0x24663e4: mov    rbx,rdi
    0x24663e7: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x24663ec: mov    rax,QWORD PTR [rip+0x16ab60d]        # 3b11a00 <vtable for GameEffects::Collections::TeamCapturedCities+0xe8208>
    0x24663f3: add    rax,0x10
    0x24663f7: mov    QWORD PTR [rbx],rax
    0x24663fa: lea    rdi,[rbx+0x60]
    0x24663fe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2466403: add    rsp,0x8
    0x2466407: pop    rbx
    0x2466408: pop    r14
    0x246640a: ret
    0x246640b: mov    r14,rax
    0x246640e: mov    rdi,rbx
    0x2466411: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2466416: mov    rdi,r14
    0x2466419: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24663e0";
}
// XP2 pending 0x2342990
GameEffects::Collections::TeamCapturedCities::~TeamCapturedCities() {
    /* XP2 assembly
    0x2342990: push   r15
    0x2342992: push   r14
    0x2342994: push   rbx
    0x2342995: mov    rbx,rdi
    0x2342998: mov    rax,QWORD PTR [rip+0x17cf061]        # 3b11a00 <vtable for GameEffects::Collections::TeamCapturedCities+0xe8208>
    0x234299f: add    rax,0x10
    0x23429a3: mov    QWORD PTR [rbx],rax
    0x23429a6: lea    r14,[rbx+0x60]
    0x23429aa: mov    rdi,r14
    0x23429ad: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23429b2: mov    rdi,r14
    0x23429b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23429ba: mov    rdi,rbx
    0x23429bd: pop    rbx
    0x23429be: pop    r14
    0x23429c0: pop    r15
    0x23429c2: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23429c7: mov    r15,rax
    0x23429ca: mov    rdi,r14
    0x23429cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23429d2: mov    rdi,rbx
    0x23429d5: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23429da: mov    rdi,r15
    0x23429dd: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2342990";
}
// XP2 pending 0x23429f0
GameEffects::Collections::TeamCapturedCities::~TeamCapturedCities() {
    /* XP2 assembly
    0x23429f0: push   rbx
    0x23429f1: mov    rbx,rdi
    0x23429f4: call   1f36f50 <GameEffects::Collections::TeamCapturedCities::~TeamCapturedCities()@plt>
    0x23429f9: mov    rdi,rbx
    0x23429fc: pop    rbx
    0x23429fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23429f0";
}
// XP2 pending 0x2342a10
const char * GameEffects::Collections::TeamCapturedCities::GetTypeName() {
    /* XP2 assembly
    0x2342a10: lea    rax,[rip+0xb54594]        # 2e96fab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x187b>
    0x2342a17: ret
    */
    throw "TODO: reconstruct 0x2342a10";
}
// XP2 pending 0x2342a20
void GameEffects::Collections::TeamCapturedCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2342a20: ret
    */
    throw "TODO: reconstruct 0x2342a20";
}
// XP2 pending 0x2342a30
bool GameEffects::Collections::TeamCapturedCities::IsStreamingCollection() const {
    /* XP2 assembly
    0x2342a30: mov    al,0x1
    0x2342a32: ret
    */
    throw "TODO: reconstruct 0x2342a30";
}
// XP2 pending 0x2342b80
bool GameEffects::Collections::TeamCapturedCities::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x2342b80: xor    eax,eax
    0x2342b82: ret
    */
    throw "TODO: reconstruct 0x2342b80";
}
// XP2 pending 0x2342a40
bool GameEffects::Collections::TeamCapturedCities::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x2342a40: push   r15
    0x2342a42: push   r14
    0x2342a44: push   rbx
    0x2342a45: sub    rsp,0x70
    0x2342a49: mov    rbx,rdi
    0x2342a4c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2342a51: mov    rcx,QWORD PTR [rip+0x17c48e0]        # 3b07338 <GameEffects::Collections::TeamCapturedCities::OnCityConquered(GameCore::PlayerTypes, GameCore::City::Instance const*)+0x17c4838>
    0x2342a58: mov    QWORD PTR [rsp+0x28],rcx
    0x2342a5d: lea    r14,[rax+0x2d0]
    0x2342a64: mov    QWORD PTR [rsp+0x30],0x0
    0x2342a6d: mov    QWORD PTR [rsp+0x38],rbx
    0x2342a72: mov    rax,QWORD PTR [rsp+0x38]
    0x2342a77: mov    QWORD PTR [rsp+0x10],rax
    0x2342a7c: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x2342a81: movups XMMWORD PTR [rsp],xmm0
    0x2342a85: lea    r15,[rsp+0x40]
    0x2342a8a: mov    rdi,r15
    0x2342a8d: call   1fa2750 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<std::__1::__bind<void (GameEffects::Collections::TeamCapturedCities::*)(GameCore::PlayerTypes, GameCore::City::Instance const*), GameEffects::Collections::TeamCapturedCities*, std::__1::placeholders::__ph<1> const&, std::__1::placeholders::__ph<2> const&>, void>(std::__1::__bind<void (GameEffects::Collections::TeamCapturedCities::*)(GameCore::PlayerTypes, GameCore::City::Instance const*), GameEffects::Collections::TeamCapturedCities*, std::__1::placeholders::__ph<1> const&, std::__1::placeholders::__ph<2> const&>)@plt>
    0x2342a92: lea    rdi,[rsp+0x18]
    0x2342a97: mov    rsi,r14
    0x2342a9a: mov    rdx,r15
    0x2342a9d: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2342aa2: add    rbx,0x60
    0x2342aa6: lea    rsi,[rsp+0x18]
    0x2342aab: mov    rdi,rbx
    0x2342aae: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2342ab3: lea    rdi,[rsp+0x18]
    0x2342ab8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342abd: lea    rdi,[rsp+0x40]
    0x2342ac2: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2342ac7: mov    al,0x1
    0x2342ac9: add    rsp,0x70
    0x2342acd: pop    rbx
    0x2342ace: pop    r14
    0x2342ad0: pop    r15
    0x2342ad2: ret
    0x2342ad3: mov    rbx,rax
    0x2342ad6: lea    rdi,[rsp+0x18]
    0x2342adb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342ae0: jmp    2342ae5
    0x2342ae2: mov    rbx,rax
    0x2342ae5: lea    rdi,[rsp+0x40]
    0x2342aea: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2342aef: mov    rdi,rbx
    0x2342af2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2342a40";
}
// XP2 pending 0x2342b00
void GameEffects::Collections::TeamCapturedCities::OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity) {
    /* XP2 assembly
    0x2342b00: push   r15
    0x2342b02: push   r14
    0x2342b04: push   rbx
    0x2342b05: sub    rsp,0x10
    0x2342b09: mov    r15,rdx
    0x2342b0c: mov    r14,rdi
    0x2342b0f: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2342b14: mov    rbx,rax
    0x2342b17: mov    rdi,r15
    0x2342b1a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2342b1f: mov    rdi,rbx
    0x2342b22: mov    esi,eax
    0x2342b24: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2342b29: test   rax,rax
    0x2342b2c: je     2342b5d
    0x2342b2e: mov    rdi,rax
    0x2342b31: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2342b36: cmp    eax,DWORD PTR [r14+0x58]
    0x2342b3a: jne    2342b5d
    0x2342b3c: mov    rbx,rsp
    0x2342b3f: mov    rdi,rbx
    0x2342b42: mov    rsi,r15
    0x2342b45: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x2342b4a: mov    rdi,r14
    0x2342b4d: mov    rsi,rbx
    0x2342b50: call   1ed2270 <GameEffects::Collections::SimpleCollection::AddItem(std::__1::shared_ptr<GameEffects::IModifierObject>)@plt>
    0x2342b55: mov    rdi,rsp
    0x2342b58: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2342b5d: add    rsp,0x10
    0x2342b61: pop    rbx
    0x2342b62: pop    r14
    0x2342b64: pop    r15
    0x2342b66: ret
    0x2342b67: mov    rbx,rax
    0x2342b6a: mov    rdi,rsp
    0x2342b6d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2342b72: mov    rdi,rbx
    0x2342b75: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2342b00";
}
#endif // XP2 scaffold
