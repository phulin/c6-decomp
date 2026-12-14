
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDominationVictory
// XP2 pending 0x23bab40
GameEffects::Requirements::PlayerDominationVictory::~PlayerDominationVictory() {
    /* XP2 assembly
    0x23bab40: push   r15
    0x23bab42: push   r14
    0x23bab44: push   r13
    0x23bab46: push   r12
    0x23bab48: push   rbx
    0x23bab49: mov    r13,rdi
    0x23bab4c: mov    rax,QWORD PTR [rip+0x17663c5]        # 3b20f18 <vtable for GameEffects::Requirements::PlayerDominationVictory+0xedb68>
    0x23bab53: add    rax,0x10
    0x23bab57: mov    QWORD PTR [r13+0x0],rax
    0x23bab5b: lea    r14,[r13+0x90]
    0x23bab62: mov    rdi,r14
    0x23bab65: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bab6a: lea    r15,[r13+0xa0]
    0x23bab71: mov    rdi,r15
    0x23bab74: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bab79: lea    r12,[r13+0xb0]
    0x23bab80: mov    rdi,r12
    0x23bab83: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bab88: lea    rbx,[r13+0xc0]
    0x23bab8f: mov    rdi,rbx
    0x23bab92: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bab97: mov    rdi,rbx
    0x23bab9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bab9f: mov    rdi,r12
    0x23baba2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23baba7: mov    rdi,r15
    0x23babaa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23babaf: mov    rdi,r14
    0x23babb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23babb7: mov    rdi,r13
    0x23babba: pop    rbx
    0x23babbb: pop    r12
    0x23babbd: pop    r13
    0x23babbf: pop    r14
    0x23babc1: pop    r15
    0x23babc3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23babc8: mov    rbx,rax
    0x23babcb: lea    rdi,[r13+0xc0]
    0x23babd2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23babd7: lea    rdi,[r13+0xb0]
    0x23babde: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23babe3: lea    rdi,[r13+0xa0]
    0x23babea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23babef: mov    rdi,r14
    0x23babf2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23babf7: mov    rdi,r13
    0x23babfa: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23babff: mov    rdi,rbx
    0x23bac02: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bab40";
}
// XP2 pending 0x23bac10
GameEffects::Requirements::PlayerDominationVictory::~PlayerDominationVictory() {
    /* XP2 assembly
    0x23bac10: push   rbx
    0x23bac11: mov    rbx,rdi
    0x23bac14: call   1ee0710 <GameEffects::Requirements::PlayerDominationVictory::~PlayerDominationVictory()@plt>
    0x23bac19: mov    rdi,rbx
    0x23bac1c: pop    rbx
    0x23bac1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bac10";
}
// XP2 pending 0x23ba690
void GameEffects::Requirements::PlayerDominationVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ba690: ret
    */
    throw "TODO: reconstruct 0x23ba690";
}
// XP2 pending 0x23ba6a0
bool GameEffects::Requirements::PlayerDominationVictory::GetProgress(int & current, int & total) const {
    /* XP2 assembly
    0x23ba6a0: push   rbp
    0x23ba6a1: push   r15
    0x23ba6a3: push   r14
    0x23ba6a5: push   r13
    0x23ba6a7: push   r12
    0x23ba6a9: push   rbx
    0x23ba6aa: sub    rsp,0x48
    0x23ba6ae: mov    QWORD PTR [rsp],rdx
    0x23ba6b2: mov    QWORD PTR [rsp+0x10],rsi
    0x23ba6b7: mov    QWORD PTR [rsp+0x28],rdi
    0x23ba6bc: cmp    DWORD PTR [rdi+0x88],0xffffffff
    0x23ba6c3: je     23ba888
    0x23ba6c9: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23ba6ce: mov    rbx,rax
    0x23ba6d1: mov    rdi,rbx
    0x23ba6d4: call   1e4ff40 <GameCore::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x23ba6d9: mov    QWORD PTR [rsp+0x30],rax
    0x23ba6de: mov    rdi,rbx
    0x23ba6e1: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x23ba6e6: mov    rbx,rax
    0x23ba6e9: mov    rdi,rbx
    0x23ba6ec: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x23ba6f1: test   eax,eax
    0x23ba6f3: je     23ba888
    0x23ba6f9: mov    rax,QWORD PTR [rsp+0x10]
    0x23ba6fe: mov    DWORD PTR [rax],0x0
    0x23ba704: mov    rax,QWORD PTR [rsp]
    0x23ba708: mov    DWORD PTR [rax],0x0
    0x23ba70e: mov    rdi,rbx
    0x23ba711: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23ba716: mov    rbp,rax
    0x23ba719: mov    rdi,rbx
    0x23ba71c: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23ba721: mov    rcx,rax
    0x23ba724: mov    al,0x1
    0x23ba726: mov    QWORD PTR [rsp+0x20],rcx
    0x23ba72b: cmp    rbp,rcx
    0x23ba72e: mov    rcx,rbp
    0x23ba731: je     23ba88a
    0x23ba737: lea    r14,[rsp+0x40]
    0x23ba73c: lea    rbp,[rsp+0x38]
    0x23ba741: lea    r15,[rsp+0x8]
    0x23ba746: cs nop WORD PTR [rax+rax*1+0x0]
    0x23ba750: mov    rdi,QWORD PTR [rcx]
    0x23ba753: mov    rbx,rcx
    0x23ba756: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23ba75b: mov    r12,rax
    0x23ba75e: mov    QWORD PTR [rsp+0x18],rbx
    0x23ba763: mov    rdi,QWORD PTR [rbx]
    0x23ba766: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23ba76b: test   al,al
    0x23ba76d: je     23ba782
    0x23ba76f: mov    rdi,r12
    0x23ba772: call   1f46cb0 <GameCore::Player::Cities::HasEverBuiltACity() const@plt>
    0x23ba777: test   al,al
    0x23ba779: jne    23ba782
    0x23ba77b: mov    rax,QWORD PTR [rsp]
    0x23ba77f: add    DWORD PTR [rax],0x1
    0x23ba782: mov    rdi,r12
    0x23ba785: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x23ba78a: mov    QWORD PTR [rsp+0x40],rax
    0x23ba78f: mov    rdi,r12
    0x23ba792: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x23ba797: mov    QWORD PTR [rsp+0x38],rax
    0x23ba79c: jmp    23ba7a8
    0x23ba79e: xchg   ax,ax
    0x23ba7a0: mov    rdi,r14
    0x23ba7a3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23ba7a8: mov    rdi,r14
    0x23ba7ab: mov    rsi,rbp
    0x23ba7ae: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23ba7b3: test   al,al
    0x23ba7b5: je     23ba870
    0x23ba7bb: mov    rdi,r14
    0x23ba7be: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23ba7c3: mov    rbx,rax
    0x23ba7c6: mov    rdi,rbx
    0x23ba7c9: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x23ba7ce: test   al,al
    0x23ba7d0: je     23ba7de
    0x23ba7d2: mov    rdi,rbx
    0x23ba7d5: call   1e299c0 <GameCore::City::Instance::IsTransferring() const@plt>
    0x23ba7da: test   al,al
    0x23ba7dc: je     23ba7a0
    0x23ba7de: mov    rdi,rbx
    0x23ba7e1: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x23ba7e6: test   al,al
    0x23ba7e8: je     23ba7a0
    0x23ba7ea: mov    rdi,rbx
    0x23ba7ed: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x23ba7f2: mov    r13d,eax
    0x23ba7f5: mov    rbx,QWORD PTR [rsp+0x30]
    0x23ba7fa: mov    rdi,rbx
    0x23ba7fd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23ba802: mov    r12,rax
    0x23ba805: mov    rdi,rbx
    0x23ba808: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23ba80d: mov    rbx,rax
    0x23ba810: mov    DWORD PTR [rsp+0x8],r13d
    0x23ba815: cmp    r12,rbx
    0x23ba818: je     23ba7a0
    0x23ba81a: nop    WORD PTR [rax+rax*1+0x0]
    0x23ba820: mov    esi,DWORD PTR [r12]
    0x23ba824: mov    rdi,r15
    0x23ba827: call   2412d40 <GameEffects::Requirements::PlayerDominationVictory::GetProgress(int&, int&) const::$_454::operator()(GameCore::PlayerTypes) const>
    0x23ba82c: test   al,al
    0x23ba82e: jne    23ba83e
    0x23ba830: add    r12,0x4
    0x23ba834: cmp    rbx,r12
    0x23ba837: jne    23ba820
    0x23ba839: jmp    23ba7a0
    0x23ba83e: mov    rax,QWORD PTR [rsp+0x18]
    0x23ba843: mov    rdi,QWORD PTR [rax]
    0x23ba846: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23ba84b: mov    rcx,QWORD PTR [rsp+0x28]
    0x23ba850: cmp    eax,DWORD PTR [rcx+0x88]
    0x23ba856: jne    23ba860
    0x23ba858: mov    rax,QWORD PTR [rsp+0x10]
    0x23ba85d: add    DWORD PTR [rax],0x1
    0x23ba860: mov    rax,QWORD PTR [rsp]
    0x23ba864: add    DWORD PTR [rax],0x1
    0x23ba867: jmp    23ba7a0
    0x23ba86c: nop    DWORD PTR [rax+0x0]
    0x23ba870: mov    rcx,QWORD PTR [rsp+0x18]
    0x23ba875: add    rcx,0x8
    0x23ba879: cmp    rcx,QWORD PTR [rsp+0x20]
    0x23ba87e: jne    23ba750
    0x23ba884: mov    al,0x1
    0x23ba886: jmp    23ba88a
    0x23ba888: xor    eax,eax
    0x23ba88a: add    rsp,0x48
    0x23ba88e: pop    rbx
    0x23ba88f: pop    r12
    0x23ba891: pop    r13
    0x23ba893: pop    r14
    0x23ba895: pop    r15
    0x23ba897: pop    rbp
    0x23ba898: ret
    */
    throw "TODO: reconstruct 0x23ba6a0";
}
// XP2 pending 0x23ba8a0
bool GameEffects::Requirements::PlayerDominationVictory::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23ba8a0: push   r15
    0x23ba8a2: push   r14
    0x23ba8a4: push   rbx
    0x23ba8a5: sub    rsp,0xf0
    0x23ba8ac: mov    rbx,rdi
    0x23ba8af: lea    rdi,[rsp+0x10]
    0x23ba8b4: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23ba8b9: mov    rdi,rbx
    0x23ba8bc: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23ba8c1: mov    rdi,QWORD PTR [rax]
    0x23ba8c4: test   rdi,rdi
    0x23ba8c7: je     23ba8e2
    0x23ba8c9: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23ba8ce: test   rax,rax
    0x23ba8d1: je     23ba8e2
    0x23ba8d3: mov    rcx,QWORD PTR [rax]
    0x23ba8d6: mov    rdi,rax
    0x23ba8d9: call   QWORD PTR [rcx+0x10]
    0x23ba8dc: mov    DWORD PTR [rbx+0x88],eax
    0x23ba8e2: cmp    DWORD PTR [rbx+0x88],0xffffffff
    0x23ba8e9: je     23baa15
    0x23ba8ef: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23ba8f4: mov    r14,rax
    0x23ba8f7: lea    r15,[rsp+0xc0]
    0x23ba8ff: mov    rdi,r15
    0x23ba902: mov    rsi,rbx
    0x23ba905: call   23baac0 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_455, void>(GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_455)>
    0x23ba90a: lea    rsi,[r14+0x288]
    0x23ba911: mov    rdi,rsp
    0x23ba914: mov    rdx,r15
    0x23ba917: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x23ba91c: lea    rdi,[rbx+0x90]
    0x23ba923: mov    rsi,rsp
    0x23ba926: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23ba92b: mov    rdi,rsp
    0x23ba92e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ba933: lea    rdi,[rsp+0xc0]
    0x23ba93b: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x23ba940: lea    r15,[rsp+0x90]
    0x23ba948: mov    rdi,r15
    0x23ba94b: mov    rsi,rbx
    0x23ba94e: call   23baae0 <std::__1::function<void (GameCore::City::Instance*)>::function<GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_456, void>(GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_456)>
    0x23ba953: lea    rsi,[r14+0x2e8]
    0x23ba95a: mov    rdi,rsp
    0x23ba95d: mov    rdx,r15
    0x23ba960: call   1f81230 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*)>)@plt>
    0x23ba965: lea    rdi,[rbx+0xa0]
    0x23ba96c: mov    rsi,rsp
    0x23ba96f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23ba974: mov    rdi,rsp
    0x23ba977: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ba97c: lea    rdi,[rsp+0x90]
    0x23ba984: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x23ba989: lea    r15,[rsp+0x60]
    0x23ba98e: mov    rdi,r15
    0x23ba991: mov    rsi,rbx
    0x23ba994: call   23bab00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::function<GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_457, void>(GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_457)>
    0x23ba999: lea    rsi,[r14+0x3a8]
    0x23ba9a0: mov    rdi,rsp
    0x23ba9a3: mov    rdx,r15
    0x23ba9a6: call   1ed63b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>)@plt>
    0x23ba9ab: lea    rdi,[rbx+0xb0]
    0x23ba9b2: mov    rsi,rsp
    0x23ba9b5: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23ba9ba: mov    rdi,rsp
    0x23ba9bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23ba9c2: lea    rdi,[rsp+0x60]
    0x23ba9c7: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x23ba9cc: lea    r15,[rsp+0x30]
    0x23ba9d1: mov    rdi,r15
    0x23ba9d4: mov    rsi,rbx
    0x23ba9d7: call   23bab20 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_458, void>(GameEffects::Requirements::PlayerDominationVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_458)>
    0x23ba9dc: add    r14,0x900
    0x23ba9e3: mov    rdi,rsp
    0x23ba9e6: mov    rsi,r14
    0x23ba9e9: mov    rdx,r15
    0x23ba9ec: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x23ba9f1: add    rbx,0xc0
    0x23ba9f8: mov    rsi,rsp
    0x23ba9fb: mov    rdi,rbx
    0x23ba9fe: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23baa03: mov    rdi,rsp
    0x23baa06: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23baa0b: lea    rdi,[rsp+0x30]
    0x23baa10: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x23baa15: lea    rdi,[rsp+0x10]
    0x23baa1a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23baa1f: mov    al,0x1
    0x23baa21: add    rsp,0xf0
    0x23baa28: pop    rbx
    0x23baa29: pop    r14
    0x23baa2b: pop    r15
    0x23baa2d: ret
    0x23baa2e: mov    rbx,rax
    0x23baa31: mov    rdi,rsp
    0x23baa34: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23baa39: jmp    23baa3e
    0x23baa3b: mov    rbx,rax
    0x23baa3e: lea    rdi,[rsp+0x30]
    0x23baa43: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x23baa48: jmp    23baaa7
    0x23baa4a: mov    rbx,rax
    0x23baa4d: mov    rdi,rsp
    0x23baa50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23baa55: jmp    23baa5a
    0x23baa57: mov    rbx,rax
    0x23baa5a: lea    rdi,[rsp+0x60]
    0x23baa5f: call   1f0b550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*)>::~function()@plt>
    0x23baa64: jmp    23baaa7
    0x23baa66: mov    rbx,rax
    0x23baa69: mov    rdi,rsp
    0x23baa6c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23baa71: jmp    23baa76
    0x23baa73: mov    rbx,rax
    0x23baa76: lea    rdi,[rsp+0x90]
    0x23baa7e: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x23baa83: jmp    23baaa7
    0x23baa85: mov    rbx,rax
    0x23baa88: mov    rdi,rsp
    0x23baa8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23baa90: jmp    23baa95
    0x23baa92: mov    rbx,rax
    0x23baa95: lea    rdi,[rsp+0xc0]
    0x23baa9d: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x23baaa2: jmp    23baaa7
    0x23baaa4: mov    rbx,rax
    0x23baaa7: lea    rdi,[rsp+0x10]
    0x23baaac: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23baab1: mov    rdi,rbx
    0x23baab4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ba8a0";
}
// XP2 pending 0x23bac30
GameEffects::RequirementState GameEffects::Requirements::PlayerDominationVictory::Test() {
    /* XP2 assembly
    0x23bac30: push   rbp
    0x23bac31: push   r15
    0x23bac33: push   r14
    0x23bac35: push   r13
    0x23bac37: push   r12
    0x23bac39: push   rbx
    0x23bac3a: sub    rsp,0x38
    0x23bac3e: mov    ebp,0x3
    0x23bac43: mov    QWORD PTR [rsp+0x10],rdi
    0x23bac48: cmp    DWORD PTR [rdi+0x88],0xffffffff
    0x23bac4f: je     23bacce
    0x23bac51: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23bac56: mov    rbx,rax
    0x23bac59: mov    rdi,rbx
    0x23bac5c: call   1e4ff40 <GameCore::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x23bac61: mov    QWORD PTR [rsp+0x28],rax
    0x23bac66: mov    rdi,rbx
    0x23bac69: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x23bac6e: mov    r14,rax
    0x23bac71: mov    rdi,r14
    0x23bac74: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x23bac79: test   eax,eax
    0x23bac7b: je     23bacce
    0x23bac7d: mov    rdi,r14
    0x23bac80: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23bac85: mov    rbp,rax
    0x23bac88: mov    rdi,r14
    0x23bac8b: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23bac90: mov    rbx,rax
    0x23bac93: mov    rax,QWORD PTR [rsp+0x10]
    0x23bac98: mov    QWORD PTR [rsp],rax
    0x23bac9c: cmp    rbp,rbx
    0x23bac9f: je     23bacc9
    0x23baca1: mov    r15,rsp
    0x23baca4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23bacb0: mov    rsi,QWORD PTR [rbp+0x0]
    0x23bacb4: mov    rdi,r15
    0x23bacb7: call   24130d0 <GameEffects::Requirements::PlayerDominationVictory::Test()::$_459::operator()(GameCore::Player::Instance*) const>
    0x23bacbc: test   al,al
    0x23bacbe: je     23bacdf
    0x23bacc0: add    rbp,0x8
    0x23bacc4: cmp    rbx,rbp
    0x23bacc7: jne    23bacb0
    0x23bacc9: mov    ebp,0x2
    0x23bacce: mov    eax,ebp
    0x23bacd0: add    rsp,0x38
    0x23bacd4: pop    rbx
    0x23bacd5: pop    r12
    0x23bacd7: pop    r13
    0x23bacd9: pop    r14
    0x23bacdb: pop    r15
    0x23bacdd: pop    rbp
    0x23bacde: ret
    0x23bacdf: mov    rdi,r14
    0x23bace2: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23bace7: mov    rbx,rax
    0x23bacea: mov    rdi,r14
    0x23baced: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23bacf2: mov    ebp,0x2
    0x23bacf7: mov    QWORD PTR [rsp+0x20],rax
    0x23bacfc: cmp    rbx,rax
    0x23bacff: mov    rax,rbx
    0x23bad02: je     23bacce
    0x23bad04: mov    r12,rsp
    0x23bad07: lea    rbx,[rsp+0x30]
    0x23bad0c: lea    r15,[rsp+0x8]
    0x23bad11: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23bad20: mov    rdi,QWORD PTR [rax]
    0x23bad23: mov    rbp,rax
    0x23bad26: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23bad2b: mov    r14,rax
    0x23bad2e: mov    QWORD PTR [rsp+0x18],rbp
    0x23bad33: mov    rdi,QWORD PTR [rbp+0x0]
    0x23bad37: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23bad3c: test   al,al
    0x23bad3e: je     23bad50
    0x23bad40: mov    rdi,r14
    0x23bad43: call   1f46cb0 <GameCore::Player::Cities::HasEverBuiltACity() const@plt>
    0x23bad48: test   al,al
    0x23bad4a: je     23bae49
    0x23bad50: mov    rdi,r14
    0x23bad53: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x23bad58: mov    QWORD PTR [rsp],rax
    0x23bad5c: mov    rdi,r14
    0x23bad5f: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x23bad64: mov    QWORD PTR [rsp+0x30],rax
    0x23bad69: jmp    23bad78
    0x23bad6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23bad70: mov    rdi,r12
    0x23bad73: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23bad78: mov    rdi,r12
    0x23bad7b: mov    rsi,rbx
    0x23bad7e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23bad83: test   al,al
    0x23bad85: je     23bae30
    0x23bad8b: mov    rdi,r12
    0x23bad8e: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23bad93: mov    rbp,rax
    0x23bad96: mov    rdi,rbp
    0x23bad99: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x23bad9e: test   al,al
    0x23bada0: je     23badae
    0x23bada2: mov    rdi,rbp
    0x23bada5: call   1e299c0 <GameCore::City::Instance::IsTransferring() const@plt>
    0x23badaa: test   al,al
    0x23badac: je     23bad70
    0x23badae: mov    rdi,rbp
    0x23badb1: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x23badb6: test   al,al
    0x23badb8: je     23bad70
    0x23badba: mov    rdi,rbp
    0x23badbd: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x23badc2: mov    r13d,eax
    0x23badc5: mov    rbp,QWORD PTR [rsp+0x28]
    0x23badca: mov    rdi,rbp
    0x23badcd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23badd2: mov    r14,rax
    0x23badd5: mov    rdi,rbp
    0x23badd8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23baddd: mov    rbp,rax
    0x23bade0: mov    DWORD PTR [rsp+0x8],r13d
    0x23bade5: cmp    r14,rbp
    0x23bade8: je     23bad70
    0x23badea: nop    WORD PTR [rax+rax*1+0x0]
    0x23badf0: mov    esi,DWORD PTR [r14]
    0x23badf3: mov    rdi,r15
    0x23badf6: call   2413110 <GameEffects::Requirements::PlayerDominationVictory::Test()::$_460::operator()(GameCore::PlayerTypes) const>
    0x23badfb: test   al,al
    0x23badfd: jne    23bae0d
    0x23badff: add    r14,0x4
    0x23bae03: cmp    rbp,r14
    0x23bae06: jne    23badf0
    0x23bae08: jmp    23bad70
    0x23bae0d: mov    rax,QWORD PTR [rsp+0x18]
    0x23bae12: mov    rdi,QWORD PTR [rax]
    0x23bae15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23bae1a: mov    rcx,QWORD PTR [rsp+0x10]
    0x23bae1f: cmp    eax,DWORD PTR [rcx+0x88]
    0x23bae25: je     23bad70
    0x23bae2b: jmp    23bae49
    0x23bae2d: nop    DWORD PTR [rax]
    0x23bae30: mov    rax,QWORD PTR [rsp+0x18]
    0x23bae35: add    rax,0x8
    0x23bae39: cmp    rax,QWORD PTR [rsp+0x20]
    0x23bae3e: jne    23bad20
    0x23bae44: jmp    23bacc9
    0x23bae49: mov    ebp,0x1
    0x23bae4e: jmp    23bacce
    */
    throw "TODO: reconstruct 0x23bac30";
}
// XP2 pending 0x23bae60
void GameEffects::Requirements::PlayerDominationVictory::OnCityBuiltOrDestroyed(GameCore::City::Instance * city) {
    /* XP2 assembly
    0x23bae60: push   r14
    0x23bae62: push   rbx
    0x23bae63: push   rax
    0x23bae64: mov    rbx,rsi
    0x23bae67: mov    r14,rdi
    0x23bae6a: test   rbx,rbx
    0x23bae6d: je     23bae9b
    0x23bae6f: mov    rdi,rbx
    0x23bae72: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x23bae77: cmp    eax,DWORD PTR [r14+0x88]
    0x23bae7e: je     23bae8c
    0x23bae80: mov    rdi,rbx
    0x23bae83: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x23bae88: test   al,al
    0x23bae8a: je     23bae9b
    0x23bae8c: mov    rdi,r14
    0x23bae8f: add    rsp,0x8
    0x23bae93: pop    rbx
    0x23bae94: pop    r14
    0x23bae96: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23bae9b: add    rsp,0x8
    0x23bae9f: pop    rbx
    0x23baea0: pop    r14
    0x23baea2: ret
    */
    throw "TODO: reconstruct 0x23bae60";
}
// XP2 pending 0x23baeb0
void GameEffects::Requirements::PlayerDominationVictory::OnCityRazed(GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance * city) {
    /* XP2 assembly
    0x23baeb0: push   rbx
    0x23baeb1: mov    rbx,rdi
    0x23baeb4: test   rdx,rdx
    0x23baeb7: je     23baece
    0x23baeb9: mov    rdi,rdx
    0x23baebc: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x23baec1: test   al,al
    0x23baec3: je     23baece
    0x23baec5: mov    rdi,rbx
    0x23baec8: pop    rbx
    0x23baec9: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23baece: pop    rbx
    0x23baecf: ret
    */
    throw "TODO: reconstruct 0x23baeb0";
}
// XP2 pending 0x23baed0
void GameEffects::Requirements::PlayerDominationVictory::OnPlayerRemoved(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x23baed0: push   rbx
    0x23baed1: mov    rbx,rdi
    0x23baed4: mov    rdi,rsi
    0x23baed7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23baedc: cmp    eax,DWORD PTR [rbx+0x88]
    0x23baee2: jne    23baee6
    0x23baee4: pop    rbx
    0x23baee5: ret
    0x23baee6: mov    rdi,rbx
    0x23baee9: pop    rbx
    0x23baeea: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23baed0";
}
#endif // XP2 scaffold
