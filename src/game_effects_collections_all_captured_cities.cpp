
#if 0 // XP2 scaffold
// GameEffects::Collections::AllCapturedCities
// XP2 pending 0x24588e0
GameEffects::Collections::AllCapturedCities::AllCapturedCities() {
    /* XP2 assembly
    0x24588e0: push   r14
    0x24588e2: push   rbx
    0x24588e3: push   rax
    0x24588e4: mov    rbx,rdi
    0x24588e7: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x24588ec: mov    rax,QWORD PTR [rip+0x16b7f75]        # 3b10868 <vtable for GameEffects::Collections::AllCapturedCities+0xe7b20>
    0x24588f3: add    rax,0x10
    0x24588f7: mov    QWORD PTR [rbx],rax
    0x24588fa: lea    rdi,[rbx+0x58]
    0x24588fe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2458903: add    rsp,0x8
    0x2458907: pop    rbx
    0x2458908: pop    r14
    0x245890a: ret
    0x245890b: mov    r14,rax
    0x245890e: mov    rdi,rbx
    0x2458911: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2458916: mov    rdi,r14
    0x2458919: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24588e0";
}
// XP2 pending 0x233e560
GameEffects::Collections::AllCapturedCities::~AllCapturedCities() {
    /* XP2 assembly
    0x233e560: push   r15
    0x233e562: push   r14
    0x233e564: push   rbx
    0x233e565: mov    rbx,rdi
    0x233e568: mov    rax,QWORD PTR [rip+0x17d22f9]        # 3b10868 <vtable for GameEffects::Collections::AllCapturedCities+0xe7b20>
    0x233e56f: add    rax,0x10
    0x233e573: mov    QWORD PTR [rbx],rax
    0x233e576: lea    r14,[rbx+0x58]
    0x233e57a: mov    rdi,r14
    0x233e57d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e582: mov    rdi,r14
    0x233e585: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e58a: mov    rdi,rbx
    0x233e58d: pop    rbx
    0x233e58e: pop    r14
    0x233e590: pop    r15
    0x233e592: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e597: mov    r15,rax
    0x233e59a: mov    rdi,r14
    0x233e59d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e5a2: mov    rdi,rbx
    0x233e5a5: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e5aa: mov    rdi,r15
    0x233e5ad: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233e560";
}
// XP2 pending 0x233e5c0
GameEffects::Collections::AllCapturedCities::~AllCapturedCities() {
    /* XP2 assembly
    0x233e5c0: push   rbx
    0x233e5c1: mov    rbx,rdi
    0x233e5c4: call   1ef69f0 <GameEffects::Collections::AllCapturedCities::~AllCapturedCities()@plt>
    0x233e5c9: mov    rdi,rbx
    0x233e5cc: pop    rbx
    0x233e5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233e5c0";
}
// XP2 pending 0x233e5e0
const char * GameEffects::Collections::AllCapturedCities::GetTypeName() {
    /* XP2 assembly
    0x233e5e0: lea    rax,[rip+0xb585eb]        # 2e96bd2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14a2>
    0x233e5e7: ret
    */
    throw "TODO: reconstruct 0x233e5e0";
}
// XP2 pending 0x233e5f0
void GameEffects::Collections::AllCapturedCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233e5f0: ret
    */
    throw "TODO: reconstruct 0x233e5f0";
}
// XP2 pending 0x233e600
bool GameEffects::Collections::AllCapturedCities::IsStreamingCollection() const {
    /* XP2 assembly
    0x233e600: mov    al,0x1
    0x233e602: ret
    */
    throw "TODO: reconstruct 0x233e600";
}
// XP2 pending 0x233e610
bool GameEffects::Collections::AllCapturedCities::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233e610: xor    eax,eax
    0x233e612: ret
    */
    throw "TODO: reconstruct 0x233e610";
}
// XP2 pending 0x233e620
bool GameEffects::Collections::AllCapturedCities::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233e620: push   r15
    0x233e622: push   r14
    0x233e624: push   rbx
    0x233e625: sub    rsp,0x70
    0x233e629: mov    rbx,rdi
    0x233e62c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x233e631: mov    rcx,QWORD PTR [rip+0x17e2110]        # 3b20748 <GameEffects::Collections::AllCapturedCities::OnCityConquered(GameCore::PlayerTypes, GameCore::City::Instance const*)+0x17e2068>
    0x233e638: mov    QWORD PTR [rsp+0x28],rcx
    0x233e63d: lea    r14,[rax+0x2d0]
    0x233e644: mov    QWORD PTR [rsp+0x30],0x0
    0x233e64d: mov    QWORD PTR [rsp+0x38],rbx
    0x233e652: mov    rax,QWORD PTR [rsp+0x38]
    0x233e657: mov    QWORD PTR [rsp+0x10],rax
    0x233e65c: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x233e661: movups XMMWORD PTR [rsp],xmm0
    0x233e665: lea    r15,[rsp+0x40]
    0x233e66a: mov    rdi,r15
    0x233e66d: call   1e2d150 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<std::__1::__bind<void (GameEffects::Collections::AllCapturedCities::*)(GameCore::PlayerTypes, GameCore::City::Instance const*), GameEffects::Collections::AllCapturedCities*, std::__1::placeholders::__ph<1> const&, std::__1::placeholders::__ph<2> const&>, void>(std::__1::__bind<void (GameEffects::Collections::AllCapturedCities::*)(GameCore::PlayerTypes, GameCore::City::Instance const*), GameEffects::Collections::AllCapturedCities*, std::__1::placeholders::__ph<1> const&, std::__1::placeholders::__ph<2> const&>)@plt>
    0x233e672: lea    rdi,[rsp+0x18]
    0x233e677: mov    rsi,r14
    0x233e67a: mov    rdx,r15
    0x233e67d: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x233e682: add    rbx,0x58
    0x233e686: lea    rsi,[rsp+0x18]
    0x233e68b: mov    rdi,rbx
    0x233e68e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233e693: lea    rdi,[rsp+0x18]
    0x233e698: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e69d: lea    rdi,[rsp+0x40]
    0x233e6a2: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x233e6a7: mov    al,0x1
    0x233e6a9: add    rsp,0x70
    0x233e6ad: pop    rbx
    0x233e6ae: pop    r14
    0x233e6b0: pop    r15
    0x233e6b2: ret
    0x233e6b3: mov    rbx,rax
    0x233e6b6: lea    rdi,[rsp+0x18]
    0x233e6bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e6c0: jmp    233e6c5
    0x233e6c2: mov    rbx,rax
    0x233e6c5: lea    rdi,[rsp+0x40]
    0x233e6ca: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x233e6cf: mov    rdi,rbx
    0x233e6d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233e620";
}
// XP2 pending 0x233e6e0
void GameEffects::Collections::AllCapturedCities::OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity) {
    /* XP2 assembly
    0x233e6e0: push   r14
    0x233e6e2: push   rbx
    0x233e6e3: sub    rsp,0x18
    0x233e6e7: mov    rbx,rdi
    0x233e6ea: lea    r14,[rsp+0x8]
    0x233e6ef: mov    rdi,r14
    0x233e6f2: mov    rsi,rdx
    0x233e6f5: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x233e6fa: mov    rdi,rbx
    0x233e6fd: mov    rsi,r14
    0x233e700: call   1ed2270 <GameEffects::Collections::SimpleCollection::AddItem(std::__1::shared_ptr<GameEffects::IModifierObject>)@plt>
    0x233e705: lea    rdi,[rsp+0x8]
    0x233e70a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233e70f: add    rsp,0x18
    0x233e713: pop    rbx
    0x233e714: pop    r14
    0x233e716: ret
    0x233e717: mov    rbx,rax
    0x233e71a: lea    rdi,[rsp+0x8]
    0x233e71f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233e724: mov    rdi,rbx
    0x233e727: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233e6e0";
}
#endif // XP2 scaffold
