
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasHighestScore
// XP2 pending 0x2382c10
GameEffects::Requirements::PlayerHasHighestScore::~PlayerHasHighestScore() {
    /* XP2 assembly
    0x2382c10: push   r15
    0x2382c12: push   r14
    0x2382c14: push   rbx
    0x2382c15: mov    rbx,rdi
    0x2382c18: mov    rax,QWORD PTR [rip+0x1783fd1]        # 3b06bf0 <vtable for GameEffects::Requirements::PlayerHasHighestScore+0xda170>
    0x2382c1f: add    rax,0x10
    0x2382c23: mov    QWORD PTR [rbx],rax
    0x2382c26: lea    r14,[rbx+0x88]
    0x2382c2d: mov    rdi,r14
    0x2382c30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2382c35: mov    rdi,r14
    0x2382c38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2382c3d: mov    rdi,rbx
    0x2382c40: pop    rbx
    0x2382c41: pop    r14
    0x2382c43: pop    r15
    0x2382c45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2382c4a: mov    r15,rax
    0x2382c4d: mov    rdi,r14
    0x2382c50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2382c55: mov    rdi,rbx
    0x2382c58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2382c5d: mov    rdi,r15
    0x2382c60: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2382c10";
}
// XP2 pending 0x2382c70
GameEffects::Requirements::PlayerHasHighestScore::~PlayerHasHighestScore() {
    /* XP2 assembly
    0x2382c70: push   rbx
    0x2382c71: mov    rbx,rdi
    0x2382c74: call   1f0ce70 <GameEffects::Requirements::PlayerHasHighestScore::~PlayerHasHighestScore()@plt>
    0x2382c79: mov    rdi,rbx
    0x2382c7c: pop    rbx
    0x2382c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2382c70";
}
// XP2 pending 0x2382b50
void GameEffects::Requirements::PlayerHasHighestScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2382b50: ret
    */
    throw "TODO: reconstruct 0x2382b50";
}
// XP2 pending 0x2382b60
bool GameEffects::Requirements::PlayerHasHighestScore::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2382b60: push   r15
    0x2382b62: push   r14
    0x2382b64: push   rbx
    0x2382b65: sub    rsp,0x40
    0x2382b69: mov    rbx,rdi
    0x2382b6c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2382b71: lea    r14,[rax+0x990]
    0x2382b78: lea    r15,[rsp+0x10]
    0x2382b7d: mov    rdi,r15
    0x2382b80: mov    rsi,rbx
    0x2382b83: call   2382bf0 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::PlayerHasHighestScore::OnInitialize(GameEffects::RequirementParameters const&)::$_183, void>(GameEffects::Requirements::PlayerHasHighestScore::OnInitialize(GameEffects::RequirementParameters const&)::$_183)>
    0x2382b88: mov    rdi,rsp
    0x2382b8b: mov    rsi,r14
    0x2382b8e: mov    rdx,r15
    0x2382b91: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2382b96: add    rbx,0x88
    0x2382b9d: mov    rsi,rsp
    0x2382ba0: mov    rdi,rbx
    0x2382ba3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2382ba8: mov    rdi,rsp
    0x2382bab: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2382bb0: lea    rdi,[rsp+0x10]
    0x2382bb5: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2382bba: mov    al,0x1
    0x2382bbc: add    rsp,0x40
    0x2382bc0: pop    rbx
    0x2382bc1: pop    r14
    0x2382bc3: pop    r15
    0x2382bc5: ret
    0x2382bc6: mov    rbx,rax
    0x2382bc9: mov    rdi,rsp
    0x2382bcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2382bd1: jmp    2382bd6
    0x2382bd3: mov    rbx,rax
    0x2382bd6: lea    rdi,[rsp+0x10]
    0x2382bdb: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2382be0: mov    rdi,rbx
    0x2382be3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2382b60";
}
// XP2 pending 0x2382c90
GameEffects::RequirementState GameEffects::Requirements::PlayerHasHighestScore::Test() {
    /* XP2 assembly
    0x2382c90: push   rbp
    0x2382c91: push   r15
    0x2382c93: push   r14
    0x2382c95: push   r13
    0x2382c97: push   r12
    0x2382c99: push   rbx
    0x2382c9a: sub    rsp,0x48
    0x2382c9e: mov    rbp,rdi
    0x2382ca1: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2382ca6: mov    rdi,QWORD PTR [rax]
    0x2382ca9: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2382cae: mov    rbx,rax
    0x2382cb1: mov    r12d,0x1
    0x2382cb7: test   rbx,rbx
    0x2382cba: je     2382d58
    0x2382cc0: mov    rdi,rbp
    0x2382cc3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2382cc8: mov    rbp,rax
    0x2382ccb: mov    rdi,QWORD PTR [rbp+0x0]
    0x2382ccf: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2382cd4: test   rax,rax
    0x2382cd7: jne    2382ce7
    0x2382cd9: mov    rdi,QWORD PTR [rbp+0x0]
    0x2382cdd: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2382ce2: test   rax,rax
    0x2382ce5: je     2382d58
    0x2382ce7: mov    rcx,QWORD PTR [rax]
    0x2382cea: mov    rdi,rax
    0x2382ced: call   QWORD PTR [rcx+0x10]
    0x2382cf0: mov    DWORD PTR [rsp+0xc],eax
    0x2382cf4: mov    rax,QWORD PTR [rbx]
    0x2382cf7: mov    rdi,rbx
    0x2382cfa: call   QWORD PTR [rax+0x8]
    0x2382cfd: test   rax,rax
    0x2382d00: je     2382d58
    0x2382d02: mov    rdi,rax
    0x2382d05: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2382d0a: mov    rdi,rax
    0x2382d0d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2382d12: mov    r14,rax
    0x2382d15: mov    rdi,r14
    0x2382d18: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2382d1d: mov    rbx,rax
    0x2382d20: mov    rdi,r14
    0x2382d23: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2382d28: mov    rbp,rax
    0x2382d2b: lea    rax,[rsp+0xc]
    0x2382d30: mov    QWORD PTR [rsp+0x10],rax
    0x2382d35: cmp    rbx,rbp
    0x2382d38: je     2382d58
    0x2382d3a: lea    r15,[rsp+0x10]
    0x2382d3f: nop
    0x2382d40: mov    rsi,QWORD PTR [rbx]
    0x2382d43: mov    rdi,r15
    0x2382d46: call   2402620 <GameEffects::Requirements::PlayerHasHighestScore::Test()::$_185::operator()(GameCore::Player::Instance const*) const>
    0x2382d4b: test   al,al
    0x2382d4d: jne    2382d6a
    0x2382d4f: add    rbx,0x8
    0x2382d53: cmp    rbp,rbx
    0x2382d56: jne    2382d40
    0x2382d58: mov    eax,r12d
    0x2382d5b: add    rsp,0x48
    0x2382d5f: pop    rbx
    0x2382d60: pop    r12
    0x2382d62: pop    r13
    0x2382d64: pop    r14
    0x2382d66: pop    r15
    0x2382d68: pop    rbp
    0x2382d69: ret
    0x2382d6a: xorps  xmm0,xmm0
    0x2382d6d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2382d72: mov    QWORD PTR [rsp+0x20],0x0
    0x2382d7b: mov    rdi,r14
    0x2382d7e: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2382d83: mov    esi,eax
    0x2382d85: lea    rdi,[rsp+0x10]
    0x2382d8a: call   1ef3780 <std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >::reserve(unsigned long)@plt>
    0x2382d8f: mov    rdi,r14
    0x2382d92: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2382d97: mov    rbx,rax
    0x2382d9a: mov    rdi,r14
    0x2382d9d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2382da2: mov    rbp,rax
    0x2382da5: cmp    rbx,rbp
    0x2382da8: je     2382e14
    0x2382daa: lea    r14,[rsp+0x30]
    0x2382daf: lea    r15,[rsp+0x28]
    0x2382db4: lea    r13,[rsp+0x10]
    0x2382db9: nop    DWORD PTR [rax+0x0]
    0x2382dc0: mov    rdi,QWORD PTR [rbx]
    0x2382dc3: call   2402640 <GameEffects::Requirements::PlayerHasHighestScore::Test()::$_186::operator()(GameCore::Player::Instance const*) const>
    0x2382dc8: mov    QWORD PTR [rsp+0x28],rax
    0x2382dcd: mov    rdi,r14
    0x2382dd0: mov    esi,edx
    0x2382dd2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2382dd7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2382ddc: cmp    rdi,QWORD PTR [rsp+0x20]
    0x2382de1: jae    2382e00
    0x2382de3: mov    rsi,r15
    0x2382de6: call   1ef6b10 <std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >::tuple(std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >&&)@plt>
    0x2382deb: add    QWORD PTR [rsp+0x18],0x10
    0x2382df1: jmp    2382e0b
    0x2382df3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2382e00: mov    rdi,r13
    0x2382e03: mov    rsi,r15
    0x2382e06: call   1efce00 <void std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >::__push_back_slow_path<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > >(std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >&&)@plt>
    0x2382e0b: add    rbx,0x8
    0x2382e0f: cmp    rbp,rbx
    0x2382e12: jne    2382dc0
    0x2382e14: lea    rsi,[rsp+0x10]
    0x2382e19: call   1f07990 <GameEffects::Requirements::PlayerHasHighestScore::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&)@plt>
    0x2382e1e: mov    edx,DWORD PTR [rsp+0xc]
    0x2382e22: lea    rsi,[rsp+0x10]
    0x2382e27: call   1ea8a00 <GameEffects::Requirements::PlayerHasHighestScore::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&, GameCore::PlayerTypes) const@plt>
    0x2382e2c: test   al,al
    0x2382e2e: je     2382f8d
    0x2382e34: mov    rax,QWORD PTR [rsp+0x18]
    0x2382e39: sub    rax,QWORD PTR [rsp+0x10]
    0x2382e3e: xor    ebp,ebp
    0x2382e40: mov    ebx,0x0
    0x2382e45: cmp    rax,0x10
    0x2382e49: je     2382f90
    0x2382e4f: call   1ea61b0 <GameCore::Definitions::GetScoringLineItemDefinitions()@plt>
    0x2382e54: mov    rbx,rax
    0x2382e57: mov    rdi,rbx
    0x2382e5a: call   1fb02f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::begin() const@plt>
    0x2382e5f: mov    rbp,rax
    0x2382e62: mov    rdi,rbx
    0x2382e65: call   1e7ad20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::end() const@plt>
    0x2382e6a: lea    rdi,[rsp+0x28]
    0x2382e6f: mov    rsi,rbp
    0x2382e72: mov    rdx,rax
    0x2382e75: call   1e57660 <std::__1::vector<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::vector<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >(std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*>, std::__1::enable_if<__is_forward_iterator<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >::value&&is_constructible<GameCore::Definition::ScoringLineItem const*, std::__1::iterator_traits<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >::reference>::value, std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*> >::type)@plt>
    0x2382e7a: mov    rdi,QWORD PTR [rsp+0x28]
    0x2382e7f: mov    rsi,QWORD PTR [rsp+0x30]
    0x2382e84: call   23830d0 <void ASL::StdLib::Sort::sort<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem const**>, GameEffects::Requirements::PlayerHasHighestScore::Test()::$_187>(std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem const**>, std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem const**>, GameEffects::Requirements::PlayerHasHighestScore::Test()::$_187)>
    0x2382e89: mov    rbp,QWORD PTR [rsp+0x28]
    0x2382e8e: mov    r14,QWORD PTR [rsp+0x30]
    0x2382e93: mov    rbx,QWORD PTR [rsp+0x10]
    0x2382e98: mov    r13,QWORD PTR [rsp+0x18]
    0x2382e9d: cmp    rbp,r14
    0x2382ea0: je     2382f24
    0x2382ea6: lea    r15,[rsp+0x40]
    0x2382eab: mov    QWORD PTR [rsp+0x40],rbp
    0x2382eb0: cmp    rbx,r13
    0x2382eb3: je     2382ee2
    0x2382eb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2382ec0: mov    rdi,r15
    0x2382ec3: mov    rsi,rbx
    0x2382ec6: call   2402ea0 <GameEffects::Requirements::PlayerHasHighestScore::Test()::$_188::operator()(std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >&) const>
    0x2382ecb: mov    QWORD PTR [rbx],rax
    0x2382ece: lea    rdi,[rbx+0x8]
    0x2382ed2: mov    esi,edx
    0x2382ed4: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2382ed9: add    rbx,0x10
    0x2382edd: cmp    rbx,r13
    0x2382ee0: jne    2382ec0
    0x2382ee2: lea    rbx,[rsp+0x10]
    0x2382ee7: mov    rsi,rbx
    0x2382eea: call   1f07990 <GameEffects::Requirements::PlayerHasHighestScore::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&)@plt>
    0x2382eef: mov    edx,DWORD PTR [rsp+0xc]
    0x2382ef3: mov    rsi,rbx
    0x2382ef6: call   1ea8a00 <GameEffects::Requirements::PlayerHasHighestScore::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&, GameCore::PlayerTypes) const@plt>
    0x2382efb: xor    ebx,ebx
    0x2382efd: test   al,al
    0x2382eff: je     2382f77
    0x2382f01: mov    rax,QWORD PTR [rsp+0x18]
    0x2382f06: sub    rax,QWORD PTR [rsp+0x10]
    0x2382f0b: cmp    rax,0x10
    0x2382f0f: je     2382f7c
    0x2382f11: add    rbp,0x8
    0x2382f15: mov    rbx,QWORD PTR [rsp+0x10]
    0x2382f1a: mov    r13,QWORD PTR [rsp+0x18]
    0x2382f1f: cmp    rbp,r14
    0x2382f22: jne    2382eab
    0x2382f24: cmp    rbx,r13
    0x2382f27: je     2382f56
    0x2382f29: lea    rbp,[rbx+0x10]
    0x2382f2d: cmp    rbp,r13
    0x2382f30: je     2382f56
    0x2382f32: mov    r14,rbx
    0x2382f35: mov    rdi,rbp
    0x2382f38: mov    rsi,r14
    0x2382f3b: call   23f8ff0 <GameEffects::Requirements::PlayerHasHighestScore::Test()::$_184::operator()(std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const&, std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const&) const>
    0x2382f40: mov    rbx,rbp
    0x2382f43: test   al,al
    0x2382f45: jne    2382f4a
    0x2382f47: mov    rbx,r14
    0x2382f4a: add    rbp,0x10
    0x2382f4e: mov    r14,rbx
    0x2382f51: cmp    r13,rbp
    0x2382f54: jne    2382f35
    0x2382f56: cmp    QWORD PTR [rsp+0x18],rbx
    0x2382f5b: je     2382f72
    0x2382f5d: mov    rdi,QWORD PTR [rbx]
    0x2382f60: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2382f65: xor    ebp,ebp
    0x2382f67: mov    ebx,0x0
    0x2382f6c: cmp    eax,DWORD PTR [rsp+0xc]
    0x2382f70: je     2382f7e
    0x2382f72: mov    bpl,0x1
    0x2382f75: jmp    2382f7e
    0x2382f77: mov    ebx,0x1
    0x2382f7c: xor    ebp,ebp
    0x2382f7e: lea    rdi,[rsp+0x28]
    0x2382f83: call   1e34f30 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::~__vector_base()@plt>
    0x2382f88: test   bpl,bpl
    0x2382f8b: je     2382fab
    0x2382f8d: mov    bpl,0x1
    0x2382f90: lea    rdi,[rsp+0x10]
    0x2382f95: call   1e2c020 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2382f9a: test   bpl,bpl
    0x2382f9d: jne    2382d58
    0x2382fa3: mov    r12d,ebx
    0x2382fa6: jmp    2382d58
    0x2382fab: xor    ebp,ebp
    0x2382fad: jmp    2382f90
    0x2382faf: jmp    2382fbd
    0x2382fb1: jmp    2382fbd
    0x2382fb3: jmp    2382fcc
    0x2382fb5: jmp    2382fcc
    0x2382fb7: jmp    2382fcc
    0x2382fb9: jmp    2382fbd
    0x2382fbb: jmp    2382fbd
    0x2382fbd: mov    rbx,rax
    0x2382fc0: lea    rdi,[rsp+0x28]
    0x2382fc5: call   1e34f30 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::~__vector_base()@plt>
    0x2382fca: jmp    2382fcf
    0x2382fcc: mov    rbx,rax
    0x2382fcf: lea    rdi,[rsp+0x10]
    0x2382fd4: call   1e2c020 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >::~__vector_base()@plt>
    0x2382fd9: mov    rdi,rbx
    0x2382fdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2382c90";
}
// XP2 pending 0x23830e0
void GameEffects::Requirements::PlayerHasHighestScore::OnGameTurnIncremented() {
    /* XP2 assembly
    0x23830e0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23830e0";
}
// XP2 pending 0x2382ff0
void GameEffects::Requirements::PlayerHasHighestScore::FilterByHighestScore(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores) {
    /* XP2 assembly
    0x2382ff0: push   r15
    0x2382ff2: push   r14
    0x2382ff4: push   r12
    0x2382ff6: push   rbx
    0x2382ff7: push   rax
    0x2382ff8: mov    r14,rsi
    0x2382ffb: mov    rsi,QWORD PTR [r14]
    0x2382ffe: mov    r12,QWORD PTR [r14+0x8]
    0x2383002: cmp    rsi,r12
    0x2383005: je     2383041
    0x2383007: mov    rbx,rsi
    0x238300a: add    rbx,0x10
    0x238300e: cmp    rbx,r12
    0x2383011: je     2383041
    0x2383013: mov    r15,rsi
    0x2383016: cs nop WORD PTR [rax+rax*1+0x0]
    0x2383020: mov    rdi,r15
    0x2383023: mov    rsi,rbx
    0x2383026: call   23f9020 <GameEffects::Requirements::PlayerHasHighestScore::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&)::$_189::operator()(std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const&, std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const&) const>
    0x238302b: mov    rsi,rbx
    0x238302e: test   al,al
    0x2383030: jne    2383035
    0x2383032: mov    rsi,r15
    0x2383035: add    rbx,0x10
    0x2383039: mov    r15,rsi
    0x238303c: cmp    r12,rbx
    0x238303f: jne    2383020
    0x2383041: cmp    QWORD PTR [r14+0x8],rsi
    0x2383045: je     2383074
    0x2383047: add    rsi,0x8
    0x238304b: mov    rbx,rsp
    0x238304e: mov    rdi,rbx
    0x2383051: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2383056: mov    rdi,QWORD PTR [r14]
    0x2383059: mov    rsi,QWORD PTR [r14+0x8]
    0x238305d: mov    rdx,rbx
    0x2383060: call   23830f0 <std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >*> std::__1::remove_if<std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >*>, GameEffects::Requirements::PlayerHasHighestScore::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&)::$_190>(std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >*>, std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >*>, GameEffects::Requirements::PlayerHasHighestScore::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&)::$_190)>
    0x2383065: mov    rdx,QWORD PTR [r14+0x8]
    0x2383069: mov    rdi,r14
    0x238306c: mov    rsi,rax
    0x238306f: call   1e79420 <std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >::erase(std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const*>, std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const*>)@plt>
    0x2383074: add    rsp,0x8
    0x2383078: pop    rbx
    0x2383079: pop    r12
    0x238307b: pop    r14
    0x238307d: pop    r15
    0x238307f: ret
    */
    throw "TODO: reconstruct 0x2382ff0";
}
// XP2 pending 0x2383080
bool GameEffects::Requirements::PlayerHasHighestScore::ContainsPlayer(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores, GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2383080: push   r15
    0x2383082: push   r14
    0x2383084: push   rbx
    0x2383085: sub    rsp,0x10
    0x2383089: mov    rbx,QWORD PTR [rsi]
    0x238308c: mov    r15,QWORD PTR [rsi+0x8]
    0x2383090: mov    DWORD PTR [rsp+0x8],edx
    0x2383094: cmp    rbx,r15
    0x2383097: je     23830b8
    0x2383099: lea    r14,[rsp+0x8]
    0x238309e: xchg   ax,ax
    0x23830a0: mov    rdi,r14
    0x23830a3: mov    rsi,rbx
    0x23830a6: call   2402ee0 <GameEffects::Requirements::PlayerHasHighestScore::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> >, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > > >&, GameCore::PlayerTypes) const::$_191::operator()(std::__1::tuple<GameCore::Player::Instance const*, FixedPointT<8u> > const&) const>
    0x23830ab: test   al,al
    0x23830ad: jne    23830bc
    0x23830af: add    rbx,0x10
    0x23830b3: cmp    r15,rbx
    0x23830b6: jne    23830a0
    0x23830b8: xor    eax,eax
    0x23830ba: jmp    23830be
    0x23830bc: mov    al,0x1
    0x23830be: add    rsp,0x10
    0x23830c2: pop    rbx
    0x23830c3: pop    r14
    0x23830c5: pop    r15
    0x23830c7: ret
    */
    throw "TODO: reconstruct 0x2383080";
}
#endif // XP2 scaffold
