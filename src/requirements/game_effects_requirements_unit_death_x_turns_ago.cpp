
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathXTurnsAgo
// XP2 pending 0x2396770
GameEffects::Requirements::UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo() {
    /* XP2 assembly
    0x2396770: push   r15
    0x2396772: push   r14
    0x2396774: push   rbx
    0x2396775: mov    rbx,rdi
    0x2396778: mov    rax,QWORD PTR [rip+0x17823b9]        # 3b18b38 <vtable for GameEffects::Requirements::UnitDeathXTurnsAgo+0xe8b58>
    0x239677f: add    rax,0x10
    0x2396783: mov    QWORD PTR [rbx],rax
    0x2396786: lea    r14,[rbx+0x88]
    0x239678d: mov    rdi,r14
    0x2396790: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2396795: mov    rdi,r14
    0x2396798: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239679d: mov    rdi,rbx
    0x23967a0: pop    rbx
    0x23967a1: pop    r14
    0x23967a3: pop    r15
    0x23967a5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23967aa: mov    r15,rax
    0x23967ad: mov    rdi,r14
    0x23967b0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23967b5: mov    rdi,rbx
    0x23967b8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23967bd: mov    rdi,r15
    0x23967c0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2396770";
}
// XP2 pending 0x23967d0
GameEffects::Requirements::UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo() {
    /* XP2 assembly
    0x23967d0: push   rbx
    0x23967d1: mov    rbx,rdi
    0x23967d4: call   1f35f00 <GameEffects::Requirements::UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo()@plt>
    0x23967d9: mov    rdi,rbx
    0x23967dc: pop    rbx
    0x23967dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23967d0";
}
// XP2 pending 0x2396530
void GameEffects::Requirements::UnitDeathXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396530: ret
    */
    throw "TODO: reconstruct 0x2396530";
}
// XP2 pending 0x2396540
bool GameEffects::Requirements::UnitDeathXTurnsAgo::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2396540: push   r15
    0x2396542: push   r14
    0x2396544: push   rbx
    0x2396545: sub    rsp,0xb0
    0x239654c: mov    r14,rdi
    0x239654f: lea    rdi,[rsp+0x60]
    0x2396554: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2396559: lea    rsi,[rip+0xa6b62e]        # 2e01b8e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x35e>
    0x2396560: lea    rdi,[rsp+0x50]
    0x2396565: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x239656a: lea    rdi,[rsp+0x20]
    0x239656f: xor    esi,esi
    0x2396571: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2396576: mov    rdx,QWORD PTR [rsp+0x50]
    0x239657b: mov    rcx,QWORD PTR [rsp+0x58]
    0x2396580: lea    rdi,[rsp+0x8]
    0x2396585: lea    rsi,[rsp+0x60]
    0x239658a: lea    r8,[rsp+0x20]
    0x239658f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2396594: lea    rdi,[rsp+0x8]
    0x2396599: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x239659e: mov    DWORD PTR [r14+0x98],eax
    0x23965a5: lea    rsi,[rip+0xb06dc6]        # 2e9d372 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7c42>
    0x23965ac: lea    rdi,[rsp+0x40]
    0x23965b1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23965b6: mov    rsi,QWORD PTR [rsp+0x40]
    0x23965bb: mov    rdx,QWORD PTR [rsp+0x48]
    0x23965c0: lea    rdi,[rsp+0x60]
    0x23965c5: xor    ecx,ecx
    0x23965c7: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23965cc: mov    BYTE PTR [r14+0x9c],al
    0x23965d3: lea    rsi,[rip+0xb070d1]        # 2e9d6ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f7b>
    0x23965da: lea    rdi,[rsp+0x30]
    0x23965df: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23965e4: mov    rdx,QWORD PTR [rsp+0x30]
    0x23965e9: mov    rcx,QWORD PTR [rsp+0x38]
    0x23965ee: lea    r8,[rip+0xa6675d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x23965f5: lea    rdi,[rsp+0x8]
    0x23965fa: lea    rsi,[rsp+0x60]
    0x23965ff: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2396604: lea    rdi,[rip+0xa66747]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x239660b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2396610: mov    cl,BYTE PTR [rsp+0x8]
    0x2396614: test   cl,0x1
    0x2396617: je     2396625
    0x2396619: mov    rcx,QWORD PTR [rsp+0x10]
    0x239661e: cmp    rax,rcx
    0x2396621: je     239662f
    0x2396623: jmp    2396654
    0x2396625: shr    cl,1
    0x2396627: movzx  ecx,cl
    0x239662a: cmp    rax,rcx
    0x239662d: jne    2396654
    0x239662f: lea    rcx,[rip+0xa6671c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2396636: lea    rdi,[rsp+0x8]
    0x239663b: xor    esi,esi
    0x239663d: mov    rdx,0xffffffffffffffff
    0x2396644: mov    r8,rax
    0x2396647: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x239664c: test   eax,eax
    0x239664e: je     23966f0
    0x2396654: test   BYTE PTR [rsp+0x8],0x1
    0x2396659: je     2396662
    0x239665b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2396660: jmp    2396667
    0x2396662: lea    rdi,[rsp+0x9]
    0x2396667: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x239666c: mov    DWORD PTR [r14+0xa0],eax
    0x2396673: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2396678: mov    rbx,rax
    0x239667b: lea    r15,[rsp+0x80]
    0x2396683: mov    rdi,r15
    0x2396686: mov    rsi,r14
    0x2396689: call   2396750 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::UnitDeathXTurnsAgo::OnInitialize(GameEffects::RequirementParameters const&)::$_308, void>(GameEffects::Requirements::UnitDeathXTurnsAgo::OnInitialize(GameEffects::RequirementParameters const&)::$_308)>
    0x239668e: lea    rsi,[rbx+0x708]
    0x2396695: lea    rdi,[rsp+0x20]
    0x239669a: mov    rdx,r15
    0x239669d: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x23966a2: add    r14,0x88
    0x23966a9: lea    rsi,[rsp+0x20]
    0x23966ae: mov    rdi,r14
    0x23966b1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23966b6: lea    rdi,[rsp+0x20]
    0x23966bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23966c0: lea    rdi,[rsp+0x80]
    0x23966c8: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x23966cd: lea    rdi,[rsp+0x8]
    0x23966d2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23966d7: lea    rdi,[rsp+0x60]
    0x23966dc: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23966e1: mov    al,0x1
    0x23966e3: add    rsp,0xb0
    0x23966ea: pop    rbx
    0x23966eb: pop    r14
    0x23966ed: pop    r15
    0x23966ef: ret
    0x23966f0: mov    eax,0xffffffff
    0x23966f5: jmp    239666c
    0x23966fa: mov    rdi,rax
    0x23966fd: call   1fcd1f0 <__clang_call_terminate>
    0x2396702: mov    rbx,rax
    0x2396705: jmp    2396726
    0x2396707: mov    rbx,rax
    0x239670a: lea    rdi,[rsp+0x20]
    0x239670f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396714: jmp    2396719
    0x2396716: mov    rbx,rax
    0x2396719: lea    rdi,[rsp+0x80]
    0x2396721: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2396726: lea    rdi,[rsp+0x8]
    0x239672b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2396730: jmp    239673b
    0x2396732: jmp    2396738
    0x2396734: jmp    2396738
    0x2396736: jmp    2396738
    0x2396738: mov    rbx,rax
    0x239673b: lea    rdi,[rsp+0x60]
    0x2396740: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396745: mov    rdi,rbx
    0x2396748: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2396540";
}
// XP2 pending 0x23967f0
GameEffects::RequirementState GameEffects::Requirements::UnitDeathXTurnsAgo::Test() {
    /* XP2 assembly
    0x23967f0: push   rbp
    0x23967f1: push   r15
    0x23967f3: push   r14
    0x23967f5: push   rbx
    0x23967f6: push   rax
    0x23967f7: mov    rbp,rdi
    0x23967fa: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23967ff: mov    rdi,QWORD PTR [rax]
    0x2396802: call   1f8f290 <GameEffects::IUnitDeathInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitDeathInterface>()@plt>
    0x2396807: mov    rbx,rax
    0x239680a: test   rbx,rbx
    0x239680d: je     23968ab
    0x2396813: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2396818: mov    rdi,rax
    0x239681b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2396820: mov    r14d,eax
    0x2396823: mov    r15d,DWORD PTR [rbp+0x98]
    0x239682a: cmp    BYTE PTR [rbp+0x9c],0x0
    0x2396831: je     2396880
    0x2396833: cmp    DWORD PTR [rbp+0xa0],0xffffffff
    0x239683a: jne    2396852
    0x239683c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2396841: mov    esi,DWORD PTR [rbp+0x98]
    0x2396847: mov    rdi,rax
    0x239684a: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x239684f: mov    r15d,eax
    0x2396852: cmp    BYTE PTR [rbp+0x9c],0x0
    0x2396859: je     2396880
    0x239685b: cmp    DWORD PTR [rbp+0xa0],0xffffffff
    0x2396862: je     2396880
    0x2396864: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2396869: mov    esi,DWORD PTR [rbp+0x98]
    0x239686f: mov    edx,DWORD PTR [rbp+0xa0]
    0x2396875: mov    rdi,rax
    0x2396878: call   1ee6750 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int, GameCore::GameSpeed_ScalingTypes)@plt>
    0x239687d: mov    r15d,eax
    0x2396880: mov    rax,QWORD PTR [rbx]
    0x2396883: mov    rdi,rbx
    0x2396886: call   QWORD PTR [rax+0x28]
    0x2396889: mov    ecx,r14d
    0x239688c: sub    ecx,eax
    0x239688e: xor    eax,eax
    0x2396890: cmp    ecx,r15d
    0x2396893: je     23968b0
    0x2396895: mov    rax,QWORD PTR [rbx]
    0x2396898: mov    rdi,rbx
    0x239689b: call   QWORD PTR [rax+0x28]
    0x239689e: sub    r14d,eax
    0x23968a1: mov    eax,0x3
    0x23968a6: cmp    r14d,r15d
    0x23968a9: jg     23968b0
    0x23968ab: mov    eax,0x1
    0x23968b0: add    rsp,0x8
    0x23968b4: pop    rbx
    0x23968b5: pop    r14
    0x23968b7: pop    r15
    0x23968b9: pop    rbp
    0x23968ba: ret
    */
    throw "TODO: reconstruct 0x23967f0";
}
#endif // XP2 scaffold
