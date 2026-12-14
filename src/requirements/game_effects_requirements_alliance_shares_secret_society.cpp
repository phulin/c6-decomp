
#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceSharesSecretSociety
// XP2 pending 0x25a5810
GameEffects::Requirements::AllianceSharesSecretSociety::AllianceSharesSecretSociety() {
    /* XP2 assembly
    0x25a5810: push   r15
    0x25a5812: push   r14
    0x25a5814: push   rbx
    0x25a5815: mov    rbx,rdi
    0x25a5818: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25a581d: mov    rax,QWORD PTR [rip+0x156a5cc]        # 3b0fdf0 <vtable for GameEffects::Requirements::AllianceSharesSecretSociety+0xde5e0>
    0x25a5824: add    rax,0x10
    0x25a5828: mov    QWORD PTR [rbx],rax
    0x25a582b: lea    r14,[rbx+0x88]
    0x25a5832: mov    rdi,r14
    0x25a5835: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25a583a: lea    rdi,[rbx+0x98]
    0x25a5841: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25a5846: pop    rbx
    0x25a5847: pop    r14
    0x25a5849: pop    r15
    0x25a584b: ret
    0x25a584c: mov    r15,rax
    0x25a584f: mov    rdi,r14
    0x25a5852: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25a5857: jmp    25a585c
    0x25a5859: mov    r15,rax
    0x25a585c: mov    rdi,rbx
    0x25a585f: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x25a5864: mov    rdi,r15
    0x25a5867: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a5810";
}
// XP2 pending 0x23aff70
GameEffects::Requirements::AllianceSharesSecretSociety::~AllianceSharesSecretSociety() {
    /* XP2 assembly
    0x23aff70: push   r15
    0x23aff72: push   r14
    0x23aff74: push   rbx
    0x23aff75: mov    r15,rdi
    0x23aff78: mov    rax,QWORD PTR [rip+0x175fe71]        # 3b0fdf0 <vtable for GameEffects::Requirements::AllianceSharesSecretSociety+0xde5e0>
    0x23aff7f: add    rax,0x10
    0x23aff83: mov    QWORD PTR [r15],rax
    0x23aff86: lea    r14,[r15+0x98]
    0x23aff8d: mov    rdi,r14
    0x23aff90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23aff95: lea    rbx,[r15+0x88]
    0x23aff9c: mov    rdi,rbx
    0x23aff9f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23affa4: mov    rdi,r14
    0x23affa7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23affac: mov    rdi,rbx
    0x23affaf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23affb4: mov    rdi,r15
    0x23affb7: pop    rbx
    0x23affb8: pop    r14
    0x23affba: pop    r15
    0x23affbc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23affc1: mov    rbx,rax
    0x23affc4: mov    rdi,r14
    0x23affc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23affcc: lea    rdi,[r15+0x88]
    0x23affd3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23affd8: mov    rdi,r15
    0x23affdb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23affe0: mov    rdi,rbx
    0x23affe3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23aff70";
}
// XP2 pending 0x23afff0
GameEffects::Requirements::AllianceSharesSecretSociety::~AllianceSharesSecretSociety() {
    /* XP2 assembly
    0x23afff0: push   rbx
    0x23afff1: mov    rbx,rdi
    0x23afff4: call   1e01e50 <GameEffects::Requirements::AllianceSharesSecretSociety::~AllianceSharesSecretSociety()@plt>
    0x23afff9: mov    rdi,rbx
    0x23afffc: pop    rbx
    0x23afffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23afff0";
}
// XP2 pending 0x23afda0
const char * GameEffects::Requirements::AllianceSharesSecretSociety::GetTypeName() {
    /* XP2 assembly
    0x23afda0: lea    rax,[rip+0xaef908]        # 2e9f6af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9f7f>
    0x23afda7: ret
    */
    throw "TODO: reconstruct 0x23afda0";
}
// XP2 pending 0x23afdb0
void GameEffects::Requirements::AllianceSharesSecretSociety::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23afdb0: ret
    */
    throw "TODO: reconstruct 0x23afdb0";
}
// XP2 pending 0x23afdc0
bool GameEffects::Requirements::AllianceSharesSecretSociety::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23afdc0: push   r15
    0x23afdc2: push   r14
    0x23afdc4: push   r12
    0x23afdc6: push   rbx
    0x23afdc7: sub    rsp,0x78
    0x23afdcb: mov    rbx,rdi
    0x23afdce: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23afdd3: mov    r14,rax
    0x23afdd6: lea    r15,[r14+0x1830]
    0x23afddd: lea    r12,[rsp+0x40]
    0x23afde2: mov    rdi,r12
    0x23afde5: mov    rsi,rbx
    0x23afde8: call   23afeb0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::function<GameEffects::Requirements::AllianceSharesSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_392, void>(GameEffects::Requirements::AllianceSharesSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_392)>
    0x23afded: mov    rdi,rsp
    0x23afdf0: mov    rsi,r15
    0x23afdf3: mov    rdx,r12
    0x23afdf6: call   1e83c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>)@plt>
    0x23afdfb: lea    rdi,[rbx+0x88]
    0x23afe02: mov    rsi,rsp
    0x23afe05: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23afe0a: mov    rdi,rsp
    0x23afe0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afe12: lea    rdi,[rsp+0x40]
    0x23afe17: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23afe1c: add    r14,0x1848
    0x23afe23: lea    r15,[rsp+0x10]
    0x23afe28: mov    rdi,r15
    0x23afe2b: mov    rsi,rbx
    0x23afe2e: call   23afeb0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::function<GameEffects::Requirements::AllianceSharesSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_392, void>(GameEffects::Requirements::AllianceSharesSecretSociety::OnInitialize(GameEffects::RequirementParameters const&)::$_392)>
    0x23afe33: mov    rdi,rsp
    0x23afe36: mov    rsi,r14
    0x23afe39: mov    rdx,r15
    0x23afe3c: call   1e83c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>)@plt>
    0x23afe41: add    rbx,0x98
    0x23afe48: mov    rsi,rsp
    0x23afe4b: mov    rdi,rbx
    0x23afe4e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23afe53: mov    rdi,rsp
    0x23afe56: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afe5b: lea    rdi,[rsp+0x10]
    0x23afe60: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23afe65: mov    al,0x1
    0x23afe67: add    rsp,0x78
    0x23afe6b: pop    rbx
    0x23afe6c: pop    r12
    0x23afe6e: pop    r14
    0x23afe70: pop    r15
    0x23afe72: ret
    0x23afe73: mov    rbx,rax
    0x23afe76: mov    rdi,rsp
    0x23afe79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afe7e: jmp    23afe83
    0x23afe80: mov    rbx,rax
    0x23afe83: lea    rdi,[rsp+0x10]
    0x23afe88: jmp    23afe9f
    0x23afe8a: mov    rbx,rax
    0x23afe8d: mov    rdi,rsp
    0x23afe90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afe95: jmp    23afe9a
    0x23afe97: mov    rbx,rax
    0x23afe9a: lea    rdi,[rsp+0x40]
    0x23afe9f: call   1edae00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>::~function()@plt>
    0x23afea4: mov    rdi,rbx
    0x23afea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23afdc0";
}
// XP2 pending 0x23afed0
GameEffects::RequirementState GameEffects::Requirements::AllianceSharesSecretSociety::Test() {
    /* XP2 assembly
    0x23afed0: push   r14
    0x23afed2: push   rbx
    0x23afed3: push   rax
    0x23afed4: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23afed9: mov    rdi,QWORD PTR [rax]
    0x23afedc: call   1f9f900 <GameEffects::IAllianceInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IAllianceInterface>()@plt>
    0x23afee1: test   rax,rax
    0x23afee4: je     23aff13
    0x23afee6: mov    rcx,QWORD PTR [rax]
    0x23afee9: mov    rdi,rax
    0x23afeec: call   QWORD PTR [rcx]
    0x23afeee: mov    r14,rax
    0x23afef1: mov    rbx,r14
    0x23afef4: shr    rbx,0x20
    0x23afef8: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x23afefd: mov    rdi,rax
    0x23aff00: mov    esi,r14d
    0x23aff03: mov    edx,ebx
    0x23aff05: call   1eb1d60 <GameCore::Game::SecretSocietyManager::AreMembersOfSameSociety(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x23aff0a: mov    ecx,eax
    0x23aff0c: xor    eax,eax
    0x23aff0e: cmp    ecx,0xffffffff
    0x23aff11: jne    23aff18
    0x23aff13: mov    eax,0x1
    0x23aff18: add    rsp,0x8
    0x23aff1c: pop    rbx
    0x23aff1d: pop    r14
    0x23aff1f: ret
    */
    throw "TODO: reconstruct 0x23afed0";
}
// XP2 pending 0x23aff20
void GameEffects::Requirements::AllianceSharesSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes player, GameCore::SecretSocietyTypes eSecretSociety) {
    /* XP2 assembly
    0x23aff20: push   rbp
    0x23aff21: push   rbx
    0x23aff22: push   rax
    0x23aff23: mov    ebp,esi
    0x23aff25: mov    rbx,rdi
    0x23aff28: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23aff2d: mov    rdi,QWORD PTR [rax]
    0x23aff30: call   1f9f900 <GameEffects::IAllianceInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IAllianceInterface>()@plt>
    0x23aff35: test   rax,rax
    0x23aff38: je     23aff4e
    0x23aff3a: mov    rcx,QWORD PTR [rax]
    0x23aff3d: mov    rdi,rax
    0x23aff40: call   QWORD PTR [rcx]
    0x23aff42: cmp    eax,ebp
    0x23aff44: je     23aff55
    0x23aff46: shr    rax,0x20
    0x23aff4a: cmp    eax,ebp
    0x23aff4c: je     23aff55
    0x23aff4e: add    rsp,0x8
    0x23aff52: pop    rbx
    0x23aff53: pop    rbp
    0x23aff54: ret
    0x23aff55: mov    rdi,rbx
    0x23aff58: add    rsp,0x8
    0x23aff5c: pop    rbx
    0x23aff5d: pop    rbp
    0x23aff5e: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23aff20";
}
#endif // XP2 scaffold
