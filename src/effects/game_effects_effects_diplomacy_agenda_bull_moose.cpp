
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaBullMoose
// XP2 pending 0x2433c20
GameEffects::Effects::DiplomacyAgendaBullMoose::~DiplomacyAgendaBullMoose() {
    /* XP2 assembly
    0x2433c20: push   rbx
    0x2433c21: mov    rbx,rdi
    0x2433c24: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433c29: mov    rdi,rbx
    0x2433c2c: pop    rbx
    0x2433c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433c20";
}
// XP2 pending 0x24d3970
GameEffects::Effects::DiplomacyAgendaBullMoose::DiplomacyAgendaBullMoose() {
    /* XP2 assembly
    0x24d3970: push   rbx
    0x24d3971: mov    rbx,rdi
    0x24d3974: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d3979: mov    rax,QWORD PTR [rip+0x1635680]        # 3b09000 <vtable for GameEffects::Effects::DiplomacyAgendaBullMoose+0xc3268>
    0x24d3980: add    rax,0x10
    0x24d3984: mov    QWORD PTR [rbx],rax
    0x24d3987: pop    rbx
    0x24d3988: ret
    */
    throw "TODO: reconstruct 0x24d3970";
}
// XP2 pending 0x235f420
const char * GameEffects::Effects::DiplomacyAgendaBullMoose::GetTypeName() {
    /* XP2 assembly
    0x235f420: lea    rax,[rip+0xb3a507]        # 2e9992e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41fe>
    0x235f427: ret
    */
    throw "TODO: reconstruct 0x235f420";
}
// XP2 pending 0x235f430
void GameEffects::Effects::DiplomacyAgendaBullMoose::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235f430: ret
    */
    throw "TODO: reconstruct 0x235f430";
}
// XP2 pending 0x235f460
bool GameEffects::Effects::DiplomacyAgendaBullMoose::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x235f460: push   rbp
    0x235f461: push   r15
    0x235f463: push   r14
    0x235f465: push   r13
    0x235f467: push   r12
    0x235f469: push   rbx
    0x235f46a: sub    rsp,0x18
    0x235f46e: mov    r14d,edx
    0x235f471: mov    r13,rsi
    0x235f474: mov    QWORD PTR [rsp+0x10],rdi
    0x235f479: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x235f47e: mov    r12,rax
    0x235f481: mov    rdi,QWORD PTR [r13+0x0]
    0x235f485: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x235f48a: mov    rdi,rax
    0x235f48d: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x235f492: mov    ebp,eax
    0x235f494: mov    rdi,r12
    0x235f497: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x235f49c: xor    edx,edx
    0x235f49e: mov    edi,0x0
    0x235f4a3: mov    ebx,0x0
    0x235f4a8: test   eax,eax
    0x235f4aa: jle    235f562
    0x235f4b0: mov    DWORD PTR [rsp+0x4],r14d
    0x235f4b5: xor    ebx,ebx
    0x235f4b7: mov    DWORD PTR [rsp+0xc],0x0
    0x235f4bf: mov    DWORD PTR [rsp+0x8],0x0
    0x235f4c7: nop    WORD PTR [rax+rax*1+0x0]
    0x235f4d0: mov    rax,QWORD PTR [r12]
    0x235f4d4: mov    rdi,r12
    0x235f4d7: mov    esi,ebx
    0x235f4d9: call   QWORD PTR [rax+0x58]
    0x235f4dc: mov    r14,rax
    0x235f4df: mov    rdi,r14
    0x235f4e2: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x235f4e7: mov    r15d,eax
    0x235f4ea: mov    rdi,QWORD PTR [r13+0x0]
    0x235f4ee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x235f4f3: cmp    r15d,eax
    0x235f4f6: jne    235f525
    0x235f4f8: mov    rax,QWORD PTR [r14]
    0x235f4fb: mov    rdi,r14
    0x235f4fe: call   QWORD PTR [rax+0x30]
    0x235f501: cmp    eax,0x4
    0x235f504: jl     235f510
    0x235f506: add    DWORD PTR [rsp+0xc],0x1
    0x235f50b: jmp    235f525
    0x235f50d: nop    DWORD PTR [rax]
    0x235f510: mov    rax,QWORD PTR [r14]
    0x235f513: mov    rdi,r14
    0x235f516: call   QWORD PTR [rax+0x30]
    0x235f519: xor    ecx,ecx
    0x235f51b: cmp    eax,0x2
    0x235f51e: setl   cl
    0x235f521: add    DWORD PTR [rsp+0x8],ecx
    0x235f525: add    ebx,0x1
    0x235f528: mov    rdi,r12
    0x235f52b: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x235f530: cmp    ebx,eax
    0x235f532: jl     235f4d0
    0x235f534: mov    edi,DWORD PTR [rsp+0xc]
    0x235f538: mov    eax,edi
    0x235f53a: mov    ebx,DWORD PTR [rsp+0x8]
    0x235f53e: sub    eax,ebx
    0x235f540: jbe    235f55b
    0x235f542: lea    ecx,[rbp+rbp*1+0x0]
    0x235f546: mov    esi,0x8
    0x235f54b: cmp    eax,ecx
    0x235f54d: mov    r14d,DWORD PTR [rsp+0x4]
    0x235f552: mov    edx,0x0
    0x235f557: jb     235f562
    0x235f559: jmp    235f579
    0x235f55b: mov    r14d,DWORD PTR [rsp+0x4]
    0x235f560: xor    edx,edx
    0x235f562: mov    eax,ebx
    0x235f564: sub    eax,edi
    0x235f566: xor    ecx,ecx
    0x235f568: cmp    eax,ebp
    0x235f56a: setb   cl
    0x235f56d: cmp    ebx,edi
    0x235f56f: lea    esi,[rcx*8-0x8]
    0x235f576: cmovbe esi,edx
    0x235f579: mov    rbp,QWORD PTR [rsp+0x10]
    0x235f57e: mov    rdi,rbp
    0x235f581: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x235f586: mov    rdi,rbp
    0x235f589: mov    rsi,r13
    0x235f58c: mov    edx,r14d
    0x235f58f: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x235f594: mov    al,0x1
    0x235f596: add    rsp,0x18
    0x235f59a: pop    rbx
    0x235f59b: pop    r12
    0x235f59d: pop    r13
    0x235f59f: pop    r14
    0x235f5a1: pop    r15
    0x235f5a3: pop    rbp
    0x235f5a4: ret
    */
    throw "TODO: reconstruct 0x235f460";
}
// XP2 pending 0x235f780
bool GameEffects::Effects::DiplomacyAgendaBullMoose::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x235f780: mov    al,0x1
    0x235f782: ret
    */
    throw "TODO: reconstruct 0x235f780";
}
// XP2 pending 0x235f790
bool GameEffects::Effects::DiplomacyAgendaBullMoose::SupportsRemove() const {
    /* XP2 assembly
    0x235f790: xor    eax,eax
    0x235f792: ret
    */
    throw "TODO: reconstruct 0x235f790";
}
// XP2 pending 0x235f820
void GameEffects::Effects::DiplomacyAgendaBullMoose::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235f820: push   rbx
    0x235f821: sub    rsp,0x10
    0x235f825: mov    rax,QWORD PTR [rcx]
    0x235f828: mov    QWORD PTR [rsp],rax
    0x235f82c: mov    rax,QWORD PTR [rcx+0x8]
    0x235f830: mov    QWORD PTR [rsp+0x8],rax
    0x235f835: test   rax,rax
    0x235f838: je     235f843
    0x235f83a: lock add QWORD PTR [rax+0x8],0x1
    0x235f843: mov    rcx,rsp
    0x235f846: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x235f84b: mov    rdi,rsp
    0x235f84e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f853: add    rsp,0x10
    0x235f857: pop    rbx
    0x235f858: ret
    0x235f859: mov    rbx,rax
    0x235f85c: mov    rdi,rsp
    0x235f85f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f864: mov    rdi,rbx
    0x235f867: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235f820";
}
// XP2 pending 0x235f7a0
const char * GameEffects::Effects::DiplomacyAgendaBullMoose::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x235f7a0: push   rax
    0x235f7a1: cmp    esi,0xffffffff
    0x235f7a4: je     235f7c1
    0x235f7a6: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x235f7ab: test   eax,eax
    0x235f7ad: lea    rcx,[rip+0xb3a19d]        # 2e99951 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4221>
    0x235f7b4: lea    rax,[rip+0xb3a1c4]        # 2e9997f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x424f>
    0x235f7bb: cmovg  rax,rcx
    0x235f7bf: pop    rcx
    0x235f7c0: ret
    0x235f7c1: lea    rax,[rip+0xb3a1b7]        # 2e9997f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x424f>
    0x235f7c8: pop    rcx
    0x235f7c9: ret
    */
    throw "TODO: reconstruct 0x235f7a0";
}
// XP2 pending 0x235f440
bool GameEffects::Effects::DiplomacyAgendaBullMoose::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235f440: push   rbx
    0x235f441: sub    rsp,0x20
    0x235f445: mov    rbx,rsp
    0x235f448: mov    rdi,rbx
    0x235f44b: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235f450: mov    rdi,rbx
    0x235f453: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235f458: mov    al,0x1
    0x235f45a: add    rsp,0x20
    0x235f45e: pop    rbx
    0x235f45f: ret
    */
    throw "TODO: reconstruct 0x235f440";
}
#endif // XP2 scaffold
