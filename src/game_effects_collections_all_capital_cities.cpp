
#if 0 // XP2 scaffold
// GameEffects::Collections::AllCapitalCities
// XP2 pending 0x2457d30
GameEffects::Collections::AllCapitalCities::AllCapitalCities() {
    /* XP2 assembly
    0x2457d30: push   r15
    0x2457d32: push   r14
    0x2457d34: push   rbx
    0x2457d35: mov    rbx,rdi
    0x2457d38: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2457d3d: mov    rax,QWORD PTR [rip+0x16b932c]        # 3b11070 <vtable for GameEffects::Collections::AllCapitalCities+0xe83b8>
    0x2457d44: add    rax,0x10
    0x2457d48: mov    QWORD PTR [rbx],rax
    0x2457d4b: lea    r14,[rbx+0x58]
    0x2457d4f: mov    rdi,r14
    0x2457d52: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2457d57: lea    rdi,[rbx+0x68]
    0x2457d5b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2457d60: pop    rbx
    0x2457d61: pop    r14
    0x2457d63: pop    r15
    0x2457d65: ret
    0x2457d66: mov    r15,rax
    0x2457d69: mov    rdi,r14
    0x2457d6c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2457d71: jmp    2457d76
    0x2457d73: mov    r15,rax
    0x2457d76: mov    rdi,rbx
    0x2457d79: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2457d7e: mov    rdi,r15
    0x2457d81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2457d30";
}
// XP2 pending 0x233e1b0
const char * GameEffects::Collections::AllCapitalCities::GetTypeName() {
    /* XP2 assembly
    0x233e1b0: lea    rax,[rip+0xad59c5]        # 2e13b7c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20cc>
    0x233e1b7: ret
    */
    throw "TODO: reconstruct 0x233e1b0";
}
// XP2 pending 0x233e1c0
void GameEffects::Collections::AllCapitalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233e1c0: ret
    */
    throw "TODO: reconstruct 0x233e1c0";
}
// XP2 pending 0x233e120
GameEffects::Collections::AllCapitalCities::~AllCapitalCities() {
    /* XP2 assembly
    0x233e120: push   r15
    0x233e122: push   r14
    0x233e124: push   rbx
    0x233e125: mov    r15,rdi
    0x233e128: mov    rax,QWORD PTR [rip+0x17d2f41]        # 3b11070 <vtable for GameEffects::Collections::AllCapitalCities+0xe83b8>
    0x233e12f: add    rax,0x10
    0x233e133: mov    QWORD PTR [r15],rax
    0x233e136: lea    r14,[r15+0x58]
    0x233e13a: mov    rdi,r14
    0x233e13d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e142: lea    rbx,[r15+0x68]
    0x233e146: mov    rdi,rbx
    0x233e149: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233e14e: mov    rdi,rbx
    0x233e151: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e156: mov    rdi,r14
    0x233e159: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e15e: mov    rdi,r15
    0x233e161: pop    rbx
    0x233e162: pop    r14
    0x233e164: pop    r15
    0x233e166: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e16b: mov    rbx,rax
    0x233e16e: lea    rdi,[r15+0x68]
    0x233e172: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e177: mov    rdi,r14
    0x233e17a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e17f: mov    rdi,r15
    0x233e182: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e187: mov    rdi,rbx
    0x233e18a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233e120";
}
// XP2 pending 0x233e190
GameEffects::Collections::AllCapitalCities::~AllCapitalCities() {
    /* XP2 assembly
    0x233e190: push   rbx
    0x233e191: mov    rbx,rdi
    0x233e194: call   1e04090 <GameEffects::Collections::AllCapitalCities::~AllCapitalCities()@plt>
    0x233e199: mov    rdi,rbx
    0x233e19c: pop    rbx
    0x233e19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233e190";
}
// XP2 pending 0x233e1d0
bool GameEffects::Collections::AllCapitalCities::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233e1d0: push   rbp
    0x233e1d1: push   r15
    0x233e1d3: push   r14
    0x233e1d5: push   r13
    0x233e1d7: push   r12
    0x233e1d9: push   rbx
    0x233e1da: sub    rsp,0x28
    0x233e1de: mov    r13,rsi
    0x233e1e1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x233e1e6: mov    rdi,rax
    0x233e1e9: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x233e1ee: mov    rbx,rax
    0x233e1f1: mov    rdi,rbx
    0x233e1f4: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x233e1f9: mov    r14,rax
    0x233e1fc: mov    rdi,rbx
    0x233e1ff: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x233e204: mov    QWORD PTR [rsp],rax
    0x233e208: cmp    r14,rax
    0x233e20b: je     233e2ee
    0x233e211: lea    rax,[r13+0x10]
    0x233e215: mov    QWORD PTR [rsp+0x8],rax
    0x233e21a: lea    rbx,[rsp+0x20]
    0x233e21f: lea    rbp,[rsp+0x10]
    0x233e224: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x233e230: mov    rdi,QWORD PTR [r14]
    0x233e233: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x233e238: mov    r15,rax
    0x233e23b: mov    rdi,r15
    0x233e23e: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x233e243: mov    QWORD PTR [rsp+0x20],rax
    0x233e248: jmp    233e258
    0x233e24a: nop    WORD PTR [rax+rax*1+0x0]
    0x233e250: mov    rdi,rbx
    0x233e253: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x233e258: mov    rdi,r15
    0x233e25b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x233e260: mov    QWORD PTR [rsp+0x10],rax
    0x233e265: mov    rdi,rbx
    0x233e268: mov    rsi,rbp
    0x233e26b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x233e270: test   al,al
    0x233e272: je     233e2e0
    0x233e274: mov    rdi,rbx
    0x233e277: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x233e27c: mov    r12,rax
    0x233e27f: mov    rdi,r12
    0x233e282: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x233e287: test   al,al
    0x233e289: je     233e250
    0x233e28b: mov    rdi,r12
    0x233e28e: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x233e293: test   al,al
    0x233e295: jne    233e250
    0x233e297: mov    rdi,rbp
    0x233e29a: mov    rsi,r12
    0x233e29d: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x233e2a2: mov    rsi,QWORD PTR [r13+0x8]
    0x233e2a6: cmp    rsi,QWORD PTR [r13+0x10]
    0x233e2aa: jae    233e2c0
    0x233e2ac: mov    rdi,QWORD PTR [rsp+0x8]
    0x233e2b1: mov    rdx,rbp
    0x233e2b4: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x233e2b9: add    QWORD PTR [r13+0x8],0x10
    0x233e2be: jmp    233e2cb
    0x233e2c0: mov    rdi,r13
    0x233e2c3: mov    rsi,rbp
    0x233e2c6: call   1edeb50 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x233e2cb: mov    rdi,rbp
    0x233e2ce: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233e2d3: jmp    233e250
    0x233e2d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x233e2e0: add    r14,0x8
    0x233e2e4: cmp    r14,QWORD PTR [rsp]
    0x233e2e8: jne    233e230
    0x233e2ee: mov    al,0x1
    0x233e2f0: add    rsp,0x28
    0x233e2f4: pop    rbx
    0x233e2f5: pop    r12
    0x233e2f7: pop    r13
    0x233e2f9: pop    r14
    0x233e2fb: pop    r15
    0x233e2fd: pop    rbp
    0x233e2fe: ret
    0x233e2ff: mov    rbx,rax
    0x233e302: lea    rdi,[rsp+0x10]
    0x233e307: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233e30c: mov    rdi,rbx
    0x233e30f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233e1d0";
}
// XP2 pending 0x233e400
bool GameEffects::Collections::AllCapitalCities::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233e400: push   r15
    0x233e402: push   r14
    0x233e404: push   r12
    0x233e406: push   rbx
    0x233e407: sub    rsp,0x78
    0x233e40b: mov    rbx,rdi
    0x233e40e: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x233e413: mov    r14,rax
    0x233e416: lea    r15,[r14+0x408]
    0x233e41d: lea    r12,[rsp+0x40]
    0x233e422: mov    rdi,r12
    0x233e425: mov    rsi,rbx
    0x233e428: call   233e500 <std::__1::function<void (GameCore::City::Instance const*)>::function<GameEffects::Collections::AllCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_29, void>(GameEffects::Collections::AllCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_29)>
    0x233e42d: mov    rdi,rsp
    0x233e430: mov    rsi,r15
    0x233e433: mov    rdx,r12
    0x233e436: call   1e8b960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*)>)@plt>
    0x233e43b: lea    rdi,[rbx+0x58]
    0x233e43f: mov    rsi,rsp
    0x233e442: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233e447: mov    rdi,rsp
    0x233e44a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e44f: lea    rdi,[rsp+0x40]
    0x233e454: call   1ec1060 <std::__1::function<void (GameCore::City::Instance const*)>::~function()@plt>
    0x233e459: add    r14,0x900
    0x233e460: lea    r15,[rsp+0x10]
    0x233e465: mov    rdi,r15
    0x233e468: mov    rsi,rbx
    0x233e46b: call   233e520 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Collections::AllCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_30, void>(GameEffects::Collections::AllCapitalCities::OnInitialize(GameEffects::CollectionParameters const&)::$_30)>
    0x233e470: mov    rdi,rsp
    0x233e473: mov    rsi,r14
    0x233e476: mov    rdx,r15
    0x233e479: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x233e47e: add    rbx,0x68
    0x233e482: mov    rsi,rsp
    0x233e485: mov    rdi,rbx
    0x233e488: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233e48d: mov    rdi,rsp
    0x233e490: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e495: lea    rdi,[rsp+0x10]
    0x233e49a: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x233e49f: mov    al,0x1
    0x233e4a1: add    rsp,0x78
    0x233e4a5: pop    rbx
    0x233e4a6: pop    r12
    0x233e4a8: pop    r14
    0x233e4aa: pop    r15
    0x233e4ac: ret
    0x233e4ad: mov    rbx,rax
    0x233e4b0: mov    rdi,rsp
    0x233e4b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e4b8: jmp    233e4bd
    0x233e4ba: mov    rbx,rax
    0x233e4bd: lea    rdi,[rsp+0x10]
    0x233e4c2: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x233e4c7: mov    rdi,rbx
    0x233e4ca: call   1f76d40 <_Unwind_Resume@plt>
    0x233e4cf: mov    rbx,rax
    0x233e4d2: mov    rdi,rsp
    0x233e4d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e4da: jmp    233e4df
    0x233e4dc: mov    rbx,rax
    0x233e4df: lea    rdi,[rsp+0x40]
    0x233e4e4: call   1ec1060 <std::__1::function<void (GameCore::City::Instance const*)>::~function()@plt>
    0x233e4e9: mov    rdi,rbx
    0x233e4ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233e400";
}
// XP2 pending 0x233e540
void GameEffects::Collections::AllCapitalCities::OnPlayerCapitalCityChanged() {
    /* XP2 assembly
    0x233e540: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x233e540";
}
// XP2 pending 0x233e550
void GameEffects::Collections::AllCapitalCities::OnPlayerRemovedFromGame() {
    /* XP2 assembly
    0x233e550: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x233e550";
}
#endif // XP2 scaffold
