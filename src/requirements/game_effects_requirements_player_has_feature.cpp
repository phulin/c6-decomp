
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasFeature
// XP2 pending 0x2381cd0
GameEffects::Requirements::PlayerHasFeature::~PlayerHasFeature() {
    /* XP2 assembly
    0x2381cd0: push   r15
    0x2381cd2: push   r14
    0x2381cd4: push   r12
    0x2381cd6: push   rbx
    0x2381cd7: push   rax
    0x2381cd8: mov    r12,rdi
    0x2381cdb: mov    rax,QWORD PTR [rip+0x179ecd6]        # 3b209b8 <vtable for GameEffects::Requirements::PlayerHasFeature+0xf40d8>
    0x2381ce2: add    rax,0x10
    0x2381ce6: mov    QWORD PTR [r12],rax
    0x2381cea: lea    r14,[r12+0x88]
    0x2381cf2: mov    rdi,r14
    0x2381cf5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381cfa: lea    r15,[r12+0x98]
    0x2381d02: mov    rdi,r15
    0x2381d05: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381d0a: lea    rbx,[r12+0xa8]
    0x2381d12: mov    rdi,rbx
    0x2381d15: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381d1a: mov    rdi,rbx
    0x2381d1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381d22: mov    rdi,r15
    0x2381d25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381d2a: mov    rdi,r14
    0x2381d2d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381d32: mov    rdi,r12
    0x2381d35: add    rsp,0x8
    0x2381d39: pop    rbx
    0x2381d3a: pop    r12
    0x2381d3c: pop    r14
    0x2381d3e: pop    r15
    0x2381d40: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2381d45: mov    rbx,rax
    0x2381d48: lea    rdi,[r12+0xa8]
    0x2381d50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381d55: lea    rdi,[r12+0x98]
    0x2381d5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381d62: mov    rdi,r14
    0x2381d65: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381d6a: mov    rdi,r12
    0x2381d6d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2381d72: mov    rdi,rbx
    0x2381d75: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2381cd0";
}
// XP2 pending 0x2381d80
GameEffects::Requirements::PlayerHasFeature::~PlayerHasFeature() {
    /* XP2 assembly
    0x2381d80: push   rbx
    0x2381d81: mov    rbx,rdi
    0x2381d84: call   1f3cc80 <GameEffects::Requirements::PlayerHasFeature::~PlayerHasFeature()@plt>
    0x2381d89: mov    rdi,rbx
    0x2381d8c: pop    rbx
    0x2381d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2381d80";
}
// XP2 pending 0x2381a40
void GameEffects::Requirements::PlayerHasFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2381a40: ret
    */
    throw "TODO: reconstruct 0x2381a40";
}
// XP2 pending 0x2381a50
bool GameEffects::Requirements::PlayerHasFeature::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2381a50: push   r15
    0x2381a52: push   r14
    0x2381a54: push   rbx
    0x2381a55: sub    rsp,0xd0
    0x2381a5c: mov    r15,rsi
    0x2381a5f: mov    r14,rdi
    0x2381a62: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2381a67: mov    rdi,QWORD PTR [rax]
    0x2381a6a: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2381a6f: mov    rbx,rax
    0x2381a72: test   rbx,rbx
    0x2381a75: je     2381be9
    0x2381a7b: lea    rdi,[rsp+0x20]
    0x2381a80: mov    rsi,r15
    0x2381a83: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2381a88: mov    rax,QWORD PTR [rbx]
    0x2381a8b: mov    rdi,rbx
    0x2381a8e: call   QWORD PTR [rax+0x8]
    0x2381a91: mov    rdi,rax
    0x2381a94: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2381a99: mov    DWORD PTR [r14+0xb8],eax
    0x2381aa0: lea    rsi,[rip+0xbff29a]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x2381aa7: lea    rdi,[rsp+0x10]
    0x2381aac: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2381ab1: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2381ab6: mov    rsi,QWORD PTR [rsp+0x10]
    0x2381abb: mov    rdx,QWORD PTR [rsp+0x18]
    0x2381ac0: lea    rdi,[rsp+0x20]
    0x2381ac5: mov    r8d,0xffffffff
    0x2381acb: mov    rcx,rax
    0x2381ace: call   1eabc20 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, unsigned int) const@plt>
    0x2381ad3: mov    DWORD PTR [r14+0xbc],eax
    0x2381ada: cmp    eax,0xffffffff
    0x2381add: je     2381bdb
    0x2381ae3: cmp    DWORD PTR [r14+0xb8],0xffffffff
    0x2381aeb: je     2381bdb
    0x2381af1: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2381af6: mov    rbx,rax
    0x2381af9: lea    r15,[rsp+0xa0]
    0x2381b01: mov    rdi,r15
    0x2381b04: mov    rsi,r14
    0x2381b07: call   2381c70 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::function<GameEffects::Requirements::PlayerHasFeature::OnInitialize(GameEffects::RequirementParameters const&)::$_171, void>(GameEffects::Requirements::PlayerHasFeature::OnInitialize(GameEffects::RequirementParameters const&)::$_171)>
    0x2381b0c: lea    rsi,[rbx+0x630]
    0x2381b13: mov    rdi,rsp
    0x2381b16: mov    rdx,r15
    0x2381b19: call   1e0a6a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>)@plt>
    0x2381b1e: lea    rdi,[r14+0x88]
    0x2381b25: mov    rsi,rsp
    0x2381b28: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2381b2d: mov    rdi,rsp
    0x2381b30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381b35: lea    rdi,[rsp+0xa0]
    0x2381b3d: call   1f78740 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::~function()@plt>
    0x2381b42: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2381b47: mov    rbx,rax
    0x2381b4a: lea    r15,[rsp+0x70]
    0x2381b4f: mov    rdi,r15
    0x2381b52: mov    rsi,r14
    0x2381b55: call   2381c90 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::function<GameEffects::Requirements::PlayerHasFeature::OnInitialize(GameEffects::RequirementParameters const&)::$_172, void>(GameEffects::Requirements::PlayerHasFeature::OnInitialize(GameEffects::RequirementParameters const&)::$_172)>
    0x2381b5a: lea    rsi,[rbx+0x648]
    0x2381b61: mov    rdi,rsp
    0x2381b64: mov    rdx,r15
    0x2381b67: call   1e0a6a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>)@plt>
    0x2381b6c: lea    rdi,[r14+0x98]
    0x2381b73: mov    rsi,rsp
    0x2381b76: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2381b7b: mov    rdi,rsp
    0x2381b7e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381b83: lea    rdi,[rsp+0x70]
    0x2381b88: call   1f78740 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::~function()@plt>
    0x2381b8d: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2381b92: mov    rbx,rax
    0x2381b95: lea    r15,[rsp+0x40]
    0x2381b9a: mov    rdi,r15
    0x2381b9d: mov    rsi,r14
    0x2381ba0: call   2381cb0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::function<GameEffects::Requirements::PlayerHasFeature::OnInitialize(GameEffects::RequirementParameters const&)::$_173, void>(GameEffects::Requirements::PlayerHasFeature::OnInitialize(GameEffects::RequirementParameters const&)::$_173)>
    0x2381ba5: lea    rsi,[rbx+0x10f8]
    0x2381bac: mov    rdi,rsp
    0x2381baf: mov    rdx,r15
    0x2381bb2: call   1e1cf50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>)@plt>
    0x2381bb7: add    r14,0xa8
    0x2381bbe: mov    rsi,rsp
    0x2381bc1: mov    rdi,r14
    0x2381bc4: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2381bc9: mov    rdi,rsp
    0x2381bcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381bd1: lea    rdi,[rsp+0x40]
    0x2381bd6: call   1f77650 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::~function()@plt>
    0x2381bdb: lea    rdi,[rsp+0x20]
    0x2381be0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2381be5: mov    al,0x1
    0x2381be7: jmp    2381beb
    0x2381be9: xor    eax,eax
    0x2381beb: add    rsp,0xd0
    0x2381bf2: pop    rbx
    0x2381bf3: pop    r14
    0x2381bf5: pop    r15
    0x2381bf7: ret
    0x2381bf8: mov    rbx,rax
    0x2381bfb: mov    rdi,rsp
    0x2381bfe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381c03: jmp    2381c08
    0x2381c05: mov    rbx,rax
    0x2381c08: lea    rdi,[rsp+0x40]
    0x2381c0d: call   1f77650 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::~function()@plt>
    0x2381c12: jmp    2381c52
    0x2381c14: mov    rbx,rax
    0x2381c17: mov    rdi,rsp
    0x2381c1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381c1f: jmp    2381c24
    0x2381c21: mov    rbx,rax
    0x2381c24: lea    rdi,[rsp+0x70]
    0x2381c29: call   1f78740 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::~function()@plt>
    0x2381c2e: jmp    2381c52
    0x2381c30: mov    rbx,rax
    0x2381c33: mov    rdi,rsp
    0x2381c36: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381c3b: jmp    2381c40
    0x2381c3d: mov    rbx,rax
    0x2381c40: lea    rdi,[rsp+0xa0]
    0x2381c48: call   1f78740 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)>::~function()@plt>
    0x2381c4d: jmp    2381c52
    0x2381c4f: mov    rbx,rax
    0x2381c52: lea    rdi,[rsp+0x20]
    0x2381c57: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2381c5c: mov    rdi,rbx
    0x2381c5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2381a50";
}
// XP2 pending 0x2381da0
GameEffects::RequirementState GameEffects::Requirements::PlayerHasFeature::Test() {
    /* XP2 assembly
    0x2381da0: push   rbp
    0x2381da1: push   r15
    0x2381da3: push   r14
    0x2381da5: push   r13
    0x2381da7: push   r12
    0x2381da9: push   rbx
    0x2381daa: sub    rsp,0x48
    0x2381dae: mov    r15,rdi
    0x2381db1: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2381db6: mov    rdi,QWORD PTR [rax]
    0x2381db9: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2381dbe: mov    ecx,0x1
    0x2381dc3: test   rax,rax
    0x2381dc6: je     2381f17
    0x2381dcc: mov    rcx,QWORD PTR [rax]
    0x2381dcf: mov    rdi,rax
    0x2381dd2: call   QWORD PTR [rcx+0x8]
    0x2381dd5: mov    rbx,rax
    0x2381dd8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2381ddd: mov    rbp,rax
    0x2381de0: mov    rdi,rbp
    0x2381de3: call   1f6b730 <GameCore::Map::Instance::GetCityPlots()@plt>
    0x2381de8: mov    r14,rax
    0x2381deb: mov    rdi,rbx
    0x2381dee: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2381df3: mov    rdi,rax
    0x2381df6: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2381dfb: mov    QWORD PTR [rsp+0x8],rax
    0x2381e00: mov    QWORD PTR [rsp+0x18],rbx
    0x2381e05: mov    rdi,rbx
    0x2381e08: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2381e0d: mov    rdi,rax
    0x2381e10: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2381e15: mov    QWORD PTR [rsp+0x28],rax
    0x2381e1a: lea    rdi,[rsp+0x8]
    0x2381e1f: lea    rsi,[rsp+0x28]
    0x2381e24: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2381e29: test   al,al
    0x2381e2b: je     2381f04
    0x2381e31: lea    r13,[rsp+0x28]
    0x2381e36: lea    r12,[rsp+0x8]
    0x2381e3b: lea    rbx,[rsp+0x20]
    0x2381e40: mov    QWORD PTR [rsp+0x10],r14
    0x2381e45: mov    rdi,r13
    0x2381e48: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2381e4d: mov    rdi,r12
    0x2381e50: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2381e55: mov    rdi,rbx
    0x2381e58: mov    rsi,rax
    0x2381e5b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2381e60: mov    rdi,r14
    0x2381e63: mov    rsi,rbx
    0x2381e66: mov    rdx,r13
    0x2381e69: call   1ec8090 <GameCore::Map::CityPlots::GetPurchasedPlots(GameCore::Player::CityID const&, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2381e6e: mov    rbx,r12
    0x2381e71: mov    rdi,r13
    0x2381e74: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2381e79: mov    r12,rax
    0x2381e7c: mov    rdi,r13
    0x2381e7f: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2381e84: mov    r14,rax
    0x2381e87: cmp    r12,r14
    0x2381e8a: je     2381ebd
    0x2381e8c: nop    DWORD PTR [rax+0x0]
    0x2381e90: mov    esi,DWORD PTR [r12]
    0x2381e94: mov    rax,QWORD PTR [rbp+0x0]
    0x2381e98: mov    rdi,rbp
    0x2381e9b: call   QWORD PTR [rax+0x48]
    0x2381e9e: test   rax,rax
    0x2381ea1: je     2381eb4
    0x2381ea3: mov    rdi,rax
    0x2381ea6: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2381eab: cmp    eax,DWORD PTR [r15+0xbc]
    0x2381eb2: je     2381f0b
    0x2381eb4: add    r12,0x4
    0x2381eb8: cmp    r14,r12
    0x2381ebb: jne    2381e90
    0x2381ebd: mov    rdi,r13
    0x2381ec0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2381ec5: mov    r12,rbx
    0x2381ec8: mov    rdi,r12
    0x2381ecb: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2381ed0: mov    rdi,QWORD PTR [rsp+0x18]
    0x2381ed5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2381eda: mov    rdi,rax
    0x2381edd: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2381ee2: mov    QWORD PTR [rsp+0x28],rax
    0x2381ee7: mov    rdi,r12
    0x2381eea: mov    rsi,r13
    0x2381eed: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2381ef2: test   al,al
    0x2381ef4: mov    r14,QWORD PTR [rsp+0x10]
    0x2381ef9: lea    rbx,[rsp+0x20]
    0x2381efe: jne    2381e45
    0x2381f04: mov    ecx,0x1
    0x2381f09: jmp    2381f17
    0x2381f0b: lea    rdi,[rsp+0x28]
    0x2381f10: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2381f15: xor    ecx,ecx
    0x2381f17: mov    eax,ecx
    0x2381f19: add    rsp,0x48
    0x2381f1d: pop    rbx
    0x2381f1e: pop    r12
    0x2381f20: pop    r13
    0x2381f22: pop    r14
    0x2381f24: pop    r15
    0x2381f26: pop    rbp
    0x2381f27: ret
    0x2381f28: jmp    2381f2a
    0x2381f2a: mov    rbx,rax
    0x2381f2d: lea    rdi,[rsp+0x28]
    0x2381f32: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2381f37: mov    rdi,rbx
    0x2381f3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2381da0";
}
// XP2 pending 0x2381f40
void GameEffects::Requirements::PlayerHasFeature::OnFeatureChanged(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes Feature) {
    /* XP2 assembly
    0x2381f40: push   rbp
    0x2381f41: push   rbx
    0x2381f42: push   rax
    0x2381f43: mov    rbx,rdi
    0x2381f46: cmp    DWORD PTR [rbx+0xbc],edx
    0x2381f4c: jne    2381f6e
    0x2381f4e: mov    ebp,DWORD PTR [rbx+0xb8]
    0x2381f54: mov    rdi,rsi
    0x2381f57: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2381f5c: cmp    ebp,eax
    0x2381f5e: jne    2381f6e
    0x2381f60: mov    rdi,rbx
    0x2381f63: add    rsp,0x8
    0x2381f67: pop    rbx
    0x2381f68: pop    rbp
    0x2381f69: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x2381f6e: add    rsp,0x8
    0x2381f72: pop    rbx
    0x2381f73: pop    rbp
    0x2381f74: ret
    */
    throw "TODO: reconstruct 0x2381f40";
}
#endif // XP2 scaffold
