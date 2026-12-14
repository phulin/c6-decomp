
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::NameUnit
// XP2 pending 0x2d93990
GameCore::Unit::Commands::XP2::NameUnit::~NameUnit() {
    /* XP2 assembly
    0x2d93990: push   rbx
    0x2d93991: mov    rbx,rdi
    0x2d93994: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d93999: mov    rdi,rbx
    0x2d9399c: pop    rbx
    0x2d9399d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d93990";
}
// XP2 pending 0x2d93770
void GameCore::Unit::Commands::XP2::NameUnit::Register() {
    /* XP2 assembly
    0x2d93770: push   r14
    0x2d93772: push   rbx
    0x2d93773: sub    rsp,0x68
    0x2d93777: xorps  xmm0,xmm0
    0x2d9377a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d9377f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d93784: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d93789: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d9378e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d93793: movaps XMMWORD PTR [rsp],xmm0
    0x2d93797: mov    QWORD PTR [rsp+0x60],0x0
    0x2d937a0: mov    rdi,rsp
    0x2d937a3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d937a8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d937ad: mov    rbx,rax
    0x2d937b0: mov    rax,QWORD PTR [rbx]
    0x2d937b3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d937ba: call   1fb1eb0 <GameCore::Unit::Commands::XP2::NameUnit::Create()@plt>
    0x2d937bf: mov    rdi,rbx
    0x2d937c2: mov    rsi,rax
    0x2d937c5: call   r14
    0x2d937c8: mov    rdi,rsp
    0x2d937cb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d937d0: add    rsp,0x68
    0x2d937d4: pop    rbx
    0x2d937d5: pop    r14
    0x2d937d7: ret
    0x2d937d8: mov    rbx,rax
    0x2d937db: mov    rdi,rsp
    0x2d937de: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d937e3: mov    rdi,rbx
    0x2d937e6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d93770";
}
// XP2 pending 0x2d937f0
GameCore::Unit::Commands::XP2::NameUnit * GameCore::Unit::Commands::XP2::NameUnit::Create() {
    /* XP2 assembly
    0x2d937f0: push   rbp
    0x2d937f1: push   r14
    0x2d937f3: push   rbx
    0x2d937f4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d937f9: mov    ebp,eax
    0x2d937fb: lea    rdx,[rip+0x200f10]        # 2f94712 <typeinfo name for GameCore::Unit::Commands::XP2::DistrictProduction+0x32>
    0x2d93802: mov    edi,0x10
    0x2d93807: mov    ecx,0x1c
    0x2d9380c: mov    r8d,0x33
    0x2d93812: xor    r9d,r9d
    0x2d93815: mov    esi,ebp
    0x2d93817: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d9381c: mov    rbx,rax
    0x2d9381f: mov    rdi,rbx
    0x2d93822: call   1f32000 <GameCore::Unit::Commands::XP2::NameUnit::NameUnit()@plt>
    0x2d93827: mov    rax,rbx
    0x2d9382a: pop    rbx
    0x2d9382b: pop    r14
    0x2d9382d: pop    rbp
    0x2d9382e: ret
    0x2d9382f: mov    r14,rax
    0x2d93832: lea    rdx,[rip+0x200ed9]        # 2f94712 <typeinfo name for GameCore::Unit::Commands::XP2::DistrictProduction+0x32>
    0x2d93839: mov    ecx,0x1c
    0x2d9383e: mov    r8d,0x33
    0x2d93844: xor    r9d,r9d
    0x2d93847: mov    rdi,rbx
    0x2d9384a: mov    esi,ebp
    0x2d9384c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d93851: mov    rdi,r14
    0x2d93854: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d937f0";
}
// XP2 pending 0x2d93860
GameCore::Unit::Commands::XP2::NameUnit::NameUnit() {
    /* XP2 assembly
    0x2d93860: push   rbx
    0x2d93861: mov    rbx,rdi
    0x2d93864: call   1e7fc90 <GameCore::Unit::Commands::NameUnit::NameUnit()@plt>
    0x2d93869: mov    rax,QWORD PTR [rip+0xd7d7f0]        # 3b11060 <vtable for GameCore::Unit::Commands::XP2::NameUnit+0x13710>
    0x2d93870: add    rax,0x10
    0x2d93874: mov    QWORD PTR [rbx],rax
    0x2d93877: mov    DWORD PTR [rbx+0xc],0xad2ecad4
    0x2d9387e: pop    rbx
    0x2d9387f: ret
    */
    throw "TODO: reconstruct 0x2d93860";
}
// XP2 pending 0x2d93880
bool GameCore::Unit::Commands::XP2::NameUnit::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d93880: push   rbp
    0x2d93881: push   r15
    0x2d93883: push   r14
    0x2d93885: push   rbx
    0x2d93886: push   rax
    0x2d93887: mov    r15,rsi
    0x2d9388a: mov    rbp,rdi
    0x2d9388d: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d93892: mov    rbx,rax
    0x2d93895: mov    rax,QWORD PTR [rbp+0x0]
    0x2d93899: mov    rdi,rbp
    0x2d9389c: call   QWORD PTR [rax+0x10]
    0x2d9389f: mov    rdi,rbx
    0x2d938a2: mov    esi,eax
    0x2d938a4: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d938a9: test   rax,rax
    0x2d938ac: je     2d938d7
    0x2d938ae: mov    rdi,r15
    0x2d938b1: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2d938b6: mov    r14,rax
    0x2d938b9: mov    rdi,r14
    0x2d938bc: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2d938c1: mov    rcx,QWORD PTR [rip+0xd79b08]        # 3b0d3d0 <String::Base<(String::Encoding)1>::EmptyString>
    0x2d938c8: mov    rsi,QWORD PTR [rcx]
    0x2d938cb: mov    rdi,rax
    0x2d938ce: call   1e2d960 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator!=(char const*) const@plt>
    0x2d938d3: test   al,al
    0x2d938d5: je     2d938e6
    0x2d938d7: xor    ebp,ebp
    0x2d938d9: mov    eax,ebp
    0x2d938db: add    rsp,0x8
    0x2d938df: pop    rbx
    0x2d938e0: pop    r14
    0x2d938e2: pop    r15
    0x2d938e4: pop    rbp
    0x2d938e5: ret
    0x2d938e6: mov    rdi,r15
    0x2d938e9: call   1ef2310 <GameCore::Rules::Tourism::CanEverTourismBomb(GameCore::Unit::Instance const*)@plt>
    0x2d938ee: mov    bpl,0x1
    0x2d938f1: test   al,al
    0x2d938f3: jne    2d938d9
    0x2d938f5: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d938fa: mov    rbx,rax
    0x2d938fd: mov    rdi,r15
    0x2d93900: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d93905: mov    rdi,rbx
    0x2d93908: mov    esi,eax
    0x2d9390a: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d9390f: test   rax,rax
    0x2d93912: je     2d93920
    0x2d93914: mov    rdi,rax
    0x2d93917: call   1e23df0 <GameCore::Definition::Unit::IsImmediatelyName() const@plt>
    0x2d9391c: test   al,al
    0x2d9391e: jne    2d938d9
    0x2d93920: mov    rdi,r15
    0x2d93923: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d93928: test   al,al
    0x2d9392a: jne    2d93954
    0x2d9392c: mov    rdi,r15
    0x2d9392f: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d93934: mov    rdi,rax
    0x2d93937: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x2d9393c: test   rax,rax
    0x2d9393f: je     2d93954
    0x2d93941: lea    rsi,[rip+0x1ffcba]        # 2f93602 <typeinfo name for GameCore::Unit::Commands::Manager+0x82>
    0x2d93948: mov    rdi,rax
    0x2d9394b: call   1fb52f0 <strcmp@plt>
    0x2d93950: test   eax,eax
    0x2d93952: jne    2d938d7
    0x2d93954: mov    rdi,r14
    0x2d93957: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2d9395c: mov    ebx,eax
    0x2d9395e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2d93963: mov    rdi,rax
    0x2d93966: call   1ee75d0 <GameCore::Game::GlobalParameters::UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME() const@plt>
    0x2d9396b: cmp    ebx,eax
    0x2d9396d: setg   bpl
    0x2d93971: jmp    2d938d9
    */
    throw "TODO: reconstruct 0x2d93880";
}
#endif // XP2 scaffold
