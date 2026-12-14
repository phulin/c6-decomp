
#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsProducingProject
// XP2 pending 0x23775c0
GameEffects::Requirements::CityIsProducingProject::~CityIsProducingProject() {
    /* XP2 assembly
    0x23775c0: push   r15
    0x23775c2: push   r14
    0x23775c4: push   rbx
    0x23775c5: mov    rbx,rdi
    0x23775c8: mov    rax,QWORD PTR [rip+0x178f0d9]        # 3b066a8 <vtable for GameEffects::Requirements::CityIsProducingProject+0xdbb08>
    0x23775cf: add    rax,0x10
    0x23775d3: mov    QWORD PTR [rbx],rax
    0x23775d6: lea    r14,[rbx+0x88]
    0x23775dd: mov    rdi,r14
    0x23775e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23775e5: mov    rdi,r14
    0x23775e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23775ed: mov    rdi,rbx
    0x23775f0: pop    rbx
    0x23775f1: pop    r14
    0x23775f3: pop    r15
    0x23775f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23775fa: mov    r15,rax
    0x23775fd: mov    rdi,r14
    0x2377600: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2377605: mov    rdi,rbx
    0x2377608: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237760d: mov    rdi,r15
    0x2377610: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23775c0";
}
// XP2 pending 0x2377620
GameEffects::Requirements::CityIsProducingProject::~CityIsProducingProject() {
    /* XP2 assembly
    0x2377620: push   rbx
    0x2377621: mov    rbx,rdi
    0x2377624: call   1eabd20 <GameEffects::Requirements::CityIsProducingProject::~CityIsProducingProject()@plt>
    0x2377629: mov    rdi,rbx
    0x237762c: pop    rbx
    0x237762d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2377620";
}
// XP2 pending 0x23774e0
void GameEffects::Requirements::CityIsProducingProject::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23774e0: ret
    */
    throw "TODO: reconstruct 0x23774e0";
}
// XP2 pending 0x23774f0
bool GameEffects::Requirements::CityIsProducingProject::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23774f0: push   r15
    0x23774f2: push   r14
    0x23774f4: push   rbx
    0x23774f5: sub    rsp,0x60
    0x23774f9: mov    rbx,rdi
    0x23774fc: lea    rdi,[rsp+0x10]
    0x2377501: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2377506: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x237750b: mov    r14,rax
    0x237750e: lea    r15,[rsp+0x30]
    0x2377513: mov    rdi,r15
    0x2377516: mov    rsi,rbx
    0x2377519: call   23775a0 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::CityIsProducingProject::OnInitialize(GameEffects::RequirementParameters const&)::$_105, void>(GameEffects::Requirements::CityIsProducingProject::OnInitialize(GameEffects::RequirementParameters const&)::$_105)>
    0x237751e: lea    rsi,[r14+0x990]
    0x2377525: mov    rdi,rsp
    0x2377528: mov    rdx,r15
    0x237752b: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x2377530: add    rbx,0x88
    0x2377537: mov    rsi,rsp
    0x237753a: mov    rdi,rbx
    0x237753d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2377542: mov    rdi,rsp
    0x2377545: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237754a: lea    rdi,[rsp+0x30]
    0x237754f: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2377554: lea    rdi,[rsp+0x10]
    0x2377559: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237755e: mov    al,0x1
    0x2377560: add    rsp,0x60
    0x2377564: pop    rbx
    0x2377565: pop    r14
    0x2377567: pop    r15
    0x2377569: ret
    0x237756a: mov    rbx,rax
    0x237756d: mov    rdi,rsp
    0x2377570: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2377575: jmp    237757a
    0x2377577: mov    rbx,rax
    0x237757a: lea    rdi,[rsp+0x30]
    0x237757f: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x2377584: lea    rdi,[rsp+0x10]
    0x2377589: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237758e: mov    rdi,rbx
    0x2377591: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23774f0";
}
// XP2 pending 0x2377640
GameEffects::RequirementState GameEffects::Requirements::CityIsProducingProject::Test() {
    /* XP2 assembly
    0x2377640: push   rbx
    0x2377641: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2377646: mov    rdi,QWORD PTR [rax]
    0x2377649: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x237764e: mov    rcx,rax
    0x2377651: mov    eax,0x1
    0x2377656: test   rcx,rcx
    0x2377659: je     23776a1
    0x237765b: mov    rax,QWORD PTR [rcx]
    0x237765e: mov    rdi,rcx
    0x2377661: call   QWORD PTR [rax+0x8]
    0x2377664: mov    rbx,rax
    0x2377667: test   rbx,rbx
    0x237766a: je     23776a3
    0x237766c: mov    rdi,rbx
    0x237766f: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2377674: mov    rdi,rax
    0x2377677: call   1f89470 <GameCore::City::BuildQueue::IsEmpty() const@plt>
    0x237767c: test   al,al
    0x237767e: jne    23776a3
    0x2377680: mov    rdi,rbx
    0x2377683: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2377688: mov    rdi,rax
    0x237768b: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x2377690: mov    rdi,rax
    0x2377693: call   1e77460 <GameCore::City::Operations::Build::ClassParameters::GetProjectType() const@plt>
    0x2377698: mov    ecx,eax
    0x237769a: xor    eax,eax
    0x237769c: cmp    ecx,0xffffffff
    0x237769f: je     23776a3
    0x23776a1: pop    rbx
    0x23776a2: ret
    0x23776a3: mov    eax,0x1
    0x23776a8: pop    rbx
    0x23776a9: ret
    */
    throw "TODO: reconstruct 0x2377640";
}
// XP2 pending 0x23776b0
void GameEffects::Requirements::CityIsProducingProject::OnTurnBegins(const GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x23776b0: push   rbp
    0x23776b1: push   rbx
    0x23776b2: push   rax
    0x23776b3: mov    ebp,esi
    0x23776b5: mov    rbx,rdi
    0x23776b8: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23776bd: mov    rdi,QWORD PTR [rax]
    0x23776c0: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23776c5: test   rax,rax
    0x23776c8: je     23776e5
    0x23776ca: mov    rcx,QWORD PTR [rax]
    0x23776cd: mov    rdi,rax
    0x23776d0: call   QWORD PTR [rcx+0x10]
    0x23776d3: cmp    eax,ebp
    0x23776d5: jne    23776e5
    0x23776d7: mov    rdi,rbx
    0x23776da: add    rsp,0x8
    0x23776de: pop    rbx
    0x23776df: pop    rbp
    0x23776e0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23776e5: add    rsp,0x8
    0x23776e9: pop    rbx
    0x23776ea: pop    rbp
    0x23776eb: ret
    */
    throw "TODO: reconstruct 0x23776b0";
}
#endif // XP2 scaffold
