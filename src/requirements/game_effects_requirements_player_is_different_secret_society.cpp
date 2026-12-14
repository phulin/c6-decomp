
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsDifferentSecretSociety
// XP2 pending 0x25c95e0
GameEffects::Requirements::PlayerIsDifferentSecretSociety::PlayerIsDifferentSecretSociety() {
    /* XP2 assembly
    0x25c95e0: push   r15
    0x25c95e2: push   r14
    0x25c95e4: push   r12
    0x25c95e6: push   rbx
    0x25c95e7: push   rax
    0x25c95e8: mov    rbx,rdi
    0x25c95eb: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25c95f0: mov    rax,QWORD PTR [rip+0x154f2e9]        # 3b188e0 <vtable for GameEffects::Requirements::PlayerIsDifferentSecretSociety+0xe44f0>
    0x25c95f7: add    rax,0x10
    0x25c95fb: mov    QWORD PTR [rbx],rax
    0x25c95fe: lea    r14,[rbx+0x88]
    0x25c9605: mov    rdi,r14
    0x25c9608: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25c960d: lea    r12,[rbx+0x98]
    0x25c9614: mov    rdi,r12
    0x25c9617: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25c961c: lea    rdi,[rbx+0xa8]
    0x25c9623: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25c9628: add    rsp,0x8
    0x25c962c: pop    rbx
    0x25c962d: pop    r12
    0x25c962f: pop    r14
    0x25c9631: pop    r15
    0x25c9633: ret
    0x25c9634: mov    r15,rax
    0x25c9637: mov    rdi,r12
    0x25c963a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25c963f: jmp    25c9644
    0x25c9641: mov    r15,rax
    0x25c9644: mov    rdi,r14
    0x25c9647: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25c964c: jmp    25c9651
    0x25c964e: mov    r15,rax
    0x25c9651: mov    rdi,rbx
    0x25c9654: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x25c9659: mov    rdi,r15
    0x25c965c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25c95e0";
}
// XP2 pending 0x23bf460
GameEffects::Requirements::PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    /* XP2 assembly
    0x23bf460: push   r15
    0x23bf462: push   r14
    0x23bf464: push   r12
    0x23bf466: push   rbx
    0x23bf467: push   rax
    0x23bf468: mov    r12,rdi
    0x23bf46b: mov    rax,QWORD PTR [rip+0x175946e]        # 3b188e0 <vtable for GameEffects::Requirements::PlayerIsDifferentSecretSociety+0xe44f0>
    0x23bf472: add    rax,0x10
    0x23bf476: mov    QWORD PTR [r12],rax
    0x23bf47a: lea    r14,[r12+0x88]
    0x23bf482: mov    rdi,r14
    0x23bf485: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf48a: lea    r15,[r12+0x98]
    0x23bf492: mov    rdi,r15
    0x23bf495: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf49a: lea    rbx,[r12+0xa8]
    0x23bf4a2: mov    rdi,rbx
    0x23bf4a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf4aa: mov    rdi,rbx
    0x23bf4ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf4b2: mov    rdi,r15
    0x23bf4b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf4ba: mov    rdi,r14
    0x23bf4bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf4c2: mov    rdi,r12
    0x23bf4c5: add    rsp,0x8
    0x23bf4c9: pop    rbx
    0x23bf4ca: pop    r12
    0x23bf4cc: pop    r14
    0x23bf4ce: pop    r15
    0x23bf4d0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf4d5: mov    rbx,rax
    0x23bf4d8: lea    rdi,[r12+0xa8]
    0x23bf4e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf4e5: lea    rdi,[r12+0x98]
    0x23bf4ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf4f2: mov    rdi,r14
    0x23bf4f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf4fa: mov    rdi,r12
    0x23bf4fd: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf502: mov    rdi,rbx
    0x23bf505: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bf460";
}
// XP2 pending 0x23bf510
GameEffects::Requirements::PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    /* XP2 assembly
    0x23bf510: push   rbx
    0x23bf511: mov    rbx,rdi
    0x23bf514: call   1f2cd50 <GameEffects::Requirements::PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety()@plt>
    0x23bf519: mov    rdi,rbx
    0x23bf51c: pop    rbx
    0x23bf51d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bf510";
}
// XP2 pending 0x23bf2c0
const char * GameEffects::Requirements::PlayerIsDifferentSecretSociety::GetTypeName() {
    /* XP2 assembly
    0x23bf2c0: lea    rax,[rip+0xae10f3]        # 2ea03ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac8a>
    0x23bf2c7: ret
    */
    throw "TODO: reconstruct 0x23bf2c0";
}
// XP2 pending 0x23bf2d0
void GameEffects::Requirements::PlayerIsDifferentSecretSociety::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf2d0: ret
    */
    throw "TODO: reconstruct 0x23bf2d0";
}
// XP2 pending 0x23bf2e0
bool GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23bf2e0: push   r15
    0x23bf2e2: push   r14
    0x23bf2e4: push   r12
    0x23bf2e6: push   rbx
    0x23bf2e7: sub    rsp,0xa8
    0x23bf2ee: mov    rbx,rdi
    0x23bf2f1: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23bf2f6: mov    r14,rax
    0x23bf2f9: lea    r15,[r14+0x1818]
    0x23bf300: lea    r12,[rsp+0x70]
    0x23bf305: mov    rdi,r12
    0x23bf308: mov    rsi,rbx
    0x23bf30b: call   23bf440 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::function<GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_494, void>(GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_494)>
    0x23bf310: mov    rdi,rsp
    0x23bf313: mov    rsi,r15
    0x23bf316: mov    rdx,r12
    0x23bf319: call   1e83c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>)@plt>
    0x23bf31e: lea    rdi,[rbx+0x88]
    0x23bf325: mov    rsi,rsp
    0x23bf328: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bf32d: mov    rdi,rsp
    0x23bf330: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf335: lea    rdi,[rsp+0x70]
    0x23bf33a: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23bf33f: lea    r15,[r14+0x1830]
    0x23bf346: lea    r12,[rsp+0x40]
    0x23bf34b: mov    rdi,r12
    0x23bf34e: mov    rsi,rbx
    0x23bf351: call   23bf440 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::function<GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_494, void>(GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_494)>
    0x23bf356: mov    rdi,rsp
    0x23bf359: mov    rsi,r15
    0x23bf35c: mov    rdx,r12
    0x23bf35f: call   1e83c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>)@plt>
    0x23bf364: lea    rdi,[rbx+0x98]
    0x23bf36b: mov    rsi,rsp
    0x23bf36e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bf373: mov    rdi,rsp
    0x23bf376: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf37b: lea    rdi,[rsp+0x40]
    0x23bf380: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23bf385: add    r14,0x1848
    0x23bf38c: lea    r15,[rsp+0x10]
    0x23bf391: mov    rdi,r15
    0x23bf394: mov    rsi,rbx
    0x23bf397: call   23bf440 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::function<GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_494, void>(GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_494)>
    0x23bf39c: mov    rdi,rsp
    0x23bf39f: mov    rsi,r14
    0x23bf3a2: mov    rdx,r15
    0x23bf3a5: call   1e83c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>)@plt>
    0x23bf3aa: add    rbx,0xa8
    0x23bf3b1: mov    rsi,rsp
    0x23bf3b4: mov    rdi,rbx
    0x23bf3b7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bf3bc: mov    rdi,rsp
    0x23bf3bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf3c4: lea    rdi,[rsp+0x10]
    0x23bf3c9: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23bf3ce: mov    al,0x1
    0x23bf3d0: add    rsp,0xa8
    0x23bf3d7: pop    rbx
    0x23bf3d8: pop    r12
    0x23bf3da: pop    r14
    0x23bf3dc: pop    r15
    0x23bf3de: ret
    0x23bf3df: mov    rbx,rax
    0x23bf3e2: mov    rdi,rsp
    0x23bf3e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf3ea: jmp    23bf3ef
    0x23bf3ec: mov    rbx,rax
    0x23bf3ef: lea    rdi,[rsp+0x10]
    0x23bf3f4: jmp    23bf427
    0x23bf3f6: mov    rbx,rax
    0x23bf3f9: mov    rdi,rsp
    0x23bf3fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf401: lea    rdi,[rsp+0x40]
    0x23bf406: jmp    23bf427
    0x23bf408: mov    rbx,rax
    0x23bf40b: lea    rdi,[rsp+0x40]
    0x23bf410: jmp    23bf427
    0x23bf412: mov    rbx,rax
    0x23bf415: mov    rdi,rsp
    0x23bf418: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf41d: jmp    23bf422
    0x23bf41f: mov    rbx,rax
    0x23bf422: lea    rdi,[rsp+0x70]
    0x23bf427: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23bf42c: mov    rdi,rbx
    0x23bf42f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23bf2e0";
}
// XP2 pending 0x23bf530
GameEffects::RequirementState GameEffects::Requirements::PlayerIsDifferentSecretSociety::Test() {
    /* XP2 assembly
    0x23bf530: push   rbp
    0x23bf531: push   r15
    0x23bf533: push   r14
    0x23bf535: push   rbx
    0x23bf536: push   rax
    0x23bf537: mov    rbx,rdi
    0x23bf53a: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23bf53f: mov    rdi,QWORD PTR [rax]
    0x23bf542: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23bf547: mov    r14,rax
    0x23bf54a: mov    rdi,rbx
    0x23bf54d: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23bf552: mov    rdi,QWORD PTR [rax]
    0x23bf555: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23bf55a: mov    rbx,rax
    0x23bf55d: test   r14,r14
    0x23bf560: je     23bf597
    0x23bf562: test   rbx,rbx
    0x23bf565: je     23bf597
    0x23bf567: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x23bf56c: mov    r15,rax
    0x23bf56f: mov    rax,QWORD PTR [r14]
    0x23bf572: mov    rdi,r14
    0x23bf575: call   QWORD PTR [rax+0x10]
    0x23bf578: mov    ebp,eax
    0x23bf57a: mov    rax,QWORD PTR [rbx]
    0x23bf57d: mov    rdi,rbx
    0x23bf580: call   QWORD PTR [rax+0x10]
    0x23bf583: mov    rdi,r15
    0x23bf586: mov    esi,ebp
    0x23bf588: mov    edx,eax
    0x23bf58a: call   1faaab0 <GameCore::Game::SecretSocietyManager::IsKnownMemberOfDifferentSociety(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x23bf58f: mov    ecx,eax
    0x23bf591: xor    eax,eax
    0x23bf593: test   cl,cl
    0x23bf595: jne    23bf59c
    0x23bf597: mov    eax,0x1
    0x23bf59c: add    rsp,0x8
    0x23bf5a0: pop    rbx
    0x23bf5a1: pop    r14
    0x23bf5a3: pop    r15
    0x23bf5a5: pop    rbp
    0x23bf5a6: ret
    */
    throw "TODO: reconstruct 0x23bf530";
}
// XP2 pending 0x23bf5b0
void GameEffects::Requirements::PlayerIsDifferentSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety) {
    /* XP2 assembly
    0x23bf5b0: push   rbp
    0x23bf5b1: push   r15
    0x23bf5b3: push   r14
    0x23bf5b5: push   rbx
    0x23bf5b6: push   rax
    0x23bf5b7: mov    r14d,esi
    0x23bf5ba: mov    r15,rdi
    0x23bf5bd: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23bf5c2: mov    rdi,QWORD PTR [rax]
    0x23bf5c5: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23bf5ca: mov    rbp,rax
    0x23bf5cd: mov    rdi,r15
    0x23bf5d0: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23bf5d5: mov    rdi,QWORD PTR [rax]
    0x23bf5d8: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23bf5dd: mov    rbx,rax
    0x23bf5e0: test   rbp,rbp
    0x23bf5e3: je     23bf619
    0x23bf5e5: test   rbx,rbx
    0x23bf5e8: je     23bf619
    0x23bf5ea: mov    rax,QWORD PTR [rbp+0x0]
    0x23bf5ee: mov    rdi,rbp
    0x23bf5f1: call   QWORD PTR [rax+0x10]
    0x23bf5f4: cmp    eax,r14d
    0x23bf5f7: je     23bf607
    0x23bf5f9: mov    rax,QWORD PTR [rbx]
    0x23bf5fc: mov    rdi,rbx
    0x23bf5ff: call   QWORD PTR [rax+0x10]
    0x23bf602: cmp    eax,r14d
    0x23bf605: jne    23bf619
    0x23bf607: mov    rdi,r15
    0x23bf60a: add    rsp,0x8
    0x23bf60e: pop    rbx
    0x23bf60f: pop    r14
    0x23bf611: pop    r15
    0x23bf613: pop    rbp
    0x23bf614: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23bf619: add    rsp,0x8
    0x23bf61d: pop    rbx
    0x23bf61e: pop    r14
    0x23bf620: pop    r15
    0x23bf622: pop    rbp
    0x23bf623: ret
    */
    throw "TODO: reconstruct 0x23bf5b0";
}
#endif // XP2 scaffold
