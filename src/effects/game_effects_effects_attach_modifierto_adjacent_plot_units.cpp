
#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToAdjacentPlotUnits
// XP2 pending 0x259a9d0
GameEffects::Effects::AttachModifierToAdjacentPlotUnits::AttachModifierToAdjacentPlotUnits() {
    /* XP2 assembly
    0x259a9d0: push   rbx
    0x259a9d1: mov    rbx,rdi
    0x259a9d4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x259a9d9: mov    rax,QWORD PTR [rip+0x1585730]        # 3b20110 <vtable for GameEffects::Effects::AttachModifierToAdjacentPlotUnits+0xcba48>
    0x259a9e0: add    rax,0x10
    0x259a9e4: mov    QWORD PTR [rbx],rax
    0x259a9e7: xorps  xmm0,xmm0
    0x259a9ea: movups XMMWORD PTR [rbx+0x30],xmm0
    0x259a9ee: movups XMMWORD PTR [rbx+0x20],xmm0
    0x259a9f2: movups XMMWORD PTR [rbx+0x10],xmm0
    0x259a9f6: lea    rdi,[rbx+0x38]
    0x259a9fa: pop    rbx
    0x259a9fb: jmp    1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    */
    throw "TODO: reconstruct 0x259a9d0";
}
// XP2 pending 0x2436980
GameEffects::Effects::AttachModifierToAdjacentPlotUnits::~AttachModifierToAdjacentPlotUnits() {
    /* XP2 assembly
    0x2436980: push   rbx
    0x2436981: mov    rbx,rdi
    0x2436984: mov    rax,QWORD PTR [rip+0x16e9785]        # 3b20110 <vtable for GameEffects::Effects::AttachModifierToAdjacentPlotUnits+0xcba48>
    0x243698b: add    rax,0x10
    0x243698f: mov    QWORD PTR [rbx],rax
    0x2436992: lea    rdi,[rbx+0x28]
    0x2436996: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x243699b: lea    rdi,[rbx+0x10]
    0x243699f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24369a4: mov    rdi,rbx
    0x24369a7: pop    rbx
    0x24369a8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436980";
}
// XP2 pending 0x24369b0
GameEffects::Effects::AttachModifierToAdjacentPlotUnits::~AttachModifierToAdjacentPlotUnits() {
    /* XP2 assembly
    0x24369b0: push   rbx
    0x24369b1: mov    rbx,rdi
    0x24369b4: call   1e73fa0 <GameEffects::Effects::AttachModifierToAdjacentPlotUnits::~AttachModifierToAdjacentPlotUnits()@plt>
    0x24369b9: mov    rdi,rbx
    0x24369bc: pop    rbx
    0x24369bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24369b0";
}
// XP2 pending 0x23aad10
const char * GameEffects::Effects::AttachModifierToAdjacentPlotUnits::GetTypeName() {
    /* XP2 assembly
    0x23aad10: lea    rax,[rip+0xaf434e]        # 2e9f065 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9935>
    0x23aad17: ret
    */
    throw "TODO: reconstruct 0x23aad10";
}
// XP2 pending 0x23aad20
void GameEffects::Effects::AttachModifierToAdjacentPlotUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aad20: push   rbx
    0x23aad21: mov    rbx,rdi
    0x23aad24: lea    rsi,[rip+0xaf4372]        # 2e9f09d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x996d>
    0x23aad2b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23aad30: lea    rsi,[rip+0xaf4388]        # 2e9f0bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x998f>
    0x23aad37: mov    rdi,rbx
    0x23aad3a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23aad3f: lea    rsi,[rip+0xaf65fc]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23aad46: mov    rdi,rbx
    0x23aad49: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aad4e: lea    rsi,[rip+0xbd4d08]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23aad55: mov    rdi,rax
    0x23aad58: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aad5d: mov    rdi,rax
    0x23aad60: pop    rbx
    0x23aad61: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23aad20";
}
// XP2 pending 0x23aad70
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23aad70: push   r15
    0x23aad72: push   r14
    0x23aad74: push   r12
    0x23aad76: push   rbx
    0x23aad77: sub    rsp,0x58
    0x23aad7b: mov    r15,rsi
    0x23aad7e: mov    r12,rdi
    0x23aad81: lea    rdi,[rsp+0x38]
    0x23aad86: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23aad8b: mov    rax,QWORD PTR [r15]
    0x23aad8e: mov    QWORD PTR [r12+0x8],rax
    0x23aad93: lea    rsi,[rip+0xaf65a8]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23aad9a: lea    rdi,[rsp+0x28]
    0x23aad9f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23aada4: mov    rdx,QWORD PTR [rsp+0x28]
    0x23aada9: mov    rcx,QWORD PTR [rsp+0x30]
    0x23aadae: lea    r8,[rip+0xa51f9d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x23aadb5: lea    rdi,[rsp+0x10]
    0x23aadba: lea    rsi,[rsp+0x38]
    0x23aadbf: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23aadc4: lea    r14,[r12+0x10]
    0x23aadc9: test   BYTE PTR [r12+0x10],0x1
    0x23aadcf: jne    23aadea
    0x23aadd1: lea    rdi,[r14+0x1]
    0x23aadd5: mov    BYTE PTR [rsp+0xf],0x0
    0x23aadda: lea    rsi,[rsp+0xf]
    0x23aaddf: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23aade4: mov    BYTE PTR [r14],0x0
    0x23aade8: jmp    23aae07
    0x23aadea: mov    rdi,QWORD PTR [r12+0x20]
    0x23aadef: mov    BYTE PTR [rsp+0xf],0x0
    0x23aadf4: lea    rsi,[rsp+0xf]
    0x23aadf9: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23aadfe: mov    QWORD PTR [r12+0x18],0x0
    0x23aae07: xor    esi,esi
    0x23aae09: mov    rdi,r14
    0x23aae0c: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23aae11: mov    rax,QWORD PTR [rsp+0x20]
    0x23aae16: mov    QWORD PTR [r14+0x10],rax
    0x23aae1a: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x23aae1f: movups XMMWORD PTR [r14],xmm0
    0x23aae23: xorps  xmm0,xmm0
    0x23aae26: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23aae2b: mov    QWORD PTR [rsp+0x20],0x0
    0x23aae34: lea    rdi,[rsp+0x10]
    0x23aae39: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23aae3e: mov    rdi,QWORD PTR [r15+0x8]
    0x23aae42: mov    rax,QWORD PTR [rdi]
    0x23aae45: call   QWORD PTR [rax+0x50]
    0x23aae48: lea    rbx,[r12+0x28]
    0x23aae4d: cmp    rbx,rax
    0x23aae50: je     23aae61
    0x23aae52: mov    rsi,QWORD PTR [rax]
    0x23aae55: mov    rdx,QWORD PTR [rax+0x8]
    0x23aae59: mov    rdi,rbx
    0x23aae5c: call   1f777d0 <std::__1::enable_if<__is_forward_iterator<GameEffects::ArgumentDefinition*>::value&&is_constructible<GameEffects::ArgumentDefinition, std::__1::iterator_traits<GameEffects::ArgumentDefinition*>::reference>::value, void>::type std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::assign<GameEffects::ArgumentDefinition*>(GameEffects::ArgumentDefinition*, GameEffects::ArgumentDefinition*)@plt>
    0x23aae61: mov    rdi,QWORD PTR [r12+0x28]
    0x23aae66: mov    rsi,QWORD PTR [r12+0x30]
    0x23aae6b: call   23aaee0 <std::__1::__wrap_iter<GameEffects::ArgumentDefinition*> std::__1::remove_if<std::__1::__wrap_iter<GameEffects::ArgumentDefinition*>, GameEffects::Effects::AttachModifierToAdjacentPlotUnits::Initialize(GameEffects::EffectParameters const&)::$_386>(std::__1::__wrap_iter<GameEffects::ArgumentDefinition*>, std::__1::__wrap_iter<GameEffects::ArgumentDefinition*>, GameEffects::Effects::AttachModifierToAdjacentPlotUnits::Initialize(GameEffects::EffectParameters const&)::$_386)>
    0x23aae70: mov    rdx,QWORD PTR [r12+0x30]
    0x23aae75: mov    rdi,rbx
    0x23aae78: mov    rsi,rax
    0x23aae7b: call   1f09b80 <std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::erase(std::__1::__wrap_iter<GameEffects::ArgumentDefinition const*>, std::__1::__wrap_iter<GameEffects::ArgumentDefinition const*>)@plt>
    0x23aae80: cmp    QWORD PTR [r12+0x8],0x0
    0x23aae86: je     23aae96
    0x23aae88: mov    al,BYTE PTR [r14]
    0x23aae8b: test   al,0x1
    0x23aae8d: jne    23aae9a
    0x23aae8f: shr    al,1
    0x23aae91: movzx  eax,al
    0x23aae94: jmp    23aae9f
    0x23aae96: xor    ebx,ebx
    0x23aae98: jmp    23aaea5
    0x23aae9a: mov    rax,QWORD PTR [r12+0x18]
    0x23aae9f: test   rax,rax
    0x23aaea2: setne  bl
    0x23aaea5: lea    rdi,[rsp+0x38]
    0x23aaeaa: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23aaeaf: mov    eax,ebx
    0x23aaeb1: add    rsp,0x58
    0x23aaeb5: pop    rbx
    0x23aaeb6: pop    r12
    0x23aaeb8: pop    r14
    0x23aaeba: pop    r15
    0x23aaebc: ret
    0x23aaebd: jmp    23aaec9
    0x23aaebf: mov    rdi,rax
    0x23aaec2: call   1fcd1f0 <__clang_call_terminate>
    0x23aaec7: jmp    23aaec9
    0x23aaec9: mov    rbx,rax
    0x23aaecc: lea    rdi,[rsp+0x38]
    0x23aaed1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23aaed6: mov    rdi,rbx
    0x23aaed9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23aad70";
}
// XP2 pending 0x23aaf50
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23aaf50: push   rbp
    0x23aaf51: push   r15
    0x23aaf53: push   r14
    0x23aaf55: push   r13
    0x23aaf57: push   r12
    0x23aaf59: push   rbx
    0x23aaf5a: sub    rsp,0x98
    0x23aaf61: mov    r15,rdi
    0x23aaf64: mov    rdi,QWORD PTR [rsi]
    0x23aaf67: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x23aaf6c: mov    r13,rax
    0x23aaf6f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x23aaf74: mov    rbx,rax
    0x23aaf77: test   r13,r13
    0x23aaf7a: je     23ab1d1
    0x23aaf80: cmp    QWORD PTR [r15+0x8],0x0
    0x23aaf85: je     23ab1d1
    0x23aaf8b: mov    rax,QWORD PTR [r13+0x0]
    0x23aaf8f: lea    r14,[rsp+0x58]
    0x23aaf94: mov    rdi,r14
    0x23aaf97: mov    rsi,r13
    0x23aaf9a: call   QWORD PTR [rax+0x10]
    0x23aaf9d: mov    rdi,r14
    0x23aafa0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x23aafa5: xor    r12d,r12d
    0x23aafa8: test   rbx,rbx
    0x23aafab: je     23ab1d4
    0x23aafb1: test   al,al
    0x23aafb3: je     23ab1d4
    0x23aafb9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x23aafbe: mov    rcx,QWORD PTR [rax]
    0x23aafc1: mov    rdi,rax
    0x23aafc4: call   QWORD PTR [rcx+0xc0]
    0x23aafca: mov    r14,rax
    0x23aafcd: lea    rax,[r15+0x28]
    0x23aafd1: mov    QWORD PTR [rsp+0x48],rax
    0x23aafd6: lea    rax,[r15+0x10]
    0x23aafda: mov    QWORD PTR [rsp+0x40],rax
    0x23aafdf: xor    r12d,r12d
    0x23aafe2: lea    rbp,[rsp+0x58]
    0x23aafe7: xor    ecx,ecx
    0x23aafe9: mov    QWORD PTR [rsp+0x20],r13
    0x23aafee: mov    QWORD PTR [rsp+0x18],rbx
    0x23aaff3: mov    rax,QWORD PTR [r13+0x0]
    0x23aaff7: mov    rdi,rbp
    0x23aaffa: mov    rsi,r13
    0x23aaffd: mov    r13,rbx
    0x23ab000: mov    ebx,ecx
    0x23ab002: call   QWORD PTR [rax+0x10]
    0x23ab005: mov    rdi,r13
    0x23ab008: mov    rsi,rbp
    0x23ab00b: mov    DWORD PTR [rsp+0x10],ebx
    0x23ab00f: mov    edx,ebx
    0x23ab011: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x23ab016: mov    QWORD PTR [rsp+0x30],rax
    0x23ab01b: test   rax,rax
    0x23ab01e: mov    DWORD PTR [rsp+0xc],r12d
    0x23ab023: je     23ab1b0
    0x23ab029: mov    rdi,r14
    0x23ab02c: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x23ab031: test   eax,eax
    0x23ab033: jle    23ab1b0
    0x23ab039: xor    ebx,ebx
    0x23ab03b: mov    QWORD PTR [rsp+0x28],r14
    0x23ab040: mov    QWORD PTR [rsp+0x38],r15
    0x23ab045: mov    rdi,rbp
    0x23ab048: mov    rsi,QWORD PTR [rsp+0x30]
    0x23ab04d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x23ab052: mov    rdi,r14
    0x23ab055: mov    rsi,rbp
    0x23ab058: mov    DWORD PTR [rsp+0x14],ebx
    0x23ab05c: mov    edx,ebx
    0x23ab05e: call   1f934b0 <GameCore::Map::UnitContainer::GetUnitsByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x23ab063: mov    rbx,rax
    0x23ab066: mov    rdi,rbx
    0x23ab069: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x23ab06e: mov    r12,rax
    0x23ab071: mov    rdi,rbx
    0x23ab074: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x23ab079: cmp    r12,rax
    0x23ab07c: je     23ab185
    0x23ab082: mov    QWORD PTR [rsp+0x50],rbx
    0x23ab087: nop    WORD PTR [rax+rax*1+0x0]
    0x23ab090: mov    rdi,r12
    0x23ab093: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x23ab098: test   al,al
    0x23ab09a: je     23ab170
    0x23ab0a0: mov    rdi,r12
    0x23ab0a3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23ab0a8: mov    edi,eax
    0x23ab0aa: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23ab0af: mov    rdi,rax
    0x23ab0b2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23ab0b7: mov    rbp,rax
    0x23ab0ba: mov    rdi,r12
    0x23ab0bd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23ab0c2: mov    rdi,rbp
    0x23ab0c5: mov    esi,eax
    0x23ab0c7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x23ab0cc: mov    r14,rax
    0x23ab0cf: test   r14,r14
    0x23ab0d2: je     23ab163
    0x23ab0d8: mov    rdi,QWORD PTR [r15+0x8]
    0x23ab0dc: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23ab0e1: mov    r15,rax
    0x23ab0e4: lea    r13,[rsp+0x70]
    0x23ab0e9: mov    rdi,r13
    0x23ab0ec: mov    rsi,r14
    0x23ab0ef: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23ab0f4: lea    r14,[rsp+0x80]
    0x23ab0fc: mov    rdi,r14
    0x23ab0ff: mov    rsi,QWORD PTR [rsp+0x48]
    0x23ab104: call   1e6cc80 <std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::vector(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&)@plt>
    0x23ab109: mov    r9d,0x1
    0x23ab10f: lea    rbp,[rsp+0x58]
    0x23ab114: mov    rdi,rbp
    0x23ab117: mov    rsi,r15
    0x23ab11a: mov    rdx,r13
    0x23ab11d: mov    rcx,QWORD PTR [rsp+0x40]
    0x23ab122: mov    r8,r14
    0x23ab125: call   1f71840 <GameEffects::ModifierSystem::AttachModifier(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >, bool)@plt>
    0x23ab12a: mov    rdi,r14
    0x23ab12d: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23ab132: mov    rdi,r13
    0x23ab135: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab13a: cmp    DWORD PTR [rsp+0x58],0x0
    0x23ab13f: sete   al
    0x23ab142: mov    ecx,DWORD PTR [rsp+0xc]
    0x23ab146: and    cl,0x1
    0x23ab149: or     cl,al
    0x23ab14b: mov    DWORD PTR [rsp+0xc],ecx
    0x23ab14f: mov    rdi,rbp
    0x23ab152: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x23ab157: mov    r15,QWORD PTR [rsp+0x38]
    0x23ab15c: mov    rbx,QWORD PTR [rsp+0x50]
    0x23ab161: jmp    23ab170
    0x23ab163: lea    rbp,[rsp+0x58]
    0x23ab168: nop    DWORD PTR [rax+rax*1+0x0]
    0x23ab170: add    r12,0x8
    0x23ab174: mov    rdi,rbx
    0x23ab177: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x23ab17c: cmp    r12,rax
    0x23ab17f: jne    23ab090
    0x23ab185: mov    ebx,DWORD PTR [rsp+0x14]
    0x23ab189: add    ebx,0x1
    0x23ab18c: mov    r14,QWORD PTR [rsp+0x28]
    0x23ab191: mov    rdi,r14
    0x23ab194: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x23ab199: cmp    ebx,eax
    0x23ab19b: jl     23ab045
    0x23ab1a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23ab1b0: mov    ecx,DWORD PTR [rsp+0x10]
    0x23ab1b4: add    ecx,0x1
    0x23ab1b7: cmp    ecx,0x6
    0x23ab1ba: mov    r13,QWORD PTR [rsp+0x20]
    0x23ab1bf: mov    rbx,QWORD PTR [rsp+0x18]
    0x23ab1c4: mov    r12d,DWORD PTR [rsp+0xc]
    0x23ab1c9: jb     23aaff3
    0x23ab1cf: jmp    23ab1d4
    0x23ab1d1: xor    r12d,r12d
    0x23ab1d4: and    r12b,0x1
    0x23ab1d8: mov    eax,r12d
    0x23ab1db: add    rsp,0x98
    0x23ab1e2: pop    rbx
    0x23ab1e3: pop    r12
    0x23ab1e5: pop    r13
    0x23ab1e7: pop    r14
    0x23ab1e9: pop    r15
    0x23ab1eb: pop    rbp
    0x23ab1ec: ret
    0x23ab1ed: mov    rbx,rax
    0x23ab1f0: lea    rdi,[rsp+0x80]
    0x23ab1f8: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23ab1fd: jmp    23ab202
    0x23ab1ff: mov    rbx,rax
    0x23ab202: lea    rdi,[rsp+0x70]
    0x23ab207: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab20c: mov    rdi,rbx
    0x23ab20f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23aaf50";
}
// XP2 pending 0x23ab220
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23ab220: xor    eax,eax
    0x23ab222: ret
    */
    throw "TODO: reconstruct 0x23ab220";
}
// XP2 pending 0x23ab230
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::SupportsRemove() const {
    /* XP2 assembly
    0x23ab230: xor    eax,eax
    0x23ab232: ret
    */
    throw "TODO: reconstruct 0x23ab230";
}
#endif // XP2 scaffold
