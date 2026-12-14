
#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>
// XP2 pending 0x24fc0a0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::RequirementFactory() {
    /* XP2 assembly
    0x24fc0a0: push   rbx
    0x24fc0a1: mov    rbx,rdi
    0x24fc0a4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x24fc0a9: mov    rax,QWORD PTR [rip+0x161e548]        # 3b1a5f8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>+0x92d90>
    0x24fc0b0: add    rax,0x10
    0x24fc0b4: mov    QWORD PTR [rbx],rax
    0x24fc0b7: pop    rbx
    0x24fc0b8: ret
    */
    throw "TODO: reconstruct 0x24fc0a0";
}
// XP2 pending 0x24fc190
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::~RequirementFactory() {
    /* XP2 assembly
    0x24fc190: push   rbx
    0x24fc191: mov    rbx,rdi
    0x24fc194: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x24fc199: mov    rdi,rbx
    0x24fc19c: pop    rbx
    0x24fc19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fc190";
}
// XP2 pending 0x24fc1b0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::GetTypeName() const {
    /* XP2 assembly
    0x24fc1b0: lea    rax,[rip+0x99f8b2]        # 2e9ba69 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6339>
    0x24fc1b7: ret
    */
    throw "TODO: reconstruct 0x24fc1b0";
}
// XP2 pending 0x24fc1c0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24fc1c0: ret
    */
    throw "TODO: reconstruct 0x24fc1c0";
}
// XP2 pending 0x24fc1d0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x24fc1d0: push   r15
    0x24fc1d2: push   r14
    0x24fc1d4: push   rbx
    0x24fc1d5: sub    rsp,0x20
    0x24fc1d9: mov    r14,rdx
    0x24fc1dc: mov    r15,rdi
    0x24fc1df: lea    rbx,[rsp+0x8]
    0x24fc1e4: mov    rdi,rbx
    0x24fc1e7: call   1fa0220 <GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>::Allocator()@plt>
    0x24fc1ec: lea    rdi,[rsp+0x10]
    0x24fc1f1: mov    rsi,rbx
    0x24fc1f4: call   1e3e160 <std::__1::shared_ptr<GameEffects::Requirements::Ally> std::__1::shared_ptr<GameEffects::Requirements::Ally>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>>(GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> const&)@plt>
    0x24fc1f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24fc1fe: test   rdi,rdi
    0x24fc201: je     24fc22a
    0x24fc203: mov    rsi,r14
    0x24fc206: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x24fc20b: test   al,al
    0x24fc20d: je     24fc22a
    0x24fc20f: mov    rax,QWORD PTR [rsp+0x10]
    0x24fc214: mov    QWORD PTR [r15],rax
    0x24fc217: mov    rax,QWORD PTR [rsp+0x18]
    0x24fc21c: mov    QWORD PTR [r15+0x8],rax
    0x24fc220: xorps  xmm0,xmm0
    0x24fc223: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24fc228: jmp    24fc231
    0x24fc22a: xorps  xmm0,xmm0
    0x24fc22d: movups XMMWORD PTR [r15],xmm0
    0x24fc231: lea    rdi,[rsp+0x10]
    0x24fc236: call   1e67000 <std::__1::shared_ptr<GameEffects::Requirements::Ally>::~shared_ptr()@plt>
    0x24fc23b: lea    rdi,[rsp+0x8]
    0x24fc240: call   1fa5d90 <GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>::~Allocator()@plt>
    0x24fc245: mov    rax,r15
    0x24fc248: add    rsp,0x20
    0x24fc24c: pop    rbx
    0x24fc24d: pop    r14
    0x24fc24f: pop    r15
    0x24fc251: ret
    0x24fc252: mov    rbx,rax
    0x24fc255: lea    rdi,[rsp+0x10]
    0x24fc25a: call   1e67000 <std::__1::shared_ptr<GameEffects::Requirements::Ally>::~shared_ptr()@plt>
    0x24fc25f: jmp    24fc264
    0x24fc261: mov    rbx,rax
    0x24fc264: lea    rdi,[rsp+0x8]
    0x24fc269: call   1fa5d90 <GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>::~Allocator()@plt>
    0x24fc26e: mov    rdi,rbx
    0x24fc271: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fc1d0";
}
// XP2 pending 0x24fc280
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x24fc280: push   rbp
    0x24fc281: push   r15
    0x24fc283: push   r14
    0x24fc285: push   r13
    0x24fc287: push   r12
    0x24fc289: push   rbx
    0x24fc28a: sub    rsp,0xc8
    0x24fc291: mov    rbx,rsi
    0x24fc294: lea    rdi,[rsp+0x20]
    0x24fc299: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x24fc29e: mov    rdi,QWORD PTR [rbx]
    0x24fc2a1: mov    rax,QWORD PTR [rdi]
    0x24fc2a4: call   QWORD PTR [rax+0x28]
    0x24fc2a7: mov    r13,rax
    0x24fc2aa: lea    rdi,[rsp+0x20]
    0x24fc2af: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x24fc2b4: mov    rbx,QWORD PTR [rax]
    0x24fc2b7: mov    r14,QWORD PTR [rax+0x8]
    0x24fc2bb: cmp    rbx,r14
    0x24fc2be: je     24fc3a2
    0x24fc2c4: mov    rax,r13
    0x24fc2c7: add    rax,0x10
    0x24fc2cb: mov    QWORD PTR [rsp+0x18],rax
    0x24fc2d0: mov    DWORD PTR [rsp+0x4],0x0
    0x24fc2d8: lea    r12,[rsp+0x10]
    0x24fc2dd: nop    DWORD PTR [rax]
    0x24fc2e0: mov    rdi,rbx
    0x24fc2e3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x24fc2e8: test   al,al
    0x24fc2ea: je     24fc390
    0x24fc2f0: mov    rax,r13
    0x24fc2f3: mov    r13,QWORD PTR [rax]
    0x24fc2f6: mov    r15,rax
    0x24fc2f9: mov    rbp,QWORD PTR [rax+0x8]
    0x24fc2fd: mov    QWORD PTR [rsp+0x10],rbx
    0x24fc302: cmp    r13,rbp
    0x24fc305: je     24fc328
    0x24fc307: nop    WORD PTR [rax+rax*1+0x0]
    0x24fc310: mov    rdi,r12
    0x24fc313: mov    rsi,r13
    0x24fc316: call   1e29e50 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x24fc31b: test   al,al
    0x24fc31d: jne    24fc328
    0x24fc31f: add    r13,0x78
    0x24fc323: cmp    rbp,r13
    0x24fc326: jne    24fc310
    0x24fc328: mov    rax,r15
    0x24fc32b: mov    r15,QWORD PTR [rax+0x8]
    0x24fc32f: cmp    r13,r15
    0x24fc332: mov    r13,rax
    0x24fc335: jne    24fc390
    0x24fc337: mov    rdi,rbx
    0x24fc33a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x24fc33f: mov    QWORD PTR [rsp+0x10],rax
    0x24fc344: mov    rdi,rbx
    0x24fc347: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x24fc34c: mov    QWORD PTR [rsp+0x8],rax
    0x24fc351: cmp    r15,QWORD PTR [r13+0x10]
    0x24fc355: jae    24fc373
    0x24fc357: mov    rdi,QWORD PTR [rsp+0x18]
    0x24fc35c: mov    rsi,r15
    0x24fc35f: mov    rdx,r12
    0x24fc362: lea    rcx,[rsp+0x8]
    0x24fc367: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x24fc36c: add    QWORD PTR [r13+0x8],0x78
    0x24fc371: jmp    24fc383
    0x24fc373: mov    rdi,r13
    0x24fc376: mov    rsi,r12
    0x24fc379: lea    rdx,[rsp+0x8]
    0x24fc37e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x24fc383: mov    al,0x1
    0x24fc385: mov    DWORD PTR [rsp+0x4],eax
    0x24fc389: nop    DWORD PTR [rax+0x0]
    0x24fc390: add    rbx,0xd0
    0x24fc397: cmp    rbx,r14
    0x24fc39a: jne    24fc2e0
    0x24fc3a0: jmp    24fc3aa
    0x24fc3a2: mov    DWORD PTR [rsp+0x4],0x0
    0x24fc3aa: mov    ebx,DWORD PTR [rsp+0x4]
    0x24fc3ae: and    bl,0x1
    0x24fc3b1: lea    rdi,[rsp+0x20]
    0x24fc3b6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x24fc3bb: mov    eax,ebx
    0x24fc3bd: add    rsp,0xc8
    0x24fc3c4: pop    rbx
    0x24fc3c5: pop    r12
    0x24fc3c7: pop    r13
    0x24fc3c9: pop    r14
    0x24fc3cb: pop    r15
    0x24fc3cd: pop    rbp
    0x24fc3ce: ret
    0x24fc3cf: jmp    24fc3d1
    0x24fc3d1: mov    rbx,rax
    0x24fc3d4: lea    rdi,[rsp+0x20]
    0x24fc3d9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x24fc3de: mov    rdi,rbx
    0x24fc3e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fc280";
}
// XP2 pending 0x24fc3f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Ally>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x24fc3f0: push   rbp
    0x24fc3f1: push   rbx
    0x24fc3f2: push   rax
    0x24fc3f3: mov    rbx,rsi
    0x24fc3f6: cmp    QWORD PTR [rbx],0x0
    0x24fc3fa: je     24fc41b
    0x24fc3fc: lea    rdi,[rip+0x99f666]        # 2e9ba69 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6339>
    0x24fc403: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24fc408: mov    ebp,eax
    0x24fc40a: mov    rdi,QWORD PTR [rbx]
    0x24fc40d: mov    rax,QWORD PTR [rdi]
    0x24fc410: call   QWORD PTR [rax+0x18]
    0x24fc413: mov    ecx,eax
    0x24fc415: xor    eax,eax
    0x24fc417: cmp    ecx,ebp
    0x24fc419: je     24fc420
    0x24fc41b: mov    eax,0x4
    0x24fc420: add    rsp,0x8
    0x24fc424: pop    rbx
    0x24fc425: pop    rbp
    0x24fc426: ret
    */
    throw "TODO: reconstruct 0x24fc3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>
// XP2 pending 0x25565d0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::RequirementFactory() {
    /* XP2 assembly
    0x25565d0: push   rbx
    0x25565d1: mov    rbx,rdi
    0x25565d4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x25565d9: mov    rax,QWORD PTR [rip+0x15c9b50]        # 3b20130 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>+0x913f8>
    0x25565e0: add    rax,0x10
    0x25565e4: mov    QWORD PTR [rbx],rax
    0x25565e7: pop    rbx
    0x25565e8: ret
    */
    throw "TODO: reconstruct 0x25565d0";
}
// XP2 pending 0x25566c0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::~RequirementFactory() {
    /* XP2 assembly
    0x25566c0: push   rbx
    0x25566c1: mov    rbx,rdi
    0x25566c4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x25566c9: mov    rdi,rbx
    0x25566cc: pop    rbx
    0x25566cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25566c0";
}
// XP2 pending 0x25566e0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::GetTypeName() const {
    /* XP2 assembly
    0x25566e0: lea    rax,[rip+0x946f54]        # 2e9d63b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f0b>
    0x25566e7: ret
    */
    throw "TODO: reconstruct 0x25566e0";
}
// XP2 pending 0x25566f0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25566f0: ret
    */
    throw "TODO: reconstruct 0x25566f0";
}
// XP2 pending 0x2556700
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2556700: push   r15
    0x2556702: push   r14
    0x2556704: push   rbx
    0x2556705: sub    rsp,0x20
    0x2556709: mov    r14,rdx
    0x255670c: mov    r15,rdi
    0x255670f: lea    rbx,[rsp+0x8]
    0x2556714: mov    rdi,rbx
    0x2556717: call   1eca3f0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>::Allocator()@plt>
    0x255671c: lea    rdi,[rsp+0x10]
    0x2556721: mov    rsi,rbx
    0x2556724: call   1fa1210 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathKilledByUnit> std::__1::shared_ptr<GameEffects::Requirements::UnitDeathKilledByUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> const&)@plt>
    0x2556729: mov    rdi,QWORD PTR [rsp+0x10]
    0x255672e: test   rdi,rdi
    0x2556731: je     255675a
    0x2556733: mov    rsi,r14
    0x2556736: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255673b: test   al,al
    0x255673d: je     255675a
    0x255673f: mov    rax,QWORD PTR [rsp+0x10]
    0x2556744: mov    QWORD PTR [r15],rax
    0x2556747: mov    rax,QWORD PTR [rsp+0x18]
    0x255674c: mov    QWORD PTR [r15+0x8],rax
    0x2556750: xorps  xmm0,xmm0
    0x2556753: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2556758: jmp    2556761
    0x255675a: xorps  xmm0,xmm0
    0x255675d: movups XMMWORD PTR [r15],xmm0
    0x2556761: lea    rdi,[rsp+0x10]
    0x2556766: call   1ea7de0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathKilledByUnit>::~shared_ptr()@plt>
    0x255676b: lea    rdi,[rsp+0x8]
    0x2556770: call   1f5c9c0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>::~Allocator()@plt>
    0x2556775: mov    rax,r15
    0x2556778: add    rsp,0x20
    0x255677c: pop    rbx
    0x255677d: pop    r14
    0x255677f: pop    r15
    0x2556781: ret
    0x2556782: mov    rbx,rax
    0x2556785: lea    rdi,[rsp+0x10]
    0x255678a: call   1ea7de0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathKilledByUnit>::~shared_ptr()@plt>
    0x255678f: jmp    2556794
    0x2556791: mov    rbx,rax
    0x2556794: lea    rdi,[rsp+0x8]
    0x2556799: call   1f5c9c0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>::~Allocator()@plt>
    0x255679e: mov    rdi,rbx
    0x25567a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2556700";
}
// XP2 pending 0x25567b0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25567b0: push   rbp
    0x25567b1: push   r15
    0x25567b3: push   r14
    0x25567b5: push   r13
    0x25567b7: push   r12
    0x25567b9: push   rbx
    0x25567ba: sub    rsp,0xc8
    0x25567c1: mov    rbx,rsi
    0x25567c4: lea    rdi,[rsp+0x20]
    0x25567c9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x25567ce: mov    rdi,QWORD PTR [rbx]
    0x25567d1: mov    rax,QWORD PTR [rdi]
    0x25567d4: call   QWORD PTR [rax+0x28]
    0x25567d7: mov    r13,rax
    0x25567da: lea    rdi,[rsp+0x20]
    0x25567df: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x25567e4: mov    rbx,QWORD PTR [rax]
    0x25567e7: mov    r14,QWORD PTR [rax+0x8]
    0x25567eb: cmp    rbx,r14
    0x25567ee: je     25568d2
    0x25567f4: mov    rax,r13
    0x25567f7: add    rax,0x10
    0x25567fb: mov    QWORD PTR [rsp+0x18],rax
    0x2556800: mov    DWORD PTR [rsp+0x4],0x0
    0x2556808: lea    r12,[rsp+0x10]
    0x255680d: nop    DWORD PTR [rax]
    0x2556810: mov    rdi,rbx
    0x2556813: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2556818: test   al,al
    0x255681a: je     25568c0
    0x2556820: mov    rax,r13
    0x2556823: mov    r13,QWORD PTR [rax]
    0x2556826: mov    r15,rax
    0x2556829: mov    rbp,QWORD PTR [rax+0x8]
    0x255682d: mov    QWORD PTR [rsp+0x10],rbx
    0x2556832: cmp    r13,rbp
    0x2556835: je     2556858
    0x2556837: nop    WORD PTR [rax+rax*1+0x0]
    0x2556840: mov    rdi,r12
    0x2556843: mov    rsi,r13
    0x2556846: call   1f7d950 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255684b: test   al,al
    0x255684d: jne    2556858
    0x255684f: add    r13,0x78
    0x2556853: cmp    rbp,r13
    0x2556856: jne    2556840
    0x2556858: mov    rax,r15
    0x255685b: mov    r15,QWORD PTR [rax+0x8]
    0x255685f: cmp    r13,r15
    0x2556862: mov    r13,rax
    0x2556865: jne    25568c0
    0x2556867: mov    rdi,rbx
    0x255686a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255686f: mov    QWORD PTR [rsp+0x10],rax
    0x2556874: mov    rdi,rbx
    0x2556877: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255687c: mov    QWORD PTR [rsp+0x8],rax
    0x2556881: cmp    r15,QWORD PTR [r13+0x10]
    0x2556885: jae    25568a3
    0x2556887: mov    rdi,QWORD PTR [rsp+0x18]
    0x255688c: mov    rsi,r15
    0x255688f: mov    rdx,r12
    0x2556892: lea    rcx,[rsp+0x8]
    0x2556897: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255689c: add    QWORD PTR [r13+0x8],0x78
    0x25568a1: jmp    25568b3
    0x25568a3: mov    rdi,r13
    0x25568a6: mov    rsi,r12
    0x25568a9: lea    rdx,[rsp+0x8]
    0x25568ae: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x25568b3: mov    al,0x1
    0x25568b5: mov    DWORD PTR [rsp+0x4],eax
    0x25568b9: nop    DWORD PTR [rax+0x0]
    0x25568c0: add    rbx,0xd0
    0x25568c7: cmp    rbx,r14
    0x25568ca: jne    2556810
    0x25568d0: jmp    25568da
    0x25568d2: mov    DWORD PTR [rsp+0x4],0x0
    0x25568da: mov    ebx,DWORD PTR [rsp+0x4]
    0x25568de: and    bl,0x1
    0x25568e1: lea    rdi,[rsp+0x20]
    0x25568e6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25568eb: mov    eax,ebx
    0x25568ed: add    rsp,0xc8
    0x25568f4: pop    rbx
    0x25568f5: pop    r12
    0x25568f7: pop    r13
    0x25568f9: pop    r14
    0x25568fb: pop    r15
    0x25568fd: pop    rbp
    0x25568fe: ret
    0x25568ff: jmp    2556901
    0x2556901: mov    rbx,rax
    0x2556904: lea    rdi,[rsp+0x20]
    0x2556909: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255690e: mov    rdi,rbx
    0x2556911: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25567b0";
}
// XP2 pending 0x2556920
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathKilledByUnit>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2556920: push   rbp
    0x2556921: push   rbx
    0x2556922: push   rax
    0x2556923: mov    rbx,rsi
    0x2556926: cmp    QWORD PTR [rbx],0x0
    0x255692a: je     255694b
    0x255692c: lea    rdi,[rip+0x946d08]        # 2e9d63b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f0b>
    0x2556933: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2556938: mov    ebp,eax
    0x255693a: mov    rdi,QWORD PTR [rbx]
    0x255693d: mov    rax,QWORD PTR [rdi]
    0x2556940: call   QWORD PTR [rax+0x18]
    0x2556943: mov    ecx,eax
    0x2556945: xor    eax,eax
    0x2556947: cmp    ecx,ebp
    0x2556949: je     2556950
    0x255694b: mov    eax,0x4
    0x2556950: add    rsp,0x8
    0x2556954: pop    rbx
    0x2556955: pop    rbp
    0x2556956: ret
    */
    throw "TODO: reconstruct 0x2556920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>
// XP2 pending 0x2556db0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::RequirementFactory() {
    /* XP2 assembly
    0x2556db0: push   rbx
    0x2556db1: mov    rbx,rdi
    0x2556db4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2556db9: mov    rax,QWORD PTR [rip+0x15c27f8]        # 3b195b8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>+0x8a7d0>
    0x2556dc0: add    rax,0x10
    0x2556dc4: mov    QWORD PTR [rbx],rax
    0x2556dc7: pop    rbx
    0x2556dc8: ret
    */
    throw "TODO: reconstruct 0x2556db0";
}
// XP2 pending 0x2556ea0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::~RequirementFactory() {
    /* XP2 assembly
    0x2556ea0: push   rbx
    0x2556ea1: mov    rbx,rdi
    0x2556ea4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2556ea9: mov    rdi,rbx
    0x2556eac: pop    rbx
    0x2556ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2556ea0";
}
// XP2 pending 0x2556ec0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::GetTypeName() const {
    /* XP2 assembly
    0x2556ec0: lea    rax,[rip+0x946799]        # 2e9d660 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f30>
    0x2556ec7: ret
    */
    throw "TODO: reconstruct 0x2556ec0";
}
// XP2 pending 0x2556ed0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2556ed0: ret
    */
    throw "TODO: reconstruct 0x2556ed0";
}
// XP2 pending 0x2556ee0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2556ee0: push   r15
    0x2556ee2: push   r14
    0x2556ee4: push   rbx
    0x2556ee5: sub    rsp,0x20
    0x2556ee9: mov    r14,rdx
    0x2556eec: mov    r15,rdi
    0x2556eef: lea    rbx,[rsp+0x8]
    0x2556ef4: mov    rdi,rbx
    0x2556ef7: call   1e9a510 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>::Allocator()@plt>
    0x2556efc: lea    rdi,[rsp+0x10]
    0x2556f01: mov    rsi,rbx
    0x2556f04: call   1e3bcf0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathSpecificUnitType> std::__1::shared_ptr<GameEffects::Requirements::UnitDeathSpecificUnitType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> const&)@plt>
    0x2556f09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2556f0e: test   rdi,rdi
    0x2556f11: je     2556f3a
    0x2556f13: mov    rsi,r14
    0x2556f16: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x2556f1b: test   al,al
    0x2556f1d: je     2556f3a
    0x2556f1f: mov    rax,QWORD PTR [rsp+0x10]
    0x2556f24: mov    QWORD PTR [r15],rax
    0x2556f27: mov    rax,QWORD PTR [rsp+0x18]
    0x2556f2c: mov    QWORD PTR [r15+0x8],rax
    0x2556f30: xorps  xmm0,xmm0
    0x2556f33: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2556f38: jmp    2556f41
    0x2556f3a: xorps  xmm0,xmm0
    0x2556f3d: movups XMMWORD PTR [r15],xmm0
    0x2556f41: lea    rdi,[rsp+0x10]
    0x2556f46: call   1e08e00 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathSpecificUnitType>::~shared_ptr()@plt>
    0x2556f4b: lea    rdi,[rsp+0x8]
    0x2556f50: call   1e2d140 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>::~Allocator()@plt>
    0x2556f55: mov    rax,r15
    0x2556f58: add    rsp,0x20
    0x2556f5c: pop    rbx
    0x2556f5d: pop    r14
    0x2556f5f: pop    r15
    0x2556f61: ret
    0x2556f62: mov    rbx,rax
    0x2556f65: lea    rdi,[rsp+0x10]
    0x2556f6a: call   1e08e00 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathSpecificUnitType>::~shared_ptr()@plt>
    0x2556f6f: jmp    2556f74
    0x2556f71: mov    rbx,rax
    0x2556f74: lea    rdi,[rsp+0x8]
    0x2556f79: call   1e2d140 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>::~Allocator()@plt>
    0x2556f7e: mov    rdi,rbx
    0x2556f81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2556ee0";
}
// XP2 pending 0x2556f90
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2556f90: push   rbp
    0x2556f91: push   r15
    0x2556f93: push   r14
    0x2556f95: push   r13
    0x2556f97: push   r12
    0x2556f99: push   rbx
    0x2556f9a: sub    rsp,0xc8
    0x2556fa1: mov    rbx,rsi
    0x2556fa4: lea    rdi,[rsp+0x20]
    0x2556fa9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x2556fae: mov    rdi,QWORD PTR [rbx]
    0x2556fb1: mov    rax,QWORD PTR [rdi]
    0x2556fb4: call   QWORD PTR [rax+0x28]
    0x2556fb7: mov    r13,rax
    0x2556fba: lea    rdi,[rsp+0x20]
    0x2556fbf: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2556fc4: mov    rbx,QWORD PTR [rax]
    0x2556fc7: mov    r14,QWORD PTR [rax+0x8]
    0x2556fcb: cmp    rbx,r14
    0x2556fce: je     25570b2
    0x2556fd4: mov    rax,r13
    0x2556fd7: add    rax,0x10
    0x2556fdb: mov    QWORD PTR [rsp+0x18],rax
    0x2556fe0: mov    DWORD PTR [rsp+0x4],0x0
    0x2556fe8: lea    r12,[rsp+0x10]
    0x2556fed: nop    DWORD PTR [rax]
    0x2556ff0: mov    rdi,rbx
    0x2556ff3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2556ff8: test   al,al
    0x2556ffa: je     25570a0
    0x2557000: mov    rax,r13
    0x2557003: mov    r13,QWORD PTR [rax]
    0x2557006: mov    r15,rax
    0x2557009: mov    rbp,QWORD PTR [rax+0x8]
    0x255700d: mov    QWORD PTR [rsp+0x10],rbx
    0x2557012: cmp    r13,rbp
    0x2557015: je     2557038
    0x2557017: nop    WORD PTR [rax+rax*1+0x0]
    0x2557020: mov    rdi,r12
    0x2557023: mov    rsi,r13
    0x2557026: call   1e9b490 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255702b: test   al,al
    0x255702d: jne    2557038
    0x255702f: add    r13,0x78
    0x2557033: cmp    rbp,r13
    0x2557036: jne    2557020
    0x2557038: mov    rax,r15
    0x255703b: mov    r15,QWORD PTR [rax+0x8]
    0x255703f: cmp    r13,r15
    0x2557042: mov    r13,rax
    0x2557045: jne    25570a0
    0x2557047: mov    rdi,rbx
    0x255704a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255704f: mov    QWORD PTR [rsp+0x10],rax
    0x2557054: mov    rdi,rbx
    0x2557057: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255705c: mov    QWORD PTR [rsp+0x8],rax
    0x2557061: cmp    r15,QWORD PTR [r13+0x10]
    0x2557065: jae    2557083
    0x2557067: mov    rdi,QWORD PTR [rsp+0x18]
    0x255706c: mov    rsi,r15
    0x255706f: mov    rdx,r12
    0x2557072: lea    rcx,[rsp+0x8]
    0x2557077: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255707c: add    QWORD PTR [r13+0x8],0x78
    0x2557081: jmp    2557093
    0x2557083: mov    rdi,r13
    0x2557086: mov    rsi,r12
    0x2557089: lea    rdx,[rsp+0x8]
    0x255708e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2557093: mov    al,0x1
    0x2557095: mov    DWORD PTR [rsp+0x4],eax
    0x2557099: nop    DWORD PTR [rax+0x0]
    0x25570a0: add    rbx,0xd0
    0x25570a7: cmp    rbx,r14
    0x25570aa: jne    2556ff0
    0x25570b0: jmp    25570ba
    0x25570b2: mov    DWORD PTR [rsp+0x4],0x0
    0x25570ba: mov    ebx,DWORD PTR [rsp+0x4]
    0x25570be: and    bl,0x1
    0x25570c1: lea    rdi,[rsp+0x20]
    0x25570c6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25570cb: mov    eax,ebx
    0x25570cd: add    rsp,0xc8
    0x25570d4: pop    rbx
    0x25570d5: pop    r12
    0x25570d7: pop    r13
    0x25570d9: pop    r14
    0x25570db: pop    r15
    0x25570dd: pop    rbp
    0x25570de: ret
    0x25570df: jmp    25570e1
    0x25570e1: mov    rbx,rax
    0x25570e4: lea    rdi,[rsp+0x20]
    0x25570e9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25570ee: mov    rdi,rbx
    0x25570f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2556f90";
}
// XP2 pending 0x2557100
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathSpecificUnitType>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2557100: push   rbp
    0x2557101: push   rbx
    0x2557102: push   rax
    0x2557103: mov    rbx,rsi
    0x2557106: cmp    QWORD PTR [rbx],0x0
    0x255710a: je     255712b
    0x255710c: lea    rdi,[rip+0x94654d]        # 2e9d660 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f30>
    0x2557113: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2557118: mov    ebp,eax
    0x255711a: mov    rdi,QWORD PTR [rbx]
    0x255711d: mov    rax,QWORD PTR [rdi]
    0x2557120: call   QWORD PTR [rax+0x18]
    0x2557123: mov    ecx,eax
    0x2557125: xor    eax,eax
    0x2557127: cmp    ecx,ebp
    0x2557129: je     2557130
    0x255712b: mov    eax,0x4
    0x2557130: add    rsp,0x8
    0x2557134: pop    rbx
    0x2557135: pop    rbp
    0x2557136: ret
    */
    throw "TODO: reconstruct 0x2557100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>
// XP2 pending 0x2557590
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::RequirementFactory() {
    /* XP2 assembly
    0x2557590: push   rbx
    0x2557591: mov    rbx,rdi
    0x2557594: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2557599: mov    rax,QWORD PTR [rip+0x15c92c8]        # 3b20868 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>+0x919d0>
    0x25575a0: add    rax,0x10
    0x25575a4: mov    QWORD PTR [rbx],rax
    0x25575a7: pop    rbx
    0x25575a8: ret
    */
    throw "TODO: reconstruct 0x2557590";
}
// XP2 pending 0x2557680
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::~RequirementFactory() {
    /* XP2 assembly
    0x2557680: push   rbx
    0x2557681: mov    rbx,rdi
    0x2557684: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2557689: mov    rdi,rbx
    0x255768c: pop    rbx
    0x255768d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2557680";
}
// XP2 pending 0x25576a0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::GetTypeName() const {
    /* XP2 assembly
    0x25576a0: lea    rax,[rip+0x945fe2]        # 2e9d689 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f59>
    0x25576a7: ret
    */
    throw "TODO: reconstruct 0x25576a0";
}
// XP2 pending 0x25576b0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25576b0: ret
    */
    throw "TODO: reconstruct 0x25576b0";
}
// XP2 pending 0x25576c0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x25576c0: push   r15
    0x25576c2: push   r14
    0x25576c4: push   rbx
    0x25576c5: sub    rsp,0x20
    0x25576c9: mov    r14,rdx
    0x25576cc: mov    r15,rdi
    0x25576cf: lea    rbx,[rsp+0x8]
    0x25576d4: mov    rdi,rbx
    0x25576d7: call   1ec4ae0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>::Allocator()@plt>
    0x25576dc: lea    rdi,[rsp+0x10]
    0x25576e1: mov    rsi,rbx
    0x25576e4: call   1f44630 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathXTurnsAgo> std::__1::shared_ptr<GameEffects::Requirements::UnitDeathXTurnsAgo>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> const&)@plt>
    0x25576e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25576ee: test   rdi,rdi
    0x25576f1: je     255771a
    0x25576f3: mov    rsi,r14
    0x25576f6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x25576fb: test   al,al
    0x25576fd: je     255771a
    0x25576ff: mov    rax,QWORD PTR [rsp+0x10]
    0x2557704: mov    QWORD PTR [r15],rax
    0x2557707: mov    rax,QWORD PTR [rsp+0x18]
    0x255770c: mov    QWORD PTR [r15+0x8],rax
    0x2557710: xorps  xmm0,xmm0
    0x2557713: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2557718: jmp    2557721
    0x255771a: xorps  xmm0,xmm0
    0x255771d: movups XMMWORD PTR [r15],xmm0
    0x2557721: lea    rdi,[rsp+0x10]
    0x2557726: call   1e2cdc0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathXTurnsAgo>::~shared_ptr()@plt>
    0x255772b: lea    rdi,[rsp+0x8]
    0x2557730: call   1f5a100 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>::~Allocator()@plt>
    0x2557735: mov    rax,r15
    0x2557738: add    rsp,0x20
    0x255773c: pop    rbx
    0x255773d: pop    r14
    0x255773f: pop    r15
    0x2557741: ret
    0x2557742: mov    rbx,rax
    0x2557745: lea    rdi,[rsp+0x10]
    0x255774a: call   1e2cdc0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDeathXTurnsAgo>::~shared_ptr()@plt>
    0x255774f: jmp    2557754
    0x2557751: mov    rbx,rax
    0x2557754: lea    rdi,[rsp+0x8]
    0x2557759: call   1f5a100 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>::~Allocator()@plt>
    0x255775e: mov    rdi,rbx
    0x2557761: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25576c0";
}
// XP2 pending 0x2557770
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2557770: push   rbp
    0x2557771: push   r15
    0x2557773: push   r14
    0x2557775: push   r13
    0x2557777: push   r12
    0x2557779: push   rbx
    0x255777a: sub    rsp,0xc8
    0x2557781: mov    rbx,rsi
    0x2557784: lea    rdi,[rsp+0x20]
    0x2557789: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255778e: mov    rdi,QWORD PTR [rbx]
    0x2557791: mov    rax,QWORD PTR [rdi]
    0x2557794: call   QWORD PTR [rax+0x28]
    0x2557797: mov    r13,rax
    0x255779a: lea    rdi,[rsp+0x20]
    0x255779f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x25577a4: mov    rbx,QWORD PTR [rax]
    0x25577a7: mov    r14,QWORD PTR [rax+0x8]
    0x25577ab: cmp    rbx,r14
    0x25577ae: je     2557892
    0x25577b4: mov    rax,r13
    0x25577b7: add    rax,0x10
    0x25577bb: mov    QWORD PTR [rsp+0x18],rax
    0x25577c0: mov    DWORD PTR [rsp+0x4],0x0
    0x25577c8: lea    r12,[rsp+0x10]
    0x25577cd: nop    DWORD PTR [rax]
    0x25577d0: mov    rdi,rbx
    0x25577d3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x25577d8: test   al,al
    0x25577da: je     2557880
    0x25577e0: mov    rax,r13
    0x25577e3: mov    r13,QWORD PTR [rax]
    0x25577e6: mov    r15,rax
    0x25577e9: mov    rbp,QWORD PTR [rax+0x8]
    0x25577ed: mov    QWORD PTR [rsp+0x10],rbx
    0x25577f2: cmp    r13,rbp
    0x25577f5: je     2557818
    0x25577f7: nop    WORD PTR [rax+rax*1+0x0]
    0x2557800: mov    rdi,r12
    0x2557803: mov    rsi,r13
    0x2557806: call   1e82150 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255780b: test   al,al
    0x255780d: jne    2557818
    0x255780f: add    r13,0x78
    0x2557813: cmp    rbp,r13
    0x2557816: jne    2557800
    0x2557818: mov    rax,r15
    0x255781b: mov    r15,QWORD PTR [rax+0x8]
    0x255781f: cmp    r13,r15
    0x2557822: mov    r13,rax
    0x2557825: jne    2557880
    0x2557827: mov    rdi,rbx
    0x255782a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255782f: mov    QWORD PTR [rsp+0x10],rax
    0x2557834: mov    rdi,rbx
    0x2557837: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255783c: mov    QWORD PTR [rsp+0x8],rax
    0x2557841: cmp    r15,QWORD PTR [r13+0x10]
    0x2557845: jae    2557863
    0x2557847: mov    rdi,QWORD PTR [rsp+0x18]
    0x255784c: mov    rsi,r15
    0x255784f: mov    rdx,r12
    0x2557852: lea    rcx,[rsp+0x8]
    0x2557857: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255785c: add    QWORD PTR [r13+0x8],0x78
    0x2557861: jmp    2557873
    0x2557863: mov    rdi,r13
    0x2557866: mov    rsi,r12
    0x2557869: lea    rdx,[rsp+0x8]
    0x255786e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2557873: mov    al,0x1
    0x2557875: mov    DWORD PTR [rsp+0x4],eax
    0x2557879: nop    DWORD PTR [rax+0x0]
    0x2557880: add    rbx,0xd0
    0x2557887: cmp    rbx,r14
    0x255788a: jne    25577d0
    0x2557890: jmp    255789a
    0x2557892: mov    DWORD PTR [rsp+0x4],0x0
    0x255789a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255789e: and    bl,0x1
    0x25578a1: lea    rdi,[rsp+0x20]
    0x25578a6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25578ab: mov    eax,ebx
    0x25578ad: add    rsp,0xc8
    0x25578b4: pop    rbx
    0x25578b5: pop    r12
    0x25578b7: pop    r13
    0x25578b9: pop    r14
    0x25578bb: pop    r15
    0x25578bd: pop    rbp
    0x25578be: ret
    0x25578bf: jmp    25578c1
    0x25578c1: mov    rbx,rax
    0x25578c4: lea    rdi,[rsp+0x20]
    0x25578c9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25578ce: mov    rdi,rbx
    0x25578d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2557770";
}
// XP2 pending 0x25578e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25578e0: push   rbp
    0x25578e1: push   rbx
    0x25578e2: push   rax
    0x25578e3: mov    rbx,rsi
    0x25578e6: cmp    QWORD PTR [rbx],0x0
    0x25578ea: je     255790b
    0x25578ec: lea    rdi,[rip+0x945d96]        # 2e9d689 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f59>
    0x25578f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25578f8: mov    ebp,eax
    0x25578fa: mov    rdi,QWORD PTR [rbx]
    0x25578fd: mov    rax,QWORD PTR [rdi]
    0x2557900: call   QWORD PTR [rax+0x18]
    0x2557903: mov    ecx,eax
    0x2557905: xor    eax,eax
    0x2557907: cmp    ecx,ebp
    0x2557909: je     2557910
    0x255790b: mov    eax,0x4
    0x2557910: add    rsp,0x8
    0x2557914: pop    rbx
    0x2557915: pop    rbp
    0x2557916: ret
    */
    throw "TODO: reconstruct 0x25578e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>
// XP2 pending 0x2557db0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::RequirementFactory() {
    /* XP2 assembly
    0x2557db0: push   rbx
    0x2557db1: mov    rbx,rdi
    0x2557db4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2557db9: mov    rax,QWORD PTR [rip+0x15bcff8]        # 3b14db8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>+0x85e70>
    0x2557dc0: add    rax,0x10
    0x2557dc4: mov    QWORD PTR [rbx],rax
    0x2557dc7: pop    rbx
    0x2557dc8: ret
    */
    throw "TODO: reconstruct 0x2557db0";
}
// XP2 pending 0x2557ea0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::~RequirementFactory() {
    /* XP2 assembly
    0x2557ea0: push   rbx
    0x2557ea1: mov    rbx,rdi
    0x2557ea4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2557ea9: mov    rdi,rbx
    0x2557eac: pop    rbx
    0x2557ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2557ea0";
}
// XP2 pending 0x2557ec0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::GetTypeName() const {
    /* XP2 assembly
    0x2557ec0: lea    rax,[rip+0x9457f0]        # 2e9d6b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f87>
    0x2557ec7: ret
    */
    throw "TODO: reconstruct 0x2557ec0";
}
// XP2 pending 0x2557ed0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2557ed0: ret
    */
    throw "TODO: reconstruct 0x2557ed0";
}
// XP2 pending 0x2557ee0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2557ee0: push   r15
    0x2557ee2: push   r14
    0x2557ee4: push   rbx
    0x2557ee5: sub    rsp,0x20
    0x2557ee9: mov    r14,rdx
    0x2557eec: mov    r15,rdi
    0x2557eef: lea    rbx,[rsp+0x8]
    0x2557ef4: mov    rdi,rbx
    0x2557ef7: call   1edf7d0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>::Allocator()@plt>
    0x2557efc: lea    rdi,[rsp+0x10]
    0x2557f01: mov    rsi,rbx
    0x2557f04: call   1f3f6b0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDomainMatches> std::__1::shared_ptr<GameEffects::Requirements::UnitDomainMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> const&)@plt>
    0x2557f09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2557f0e: test   rdi,rdi
    0x2557f11: je     2557f3a
    0x2557f13: mov    rsi,r14
    0x2557f16: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x2557f1b: test   al,al
    0x2557f1d: je     2557f3a
    0x2557f1f: mov    rax,QWORD PTR [rsp+0x10]
    0x2557f24: mov    QWORD PTR [r15],rax
    0x2557f27: mov    rax,QWORD PTR [rsp+0x18]
    0x2557f2c: mov    QWORD PTR [r15+0x8],rax
    0x2557f30: xorps  xmm0,xmm0
    0x2557f33: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2557f38: jmp    2557f41
    0x2557f3a: xorps  xmm0,xmm0
    0x2557f3d: movups XMMWORD PTR [r15],xmm0
    0x2557f41: lea    rdi,[rsp+0x10]
    0x2557f46: call   1e0a1a0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDomainMatches>::~shared_ptr()@plt>
    0x2557f4b: lea    rdi,[rsp+0x8]
    0x2557f50: call   1e57d40 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>::~Allocator()@plt>
    0x2557f55: mov    rax,r15
    0x2557f58: add    rsp,0x20
    0x2557f5c: pop    rbx
    0x2557f5d: pop    r14
    0x2557f5f: pop    r15
    0x2557f61: ret
    0x2557f62: mov    rbx,rax
    0x2557f65: lea    rdi,[rsp+0x10]
    0x2557f6a: call   1e0a1a0 <std::__1::shared_ptr<GameEffects::Requirements::UnitDomainMatches>::~shared_ptr()@plt>
    0x2557f6f: jmp    2557f74
    0x2557f71: mov    rbx,rax
    0x2557f74: lea    rdi,[rsp+0x8]
    0x2557f79: call   1e57d40 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>::~Allocator()@plt>
    0x2557f7e: mov    rdi,rbx
    0x2557f81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2557ee0";
}
// XP2 pending 0x2557f90
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2557f90: push   rbp
    0x2557f91: push   r15
    0x2557f93: push   r14
    0x2557f95: push   r13
    0x2557f97: push   r12
    0x2557f99: push   rbx
    0x2557f9a: sub    rsp,0xc8
    0x2557fa1: mov    rbx,rsi
    0x2557fa4: lea    rdi,[rsp+0x20]
    0x2557fa9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x2557fae: mov    rdi,QWORD PTR [rbx]
    0x2557fb1: mov    rax,QWORD PTR [rdi]
    0x2557fb4: call   QWORD PTR [rax+0x28]
    0x2557fb7: mov    r13,rax
    0x2557fba: lea    rdi,[rsp+0x20]
    0x2557fbf: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2557fc4: mov    rbx,QWORD PTR [rax]
    0x2557fc7: mov    r14,QWORD PTR [rax+0x8]
    0x2557fcb: cmp    rbx,r14
    0x2557fce: je     25580b2
    0x2557fd4: mov    rax,r13
    0x2557fd7: add    rax,0x10
    0x2557fdb: mov    QWORD PTR [rsp+0x18],rax
    0x2557fe0: mov    DWORD PTR [rsp+0x4],0x0
    0x2557fe8: lea    r12,[rsp+0x10]
    0x2557fed: nop    DWORD PTR [rax]
    0x2557ff0: mov    rdi,rbx
    0x2557ff3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2557ff8: test   al,al
    0x2557ffa: je     25580a0
    0x2558000: mov    rax,r13
    0x2558003: mov    r13,QWORD PTR [rax]
    0x2558006: mov    r15,rax
    0x2558009: mov    rbp,QWORD PTR [rax+0x8]
    0x255800d: mov    QWORD PTR [rsp+0x10],rbx
    0x2558012: cmp    r13,rbp
    0x2558015: je     2558038
    0x2558017: nop    WORD PTR [rax+rax*1+0x0]
    0x2558020: mov    rdi,r12
    0x2558023: mov    rsi,r13
    0x2558026: call   1e54600 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255802b: test   al,al
    0x255802d: jne    2558038
    0x255802f: add    r13,0x78
    0x2558033: cmp    rbp,r13
    0x2558036: jne    2558020
    0x2558038: mov    rax,r15
    0x255803b: mov    r15,QWORD PTR [rax+0x8]
    0x255803f: cmp    r13,r15
    0x2558042: mov    r13,rax
    0x2558045: jne    25580a0
    0x2558047: mov    rdi,rbx
    0x255804a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255804f: mov    QWORD PTR [rsp+0x10],rax
    0x2558054: mov    rdi,rbx
    0x2558057: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255805c: mov    QWORD PTR [rsp+0x8],rax
    0x2558061: cmp    r15,QWORD PTR [r13+0x10]
    0x2558065: jae    2558083
    0x2558067: mov    rdi,QWORD PTR [rsp+0x18]
    0x255806c: mov    rsi,r15
    0x255806f: mov    rdx,r12
    0x2558072: lea    rcx,[rsp+0x8]
    0x2558077: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255807c: add    QWORD PTR [r13+0x8],0x78
    0x2558081: jmp    2558093
    0x2558083: mov    rdi,r13
    0x2558086: mov    rsi,r12
    0x2558089: lea    rdx,[rsp+0x8]
    0x255808e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2558093: mov    al,0x1
    0x2558095: mov    DWORD PTR [rsp+0x4],eax
    0x2558099: nop    DWORD PTR [rax+0x0]
    0x25580a0: add    rbx,0xd0
    0x25580a7: cmp    rbx,r14
    0x25580aa: jne    2557ff0
    0x25580b0: jmp    25580ba
    0x25580b2: mov    DWORD PTR [rsp+0x4],0x0
    0x25580ba: mov    ebx,DWORD PTR [rsp+0x4]
    0x25580be: and    bl,0x1
    0x25580c1: lea    rdi,[rsp+0x20]
    0x25580c6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25580cb: mov    eax,ebx
    0x25580cd: add    rsp,0xc8
    0x25580d4: pop    rbx
    0x25580d5: pop    r12
    0x25580d7: pop    r13
    0x25580d9: pop    r14
    0x25580db: pop    r15
    0x25580dd: pop    rbp
    0x25580de: ret
    0x25580df: jmp    25580e1
    0x25580e1: mov    rbx,rax
    0x25580e4: lea    rdi,[rsp+0x20]
    0x25580e9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25580ee: mov    rdi,rbx
    0x25580f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2557f90";
}
// XP2 pending 0x2558100
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2558100: push   rbp
    0x2558101: push   rbx
    0x2558102: push   rax
    0x2558103: mov    rbx,rsi
    0x2558106: cmp    QWORD PTR [rbx],0x0
    0x255810a: je     255812b
    0x255810c: lea    rdi,[rip+0x9455a4]        # 2e9d6b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f87>
    0x2558113: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2558118: mov    ebp,eax
    0x255811a: mov    rdi,QWORD PTR [rbx]
    0x255811d: mov    rax,QWORD PTR [rdi]
    0x2558120: call   QWORD PTR [rax+0x18]
    0x2558123: mov    ecx,eax
    0x2558125: xor    eax,eax
    0x2558127: cmp    ecx,ebp
    0x2558129: je     2558130
    0x255812b: mov    eax,0x4
    0x2558130: add    rsp,0x8
    0x2558134: pop    rbx
    0x2558135: pop    rbp
    0x2558136: ret
    */
    throw "TODO: reconstruct 0x2558100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>
// XP2 pending 0x25ddb80
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::RequirementFactory() {
    /* XP2 assembly
    0x25ddb80: push   rbx
    0x25ddb81: mov    rbx,rdi
    0x25ddb84: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x25ddb89: mov    rax,QWORD PTR [rip+0x1535170]        # 3b12d00 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>+0x75f08>
    0x25ddb90: add    rax,0x10
    0x25ddb94: mov    QWORD PTR [rbx],rax
    0x25ddb97: pop    rbx
    0x25ddb98: ret
    */
    throw "TODO: reconstruct 0x25ddb80";
}
// XP2 pending 0x25ddc70
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::~RequirementFactory() {
    /* XP2 assembly
    0x25ddc70: push   rbx
    0x25ddc71: mov    rbx,rdi
    0x25ddc74: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x25ddc79: mov    rdi,rbx
    0x25ddc7c: pop    rbx
    0x25ddc7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ddc70";
}
// XP2 pending 0x25ddc90
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::GetTypeName() const {
    /* XP2 assembly
    0x25ddc90: lea    rax,[rip+0x8c2f6f]        # 2ea0c06 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb4d6>
    0x25ddc97: ret
    */
    throw "TODO: reconstruct 0x25ddc90";
}
// XP2 pending 0x25ddca0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ddca0: ret
    */
    throw "TODO: reconstruct 0x25ddca0";
}
// XP2 pending 0x25ddcb0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x25ddcb0: push   r15
    0x25ddcb2: push   r14
    0x25ddcb4: push   rbx
    0x25ddcb5: sub    rsp,0x20
    0x25ddcb9: mov    r14,rdx
    0x25ddcbc: mov    r15,rdi
    0x25ddcbf: lea    rbx,[rsp+0x8]
    0x25ddcc4: mov    rdi,rbx
    0x25ddcc7: call   1fb3210 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>::Allocator()@plt>
    0x25ddccc: lea    rdi,[rsp+0x10]
    0x25ddcd1: mov    rsi,rbx
    0x25ddcd4: call   1e34e00 <std::__1::shared_ptr<GameEffects::Requirements::UnitEmbarked> std::__1::shared_ptr<GameEffects::Requirements::UnitEmbarked>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> const&)@plt>
    0x25ddcd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ddcde: test   rdi,rdi
    0x25ddce1: je     25ddd0a
    0x25ddce3: mov    rsi,r14
    0x25ddce6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x25ddceb: test   al,al
    0x25ddced: je     25ddd0a
    0x25ddcef: mov    rax,QWORD PTR [rsp+0x10]
    0x25ddcf4: mov    QWORD PTR [r15],rax
    0x25ddcf7: mov    rax,QWORD PTR [rsp+0x18]
    0x25ddcfc: mov    QWORD PTR [r15+0x8],rax
    0x25ddd00: xorps  xmm0,xmm0
    0x25ddd03: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ddd08: jmp    25ddd11
    0x25ddd0a: xorps  xmm0,xmm0
    0x25ddd0d: movups XMMWORD PTR [r15],xmm0
    0x25ddd11: lea    rdi,[rsp+0x10]
    0x25ddd16: call   1ec1a50 <std::__1::shared_ptr<GameEffects::Requirements::UnitEmbarked>::~shared_ptr()@plt>
    0x25ddd1b: lea    rdi,[rsp+0x8]
    0x25ddd20: call   1e7c440 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>::~Allocator()@plt>
    0x25ddd25: mov    rax,r15
    0x25ddd28: add    rsp,0x20
    0x25ddd2c: pop    rbx
    0x25ddd2d: pop    r14
    0x25ddd2f: pop    r15
    0x25ddd31: ret
    0x25ddd32: mov    rbx,rax
    0x25ddd35: lea    rdi,[rsp+0x10]
    0x25ddd3a: call   1ec1a50 <std::__1::shared_ptr<GameEffects::Requirements::UnitEmbarked>::~shared_ptr()@plt>
    0x25ddd3f: jmp    25ddd44
    0x25ddd41: mov    rbx,rax
    0x25ddd44: lea    rdi,[rsp+0x8]
    0x25ddd49: call   1e7c440 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>::~Allocator()@plt>
    0x25ddd4e: mov    rdi,rbx
    0x25ddd51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ddcb0";
}
// XP2 pending 0x25ddd60
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25ddd60: push   rbp
    0x25ddd61: push   r15
    0x25ddd63: push   r14
    0x25ddd65: push   r13
    0x25ddd67: push   r12
    0x25ddd69: push   rbx
    0x25ddd6a: sub    rsp,0xc8
    0x25ddd71: mov    rbx,rsi
    0x25ddd74: lea    rdi,[rsp+0x20]
    0x25ddd79: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x25ddd7e: mov    rdi,QWORD PTR [rbx]
    0x25ddd81: mov    rax,QWORD PTR [rdi]
    0x25ddd84: call   QWORD PTR [rax+0x28]
    0x25ddd87: mov    r13,rax
    0x25ddd8a: lea    rdi,[rsp+0x20]
    0x25ddd8f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x25ddd94: mov    rbx,QWORD PTR [rax]
    0x25ddd97: mov    r14,QWORD PTR [rax+0x8]
    0x25ddd9b: cmp    rbx,r14
    0x25ddd9e: je     25dde82
    0x25ddda4: mov    rax,r13
    0x25ddda7: add    rax,0x10
    0x25dddab: mov    QWORD PTR [rsp+0x18],rax
    0x25dddb0: mov    DWORD PTR [rsp+0x4],0x0
    0x25dddb8: lea    r12,[rsp+0x10]
    0x25dddbd: nop    DWORD PTR [rax]
    0x25dddc0: mov    rdi,rbx
    0x25dddc3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x25dddc8: test   al,al
    0x25dddca: je     25dde70
    0x25dddd0: mov    rax,r13
    0x25dddd3: mov    r13,QWORD PTR [rax]
    0x25dddd6: mov    r15,rax
    0x25dddd9: mov    rbp,QWORD PTR [rax+0x8]
    0x25ddddd: mov    QWORD PTR [rsp+0x10],rbx
    0x25ddde2: cmp    r13,rbp
    0x25ddde5: je     25dde08
    0x25ddde7: nop    WORD PTR [rax+rax*1+0x0]
    0x25dddf0: mov    rdi,r12
    0x25dddf3: mov    rsi,r13
    0x25dddf6: call   1ee06f0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x25dddfb: test   al,al
    0x25dddfd: jne    25dde08
    0x25dddff: add    r13,0x78
    0x25dde03: cmp    rbp,r13
    0x25dde06: jne    25dddf0
    0x25dde08: mov    rax,r15
    0x25dde0b: mov    r15,QWORD PTR [rax+0x8]
    0x25dde0f: cmp    r13,r15
    0x25dde12: mov    r13,rax
    0x25dde15: jne    25dde70
    0x25dde17: mov    rdi,rbx
    0x25dde1a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x25dde1f: mov    QWORD PTR [rsp+0x10],rax
    0x25dde24: mov    rdi,rbx
    0x25dde27: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x25dde2c: mov    QWORD PTR [rsp+0x8],rax
    0x25dde31: cmp    r15,QWORD PTR [r13+0x10]
    0x25dde35: jae    25dde53
    0x25dde37: mov    rdi,QWORD PTR [rsp+0x18]
    0x25dde3c: mov    rsi,r15
    0x25dde3f: mov    rdx,r12
    0x25dde42: lea    rcx,[rsp+0x8]
    0x25dde47: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x25dde4c: add    QWORD PTR [r13+0x8],0x78
    0x25dde51: jmp    25dde63
    0x25dde53: mov    rdi,r13
    0x25dde56: mov    rsi,r12
    0x25dde59: lea    rdx,[rsp+0x8]
    0x25dde5e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x25dde63: mov    al,0x1
    0x25dde65: mov    DWORD PTR [rsp+0x4],eax
    0x25dde69: nop    DWORD PTR [rax+0x0]
    0x25dde70: add    rbx,0xd0
    0x25dde77: cmp    rbx,r14
    0x25dde7a: jne    25dddc0
    0x25dde80: jmp    25dde8a
    0x25dde82: mov    DWORD PTR [rsp+0x4],0x0
    0x25dde8a: mov    ebx,DWORD PTR [rsp+0x4]
    0x25dde8e: and    bl,0x1
    0x25dde91: lea    rdi,[rsp+0x20]
    0x25dde96: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25dde9b: mov    eax,ebx
    0x25dde9d: add    rsp,0xc8
    0x25ddea4: pop    rbx
    0x25ddea5: pop    r12
    0x25ddea7: pop    r13
    0x25ddea9: pop    r14
    0x25ddeab: pop    r15
    0x25ddead: pop    rbp
    0x25ddeae: ret
    0x25ddeaf: jmp    25ddeb1
    0x25ddeb1: mov    rbx,rax
    0x25ddeb4: lea    rdi,[rsp+0x20]
    0x25ddeb9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25ddebe: mov    rdi,rbx
    0x25ddec1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ddd60";
}
// XP2 pending 0x25dded0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25dded0: push   rbp
    0x25dded1: push   rbx
    0x25dded2: push   rax
    0x25dded3: mov    rbx,rsi
    0x25dded6: cmp    QWORD PTR [rbx],0x0
    0x25ddeda: je     25ddefb
    0x25ddedc: lea    rdi,[rip+0x8c2d23]        # 2ea0c06 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb4d6>
    0x25ddee3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ddee8: mov    ebp,eax
    0x25ddeea: mov    rdi,QWORD PTR [rbx]
    0x25ddeed: mov    rax,QWORD PTR [rdi]
    0x25ddef0: call   QWORD PTR [rax+0x18]
    0x25ddef3: mov    ecx,eax
    0x25ddef5: xor    eax,eax
    0x25ddef7: cmp    ecx,ebp
    0x25ddef9: je     25ddf00
    0x25ddefb: mov    eax,0x4
    0x25ddf00: add    rsp,0x8
    0x25ddf04: pop    rbx
    0x25ddf05: pop    rbp
    0x25ddf06: ret
    */
    throw "TODO: reconstruct 0x25dded0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>
// XP2 pending 0x2558590
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::RequirementFactory() {
    /* XP2 assembly
    0x2558590: push   rbx
    0x2558591: mov    rbx,rdi
    0x2558594: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2558599: mov    rax,QWORD PTR [rip+0x15bf5f0]        # 3b17b90 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>+0x88b98>
    0x25585a0: add    rax,0x10
    0x25585a4: mov    QWORD PTR [rbx],rax
    0x25585a7: pop    rbx
    0x25585a8: ret
    */
    throw "TODO: reconstruct 0x2558590";
}
// XP2 pending 0x2558680
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::~RequirementFactory() {
    /* XP2 assembly
    0x2558680: push   rbx
    0x2558681: mov    rbx,rdi
    0x2558684: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2558689: mov    rdi,rbx
    0x255868c: pop    rbx
    0x255868d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2558680";
}
// XP2 pending 0x25586a0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::GetTypeName() const {
    /* XP2 assembly
    0x25586a0: lea    rax,[rip+0x945030]        # 2e9d6d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7fa7>
    0x25586a7: ret
    */
    throw "TODO: reconstruct 0x25586a0";
}
// XP2 pending 0x25586b0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25586b0: ret
    */
    throw "TODO: reconstruct 0x25586b0";
}
// XP2 pending 0x25586c0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x25586c0: push   r15
    0x25586c2: push   r14
    0x25586c4: push   rbx
    0x25586c5: sub    rsp,0x20
    0x25586c9: mov    r14,rdx
    0x25586cc: mov    r15,rdi
    0x25586cf: lea    rbx,[rsp+0x8]
    0x25586d4: mov    rdi,rbx
    0x25586d7: call   1f1e5e0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>::Allocator()@plt>
    0x25586dc: lea    rdi,[rsp+0x10]
    0x25586e1: mov    rsi,rbx
    0x25586e4: call   1f1a7a0 <std::__1::shared_ptr<GameEffects::Requirements::UnitEraTypeMatches> std::__1::shared_ptr<GameEffects::Requirements::UnitEraTypeMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> const&)@plt>
    0x25586e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25586ee: test   rdi,rdi
    0x25586f1: je     255871a
    0x25586f3: mov    rsi,r14
    0x25586f6: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x25586fb: test   al,al
    0x25586fd: je     255871a
    0x25586ff: mov    rax,QWORD PTR [rsp+0x10]
    0x2558704: mov    QWORD PTR [r15],rax
    0x2558707: mov    rax,QWORD PTR [rsp+0x18]
    0x255870c: mov    QWORD PTR [r15+0x8],rax
    0x2558710: xorps  xmm0,xmm0
    0x2558713: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2558718: jmp    2558721
    0x255871a: xorps  xmm0,xmm0
    0x255871d: movups XMMWORD PTR [r15],xmm0
    0x2558721: lea    rdi,[rsp+0x10]
    0x2558726: call   1fa7eb0 <std::__1::shared_ptr<GameEffects::Requirements::UnitEraTypeMatches>::~shared_ptr()@plt>
    0x255872b: lea    rdi,[rsp+0x8]
    0x2558730: call   1fa2760 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>::~Allocator()@plt>
    0x2558735: mov    rax,r15
    0x2558738: add    rsp,0x20
    0x255873c: pop    rbx
    0x255873d: pop    r14
    0x255873f: pop    r15
    0x2558741: ret
    0x2558742: mov    rbx,rax
    0x2558745: lea    rdi,[rsp+0x10]
    0x255874a: call   1fa7eb0 <std::__1::shared_ptr<GameEffects::Requirements::UnitEraTypeMatches>::~shared_ptr()@plt>
    0x255874f: jmp    2558754
    0x2558751: mov    rbx,rax
    0x2558754: lea    rdi,[rsp+0x8]
    0x2558759: call   1fa2760 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>::~Allocator()@plt>
    0x255875e: mov    rdi,rbx
    0x2558761: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25586c0";
}
// XP2 pending 0x2558770
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2558770: push   rbp
    0x2558771: push   r15
    0x2558773: push   r14
    0x2558775: push   r13
    0x2558777: push   r12
    0x2558779: push   rbx
    0x255877a: sub    rsp,0xc8
    0x2558781: mov    rbx,rsi
    0x2558784: lea    rdi,[rsp+0x20]
    0x2558789: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255878e: mov    rdi,QWORD PTR [rbx]
    0x2558791: mov    rax,QWORD PTR [rdi]
    0x2558794: call   QWORD PTR [rax+0x28]
    0x2558797: mov    r13,rax
    0x255879a: lea    rdi,[rsp+0x20]
    0x255879f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x25587a4: mov    rbx,QWORD PTR [rax]
    0x25587a7: mov    r14,QWORD PTR [rax+0x8]
    0x25587ab: cmp    rbx,r14
    0x25587ae: je     2558892
    0x25587b4: mov    rax,r13
    0x25587b7: add    rax,0x10
    0x25587bb: mov    QWORD PTR [rsp+0x18],rax
    0x25587c0: mov    DWORD PTR [rsp+0x4],0x0
    0x25587c8: lea    r12,[rsp+0x10]
    0x25587cd: nop    DWORD PTR [rax]
    0x25587d0: mov    rdi,rbx
    0x25587d3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x25587d8: test   al,al
    0x25587da: je     2558880
    0x25587e0: mov    rax,r13
    0x25587e3: mov    r13,QWORD PTR [rax]
    0x25587e6: mov    r15,rax
    0x25587e9: mov    rbp,QWORD PTR [rax+0x8]
    0x25587ed: mov    QWORD PTR [rsp+0x10],rbx
    0x25587f2: cmp    r13,rbp
    0x25587f5: je     2558818
    0x25587f7: nop    WORD PTR [rax+rax*1+0x0]
    0x2558800: mov    rdi,r12
    0x2558803: mov    rsi,r13
    0x2558806: call   1e15670 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255880b: test   al,al
    0x255880d: jne    2558818
    0x255880f: add    r13,0x78
    0x2558813: cmp    rbp,r13
    0x2558816: jne    2558800
    0x2558818: mov    rax,r15
    0x255881b: mov    r15,QWORD PTR [rax+0x8]
    0x255881f: cmp    r13,r15
    0x2558822: mov    r13,rax
    0x2558825: jne    2558880
    0x2558827: mov    rdi,rbx
    0x255882a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255882f: mov    QWORD PTR [rsp+0x10],rax
    0x2558834: mov    rdi,rbx
    0x2558837: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255883c: mov    QWORD PTR [rsp+0x8],rax
    0x2558841: cmp    r15,QWORD PTR [r13+0x10]
    0x2558845: jae    2558863
    0x2558847: mov    rdi,QWORD PTR [rsp+0x18]
    0x255884c: mov    rsi,r15
    0x255884f: mov    rdx,r12
    0x2558852: lea    rcx,[rsp+0x8]
    0x2558857: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255885c: add    QWORD PTR [r13+0x8],0x78
    0x2558861: jmp    2558873
    0x2558863: mov    rdi,r13
    0x2558866: mov    rsi,r12
    0x2558869: lea    rdx,[rsp+0x8]
    0x255886e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2558873: mov    al,0x1
    0x2558875: mov    DWORD PTR [rsp+0x4],eax
    0x2558879: nop    DWORD PTR [rax+0x0]
    0x2558880: add    rbx,0xd0
    0x2558887: cmp    rbx,r14
    0x255888a: jne    25587d0
    0x2558890: jmp    255889a
    0x2558892: mov    DWORD PTR [rsp+0x4],0x0
    0x255889a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255889e: and    bl,0x1
    0x25588a1: lea    rdi,[rsp+0x20]
    0x25588a6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25588ab: mov    eax,ebx
    0x25588ad: add    rsp,0xc8
    0x25588b4: pop    rbx
    0x25588b5: pop    r12
    0x25588b7: pop    r13
    0x25588b9: pop    r14
    0x25588bb: pop    r15
    0x25588bd: pop    rbp
    0x25588be: ret
    0x25588bf: jmp    25588c1
    0x25588c1: mov    rbx,rax
    0x25588c4: lea    rdi,[rsp+0x20]
    0x25588c9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25588ce: mov    rdi,rbx
    0x25588d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2558770";
}
// XP2 pending 0x25588e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEraTypeMatches>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25588e0: push   rbp
    0x25588e1: push   rbx
    0x25588e2: push   rax
    0x25588e3: mov    rbx,rsi
    0x25588e6: cmp    QWORD PTR [rbx],0x0
    0x25588ea: je     255890b
    0x25588ec: lea    rdi,[rip+0x944de4]        # 2e9d6d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7fa7>
    0x25588f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25588f8: mov    ebp,eax
    0x25588fa: mov    rdi,QWORD PTR [rbx]
    0x25588fd: mov    rax,QWORD PTR [rdi]
    0x2558900: call   QWORD PTR [rax+0x18]
    0x2558903: mov    ecx,eax
    0x2558905: xor    eax,eax
    0x2558907: cmp    ecx,ebp
    0x2558909: je     2558910
    0x255890b: mov    eax,0x4
    0x2558910: add    rsp,0x8
    0x2558914: pop    rbx
    0x2558915: pop    rbp
    0x2558916: ret
    */
    throw "TODO: reconstruct 0x25588e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>
// XP2 pending 0x2558d70
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::RequirementFactory() {
    /* XP2 assembly
    0x2558d70: push   rbx
    0x2558d71: mov    rbx,rdi
    0x2558d74: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2558d79: mov    rax,QWORD PTR [rip+0x15ad860]        # 3b065e0 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>+0x77538>
    0x2558d80: add    rax,0x10
    0x2558d84: mov    QWORD PTR [rbx],rax
    0x2558d87: pop    rbx
    0x2558d88: ret
    */
    throw "TODO: reconstruct 0x2558d70";
}
// XP2 pending 0x2558e60
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::~RequirementFactory() {
    /* XP2 assembly
    0x2558e60: push   rbx
    0x2558e61: mov    rbx,rdi
    0x2558e64: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2558e69: mov    rdi,rbx
    0x2558e6c: pop    rbx
    0x2558e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2558e60";
}
// XP2 pending 0x2558e80
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::GetTypeName() const {
    /* XP2 assembly
    0x2558e80: lea    rax,[rip+0x944872]        # 2e9d6f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7fc9>
    0x2558e87: ret
    */
    throw "TODO: reconstruct 0x2558e80";
}
// XP2 pending 0x2558e90
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2558e90: ret
    */
    throw "TODO: reconstruct 0x2558e90";
}
// XP2 pending 0x2558ea0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2558ea0: push   r15
    0x2558ea2: push   r14
    0x2558ea4: push   rbx
    0x2558ea5: sub    rsp,0x20
    0x2558ea9: mov    r14,rdx
    0x2558eac: mov    r15,rdi
    0x2558eaf: lea    rbx,[rsp+0x8]
    0x2558eb4: mov    rdi,rbx
    0x2558eb7: call   1eabdd0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>::Allocator()@plt>
    0x2558ebc: lea    rdi,[rsp+0x10]
    0x2558ec1: mov    rsi,rbx
    0x2558ec4: call   1ecfe30 <std::__1::shared_ptr<GameEffects::Requirements::UnitFormationClassMatches> std::__1::shared_ptr<GameEffects::Requirements::UnitFormationClassMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> const&)@plt>
    0x2558ec9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2558ece: test   rdi,rdi
    0x2558ed1: je     2558efa
    0x2558ed3: mov    rsi,r14
    0x2558ed6: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x2558edb: test   al,al
    0x2558edd: je     2558efa
    0x2558edf: mov    rax,QWORD PTR [rsp+0x10]
    0x2558ee4: mov    QWORD PTR [r15],rax
    0x2558ee7: mov    rax,QWORD PTR [rsp+0x18]
    0x2558eec: mov    QWORD PTR [r15+0x8],rax
    0x2558ef0: xorps  xmm0,xmm0
    0x2558ef3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2558ef8: jmp    2558f01
    0x2558efa: xorps  xmm0,xmm0
    0x2558efd: movups XMMWORD PTR [r15],xmm0
    0x2558f01: lea    rdi,[rsp+0x10]
    0x2558f06: call   1f5edf0 <std::__1::shared_ptr<GameEffects::Requirements::UnitFormationClassMatches>::~shared_ptr()@plt>
    0x2558f0b: lea    rdi,[rsp+0x8]
    0x2558f10: call   1ea0530 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>::~Allocator()@plt>
    0x2558f15: mov    rax,r15
    0x2558f18: add    rsp,0x20
    0x2558f1c: pop    rbx
    0x2558f1d: pop    r14
    0x2558f1f: pop    r15
    0x2558f21: ret
    0x2558f22: mov    rbx,rax
    0x2558f25: lea    rdi,[rsp+0x10]
    0x2558f2a: call   1f5edf0 <std::__1::shared_ptr<GameEffects::Requirements::UnitFormationClassMatches>::~shared_ptr()@plt>
    0x2558f2f: jmp    2558f34
    0x2558f31: mov    rbx,rax
    0x2558f34: lea    rdi,[rsp+0x8]
    0x2558f39: call   1ea0530 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>::~Allocator()@plt>
    0x2558f3e: mov    rdi,rbx
    0x2558f41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2558ea0";
}
// XP2 pending 0x2558f50
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2558f50: push   rbp
    0x2558f51: push   r15
    0x2558f53: push   r14
    0x2558f55: push   r13
    0x2558f57: push   r12
    0x2558f59: push   rbx
    0x2558f5a: sub    rsp,0xc8
    0x2558f61: mov    rbx,rsi
    0x2558f64: lea    rdi,[rsp+0x20]
    0x2558f69: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x2558f6e: mov    rdi,QWORD PTR [rbx]
    0x2558f71: mov    rax,QWORD PTR [rdi]
    0x2558f74: call   QWORD PTR [rax+0x28]
    0x2558f77: mov    r13,rax
    0x2558f7a: lea    rdi,[rsp+0x20]
    0x2558f7f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2558f84: mov    rbx,QWORD PTR [rax]
    0x2558f87: mov    r14,QWORD PTR [rax+0x8]
    0x2558f8b: cmp    rbx,r14
    0x2558f8e: je     2559072
    0x2558f94: mov    rax,r13
    0x2558f97: add    rax,0x10
    0x2558f9b: mov    QWORD PTR [rsp+0x18],rax
    0x2558fa0: mov    DWORD PTR [rsp+0x4],0x0
    0x2558fa8: lea    r12,[rsp+0x10]
    0x2558fad: nop    DWORD PTR [rax]
    0x2558fb0: mov    rdi,rbx
    0x2558fb3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2558fb8: test   al,al
    0x2558fba: je     2559060
    0x2558fc0: mov    rax,r13
    0x2558fc3: mov    r13,QWORD PTR [rax]
    0x2558fc6: mov    r15,rax
    0x2558fc9: mov    rbp,QWORD PTR [rax+0x8]
    0x2558fcd: mov    QWORD PTR [rsp+0x10],rbx
    0x2558fd2: cmp    r13,rbp
    0x2558fd5: je     2558ff8
    0x2558fd7: nop    WORD PTR [rax+rax*1+0x0]
    0x2558fe0: mov    rdi,r12
    0x2558fe3: mov    rsi,r13
    0x2558fe6: call   1e2e3f0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x2558feb: test   al,al
    0x2558fed: jne    2558ff8
    0x2558fef: add    r13,0x78
    0x2558ff3: cmp    rbp,r13
    0x2558ff6: jne    2558fe0
    0x2558ff8: mov    rax,r15
    0x2558ffb: mov    r15,QWORD PTR [rax+0x8]
    0x2558fff: cmp    r13,r15
    0x2559002: mov    r13,rax
    0x2559005: jne    2559060
    0x2559007: mov    rdi,rbx
    0x255900a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255900f: mov    QWORD PTR [rsp+0x10],rax
    0x2559014: mov    rdi,rbx
    0x2559017: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255901c: mov    QWORD PTR [rsp+0x8],rax
    0x2559021: cmp    r15,QWORD PTR [r13+0x10]
    0x2559025: jae    2559043
    0x2559027: mov    rdi,QWORD PTR [rsp+0x18]
    0x255902c: mov    rsi,r15
    0x255902f: mov    rdx,r12
    0x2559032: lea    rcx,[rsp+0x8]
    0x2559037: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255903c: add    QWORD PTR [r13+0x8],0x78
    0x2559041: jmp    2559053
    0x2559043: mov    rdi,r13
    0x2559046: mov    rsi,r12
    0x2559049: lea    rdx,[rsp+0x8]
    0x255904e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2559053: mov    al,0x1
    0x2559055: mov    DWORD PTR [rsp+0x4],eax
    0x2559059: nop    DWORD PTR [rax+0x0]
    0x2559060: add    rbx,0xd0
    0x2559067: cmp    rbx,r14
    0x255906a: jne    2558fb0
    0x2559070: jmp    255907a
    0x2559072: mov    DWORD PTR [rsp+0x4],0x0
    0x255907a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255907e: and    bl,0x1
    0x2559081: lea    rdi,[rsp+0x20]
    0x2559086: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255908b: mov    eax,ebx
    0x255908d: add    rsp,0xc8
    0x2559094: pop    rbx
    0x2559095: pop    r12
    0x2559097: pop    r13
    0x2559099: pop    r14
    0x255909b: pop    r15
    0x255909d: pop    rbp
    0x255909e: ret
    0x255909f: jmp    25590a1
    0x25590a1: mov    rbx,rax
    0x25590a4: lea    rdi,[rsp+0x20]
    0x25590a9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25590ae: mov    rdi,rbx
    0x25590b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2558f50";
}
// XP2 pending 0x25590c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitFormationClassMatches>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25590c0: push   rbp
    0x25590c1: push   rbx
    0x25590c2: push   rax
    0x25590c3: mov    rbx,rsi
    0x25590c6: cmp    QWORD PTR [rbx],0x0
    0x25590ca: je     25590eb
    0x25590cc: lea    rdi,[rip+0x944626]        # 2e9d6f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7fc9>
    0x25590d3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25590d8: mov    ebp,eax
    0x25590da: mov    rdi,QWORD PTR [rbx]
    0x25590dd: mov    rax,QWORD PTR [rdi]
    0x25590e0: call   QWORD PTR [rax+0x18]
    0x25590e3: mov    ecx,eax
    0x25590e5: xor    eax,eax
    0x25590e7: cmp    ecx,ebp
    0x25590e9: je     25590f0
    0x25590eb: mov    eax,0x4
    0x25590f0: add    rsp,0x8
    0x25590f4: pop    rbx
    0x25590f5: pop    rbp
    0x25590f6: ret
    */
    throw "TODO: reconstruct 0x25590c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>
// XP2 pending 0x2559550
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::RequirementFactory() {
    /* XP2 assembly
    0x2559550: push   rbx
    0x2559551: mov    rbx,rdi
    0x2559554: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2559559: mov    rax,QWORD PTR [rip+0x15c89e8]        # 3b21f48 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>+0x92df0>
    0x2559560: add    rax,0x10
    0x2559564: mov    QWORD PTR [rbx],rax
    0x2559567: pop    rbx
    0x2559568: ret
    */
    throw "TODO: reconstruct 0x2559550";
}
// XP2 pending 0x2559640
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::~RequirementFactory() {
    /* XP2 assembly
    0x2559640: push   rbx
    0x2559641: mov    rbx,rdi
    0x2559644: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2559649: mov    rdi,rbx
    0x255964c: pop    rbx
    0x255964d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2559640";
}
// XP2 pending 0x2559660
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::GetTypeName() const {
    /* XP2 assembly
    0x2559660: lea    rax,[rip+0x9440ce]        # 2e9d735 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8005>
    0x2559667: ret
    */
    throw "TODO: reconstruct 0x2559660";
}
// XP2 pending 0x2559670
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2559670: ret
    */
    throw "TODO: reconstruct 0x2559670";
}
// XP2 pending 0x2559680
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2559680: push   r15
    0x2559682: push   r14
    0x2559684: push   rbx
    0x2559685: sub    rsp,0x20
    0x2559689: mov    r14,rdx
    0x255968c: mov    r15,rdi
    0x255968f: lea    rbx,[rsp+0x8]
    0x2559694: mov    rdi,rbx
    0x2559697: call   1f5c6d0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>::Allocator()@plt>
    0x255969c: lea    rdi,[rsp+0x10]
    0x25596a1: mov    rsi,rbx
    0x25596a4: call   1eaa1a0 <std::__1::shared_ptr<GameEffects::Requirements::UnitHasAbility> std::__1::shared_ptr<GameEffects::Requirements::UnitHasAbility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> const&)@plt>
    0x25596a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25596ae: test   rdi,rdi
    0x25596b1: je     25596da
    0x25596b3: mov    rsi,r14
    0x25596b6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x25596bb: test   al,al
    0x25596bd: je     25596da
    0x25596bf: mov    rax,QWORD PTR [rsp+0x10]
    0x25596c4: mov    QWORD PTR [r15],rax
    0x25596c7: mov    rax,QWORD PTR [rsp+0x18]
    0x25596cc: mov    QWORD PTR [r15+0x8],rax
    0x25596d0: xorps  xmm0,xmm0
    0x25596d3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25596d8: jmp    25596e1
    0x25596da: xorps  xmm0,xmm0
    0x25596dd: movups XMMWORD PTR [r15],xmm0
    0x25596e1: lea    rdi,[rsp+0x10]
    0x25596e6: call   1ef26d0 <std::__1::shared_ptr<GameEffects::Requirements::UnitHasAbility>::~shared_ptr()@plt>
    0x25596eb: lea    rdi,[rsp+0x8]
    0x25596f0: call   1e23a50 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>::~Allocator()@plt>
    0x25596f5: mov    rax,r15
    0x25596f8: add    rsp,0x20
    0x25596fc: pop    rbx
    0x25596fd: pop    r14
    0x25596ff: pop    r15
    0x2559701: ret
    0x2559702: mov    rbx,rax
    0x2559705: lea    rdi,[rsp+0x10]
    0x255970a: call   1ef26d0 <std::__1::shared_ptr<GameEffects::Requirements::UnitHasAbility>::~shared_ptr()@plt>
    0x255970f: jmp    2559714
    0x2559711: mov    rbx,rax
    0x2559714: lea    rdi,[rsp+0x8]
    0x2559719: call   1e23a50 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>::~Allocator()@plt>
    0x255971e: mov    rdi,rbx
    0x2559721: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2559680";
}
// XP2 pending 0x2559730
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2559730: push   rbp
    0x2559731: push   r15
    0x2559733: push   r14
    0x2559735: push   r13
    0x2559737: push   r12
    0x2559739: push   rbx
    0x255973a: sub    rsp,0xc8
    0x2559741: mov    rbx,rsi
    0x2559744: lea    rdi,[rsp+0x20]
    0x2559749: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255974e: mov    rdi,QWORD PTR [rbx]
    0x2559751: mov    rax,QWORD PTR [rdi]
    0x2559754: call   QWORD PTR [rax+0x28]
    0x2559757: mov    r13,rax
    0x255975a: lea    rdi,[rsp+0x20]
    0x255975f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2559764: mov    rbx,QWORD PTR [rax]
    0x2559767: mov    r14,QWORD PTR [rax+0x8]
    0x255976b: cmp    rbx,r14
    0x255976e: je     2559852
    0x2559774: mov    rax,r13
    0x2559777: add    rax,0x10
    0x255977b: mov    QWORD PTR [rsp+0x18],rax
    0x2559780: mov    DWORD PTR [rsp+0x4],0x0
    0x2559788: lea    r12,[rsp+0x10]
    0x255978d: nop    DWORD PTR [rax]
    0x2559790: mov    rdi,rbx
    0x2559793: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2559798: test   al,al
    0x255979a: je     2559840
    0x25597a0: mov    rax,r13
    0x25597a3: mov    r13,QWORD PTR [rax]
    0x25597a6: mov    r15,rax
    0x25597a9: mov    rbp,QWORD PTR [rax+0x8]
    0x25597ad: mov    QWORD PTR [rsp+0x10],rbx
    0x25597b2: cmp    r13,rbp
    0x25597b5: je     25597d8
    0x25597b7: nop    WORD PTR [rax+rax*1+0x0]
    0x25597c0: mov    rdi,r12
    0x25597c3: mov    rsi,r13
    0x25597c6: call   1f3aae0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x25597cb: test   al,al
    0x25597cd: jne    25597d8
    0x25597cf: add    r13,0x78
    0x25597d3: cmp    rbp,r13
    0x25597d6: jne    25597c0
    0x25597d8: mov    rax,r15
    0x25597db: mov    r15,QWORD PTR [rax+0x8]
    0x25597df: cmp    r13,r15
    0x25597e2: mov    r13,rax
    0x25597e5: jne    2559840
    0x25597e7: mov    rdi,rbx
    0x25597ea: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x25597ef: mov    QWORD PTR [rsp+0x10],rax
    0x25597f4: mov    rdi,rbx
    0x25597f7: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x25597fc: mov    QWORD PTR [rsp+0x8],rax
    0x2559801: cmp    r15,QWORD PTR [r13+0x10]
    0x2559805: jae    2559823
    0x2559807: mov    rdi,QWORD PTR [rsp+0x18]
    0x255980c: mov    rsi,r15
    0x255980f: mov    rdx,r12
    0x2559812: lea    rcx,[rsp+0x8]
    0x2559817: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255981c: add    QWORD PTR [r13+0x8],0x78
    0x2559821: jmp    2559833
    0x2559823: mov    rdi,r13
    0x2559826: mov    rsi,r12
    0x2559829: lea    rdx,[rsp+0x8]
    0x255982e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2559833: mov    al,0x1
    0x2559835: mov    DWORD PTR [rsp+0x4],eax
    0x2559839: nop    DWORD PTR [rax+0x0]
    0x2559840: add    rbx,0xd0
    0x2559847: cmp    rbx,r14
    0x255984a: jne    2559790
    0x2559850: jmp    255985a
    0x2559852: mov    DWORD PTR [rsp+0x4],0x0
    0x255985a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255985e: and    bl,0x1
    0x2559861: lea    rdi,[rsp+0x20]
    0x2559866: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255986b: mov    eax,ebx
    0x255986d: add    rsp,0xc8
    0x2559874: pop    rbx
    0x2559875: pop    r12
    0x2559877: pop    r13
    0x2559879: pop    r14
    0x255987b: pop    r15
    0x255987d: pop    rbp
    0x255987e: ret
    0x255987f: jmp    2559881
    0x2559881: mov    rbx,rax
    0x2559884: lea    rdi,[rsp+0x20]
    0x2559889: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255988e: mov    rdi,rbx
    0x2559891: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2559730";
}
// XP2 pending 0x25598a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25598a0: push   rbp
    0x25598a1: push   rbx
    0x25598a2: push   rax
    0x25598a3: mov    rbx,rsi
    0x25598a6: cmp    QWORD PTR [rbx],0x0
    0x25598aa: je     25598cb
    0x25598ac: lea    rdi,[rip+0x943e82]        # 2e9d735 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8005>
    0x25598b3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25598b8: mov    ebp,eax
    0x25598ba: mov    rdi,QWORD PTR [rbx]
    0x25598bd: mov    rax,QWORD PTR [rdi]
    0x25598c0: call   QWORD PTR [rax+0x18]
    0x25598c3: mov    ecx,eax
    0x25598c5: xor    eax,eax
    0x25598c7: cmp    ecx,ebp
    0x25598c9: je     25598d0
    0x25598cb: mov    eax,0x4
    0x25598d0: add    rsp,0x8
    0x25598d4: pop    rbx
    0x25598d5: pop    rbp
    0x25598d6: ret
    */
    throw "TODO: reconstruct 0x25598a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>
// XP2 pending 0x2559f80
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::RequirementFactory() {
    /* XP2 assembly
    0x2559f80: push   rbx
    0x2559f81: mov    rbx,rdi
    0x2559f84: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2559f89: mov    rax,QWORD PTR [rip+0x15b7868]        # 3b117f8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>+0x825e0>
    0x2559f90: add    rax,0x10
    0x2559f94: mov    QWORD PTR [rbx],rax
    0x2559f97: pop    rbx
    0x2559f98: ret
    */
    throw "TODO: reconstruct 0x2559f80";
}
// XP2 pending 0x255a070
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::~RequirementFactory() {
    /* XP2 assembly
    0x255a070: push   rbx
    0x255a071: mov    rbx,rdi
    0x255a074: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255a079: mov    rdi,rbx
    0x255a07c: pop    rbx
    0x255a07d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255a070";
}
// XP2 pending 0x255a090
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::GetTypeName() const {
    /* XP2 assembly
    0x255a090: lea    rax,[rip+0x9436bb]        # 2e9d752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8022>
    0x255a097: ret
    */
    throw "TODO: reconstruct 0x255a090";
}
// XP2 pending 0x255a0a0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255a0a0: ret
    */
    throw "TODO: reconstruct 0x255a0a0";
}
// XP2 pending 0x255a0b0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255a0b0: push   r15
    0x255a0b2: push   r14
    0x255a0b4: push   rbx
    0x255a0b5: sub    rsp,0x20
    0x255a0b9: mov    r14,rdx
    0x255a0bc: mov    r15,rdi
    0x255a0bf: lea    rbx,[rsp+0x8]
    0x255a0c4: mov    rdi,rbx
    0x255a0c7: call   1ed6220 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>::Allocator()@plt>
    0x255a0cc: lea    rdi,[rsp+0x10]
    0x255a0d1: mov    rsi,rbx
    0x255a0d4: call   1e63be0 <std::__1::shared_ptr<GameEffects::Requirements::UnitHasPromotion> std::__1::shared_ptr<GameEffects::Requirements::UnitHasPromotion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> const&)@plt>
    0x255a0d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x255a0de: test   rdi,rdi
    0x255a0e1: je     255a10a
    0x255a0e3: mov    rsi,r14
    0x255a0e6: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255a0eb: test   al,al
    0x255a0ed: je     255a10a
    0x255a0ef: mov    rax,QWORD PTR [rsp+0x10]
    0x255a0f4: mov    QWORD PTR [r15],rax
    0x255a0f7: mov    rax,QWORD PTR [rsp+0x18]
    0x255a0fc: mov    QWORD PTR [r15+0x8],rax
    0x255a100: xorps  xmm0,xmm0
    0x255a103: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255a108: jmp    255a111
    0x255a10a: xorps  xmm0,xmm0
    0x255a10d: movups XMMWORD PTR [r15],xmm0
    0x255a111: lea    rdi,[rsp+0x10]
    0x255a116: call   1f02250 <std::__1::shared_ptr<GameEffects::Requirements::UnitHasPromotion>::~shared_ptr()@plt>
    0x255a11b: lea    rdi,[rsp+0x8]
    0x255a120: call   1e43e10 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>::~Allocator()@plt>
    0x255a125: mov    rax,r15
    0x255a128: add    rsp,0x20
    0x255a12c: pop    rbx
    0x255a12d: pop    r14
    0x255a12f: pop    r15
    0x255a131: ret
    0x255a132: mov    rbx,rax
    0x255a135: lea    rdi,[rsp+0x10]
    0x255a13a: call   1f02250 <std::__1::shared_ptr<GameEffects::Requirements::UnitHasPromotion>::~shared_ptr()@plt>
    0x255a13f: jmp    255a144
    0x255a141: mov    rbx,rax
    0x255a144: lea    rdi,[rsp+0x8]
    0x255a149: call   1e43e10 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>::~Allocator()@plt>
    0x255a14e: mov    rdi,rbx
    0x255a151: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255a0b0";
}
// XP2 pending 0x255a160
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255a160: push   rbp
    0x255a161: push   r15
    0x255a163: push   r14
    0x255a165: push   r13
    0x255a167: push   r12
    0x255a169: push   rbx
    0x255a16a: sub    rsp,0xc8
    0x255a171: mov    rbx,rsi
    0x255a174: lea    rdi,[rsp+0x20]
    0x255a179: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255a17e: mov    rdi,QWORD PTR [rbx]
    0x255a181: mov    rax,QWORD PTR [rdi]
    0x255a184: call   QWORD PTR [rax+0x28]
    0x255a187: mov    r13,rax
    0x255a18a: lea    rdi,[rsp+0x20]
    0x255a18f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255a194: mov    rbx,QWORD PTR [rax]
    0x255a197: mov    r14,QWORD PTR [rax+0x8]
    0x255a19b: cmp    rbx,r14
    0x255a19e: je     255a282
    0x255a1a4: mov    rax,r13
    0x255a1a7: add    rax,0x10
    0x255a1ab: mov    QWORD PTR [rsp+0x18],rax
    0x255a1b0: mov    DWORD PTR [rsp+0x4],0x0
    0x255a1b8: lea    r12,[rsp+0x10]
    0x255a1bd: nop    DWORD PTR [rax]
    0x255a1c0: mov    rdi,rbx
    0x255a1c3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255a1c8: test   al,al
    0x255a1ca: je     255a270
    0x255a1d0: mov    rax,r13
    0x255a1d3: mov    r13,QWORD PTR [rax]
    0x255a1d6: mov    r15,rax
    0x255a1d9: mov    rbp,QWORD PTR [rax+0x8]
    0x255a1dd: mov    QWORD PTR [rsp+0x10],rbx
    0x255a1e2: cmp    r13,rbp
    0x255a1e5: je     255a208
    0x255a1e7: nop    WORD PTR [rax+rax*1+0x0]
    0x255a1f0: mov    rdi,r12
    0x255a1f3: mov    rsi,r13
    0x255a1f6: call   1eb9270 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255a1fb: test   al,al
    0x255a1fd: jne    255a208
    0x255a1ff: add    r13,0x78
    0x255a203: cmp    rbp,r13
    0x255a206: jne    255a1f0
    0x255a208: mov    rax,r15
    0x255a20b: mov    r15,QWORD PTR [rax+0x8]
    0x255a20f: cmp    r13,r15
    0x255a212: mov    r13,rax
    0x255a215: jne    255a270
    0x255a217: mov    rdi,rbx
    0x255a21a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255a21f: mov    QWORD PTR [rsp+0x10],rax
    0x255a224: mov    rdi,rbx
    0x255a227: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255a22c: mov    QWORD PTR [rsp+0x8],rax
    0x255a231: cmp    r15,QWORD PTR [r13+0x10]
    0x255a235: jae    255a253
    0x255a237: mov    rdi,QWORD PTR [rsp+0x18]
    0x255a23c: mov    rsi,r15
    0x255a23f: mov    rdx,r12
    0x255a242: lea    rcx,[rsp+0x8]
    0x255a247: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255a24c: add    QWORD PTR [r13+0x8],0x78
    0x255a251: jmp    255a263
    0x255a253: mov    rdi,r13
    0x255a256: mov    rsi,r12
    0x255a259: lea    rdx,[rsp+0x8]
    0x255a25e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255a263: mov    al,0x1
    0x255a265: mov    DWORD PTR [rsp+0x4],eax
    0x255a269: nop    DWORD PTR [rax+0x0]
    0x255a270: add    rbx,0xd0
    0x255a277: cmp    rbx,r14
    0x255a27a: jne    255a1c0
    0x255a280: jmp    255a28a
    0x255a282: mov    DWORD PTR [rsp+0x4],0x0
    0x255a28a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255a28e: and    bl,0x1
    0x255a291: lea    rdi,[rsp+0x20]
    0x255a296: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255a29b: mov    eax,ebx
    0x255a29d: add    rsp,0xc8
    0x255a2a4: pop    rbx
    0x255a2a5: pop    r12
    0x255a2a7: pop    r13
    0x255a2a9: pop    r14
    0x255a2ab: pop    r15
    0x255a2ad: pop    rbp
    0x255a2ae: ret
    0x255a2af: jmp    255a2b1
    0x255a2b1: mov    rbx,rax
    0x255a2b4: lea    rdi,[rsp+0x20]
    0x255a2b9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255a2be: mov    rdi,rbx
    0x255a2c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255a160";
}
// XP2 pending 0x255a2d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255a2d0: push   rbp
    0x255a2d1: push   rbx
    0x255a2d2: push   rax
    0x255a2d3: mov    rbx,rsi
    0x255a2d6: cmp    QWORD PTR [rbx],0x0
    0x255a2da: je     255a2fb
    0x255a2dc: lea    rdi,[rip+0x94346f]        # 2e9d752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8022>
    0x255a2e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255a2e8: mov    ebp,eax
    0x255a2ea: mov    rdi,QWORD PTR [rbx]
    0x255a2ed: mov    rax,QWORD PTR [rdi]
    0x255a2f0: call   QWORD PTR [rax+0x18]
    0x255a2f3: mov    ecx,eax
    0x255a2f5: xor    eax,eax
    0x255a2f7: cmp    ecx,ebp
    0x255a2f9: je     255a300
    0x255a2fb: mov    eax,0x4
    0x255a300: add    rsp,0x8
    0x255a304: pop    rbx
    0x255a305: pop    rbp
    0x255a306: ret
    */
    throw "TODO: reconstruct 0x255a2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>
// XP2 pending 0x25de390
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::RequirementFactory() {
    /* XP2 assembly
    0x25de390: push   rbx
    0x25de391: mov    rbx,rdi
    0x25de394: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x25de399: mov    rax,QWORD PTR [rip+0x15422d8]        # 3b20678 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>+0x837d0>
    0x25de3a0: add    rax,0x10
    0x25de3a4: mov    QWORD PTR [rbx],rax
    0x25de3a7: pop    rbx
    0x25de3a8: ret
    */
    throw "TODO: reconstruct 0x25de390";
}
// XP2 pending 0x25de480
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::~RequirementFactory() {
    /* XP2 assembly
    0x25de480: push   rbx
    0x25de481: mov    rbx,rdi
    0x25de484: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x25de489: mov    rdi,rbx
    0x25de48c: pop    rbx
    0x25de48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25de480";
}
// XP2 pending 0x25de4a0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::GetTypeName() const {
    /* XP2 assembly
    0x25de4a0: lea    rax,[rip+0x8c2779]        # 2ea0c20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb4f0>
    0x25de4a7: ret
    */
    throw "TODO: reconstruct 0x25de4a0";
}
// XP2 pending 0x25de4b0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25de4b0: ret
    */
    throw "TODO: reconstruct 0x25de4b0";
}
// XP2 pending 0x25de4c0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x25de4c0: push   r15
    0x25de4c2: push   r14
    0x25de4c4: push   rbx
    0x25de4c5: sub    rsp,0x20
    0x25de4c9: mov    r14,rdx
    0x25de4cc: mov    r15,rdi
    0x25de4cf: lea    rbx,[rsp+0x8]
    0x25de4d4: mov    rdi,rbx
    0x25de4d7: call   1fa9910 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::Allocator()@plt>
    0x25de4dc: lea    rdi,[rsp+0x10]
    0x25de4e1: mov    rsi,rbx
    0x25de4e4: call   1f1c0d0 <std::__1::shared_ptr<GameEffects::Requirements::UnitInEmergencyTargetTerritory> std::__1::shared_ptr<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> const&)@plt>
    0x25de4e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25de4ee: test   rdi,rdi
    0x25de4f1: je     25de51a
    0x25de4f3: mov    rsi,r14
    0x25de4f6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x25de4fb: test   al,al
    0x25de4fd: je     25de51a
    0x25de4ff: mov    rax,QWORD PTR [rsp+0x10]
    0x25de504: mov    QWORD PTR [r15],rax
    0x25de507: mov    rax,QWORD PTR [rsp+0x18]
    0x25de50c: mov    QWORD PTR [r15+0x8],rax
    0x25de510: xorps  xmm0,xmm0
    0x25de513: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25de518: jmp    25de521
    0x25de51a: xorps  xmm0,xmm0
    0x25de51d: movups XMMWORD PTR [r15],xmm0
    0x25de521: lea    rdi,[rsp+0x10]
    0x25de526: call   1f24060 <std::__1::shared_ptr<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::~shared_ptr()@plt>
    0x25de52b: lea    rdi,[rsp+0x8]
    0x25de530: call   1e118c0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::~Allocator()@plt>
    0x25de535: mov    rax,r15
    0x25de538: add    rsp,0x20
    0x25de53c: pop    rbx
    0x25de53d: pop    r14
    0x25de53f: pop    r15
    0x25de541: ret
    0x25de542: mov    rbx,rax
    0x25de545: lea    rdi,[rsp+0x10]
    0x25de54a: call   1f24060 <std::__1::shared_ptr<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::~shared_ptr()@plt>
    0x25de54f: jmp    25de554
    0x25de551: mov    rbx,rax
    0x25de554: lea    rdi,[rsp+0x8]
    0x25de559: call   1e118c0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::~Allocator()@plt>
    0x25de55e: mov    rdi,rbx
    0x25de561: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25de4c0";
}
// XP2 pending 0x25de570
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25de570: push   rbp
    0x25de571: push   r15
    0x25de573: push   r14
    0x25de575: push   r13
    0x25de577: push   r12
    0x25de579: push   rbx
    0x25de57a: sub    rsp,0xc8
    0x25de581: mov    rbx,rsi
    0x25de584: lea    rdi,[rsp+0x20]
    0x25de589: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x25de58e: mov    rdi,QWORD PTR [rbx]
    0x25de591: mov    rax,QWORD PTR [rdi]
    0x25de594: call   QWORD PTR [rax+0x28]
    0x25de597: mov    r13,rax
    0x25de59a: lea    rdi,[rsp+0x20]
    0x25de59f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x25de5a4: mov    rbx,QWORD PTR [rax]
    0x25de5a7: mov    r14,QWORD PTR [rax+0x8]
    0x25de5ab: cmp    rbx,r14
    0x25de5ae: je     25de692
    0x25de5b4: mov    rax,r13
    0x25de5b7: add    rax,0x10
    0x25de5bb: mov    QWORD PTR [rsp+0x18],rax
    0x25de5c0: mov    DWORD PTR [rsp+0x4],0x0
    0x25de5c8: lea    r12,[rsp+0x10]
    0x25de5cd: nop    DWORD PTR [rax]
    0x25de5d0: mov    rdi,rbx
    0x25de5d3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x25de5d8: test   al,al
    0x25de5da: je     25de680
    0x25de5e0: mov    rax,r13
    0x25de5e3: mov    r13,QWORD PTR [rax]
    0x25de5e6: mov    r15,rax
    0x25de5e9: mov    rbp,QWORD PTR [rax+0x8]
    0x25de5ed: mov    QWORD PTR [rsp+0x10],rbx
    0x25de5f2: cmp    r13,rbp
    0x25de5f5: je     25de618
    0x25de5f7: nop    WORD PTR [rax+rax*1+0x0]
    0x25de600: mov    rdi,r12
    0x25de603: mov    rsi,r13
    0x25de606: call   1f6bd70 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x25de60b: test   al,al
    0x25de60d: jne    25de618
    0x25de60f: add    r13,0x78
    0x25de613: cmp    rbp,r13
    0x25de616: jne    25de600
    0x25de618: mov    rax,r15
    0x25de61b: mov    r15,QWORD PTR [rax+0x8]
    0x25de61f: cmp    r13,r15
    0x25de622: mov    r13,rax
    0x25de625: jne    25de680
    0x25de627: mov    rdi,rbx
    0x25de62a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x25de62f: mov    QWORD PTR [rsp+0x10],rax
    0x25de634: mov    rdi,rbx
    0x25de637: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x25de63c: mov    QWORD PTR [rsp+0x8],rax
    0x25de641: cmp    r15,QWORD PTR [r13+0x10]
    0x25de645: jae    25de663
    0x25de647: mov    rdi,QWORD PTR [rsp+0x18]
    0x25de64c: mov    rsi,r15
    0x25de64f: mov    rdx,r12
    0x25de652: lea    rcx,[rsp+0x8]
    0x25de657: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x25de65c: add    QWORD PTR [r13+0x8],0x78
    0x25de661: jmp    25de673
    0x25de663: mov    rdi,r13
    0x25de666: mov    rsi,r12
    0x25de669: lea    rdx,[rsp+0x8]
    0x25de66e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x25de673: mov    al,0x1
    0x25de675: mov    DWORD PTR [rsp+0x4],eax
    0x25de679: nop    DWORD PTR [rax+0x0]
    0x25de680: add    rbx,0xd0
    0x25de687: cmp    rbx,r14
    0x25de68a: jne    25de5d0
    0x25de690: jmp    25de69a
    0x25de692: mov    DWORD PTR [rsp+0x4],0x0
    0x25de69a: mov    ebx,DWORD PTR [rsp+0x4]
    0x25de69e: and    bl,0x1
    0x25de6a1: lea    rdi,[rsp+0x20]
    0x25de6a6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25de6ab: mov    eax,ebx
    0x25de6ad: add    rsp,0xc8
    0x25de6b4: pop    rbx
    0x25de6b5: pop    r12
    0x25de6b7: pop    r13
    0x25de6b9: pop    r14
    0x25de6bb: pop    r15
    0x25de6bd: pop    rbp
    0x25de6be: ret
    0x25de6bf: jmp    25de6c1
    0x25de6c1: mov    rbx,rax
    0x25de6c4: lea    rdi,[rsp+0x20]
    0x25de6c9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x25de6ce: mov    rdi,rbx
    0x25de6d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25de570";
}
// XP2 pending 0x25de6e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x25de6e0: push   rbp
    0x25de6e1: push   rbx
    0x25de6e2: push   rax
    0x25de6e3: mov    rbx,rsi
    0x25de6e6: cmp    QWORD PTR [rbx],0x0
    0x25de6ea: je     25de70b
    0x25de6ec: lea    rdi,[rip+0x8c252d]        # 2ea0c20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb4f0>
    0x25de6f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25de6f8: mov    ebp,eax
    0x25de6fa: mov    rdi,QWORD PTR [rbx]
    0x25de6fd: mov    rax,QWORD PTR [rdi]
    0x25de700: call   QWORD PTR [rax+0x18]
    0x25de703: mov    ecx,eax
    0x25de705: xor    eax,eax
    0x25de707: cmp    ecx,ebp
    0x25de709: je     25de710
    0x25de70b: mov    eax,0x4
    0x25de710: add    rsp,0x8
    0x25de714: pop    rbx
    0x25de715: pop    rbp
    0x25de716: ret
    */
    throw "TODO: reconstruct 0x25de6e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>
// XP2 pending 0x255a760
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::RequirementFactory() {
    /* XP2 assembly
    0x255a760: push   rbx
    0x255a761: mov    rbx,rdi
    0x255a764: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255a769: mov    rax,QWORD PTR [rip+0x15baf40]        # 3b156b0 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>+0x863e8>
    0x255a770: add    rax,0x10
    0x255a774: mov    QWORD PTR [rbx],rax
    0x255a777: pop    rbx
    0x255a778: ret
    */
    throw "TODO: reconstruct 0x255a760";
}
// XP2 pending 0x255a850
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::~RequirementFactory() {
    /* XP2 assembly
    0x255a850: push   rbx
    0x255a851: mov    rbx,rdi
    0x255a854: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255a859: mov    rdi,rbx
    0x255a85c: pop    rbx
    0x255a85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255a850";
}
// XP2 pending 0x255a870
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::GetTypeName() const {
    /* XP2 assembly
    0x255a870: lea    rax,[rip+0x942efa]        # 2e9d771 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8041>
    0x255a877: ret
    */
    throw "TODO: reconstruct 0x255a870";
}
// XP2 pending 0x255a880
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255a880: ret
    */
    throw "TODO: reconstruct 0x255a880";
}
// XP2 pending 0x255a890
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255a890: push   r15
    0x255a892: push   r14
    0x255a894: push   rbx
    0x255a895: sub    rsp,0x20
    0x255a899: mov    r14,rdx
    0x255a89c: mov    r15,rdi
    0x255a89f: lea    rbx,[rsp+0x8]
    0x255a8a4: mov    rdi,rbx
    0x255a8a7: call   1e73c00 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>::Allocator()@plt>
    0x255a8ac: lea    rdi,[rsp+0x10]
    0x255a8b1: mov    rsi,rbx
    0x255a8b4: call   1f40e20 <std::__1::shared_ptr<GameEffects::Requirements::UnitInEnemyTerritory> std::__1::shared_ptr<GameEffects::Requirements::UnitInEnemyTerritory>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> const&)@plt>
    0x255a8b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x255a8be: test   rdi,rdi
    0x255a8c1: je     255a8ea
    0x255a8c3: mov    rsi,r14
    0x255a8c6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255a8cb: test   al,al
    0x255a8cd: je     255a8ea
    0x255a8cf: mov    rax,QWORD PTR [rsp+0x10]
    0x255a8d4: mov    QWORD PTR [r15],rax
    0x255a8d7: mov    rax,QWORD PTR [rsp+0x18]
    0x255a8dc: mov    QWORD PTR [r15+0x8],rax
    0x255a8e0: xorps  xmm0,xmm0
    0x255a8e3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255a8e8: jmp    255a8f1
    0x255a8ea: xorps  xmm0,xmm0
    0x255a8ed: movups XMMWORD PTR [r15],xmm0
    0x255a8f1: lea    rdi,[rsp+0x10]
    0x255a8f6: call   1f44750 <std::__1::shared_ptr<GameEffects::Requirements::UnitInEnemyTerritory>::~shared_ptr()@plt>
    0x255a8fb: lea    rdi,[rsp+0x8]
    0x255a900: call   1eb4de0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>::~Allocator()@plt>
    0x255a905: mov    rax,r15
    0x255a908: add    rsp,0x20
    0x255a90c: pop    rbx
    0x255a90d: pop    r14
    0x255a90f: pop    r15
    0x255a911: ret
    0x255a912: mov    rbx,rax
    0x255a915: lea    rdi,[rsp+0x10]
    0x255a91a: call   1f44750 <std::__1::shared_ptr<GameEffects::Requirements::UnitInEnemyTerritory>::~shared_ptr()@plt>
    0x255a91f: jmp    255a924
    0x255a921: mov    rbx,rax
    0x255a924: lea    rdi,[rsp+0x8]
    0x255a929: call   1eb4de0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>::~Allocator()@plt>
    0x255a92e: mov    rdi,rbx
    0x255a931: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255a890";
}
// XP2 pending 0x255a940
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255a940: push   rbp
    0x255a941: push   r15
    0x255a943: push   r14
    0x255a945: push   r13
    0x255a947: push   r12
    0x255a949: push   rbx
    0x255a94a: sub    rsp,0xc8
    0x255a951: mov    rbx,rsi
    0x255a954: lea    rdi,[rsp+0x20]
    0x255a959: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255a95e: mov    rdi,QWORD PTR [rbx]
    0x255a961: mov    rax,QWORD PTR [rdi]
    0x255a964: call   QWORD PTR [rax+0x28]
    0x255a967: mov    r13,rax
    0x255a96a: lea    rdi,[rsp+0x20]
    0x255a96f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255a974: mov    rbx,QWORD PTR [rax]
    0x255a977: mov    r14,QWORD PTR [rax+0x8]
    0x255a97b: cmp    rbx,r14
    0x255a97e: je     255aa62
    0x255a984: mov    rax,r13
    0x255a987: add    rax,0x10
    0x255a98b: mov    QWORD PTR [rsp+0x18],rax
    0x255a990: mov    DWORD PTR [rsp+0x4],0x0
    0x255a998: lea    r12,[rsp+0x10]
    0x255a99d: nop    DWORD PTR [rax]
    0x255a9a0: mov    rdi,rbx
    0x255a9a3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255a9a8: test   al,al
    0x255a9aa: je     255aa50
    0x255a9b0: mov    rax,r13
    0x255a9b3: mov    r13,QWORD PTR [rax]
    0x255a9b6: mov    r15,rax
    0x255a9b9: mov    rbp,QWORD PTR [rax+0x8]
    0x255a9bd: mov    QWORD PTR [rsp+0x10],rbx
    0x255a9c2: cmp    r13,rbp
    0x255a9c5: je     255a9e8
    0x255a9c7: nop    WORD PTR [rax+rax*1+0x0]
    0x255a9d0: mov    rdi,r12
    0x255a9d3: mov    rsi,r13
    0x255a9d6: call   1f15cc0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255a9db: test   al,al
    0x255a9dd: jne    255a9e8
    0x255a9df: add    r13,0x78
    0x255a9e3: cmp    rbp,r13
    0x255a9e6: jne    255a9d0
    0x255a9e8: mov    rax,r15
    0x255a9eb: mov    r15,QWORD PTR [rax+0x8]
    0x255a9ef: cmp    r13,r15
    0x255a9f2: mov    r13,rax
    0x255a9f5: jne    255aa50
    0x255a9f7: mov    rdi,rbx
    0x255a9fa: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255a9ff: mov    QWORD PTR [rsp+0x10],rax
    0x255aa04: mov    rdi,rbx
    0x255aa07: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255aa0c: mov    QWORD PTR [rsp+0x8],rax
    0x255aa11: cmp    r15,QWORD PTR [r13+0x10]
    0x255aa15: jae    255aa33
    0x255aa17: mov    rdi,QWORD PTR [rsp+0x18]
    0x255aa1c: mov    rsi,r15
    0x255aa1f: mov    rdx,r12
    0x255aa22: lea    rcx,[rsp+0x8]
    0x255aa27: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255aa2c: add    QWORD PTR [r13+0x8],0x78
    0x255aa31: jmp    255aa43
    0x255aa33: mov    rdi,r13
    0x255aa36: mov    rsi,r12
    0x255aa39: lea    rdx,[rsp+0x8]
    0x255aa3e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255aa43: mov    al,0x1
    0x255aa45: mov    DWORD PTR [rsp+0x4],eax
    0x255aa49: nop    DWORD PTR [rax+0x0]
    0x255aa50: add    rbx,0xd0
    0x255aa57: cmp    rbx,r14
    0x255aa5a: jne    255a9a0
    0x255aa60: jmp    255aa6a
    0x255aa62: mov    DWORD PTR [rsp+0x4],0x0
    0x255aa6a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255aa6e: and    bl,0x1
    0x255aa71: lea    rdi,[rsp+0x20]
    0x255aa76: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255aa7b: mov    eax,ebx
    0x255aa7d: add    rsp,0xc8
    0x255aa84: pop    rbx
    0x255aa85: pop    r12
    0x255aa87: pop    r13
    0x255aa89: pop    r14
    0x255aa8b: pop    r15
    0x255aa8d: pop    rbp
    0x255aa8e: ret
    0x255aa8f: jmp    255aa91
    0x255aa91: mov    rbx,rax
    0x255aa94: lea    rdi,[rsp+0x20]
    0x255aa99: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255aa9e: mov    rdi,rbx
    0x255aaa1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255a940";
}
// XP2 pending 0x255aab0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255aab0: push   rbp
    0x255aab1: push   rbx
    0x255aab2: push   rax
    0x255aab3: mov    rbx,rsi
    0x255aab6: cmp    QWORD PTR [rbx],0x0
    0x255aaba: je     255aadb
    0x255aabc: lea    rdi,[rip+0x942cae]        # 2e9d771 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8041>
    0x255aac3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255aac8: mov    ebp,eax
    0x255aaca: mov    rdi,QWORD PTR [rbx]
    0x255aacd: mov    rax,QWORD PTR [rdi]
    0x255aad0: call   QWORD PTR [rax+0x18]
    0x255aad3: mov    ecx,eax
    0x255aad5: xor    eax,eax
    0x255aad7: cmp    ecx,ebp
    0x255aad9: je     255aae0
    0x255aadb: mov    eax,0x4
    0x255aae0: add    rsp,0x8
    0x255aae4: pop    rbx
    0x255aae5: pop    rbp
    0x255aae6: ret
    */
    throw "TODO: reconstruct 0x255aab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>
// XP2 pending 0x255af70
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::RequirementFactory() {
    /* XP2 assembly
    0x255af70: push   rbx
    0x255af71: mov    rbx,rdi
    0x255af74: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255af79: mov    rax,QWORD PTR [rip+0x15c16f0]        # 3b1c670 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>+0x8d2f8>
    0x255af80: add    rax,0x10
    0x255af84: mov    QWORD PTR [rbx],rax
    0x255af87: pop    rbx
    0x255af88: ret
    */
    throw "TODO: reconstruct 0x255af70";
}
// XP2 pending 0x255b060
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::~RequirementFactory() {
    /* XP2 assembly
    0x255b060: push   rbx
    0x255b061: mov    rbx,rdi
    0x255b064: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255b069: mov    rdi,rbx
    0x255b06c: pop    rbx
    0x255b06d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255b060";
}
// XP2 pending 0x255b080
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::GetTypeName() const {
    /* XP2 assembly
    0x255b080: lea    rax,[rip+0x94270e]        # 2e9d795 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8065>
    0x255b087: ret
    */
    throw "TODO: reconstruct 0x255b080";
}
// XP2 pending 0x255b090
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255b090: ret
    */
    throw "TODO: reconstruct 0x255b090";
}
// XP2 pending 0x255b0a0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255b0a0: push   r15
    0x255b0a2: push   r14
    0x255b0a4: push   rbx
    0x255b0a5: sub    rsp,0x20
    0x255b0a9: mov    r14,rdx
    0x255b0ac: mov    r15,rdi
    0x255b0af: lea    rbx,[rsp+0x8]
    0x255b0b4: mov    rdi,rbx
    0x255b0b7: call   1e59610 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>::Allocator()@plt>
    0x255b0bc: lea    rdi,[rsp+0x10]
    0x255b0c1: mov    rsi,rbx
    0x255b0c4: call   1f14d30 <std::__1::shared_ptr<GameEffects::Requirements::UnitInFormation> std::__1::shared_ptr<GameEffects::Requirements::UnitInFormation>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> const&)@plt>
    0x255b0c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x255b0ce: test   rdi,rdi
    0x255b0d1: je     255b0fa
    0x255b0d3: mov    rsi,r14
    0x255b0d6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255b0db: test   al,al
    0x255b0dd: je     255b0fa
    0x255b0df: mov    rax,QWORD PTR [rsp+0x10]
    0x255b0e4: mov    QWORD PTR [r15],rax
    0x255b0e7: mov    rax,QWORD PTR [rsp+0x18]
    0x255b0ec: mov    QWORD PTR [r15+0x8],rax
    0x255b0f0: xorps  xmm0,xmm0
    0x255b0f3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255b0f8: jmp    255b101
    0x255b0fa: xorps  xmm0,xmm0
    0x255b0fd: movups XMMWORD PTR [r15],xmm0
    0x255b101: lea    rdi,[rsp+0x10]
    0x255b106: call   1ec2570 <std::__1::shared_ptr<GameEffects::Requirements::UnitInFormation>::~shared_ptr()@plt>
    0x255b10b: lea    rdi,[rsp+0x8]
    0x255b110: call   1e57170 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>::~Allocator()@plt>
    0x255b115: mov    rax,r15
    0x255b118: add    rsp,0x20
    0x255b11c: pop    rbx
    0x255b11d: pop    r14
    0x255b11f: pop    r15
    0x255b121: ret
    0x255b122: mov    rbx,rax
    0x255b125: lea    rdi,[rsp+0x10]
    0x255b12a: call   1ec2570 <std::__1::shared_ptr<GameEffects::Requirements::UnitInFormation>::~shared_ptr()@plt>
    0x255b12f: jmp    255b134
    0x255b131: mov    rbx,rax
    0x255b134: lea    rdi,[rsp+0x8]
    0x255b139: call   1e57170 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>::~Allocator()@plt>
    0x255b13e: mov    rdi,rbx
    0x255b141: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255b0a0";
}
// XP2 pending 0x255b150
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255b150: push   rbp
    0x255b151: push   r15
    0x255b153: push   r14
    0x255b155: push   r13
    0x255b157: push   r12
    0x255b159: push   rbx
    0x255b15a: sub    rsp,0xc8
    0x255b161: mov    rbx,rsi
    0x255b164: lea    rdi,[rsp+0x20]
    0x255b169: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255b16e: mov    rdi,QWORD PTR [rbx]
    0x255b171: mov    rax,QWORD PTR [rdi]
    0x255b174: call   QWORD PTR [rax+0x28]
    0x255b177: mov    r13,rax
    0x255b17a: lea    rdi,[rsp+0x20]
    0x255b17f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255b184: mov    rbx,QWORD PTR [rax]
    0x255b187: mov    r14,QWORD PTR [rax+0x8]
    0x255b18b: cmp    rbx,r14
    0x255b18e: je     255b272
    0x255b194: mov    rax,r13
    0x255b197: add    rax,0x10
    0x255b19b: mov    QWORD PTR [rsp+0x18],rax
    0x255b1a0: mov    DWORD PTR [rsp+0x4],0x0
    0x255b1a8: lea    r12,[rsp+0x10]
    0x255b1ad: nop    DWORD PTR [rax]
    0x255b1b0: mov    rdi,rbx
    0x255b1b3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255b1b8: test   al,al
    0x255b1ba: je     255b260
    0x255b1c0: mov    rax,r13
    0x255b1c3: mov    r13,QWORD PTR [rax]
    0x255b1c6: mov    r15,rax
    0x255b1c9: mov    rbp,QWORD PTR [rax+0x8]
    0x255b1cd: mov    QWORD PTR [rsp+0x10],rbx
    0x255b1d2: cmp    r13,rbp
    0x255b1d5: je     255b1f8
    0x255b1d7: nop    WORD PTR [rax+rax*1+0x0]
    0x255b1e0: mov    rdi,r12
    0x255b1e3: mov    rsi,r13
    0x255b1e6: call   1f28550 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255b1eb: test   al,al
    0x255b1ed: jne    255b1f8
    0x255b1ef: add    r13,0x78
    0x255b1f3: cmp    rbp,r13
    0x255b1f6: jne    255b1e0
    0x255b1f8: mov    rax,r15
    0x255b1fb: mov    r15,QWORD PTR [rax+0x8]
    0x255b1ff: cmp    r13,r15
    0x255b202: mov    r13,rax
    0x255b205: jne    255b260
    0x255b207: mov    rdi,rbx
    0x255b20a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255b20f: mov    QWORD PTR [rsp+0x10],rax
    0x255b214: mov    rdi,rbx
    0x255b217: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255b21c: mov    QWORD PTR [rsp+0x8],rax
    0x255b221: cmp    r15,QWORD PTR [r13+0x10]
    0x255b225: jae    255b243
    0x255b227: mov    rdi,QWORD PTR [rsp+0x18]
    0x255b22c: mov    rsi,r15
    0x255b22f: mov    rdx,r12
    0x255b232: lea    rcx,[rsp+0x8]
    0x255b237: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255b23c: add    QWORD PTR [r13+0x8],0x78
    0x255b241: jmp    255b253
    0x255b243: mov    rdi,r13
    0x255b246: mov    rsi,r12
    0x255b249: lea    rdx,[rsp+0x8]
    0x255b24e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255b253: mov    al,0x1
    0x255b255: mov    DWORD PTR [rsp+0x4],eax
    0x255b259: nop    DWORD PTR [rax+0x0]
    0x255b260: add    rbx,0xd0
    0x255b267: cmp    rbx,r14
    0x255b26a: jne    255b1b0
    0x255b270: jmp    255b27a
    0x255b272: mov    DWORD PTR [rsp+0x4],0x0
    0x255b27a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255b27e: and    bl,0x1
    0x255b281: lea    rdi,[rsp+0x20]
    0x255b286: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255b28b: mov    eax,ebx
    0x255b28d: add    rsp,0xc8
    0x255b294: pop    rbx
    0x255b295: pop    r12
    0x255b297: pop    r13
    0x255b299: pop    r14
    0x255b29b: pop    r15
    0x255b29d: pop    rbp
    0x255b29e: ret
    0x255b29f: jmp    255b2a1
    0x255b2a1: mov    rbx,rax
    0x255b2a4: lea    rdi,[rsp+0x20]
    0x255b2a9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255b2ae: mov    rdi,rbx
    0x255b2b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255b150";
}
// XP2 pending 0x255b2c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255b2c0: push   rbp
    0x255b2c1: push   rbx
    0x255b2c2: push   rax
    0x255b2c3: mov    rbx,rsi
    0x255b2c6: cmp    QWORD PTR [rbx],0x0
    0x255b2ca: je     255b2eb
    0x255b2cc: lea    rdi,[rip+0x9424c2]        # 2e9d795 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8065>
    0x255b2d3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255b2d8: mov    ebp,eax
    0x255b2da: mov    rdi,QWORD PTR [rbx]
    0x255b2dd: mov    rax,QWORD PTR [rdi]
    0x255b2e0: call   QWORD PTR [rax+0x18]
    0x255b2e3: mov    ecx,eax
    0x255b2e5: xor    eax,eax
    0x255b2e7: cmp    ecx,ebp
    0x255b2e9: je     255b2f0
    0x255b2eb: mov    eax,0x4
    0x255b2f0: add    rsp,0x8
    0x255b2f4: pop    rbx
    0x255b2f5: pop    rbp
    0x255b2f6: ret
    */
    throw "TODO: reconstruct 0x255b2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>
// XP2 pending 0x255b780
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::RequirementFactory() {
    /* XP2 assembly
    0x255b780: push   rbx
    0x255b781: mov    rbx,rdi
    0x255b784: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255b789: mov    rax,QWORD PTR [rip+0x15aca28]        # 3b081b8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>+0x78d90>
    0x255b790: add    rax,0x10
    0x255b794: mov    QWORD PTR [rbx],rax
    0x255b797: pop    rbx
    0x255b798: ret
    */
    throw "TODO: reconstruct 0x255b780";
}
// XP2 pending 0x255b870
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::~RequirementFactory() {
    /* XP2 assembly
    0x255b870: push   rbx
    0x255b871: mov    rbx,rdi
    0x255b874: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255b879: mov    rdi,rbx
    0x255b87c: pop    rbx
    0x255b87d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255b870";
}
// XP2 pending 0x255b890
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::GetTypeName() const {
    /* XP2 assembly
    0x255b890: lea    rax,[rip+0x941f1c]        # 2e9d7b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8083>
    0x255b897: ret
    */
    throw "TODO: reconstruct 0x255b890";
}
// XP2 pending 0x255b8a0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255b8a0: ret
    */
    throw "TODO: reconstruct 0x255b8a0";
}
// XP2 pending 0x255b8b0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255b8b0: push   r15
    0x255b8b2: push   r14
    0x255b8b4: push   rbx
    0x255b8b5: sub    rsp,0x20
    0x255b8b9: mov    r14,rdx
    0x255b8bc: mov    r15,rdi
    0x255b8bf: lea    rbx,[rsp+0x8]
    0x255b8c4: mov    rdi,rbx
    0x255b8c7: call   1f49460 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>::Allocator()@plt>
    0x255b8cc: lea    rdi,[rsp+0x10]
    0x255b8d1: mov    rsi,rbx
    0x255b8d4: call   1e4fcd0 <std::__1::shared_ptr<GameEffects::Requirements::UnitInOwnerTerritory> std::__1::shared_ptr<GameEffects::Requirements::UnitInOwnerTerritory>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> const&)@plt>
    0x255b8d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x255b8de: test   rdi,rdi
    0x255b8e1: je     255b90a
    0x255b8e3: mov    rsi,r14
    0x255b8e6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255b8eb: test   al,al
    0x255b8ed: je     255b90a
    0x255b8ef: mov    rax,QWORD PTR [rsp+0x10]
    0x255b8f4: mov    QWORD PTR [r15],rax
    0x255b8f7: mov    rax,QWORD PTR [rsp+0x18]
    0x255b8fc: mov    QWORD PTR [r15+0x8],rax
    0x255b900: xorps  xmm0,xmm0
    0x255b903: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255b908: jmp    255b911
    0x255b90a: xorps  xmm0,xmm0
    0x255b90d: movups XMMWORD PTR [r15],xmm0
    0x255b911: lea    rdi,[rsp+0x10]
    0x255b916: call   1f57010 <std::__1::shared_ptr<GameEffects::Requirements::UnitInOwnerTerritory>::~shared_ptr()@plt>
    0x255b91b: lea    rdi,[rsp+0x8]
    0x255b920: call   1f865f0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>::~Allocator()@plt>
    0x255b925: mov    rax,r15
    0x255b928: add    rsp,0x20
    0x255b92c: pop    rbx
    0x255b92d: pop    r14
    0x255b92f: pop    r15
    0x255b931: ret
    0x255b932: mov    rbx,rax
    0x255b935: lea    rdi,[rsp+0x10]
    0x255b93a: call   1f57010 <std::__1::shared_ptr<GameEffects::Requirements::UnitInOwnerTerritory>::~shared_ptr()@plt>
    0x255b93f: jmp    255b944
    0x255b941: mov    rbx,rax
    0x255b944: lea    rdi,[rsp+0x8]
    0x255b949: call   1f865f0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>::~Allocator()@plt>
    0x255b94e: mov    rdi,rbx
    0x255b951: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255b8b0";
}
// XP2 pending 0x255b960
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255b960: push   rbp
    0x255b961: push   r15
    0x255b963: push   r14
    0x255b965: push   r13
    0x255b967: push   r12
    0x255b969: push   rbx
    0x255b96a: sub    rsp,0xc8
    0x255b971: mov    rbx,rsi
    0x255b974: lea    rdi,[rsp+0x20]
    0x255b979: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255b97e: mov    rdi,QWORD PTR [rbx]
    0x255b981: mov    rax,QWORD PTR [rdi]
    0x255b984: call   QWORD PTR [rax+0x28]
    0x255b987: mov    r13,rax
    0x255b98a: lea    rdi,[rsp+0x20]
    0x255b98f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255b994: mov    rbx,QWORD PTR [rax]
    0x255b997: mov    r14,QWORD PTR [rax+0x8]
    0x255b99b: cmp    rbx,r14
    0x255b99e: je     255ba82
    0x255b9a4: mov    rax,r13
    0x255b9a7: add    rax,0x10
    0x255b9ab: mov    QWORD PTR [rsp+0x18],rax
    0x255b9b0: mov    DWORD PTR [rsp+0x4],0x0
    0x255b9b8: lea    r12,[rsp+0x10]
    0x255b9bd: nop    DWORD PTR [rax]
    0x255b9c0: mov    rdi,rbx
    0x255b9c3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255b9c8: test   al,al
    0x255b9ca: je     255ba70
    0x255b9d0: mov    rax,r13
    0x255b9d3: mov    r13,QWORD PTR [rax]
    0x255b9d6: mov    r15,rax
    0x255b9d9: mov    rbp,QWORD PTR [rax+0x8]
    0x255b9dd: mov    QWORD PTR [rsp+0x10],rbx
    0x255b9e2: cmp    r13,rbp
    0x255b9e5: je     255ba08
    0x255b9e7: nop    WORD PTR [rax+rax*1+0x0]
    0x255b9f0: mov    rdi,r12
    0x255b9f3: mov    rsi,r13
    0x255b9f6: call   1fa5c00 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255b9fb: test   al,al
    0x255b9fd: jne    255ba08
    0x255b9ff: add    r13,0x78
    0x255ba03: cmp    rbp,r13
    0x255ba06: jne    255b9f0
    0x255ba08: mov    rax,r15
    0x255ba0b: mov    r15,QWORD PTR [rax+0x8]
    0x255ba0f: cmp    r13,r15
    0x255ba12: mov    r13,rax
    0x255ba15: jne    255ba70
    0x255ba17: mov    rdi,rbx
    0x255ba1a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255ba1f: mov    QWORD PTR [rsp+0x10],rax
    0x255ba24: mov    rdi,rbx
    0x255ba27: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255ba2c: mov    QWORD PTR [rsp+0x8],rax
    0x255ba31: cmp    r15,QWORD PTR [r13+0x10]
    0x255ba35: jae    255ba53
    0x255ba37: mov    rdi,QWORD PTR [rsp+0x18]
    0x255ba3c: mov    rsi,r15
    0x255ba3f: mov    rdx,r12
    0x255ba42: lea    rcx,[rsp+0x8]
    0x255ba47: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255ba4c: add    QWORD PTR [r13+0x8],0x78
    0x255ba51: jmp    255ba63
    0x255ba53: mov    rdi,r13
    0x255ba56: mov    rsi,r12
    0x255ba59: lea    rdx,[rsp+0x8]
    0x255ba5e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255ba63: mov    al,0x1
    0x255ba65: mov    DWORD PTR [rsp+0x4],eax
    0x255ba69: nop    DWORD PTR [rax+0x0]
    0x255ba70: add    rbx,0xd0
    0x255ba77: cmp    rbx,r14
    0x255ba7a: jne    255b9c0
    0x255ba80: jmp    255ba8a
    0x255ba82: mov    DWORD PTR [rsp+0x4],0x0
    0x255ba8a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255ba8e: and    bl,0x1
    0x255ba91: lea    rdi,[rsp+0x20]
    0x255ba96: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255ba9b: mov    eax,ebx
    0x255ba9d: add    rsp,0xc8
    0x255baa4: pop    rbx
    0x255baa5: pop    r12
    0x255baa7: pop    r13
    0x255baa9: pop    r14
    0x255baab: pop    r15
    0x255baad: pop    rbp
    0x255baae: ret
    0x255baaf: jmp    255bab1
    0x255bab1: mov    rbx,rax
    0x255bab4: lea    rdi,[rsp+0x20]
    0x255bab9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255babe: mov    rdi,rbx
    0x255bac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255b960";
}
// XP2 pending 0x255bad0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255bad0: push   rbp
    0x255bad1: push   rbx
    0x255bad2: push   rax
    0x255bad3: mov    rbx,rsi
    0x255bad6: cmp    QWORD PTR [rbx],0x0
    0x255bada: je     255bafb
    0x255badc: lea    rdi,[rip+0x941cd0]        # 2e9d7b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8083>
    0x255bae3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255bae8: mov    ebp,eax
    0x255baea: mov    rdi,QWORD PTR [rbx]
    0x255baed: mov    rax,QWORD PTR [rdi]
    0x255baf0: call   QWORD PTR [rax+0x18]
    0x255baf3: mov    ecx,eax
    0x255baf5: xor    eax,eax
    0x255baf7: cmp    ecx,ebp
    0x255baf9: je     255bb00
    0x255bafb: mov    eax,0x4
    0x255bb00: add    rsp,0x8
    0x255bb04: pop    rbx
    0x255bb05: pop    rbp
    0x255bb06: ret
    */
    throw "TODO: reconstruct 0x255bad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>
// XP2 pending 0x255bfc0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::RequirementFactory() {
    /* XP2 assembly
    0x255bfc0: push   rbx
    0x255bfc1: mov    rbx,rdi
    0x255bfc4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255bfc9: mov    rax,QWORD PTR [rip+0x15c22a8]        # 3b1e278 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>+0x8eda0>
    0x255bfd0: add    rax,0x10
    0x255bfd4: mov    QWORD PTR [rbx],rax
    0x255bfd7: pop    rbx
    0x255bfd8: ret
    */
    throw "TODO: reconstruct 0x255bfc0";
}
// XP2 pending 0x255c0b0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::~RequirementFactory() {
    /* XP2 assembly
    0x255c0b0: push   rbx
    0x255c0b1: mov    rbx,rdi
    0x255c0b4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255c0b9: mov    rdi,rbx
    0x255c0bc: pop    rbx
    0x255c0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255c0b0";
}
// XP2 pending 0x255c0d0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::GetTypeName() const {
    /* XP2 assembly
    0x255c0d0: lea    rax,[rip+0x941700]        # 2e9d7d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x80a7>
    0x255c0d7: ret
    */
    throw "TODO: reconstruct 0x255c0d0";
}
// XP2 pending 0x255c0e0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255c0e0: ret
    */
    throw "TODO: reconstruct 0x255c0e0";
}
// XP2 pending 0x255c0f0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255c0f0: push   r15
    0x255c0f2: push   r14
    0x255c0f4: push   rbx
    0x255c0f5: sub    rsp,0x20
    0x255c0f9: mov    r14,rdx
    0x255c0fc: mov    r15,rdi
    0x255c0ff: lea    rbx,[rsp+0x8]
    0x255c104: mov    rdi,rbx
    0x255c107: call   1f37250 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>::Allocator()@plt>
    0x255c10c: lea    rdi,[rsp+0x10]
    0x255c111: mov    rsi,rbx
    0x255c114: call   1f78ea0 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsBarbarian> std::__1::shared_ptr<GameEffects::Requirements::UnitIsBarbarian>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> const&)@plt>
    0x255c119: mov    rdi,QWORD PTR [rsp+0x10]
    0x255c11e: test   rdi,rdi
    0x255c121: je     255c14a
    0x255c123: mov    rsi,r14
    0x255c126: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255c12b: test   al,al
    0x255c12d: je     255c14a
    0x255c12f: mov    rax,QWORD PTR [rsp+0x10]
    0x255c134: mov    QWORD PTR [r15],rax
    0x255c137: mov    rax,QWORD PTR [rsp+0x18]
    0x255c13c: mov    QWORD PTR [r15+0x8],rax
    0x255c140: xorps  xmm0,xmm0
    0x255c143: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255c148: jmp    255c151
    0x255c14a: xorps  xmm0,xmm0
    0x255c14d: movups XMMWORD PTR [r15],xmm0
    0x255c151: lea    rdi,[rsp+0x10]
    0x255c156: call   1f2b680 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsBarbarian>::~shared_ptr()@plt>
    0x255c15b: lea    rdi,[rsp+0x8]
    0x255c160: call   1e6f7c0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>::~Allocator()@plt>
    0x255c165: mov    rax,r15
    0x255c168: add    rsp,0x20
    0x255c16c: pop    rbx
    0x255c16d: pop    r14
    0x255c16f: pop    r15
    0x255c171: ret
    0x255c172: mov    rbx,rax
    0x255c175: lea    rdi,[rsp+0x10]
    0x255c17a: call   1f2b680 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsBarbarian>::~shared_ptr()@plt>
    0x255c17f: jmp    255c184
    0x255c181: mov    rbx,rax
    0x255c184: lea    rdi,[rsp+0x8]
    0x255c189: call   1e6f7c0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>::~Allocator()@plt>
    0x255c18e: mov    rdi,rbx
    0x255c191: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255c0f0";
}
// XP2 pending 0x255c1a0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255c1a0: push   rbp
    0x255c1a1: push   r15
    0x255c1a3: push   r14
    0x255c1a5: push   r13
    0x255c1a7: push   r12
    0x255c1a9: push   rbx
    0x255c1aa: sub    rsp,0xc8
    0x255c1b1: mov    rbx,rsi
    0x255c1b4: lea    rdi,[rsp+0x20]
    0x255c1b9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255c1be: mov    rdi,QWORD PTR [rbx]
    0x255c1c1: mov    rax,QWORD PTR [rdi]
    0x255c1c4: call   QWORD PTR [rax+0x28]
    0x255c1c7: mov    r13,rax
    0x255c1ca: lea    rdi,[rsp+0x20]
    0x255c1cf: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255c1d4: mov    rbx,QWORD PTR [rax]
    0x255c1d7: mov    r14,QWORD PTR [rax+0x8]
    0x255c1db: cmp    rbx,r14
    0x255c1de: je     255c2c2
    0x255c1e4: mov    rax,r13
    0x255c1e7: add    rax,0x10
    0x255c1eb: mov    QWORD PTR [rsp+0x18],rax
    0x255c1f0: mov    DWORD PTR [rsp+0x4],0x0
    0x255c1f8: lea    r12,[rsp+0x10]
    0x255c1fd: nop    DWORD PTR [rax]
    0x255c200: mov    rdi,rbx
    0x255c203: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255c208: test   al,al
    0x255c20a: je     255c2b0
    0x255c210: mov    rax,r13
    0x255c213: mov    r13,QWORD PTR [rax]
    0x255c216: mov    r15,rax
    0x255c219: mov    rbp,QWORD PTR [rax+0x8]
    0x255c21d: mov    QWORD PTR [rsp+0x10],rbx
    0x255c222: cmp    r13,rbp
    0x255c225: je     255c248
    0x255c227: nop    WORD PTR [rax+rax*1+0x0]
    0x255c230: mov    rdi,r12
    0x255c233: mov    rsi,r13
    0x255c236: call   1f935e0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255c23b: test   al,al
    0x255c23d: jne    255c248
    0x255c23f: add    r13,0x78
    0x255c243: cmp    rbp,r13
    0x255c246: jne    255c230
    0x255c248: mov    rax,r15
    0x255c24b: mov    r15,QWORD PTR [rax+0x8]
    0x255c24f: cmp    r13,r15
    0x255c252: mov    r13,rax
    0x255c255: jne    255c2b0
    0x255c257: mov    rdi,rbx
    0x255c25a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255c25f: mov    QWORD PTR [rsp+0x10],rax
    0x255c264: mov    rdi,rbx
    0x255c267: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255c26c: mov    QWORD PTR [rsp+0x8],rax
    0x255c271: cmp    r15,QWORD PTR [r13+0x10]
    0x255c275: jae    255c293
    0x255c277: mov    rdi,QWORD PTR [rsp+0x18]
    0x255c27c: mov    rsi,r15
    0x255c27f: mov    rdx,r12
    0x255c282: lea    rcx,[rsp+0x8]
    0x255c287: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255c28c: add    QWORD PTR [r13+0x8],0x78
    0x255c291: jmp    255c2a3
    0x255c293: mov    rdi,r13
    0x255c296: mov    rsi,r12
    0x255c299: lea    rdx,[rsp+0x8]
    0x255c29e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255c2a3: mov    al,0x1
    0x255c2a5: mov    DWORD PTR [rsp+0x4],eax
    0x255c2a9: nop    DWORD PTR [rax+0x0]
    0x255c2b0: add    rbx,0xd0
    0x255c2b7: cmp    rbx,r14
    0x255c2ba: jne    255c200
    0x255c2c0: jmp    255c2ca
    0x255c2c2: mov    DWORD PTR [rsp+0x4],0x0
    0x255c2ca: mov    ebx,DWORD PTR [rsp+0x4]
    0x255c2ce: and    bl,0x1
    0x255c2d1: lea    rdi,[rsp+0x20]
    0x255c2d6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255c2db: mov    eax,ebx
    0x255c2dd: add    rsp,0xc8
    0x255c2e4: pop    rbx
    0x255c2e5: pop    r12
    0x255c2e7: pop    r13
    0x255c2e9: pop    r14
    0x255c2eb: pop    r15
    0x255c2ed: pop    rbp
    0x255c2ee: ret
    0x255c2ef: jmp    255c2f1
    0x255c2f1: mov    rbx,rax
    0x255c2f4: lea    rdi,[rsp+0x20]
    0x255c2f9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255c2fe: mov    rdi,rbx
    0x255c301: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255c1a0";
}
// XP2 pending 0x255c310
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255c310: push   rbp
    0x255c311: push   rbx
    0x255c312: push   rax
    0x255c313: mov    rbx,rsi
    0x255c316: cmp    QWORD PTR [rbx],0x0
    0x255c31a: je     255c33b
    0x255c31c: lea    rdi,[rip+0x9414b4]        # 2e9d7d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x80a7>
    0x255c323: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255c328: mov    ebp,eax
    0x255c32a: mov    rdi,QWORD PTR [rbx]
    0x255c32d: mov    rax,QWORD PTR [rdi]
    0x255c330: call   QWORD PTR [rax+0x18]
    0x255c333: mov    ecx,eax
    0x255c335: xor    eax,eax
    0x255c337: cmp    ecx,ebp
    0x255c339: je     255c340
    0x255c33b: mov    eax,0x4
    0x255c340: add    rsp,0x8
    0x255c344: pop    rbx
    0x255c345: pop    rbp
    0x255c346: ret
    */
    throw "TODO: reconstruct 0x255c310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>
// XP2 pending 0x255c7a0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::RequirementFactory() {
    /* XP2 assembly
    0x255c7a0: push   rbx
    0x255c7a1: mov    rbx,rdi
    0x255c7a4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255c7a9: mov    rax,QWORD PTR [rip+0x15c2530]        # 3b1ece0 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>+0x8f758>
    0x255c7b0: add    rax,0x10
    0x255c7b4: mov    QWORD PTR [rbx],rax
    0x255c7b7: pop    rbx
    0x255c7b8: ret
    */
    throw "TODO: reconstruct 0x255c7a0";
}
// XP2 pending 0x255c890
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::~RequirementFactory() {
    /* XP2 assembly
    0x255c890: push   rbx
    0x255c891: mov    rbx,rdi
    0x255c894: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255c899: mov    rdi,rbx
    0x255c89c: pop    rbx
    0x255c89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255c890";
}
// XP2 pending 0x255c8b0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::GetTypeName() const {
    /* XP2 assembly
    0x255c8b0: lea    rax,[rip+0x940f3e]        # 2e9d7f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x80c5>
    0x255c8b7: ret
    */
    throw "TODO: reconstruct 0x255c8b0";
}
// XP2 pending 0x255c8c0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255c8c0: ret
    */
    throw "TODO: reconstruct 0x255c8c0";
}
// XP2 pending 0x255c8d0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255c8d0: push   r15
    0x255c8d2: push   r14
    0x255c8d4: push   rbx
    0x255c8d5: sub    rsp,0x20
    0x255c8d9: mov    r14,rdx
    0x255c8dc: mov    r15,rdi
    0x255c8df: lea    rbx,[rsp+0x8]
    0x255c8e4: mov    rdi,rbx
    0x255c8e7: call   1f4c360 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>::Allocator()@plt>
    0x255c8ec: lea    rdi,[rsp+0x10]
    0x255c8f1: mov    rsi,rbx
    0x255c8f4: call   1e59c50 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsCombat> std::__1::shared_ptr<GameEffects::Requirements::UnitIsCombat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> const&)@plt>
    0x255c8f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x255c8fe: test   rdi,rdi
    0x255c901: je     255c92a
    0x255c903: mov    rsi,r14
    0x255c906: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255c90b: test   al,al
    0x255c90d: je     255c92a
    0x255c90f: mov    rax,QWORD PTR [rsp+0x10]
    0x255c914: mov    QWORD PTR [r15],rax
    0x255c917: mov    rax,QWORD PTR [rsp+0x18]
    0x255c91c: mov    QWORD PTR [r15+0x8],rax
    0x255c920: xorps  xmm0,xmm0
    0x255c923: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255c928: jmp    255c931
    0x255c92a: xorps  xmm0,xmm0
    0x255c92d: movups XMMWORD PTR [r15],xmm0
    0x255c931: lea    rdi,[rsp+0x10]
    0x255c936: call   1f139c0 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsCombat>::~shared_ptr()@plt>
    0x255c93b: lea    rdi,[rsp+0x8]
    0x255c940: call   1e27c80 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>::~Allocator()@plt>
    0x255c945: mov    rax,r15
    0x255c948: add    rsp,0x20
    0x255c94c: pop    rbx
    0x255c94d: pop    r14
    0x255c94f: pop    r15
    0x255c951: ret
    0x255c952: mov    rbx,rax
    0x255c955: lea    rdi,[rsp+0x10]
    0x255c95a: call   1f139c0 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsCombat>::~shared_ptr()@plt>
    0x255c95f: jmp    255c964
    0x255c961: mov    rbx,rax
    0x255c964: lea    rdi,[rsp+0x8]
    0x255c969: call   1e27c80 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>::~Allocator()@plt>
    0x255c96e: mov    rdi,rbx
    0x255c971: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255c8d0";
}
// XP2 pending 0x255c980
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255c980: push   rbp
    0x255c981: push   r15
    0x255c983: push   r14
    0x255c985: push   r13
    0x255c987: push   r12
    0x255c989: push   rbx
    0x255c98a: sub    rsp,0xc8
    0x255c991: mov    rbx,rsi
    0x255c994: lea    rdi,[rsp+0x20]
    0x255c999: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255c99e: mov    rdi,QWORD PTR [rbx]
    0x255c9a1: mov    rax,QWORD PTR [rdi]
    0x255c9a4: call   QWORD PTR [rax+0x28]
    0x255c9a7: mov    r13,rax
    0x255c9aa: lea    rdi,[rsp+0x20]
    0x255c9af: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255c9b4: mov    rbx,QWORD PTR [rax]
    0x255c9b7: mov    r14,QWORD PTR [rax+0x8]
    0x255c9bb: cmp    rbx,r14
    0x255c9be: je     255caa2
    0x255c9c4: mov    rax,r13
    0x255c9c7: add    rax,0x10
    0x255c9cb: mov    QWORD PTR [rsp+0x18],rax
    0x255c9d0: mov    DWORD PTR [rsp+0x4],0x0
    0x255c9d8: lea    r12,[rsp+0x10]
    0x255c9dd: nop    DWORD PTR [rax]
    0x255c9e0: mov    rdi,rbx
    0x255c9e3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255c9e8: test   al,al
    0x255c9ea: je     255ca90
    0x255c9f0: mov    rax,r13
    0x255c9f3: mov    r13,QWORD PTR [rax]
    0x255c9f6: mov    r15,rax
    0x255c9f9: mov    rbp,QWORD PTR [rax+0x8]
    0x255c9fd: mov    QWORD PTR [rsp+0x10],rbx
    0x255ca02: cmp    r13,rbp
    0x255ca05: je     255ca28
    0x255ca07: nop    WORD PTR [rax+rax*1+0x0]
    0x255ca10: mov    rdi,r12
    0x255ca13: mov    rsi,r13
    0x255ca16: call   1f43d00 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255ca1b: test   al,al
    0x255ca1d: jne    255ca28
    0x255ca1f: add    r13,0x78
    0x255ca23: cmp    rbp,r13
    0x255ca26: jne    255ca10
    0x255ca28: mov    rax,r15
    0x255ca2b: mov    r15,QWORD PTR [rax+0x8]
    0x255ca2f: cmp    r13,r15
    0x255ca32: mov    r13,rax
    0x255ca35: jne    255ca90
    0x255ca37: mov    rdi,rbx
    0x255ca3a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255ca3f: mov    QWORD PTR [rsp+0x10],rax
    0x255ca44: mov    rdi,rbx
    0x255ca47: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255ca4c: mov    QWORD PTR [rsp+0x8],rax
    0x255ca51: cmp    r15,QWORD PTR [r13+0x10]
    0x255ca55: jae    255ca73
    0x255ca57: mov    rdi,QWORD PTR [rsp+0x18]
    0x255ca5c: mov    rsi,r15
    0x255ca5f: mov    rdx,r12
    0x255ca62: lea    rcx,[rsp+0x8]
    0x255ca67: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255ca6c: add    QWORD PTR [r13+0x8],0x78
    0x255ca71: jmp    255ca83
    0x255ca73: mov    rdi,r13
    0x255ca76: mov    rsi,r12
    0x255ca79: lea    rdx,[rsp+0x8]
    0x255ca7e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255ca83: mov    al,0x1
    0x255ca85: mov    DWORD PTR [rsp+0x4],eax
    0x255ca89: nop    DWORD PTR [rax+0x0]
    0x255ca90: add    rbx,0xd0
    0x255ca97: cmp    rbx,r14
    0x255ca9a: jne    255c9e0
    0x255caa0: jmp    255caaa
    0x255caa2: mov    DWORD PTR [rsp+0x4],0x0
    0x255caaa: mov    ebx,DWORD PTR [rsp+0x4]
    0x255caae: and    bl,0x1
    0x255cab1: lea    rdi,[rsp+0x20]
    0x255cab6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255cabb: mov    eax,ebx
    0x255cabd: add    rsp,0xc8
    0x255cac4: pop    rbx
    0x255cac5: pop    r12
    0x255cac7: pop    r13
    0x255cac9: pop    r14
    0x255cacb: pop    r15
    0x255cacd: pop    rbp
    0x255cace: ret
    0x255cacf: jmp    255cad1
    0x255cad1: mov    rbx,rax
    0x255cad4: lea    rdi,[rsp+0x20]
    0x255cad9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255cade: mov    rdi,rbx
    0x255cae1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255c980";
}
// XP2 pending 0x255caf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsCombat>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255caf0: push   rbp
    0x255caf1: push   rbx
    0x255caf2: push   rax
    0x255caf3: mov    rbx,rsi
    0x255caf6: cmp    QWORD PTR [rbx],0x0
    0x255cafa: je     255cb1b
    0x255cafc: lea    rdi,[rip+0x940cf2]        # 2e9d7f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x80c5>
    0x255cb03: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255cb08: mov    ebp,eax
    0x255cb0a: mov    rdi,QWORD PTR [rbx]
    0x255cb0d: mov    rax,QWORD PTR [rdi]
    0x255cb10: call   QWORD PTR [rax+0x18]
    0x255cb13: mov    ecx,eax
    0x255cb15: xor    eax,eax
    0x255cb17: cmp    ecx,ebp
    0x255cb19: je     255cb20
    0x255cb1b: mov    eax,0x4
    0x255cb20: add    rsp,0x8
    0x255cb24: pop    rbx
    0x255cb25: pop    rbp
    0x255cb26: ret
    */
    throw "TODO: reconstruct 0x255caf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>
// XP2 pending 0x2634030
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::RequirementFactory() {
    /* XP2 assembly
    0x2634030: push   rbx
    0x2634031: mov    rbx,rdi
    0x2634034: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2634039: mov    rax,QWORD PTR [rip+0x14e2f10]        # 3b16f50 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>+0x6e448>
    0x2634040: add    rax,0x10
    0x2634044: mov    QWORD PTR [rbx],rax
    0x2634047: pop    rbx
    0x2634048: ret
    */
    throw "TODO: reconstruct 0x2634030";
}
// XP2 pending 0x2634120
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::~RequirementFactory() {
    /* XP2 assembly
    0x2634120: push   rbx
    0x2634121: mov    rbx,rdi
    0x2634124: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2634129: mov    rdi,rbx
    0x263412c: pop    rbx
    0x263412d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2634120";
}
// XP2 pending 0x2634140
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::GetTypeName() const {
    /* XP2 assembly
    0x2634140: lea    rax,[rip+0x871592]        # 2ea56d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xffa9>
    0x2634147: ret
    */
    throw "TODO: reconstruct 0x2634140";
}
// XP2 pending 0x2634150
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2634150: ret
    */
    throw "TODO: reconstruct 0x2634150";
}
// XP2 pending 0x2634160
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2634160: push   r15
    0x2634162: push   r14
    0x2634164: push   rbx
    0x2634165: sub    rsp,0x20
    0x2634169: mov    r14,rdx
    0x263416c: mov    r15,rdi
    0x263416f: lea    rbx,[rsp+0x8]
    0x2634174: mov    rdi,rbx
    0x2634177: call   1ebcc20 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>::Allocator()@plt>
    0x263417c: lea    rdi,[rsp+0x10]
    0x2634181: mov    rsi,rbx
    0x2634184: call   1e20fa0 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsLevied> std::__1::shared_ptr<GameEffects::Requirements::UnitIsLevied>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> const&)@plt>
    0x2634189: mov    rdi,QWORD PTR [rsp+0x10]
    0x263418e: test   rdi,rdi
    0x2634191: je     26341ba
    0x2634193: mov    rsi,r14
    0x2634196: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x263419b: test   al,al
    0x263419d: je     26341ba
    0x263419f: mov    rax,QWORD PTR [rsp+0x10]
    0x26341a4: mov    QWORD PTR [r15],rax
    0x26341a7: mov    rax,QWORD PTR [rsp+0x18]
    0x26341ac: mov    QWORD PTR [r15+0x8],rax
    0x26341b0: xorps  xmm0,xmm0
    0x26341b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26341b8: jmp    26341c1
    0x26341ba: xorps  xmm0,xmm0
    0x26341bd: movups XMMWORD PTR [r15],xmm0
    0x26341c1: lea    rdi,[rsp+0x10]
    0x26341c6: call   1f1cc30 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsLevied>::~shared_ptr()@plt>
    0x26341cb: lea    rdi,[rsp+0x8]
    0x26341d0: call   1ebdc70 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>::~Allocator()@plt>
    0x26341d5: mov    rax,r15
    0x26341d8: add    rsp,0x20
    0x26341dc: pop    rbx
    0x26341dd: pop    r14
    0x26341df: pop    r15
    0x26341e1: ret
    0x26341e2: mov    rbx,rax
    0x26341e5: lea    rdi,[rsp+0x10]
    0x26341ea: call   1f1cc30 <std::__1::shared_ptr<GameEffects::Requirements::UnitIsLevied>::~shared_ptr()@plt>
    0x26341ef: jmp    26341f4
    0x26341f1: mov    rbx,rax
    0x26341f4: lea    rdi,[rsp+0x8]
    0x26341f9: call   1ebdc70 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>::~Allocator()@plt>
    0x26341fe: mov    rdi,rbx
    0x2634201: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2634160";
}
// XP2 pending 0x2634210
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2634210: push   rbp
    0x2634211: push   r15
    0x2634213: push   r14
    0x2634215: push   r13
    0x2634217: push   r12
    0x2634219: push   rbx
    0x263421a: sub    rsp,0xc8
    0x2634221: mov    rbx,rsi
    0x2634224: lea    rdi,[rsp+0x20]
    0x2634229: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x263422e: mov    rdi,QWORD PTR [rbx]
    0x2634231: mov    rax,QWORD PTR [rdi]
    0x2634234: call   QWORD PTR [rax+0x28]
    0x2634237: mov    r13,rax
    0x263423a: lea    rdi,[rsp+0x20]
    0x263423f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2634244: mov    rbx,QWORD PTR [rax]
    0x2634247: mov    r14,QWORD PTR [rax+0x8]
    0x263424b: cmp    rbx,r14
    0x263424e: je     2634332
    0x2634254: mov    rax,r13
    0x2634257: add    rax,0x10
    0x263425b: mov    QWORD PTR [rsp+0x18],rax
    0x2634260: mov    DWORD PTR [rsp+0x4],0x0
    0x2634268: lea    r12,[rsp+0x10]
    0x263426d: nop    DWORD PTR [rax]
    0x2634270: mov    rdi,rbx
    0x2634273: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2634278: test   al,al
    0x263427a: je     2634320
    0x2634280: mov    rax,r13
    0x2634283: mov    r13,QWORD PTR [rax]
    0x2634286: mov    r15,rax
    0x2634289: mov    rbp,QWORD PTR [rax+0x8]
    0x263428d: mov    QWORD PTR [rsp+0x10],rbx
    0x2634292: cmp    r13,rbp
    0x2634295: je     26342b8
    0x2634297: nop    WORD PTR [rax+rax*1+0x0]
    0x26342a0: mov    rdi,r12
    0x26342a3: mov    rsi,r13
    0x26342a6: call   1f78670 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x26342ab: test   al,al
    0x26342ad: jne    26342b8
    0x26342af: add    r13,0x78
    0x26342b3: cmp    rbp,r13
    0x26342b6: jne    26342a0
    0x26342b8: mov    rax,r15
    0x26342bb: mov    r15,QWORD PTR [rax+0x8]
    0x26342bf: cmp    r13,r15
    0x26342c2: mov    r13,rax
    0x26342c5: jne    2634320
    0x26342c7: mov    rdi,rbx
    0x26342ca: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x26342cf: mov    QWORD PTR [rsp+0x10],rax
    0x26342d4: mov    rdi,rbx
    0x26342d7: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x26342dc: mov    QWORD PTR [rsp+0x8],rax
    0x26342e1: cmp    r15,QWORD PTR [r13+0x10]
    0x26342e5: jae    2634303
    0x26342e7: mov    rdi,QWORD PTR [rsp+0x18]
    0x26342ec: mov    rsi,r15
    0x26342ef: mov    rdx,r12
    0x26342f2: lea    rcx,[rsp+0x8]
    0x26342f7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x26342fc: add    QWORD PTR [r13+0x8],0x78
    0x2634301: jmp    2634313
    0x2634303: mov    rdi,r13
    0x2634306: mov    rsi,r12
    0x2634309: lea    rdx,[rsp+0x8]
    0x263430e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2634313: mov    al,0x1
    0x2634315: mov    DWORD PTR [rsp+0x4],eax
    0x2634319: nop    DWORD PTR [rax+0x0]
    0x2634320: add    rbx,0xd0
    0x2634327: cmp    rbx,r14
    0x263432a: jne    2634270
    0x2634330: jmp    263433a
    0x2634332: mov    DWORD PTR [rsp+0x4],0x0
    0x263433a: mov    ebx,DWORD PTR [rsp+0x4]
    0x263433e: and    bl,0x1
    0x2634341: lea    rdi,[rsp+0x20]
    0x2634346: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x263434b: mov    eax,ebx
    0x263434d: add    rsp,0xc8
    0x2634354: pop    rbx
    0x2634355: pop    r12
    0x2634357: pop    r13
    0x2634359: pop    r14
    0x263435b: pop    r15
    0x263435d: pop    rbp
    0x263435e: ret
    0x263435f: jmp    2634361
    0x2634361: mov    rbx,rax
    0x2634364: lea    rdi,[rsp+0x20]
    0x2634369: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x263436e: mov    rdi,rbx
    0x2634371: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2634210";
}
// XP2 pending 0x2634380
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsLevied>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2634380: push   rbp
    0x2634381: push   rbx
    0x2634382: push   rax
    0x2634383: mov    rbx,rsi
    0x2634386: cmp    QWORD PTR [rbx],0x0
    0x263438a: je     26343ab
    0x263438c: lea    rdi,[rip+0x871346]        # 2ea56d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xffa9>
    0x2634393: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2634398: mov    ebp,eax
    0x263439a: mov    rdi,QWORD PTR [rbx]
    0x263439d: mov    rax,QWORD PTR [rdi]
    0x26343a0: call   QWORD PTR [rax+0x18]
    0x26343a3: mov    ecx,eax
    0x26343a5: xor    eax,eax
    0x26343a7: cmp    ecx,ebp
    0x26343a9: je     26343b0
    0x26343ab: mov    eax,0x4
    0x26343b0: add    rsp,0x8
    0x26343b4: pop    rbx
    0x26343b5: pop    rbp
    0x26343b6: ret
    */
    throw "TODO: reconstruct 0x2634380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>
// XP2 pending 0x255cf80
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::RequirementFactory() {
    /* XP2 assembly
    0x255cf80: push   rbx
    0x255cf81: mov    rbx,rdi
    0x255cf84: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255cf89: mov    rax,QWORD PTR [rip+0x15b87e0]        # 3b15770 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>+0x86138>
    0x255cf90: add    rax,0x10
    0x255cf94: mov    QWORD PTR [rbx],rax
    0x255cf97: pop    rbx
    0x255cf98: ret
    */
    throw "TODO: reconstruct 0x255cf80";
}
// XP2 pending 0x255d070
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::~RequirementFactory() {
    /* XP2 assembly
    0x255d070: push   rbx
    0x255d071: mov    rbx,rdi
    0x255d074: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255d079: mov    rdi,rbx
    0x255d07c: pop    rbx
    0x255d07d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255d070";
}
// XP2 pending 0x255d090
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::GetTypeName() const {
    /* XP2 assembly
    0x255d090: lea    rax,[rip+0x940779]        # 2e9d810 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x80e0>
    0x255d097: ret
    */
    throw "TODO: reconstruct 0x255d090";
}
// XP2 pending 0x255d0a0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255d0a0: ret
    */
    throw "TODO: reconstruct 0x255d0a0";
}
// XP2 pending 0x255d0b0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255d0b0: push   r15
    0x255d0b2: push   r14
    0x255d0b4: push   rbx
    0x255d0b5: sub    rsp,0x20
    0x255d0b9: mov    r14,rdx
    0x255d0bc: mov    r15,rdi
    0x255d0bf: lea    rbx,[rsp+0x8]
    0x255d0c4: mov    rdi,rbx
    0x255d0c7: call   1f7c4f0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>::Allocator()@plt>
    0x255d0cc: lea    rdi,[rsp+0x10]
    0x255d0d1: mov    rsi,rbx
    0x255d0d4: call   1f067b0 <std::__1::shared_ptr<GameEffects::Requirements::UnitNearReligiousCity> std::__1::shared_ptr<GameEffects::Requirements::UnitNearReligiousCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> const&)@plt>
    0x255d0d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x255d0de: test   rdi,rdi
    0x255d0e1: je     255d10a
    0x255d0e3: mov    rsi,r14
    0x255d0e6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255d0eb: test   al,al
    0x255d0ed: je     255d10a
    0x255d0ef: mov    rax,QWORD PTR [rsp+0x10]
    0x255d0f4: mov    QWORD PTR [r15],rax
    0x255d0f7: mov    rax,QWORD PTR [rsp+0x18]
    0x255d0fc: mov    QWORD PTR [r15+0x8],rax
    0x255d100: xorps  xmm0,xmm0
    0x255d103: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255d108: jmp    255d111
    0x255d10a: xorps  xmm0,xmm0
    0x255d10d: movups XMMWORD PTR [r15],xmm0
    0x255d111: lea    rdi,[rsp+0x10]
    0x255d116: call   1ed38e0 <std::__1::shared_ptr<GameEffects::Requirements::UnitNearReligiousCity>::~shared_ptr()@plt>
    0x255d11b: lea    rdi,[rsp+0x8]
    0x255d120: call   1ef7980 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>::~Allocator()@plt>
    0x255d125: mov    rax,r15
    0x255d128: add    rsp,0x20
    0x255d12c: pop    rbx
    0x255d12d: pop    r14
    0x255d12f: pop    r15
    0x255d131: ret
    0x255d132: mov    rbx,rax
    0x255d135: lea    rdi,[rsp+0x10]
    0x255d13a: call   1ed38e0 <std::__1::shared_ptr<GameEffects::Requirements::UnitNearReligiousCity>::~shared_ptr()@plt>
    0x255d13f: jmp    255d144
    0x255d141: mov    rbx,rax
    0x255d144: lea    rdi,[rsp+0x8]
    0x255d149: call   1ef7980 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>::~Allocator()@plt>
    0x255d14e: mov    rdi,rbx
    0x255d151: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255d0b0";
}
// XP2 pending 0x255d160
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255d160: push   rbp
    0x255d161: push   r15
    0x255d163: push   r14
    0x255d165: push   r13
    0x255d167: push   r12
    0x255d169: push   rbx
    0x255d16a: sub    rsp,0xc8
    0x255d171: mov    rbx,rsi
    0x255d174: lea    rdi,[rsp+0x20]
    0x255d179: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255d17e: mov    rdi,QWORD PTR [rbx]
    0x255d181: mov    rax,QWORD PTR [rdi]
    0x255d184: call   QWORD PTR [rax+0x28]
    0x255d187: mov    r13,rax
    0x255d18a: lea    rdi,[rsp+0x20]
    0x255d18f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255d194: mov    rbx,QWORD PTR [rax]
    0x255d197: mov    r14,QWORD PTR [rax+0x8]
    0x255d19b: cmp    rbx,r14
    0x255d19e: je     255d282
    0x255d1a4: mov    rax,r13
    0x255d1a7: add    rax,0x10
    0x255d1ab: mov    QWORD PTR [rsp+0x18],rax
    0x255d1b0: mov    DWORD PTR [rsp+0x4],0x0
    0x255d1b8: lea    r12,[rsp+0x10]
    0x255d1bd: nop    DWORD PTR [rax]
    0x255d1c0: mov    rdi,rbx
    0x255d1c3: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255d1c8: test   al,al
    0x255d1ca: je     255d270
    0x255d1d0: mov    rax,r13
    0x255d1d3: mov    r13,QWORD PTR [rax]
    0x255d1d6: mov    r15,rax
    0x255d1d9: mov    rbp,QWORD PTR [rax+0x8]
    0x255d1dd: mov    QWORD PTR [rsp+0x10],rbx
    0x255d1e2: cmp    r13,rbp
    0x255d1e5: je     255d208
    0x255d1e7: nop    WORD PTR [rax+rax*1+0x0]
    0x255d1f0: mov    rdi,r12
    0x255d1f3: mov    rsi,r13
    0x255d1f6: call   1e139c0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255d1fb: test   al,al
    0x255d1fd: jne    255d208
    0x255d1ff: add    r13,0x78
    0x255d203: cmp    rbp,r13
    0x255d206: jne    255d1f0
    0x255d208: mov    rax,r15
    0x255d20b: mov    r15,QWORD PTR [rax+0x8]
    0x255d20f: cmp    r13,r15
    0x255d212: mov    r13,rax
    0x255d215: jne    255d270
    0x255d217: mov    rdi,rbx
    0x255d21a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255d21f: mov    QWORD PTR [rsp+0x10],rax
    0x255d224: mov    rdi,rbx
    0x255d227: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255d22c: mov    QWORD PTR [rsp+0x8],rax
    0x255d231: cmp    r15,QWORD PTR [r13+0x10]
    0x255d235: jae    255d253
    0x255d237: mov    rdi,QWORD PTR [rsp+0x18]
    0x255d23c: mov    rsi,r15
    0x255d23f: mov    rdx,r12
    0x255d242: lea    rcx,[rsp+0x8]
    0x255d247: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255d24c: add    QWORD PTR [r13+0x8],0x78
    0x255d251: jmp    255d263
    0x255d253: mov    rdi,r13
    0x255d256: mov    rsi,r12
    0x255d259: lea    rdx,[rsp+0x8]
    0x255d25e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255d263: mov    al,0x1
    0x255d265: mov    DWORD PTR [rsp+0x4],eax
    0x255d269: nop    DWORD PTR [rax+0x0]
    0x255d270: add    rbx,0xd0
    0x255d277: cmp    rbx,r14
    0x255d27a: jne    255d1c0
    0x255d280: jmp    255d28a
    0x255d282: mov    DWORD PTR [rsp+0x4],0x0
    0x255d28a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255d28e: and    bl,0x1
    0x255d291: lea    rdi,[rsp+0x20]
    0x255d296: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255d29b: mov    eax,ebx
    0x255d29d: add    rsp,0xc8
    0x255d2a4: pop    rbx
    0x255d2a5: pop    r12
    0x255d2a7: pop    r13
    0x255d2a9: pop    r14
    0x255d2ab: pop    r15
    0x255d2ad: pop    rbp
    0x255d2ae: ret
    0x255d2af: jmp    255d2b1
    0x255d2b1: mov    rbx,rax
    0x255d2b4: lea    rdi,[rsp+0x20]
    0x255d2b9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255d2be: mov    rdi,rbx
    0x255d2c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255d160";
}
// XP2 pending 0x255d2d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitNearReligiousCity>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255d2d0: push   rbp
    0x255d2d1: push   rbx
    0x255d2d2: push   rax
    0x255d2d3: mov    rbx,rsi
    0x255d2d6: cmp    QWORD PTR [rbx],0x0
    0x255d2da: je     255d2fb
    0x255d2dc: lea    rdi,[rip+0x94052d]        # 2e9d810 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x80e0>
    0x255d2e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255d2e8: mov    ebp,eax
    0x255d2ea: mov    rdi,QWORD PTR [rbx]
    0x255d2ed: mov    rax,QWORD PTR [rdi]
    0x255d2f0: call   QWORD PTR [rax+0x18]
    0x255d2f3: mov    ecx,eax
    0x255d2f5: xor    eax,eax
    0x255d2f7: cmp    ecx,ebp
    0x255d2f9: je     255d300
    0x255d2fb: mov    eax,0x4
    0x255d300: add    rsp,0x8
    0x255d304: pop    rbx
    0x255d305: pop    rbp
    0x255d306: ret
    */
    throw "TODO: reconstruct 0x255d2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>
// XP2 pending 0x255d7e0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::RequirementFactory() {
    /* XP2 assembly
    0x255d7e0: push   rbx
    0x255d7e1: mov    rbx,rdi
    0x255d7e4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255d7e9: mov    rax,QWORD PTR [rip+0x15c1ba0]        # 3b1f390 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>+0x8fca8>
    0x255d7f0: add    rax,0x10
    0x255d7f4: mov    QWORD PTR [rbx],rax
    0x255d7f7: pop    rbx
    0x255d7f8: ret
    */
    throw "TODO: reconstruct 0x255d7e0";
}
// XP2 pending 0x255d8d0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::~RequirementFactory() {
    /* XP2 assembly
    0x255d8d0: push   rbx
    0x255d8d1: mov    rbx,rdi
    0x255d8d4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255d8d9: mov    rdi,rbx
    0x255d8dc: pop    rbx
    0x255d8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255d8d0";
}
// XP2 pending 0x255d8f0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::GetTypeName() const {
    /* XP2 assembly
    0x255d8f0: lea    rax,[rip+0x93ff46]        # 2e9d83d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x810d>
    0x255d8f7: ret
    */
    throw "TODO: reconstruct 0x255d8f0";
}
// XP2 pending 0x255d900
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255d900: ret
    */
    throw "TODO: reconstruct 0x255d900";
}
// XP2 pending 0x255d910
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255d910: push   r15
    0x255d912: push   r14
    0x255d914: push   rbx
    0x255d915: sub    rsp,0x20
    0x255d919: mov    r14,rdx
    0x255d91c: mov    r15,rdi
    0x255d91f: lea    rbx,[rsp+0x8]
    0x255d924: mov    rdi,rbx
    0x255d927: call   1f76800 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>::Allocator()@plt>
    0x255d92c: lea    rdi,[rsp+0x10]
    0x255d931: mov    rsi,rbx
    0x255d934: call   1f8eeb0 <std::__1::shared_ptr<GameEffects::Requirements::UnitOnCoast> std::__1::shared_ptr<GameEffects::Requirements::UnitOnCoast>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> const&)@plt>
    0x255d939: mov    rdi,QWORD PTR [rsp+0x10]
    0x255d93e: test   rdi,rdi
    0x255d941: je     255d96a
    0x255d943: mov    rsi,r14
    0x255d946: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255d94b: test   al,al
    0x255d94d: je     255d96a
    0x255d94f: mov    rax,QWORD PTR [rsp+0x10]
    0x255d954: mov    QWORD PTR [r15],rax
    0x255d957: mov    rax,QWORD PTR [rsp+0x18]
    0x255d95c: mov    QWORD PTR [r15+0x8],rax
    0x255d960: xorps  xmm0,xmm0
    0x255d963: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255d968: jmp    255d971
    0x255d96a: xorps  xmm0,xmm0
    0x255d96d: movups XMMWORD PTR [r15],xmm0
    0x255d971: lea    rdi,[rsp+0x10]
    0x255d976: call   1e7cfd0 <std::__1::shared_ptr<GameEffects::Requirements::UnitOnCoast>::~shared_ptr()@plt>
    0x255d97b: lea    rdi,[rsp+0x8]
    0x255d980: call   1f9ff90 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>::~Allocator()@plt>
    0x255d985: mov    rax,r15
    0x255d988: add    rsp,0x20
    0x255d98c: pop    rbx
    0x255d98d: pop    r14
    0x255d98f: pop    r15
    0x255d991: ret
    0x255d992: mov    rbx,rax
    0x255d995: lea    rdi,[rsp+0x10]
    0x255d99a: call   1e7cfd0 <std::__1::shared_ptr<GameEffects::Requirements::UnitOnCoast>::~shared_ptr()@plt>
    0x255d99f: jmp    255d9a4
    0x255d9a1: mov    rbx,rax
    0x255d9a4: lea    rdi,[rsp+0x8]
    0x255d9a9: call   1f9ff90 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>::~Allocator()@plt>
    0x255d9ae: mov    rdi,rbx
    0x255d9b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255d910";
}
// XP2 pending 0x255d9c0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255d9c0: push   rbp
    0x255d9c1: push   r15
    0x255d9c3: push   r14
    0x255d9c5: push   r13
    0x255d9c7: push   r12
    0x255d9c9: push   rbx
    0x255d9ca: sub    rsp,0xc8
    0x255d9d1: mov    rbx,rsi
    0x255d9d4: lea    rdi,[rsp+0x20]
    0x255d9d9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255d9de: mov    rdi,QWORD PTR [rbx]
    0x255d9e1: mov    rax,QWORD PTR [rdi]
    0x255d9e4: call   QWORD PTR [rax+0x28]
    0x255d9e7: mov    r13,rax
    0x255d9ea: lea    rdi,[rsp+0x20]
    0x255d9ef: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255d9f4: mov    rbx,QWORD PTR [rax]
    0x255d9f7: mov    r14,QWORD PTR [rax+0x8]
    0x255d9fb: cmp    rbx,r14
    0x255d9fe: je     255dae2
    0x255da04: mov    rax,r13
    0x255da07: add    rax,0x10
    0x255da0b: mov    QWORD PTR [rsp+0x18],rax
    0x255da10: mov    DWORD PTR [rsp+0x4],0x0
    0x255da18: lea    r12,[rsp+0x10]
    0x255da1d: nop    DWORD PTR [rax]
    0x255da20: mov    rdi,rbx
    0x255da23: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255da28: test   al,al
    0x255da2a: je     255dad0
    0x255da30: mov    rax,r13
    0x255da33: mov    r13,QWORD PTR [rax]
    0x255da36: mov    r15,rax
    0x255da39: mov    rbp,QWORD PTR [rax+0x8]
    0x255da3d: mov    QWORD PTR [rsp+0x10],rbx
    0x255da42: cmp    r13,rbp
    0x255da45: je     255da68
    0x255da47: nop    WORD PTR [rax+rax*1+0x0]
    0x255da50: mov    rdi,r12
    0x255da53: mov    rsi,r13
    0x255da56: call   1f93510 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255da5b: test   al,al
    0x255da5d: jne    255da68
    0x255da5f: add    r13,0x78
    0x255da63: cmp    rbp,r13
    0x255da66: jne    255da50
    0x255da68: mov    rax,r15
    0x255da6b: mov    r15,QWORD PTR [rax+0x8]
    0x255da6f: cmp    r13,r15
    0x255da72: mov    r13,rax
    0x255da75: jne    255dad0
    0x255da77: mov    rdi,rbx
    0x255da7a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255da7f: mov    QWORD PTR [rsp+0x10],rax
    0x255da84: mov    rdi,rbx
    0x255da87: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255da8c: mov    QWORD PTR [rsp+0x8],rax
    0x255da91: cmp    r15,QWORD PTR [r13+0x10]
    0x255da95: jae    255dab3
    0x255da97: mov    rdi,QWORD PTR [rsp+0x18]
    0x255da9c: mov    rsi,r15
    0x255da9f: mov    rdx,r12
    0x255daa2: lea    rcx,[rsp+0x8]
    0x255daa7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255daac: add    QWORD PTR [r13+0x8],0x78
    0x255dab1: jmp    255dac3
    0x255dab3: mov    rdi,r13
    0x255dab6: mov    rsi,r12
    0x255dab9: lea    rdx,[rsp+0x8]
    0x255dabe: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255dac3: mov    al,0x1
    0x255dac5: mov    DWORD PTR [rsp+0x4],eax
    0x255dac9: nop    DWORD PTR [rax+0x0]
    0x255dad0: add    rbx,0xd0
    0x255dad7: cmp    rbx,r14
    0x255dada: jne    255da20
    0x255dae0: jmp    255daea
    0x255dae2: mov    DWORD PTR [rsp+0x4],0x0
    0x255daea: mov    ebx,DWORD PTR [rsp+0x4]
    0x255daee: and    bl,0x1
    0x255daf1: lea    rdi,[rsp+0x20]
    0x255daf6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255dafb: mov    eax,ebx
    0x255dafd: add    rsp,0xc8
    0x255db04: pop    rbx
    0x255db05: pop    r12
    0x255db07: pop    r13
    0x255db09: pop    r14
    0x255db0b: pop    r15
    0x255db0d: pop    rbp
    0x255db0e: ret
    0x255db0f: jmp    255db11
    0x255db11: mov    rbx,rax
    0x255db14: lea    rdi,[rsp+0x20]
    0x255db19: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255db1e: mov    rdi,rbx
    0x255db21: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255d9c0";
}
// XP2 pending 0x255db30
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255db30: push   rbp
    0x255db31: push   rbx
    0x255db32: push   rax
    0x255db33: mov    rbx,rsi
    0x255db36: cmp    QWORD PTR [rbx],0x0
    0x255db3a: je     255db5b
    0x255db3c: lea    rdi,[rip+0x93fcfa]        # 2e9d83d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x810d>
    0x255db43: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255db48: mov    ebp,eax
    0x255db4a: mov    rdi,QWORD PTR [rbx]
    0x255db4d: mov    rax,QWORD PTR [rdi]
    0x255db50: call   QWORD PTR [rax+0x18]
    0x255db53: mov    ecx,eax
    0x255db55: xor    eax,eax
    0x255db57: cmp    ecx,ebp
    0x255db59: je     255db60
    0x255db5b: mov    eax,0x4
    0x255db60: add    rsp,0x8
    0x255db64: pop    rbx
    0x255db65: pop    rbp
    0x255db66: ret
    */
    throw "TODO: reconstruct 0x255db30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>
// XP2 pending 0x255dff0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::RequirementFactory() {
    /* XP2 assembly
    0x255dff0: push   rbx
    0x255dff1: mov    rbx,rdi
    0x255dff4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255dff9: mov    rax,QWORD PTR [rip+0x15c0ab8]        # 3b1eab8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>+0x8f320>
    0x255e000: add    rax,0x10
    0x255e004: mov    QWORD PTR [rbx],rax
    0x255e007: pop    rbx
    0x255e008: ret
    */
    throw "TODO: reconstruct 0x255dff0";
}
// XP2 pending 0x255e0e0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::~RequirementFactory() {
    /* XP2 assembly
    0x255e0e0: push   rbx
    0x255e0e1: mov    rbx,rdi
    0x255e0e4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255e0e9: mov    rdi,rbx
    0x255e0ec: pop    rbx
    0x255e0ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255e0e0";
}
// XP2 pending 0x255e100
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::GetTypeName() const {
    /* XP2 assembly
    0x255e100: lea    rax,[rip+0x93f750]        # 2e9d857 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8127>
    0x255e107: ret
    */
    throw "TODO: reconstruct 0x255e100";
}
// XP2 pending 0x255e110
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255e110: ret
    */
    throw "TODO: reconstruct 0x255e110";
}
// XP2 pending 0x255e120
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255e120: push   r15
    0x255e122: push   r14
    0x255e124: push   rbx
    0x255e125: sub    rsp,0x20
    0x255e129: mov    r14,rdx
    0x255e12c: mov    r15,rdi
    0x255e12f: lea    rbx,[rsp+0x8]
    0x255e134: mov    rdi,rbx
    0x255e137: call   1f83a00 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>::Allocator()@plt>
    0x255e13c: lea    rdi,[rsp+0x10]
    0x255e141: mov    rsi,rbx
    0x255e144: call   1f84150 <std::__1::shared_ptr<GameEffects::Requirements::UnitOnHomeContinent> std::__1::shared_ptr<GameEffects::Requirements::UnitOnHomeContinent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> const&)@plt>
    0x255e149: mov    rdi,QWORD PTR [rsp+0x10]
    0x255e14e: test   rdi,rdi
    0x255e151: je     255e17a
    0x255e153: mov    rsi,r14
    0x255e156: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255e15b: test   al,al
    0x255e15d: je     255e17a
    0x255e15f: mov    rax,QWORD PTR [rsp+0x10]
    0x255e164: mov    QWORD PTR [r15],rax
    0x255e167: mov    rax,QWORD PTR [rsp+0x18]
    0x255e16c: mov    QWORD PTR [r15+0x8],rax
    0x255e170: xorps  xmm0,xmm0
    0x255e173: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255e178: jmp    255e181
    0x255e17a: xorps  xmm0,xmm0
    0x255e17d: movups XMMWORD PTR [r15],xmm0
    0x255e181: lea    rdi,[rsp+0x10]
    0x255e186: call   1e7f810 <std::__1::shared_ptr<GameEffects::Requirements::UnitOnHomeContinent>::~shared_ptr()@plt>
    0x255e18b: lea    rdi,[rsp+0x8]
    0x255e190: call   1ee3120 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>::~Allocator()@plt>
    0x255e195: mov    rax,r15
    0x255e198: add    rsp,0x20
    0x255e19c: pop    rbx
    0x255e19d: pop    r14
    0x255e19f: pop    r15
    0x255e1a1: ret
    0x255e1a2: mov    rbx,rax
    0x255e1a5: lea    rdi,[rsp+0x10]
    0x255e1aa: call   1e7f810 <std::__1::shared_ptr<GameEffects::Requirements::UnitOnHomeContinent>::~shared_ptr()@plt>
    0x255e1af: jmp    255e1b4
    0x255e1b1: mov    rbx,rax
    0x255e1b4: lea    rdi,[rsp+0x8]
    0x255e1b9: call   1ee3120 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>::~Allocator()@plt>
    0x255e1be: mov    rdi,rbx
    0x255e1c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255e120";
}
// XP2 pending 0x255e1d0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255e1d0: push   rbp
    0x255e1d1: push   r15
    0x255e1d3: push   r14
    0x255e1d5: push   r13
    0x255e1d7: push   r12
    0x255e1d9: push   rbx
    0x255e1da: sub    rsp,0xc8
    0x255e1e1: mov    rbx,rsi
    0x255e1e4: lea    rdi,[rsp+0x20]
    0x255e1e9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255e1ee: mov    rdi,QWORD PTR [rbx]
    0x255e1f1: mov    rax,QWORD PTR [rdi]
    0x255e1f4: call   QWORD PTR [rax+0x28]
    0x255e1f7: mov    r13,rax
    0x255e1fa: lea    rdi,[rsp+0x20]
    0x255e1ff: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255e204: mov    rbx,QWORD PTR [rax]
    0x255e207: mov    r14,QWORD PTR [rax+0x8]
    0x255e20b: cmp    rbx,r14
    0x255e20e: je     255e2f2
    0x255e214: mov    rax,r13
    0x255e217: add    rax,0x10
    0x255e21b: mov    QWORD PTR [rsp+0x18],rax
    0x255e220: mov    DWORD PTR [rsp+0x4],0x0
    0x255e228: lea    r12,[rsp+0x10]
    0x255e22d: nop    DWORD PTR [rax]
    0x255e230: mov    rdi,rbx
    0x255e233: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255e238: test   al,al
    0x255e23a: je     255e2e0
    0x255e240: mov    rax,r13
    0x255e243: mov    r13,QWORD PTR [rax]
    0x255e246: mov    r15,rax
    0x255e249: mov    rbp,QWORD PTR [rax+0x8]
    0x255e24d: mov    QWORD PTR [rsp+0x10],rbx
    0x255e252: cmp    r13,rbp
    0x255e255: je     255e278
    0x255e257: nop    WORD PTR [rax+rax*1+0x0]
    0x255e260: mov    rdi,r12
    0x255e263: mov    rsi,r13
    0x255e266: call   1eb6850 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255e26b: test   al,al
    0x255e26d: jne    255e278
    0x255e26f: add    r13,0x78
    0x255e273: cmp    rbp,r13
    0x255e276: jne    255e260
    0x255e278: mov    rax,r15
    0x255e27b: mov    r15,QWORD PTR [rax+0x8]
    0x255e27f: cmp    r13,r15
    0x255e282: mov    r13,rax
    0x255e285: jne    255e2e0
    0x255e287: mov    rdi,rbx
    0x255e28a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255e28f: mov    QWORD PTR [rsp+0x10],rax
    0x255e294: mov    rdi,rbx
    0x255e297: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255e29c: mov    QWORD PTR [rsp+0x8],rax
    0x255e2a1: cmp    r15,QWORD PTR [r13+0x10]
    0x255e2a5: jae    255e2c3
    0x255e2a7: mov    rdi,QWORD PTR [rsp+0x18]
    0x255e2ac: mov    rsi,r15
    0x255e2af: mov    rdx,r12
    0x255e2b2: lea    rcx,[rsp+0x8]
    0x255e2b7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255e2bc: add    QWORD PTR [r13+0x8],0x78
    0x255e2c1: jmp    255e2d3
    0x255e2c3: mov    rdi,r13
    0x255e2c6: mov    rsi,r12
    0x255e2c9: lea    rdx,[rsp+0x8]
    0x255e2ce: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255e2d3: mov    al,0x1
    0x255e2d5: mov    DWORD PTR [rsp+0x4],eax
    0x255e2d9: nop    DWORD PTR [rax+0x0]
    0x255e2e0: add    rbx,0xd0
    0x255e2e7: cmp    rbx,r14
    0x255e2ea: jne    255e230
    0x255e2f0: jmp    255e2fa
    0x255e2f2: mov    DWORD PTR [rsp+0x4],0x0
    0x255e2fa: mov    ebx,DWORD PTR [rsp+0x4]
    0x255e2fe: and    bl,0x1
    0x255e301: lea    rdi,[rsp+0x20]
    0x255e306: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255e30b: mov    eax,ebx
    0x255e30d: add    rsp,0xc8
    0x255e314: pop    rbx
    0x255e315: pop    r12
    0x255e317: pop    r13
    0x255e319: pop    r14
    0x255e31b: pop    r15
    0x255e31d: pop    rbp
    0x255e31e: ret
    0x255e31f: jmp    255e321
    0x255e321: mov    rbx,rax
    0x255e324: lea    rdi,[rsp+0x20]
    0x255e329: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255e32e: mov    rdi,rbx
    0x255e331: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255e1d0";
}
// XP2 pending 0x255e340
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255e340: push   rbp
    0x255e341: push   rbx
    0x255e342: push   rax
    0x255e343: mov    rbx,rsi
    0x255e346: cmp    QWORD PTR [rbx],0x0
    0x255e34a: je     255e36b
    0x255e34c: lea    rdi,[rip+0x93f504]        # 2e9d857 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8127>
    0x255e353: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255e358: mov    ebp,eax
    0x255e35a: mov    rdi,QWORD PTR [rbx]
    0x255e35d: mov    rax,QWORD PTR [rdi]
    0x255e360: call   QWORD PTR [rax+0x18]
    0x255e363: mov    ecx,eax
    0x255e365: xor    eax,eax
    0x255e367: cmp    ecx,ebp
    0x255e369: je     255e370
    0x255e36b: mov    eax,0x4
    0x255e370: add    rsp,0x8
    0x255e374: pop    rbx
    0x255e375: pop    rbp
    0x255e376: ret
    */
    throw "TODO: reconstruct 0x255e340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>
// XP2 pending 0x2634840
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::RequirementFactory() {
    /* XP2 assembly
    0x2634840: push   rbx
    0x2634841: mov    rbx,rdi
    0x2634844: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x2634849: mov    rax,QWORD PTR [rip+0x14ebd30]        # 3b20580 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>+0x779c8>
    0x2634850: add    rax,0x10
    0x2634854: mov    QWORD PTR [rbx],rax
    0x2634857: pop    rbx
    0x2634858: ret
    */
    throw "TODO: reconstruct 0x2634840";
}
// XP2 pending 0x2634930
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::~RequirementFactory() {
    /* XP2 assembly
    0x2634930: push   rbx
    0x2634931: mov    rbx,rdi
    0x2634934: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x2634939: mov    rdi,rbx
    0x263493c: pop    rbx
    0x263493d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2634930";
}
// XP2 pending 0x2634950
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::GetTypeName() const {
    /* XP2 assembly
    0x2634950: lea    rax,[rip+0x870d9d]        # 2ea56f4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xffc4>
    0x2634957: ret
    */
    throw "TODO: reconstruct 0x2634950";
}
// XP2 pending 0x2634960
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2634960: ret
    */
    throw "TODO: reconstruct 0x2634960";
}
// XP2 pending 0x2634970
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2634970: push   r15
    0x2634972: push   r14
    0x2634974: push   rbx
    0x2634975: sub    rsp,0x20
    0x2634979: mov    r14,rdx
    0x263497c: mov    r15,rdi
    0x263497f: lea    rbx,[rsp+0x8]
    0x2634984: mov    rdi,rbx
    0x2634987: call   1f5f600 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>::Allocator()@plt>
    0x263498c: lea    rdi,[rsp+0x10]
    0x2634991: mov    rsi,rbx
    0x2634994: call   1e01110 <std::__1::shared_ptr<GameEffects::Requirements::UnitPlotHasNationalPark> std::__1::shared_ptr<GameEffects::Requirements::UnitPlotHasNationalPark>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> const&)@plt>
    0x2634999: mov    rdi,QWORD PTR [rsp+0x10]
    0x263499e: test   rdi,rdi
    0x26349a1: je     26349ca
    0x26349a3: mov    rsi,r14
    0x26349a6: call   1ed4df0 <GameEffects::Requirements::SimpleRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x26349ab: test   al,al
    0x26349ad: je     26349ca
    0x26349af: mov    rax,QWORD PTR [rsp+0x10]
    0x26349b4: mov    QWORD PTR [r15],rax
    0x26349b7: mov    rax,QWORD PTR [rsp+0x18]
    0x26349bc: mov    QWORD PTR [r15+0x8],rax
    0x26349c0: xorps  xmm0,xmm0
    0x26349c3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26349c8: jmp    26349d1
    0x26349ca: xorps  xmm0,xmm0
    0x26349cd: movups XMMWORD PTR [r15],xmm0
    0x26349d1: lea    rdi,[rsp+0x10]
    0x26349d6: call   1e4ccf0 <std::__1::shared_ptr<GameEffects::Requirements::UnitPlotHasNationalPark>::~shared_ptr()@plt>
    0x26349db: lea    rdi,[rsp+0x8]
    0x26349e0: call   1facba0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>::~Allocator()@plt>
    0x26349e5: mov    rax,r15
    0x26349e8: add    rsp,0x20
    0x26349ec: pop    rbx
    0x26349ed: pop    r14
    0x26349ef: pop    r15
    0x26349f1: ret
    0x26349f2: mov    rbx,rax
    0x26349f5: lea    rdi,[rsp+0x10]
    0x26349fa: call   1e4ccf0 <std::__1::shared_ptr<GameEffects::Requirements::UnitPlotHasNationalPark>::~shared_ptr()@plt>
    0x26349ff: jmp    2634a04
    0x2634a01: mov    rbx,rax
    0x2634a04: lea    rdi,[rsp+0x8]
    0x2634a09: call   1facba0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>::~Allocator()@plt>
    0x2634a0e: mov    rdi,rbx
    0x2634a11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2634970";
}
// XP2 pending 0x2634a20
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2634a20: push   rbp
    0x2634a21: push   r15
    0x2634a23: push   r14
    0x2634a25: push   r13
    0x2634a27: push   r12
    0x2634a29: push   rbx
    0x2634a2a: sub    rsp,0xc8
    0x2634a31: mov    rbx,rsi
    0x2634a34: lea    rdi,[rsp+0x20]
    0x2634a39: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x2634a3e: mov    rdi,QWORD PTR [rbx]
    0x2634a41: mov    rax,QWORD PTR [rdi]
    0x2634a44: call   QWORD PTR [rax+0x28]
    0x2634a47: mov    r13,rax
    0x2634a4a: lea    rdi,[rsp+0x20]
    0x2634a4f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2634a54: mov    rbx,QWORD PTR [rax]
    0x2634a57: mov    r14,QWORD PTR [rax+0x8]
    0x2634a5b: cmp    rbx,r14
    0x2634a5e: je     2634b42
    0x2634a64: mov    rax,r13
    0x2634a67: add    rax,0x10
    0x2634a6b: mov    QWORD PTR [rsp+0x18],rax
    0x2634a70: mov    DWORD PTR [rsp+0x4],0x0
    0x2634a78: lea    r12,[rsp+0x10]
    0x2634a7d: nop    DWORD PTR [rax]
    0x2634a80: mov    rdi,rbx
    0x2634a83: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2634a88: test   al,al
    0x2634a8a: je     2634b30
    0x2634a90: mov    rax,r13
    0x2634a93: mov    r13,QWORD PTR [rax]
    0x2634a96: mov    r15,rax
    0x2634a99: mov    rbp,QWORD PTR [rax+0x8]
    0x2634a9d: mov    QWORD PTR [rsp+0x10],rbx
    0x2634aa2: cmp    r13,rbp
    0x2634aa5: je     2634ac8
    0x2634aa7: nop    WORD PTR [rax+rax*1+0x0]
    0x2634ab0: mov    rdi,r12
    0x2634ab3: mov    rsi,r13
    0x2634ab6: call   1f63390 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x2634abb: test   al,al
    0x2634abd: jne    2634ac8
    0x2634abf: add    r13,0x78
    0x2634ac3: cmp    rbp,r13
    0x2634ac6: jne    2634ab0
    0x2634ac8: mov    rax,r15
    0x2634acb: mov    r15,QWORD PTR [rax+0x8]
    0x2634acf: cmp    r13,r15
    0x2634ad2: mov    r13,rax
    0x2634ad5: jne    2634b30
    0x2634ad7: mov    rdi,rbx
    0x2634ada: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x2634adf: mov    QWORD PTR [rsp+0x10],rax
    0x2634ae4: mov    rdi,rbx
    0x2634ae7: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x2634aec: mov    QWORD PTR [rsp+0x8],rax
    0x2634af1: cmp    r15,QWORD PTR [r13+0x10]
    0x2634af5: jae    2634b13
    0x2634af7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2634afc: mov    rsi,r15
    0x2634aff: mov    rdx,r12
    0x2634b02: lea    rcx,[rsp+0x8]
    0x2634b07: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x2634b0c: add    QWORD PTR [r13+0x8],0x78
    0x2634b11: jmp    2634b23
    0x2634b13: mov    rdi,r13
    0x2634b16: mov    rsi,r12
    0x2634b19: lea    rdx,[rsp+0x8]
    0x2634b1e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x2634b23: mov    al,0x1
    0x2634b25: mov    DWORD PTR [rsp+0x4],eax
    0x2634b29: nop    DWORD PTR [rax+0x0]
    0x2634b30: add    rbx,0xd0
    0x2634b37: cmp    rbx,r14
    0x2634b3a: jne    2634a80
    0x2634b40: jmp    2634b4a
    0x2634b42: mov    DWORD PTR [rsp+0x4],0x0
    0x2634b4a: mov    ebx,DWORD PTR [rsp+0x4]
    0x2634b4e: and    bl,0x1
    0x2634b51: lea    rdi,[rsp+0x20]
    0x2634b56: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2634b5b: mov    eax,ebx
    0x2634b5d: add    rsp,0xc8
    0x2634b64: pop    rbx
    0x2634b65: pop    r12
    0x2634b67: pop    r13
    0x2634b69: pop    r14
    0x2634b6b: pop    r15
    0x2634b6d: pop    rbp
    0x2634b6e: ret
    0x2634b6f: jmp    2634b71
    0x2634b71: mov    rbx,rax
    0x2634b74: lea    rdi,[rsp+0x20]
    0x2634b79: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2634b7e: mov    rdi,rbx
    0x2634b81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2634a20";
}
// XP2 pending 0x2634b90
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPlotHasNationalPark>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x2634b90: push   rbp
    0x2634b91: push   rbx
    0x2634b92: push   rax
    0x2634b93: mov    rbx,rsi
    0x2634b96: cmp    QWORD PTR [rbx],0x0
    0x2634b9a: je     2634bbb
    0x2634b9c: lea    rdi,[rip+0x870b51]        # 2ea56f4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xffc4>
    0x2634ba3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2634ba8: mov    ebp,eax
    0x2634baa: mov    rdi,QWORD PTR [rbx]
    0x2634bad: mov    rax,QWORD PTR [rdi]
    0x2634bb0: call   QWORD PTR [rax+0x18]
    0x2634bb3: mov    ecx,eax
    0x2634bb5: xor    eax,eax
    0x2634bb7: cmp    ecx,ebp
    0x2634bb9: je     2634bc0
    0x2634bbb: mov    eax,0x4
    0x2634bc0: add    rsp,0x8
    0x2634bc4: pop    rbx
    0x2634bc5: pop    rbp
    0x2634bc6: ret
    */
    throw "TODO: reconstruct 0x2634b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>
// XP2 pending 0x255e800
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::RequirementFactory() {
    /* XP2 assembly
    0x255e800: push   rbx
    0x255e801: mov    rbx,rdi
    0x255e804: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255e809: mov    rax,QWORD PTR [rip+0x15b3dc8]        # 3b125d8 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>+0x82d90>
    0x255e810: add    rax,0x10
    0x255e814: mov    QWORD PTR [rbx],rax
    0x255e817: pop    rbx
    0x255e818: ret
    */
    throw "TODO: reconstruct 0x255e800";
}
// XP2 pending 0x255e8f0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::~RequirementFactory() {
    /* XP2 assembly
    0x255e8f0: push   rbx
    0x255e8f1: mov    rbx,rdi
    0x255e8f4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255e8f9: mov    rdi,rbx
    0x255e8fc: pop    rbx
    0x255e8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255e8f0";
}
// XP2 pending 0x255e910
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::GetTypeName() const {
    /* XP2 assembly
    0x255e910: lea    rax,[rip+0x8b5e00]        # 2e14717 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c67>
    0x255e917: ret
    */
    throw "TODO: reconstruct 0x255e910";
}
// XP2 pending 0x255e920
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255e920: ret
    */
    throw "TODO: reconstruct 0x255e920";
}
// XP2 pending 0x255e930
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255e930: push   r15
    0x255e932: push   r14
    0x255e934: push   rbx
    0x255e935: sub    rsp,0x20
    0x255e939: mov    r14,rdx
    0x255e93c: mov    r15,rdi
    0x255e93f: lea    rbx,[rsp+0x8]
    0x255e944: mov    rdi,rbx
    0x255e947: call   1eb2140 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>::Allocator()@plt>
    0x255e94c: lea    rdi,[rsp+0x10]
    0x255e951: mov    rsi,rbx
    0x255e954: call   1e84880 <std::__1::shared_ptr<GameEffects::Requirements::UnitPromotionClassMatches> std::__1::shared_ptr<GameEffects::Requirements::UnitPromotionClassMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> const&)@plt>
    0x255e959: mov    rdi,QWORD PTR [rsp+0x10]
    0x255e95e: test   rdi,rdi
    0x255e961: je     255e98a
    0x255e963: mov    rsi,r14
    0x255e966: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255e96b: test   al,al
    0x255e96d: je     255e98a
    0x255e96f: mov    rax,QWORD PTR [rsp+0x10]
    0x255e974: mov    QWORD PTR [r15],rax
    0x255e977: mov    rax,QWORD PTR [rsp+0x18]
    0x255e97c: mov    QWORD PTR [r15+0x8],rax
    0x255e980: xorps  xmm0,xmm0
    0x255e983: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255e988: jmp    255e991
    0x255e98a: xorps  xmm0,xmm0
    0x255e98d: movups XMMWORD PTR [r15],xmm0
    0x255e991: lea    rdi,[rsp+0x10]
    0x255e996: call   1ecc6f0 <std::__1::shared_ptr<GameEffects::Requirements::UnitPromotionClassMatches>::~shared_ptr()@plt>
    0x255e99b: lea    rdi,[rsp+0x8]
    0x255e9a0: call   1f53c20 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>::~Allocator()@plt>
    0x255e9a5: mov    rax,r15
    0x255e9a8: add    rsp,0x20
    0x255e9ac: pop    rbx
    0x255e9ad: pop    r14
    0x255e9af: pop    r15
    0x255e9b1: ret
    0x255e9b2: mov    rbx,rax
    0x255e9b5: lea    rdi,[rsp+0x10]
    0x255e9ba: call   1ecc6f0 <std::__1::shared_ptr<GameEffects::Requirements::UnitPromotionClassMatches>::~shared_ptr()@plt>
    0x255e9bf: jmp    255e9c4
    0x255e9c1: mov    rbx,rax
    0x255e9c4: lea    rdi,[rsp+0x8]
    0x255e9c9: call   1f53c20 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>::~Allocator()@plt>
    0x255e9ce: mov    rdi,rbx
    0x255e9d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255e930";
}
// XP2 pending 0x255e9e0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255e9e0: push   rbp
    0x255e9e1: push   r15
    0x255e9e3: push   r14
    0x255e9e5: push   r13
    0x255e9e7: push   r12
    0x255e9e9: push   rbx
    0x255e9ea: sub    rsp,0xc8
    0x255e9f1: mov    rbx,rsi
    0x255e9f4: lea    rdi,[rsp+0x20]
    0x255e9f9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255e9fe: mov    rdi,QWORD PTR [rbx]
    0x255ea01: mov    rax,QWORD PTR [rdi]
    0x255ea04: call   QWORD PTR [rax+0x28]
    0x255ea07: mov    r13,rax
    0x255ea0a: lea    rdi,[rsp+0x20]
    0x255ea0f: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255ea14: mov    rbx,QWORD PTR [rax]
    0x255ea17: mov    r14,QWORD PTR [rax+0x8]
    0x255ea1b: cmp    rbx,r14
    0x255ea1e: je     255eb02
    0x255ea24: mov    rax,r13
    0x255ea27: add    rax,0x10
    0x255ea2b: mov    QWORD PTR [rsp+0x18],rax
    0x255ea30: mov    DWORD PTR [rsp+0x4],0x0
    0x255ea38: lea    r12,[rsp+0x10]
    0x255ea3d: nop    DWORD PTR [rax]
    0x255ea40: mov    rdi,rbx
    0x255ea43: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255ea48: test   al,al
    0x255ea4a: je     255eaf0
    0x255ea50: mov    rax,r13
    0x255ea53: mov    r13,QWORD PTR [rax]
    0x255ea56: mov    r15,rax
    0x255ea59: mov    rbp,QWORD PTR [rax+0x8]
    0x255ea5d: mov    QWORD PTR [rsp+0x10],rbx
    0x255ea62: cmp    r13,rbp
    0x255ea65: je     255ea88
    0x255ea67: nop    WORD PTR [rax+rax*1+0x0]
    0x255ea70: mov    rdi,r12
    0x255ea73: mov    rsi,r13
    0x255ea76: call   1f4cee0 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255ea7b: test   al,al
    0x255ea7d: jne    255ea88
    0x255ea7f: add    r13,0x78
    0x255ea83: cmp    rbp,r13
    0x255ea86: jne    255ea70
    0x255ea88: mov    rax,r15
    0x255ea8b: mov    r15,QWORD PTR [rax+0x8]
    0x255ea8f: cmp    r13,r15
    0x255ea92: mov    r13,rax
    0x255ea95: jne    255eaf0
    0x255ea97: mov    rdi,rbx
    0x255ea9a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255ea9f: mov    QWORD PTR [rsp+0x10],rax
    0x255eaa4: mov    rdi,rbx
    0x255eaa7: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255eaac: mov    QWORD PTR [rsp+0x8],rax
    0x255eab1: cmp    r15,QWORD PTR [r13+0x10]
    0x255eab5: jae    255ead3
    0x255eab7: mov    rdi,QWORD PTR [rsp+0x18]
    0x255eabc: mov    rsi,r15
    0x255eabf: mov    rdx,r12
    0x255eac2: lea    rcx,[rsp+0x8]
    0x255eac7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255eacc: add    QWORD PTR [r13+0x8],0x78
    0x255ead1: jmp    255eae3
    0x255ead3: mov    rdi,r13
    0x255ead6: mov    rsi,r12
    0x255ead9: lea    rdx,[rsp+0x8]
    0x255eade: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255eae3: mov    al,0x1
    0x255eae5: mov    DWORD PTR [rsp+0x4],eax
    0x255eae9: nop    DWORD PTR [rax+0x0]
    0x255eaf0: add    rbx,0xd0
    0x255eaf7: cmp    rbx,r14
    0x255eafa: jne    255ea40
    0x255eb00: jmp    255eb0a
    0x255eb02: mov    DWORD PTR [rsp+0x4],0x0
    0x255eb0a: mov    ebx,DWORD PTR [rsp+0x4]
    0x255eb0e: and    bl,0x1
    0x255eb11: lea    rdi,[rsp+0x20]
    0x255eb16: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255eb1b: mov    eax,ebx
    0x255eb1d: add    rsp,0xc8
    0x255eb24: pop    rbx
    0x255eb25: pop    r12
    0x255eb27: pop    r13
    0x255eb29: pop    r14
    0x255eb2b: pop    r15
    0x255eb2d: pop    rbp
    0x255eb2e: ret
    0x255eb2f: jmp    255eb31
    0x255eb31: mov    rbx,rax
    0x255eb34: lea    rdi,[rsp+0x20]
    0x255eb39: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255eb3e: mov    rdi,rbx
    0x255eb41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255e9e0";
}
// XP2 pending 0x255eb50
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitPromotionClassMatches>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255eb50: push   rbp
    0x255eb51: push   rbx
    0x255eb52: push   rax
    0x255eb53: mov    rbx,rsi
    0x255eb56: cmp    QWORD PTR [rbx],0x0
    0x255eb5a: je     255eb7b
    0x255eb5c: lea    rdi,[rip+0x8b5bb4]        # 2e14717 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c67>
    0x255eb63: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255eb68: mov    ebp,eax
    0x255eb6a: mov    rdi,QWORD PTR [rbx]
    0x255eb6d: mov    rax,QWORD PTR [rdi]
    0x255eb70: call   QWORD PTR [rax+0x18]
    0x255eb73: mov    ecx,eax
    0x255eb75: xor    eax,eax
    0x255eb77: cmp    ecx,ebp
    0x255eb79: je     255eb80
    0x255eb7b: mov    eax,0x4
    0x255eb80: add    rsp,0x8
    0x255eb84: pop    rbx
    0x255eb85: pop    rbp
    0x255eb86: ret
    */
    throw "TODO: reconstruct 0x255eb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>
// XP2 pending 0x255efe0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::RequirementFactory() {
    /* XP2 assembly
    0x255efe0: push   rbx
    0x255efe1: mov    rbx,rdi
    0x255efe4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255efe9: mov    rax,QWORD PTR [rip+0x15b43a0]        # 3b13390 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>+0x83a98>
    0x255eff0: add    rax,0x10
    0x255eff4: mov    QWORD PTR [rbx],rax
    0x255eff7: pop    rbx
    0x255eff8: ret
    */
    throw "TODO: reconstruct 0x255efe0";
}
// XP2 pending 0x255f0d0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::~RequirementFactory() {
    /* XP2 assembly
    0x255f0d0: push   rbx
    0x255f0d1: mov    rbx,rdi
    0x255f0d4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255f0d9: mov    rdi,rbx
    0x255f0dc: pop    rbx
    0x255f0dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255f0d0";
}
// XP2 pending 0x255f0f0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::GetTypeName() const {
    /* XP2 assembly
    0x255f0f0: lea    rax,[rip+0x8b5649]        # 2e14740 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c90>
    0x255f0f7: ret
    */
    throw "TODO: reconstruct 0x255f0f0";
}
// XP2 pending 0x255f100
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255f100: ret
    */
    throw "TODO: reconstruct 0x255f100";
}
// XP2 pending 0x255f110
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255f110: push   r15
    0x255f112: push   r14
    0x255f114: push   rbx
    0x255f115: sub    rsp,0x20
    0x255f119: mov    r14,rdx
    0x255f11c: mov    r15,rdi
    0x255f11f: lea    rbx,[rsp+0x8]
    0x255f124: mov    rdi,rbx
    0x255f127: call   1eae100 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>::Allocator()@plt>
    0x255f12c: lea    rdi,[rsp+0x10]
    0x255f131: mov    rsi,rbx
    0x255f134: call   1fa1110 <std::__1::shared_ptr<GameEffects::Requirements::UnitTagMatches> std::__1::shared_ptr<GameEffects::Requirements::UnitTagMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> const&)@plt>
    0x255f139: mov    rdi,QWORD PTR [rsp+0x10]
    0x255f13e: test   rdi,rdi
    0x255f141: je     255f16a
    0x255f143: mov    rsi,r14
    0x255f146: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255f14b: test   al,al
    0x255f14d: je     255f16a
    0x255f14f: mov    rax,QWORD PTR [rsp+0x10]
    0x255f154: mov    QWORD PTR [r15],rax
    0x255f157: mov    rax,QWORD PTR [rsp+0x18]
    0x255f15c: mov    QWORD PTR [r15+0x8],rax
    0x255f160: xorps  xmm0,xmm0
    0x255f163: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255f168: jmp    255f171
    0x255f16a: xorps  xmm0,xmm0
    0x255f16d: movups XMMWORD PTR [r15],xmm0
    0x255f171: lea    rdi,[rsp+0x10]
    0x255f176: call   1e3bff0 <std::__1::shared_ptr<GameEffects::Requirements::UnitTagMatches>::~shared_ptr()@plt>
    0x255f17b: lea    rdi,[rsp+0x8]
    0x255f180: call   1edbe00 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>::~Allocator()@plt>
    0x255f185: mov    rax,r15
    0x255f188: add    rsp,0x20
    0x255f18c: pop    rbx
    0x255f18d: pop    r14
    0x255f18f: pop    r15
    0x255f191: ret
    0x255f192: mov    rbx,rax
    0x255f195: lea    rdi,[rsp+0x10]
    0x255f19a: call   1e3bff0 <std::__1::shared_ptr<GameEffects::Requirements::UnitTagMatches>::~shared_ptr()@plt>
    0x255f19f: jmp    255f1a4
    0x255f1a1: mov    rbx,rax
    0x255f1a4: lea    rdi,[rsp+0x8]
    0x255f1a9: call   1edbe00 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>::~Allocator()@plt>
    0x255f1ae: mov    rdi,rbx
    0x255f1b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255f110";
}
// XP2 pending 0x255f1c0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255f1c0: push   rbp
    0x255f1c1: push   r15
    0x255f1c3: push   r14
    0x255f1c5: push   r13
    0x255f1c7: push   r12
    0x255f1c9: push   rbx
    0x255f1ca: sub    rsp,0xc8
    0x255f1d1: mov    rbx,rsi
    0x255f1d4: lea    rdi,[rsp+0x20]
    0x255f1d9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255f1de: mov    rdi,QWORD PTR [rbx]
    0x255f1e1: mov    rax,QWORD PTR [rdi]
    0x255f1e4: call   QWORD PTR [rax+0x28]
    0x255f1e7: mov    r13,rax
    0x255f1ea: lea    rdi,[rsp+0x20]
    0x255f1ef: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255f1f4: mov    rbx,QWORD PTR [rax]
    0x255f1f7: mov    r14,QWORD PTR [rax+0x8]
    0x255f1fb: cmp    rbx,r14
    0x255f1fe: je     255f2e2
    0x255f204: mov    rax,r13
    0x255f207: add    rax,0x10
    0x255f20b: mov    QWORD PTR [rsp+0x18],rax
    0x255f210: mov    DWORD PTR [rsp+0x4],0x0
    0x255f218: lea    r12,[rsp+0x10]
    0x255f21d: nop    DWORD PTR [rax]
    0x255f220: mov    rdi,rbx
    0x255f223: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255f228: test   al,al
    0x255f22a: je     255f2d0
    0x255f230: mov    rax,r13
    0x255f233: mov    r13,QWORD PTR [rax]
    0x255f236: mov    r15,rax
    0x255f239: mov    rbp,QWORD PTR [rax+0x8]
    0x255f23d: mov    QWORD PTR [rsp+0x10],rbx
    0x255f242: cmp    r13,rbp
    0x255f245: je     255f268
    0x255f247: nop    WORD PTR [rax+rax*1+0x0]
    0x255f250: mov    rdi,r12
    0x255f253: mov    rsi,r13
    0x255f256: call   1edd780 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255f25b: test   al,al
    0x255f25d: jne    255f268
    0x255f25f: add    r13,0x78
    0x255f263: cmp    rbp,r13
    0x255f266: jne    255f250
    0x255f268: mov    rax,r15
    0x255f26b: mov    r15,QWORD PTR [rax+0x8]
    0x255f26f: cmp    r13,r15
    0x255f272: mov    r13,rax
    0x255f275: jne    255f2d0
    0x255f277: mov    rdi,rbx
    0x255f27a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255f27f: mov    QWORD PTR [rsp+0x10],rax
    0x255f284: mov    rdi,rbx
    0x255f287: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255f28c: mov    QWORD PTR [rsp+0x8],rax
    0x255f291: cmp    r15,QWORD PTR [r13+0x10]
    0x255f295: jae    255f2b3
    0x255f297: mov    rdi,QWORD PTR [rsp+0x18]
    0x255f29c: mov    rsi,r15
    0x255f29f: mov    rdx,r12
    0x255f2a2: lea    rcx,[rsp+0x8]
    0x255f2a7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255f2ac: add    QWORD PTR [r13+0x8],0x78
    0x255f2b1: jmp    255f2c3
    0x255f2b3: mov    rdi,r13
    0x255f2b6: mov    rsi,r12
    0x255f2b9: lea    rdx,[rsp+0x8]
    0x255f2be: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255f2c3: mov    al,0x1
    0x255f2c5: mov    DWORD PTR [rsp+0x4],eax
    0x255f2c9: nop    DWORD PTR [rax+0x0]
    0x255f2d0: add    rbx,0xd0
    0x255f2d7: cmp    rbx,r14
    0x255f2da: jne    255f220
    0x255f2e0: jmp    255f2ea
    0x255f2e2: mov    DWORD PTR [rsp+0x4],0x0
    0x255f2ea: mov    ebx,DWORD PTR [rsp+0x4]
    0x255f2ee: and    bl,0x1
    0x255f2f1: lea    rdi,[rsp+0x20]
    0x255f2f6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255f2fb: mov    eax,ebx
    0x255f2fd: add    rsp,0xc8
    0x255f304: pop    rbx
    0x255f305: pop    r12
    0x255f307: pop    r13
    0x255f309: pop    r14
    0x255f30b: pop    r15
    0x255f30d: pop    rbp
    0x255f30e: ret
    0x255f30f: jmp    255f311
    0x255f311: mov    rbx,rax
    0x255f314: lea    rdi,[rsp+0x20]
    0x255f319: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255f31e: mov    rdi,rbx
    0x255f321: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255f1c0";
}
// XP2 pending 0x255f330
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTagMatches>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255f330: push   rbp
    0x255f331: push   rbx
    0x255f332: push   rax
    0x255f333: mov    rbx,rsi
    0x255f336: cmp    QWORD PTR [rbx],0x0
    0x255f33a: je     255f35b
    0x255f33c: lea    rdi,[rip+0x8b53fd]        # 2e14740 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c90>
    0x255f343: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255f348: mov    ebp,eax
    0x255f34a: mov    rdi,QWORD PTR [rbx]
    0x255f34d: mov    rax,QWORD PTR [rdi]
    0x255f350: call   QWORD PTR [rax+0x18]
    0x255f353: mov    ecx,eax
    0x255f355: xor    eax,eax
    0x255f357: cmp    ecx,ebp
    0x255f359: je     255f360
    0x255f35b: mov    eax,0x4
    0x255f360: add    rsp,0x8
    0x255f364: pop    rbx
    0x255f365: pop    rbp
    0x255f366: ret
    */
    throw "TODO: reconstruct 0x255f330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>
// XP2 pending 0x255f7c0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::RequirementFactory() {
    /* XP2 assembly
    0x255f7c0: push   rbx
    0x255f7c1: mov    rbx,rdi
    0x255f7c4: call   1e02440 <GameEffects::IRequirementFactory::IRequirementFactory()@plt>
    0x255f7c9: mov    rax,QWORD PTR [rip+0x15c18c8]        # 3b21098 <vtable for GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>+0x916f0>
    0x255f7d0: add    rax,0x10
    0x255f7d4: mov    QWORD PTR [rbx],rax
    0x255f7d7: pop    rbx
    0x255f7d8: ret
    */
    throw "TODO: reconstruct 0x255f7c0";
}
// XP2 pending 0x255f8b0
GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::~RequirementFactory() {
    /* XP2 assembly
    0x255f8b0: push   rbx
    0x255f8b1: mov    rbx,rdi
    0x255f8b4: call   1e24d20 <GameEffects::IRequirementFactory::~IRequirementFactory()@plt>
    0x255f8b9: mov    rdi,rbx
    0x255f8bc: pop    rbx
    0x255f8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x255f8b0";
}
// XP2 pending 0x255f8d0
const char * GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::GetTypeName() const {
    /* XP2 assembly
    0x255f8d0: lea    rax,[rip+0x8b4e86]        # 2e1475d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2cad>
    0x255f8d7: ret
    */
    throw "TODO: reconstruct 0x255f8d0";
}
// XP2 pending 0x255f8e0
void GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x255f8e0: ret
    */
    throw "TODO: reconstruct 0x255f8e0";
}
// XP2 pending 0x255f8f0
GameEffects::RequirementReference GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::Create(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x255f8f0: push   r15
    0x255f8f2: push   r14
    0x255f8f4: push   rbx
    0x255f8f5: sub    rsp,0x20
    0x255f8f9: mov    r14,rdx
    0x255f8fc: mov    r15,rdi
    0x255f8ff: lea    rbx,[rsp+0x8]
    0x255f904: mov    rdi,rbx
    0x255f907: call   1fb6ef0 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>::Allocator()@plt>
    0x255f90c: lea    rdi,[rsp+0x10]
    0x255f911: mov    rsi,rbx
    0x255f914: call   1ef0c90 <std::__1::shared_ptr<GameEffects::Requirements::UnitTypeMatches> std::__1::shared_ptr<GameEffects::Requirements::UnitTypeMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>>(GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> const&)@plt>
    0x255f919: mov    rdi,QWORD PTR [rsp+0x10]
    0x255f91e: test   rdi,rdi
    0x255f921: je     255f94a
    0x255f923: mov    rsi,r14
    0x255f926: call   1ea0660 <GameEffects::Requirements::ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>
    0x255f92b: test   al,al
    0x255f92d: je     255f94a
    0x255f92f: mov    rax,QWORD PTR [rsp+0x10]
    0x255f934: mov    QWORD PTR [r15],rax
    0x255f937: mov    rax,QWORD PTR [rsp+0x18]
    0x255f93c: mov    QWORD PTR [r15+0x8],rax
    0x255f940: xorps  xmm0,xmm0
    0x255f943: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x255f948: jmp    255f951
    0x255f94a: xorps  xmm0,xmm0
    0x255f94d: movups XMMWORD PTR [r15],xmm0
    0x255f951: lea    rdi,[rsp+0x10]
    0x255f956: call   1e70150 <std::__1::shared_ptr<GameEffects::Requirements::UnitTypeMatches>::~shared_ptr()@plt>
    0x255f95b: lea    rdi,[rsp+0x8]
    0x255f960: call   1ea0780 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>::~Allocator()@plt>
    0x255f965: mov    rax,r15
    0x255f968: add    rsp,0x20
    0x255f96c: pop    rbx
    0x255f96d: pop    r14
    0x255f96f: pop    r15
    0x255f971: ret
    0x255f972: mov    rbx,rax
    0x255f975: lea    rdi,[rsp+0x10]
    0x255f97a: call   1e70150 <std::__1::shared_ptr<GameEffects::Requirements::UnitTypeMatches>::~shared_ptr()@plt>
    0x255f97f: jmp    255f984
    0x255f981: mov    rbx,rax
    0x255f984: lea    rdi,[rsp+0x8]
    0x255f989: call   1ea0780 <GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>::~Allocator()@plt>
    0x255f98e: mov    rdi,rbx
    0x255f991: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255f8f0";
}
// XP2 pending 0x255f9a0
bool GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255f9a0: push   rbp
    0x255f9a1: push   r15
    0x255f9a3: push   r14
    0x255f9a5: push   r13
    0x255f9a7: push   r12
    0x255f9a9: push   rbx
    0x255f9aa: sub    rsp,0xc8
    0x255f9b1: mov    rbx,rsi
    0x255f9b4: lea    rdi,[rsp+0x20]
    0x255f9b9: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x255f9be: mov    rdi,QWORD PTR [rbx]
    0x255f9c1: mov    rax,QWORD PTR [rdi]
    0x255f9c4: call   QWORD PTR [rax+0x28]
    0x255f9c7: mov    r13,rax
    0x255f9ca: lea    rdi,[rsp+0x20]
    0x255f9cf: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x255f9d4: mov    rbx,QWORD PTR [rax]
    0x255f9d7: mov    r14,QWORD PTR [rax+0x8]
    0x255f9db: cmp    rbx,r14
    0x255f9de: je     255fac2
    0x255f9e4: mov    rax,r13
    0x255f9e7: add    rax,0x10
    0x255f9eb: mov    QWORD PTR [rsp+0x18],rax
    0x255f9f0: mov    DWORD PTR [rsp+0x4],0x0
    0x255f9f8: lea    r12,[rsp+0x10]
    0x255f9fd: nop    DWORD PTR [rax]
    0x255fa00: mov    rdi,rbx
    0x255fa03: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x255fa08: test   al,al
    0x255fa0a: je     255fab0
    0x255fa10: mov    rax,r13
    0x255fa13: mov    r13,QWORD PTR [rax]
    0x255fa16: mov    r15,rax
    0x255fa19: mov    rbp,QWORD PTR [rax+0x8]
    0x255fa1d: mov    QWORD PTR [rsp+0x10],rbx
    0x255fa22: cmp    r13,rbp
    0x255fa25: je     255fa48
    0x255fa27: nop    WORD PTR [rax+rax*1+0x0]
    0x255fa30: mov    rdi,r12
    0x255fa33: mov    rsi,r13
    0x255fa36: call   1f1d760 <GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda(GameEffects::ArgumentDefinition const&)#1}::operator()(GameEffects::ArgumentDefinition const&) const@plt>
    0x255fa3b: test   al,al
    0x255fa3d: jne    255fa48
    0x255fa3f: add    r13,0x78
    0x255fa43: cmp    rbp,r13
    0x255fa46: jne    255fa30
    0x255fa48: mov    rax,r15
    0x255fa4b: mov    r15,QWORD PTR [rax+0x8]
    0x255fa4f: cmp    r13,r15
    0x255fa52: mov    r13,rax
    0x255fa55: jne    255fab0
    0x255fa57: mov    rdi,rbx
    0x255fa5a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x255fa5f: mov    QWORD PTR [rsp+0x10],rax
    0x255fa64: mov    rdi,rbx
    0x255fa67: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x255fa6c: mov    QWORD PTR [rsp+0x8],rax
    0x255fa71: cmp    r15,QWORD PTR [r13+0x10]
    0x255fa75: jae    255fa93
    0x255fa77: mov    rdi,QWORD PTR [rsp+0x18]
    0x255fa7c: mov    rsi,r15
    0x255fa7f: mov    rdx,r12
    0x255fa82: lea    rcx,[rsp+0x8]
    0x255fa87: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x255fa8c: add    QWORD PTR [r13+0x8],0x78
    0x255fa91: jmp    255faa3
    0x255fa93: mov    rdi,r13
    0x255fa96: mov    rsi,r12
    0x255fa99: lea    rdx,[rsp+0x8]
    0x255fa9e: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x255faa3: mov    al,0x1
    0x255faa5: mov    DWORD PTR [rsp+0x4],eax
    0x255faa9: nop    DWORD PTR [rax+0x0]
    0x255fab0: add    rbx,0xd0
    0x255fab7: cmp    rbx,r14
    0x255faba: jne    255fa00
    0x255fac0: jmp    255faca
    0x255fac2: mov    DWORD PTR [rsp+0x4],0x0
    0x255faca: mov    ebx,DWORD PTR [rsp+0x4]
    0x255face: and    bl,0x1
    0x255fad1: lea    rdi,[rsp+0x20]
    0x255fad6: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255fadb: mov    eax,ebx
    0x255fadd: add    rsp,0xc8
    0x255fae4: pop    rbx
    0x255fae5: pop    r12
    0x255fae7: pop    r13
    0x255fae9: pop    r14
    0x255faeb: pop    r15
    0x255faed: pop    rbp
    0x255faee: ret
    0x255faef: jmp    255faf1
    0x255faf1: mov    rbx,rax
    0x255faf4: lea    rdi,[rsp+0x20]
    0x255faf9: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x255fafe: mov    rdi,rbx
    0x255fb01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x255f9a0";
}
// XP2 pending 0x255fb10
GameEffects::ValidateDefinitionResult GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitTypeMatches>::ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const {
    /* XP2 assembly
    0x255fb10: push   rbp
    0x255fb11: push   rbx
    0x255fb12: push   rax
    0x255fb13: mov    rbx,rsi
    0x255fb16: cmp    QWORD PTR [rbx],0x0
    0x255fb1a: je     255fb3b
    0x255fb1c: lea    rdi,[rip+0x8b4c3a]        # 2e1475d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2cad>
    0x255fb23: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x255fb28: mov    ebp,eax
    0x255fb2a: mov    rdi,QWORD PTR [rbx]
    0x255fb2d: mov    rax,QWORD PTR [rdi]
    0x255fb30: call   QWORD PTR [rax+0x18]
    0x255fb33: mov    ecx,eax
    0x255fb35: xor    eax,eax
    0x255fb37: cmp    ecx,ebp
    0x255fb39: je     255fb40
    0x255fb3b: mov    eax,0x4
    0x255fb40: add    rsp,0x8
    0x255fb44: pop    rbx
    0x255fb45: pop    rbp
    0x255fb46: ret
    */
    throw "TODO: reconstruct 0x255fb10";
}
#endif // XP2 scaffold
