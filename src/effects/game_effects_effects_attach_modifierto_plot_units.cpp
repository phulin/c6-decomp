
#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierPlotUnitsEffect
// XP2 pending 0x259af80
GameEffects::Effects::AttachModifierPlotUnitsEffect::AttachModifierPlotUnitsEffect() {
    /* XP2 assembly
    0x259af80: push   rbx
    0x259af81: mov    rbx,rdi
    0x259af84: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x259af89: mov    rax,QWORD PTR [rip+0x1573ce8]        # 3b0ec78 <vtable for GameEffects::Effects::AttachModifierPlotUnitsEffect+0xba520>
    0x259af90: add    rax,0x10
    0x259af94: mov    QWORD PTR [rbx],rax
    0x259af97: xorps  xmm0,xmm0
    0x259af9a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x259af9e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x259afa2: movups XMMWORD PTR [rbx+0x10],xmm0
    0x259afa6: lea    rdi,[rbx+0x38]
    0x259afaa: pop    rbx
    0x259afab: jmp    1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    */
    throw "TODO: reconstruct 0x259af80";
}
// XP2 pending 0x24369d0
GameEffects::Effects::AttachModifierPlotUnitsEffect::~AttachModifierPlotUnitsEffect() {
    /* XP2 assembly
    0x24369d0: push   rbx
    0x24369d1: mov    rbx,rdi
    0x24369d4: mov    rax,QWORD PTR [rip+0x16d829d]        # 3b0ec78 <vtable for GameEffects::Effects::AttachModifierPlotUnitsEffect+0xba520>
    0x24369db: add    rax,0x10
    0x24369df: mov    QWORD PTR [rbx],rax
    0x24369e2: lea    rdi,[rbx+0x28]
    0x24369e6: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x24369eb: lea    rdi,[rbx+0x10]
    0x24369ef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24369f4: mov    rdi,rbx
    0x24369f7: pop    rbx
    0x24369f8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24369d0";
}
// XP2 pending 0x2436a00
GameEffects::Effects::AttachModifierPlotUnitsEffect::~AttachModifierPlotUnitsEffect() {
    /* XP2 assembly
    0x2436a00: push   rbx
    0x2436a01: mov    rbx,rdi
    0x2436a04: call   1f117f0 <GameEffects::Effects::AttachModifierPlotUnitsEffect::~AttachModifierPlotUnitsEffect()@plt>
    0x2436a09: mov    rdi,rbx
    0x2436a0c: pop    rbx
    0x2436a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436a00";
}
// XP2 pending 0x23ab240
const char * GameEffects::Effects::AttachModifierPlotUnitsEffect::GetTypeName() {
    /* XP2 assembly
    0x23ab240: lea    rax,[rip+0xaf3ecf]        # 2e9f116 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x99e6>
    0x23ab247: ret
    */
    throw "TODO: reconstruct 0x23ab240";
}
// XP2 pending 0x23ab250
void GameEffects::Effects::AttachModifierPlotUnitsEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ab250: push   rbx
    0x23ab251: mov    rbx,rdi
    0x23ab254: lea    rsi,[rip+0xaee50d]        # 2e99768 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4038>
    0x23ab25b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23ab260: lea    rsi,[rip+0xaf3ede]        # 2e9f145 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a15>
    0x23ab267: mov    rdi,rbx
    0x23ab26a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23ab26f: lea    rsi,[rip+0xaf60cc]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23ab276: mov    rdi,rbx
    0x23ab279: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ab27e: lea    rsi,[rip+0xbd47d8]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23ab285: mov    rdi,rax
    0x23ab288: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ab28d: mov    rdi,rax
    0x23ab290: pop    rbx
    0x23ab291: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23ab250";
}
// XP2 pending 0x23ab2a0
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23ab2a0: push   r15
    0x23ab2a2: push   r14
    0x23ab2a4: push   r12
    0x23ab2a6: push   rbx
    0x23ab2a7: sub    rsp,0x58
    0x23ab2ab: mov    r15,rsi
    0x23ab2ae: mov    r12,rdi
    0x23ab2b1: lea    rdi,[rsp+0x38]
    0x23ab2b6: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23ab2bb: mov    rax,QWORD PTR [r15]
    0x23ab2be: mov    QWORD PTR [r12+0x8],rax
    0x23ab2c3: lea    rsi,[rip+0xaf6078]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23ab2ca: lea    rdi,[rsp+0x28]
    0x23ab2cf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ab2d4: mov    rdx,QWORD PTR [rsp+0x28]
    0x23ab2d9: mov    rcx,QWORD PTR [rsp+0x30]
    0x23ab2de: lea    r8,[rip+0xa51a6d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x23ab2e5: lea    rdi,[rsp+0x10]
    0x23ab2ea: lea    rsi,[rsp+0x38]
    0x23ab2ef: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23ab2f4: lea    r14,[r12+0x10]
    0x23ab2f9: test   BYTE PTR [r12+0x10],0x1
    0x23ab2ff: jne    23ab31a
    0x23ab301: lea    rdi,[r14+0x1]
    0x23ab305: mov    BYTE PTR [rsp+0xf],0x0
    0x23ab30a: lea    rsi,[rsp+0xf]
    0x23ab30f: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23ab314: mov    BYTE PTR [r14],0x0
    0x23ab318: jmp    23ab337
    0x23ab31a: mov    rdi,QWORD PTR [r12+0x20]
    0x23ab31f: mov    BYTE PTR [rsp+0xf],0x0
    0x23ab324: lea    rsi,[rsp+0xf]
    0x23ab329: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23ab32e: mov    QWORD PTR [r12+0x18],0x0
    0x23ab337: xor    esi,esi
    0x23ab339: mov    rdi,r14
    0x23ab33c: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23ab341: mov    rax,QWORD PTR [rsp+0x20]
    0x23ab346: mov    QWORD PTR [r14+0x10],rax
    0x23ab34a: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x23ab34f: movups XMMWORD PTR [r14],xmm0
    0x23ab353: xorps  xmm0,xmm0
    0x23ab356: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23ab35b: mov    QWORD PTR [rsp+0x20],0x0
    0x23ab364: lea    rdi,[rsp+0x10]
    0x23ab369: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23ab36e: mov    rdi,QWORD PTR [r15+0x8]
    0x23ab372: mov    rax,QWORD PTR [rdi]
    0x23ab375: call   QWORD PTR [rax+0x50]
    0x23ab378: lea    rbx,[r12+0x28]
    0x23ab37d: cmp    rbx,rax
    0x23ab380: je     23ab391
    0x23ab382: mov    rsi,QWORD PTR [rax]
    0x23ab385: mov    rdx,QWORD PTR [rax+0x8]
    0x23ab389: mov    rdi,rbx
    0x23ab38c: call   1f777d0 <std::__1::enable_if<__is_forward_iterator<GameEffects::ArgumentDefinition*>::value&&is_constructible<GameEffects::ArgumentDefinition, std::__1::iterator_traits<GameEffects::ArgumentDefinition*>::reference>::value, void>::type std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::assign<GameEffects::ArgumentDefinition*>(GameEffects::ArgumentDefinition*, GameEffects::ArgumentDefinition*)@plt>
    0x23ab391: mov    rdi,QWORD PTR [r12+0x28]
    0x23ab396: mov    rsi,QWORD PTR [r12+0x30]
    0x23ab39b: call   23ab410 <std::__1::__wrap_iter<GameEffects::ArgumentDefinition*> std::__1::remove_if<std::__1::__wrap_iter<GameEffects::ArgumentDefinition*>, GameEffects::Effects::AttachModifierPlotUnitsEffect::Initialize(GameEffects::EffectParameters const&)::$_387>(std::__1::__wrap_iter<GameEffects::ArgumentDefinition*>, std::__1::__wrap_iter<GameEffects::ArgumentDefinition*>, GameEffects::Effects::AttachModifierPlotUnitsEffect::Initialize(GameEffects::EffectParameters const&)::$_387)>
    0x23ab3a0: mov    rdx,QWORD PTR [r12+0x30]
    0x23ab3a5: mov    rdi,rbx
    0x23ab3a8: mov    rsi,rax
    0x23ab3ab: call   1f09b80 <std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::erase(std::__1::__wrap_iter<GameEffects::ArgumentDefinition const*>, std::__1::__wrap_iter<GameEffects::ArgumentDefinition const*>)@plt>
    0x23ab3b0: cmp    QWORD PTR [r12+0x8],0x0
    0x23ab3b6: je     23ab3c6
    0x23ab3b8: mov    al,BYTE PTR [r14]
    0x23ab3bb: test   al,0x1
    0x23ab3bd: jne    23ab3ca
    0x23ab3bf: shr    al,1
    0x23ab3c1: movzx  eax,al
    0x23ab3c4: jmp    23ab3cf
    0x23ab3c6: xor    ebx,ebx
    0x23ab3c8: jmp    23ab3d5
    0x23ab3ca: mov    rax,QWORD PTR [r12+0x18]
    0x23ab3cf: test   rax,rax
    0x23ab3d2: setne  bl
    0x23ab3d5: lea    rdi,[rsp+0x38]
    0x23ab3da: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ab3df: mov    eax,ebx
    0x23ab3e1: add    rsp,0x58
    0x23ab3e5: pop    rbx
    0x23ab3e6: pop    r12
    0x23ab3e8: pop    r14
    0x23ab3ea: pop    r15
    0x23ab3ec: ret
    0x23ab3ed: jmp    23ab3f9
    0x23ab3ef: mov    rdi,rax
    0x23ab3f2: call   1fcd1f0 <__clang_call_terminate>
    0x23ab3f7: jmp    23ab3f9
    0x23ab3f9: mov    rbx,rax
    0x23ab3fc: lea    rdi,[rsp+0x38]
    0x23ab401: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ab406: mov    rdi,rbx
    0x23ab409: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ab2a0";
}
// XP2 pending 0x23ab480
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23ab480: push   rbp
    0x23ab481: push   r15
    0x23ab483: push   r14
    0x23ab485: push   r13
    0x23ab487: push   r12
    0x23ab489: push   rbx
    0x23ab48a: sub    rsp,0x78
    0x23ab48e: mov    r14,rdi
    0x23ab491: mov    rdi,QWORD PTR [rsi]
    0x23ab494: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x23ab499: mov    rbx,rax
    0x23ab49c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x23ab4a1: mov    r15,rax
    0x23ab4a4: test   rbx,rbx
    0x23ab4a7: je     23ab686
    0x23ab4ad: cmp    QWORD PTR [r14+0x8],0x0
    0x23ab4b2: je     23ab686
    0x23ab4b8: mov    rax,QWORD PTR [rbx]
    0x23ab4bb: lea    rbp,[rsp+0x38]
    0x23ab4c0: mov    rdi,rbp
    0x23ab4c3: mov    rsi,rbx
    0x23ab4c6: call   QWORD PTR [rax+0x10]
    0x23ab4c9: mov    rdi,rbp
    0x23ab4cc: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x23ab4d1: xor    ecx,ecx
    0x23ab4d3: test   r15,r15
    0x23ab4d6: je     23ab688
    0x23ab4dc: test   al,al
    0x23ab4de: je     23ab688
    0x23ab4e4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x23ab4e9: mov    rcx,QWORD PTR [rax]
    0x23ab4ec: mov    rdi,rax
    0x23ab4ef: call   QWORD PTR [rcx+0xc0]
    0x23ab4f5: mov    r15,rax
    0x23ab4f8: mov    rdi,r15
    0x23ab4fb: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x23ab500: xor    ebp,ebp
    0x23ab502: test   eax,eax
    0x23ab504: jle    23ab699
    0x23ab50a: lea    rax,[r14+0x28]
    0x23ab50e: mov    QWORD PTR [rsp+0x30],rax
    0x23ab513: lea    rax,[r14+0x10]
    0x23ab517: mov    QWORD PTR [rsp+0x28],rax
    0x23ab51c: xor    r12d,r12d
    0x23ab51f: mov    QWORD PTR [rsp+0x18],rbx
    0x23ab524: mov    QWORD PTR [rsp+0x10],r15
    0x23ab529: mov    QWORD PTR [rsp+0x20],r14
    0x23ab52e: mov    rax,QWORD PTR [rbx]
    0x23ab531: lea    r13,[rsp+0x38]
    0x23ab536: mov    rdi,r13
    0x23ab539: mov    rsi,rbx
    0x23ab53c: call   QWORD PTR [rax+0x10]
    0x23ab53f: mov    rdi,r15
    0x23ab542: mov    rsi,r13
    0x23ab545: mov    DWORD PTR [rsp+0xc],ebp
    0x23ab549: mov    edx,ebp
    0x23ab54b: call   1f934b0 <GameCore::Map::UnitContainer::GetUnitsByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x23ab550: mov    r13,rax
    0x23ab553: mov    rdi,r13
    0x23ab556: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x23ab55b: mov    r15,rax
    0x23ab55e: mov    rdi,r13
    0x23ab561: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x23ab566: cmp    r15,rax
    0x23ab569: mov    DWORD PTR [rsp+0x8],r12d
    0x23ab56e: je     23ab65e
    0x23ab574: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23ab580: mov    rdi,r15
    0x23ab583: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x23ab588: test   al,al
    0x23ab58a: je     23ab649
    0x23ab590: mov    rdi,r15
    0x23ab593: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23ab598: mov    edi,eax
    0x23ab59a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23ab59f: mov    rdi,rax
    0x23ab5a2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23ab5a7: mov    rbx,rax
    0x23ab5aa: mov    rdi,r15
    0x23ab5ad: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23ab5b2: mov    rdi,rbx
    0x23ab5b5: mov    esi,eax
    0x23ab5b7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x23ab5bc: mov    r12,rax
    0x23ab5bf: test   r12,r12
    0x23ab5c2: je     23ab649
    0x23ab5c8: mov    rdi,QWORD PTR [r14+0x8]
    0x23ab5cc: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23ab5d1: mov    r14,rax
    0x23ab5d4: lea    rbx,[rsp+0x50]
    0x23ab5d9: mov    rdi,rbx
    0x23ab5dc: mov    rsi,r12
    0x23ab5df: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x23ab5e4: lea    r12,[rsp+0x60]
    0x23ab5e9: mov    rdi,r12
    0x23ab5ec: mov    rsi,QWORD PTR [rsp+0x30]
    0x23ab5f1: call   1e6cc80 <std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::vector(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&)@plt>
    0x23ab5f6: mov    r9d,0x1
    0x23ab5fc: lea    rbp,[rsp+0x38]
    0x23ab601: mov    rdi,rbp
    0x23ab604: mov    rsi,r14
    0x23ab607: mov    rdx,rbx
    0x23ab60a: mov    rcx,QWORD PTR [rsp+0x28]
    0x23ab60f: mov    r8,r12
    0x23ab612: call   1f71840 <GameEffects::ModifierSystem::AttachModifier(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >, bool)@plt>
    0x23ab617: mov    rdi,r12
    0x23ab61a: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23ab61f: mov    rdi,rbx
    0x23ab622: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab627: cmp    DWORD PTR [rsp+0x38],0x0
    0x23ab62c: sete   al
    0x23ab62f: mov    ecx,DWORD PTR [rsp+0x8]
    0x23ab633: and    cl,0x1
    0x23ab636: or     cl,al
    0x23ab638: mov    DWORD PTR [rsp+0x8],ecx
    0x23ab63c: mov    rdi,rbp
    0x23ab63f: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x23ab644: mov    r14,QWORD PTR [rsp+0x20]
    0x23ab649: add    r15,0x8
    0x23ab64d: mov    rdi,r13
    0x23ab650: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x23ab655: cmp    r15,rax
    0x23ab658: jne    23ab580
    0x23ab65e: mov    r12d,DWORD PTR [rsp+0x8]
    0x23ab663: mov    ebp,DWORD PTR [rsp+0xc]
    0x23ab667: add    ebp,0x1
    0x23ab66a: mov    r15,QWORD PTR [rsp+0x10]
    0x23ab66f: mov    rdi,r15
    0x23ab672: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x23ab677: cmp    ebp,eax
    0x23ab679: mov    rbx,QWORD PTR [rsp+0x18]
    0x23ab67e: jl     23ab52e
    0x23ab684: jmp    23ab69c
    0x23ab686: xor    ecx,ecx
    0x23ab688: mov    eax,ecx
    0x23ab68a: add    rsp,0x78
    0x23ab68e: pop    rbx
    0x23ab68f: pop    r12
    0x23ab691: pop    r13
    0x23ab693: pop    r14
    0x23ab695: pop    r15
    0x23ab697: pop    rbp
    0x23ab698: ret
    0x23ab699: xor    r12d,r12d
    0x23ab69c: mov    ecx,r12d
    0x23ab69f: and    cl,0x1
    0x23ab6a2: jmp    23ab688
    0x23ab6a4: mov    rbx,rax
    0x23ab6a7: lea    rdi,[rsp+0x60]
    0x23ab6ac: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23ab6b1: jmp    23ab6b6
    0x23ab6b3: mov    rbx,rax
    0x23ab6b6: lea    rdi,[rsp+0x50]
    0x23ab6bb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ab6c0: mov    rdi,rbx
    0x23ab6c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ab480";
}
// XP2 pending 0x23ab6d0
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23ab6d0: xor    eax,eax
    0x23ab6d2: ret
    */
    throw "TODO: reconstruct 0x23ab6d0";
}
// XP2 pending 0x23ab6e0
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::SupportsRemove() const {
    /* XP2 assembly
    0x23ab6e0: xor    eax,eax
    0x23ab6e2: ret
    */
    throw "TODO: reconstruct 0x23ab6e0";
}
#endif // XP2 scaffold
