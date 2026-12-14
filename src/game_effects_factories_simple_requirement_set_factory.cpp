
#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>
// XP2 pending 0x244cd90
GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>::RequirementSetFactory() {
    /* XP2 assembly
    0x244cd90: push   rbx
    0x244cd91: mov    rbx,rdi
    0x244cd94: call   1e26610 <GameEffects::IRequirementSetFactory::IRequirementSetFactory()@plt>
    0x244cd99: mov    rax,QWORD PTR [rip+0x16d4e98]        # 3b21c38 <vtable for GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>+0xb0470>
    0x244cda0: add    rax,0x10
    0x244cda4: mov    QWORD PTR [rbx],rax
    0x244cda7: pop    rbx
    0x244cda8: ret
    */
    throw "TODO: reconstruct 0x244cd90";
}
// XP2 pending 0x244d030
GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>::~RequirementSetFactory() {
    /* XP2 assembly
    0x244d030: push   rbx
    0x244d031: mov    rbx,rdi
    0x244d034: call   1f097a0 <GameEffects::IRequirementSetFactory::~IRequirementSetFactory()@plt>
    0x244d039: mov    rdi,rbx
    0x244d03c: pop    rbx
    0x244d03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x244d030";
}
// XP2 pending 0x244d050
const char * GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>::GetTypeName() const {
    /* XP2 assembly
    0x244d050: lea    rax,[rip+0x9c4aab]        # 2e11b02 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52>
    0x244d057: ret
    */
    throw "TODO: reconstruct 0x244d050";
}
// XP2 pending 0x244d060
void GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x244d060: mov    rdi,rsi
    0x244d063: jmp    1efcd80 <GameEffects::RequirementSets::TestAll::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x244d060";
}
// XP2 pending 0x244d070
GameEffects::RequirementSetReference GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>::Create(const GameEffects::RequirementSetParameters & parameters) {
    /* XP2 assembly
    0x244d070: push   r15
    0x244d072: push   r14
    0x244d074: push   rbx
    0x244d075: sub    rsp,0x20
    0x244d079: mov    r14,rdx
    0x244d07c: mov    rbx,rdi
    0x244d07f: lea    r15,[rsp+0x8]
    0x244d084: mov    rdi,r15
    0x244d087: call   1e71ac0 <GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>::Allocator()@plt>
    0x244d08c: lea    rdi,[rsp+0x10]
    0x244d091: mov    rsi,r15
    0x244d094: call   1f6b640 <std::__1::shared_ptr<GameEffects::RequirementSets::TestAll> std::__1::shared_ptr<GameEffects::RequirementSets::TestAll>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>>(GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> const&)@plt>
    0x244d099: mov    rdi,QWORD PTR [rsp+0x10]
    0x244d09e: test   rdi,rdi
    0x244d0a1: je     244d0c6
    0x244d0a3: mov    rsi,r14
    0x244d0a6: call   1e396f0 <GameEffects::RequirementSets::SimpleRequirementSet::Initialize(GameEffects::RequirementSetParameters const&)@plt>
    0x244d0ab: mov    rax,QWORD PTR [rsp+0x10]
    0x244d0b0: mov    QWORD PTR [rbx],rax
    0x244d0b3: mov    rax,QWORD PTR [rsp+0x18]
    0x244d0b8: mov    QWORD PTR [rbx+0x8],rax
    0x244d0bc: xorps  xmm0,xmm0
    0x244d0bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x244d0c4: jmp    244d0cc
    0x244d0c6: xorps  xmm0,xmm0
    0x244d0c9: movups XMMWORD PTR [rbx],xmm0
    0x244d0cc: lea    rdi,[rsp+0x10]
    0x244d0d1: call   1e95e60 <std::__1::shared_ptr<GameEffects::RequirementSets::TestAll>::~shared_ptr()@plt>
    0x244d0d6: lea    rdi,[rsp+0x8]
    0x244d0db: call   1e50dd0 <GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>::~Allocator()@plt>
    0x244d0e0: mov    rax,rbx
    0x244d0e3: add    rsp,0x20
    0x244d0e7: pop    rbx
    0x244d0e8: pop    r14
    0x244d0ea: pop    r15
    0x244d0ec: ret
    0x244d0ed: mov    rbx,rax
    0x244d0f0: lea    rdi,[rsp+0x10]
    0x244d0f5: call   1e95e60 <std::__1::shared_ptr<GameEffects::RequirementSets::TestAll>::~shared_ptr()@plt>
    0x244d0fa: jmp    244d0ff
    0x244d0fc: mov    rbx,rax
    0x244d0ff: lea    rdi,[rsp+0x8]
    0x244d104: call   1e50dd0 <GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>::~Allocator()@plt>
    0x244d109: mov    rdi,rbx
    0x244d10c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x244d070";
}
// XP2 pending 0x244d120
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>::ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const {
    /* XP2 assembly
    0x244d120: push   rbp
    0x244d121: push   rbx
    0x244d122: push   rax
    0x244d123: mov    rbx,rsi
    0x244d126: cmp    QWORD PTR [rbx],0x0
    0x244d12a: je     244d14b
    0x244d12c: lea    rdi,[rip+0x9c49cf]        # 2e11b02 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52>
    0x244d133: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x244d138: mov    ebp,eax
    0x244d13a: mov    rdi,QWORD PTR [rbx]
    0x244d13d: mov    rax,QWORD PTR [rdi]
    0x244d140: call   QWORD PTR [rax+0x18]
    0x244d143: mov    ecx,eax
    0x244d145: xor    eax,eax
    0x244d147: cmp    ecx,ebp
    0x244d149: je     244d150
    0x244d14b: mov    eax,0x4
    0x244d150: add    rsp,0x8
    0x244d154: pop    rbx
    0x244d155: pop    rbp
    0x244d156: ret
    */
    throw "TODO: reconstruct 0x244d120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>
// XP2 pending 0x244d560
GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>::RequirementSetFactory() {
    /* XP2 assembly
    0x244d560: push   rbx
    0x244d561: mov    rbx,rdi
    0x244d564: call   1e26610 <GameEffects::IRequirementSetFactory::IRequirementSetFactory()@plt>
    0x244d569: mov    rax,QWORD PTR [rip+0x16c0658]        # 3b0dbc8 <vtable for GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>+0x9c300>
    0x244d570: add    rax,0x10
    0x244d574: mov    QWORD PTR [rbx],rax
    0x244d577: pop    rbx
    0x244d578: ret
    */
    throw "TODO: reconstruct 0x244d560";
}
// XP2 pending 0x244d650
GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>::~RequirementSetFactory() {
    /* XP2 assembly
    0x244d650: push   rbx
    0x244d651: mov    rbx,rdi
    0x244d654: call   1f097a0 <GameEffects::IRequirementSetFactory::~IRequirementSetFactory()@plt>
    0x244d659: mov    rdi,rbx
    0x244d65c: pop    rbx
    0x244d65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x244d650";
}
// XP2 pending 0x244d670
const char * GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>::GetTypeName() const {
    /* XP2 assembly
    0x244d670: lea    rax,[rip+0x9c44a3]        # 2e11b1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a>
    0x244d677: ret
    */
    throw "TODO: reconstruct 0x244d670";
}
// XP2 pending 0x244d680
void GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x244d680: mov    rdi,rsi
    0x244d683: jmp    1f311a0 <GameEffects::RequirementSets::TestAny::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x244d680";
}
// XP2 pending 0x244d690
GameEffects::RequirementSetReference GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>::Create(const GameEffects::RequirementSetParameters & parameters) {
    /* XP2 assembly
    0x244d690: push   r15
    0x244d692: push   r14
    0x244d694: push   rbx
    0x244d695: sub    rsp,0x20
    0x244d699: mov    r14,rdx
    0x244d69c: mov    rbx,rdi
    0x244d69f: lea    r15,[rsp+0x8]
    0x244d6a4: mov    rdi,r15
    0x244d6a7: call   1f5df10 <GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>::Allocator()@plt>
    0x244d6ac: lea    rdi,[rsp+0x10]
    0x244d6b1: mov    rsi,r15
    0x244d6b4: call   1f6f4e0 <std::__1::shared_ptr<GameEffects::RequirementSets::TestAny> std::__1::shared_ptr<GameEffects::RequirementSets::TestAny>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>>(GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> const&)@plt>
    0x244d6b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x244d6be: test   rdi,rdi
    0x244d6c1: je     244d6e6
    0x244d6c3: mov    rsi,r14
    0x244d6c6: call   1e396f0 <GameEffects::RequirementSets::SimpleRequirementSet::Initialize(GameEffects::RequirementSetParameters const&)@plt>
    0x244d6cb: mov    rax,QWORD PTR [rsp+0x10]
    0x244d6d0: mov    QWORD PTR [rbx],rax
    0x244d6d3: mov    rax,QWORD PTR [rsp+0x18]
    0x244d6d8: mov    QWORD PTR [rbx+0x8],rax
    0x244d6dc: xorps  xmm0,xmm0
    0x244d6df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x244d6e4: jmp    244d6ec
    0x244d6e6: xorps  xmm0,xmm0
    0x244d6e9: movups XMMWORD PTR [rbx],xmm0
    0x244d6ec: lea    rdi,[rsp+0x10]
    0x244d6f1: call   1e96180 <std::__1::shared_ptr<GameEffects::RequirementSets::TestAny>::~shared_ptr()@plt>
    0x244d6f6: lea    rdi,[rsp+0x8]
    0x244d6fb: call   1e6ad60 <GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>::~Allocator()@plt>
    0x244d700: mov    rax,rbx
    0x244d703: add    rsp,0x20
    0x244d707: pop    rbx
    0x244d708: pop    r14
    0x244d70a: pop    r15
    0x244d70c: ret
    0x244d70d: mov    rbx,rax
    0x244d710: lea    rdi,[rsp+0x10]
    0x244d715: call   1e96180 <std::__1::shared_ptr<GameEffects::RequirementSets::TestAny>::~shared_ptr()@plt>
    0x244d71a: jmp    244d71f
    0x244d71c: mov    rbx,rax
    0x244d71f: lea    rdi,[rsp+0x8]
    0x244d724: call   1e6ad60 <GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>::~Allocator()@plt>
    0x244d729: mov    rdi,rbx
    0x244d72c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x244d690";
}
// XP2 pending 0x244d740
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>::ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const {
    /* XP2 assembly
    0x244d740: push   rbp
    0x244d741: push   rbx
    0x244d742: push   rax
    0x244d743: mov    rbx,rsi
    0x244d746: cmp    QWORD PTR [rbx],0x0
    0x244d74a: je     244d76b
    0x244d74c: lea    rdi,[rip+0x9c43c7]        # 2e11b1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a>
    0x244d753: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x244d758: mov    ebp,eax
    0x244d75a: mov    rdi,QWORD PTR [rbx]
    0x244d75d: mov    rax,QWORD PTR [rdi]
    0x244d760: call   QWORD PTR [rax+0x18]
    0x244d763: mov    ecx,eax
    0x244d765: xor    eax,eax
    0x244d767: cmp    ecx,ebp
    0x244d769: je     244d770
    0x244d76b: mov    eax,0x4
    0x244d770: add    rsp,0x8
    0x244d774: pop    rbx
    0x244d775: pop    rbp
    0x244d776: ret
    */
    throw "TODO: reconstruct 0x244d740";
}
#endif // XP2 scaffold
