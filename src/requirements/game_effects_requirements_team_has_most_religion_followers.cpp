
#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostReligionFollowers
// XP2 pending 0x2394880
GameEffects::Requirements::TeamHasMostReligionFollowers::~TeamHasMostReligionFollowers() {
    /* XP2 assembly
    0x2394880: push   r15
    0x2394882: push   r14
    0x2394884: push   rbx
    0x2394885: mov    rbx,rdi
    0x2394888: mov    rax,QWORD PTR [rip+0x1785341]        # 3b19bd0 <vtable for GameEffects::Requirements::TeamHasMostReligionFollowers+0xea000>
    0x239488f: add    rax,0x10
    0x2394893: mov    QWORD PTR [rbx],rax
    0x2394896: lea    r14,[rbx+0xa0]
    0x239489d: mov    rdi,r14
    0x23948a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23948a5: mov    rdi,r14
    0x23948a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23948ad: lea    rdi,[rbx+0x88]
    0x23948b4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23948b9: mov    rdi,rbx
    0x23948bc: pop    rbx
    0x23948bd: pop    r14
    0x23948bf: pop    r15
    0x23948c1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23948c6: mov    r15,rax
    0x23948c9: mov    rdi,r14
    0x23948cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23948d1: lea    rdi,[rbx+0x88]
    0x23948d8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23948dd: mov    rdi,rbx
    0x23948e0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23948e5: mov    rdi,r15
    0x23948e8: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2394880";
}
// XP2 pending 0x23948f0
GameEffects::Requirements::TeamHasMostReligionFollowers::~TeamHasMostReligionFollowers() {
    /* XP2 assembly
    0x23948f0: push   rbx
    0x23948f1: mov    rbx,rdi
    0x23948f4: call   1eeaef0 <GameEffects::Requirements::TeamHasMostReligionFollowers::~TeamHasMostReligionFollowers()@plt>
    0x23948f9: mov    rdi,rbx
    0x23948fc: pop    rbx
    0x23948fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23948f0";
}
// XP2 pending 0x2394670
void GameEffects::Requirements::TeamHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2394670: ret
    */
    throw "TODO: reconstruct 0x2394670";
}
// XP2 pending 0x2394680
void GameEffects::Requirements::TeamHasMostReligionFollowers::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2394680: push   r15
    0x2394682: push   r14
    0x2394684: push   rbx
    0x2394685: sub    rsp,0x30
    0x2394689: mov    r15,rsi
    0x239468c: mov    rbx,rdi
    0x239468f: lea    r14,[rsp+0x10]
    0x2394694: mov    rdi,r14
    0x2394697: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x239469c: lea    rsi,[rsp+0xc]
    0x23946a1: mov    rdi,rbx
    0x23946a4: mov    rdx,r14
    0x23946a7: call   1f9ce10 <GameEffects::Requirements::TeamHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x23946ac: xor    edi,edi
    0x23946ae: test   al,al
    0x23946b0: je     23946c7
    0x23946b2: lea    rdi,[rsp+0x10]
    0x23946b7: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x23946bc: cmp    eax,0x1
    0x23946bf: mov    edi,0x1
    0x23946c4: adc    edi,0x0
    0x23946c7: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x23946cc: mov    r14,rax
    0x23946cf: mov    esi,DWORD PTR [rsp+0xc]
    0x23946d3: mov    rdi,r15
    0x23946d6: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23946db: mov    rdi,r15
    0x23946de: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23946e3: lea    rdx,[rip+0xbe6fbf]        # 2f7b6a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x49>
    0x23946ea: mov    rdi,r15
    0x23946ed: mov    esi,eax
    0x23946ef: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23946f4: mov    rdi,r15
    0x23946f7: mov    rsi,r14
    0x23946fa: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x23946ff: mov    rdi,r15
    0x2394702: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2394707: lea    rdx,[rip+0xb08d61]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x239470e: mov    rdi,r15
    0x2394711: mov    esi,eax
    0x2394713: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2394718: lea    rdi,[rsp+0x10]
    0x239471d: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2394722: add    rsp,0x30
    0x2394726: pop    rbx
    0x2394727: pop    r14
    0x2394729: pop    r15
    0x239472b: ret
    0x239472c: jmp    239472e
    0x239472e: mov    rbx,rax
    0x2394731: lea    rdi,[rsp+0x10]
    0x2394736: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x239473b: mov    rdi,rbx
    0x239473e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2394680";
}
// XP2 pending 0x23947d0
bool GameEffects::Requirements::TeamHasMostReligionFollowers::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23947d0: push   r15
    0x23947d2: push   r14
    0x23947d4: push   rbx
    0x23947d5: sub    rsp,0x40
    0x23947d9: mov    rbx,rdi
    0x23947dc: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23947e1: lea    r14,[rax+0x708]
    0x23947e8: lea    r15,[rsp+0x10]
    0x23947ed: mov    rdi,r15
    0x23947f0: mov    rsi,rbx
    0x23947f3: call   2394860 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::TeamHasMostReligionFollowers::OnInitialize(GameEffects::RequirementParameters const&)::$_298, void>(GameEffects::Requirements::TeamHasMostReligionFollowers::OnInitialize(GameEffects::RequirementParameters const&)::$_298)>
    0x23947f8: mov    rdi,rsp
    0x23947fb: mov    rsi,r14
    0x23947fe: mov    rdx,r15
    0x2394801: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2394806: add    rbx,0xa0
    0x239480d: mov    rsi,rsp
    0x2394810: mov    rdi,rbx
    0x2394813: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2394818: mov    rdi,rsp
    0x239481b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394820: lea    rdi,[rsp+0x10]
    0x2394825: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x239482a: mov    al,0x1
    0x239482c: add    rsp,0x40
    0x2394830: pop    rbx
    0x2394831: pop    r14
    0x2394833: pop    r15
    0x2394835: ret
    0x2394836: mov    rbx,rax
    0x2394839: mov    rdi,rsp
    0x239483c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394841: jmp    2394846
    0x2394843: mov    rbx,rax
    0x2394846: lea    rdi,[rsp+0x10]
    0x239484b: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2394850: mov    rdi,rbx
    0x2394853: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23947d0";
}
// XP2 pending 0x2394910
GameEffects::RequirementState GameEffects::Requirements::TeamHasMostReligionFollowers::Test() {
    /* XP2 assembly
    0x2394910: push   r14
    0x2394912: push   rbx
    0x2394913: sub    rsp,0x28
    0x2394917: mov    rbx,rdi
    0x239491a: lea    r14,[rsp+0x8]
    0x239491f: mov    rdi,r14
    0x2394922: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x2394927: lea    rsi,[rsp+0x4]
    0x239492c: mov    rdi,rbx
    0x239492f: mov    rdx,r14
    0x2394932: call   1f9ce10 <GameEffects::Requirements::TeamHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x2394937: test   al,al
    0x2394939: je     2394949
    0x239493b: lea    rdi,[rsp+0x8]
    0x2394940: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x2394945: test   eax,eax
    0x2394947: je     2394962
    0x2394949: mov    ebx,0x1
    0x239494e: lea    rdi,[rsp+0x8]
    0x2394953: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2394958: mov    eax,ebx
    0x239495a: add    rsp,0x28
    0x239495e: pop    rbx
    0x239495f: pop    r14
    0x2394961: ret
    0x2394962: xor    ebx,ebx
    0x2394964: jmp    239494e
    0x2394966: mov    rbx,rax
    0x2394969: lea    rdi,[rsp+0x8]
    0x239496e: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2394973: mov    rdi,rbx
    0x2394976: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2394910";
}
// XP2 pending 0x2394b90
void GameEffects::Requirements::TeamHasMostReligionFollowers::OnGameTurnStarted() {
    /* XP2 assembly
    0x2394b90: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2394b90";
}
// XP2 pending 0x2394750
bool GameEffects::Requirements::TeamHasMostReligionFollowers::CheckFollowerCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const {
    /* XP2 assembly
    0x2394750: push   r15
    0x2394752: push   r14
    0x2394754: push   r13
    0x2394756: push   r12
    0x2394758: push   rbx
    0x2394759: sub    rsp,0x30
    0x239475d: mov    r14,rdx
    0x2394760: mov    r15,rsi
    0x2394763: mov    rbx,rdi
    0x2394766: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x239476b: mov    r12,rax
    0x239476e: mov    rdi,rbx
    0x2394771: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2394776: mov    rbx,rax
    0x2394779: mov    r13,rsp
    0x239477c: mov    rdi,r13
    0x239477f: call   2394b80 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<GameEffects::Requirements::TeamHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const::$_299, void>(GameEffects::Requirements::TeamHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const::$_299)>
    0x2394784: mov    rdi,r12
    0x2394787: mov    rsi,rbx
    0x239478a: mov    rdx,r15
    0x239478d: mov    rcx,r14
    0x2394790: mov    r8,r13
    0x2394793: call   1e79030 <GameEffects::Requirements::Victory::CheckTeamPointsSumLead(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&, int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394798: mov    ebx,eax
    0x239479a: mov    rdi,rsp
    0x239479d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23947a2: mov    eax,ebx
    0x23947a4: add    rsp,0x30
    0x23947a8: pop    rbx
    0x23947a9: pop    r12
    0x23947ab: pop    r13
    0x23947ad: pop    r14
    0x23947af: pop    r15
    0x23947b1: ret
    0x23947b2: mov    rbx,rax
    0x23947b5: mov    rdi,rsp
    0x23947b8: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23947bd: mov    rdi,rbx
    0x23947c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2394750";
}
#endif // XP2 scaffold
