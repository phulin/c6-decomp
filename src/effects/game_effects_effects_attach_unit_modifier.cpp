
#if 0 // XP2 scaffold
// GameEffects::Effects::AttachUnitModifier
// XP2 pending 0x259b510
GameEffects::Effects::AttachUnitModifier::AttachUnitModifier() {
    /* XP2 assembly
    0x259b510: push   rbx
    0x259b511: mov    rbx,rdi
    0x259b514: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x259b519: mov    rax,QWORD PTR [rip+0x1584ae0]        # 3b20000 <vtable for GameEffects::Effects::AttachUnitModifier+0xcb818>
    0x259b520: add    rax,0x10
    0x259b524: mov    QWORD PTR [rbx],rax
    0x259b527: xorps  xmm0,xmm0
    0x259b52a: movups XMMWORD PTR [rbx+0x20],xmm0
    0x259b52e: movups XMMWORD PTR [rbx+0x10],xmm0
    0x259b532: mov    QWORD PTR [rbx+0x30],0x0
    0x259b53a: pop    rbx
    0x259b53b: ret
    */
    throw "TODO: reconstruct 0x259b510";
}
// XP2 pending 0x2436a20
GameEffects::Effects::AttachUnitModifier::~AttachUnitModifier() {
    /* XP2 assembly
    0x2436a20: push   rbx
    0x2436a21: mov    rbx,rdi
    0x2436a24: mov    rax,QWORD PTR [rip+0x16e95d5]        # 3b20000 <vtable for GameEffects::Effects::AttachUnitModifier+0xcb818>
    0x2436a2b: add    rax,0x10
    0x2436a2f: mov    QWORD PTR [rbx],rax
    0x2436a32: lea    rdi,[rbx+0x20]
    0x2436a36: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2436a3b: lea    rdi,[rbx+0x10]
    0x2436a3f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436a44: mov    rdi,rbx
    0x2436a47: pop    rbx
    0x2436a48: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436a20";
}
// XP2 pending 0x2436a50
GameEffects::Effects::AttachUnitModifier::~AttachUnitModifier() {
    /* XP2 assembly
    0x2436a50: push   rbx
    0x2436a51: mov    rbx,rdi
    0x2436a54: call   1f93200 <GameEffects::Effects::AttachUnitModifier::~AttachUnitModifier()@plt>
    0x2436a59: mov    rdi,rbx
    0x2436a5c: pop    rbx
    0x2436a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436a50";
}
// XP2 pending 0x23ab6f0
const char * GameEffects::Effects::AttachUnitModifier::GetTypeName() {
    /* XP2 assembly
    0x23ab6f0: lea    rax,[rip+0xaf3a93]        # 2e9f18a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a5a>
    0x23ab6f7: ret
    */
    throw "TODO: reconstruct 0x23ab6f0";
}
// XP2 pending 0x23ab700
void GameEffects::Effects::AttachUnitModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ab700: push   rbx
    0x23ab701: mov    rbx,rdi
    0x23ab704: lea    rsi,[rip+0xaf3a9b]        # 2e9f1a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a76>
    0x23ab70b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23ab710: lea    rsi,[rip+0xaee061]        # 2e99778 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4048>
    0x23ab717: mov    rdi,rbx
    0x23ab71a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23ab71f: mov    rdi,rbx
    0x23ab722: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23ab727: lea    rsi,[rip+0xaf5c14]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23ab72e: mov    rdi,rbx
    0x23ab731: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ab736: lea    rsi,[rip+0xbd4320]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23ab73d: mov    rdi,rax
    0x23ab740: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ab745: mov    rdi,rax
    0x23ab748: pop    rbx
    0x23ab749: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23ab700";
}
// XP2 pending 0x23ab750
bool GameEffects::Effects::AttachUnitModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23ab750: push   r15
    0x23ab752: push   r14
    0x23ab754: push   rbx
    0x23ab755: sub    rsp,0x60
    0x23ab759: mov    rbx,rsi
    0x23ab75c: mov    r15,rdi
    0x23ab75f: lea    rdi,[rsp+0x40]
    0x23ab764: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23ab769: mov    rax,QWORD PTR [rbx]
    0x23ab76c: mov    QWORD PTR [r15+0x8],rax
    0x23ab770: mov    rax,QWORD PTR [rbx+0x18]
    0x23ab774: mov    QWORD PTR [rsp+0x10],rax
    0x23ab779: mov    rcx,QWORD PTR [rbx+0x20]
    0x23ab77d: mov    QWORD PTR [rsp+0x18],rcx
    0x23ab782: test   rcx,rcx
    0x23ab785: je     23ab790
    0x23ab787: lock add QWORD PTR [rcx+0x8],0x1
    0x23ab790: mov    rcx,QWORD PTR [r15+0x10]
    0x23ab794: mov    QWORD PTR [rsp+0x10],rcx
    0x23ab799: mov    QWORD PTR [r15+0x10],rax
    0x23ab79d: mov    rax,QWORD PTR [rsp+0x18]
    0x23ab7a2: mov    rcx,QWORD PTR [r15+0x18]
    0x23ab7a6: mov    QWORD PTR [rsp+0x18],rcx
    0x23ab7ab: mov    QWORD PTR [r15+0x18],rax
    0x23ab7af: lea    rdi,[rsp+0x10]
    0x23ab7b4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab7b9: lea    rsi,[rip+0xaf5b82]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23ab7c0: lea    rdi,[rsp+0x30]
    0x23ab7c5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ab7ca: mov    rdx,QWORD PTR [rsp+0x30]
    0x23ab7cf: mov    rcx,QWORD PTR [rsp+0x38]
    0x23ab7d4: lea    r8,[rip+0xa51577]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x23ab7db: lea    rdi,[rsp+0x10]
    0x23ab7e0: lea    rsi,[rsp+0x40]
    0x23ab7e5: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23ab7ea: lea    r14,[r15+0x20]
    0x23ab7ee: test   BYTE PTR [r15+0x20],0x1
    0x23ab7f3: jne    23ab80e
    0x23ab7f5: lea    rdi,[r14+0x1]
    0x23ab7f9: mov    BYTE PTR [rsp+0xf],0x0
    0x23ab7fe: lea    rsi,[rsp+0xf]
    0x23ab803: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23ab808: mov    BYTE PTR [r14],0x0
    0x23ab80c: jmp    23ab829
    0x23ab80e: mov    rdi,QWORD PTR [r15+0x30]
    0x23ab812: mov    BYTE PTR [rsp+0xf],0x0
    0x23ab817: lea    rsi,[rsp+0xf]
    0x23ab81c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23ab821: mov    QWORD PTR [r15+0x28],0x0
    0x23ab829: xor    esi,esi
    0x23ab82b: mov    rdi,r14
    0x23ab82e: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23ab833: mov    rax,QWORD PTR [rsp+0x20]
    0x23ab838: mov    QWORD PTR [r14+0x10],rax
    0x23ab83c: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x23ab841: movups XMMWORD PTR [r14],xmm0
    0x23ab845: xorps  xmm0,xmm0
    0x23ab848: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23ab84d: mov    QWORD PTR [rsp+0x20],0x0
    0x23ab856: lea    rdi,[rsp+0x10]
    0x23ab85b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ab860: lea    rdi,[rsp+0x40]
    0x23ab865: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ab86a: mov    al,0x1
    0x23ab86c: add    rsp,0x60
    0x23ab870: pop    rbx
    0x23ab871: pop    r14
    0x23ab873: pop    r15
    0x23ab875: ret
    0x23ab876: mov    rdi,rax
    0x23ab879: call   1fcd1f0 <__clang_call_terminate>
    0x23ab87e: mov    rbx,rax
    0x23ab881: lea    rdi,[rsp+0x40]
    0x23ab886: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ab88b: mov    rdi,rbx
    0x23ab88e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ab750";
}
// XP2 pending 0x23ab8a0
bool GameEffects::Effects::AttachUnitModifier::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23ab8a0: push   rbp
    0x23ab8a1: push   r15
    0x23ab8a3: push   r14
    0x23ab8a5: push   r12
    0x23ab8a7: push   rbx
    0x23ab8a8: sub    rsp,0x40
    0x23ab8ac: mov    rbp,rsi
    0x23ab8af: mov    rbx,rdi
    0x23ab8b2: cmp    QWORD PTR [rbx+0x8],0x0
    0x23ab8b7: je     23ab962
    0x23ab8bd: xorps  xmm0,xmm0
    0x23ab8c0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23ab8c5: mov    rdi,QWORD PTR [rbp+0x0]
    0x23ab8c9: call   1f4ac70 <GameEffects::IUnitInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitInterface>()@plt>
    0x23ab8ce: test   rax,rax
    0x23ab8d1: je     23ab969
    0x23ab8d7: mov    rcx,QWORD PTR [rax]
    0x23ab8da: mov    rdi,rax
    0x23ab8dd: call   QWORD PTR [rcx+0x8]
    0x23ab8e0: mov    rdi,rsp
    0x23ab8e3: mov    rsi,rax
    0x23ab8e6: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23ab8eb: movaps xmm0,XMMWORD PTR [rsp]
    0x23ab8ef: xorps  xmm1,xmm1
    0x23ab8f2: movaps XMMWORD PTR [rsp],xmm1
    0x23ab8f6: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x23ab8fb: movups XMMWORD PTR [rsp+0x28],xmm1
    0x23ab900: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23ab905: lea    rdi,[rsp+0x28]
    0x23ab90a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab90f: mov    rdi,rsp
    0x23ab912: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab917: cmp    QWORD PTR [rsp+0x10],0x0
    0x23ab91d: je     23ab9e2
    0x23ab923: mov    rdi,QWORD PTR [rbx+0x8]
    0x23ab927: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23ab92c: add    rbx,0x20
    0x23ab930: lea    rdi,[rsp+0x28]
    0x23ab935: lea    rdx,[rsp+0x10]
    0x23ab93a: mov    r8d,0x1
    0x23ab940: mov    rsi,rax
    0x23ab943: mov    rcx,rbx
    0x23ab946: call   1e18610 <GameEffects::ModifierSystem::AttachModifier(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, bool)@plt>
    0x23ab94b: cmp    DWORD PTR [rsp+0x28],0x0
    0x23ab950: sete   bl
    0x23ab953: lea    rdi,[rsp+0x28]
    0x23ab958: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x23ab95d: jmp    23ab9e4
    0x23ab962: xor    ebx,ebx
    0x23ab964: jmp    23ab9ee
    0x23ab969: mov    rdi,QWORD PTR [rbx+0x10]
    0x23ab96d: call   1ecbae0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23ab972: mov    r14,rax
    0x23ab975: mov    rdi,QWORD PTR [rbp+0x0]
    0x23ab979: call   1ef69a0 <GameEffects::ICombatResultsInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::ICombatResultsInterface>()@plt>
    0x23ab97e: mov    rbp,rax
    0x23ab981: test   r14,r14
    0x23ab984: je     23ab917
    0x23ab986: test   rbp,rbp
    0x23ab989: je     23ab917
    0x23ab98b: mov    rax,QWORD PTR [r14]
    0x23ab98e: mov    rdi,r14
    0x23ab991: call   QWORD PTR [rax+0x10]
    0x23ab994: mov    r14d,eax
    0x23ab997: mov    rax,QWORD PTR [rbp+0x0]
    0x23ab99b: mov    rdi,rbp
    0x23ab99e: call   QWORD PTR [rax]
    0x23ab9a0: mov    rbp,rax
    0x23ab9a3: xor    esi,esi
    0x23ab9a5: mov    rdi,rbp
    0x23ab9a8: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x23ab9ad: mov    r12,rax
    0x23ab9b0: mov    esi,0x1
    0x23ab9b5: mov    rdi,rbp
    0x23ab9b8: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x23ab9bd: mov    r15,rax
    0x23ab9c0: test   r12,r12
    0x23ab9c3: je     23ab9fd
    0x23ab9c5: mov    rdi,r12
    0x23ab9c8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x23ab9cd: cmp    eax,r14d
    0x23ab9d0: jne    23ab9fd
    0x23ab9d2: mov    rdi,rsp
    0x23ab9d5: mov    rsi,r12
    0x23ab9d8: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23ab9dd: jmp    23ab8eb
    0x23ab9e2: xor    ebx,ebx
    0x23ab9e4: lea    rdi,[rsp+0x10]
    0x23ab9e9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab9ee: mov    eax,ebx
    0x23ab9f0: add    rsp,0x40
    0x23ab9f4: pop    rbx
    0x23ab9f5: pop    r12
    0x23ab9f7: pop    r14
    0x23ab9f9: pop    r15
    0x23ab9fb: pop    rbp
    0x23ab9fc: ret
    0x23ab9fd: test   r15,r15
    0x23aba00: je     23ab917
    0x23aba06: mov    rdi,r15
    0x23aba09: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x23aba0e: cmp    eax,r14d
    0x23aba11: jne    23ab917
    0x23aba17: mov    rdi,rsp
    0x23aba1a: mov    rsi,r15
    0x23aba1d: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23aba22: jmp    23ab8eb
    0x23aba27: jmp    23aba37
    0x23aba29: jmp    23aba37
    0x23aba2b: jmp    23aba37
    0x23aba2d: jmp    23aba37
    0x23aba2f: jmp    23aba37
    0x23aba31: jmp    23aba37
    0x23aba33: jmp    23aba37
    0x23aba35: jmp    23aba37
    0x23aba37: mov    rbx,rax
    0x23aba3a: lea    rdi,[rsp+0x10]
    0x23aba3f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23aba44: mov    rdi,rbx
    0x23aba47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ab8a0";
}
// XP2 pending 0x23aba50
bool GameEffects::Effects::AttachUnitModifier::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23aba50: push   rbp
    0x23aba51: push   r15
    0x23aba53: push   r14
    0x23aba55: push   rbx
    0x23aba56: sub    rsp,0x38
    0x23aba5a: mov    rbp,rsi
    0x23aba5d: mov    r15,rdi
    0x23aba60: cmp    QWORD PTR [r15+0x8],0x0
    0x23aba65: je     23abb58
    0x23aba6b: xorps  xmm0,xmm0
    0x23aba6e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23aba73: mov    rdi,QWORD PTR [rbp+0x0]
    0x23aba77: call   1f4ac70 <GameEffects::IUnitInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitInterface>()@plt>
    0x23aba7c: test   rax,rax
    0x23aba7f: je     23abb5f
    0x23aba85: mov    rcx,QWORD PTR [rax]
    0x23aba88: mov    rdi,rax
    0x23aba8b: call   QWORD PTR [rcx+0x8]
    0x23aba8e: mov    rdi,rsp
    0x23aba91: mov    rsi,rax
    0x23aba94: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23aba99: movaps xmm0,XMMWORD PTR [rsp]
    0x23aba9d: xorps  xmm1,xmm1
    0x23abaa0: movaps XMMWORD PTR [rsp],xmm1
    0x23abaa4: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x23abaa9: movups XMMWORD PTR [rsp+0x20],xmm1
    0x23abaae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23abab3: lea    rdi,[rsp+0x20]
    0x23abab8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ababd: mov    rdi,rsp
    0x23abac0: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abac5: cmp    QWORD PTR [rsp+0x10],0x0
    0x23abacb: je     23abbea
    0x23abad1: mov    rdi,QWORD PTR [r15+0x8]
    0x23abad5: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23abada: lea    rdi,[rsp+0x20]
    0x23abadf: lea    rdx,[rsp+0x10]
    0x23abae4: mov    rsi,rax
    0x23abae7: call   1e0d070 <GameEffects::ModifierSystem::GetModifiersOwnedBy(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x23abaec: mov    rbp,QWORD PTR [rsp+0x20]
    0x23abaf1: mov    rbx,QWORD PTR [rsp+0x28]
    0x23abaf6: mov    QWORD PTR [rsp],r15
    0x23abafa: cmp    rbp,rbx
    0x23abafd: je     23abb28
    0x23abaff: mov    r14,rsp
    0x23abb02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23abb10: mov    rdi,r14
    0x23abb13: mov    rsi,rbp
    0x23abb16: call   240ed50 <GameEffects::Effects::AttachUnitModifier::Remove(std::__1::shared_ptr<GameEffects::IModifierObject> const&, int)::$_388::operator()(std::__1::shared_ptr<GameEffects::IModifier> const&) const>
    0x23abb1b: test   al,al
    0x23abb1d: jne    23abb28
    0x23abb1f: add    rbp,0x10
    0x23abb23: cmp    rbx,rbp
    0x23abb26: jne    23abb10
    0x23abb28: cmp    rbp,QWORD PTR [rsp+0x28]
    0x23abb2d: je     23abbe0
    0x23abb33: mov    rdi,QWORD PTR [r15+0x8]
    0x23abb37: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23abb3c: mov    rdi,rax
    0x23abb3f: mov    rsi,rbp
    0x23abb42: call   1fb0d40 <GameEffects::ModifierSystem::ClearModifier(std::__1::shared_ptr<GameEffects::IModifier> const&)@plt>
    0x23abb47: lea    rdi,[rsp+0x20]
    0x23abb4c: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x23abb51: mov    bl,0x1
    0x23abb53: jmp    23abbec
    0x23abb58: xor    ebx,ebx
    0x23abb5a: jmp    23abbf6
    0x23abb5f: mov    rdi,QWORD PTR [r15+0x10]
    0x23abb63: call   1ecbae0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23abb68: mov    rbx,rax
    0x23abb6b: mov    rdi,QWORD PTR [rbp+0x0]
    0x23abb6f: call   1ef69a0 <GameEffects::ICombatResultsInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::ICombatResultsInterface>()@plt>
    0x23abb74: mov    rbp,rax
    0x23abb77: test   rbx,rbx
    0x23abb7a: je     23abac5
    0x23abb80: test   rbp,rbp
    0x23abb83: je     23abac5
    0x23abb89: mov    rax,QWORD PTR [rbx]
    0x23abb8c: mov    rdi,rbx
    0x23abb8f: call   QWORD PTR [rax+0x10]
    0x23abb92: mov    r14d,eax
    0x23abb95: mov    rax,QWORD PTR [rbp+0x0]
    0x23abb99: mov    rdi,rbp
    0x23abb9c: call   QWORD PTR [rax]
    0x23abb9e: mov    rbp,rax
    0x23abba1: xor    esi,esi
    0x23abba3: mov    rdi,rbp
    0x23abba6: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x23abbab: mov    rbx,rax
    0x23abbae: mov    esi,0x1
    0x23abbb3: mov    rdi,rbp
    0x23abbb6: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x23abbbb: mov    rbp,rax
    0x23abbbe: test   rbx,rbx
    0x23abbc1: je     23abc03
    0x23abbc3: mov    rdi,rbx
    0x23abbc6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x23abbcb: cmp    eax,r14d
    0x23abbce: jne    23abc03
    0x23abbd0: mov    rdi,rsp
    0x23abbd3: mov    rsi,rbx
    0x23abbd6: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23abbdb: jmp    23aba99
    0x23abbe0: lea    rdi,[rsp+0x20]
    0x23abbe5: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x23abbea: xor    ebx,ebx
    0x23abbec: lea    rdi,[rsp+0x10]
    0x23abbf1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abbf6: mov    eax,ebx
    0x23abbf8: add    rsp,0x38
    0x23abbfc: pop    rbx
    0x23abbfd: pop    r14
    0x23abbff: pop    r15
    0x23abc01: pop    rbp
    0x23abc02: ret
    0x23abc03: test   rbp,rbp
    0x23abc06: je     23abac5
    0x23abc0c: mov    rdi,rbp
    0x23abc0f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x23abc14: cmp    eax,r14d
    0x23abc17: jne    23abac5
    0x23abc1d: mov    rdi,rsp
    0x23abc20: mov    rsi,rbp
    0x23abc23: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23abc28: jmp    23aba99
    0x23abc2d: jmp    23abc3f
    0x23abc2f: jmp    23abc3f
    0x23abc31: jmp    23abc3f
    0x23abc33: jmp    23abc3f
    0x23abc35: jmp    23abc44
    0x23abc37: jmp    23abc3f
    0x23abc39: jmp    23abc3f
    0x23abc3b: jmp    23abc3f
    0x23abc3d: jmp    23abc3f
    0x23abc3f: mov    rbx,rax
    0x23abc42: jmp    23abc51
    0x23abc44: mov    rbx,rax
    0x23abc47: lea    rdi,[rsp+0x20]
    0x23abc4c: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x23abc51: lea    rdi,[rsp+0x10]
    0x23abc56: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abc5b: mov    rdi,rbx
    0x23abc5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23aba50";
}
#endif // XP2 scaffold
