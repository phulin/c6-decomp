
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGlobalWMDStockpile
// XP2 pending 0x2437950
GameEffects::Effects::AdjustGlobalWMDStockpile::~AdjustGlobalWMDStockpile() {
    /* XP2 assembly
    0x2437950: push   rbx
    0x2437951: mov    rbx,rdi
    0x2437954: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437959: mov    rdi,rbx
    0x243795c: pop    rbx
    0x243795d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437950";
}
// XP2 pending 0x25f3080
GameEffects::Effects::AdjustGlobalWMDStockpile::AdjustGlobalWMDStockpile() {
    /* XP2 assembly
    0x25f3080: push   rbx
    0x25f3081: mov    rbx,rdi
    0x25f3084: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f3089: mov    rax,QWORD PTR [rip+0x151ec10]        # 3b11ca0 <vtable for GameEffects::Effects::AdjustGlobalWMDStockpile+0xb81f8>
    0x25f3090: add    rax,0x10
    0x25f3094: mov    QWORD PTR [rbx],rax
    0x25f3097: pop    rbx
    0x25f3098: ret
    */
    throw "TODO: reconstruct 0x25f3080";
}
// XP2 pending 0x23d0560
const char * GameEffects::Effects::AdjustGlobalWMDStockpile::GetTypeName() {
    /* XP2 assembly
    0x23d0560: lea    rax,[rip+0xad21ae]        # 2ea2715 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfe5>
    0x23d0567: ret
    */
    throw "TODO: reconstruct 0x23d0560";
}
// XP2 pending 0x23d0570
void GameEffects::Effects::AdjustGlobalWMDStockpile::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0570: push   rbx
    0x23d0571: mov    rbx,rdi
    0x23d0574: lea    rsi,[rip+0xad21bd]        # 2ea2738 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd008>
    0x23d057b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d0580: mov    rdi,rbx
    0x23d0583: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d0588: lea    rsi,[rip+0xad21c2]        # 2ea2751 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd021>
    0x23d058f: mov    rdi,rbx
    0x23d0592: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d0597: lea    rsi,[rip+0xad22d2]        # 2ea2870 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd140>
    0x23d059e: mov    rdi,rbx
    0x23d05a1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d05a6: lea    rsi,[rip+0xad22ce]        # 2ea287b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd14b>
    0x23d05ad: mov    rdi,rax
    0x23d05b0: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d05b5: lea    rsi,[rip+0xac7a27]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23d05bc: mov    rdi,rax
    0x23d05bf: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d05c4: lea    rsi,[rip+0xac8b25]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23d05cb: mov    rdi,rax
    0x23d05ce: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23d05d3: lea    rsi,[rip+0xac85dc]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d05da: mov    rdi,rbx
    0x23d05dd: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d05e2: lea    rsi,[rip+0xad22df]        # 2ea28c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd198>
    0x23d05e9: mov    rdi,rax
    0x23d05ec: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d05f1: lea    rsi,[rip+0xbafef4]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d05f8: mov    rdi,rax
    0x23d05fb: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d0600: xor    esi,esi
    0x23d0602: mov    rdi,rax
    0x23d0605: pop    rbx
    0x23d0606: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23d0570";
}
// XP2 pending 0x23d0610
bool GameEffects::Effects::AdjustGlobalWMDStockpile::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d0610: push   rbx
    0x23d0611: sub    rsp,0x50
    0x23d0615: mov    rbx,rdi
    0x23d0618: lea    rdi,[rsp+0x30]
    0x23d061d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d0622: lea    rsi,[rip+0xad2247]        # 2ea2870 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd140>
    0x23d0629: lea    rdi,[rsp+0x20]
    0x23d062e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d0633: mov    rsi,QWORD PTR [rsp+0x20]
    0x23d0638: mov    rdx,QWORD PTR [rsp+0x28]
    0x23d063d: lea    rdi,[rsp+0x30]
    0x23d0642: xor    ecx,ecx
    0x23d0644: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23d0649: mov    BYTE PTR [rbx+0x8],al
    0x23d064c: lea    rsi,[rip+0xac8563]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d0653: lea    rdi,[rsp+0x10]
    0x23d0658: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d065d: mov    rdi,rsp
    0x23d0660: xor    esi,esi
    0x23d0662: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d0667: mov    rdx,QWORD PTR [rsp+0x10]
    0x23d066c: mov    rcx,QWORD PTR [rsp+0x18]
    0x23d0671: lea    rdi,[rsp+0x8]
    0x23d0676: lea    rsi,[rsp+0x30]
    0x23d067b: mov    r8,rsp
    0x23d067e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d0683: lea    rdi,[rsp+0x8]
    0x23d0688: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d068d: mov    DWORD PTR [rbx+0xc],eax
    0x23d0690: lea    rdi,[rsp+0x30]
    0x23d0695: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d069a: mov    al,0x1
    0x23d069c: add    rsp,0x50
    0x23d06a0: pop    rbx
    0x23d06a1: ret
    0x23d06a2: jmp    23d06a6
    0x23d06a4: jmp    23d06a6
    0x23d06a6: mov    rbx,rax
    0x23d06a9: lea    rdi,[rsp+0x30]
    0x23d06ae: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d06b3: mov    rdi,rbx
    0x23d06b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d0610";
}
// XP2 pending 0x23d06c0
bool GameEffects::Effects::AdjustGlobalWMDStockpile::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d06c0: push   rbp
    0x23d06c1: push   r15
    0x23d06c3: push   r14
    0x23d06c5: push   r13
    0x23d06c7: push   r12
    0x23d06c9: push   rbx
    0x23d06ca: sub    rsp,0x58
    0x23d06ce: mov    rbp,rsi
    0x23d06d1: mov    r14,rdi
    0x23d06d4: mov    rdi,rbp
    0x23d06d7: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x23d06dc: mov    r13,rax
    0x23d06df: cmp    BYTE PTR [r14+0x8],0x0
    0x23d06e4: je     23d0768
    0x23d06ea: lea    rbx,[rsp+0x40]
    0x23d06ef: mov    rdi,rbx
    0x23d06f2: mov    rsi,r13
    0x23d06f5: call   1f7bf60 <GameCore::Player::WMDs::GetWMDs() const@plt>
    0x23d06fa: mov    rdi,rbx
    0x23d06fd: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d0702: test   eax,eax
    0x23d0704: je     23d0759
    0x23d0706: xor    ebx,ebx
    0x23d0708: lea    r12,[rsp+0x10]
    0x23d070d: nop    DWORD PTR [rax]
    0x23d0710: mov    edx,DWORD PTR [r14+0xc]
    0x23d0714: mov    rdi,r13
    0x23d0717: mov    esi,ebx
    0x23d0719: call   1e5cff0 <GameCore::Player::WMDs::SetWeaponCount(GameCore::WMDTypes, int)@plt>
    0x23d071e: mov    rdi,rbp
    0x23d0721: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d0726: mov    r15d,eax
    0x23d0729: mov    esi,0xcbdbd67b
    0x23d072e: lea    rdi,[rsp+0x38]
    0x23d0733: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x23d0738: mov    rdx,QWORD PTR [rsp+0x38]
    0x23d073d: mov    rdi,r12
    0x23d0740: mov    esi,r15d
    0x23d0743: call   1e70930 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)@plt>
    0x23d0748: add    ebx,0x1
    0x23d074b: lea    rdi,[rsp+0x40]
    0x23d0750: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d0755: cmp    ebx,eax
    0x23d0757: jb     23d0710
    0x23d0759: lea    rdi,[rsp+0x40]
    0x23d075e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x23d0763: jmp    23d08ac
    0x23d0768: mov    QWORD PTR [rsp+0x8],rbp
    0x23d076d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23d0772: mov    rdi,rax
    0x23d0775: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23d077a: mov    rbp,rax
    0x23d077d: mov    rdi,rbp
    0x23d0780: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23d0785: mov    rbx,rax
    0x23d0788: mov    rdi,rbp
    0x23d078b: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23d0790: mov    QWORD PTR [rsp+0x18],rax
    0x23d0795: cmp    rbx,rax
    0x23d0798: je     23d08ac
    0x23d079e: lea    rbp,[rsp+0x40]
    0x23d07a3: mov    QWORD PTR [rsp+0x20],rbx
    0x23d07a8: mov    rdi,QWORD PTR [rbx]
    0x23d07ab: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x23d07b0: mov    r14,rax
    0x23d07b3: mov    rdi,rbp
    0x23d07b6: mov    rsi,r14
    0x23d07b9: call   1f7bf60 <GameCore::Player::WMDs::GetWMDs() const@plt>
    0x23d07be: mov    rdi,rbp
    0x23d07c1: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d07c6: test   eax,eax
    0x23d07c8: je     23d0890
    0x23d07ce: xor    r12d,r12d
    0x23d07d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23d07e0: mov    rdi,r13
    0x23d07e3: mov    esi,r12d
    0x23d07e6: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x23d07eb: mov    ebx,eax
    0x23d07ed: mov    rdi,r14
    0x23d07f0: mov    esi,r12d
    0x23d07f3: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x23d07f8: mov    r15d,eax
    0x23d07fb: mov    rdi,r14
    0x23d07fe: mov    esi,r12d
    0x23d0801: mov    edx,ebx
    0x23d0803: call   1e5cff0 <GameCore::Player::WMDs::SetWeaponCount(GameCore::WMDTypes, int)@plt>
    0x23d0808: cmp    r15d,ebx
    0x23d080b: jle    23d0840
    0x23d080d: mov    rdi,QWORD PTR [rsp+0x8]
    0x23d0812: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d0817: mov    ebx,eax
    0x23d0819: mov    esi,0xacf669bf
    0x23d081e: lea    rdi,[rsp+0x30]
    0x23d0823: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x23d0828: mov    rdx,QWORD PTR [rsp+0x30]
    0x23d082d: lea    rdi,[rsp+0x10]
    0x23d0832: mov    esi,ebx
    0x23d0834: call   1e70930 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)@plt>
    0x23d0839: jmp    23d086e
    0x23d083b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23d0840: jge    23d086e
    0x23d0842: mov    rdi,QWORD PTR [rsp+0x8]
    0x23d0847: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d084c: mov    ebx,eax
    0x23d084e: mov    esi,0x2e06a051
    0x23d0853: lea    rdi,[rsp+0x28]
    0x23d0858: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x23d085d: mov    rdx,QWORD PTR [rsp+0x28]
    0x23d0862: lea    rdi,[rsp+0x10]
    0x23d0867: mov    esi,ebx
    0x23d0869: call   1e70930 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)@plt>
    0x23d086e: add    r12d,0x1
    0x23d0872: mov    rdi,rbp
    0x23d0875: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d087a: cmp    r12d,eax
    0x23d087d: jb     23d07e0
    0x23d0883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23d0890: mov    rdi,rbp
    0x23d0893: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x23d0898: mov    rbx,QWORD PTR [rsp+0x20]
    0x23d089d: add    rbx,0x8
    0x23d08a1: cmp    rbx,QWORD PTR [rsp+0x18]
    0x23d08a6: jne    23d07a3
    0x23d08ac: mov    al,0x1
    0x23d08ae: add    rsp,0x58
    0x23d08b2: pop    rbx
    0x23d08b3: pop    r12
    0x23d08b5: pop    r13
    0x23d08b7: pop    r14
    0x23d08b9: pop    r15
    0x23d08bb: pop    rbp
    0x23d08bc: ret
    0x23d08bd: jmp    23d08c1
    0x23d08bf: jmp    23d08c1
    0x23d08c1: mov    rbx,rax
    0x23d08c4: lea    rdi,[rsp+0x40]
    0x23d08c9: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x23d08ce: mov    rdi,rbx
    0x23d08d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d06c0";
}
// XP2 pending 0x23d08e0
bool GameEffects::Effects::AdjustGlobalWMDStockpile::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d08e0: xor    eax,eax
    0x23d08e2: ret
    */
    throw "TODO: reconstruct 0x23d08e0";
}
#endif // XP2 scaffold
