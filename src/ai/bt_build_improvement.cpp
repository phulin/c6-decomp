
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildImprovementNode
// XP2 pending 0x26d3340
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BuildImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d3340: push   rbp
    0x26d3341: push   r15
    0x26d3343: push   r14
    0x26d3345: push   r13
    0x26d3347: push   r12
    0x26d3349: push   rbx
    0x26d334a: sub    rsp,0x38
    0x26d334e: mov    r13,rdx
    0x26d3351: mov    rbx,rsi
    0x26d3354: mov    r12,rdi
    0x26d3357: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d335c: mov    rbp,rax
    0x26d335f: lea    rdi,[r12+0x20]
    0x26d3364: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d3369: mov    r15,rax
    0x26d336c: mov    BYTE PTR [r12+0x58],0x0
    0x26d3372: lea    rdi,[rsp+0x18]
    0x26d3377: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d337c: test   rbp,rbp
    0x26d337f: mov    QWORD PTR [rsp+0x8],rbx
    0x26d3384: je     26d33ce
    0x26d3386: mov    rdi,rbp
    0x26d3389: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d338e: mov    rbx,rax
    0x26d3391: mov    rdi,rbp
    0x26d3394: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d3399: cmp    rbx,rax
    0x26d339c: je     26d33f0
    0x26d339e: lea    r14,[rsp+0x18]
    0x26d33a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d33b0: mov    rdi,r14
    0x26d33b3: mov    rsi,rbx
    0x26d33b6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d33bb: add    rbx,0xc
    0x26d33bf: mov    rdi,rbp
    0x26d33c2: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d33c7: cmp    rbx,rax
    0x26d33ca: jne    26d33b0
    0x26d33cc: jmp    26d33f0
    0x26d33ce: mov    rdi,rbx
    0x26d33d1: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d33d6: mov    rbx,rax
    0x26d33d9: mov    rdi,r13
    0x26d33dc: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d33e1: lea    rdx,[rsp+0x18]
    0x26d33e6: mov    rdi,rbx
    0x26d33e9: mov    esi,eax
    0x26d33eb: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d33f0: mov    rdi,r13
    0x26d33f3: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26d33f8: cmp    QWORD PTR [rax+0x70],0x0
    0x26d33fd: je     26d3410
    0x26d33ff: add    rax,0x10
    0x26d3403: mov    rdi,rax
    0x26d3406: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x26d340b: mov    r14d,eax
    0x26d340e: jmp    26d3413
    0x26d3410: xor    r14d,r14d
    0x26d3413: lea    rdi,[rsp+0x18]
    0x26d3418: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d341d: mov    ebx,0x3
    0x26d3422: test   eax,eax
    0x26d3424: je     26d36ff
    0x26d342a: test   r15,r15
    0x26d342d: je     26d3446
    0x26d342f: mov    rdi,r15
    0x26d3432: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3437: test   eax,eax
    0x26d3439: setne  al
    0x26d343c: or     al,r14b
    0x26d343f: jne    26d344f
    0x26d3441: jmp    26d36ff
    0x26d3446: test   r14b,r14b
    0x26d3449: je     26d36ff
    0x26d344f: lea    rbp,[r12+0x10]
    0x26d3454: mov    rdi,rbp
    0x26d3457: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d345c: test   rax,rax
    0x26d345f: je     26d36ff
    0x26d3465: mov    rdi,rbp
    0x26d3468: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d346d: mov    rbp,rax
    0x26d3470: mov    rdi,rbp
    0x26d3473: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d3478: test   al,al
    0x26d347a: je     26d36ff
    0x26d3480: lea    rbx,[r12+0x40]
    0x26d3485: mov    rdi,rbx
    0x26d3488: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d348d: mov    rsi,rbp
    0x26d3490: test   rax,rax
    0x26d3493: je     26d34a0
    0x26d3495: mov    rdi,rbx
    0x26d3498: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d349d: mov    rsi,rax
    0x26d34a0: lea    rdi,[rsp+0x10]
    0x26d34a5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d34aa: mov    DWORD PTR [rsp+0x4],r14d
    0x26d34af: mov    DWORD PTR [r12+0x50],0xffffffff
    0x26d34b8: lea    rbx,[rsp+0x18]
    0x26d34bd: mov    rdi,rbx
    0x26d34c0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d34c5: mov    r13,rax
    0x26d34c8: mov    rdi,rbx
    0x26d34cb: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d34d0: mov    r14,rbp
    0x26d34d3: xor    ebx,ebx
    0x26d34d5: cmp    r13,rax
    0x26d34d8: jne    26d34f7
    0x26d34da: jmp    26d35b8
    0x26d34df: nop
    0x26d34e0: add    r13,0x4
    0x26d34e4: lea    rdi,[rsp+0x18]
    0x26d34e9: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d34ee: cmp    r13,rax
    0x26d34f1: je     26d35b8
    0x26d34f7: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d34fc: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d3501: mov    esi,DWORD PTR [r13+0x0]
    0x26d3505: mov    rdi,rax
    0x26d3508: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d350d: mov    rbp,rax
    0x26d3510: test   rbp,rbp
    0x26d3513: je     26d34e0
    0x26d3515: mov    rdi,rbp
    0x26d3518: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26d351d: test   eax,eax
    0x26d351f: jle    26d34e0
    0x26d3521: mov    rdi,rbp
    0x26d3524: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d3529: mov    rdi,rax
    0x26d352c: mov    rsi,r14
    0x26d352f: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d3534: test   al,al
    0x26d3536: jne    26d367c
    0x26d353c: mov    rdi,rbp
    0x26d353f: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d3544: test   rax,rax
    0x26d3547: je     26d3576
    0x26d3549: mov    rdi,rbp
    0x26d354c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d3551: mov    edx,0x1
    0x26d3556: mov    ecx,0x1
    0x26d355b: xor    r8d,r8d
    0x26d355e: xor    r9d,r9d
    0x26d3561: mov    rdi,rax
    0x26d3564: lea    rsi,[rsp+0x10]
    0x26d3569: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d356e: test   al,al
    0x26d3570: jne    26d367c
    0x26d3576: mov    rdi,rbp
    0x26d3579: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d357e: test   rax,rax
    0x26d3581: je     26d34e0
    0x26d3587: mov    rdi,rbp
    0x26d358a: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d358f: mov    edx,0x1
    0x26d3594: xor    ecx,ecx
    0x26d3596: xor    r8d,r8d
    0x26d3599: xor    r9d,r9d
    0x26d359c: mov    rdi,rax
    0x26d359f: lea    rsi,[rsp+0x10]
    0x26d35a4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d35a9: mov    cl,0x1
    0x26d35ab: test   al,al
    0x26d35ad: jne    26d35b1
    0x26d35af: mov    ecx,ebx
    0x26d35b1: mov    ebx,ecx
    0x26d35b3: jmp    26d34e0
    0x26d35b8: mov    eax,DWORD PTR [r12+0x50]
    0x26d35bd: xor    ebp,ebp
    0x26d35bf: cmp    eax,0xffffffff
    0x26d35c2: je     26d3692
    0x26d35c8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d35cd: mov    rdi,rax
    0x26d35d0: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x26d35d5: mov    QWORD PTR [rsp+0x30],rax
    0x26d35da: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d35df: mov    rcx,QWORD PTR [rax]
    0x26d35e2: mov    rdi,rax
    0x26d35e5: mov    rsi,r14
    0x26d35e8: call   QWORD PTR [rcx+0x78]
    0x26d35eb: mov    r13,rax
    0x26d35ee: mov    DWORD PTR [r12+0x54],0xffffffff
    0x26d35f7: test   r15,r15
    0x26d35fa: je     26d36aa
    0x26d3600: mov    rdi,r15
    0x26d3603: call   1e07740 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d3608: mov    rbx,rax
    0x26d360b: jmp    26d3611
    0x26d360d: add    rbx,0xc
    0x26d3611: mov    rdi,r15
    0x26d3614: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d3619: cmp    rbx,rax
    0x26d361c: je     26d36aa
    0x26d3622: mov    rdi,r13
    0x26d3625: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26d362a: cmp    eax,DWORD PTR [rbx]
    0x26d362c: jne    26d363a
    0x26d362e: mov    rdi,r13
    0x26d3631: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x26d3636: test   al,al
    0x26d3638: jne    26d369d
    0x26d363a: mov    rax,QWORD PTR [r13+0x0]
    0x26d363e: mov    rdi,r13
    0x26d3641: call   QWORD PTR [rax+0x38]
    0x26d3644: mov    rdi,rax
    0x26d3647: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26d364c: cmp    eax,0xffffffff
    0x26d364f: jne    26d360d
    0x26d3651: mov    r14d,DWORD PTR [rbx]
    0x26d3654: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d3659: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d365e: mov    r8d,0x1
    0x26d3664: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d3669: mov    rsi,r13
    0x26d366c: mov    edx,r14d
    0x26d366f: mov    ecx,eax
    0x26d3671: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x26d3676: test   al,al
    0x26d3678: je     26d360d
    0x26d367a: jmp    26d36a3
    0x26d367c: mov    rdi,rbp
    0x26d367f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d3684: mov    DWORD PTR [r12+0x50],eax
    0x26d3689: cmp    eax,0xffffffff
    0x26d368c: jne    26d35c8
    0x26d3692: and    bl,0x1
    0x26d3695: xor    bl,0x3
    0x26d3698: movzx  ebx,bl
    0x26d369b: jmp    26d36ff
    0x26d369d: mov    BYTE PTR [r12+0x58],0x1
    0x26d36a3: mov    eax,DWORD PTR [rbx]
    0x26d36a5: mov    DWORD PTR [r12+0x54],eax
    0x26d36aa: cmp    DWORD PTR [r12+0x54],0xffffffff
    0x26d36b0: setne  al
    0x26d36b3: mov    ecx,DWORD PTR [rsp+0x4]
    0x26d36b7: or     cl,al
    0x26d36b9: je     26d36ed
    0x26d36bb: add    r12,0x30
    0x26d36bf: mov    rdi,r12
    0x26d36c2: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d36c7: test   rax,rax
    0x26d36ca: je     26d36d9
    0x26d36cc: mov    rdi,r12
    0x26d36cf: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d36d4: cmp    BYTE PTR [rax],0x0
    0x26d36d7: je     26d371a
    0x26d36d9: mov    ebx,0x1
    0x26d36de: mov    esi,0xffffffff
    0x26d36e3: mov    rdi,rbp
    0x26d36e6: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d36eb: jmp    26d36ff
    0x26d36ed: mov    ebx,0x3
    0x26d36f2: mov    esi,0xffffffff
    0x26d36f7: mov    rdi,rbp
    0x26d36fa: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d36ff: lea    rdi,[rsp+0x18]
    0x26d3704: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3709: mov    eax,ebx
    0x26d370b: add    rsp,0x38
    0x26d370f: pop    rbx
    0x26d3710: pop    r12
    0x26d3712: pop    r13
    0x26d3714: pop    r14
    0x26d3716: pop    r15
    0x26d3718: pop    rbp
    0x26d3719: ret
    0x26d371a: mov    ebx,0x1
    0x26d371f: jmp    26d36ff
    0x26d3721: jmp    26d3739
    0x26d3723: jmp    26d3739
    0x26d3725: jmp    26d3739
    0x26d3727: jmp    26d3739
    0x26d3729: jmp    26d3739
    0x26d372b: jmp    26d3739
    0x26d372d: jmp    26d3739
    0x26d372f: jmp    26d3739
    0x26d3731: jmp    26d3739
    0x26d3733: jmp    26d3739
    0x26d3735: jmp    26d3739
    0x26d3737: jmp    26d3739
    0x26d3739: mov    rbx,rax
    0x26d373c: lea    rdi,[rsp+0x18]
    0x26d3741: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3746: mov    rdi,rbx
    0x26d3749: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d3340";
}
// XP2 pending 0x26d3750
const char * GameCore::AI::BehaviorTree::BuildImprovementNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d3750: push   rbp
    0x26d3751: push   r14
    0x26d3753: push   rbx
    0x26d3754: mov    rbx,rcx
    0x26d3757: mov    ebp,esi
    0x26d3759: mov    r14,rdi
    0x26d375c: lea    rsi,[rip+0x7295ef]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d3763: mov    rdi,rbx
    0x26d3766: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d376b: cmp    ebp,0x3
    0x26d376e: je     26d37cb
    0x26d3770: cmp    DWORD PTR [r14+0x54],0xffffffff
    0x26d3775: je     26d3787
    0x26d3777: cmp    BYTE PTR [r14+0x58],0x0
    0x26d377c: je     26d3798
    0x26d377e: lea    rsi,[rip+0x8313b0]        # 2f04b35 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5f5>
    0x26d3785: jmp    26d379f
    0x26d3787: lea    rsi,[rip+0x8313d6]        # 2f04b64 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x624>
    0x26d378e: mov    rdi,rbx
    0x26d3791: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3796: jmp    26d37cb
    0x26d3798: lea    rsi,[rip+0x8313ae]        # 2f04b4d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x60d>
    0x26d379f: mov    rdi,rbx
    0x26d37a2: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d37a7: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d37ac: mov    esi,DWORD PTR [r14+0x54]
    0x26d37b0: mov    rdi,rax
    0x26d37b3: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d37b8: mov    rdi,rax
    0x26d37bb: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26d37c0: mov    rdi,rbx
    0x26d37c3: mov    rsi,rax
    0x26d37c6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d37cb: mov    rdi,rbx
    0x26d37ce: pop    rbx
    0x26d37cf: pop    r14
    0x26d37d1: pop    rbp
    0x26d37d2: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d3750";
}
// XP2 pending 0x26d37e0
void GameCore::AI::BehaviorTree::BuildImprovementNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d37e0: push   rbp
    0x26d37e1: push   r15
    0x26d37e3: push   r14
    0x26d37e5: push   r12
    0x26d37e7: push   rbx
    0x26d37e8: sub    rsp,0x30
    0x26d37ec: mov    rbp,rcx
    0x26d37ef: mov    rbx,rdi
    0x26d37f2: mov    rdi,rsi
    0x26d37f5: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26d37fa: cmp    QWORD PTR [rax+0x70],0x0
    0x26d37ff: je     26d3812
    0x26d3801: add    rax,0x10
    0x26d3805: mov    rdi,rax
    0x26d3808: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x26d380d: mov    r15d,eax
    0x26d3810: jmp    26d3815
    0x26d3812: xor    r15d,r15d
    0x26d3815: mov    rdi,rbp
    0x26d3818: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d381d: test   al,al
    0x26d381f: jne    26d394e
    0x26d3825: mov    rdi,rbp
    0x26d3828: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d382d: mov    esi,DWORD PTR [rbx+0x50]
    0x26d3830: mov    rdi,rax
    0x26d3833: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d3838: mov    r14,rax
    0x26d383b: lea    rdi,[rbx+0x10]
    0x26d383f: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3844: mov    r12,rax
    0x26d3847: lea    rbp,[rbx+0x40]
    0x26d384b: mov    rdi,rbp
    0x26d384e: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3853: mov    rsi,r12
    0x26d3856: test   rax,rax
    0x26d3859: je     26d3866
    0x26d385b: mov    rdi,rbp
    0x26d385e: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3863: mov    rsi,rax
    0x26d3866: lea    rdi,[rsp+0x8]
    0x26d386b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d3870: test   r14,r14
    0x26d3873: je     26d394e
    0x26d3879: mov    rdi,r14
    0x26d387c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d3881: test   al,al
    0x26d3883: jne    26d394e
    0x26d3889: mov    rdi,r14
    0x26d388c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d3891: lea    rsi,[rsp+0x8]
    0x26d3896: mov    rdi,rax
    0x26d3899: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d389e: test   al,al
    0x26d38a0: je     26d394e
    0x26d38a6: cmp    DWORD PTR [rbx+0x54],0xffffffff
    0x26d38aa: je     26d38dc
    0x26d38ac: lea    rdi,[rsp+0x10]
    0x26d38b1: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d38b6: lea    rsi,[rsp+0x8]
    0x26d38bb: mov    rdi,r12
    0x26d38be: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d38c3: test   al,al
    0x26d38c5: je     26d3910
    0x26d38c7: cmp    BYTE PTR [rbx+0x58],0x0
    0x26d38cb: mov    edi,DWORD PTR [rbx+0x54]
    0x26d38ce: je     26d3922
    0x26d38d0: lea    rsi,[rsp+0x10]
    0x26d38d5: call   1f88b60 <GameCore::Unit::Operations::Repair::MakeRequest(GameCore::ImprovementTypes, GameCore::Unit::Operations::Request*)@plt>
    0x26d38da: jmp    26d392c
    0x26d38dc: test   r15b,r15b
    0x26d38df: je     26d394e
    0x26d38e1: lea    rbx,[rsp+0x10]
    0x26d38e6: mov    rdi,rbx
    0x26d38e9: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d38ee: mov    rdi,rbx
    0x26d38f1: call   1f0a820 <GameCore::Unit::Operations::XP2::BuildRoute::MakeRequest(GameCore::Unit::Operations::Request*)@plt>
    0x26d38f6: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d38fb: mov    rbp,QWORD PTR [rax]
    0x26d38fe: lea    rdx,[rsp+0x10]
    0x26d3903: xor    ecx,ecx
    0x26d3905: mov    rdi,rax
    0x26d3908: mov    rsi,r14
    0x26d390b: call   QWORD PTR [rbp+0x68]
    0x26d390e: jmp    26d3944
    0x26d3910: mov    edi,DWORD PTR [rbx+0x54]
    0x26d3913: lea    rdx,[rsp+0x10]
    0x26d3918: mov    rsi,r12
    0x26d391b: call   1ed9370 <GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::MakeRequest(GameCore::ImprovementTypes, GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26d3920: jmp    26d392c
    0x26d3922: lea    rsi,[rsp+0x10]
    0x26d3927: call   1f8a5c0 <GameCore::Unit::Operations::BuildImprovement::MakeRequest(GameCore::ImprovementTypes, GameCore::Unit::Operations::Request*)@plt>
    0x26d392c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d3931: mov    rbp,QWORD PTR [rax]
    0x26d3934: lea    rdx,[rsp+0x10]
    0x26d3939: xor    ecx,ecx
    0x26d393b: mov    rdi,rax
    0x26d393e: mov    rsi,r14
    0x26d3941: call   QWORD PTR [rbp+0x68]
    0x26d3944: lea    rdi,[rsp+0x10]
    0x26d3949: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d394e: add    rsp,0x30
    0x26d3952: pop    rbx
    0x26d3953: pop    r12
    0x26d3955: pop    r14
    0x26d3957: pop    r15
    0x26d3959: pop    rbp
    0x26d395a: ret
    0x26d395b: jmp    26d395d
    0x26d395d: mov    rbx,rax
    0x26d3960: lea    rdi,[rsp+0x10]
    0x26d3965: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d396a: mov    rdi,rbx
    0x26d396d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d37e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode
// XP2 pending 0x26d3980
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d3980: push   rbp
    0x26d3981: push   r15
    0x26d3983: push   r14
    0x26d3985: push   r13
    0x26d3987: push   r12
    0x26d3989: push   rbx
    0x26d398a: sub    rsp,0x98
    0x26d3991: mov    r15,rdx
    0x26d3994: mov    r14,rsi
    0x26d3997: mov    r12,rdi
    0x26d399a: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d399f: test   rax,rax
    0x26d39a2: je     26d39b5
    0x26d39a4: mov    rdi,r12
    0x26d39a7: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d39ac: cmp    BYTE PTR [rax],0x0
    0x26d39af: setne  bpl
    0x26d39b3: jmp    26d39b7
    0x26d39b5: xor    ebp,ebp
    0x26d39b7: lea    rbx,[r12+0x10]
    0x26d39bc: mov    rdi,rbx
    0x26d39bf: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d39c4: test   rax,rax
    0x26d39c7: je     26d39e0
    0x26d39c9: mov    rdi,rbx
    0x26d39cc: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d39d1: lea    rdi,[rsp+0x8]
    0x26d39d6: mov    rsi,rax
    0x26d39d9: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26d39de: jmp    26d39f1
    0x26d39e0: lea    rsi,[rip+0x72936b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d39e7: lea    rdi,[rsp+0x8]
    0x26d39ec: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26d39f1: mov    QWORD PTR [r12+0x20],0xffffffffffffffff
    0x26d39fa: test   bpl,bpl
    0x26d39fd: jne    26d3a16
    0x26d39ff: lea    rdi,[rsp+0x8]
    0x26d3a04: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26d3a09: mov    ebx,0x4
    0x26d3a0e: test   al,al
    0x26d3a10: jne    26d3e09
    0x26d3a16: lea    rdi,[rsp+0x38]
    0x26d3a1b: call   1f0b500 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3a20: lea    rdi,[rsp+0x38]
    0x26d3a25: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3a2a: test   eax,eax
    0x26d3a2c: jne    26d3b1c
    0x26d3a32: mov    QWORD PTR [rsp+0x10],r15
    0x26d3a37: test   bpl,bpl
    0x26d3a3a: je     26d3ab5
    0x26d3a40: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3a45: mov    rbp,rax
    0x26d3a48: mov    rdi,rbp
    0x26d3a4b: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x26d3a50: mov    rbx,rax
    0x26d3a53: mov    rdi,rbp
    0x26d3a56: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x26d3a5b: mov    rbp,rax
    0x26d3a5e: cmp    rbx,rbp
    0x26d3a61: je     26d3ab5
    0x26d3a63: lea    r13,[rsp+0x20]
    0x26d3a68: lea    r15,[rsp+0x38]
    0x26d3a6d: nop    DWORD PTR [rax]
    0x26d3a70: mov    rdi,QWORD PTR [rbx]
    0x26d3a73: call   1ebfaa0 <GameCore::Definition::Improvement::IsCanBuildOutsideTerritory() const@plt>
    0x26d3a78: test   al,al
    0x26d3a7a: je     26d3aac
    0x26d3a7c: mov    rdi,QWORD PTR [rbx]
    0x26d3a7f: call   1e8eb60 <GameCore::Definition::Improvement::GetDefenseModifier() const@plt>
    0x26d3a84: test   eax,eax
    0x26d3a86: jle    26d3aac
    0x26d3a88: mov    rdi,QWORD PTR [rbx]
    0x26d3a8b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3a90: mov    edx,0xffffffff
    0x26d3a95: xor    ecx,ecx
    0x26d3a97: mov    rdi,r13
    0x26d3a9a: mov    esi,eax
    0x26d3a9c: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d3aa1: mov    rdi,r15
    0x26d3aa4: mov    rsi,r13
    0x26d3aa7: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26d3aac: add    rbx,0x8
    0x26d3ab0: cmp    rbp,rbx
    0x26d3ab3: jne    26d3a70
    0x26d3ab5: lea    rdi,[rsp+0x8]
    0x26d3aba: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26d3abf: test   al,al
    0x26d3ac1: mov    r15,QWORD PTR [rsp+0x10]
    0x26d3ac6: jne    26d3b1c
    0x26d3ac8: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3acd: mov    rbx,rax
    0x26d3ad0: lea    rdi,[rsp+0x8]
    0x26d3ad5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d3ada: mov    rdi,rax
    0x26d3add: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d3ae2: mov    rdi,rbx
    0x26d3ae5: mov    esi,eax
    0x26d3ae7: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x26d3aec: test   rax,rax
    0x26d3aef: je     26d3b1c
    0x26d3af1: mov    rdi,rax
    0x26d3af4: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3af9: lea    rbx,[rsp+0x20]
    0x26d3afe: mov    edx,0xffffffff
    0x26d3b03: xor    ecx,ecx
    0x26d3b05: mov    rdi,rbx
    0x26d3b08: mov    esi,eax
    0x26d3b0a: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d3b0f: lea    rdi,[rsp+0x38]
    0x26d3b14: mov    rsi,rbx
    0x26d3b17: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26d3b1c: lea    rdi,[rsp+0x38]
    0x26d3b21: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3b26: test   eax,eax
    0x26d3b28: je     26d3dfa
    0x26d3b2e: lea    rdi,[rsp+0x20]
    0x26d3b33: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3b38: mov    rdi,r14
    0x26d3b3b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d3b40: mov    rbx,rax
    0x26d3b43: mov    rdi,r15
    0x26d3b46: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d3b4b: lea    rdx,[rsp+0x20]
    0x26d3b50: mov    rdi,rbx
    0x26d3b53: mov    esi,eax
    0x26d3b55: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d3b5a: lea    rdi,[rsp+0x20]
    0x26d3b5f: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3b64: test   eax,eax
    0x26d3b66: je     26d3df0
    0x26d3b6c: lea    rdi,[rsp+0x68]
    0x26d3b71: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3b76: lea    rdi,[rsp+0x20]
    0x26d3b7b: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d3b80: mov    esi,eax
    0x26d3b82: lea    rdi,[rsp+0x68]
    0x26d3b87: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d3b8c: lea    rbx,[rsp+0x20]
    0x26d3b91: mov    rdi,rbx
    0x26d3b94: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3b99: mov    rbp,rax
    0x26d3b9c: mov    rdi,rbx
    0x26d3b9f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3ba4: mov    rbx,rax
    0x26d3ba7: cmp    rbp,rbx
    0x26d3baa: je     26d3c29
    0x26d3bac: lea    r13,[rsp+0x80]
    0x26d3bb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d3bc0: mov    rdi,r14
    0x26d3bc3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d3bc8: mov    esi,DWORD PTR [rbp+0x0]
    0x26d3bcb: mov    rdi,rax
    0x26d3bce: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d3bd3: mov    r15,rax
    0x26d3bd6: test   r15,r15
    0x26d3bd9: je     26d3c20
    0x26d3bdb: mov    rdi,r15
    0x26d3bde: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d3be3: test   al,al
    0x26d3be5: jne    26d3c20
    0x26d3be7: mov    rdi,r15
    0x26d3bea: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d3bef: mov    rdi,rax
    0x26d3bf2: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d3bf7: test   al,al
    0x26d3bf9: je     26d3c20
    0x26d3bfb: mov    rdi,r15
    0x26d3bfe: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26d3c03: test   eax,eax
    0x26d3c05: jle    26d3c20
    0x26d3c07: mov    QWORD PTR [rsp+0x80],r15
    0x26d3c0f: lea    rdi,[rsp+0x68]
    0x26d3c14: mov    rsi,r13
    0x26d3c17: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26d3c1c: nop    DWORD PTR [rax+0x0]
    0x26d3c20: add    rbp,0x4
    0x26d3c24: cmp    rbx,rbp
    0x26d3c27: jne    26d3bc0
    0x26d3c29: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d3c2e: mov    rdi,rax
    0x26d3c31: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x26d3c36: lea    rbx,[rsp+0x38]
    0x26d3c3b: mov    rdi,rbx
    0x26d3c3e: call   1f06c40 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3c43: mov    r15,rax
    0x26d3c46: mov    rdi,rbx
    0x26d3c49: call   1e631a0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3c4e: mov    rbx,rax
    0x26d3c51: cmp    r15,rbx
    0x26d3c54: je     26d3de6
    0x26d3c5a: lea    r13,[rsp+0x80]
    0x26d3c62: mov    QWORD PTR [rsp+0x50],rbx
    0x26d3c67: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3c6c: mov    esi,DWORD PTR [r15]
    0x26d3c6f: mov    rdi,rax
    0x26d3c72: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d3c77: mov    QWORD PTR [rsp+0x10],rax
    0x26d3c7c: mov    rdi,r13
    0x26d3c7f: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d3c84: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d3c89: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x26d3c8e: mov    rbp,rax
    0x26d3c91: mov    rdi,rbp
    0x26d3c94: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x26d3c99: mov    rbx,rax
    0x26d3c9c: mov    rdi,rbp
    0x26d3c9f: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x26d3ca4: mov    rbp,rax
    0x26d3ca7: cmp    rbx,rbp
    0x26d3caa: je     26d3cdf
    0x26d3cac: nop    DWORD PTR [rax+0x0]
    0x26d3cb0: mov    rdi,QWORD PTR [rbx]
    0x26d3cb3: test   rdi,rdi
    0x26d3cb6: je     26d3cd6
    0x26d3cb8: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x26d3cbd: mov    rdi,rax
    0x26d3cc0: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26d3cc5: mov    DWORD PTR [rsp+0x1c],eax
    0x26d3cc9: mov    rdi,r13
    0x26d3ccc: lea    rsi,[rsp+0x1c]
    0x26d3cd1: call   1f761c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitTypes&&)@plt>
    0x26d3cd6: add    rbx,0x8
    0x26d3cda: cmp    rbp,rbx
    0x26d3cdd: jne    26d3cb0
    0x26d3cdf: mov    QWORD PTR [rsp+0x58],r15
    0x26d3ce4: lea    rbx,[rsp+0x68]
    0x26d3ce9: mov    rdi,rbx
    0x26d3cec: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3cf1: mov    rbp,rax
    0x26d3cf4: mov    rdi,rbx
    0x26d3cf7: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3cfc: mov    QWORD PTR [rsp+0x60],rax
    0x26d3d01: cmp    rbp,rax
    0x26d3d04: je     26d3d9b
    0x26d3d0a: nop    WORD PTR [rax+rax*1+0x0]
    0x26d3d10: mov    rdi,r13
    0x26d3d13: call   1ec7e20 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d3d18: mov    rbx,rax
    0x26d3d1b: mov    rdi,r13
    0x26d3d1e: call   1f259f0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3d23: mov    r15,rax
    0x26d3d26: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d3d2a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d3d2f: cmp    rbx,r15
    0x26d3d32: je     26d3d4d
    0x26d3d34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d3d40: cmp    DWORD PTR [rbx],eax
    0x26d3d42: je     26d3d4d
    0x26d3d44: add    rbx,0x4
    0x26d3d48: cmp    r15,rbx
    0x26d3d4b: jne    26d3d40
    0x26d3d4d: mov    rdi,r13
    0x26d3d50: call   1f259f0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d3d55: cmp    rbx,rax
    0x26d3d58: je     26d3d8c
    0x26d3d5a: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d3d5f: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3d64: mov    r15d,eax
    0x26d3d67: mov    rdi,r14
    0x26d3d6a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d3d6f: mov    ebx,eax
    0x26d3d71: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d3d75: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d3d7a: xor    ecx,ecx
    0x26d3d7c: mov    edi,r15d
    0x26d3d7f: mov    esi,ebx
    0x26d3d81: mov    edx,eax
    0x26d3d83: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x26d3d88: test   al,al
    0x26d3d8a: jne    26d3dbc
    0x26d3d8c: add    rbp,0x8
    0x26d3d90: cmp    rbp,QWORD PTR [rsp+0x60]
    0x26d3d95: jne    26d3d10
    0x26d3d9b: mov    rdi,r13
    0x26d3d9e: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3da3: mov    r15,QWORD PTR [rsp+0x58]
    0x26d3da8: add    r15,0xc
    0x26d3dac: mov    rbx,QWORD PTR [rsp+0x50]
    0x26d3db1: cmp    r15,rbx
    0x26d3db4: jne    26d3c67
    0x26d3dba: jmp    26d3de6
    0x26d3dbc: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d3dc0: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d3dc5: mov    DWORD PTR [r12+0x20],eax
    0x26d3dca: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d3dcf: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x26d3dd4: mov    DWORD PTR [r12+0x24],eax
    0x26d3dd9: lea    rdi,[rsp+0x80]
    0x26d3de1: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3de6: lea    rdi,[rsp+0x68]
    0x26d3deb: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3df0: lea    rdi,[rsp+0x20]
    0x26d3df5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3dfa: lea    rdi,[rsp+0x38]
    0x26d3dff: call   1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e04: mov    ebx,0x1
    0x26d3e09: lea    rdi,[rsp+0x8]
    0x26d3e0e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26d3e13: mov    eax,ebx
    0x26d3e15: add    rsp,0x98
    0x26d3e1c: pop    rbx
    0x26d3e1d: pop    r12
    0x26d3e1f: pop    r13
    0x26d3e21: pop    r14
    0x26d3e23: pop    r15
    0x26d3e25: pop    rbp
    0x26d3e26: ret
    0x26d3e27: jmp    26d3e54
    0x26d3e29: jmp    26d3e4d
    0x26d3e2b: jmp    26d3e4d
    0x26d3e2d: jmp    26d3e4d
    0x26d3e2f: jmp    26d3e66
    0x26d3e31: jmp    26d3e40
    0x26d3e33: jmp    26d3e66
    0x26d3e35: jmp    26d3e4d
    0x26d3e37: jmp    26d3e3b
    0x26d3e39: jmp    26d3e4d
    0x26d3e3b: mov    rbx,rax
    0x26d3e3e: jmp    26d3e87
    0x26d3e40: mov    rbx,rax
    0x26d3e43: jmp    26d3e73
    0x26d3e45: jmp    26d3e66
    0x26d3e47: jmp    26d3e66
    0x26d3e49: jmp    26d3e66
    0x26d3e4b: jmp    26d3e54
    0x26d3e4d: mov    rbx,rax
    0x26d3e50: jmp    26d3e7d
    0x26d3e52: jmp    26d3e54
    0x26d3e54: mov    rbx,rax
    0x26d3e57: lea    rdi,[rsp+0x80]
    0x26d3e5f: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e64: jmp    26d3e69
    0x26d3e66: mov    rbx,rax
    0x26d3e69: lea    rdi,[rsp+0x68]
    0x26d3e6e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e73: lea    rdi,[rsp+0x20]
    0x26d3e78: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e7d: lea    rdi,[rsp+0x38]
    0x26d3e82: call   1f64a20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d3e87: lea    rdi,[rsp+0x8]
    0x26d3e8c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26d3e91: mov    rdi,rbx
    0x26d3e94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d3980";
}
// XP2 pending 0x26d3ea0
const char * GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d3ea0: push   rbp
    0x26d3ea1: push   r14
    0x26d3ea3: push   rbx
    0x26d3ea4: mov    rbx,rcx
    0x26d3ea7: mov    ebp,esi
    0x26d3ea9: mov    r14,rdi
    0x26d3eac: lea    rsi,[rip+0x728e9f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d3eb3: mov    rdi,rbx
    0x26d3eb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3ebb: cmp    ebp,0x1
    0x26d3ebe: jne    26d3efc
    0x26d3ec0: cmp    DWORD PTR [r14+0x24],0xffffffff
    0x26d3ec5: je     26d3efc
    0x26d3ec7: lea    rsi,[rip+0x830cc3]        # 2f04b91 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x651>
    0x26d3ece: mov    rdi,rbx
    0x26d3ed1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3ed6: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d3edb: mov    esi,DWORD PTR [r14+0x24]
    0x26d3edf: mov    rdi,rax
    0x26d3ee2: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d3ee7: mov    rdi,rax
    0x26d3eea: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26d3eef: mov    rdi,rbx
    0x26d3ef2: mov    rsi,rax
    0x26d3ef5: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d3efa: jmp    26d3f0b
    0x26d3efc: lea    rsi,[rip+0x830cae]        # 2f04bb1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x671>
    0x26d3f03: mov    rdi,rbx
    0x26d3f06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d3f0b: mov    rdi,rbx
    0x26d3f0e: pop    rbx
    0x26d3f0f: pop    r14
    0x26d3f11: pop    rbp
    0x26d3f12: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d3ea0";
}
// XP2 pending 0x26d3f20
void GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d3f20: push   r15
    0x26d3f22: push   r14
    0x26d3f24: push   rbx
    0x26d3f25: sub    rsp,0x20
    0x26d3f29: mov    rbx,rcx
    0x26d3f2c: mov    r15,rdi
    0x26d3f2f: mov    rdi,rbx
    0x26d3f32: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d3f37: test   al,al
    0x26d3f39: jne    26d3f9f
    0x26d3f3b: mov    rdi,rbx
    0x26d3f3e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d3f43: mov    esi,DWORD PTR [r15+0x20]
    0x26d3f47: mov    rdi,rax
    0x26d3f4a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d3f4f: mov    r14,rax
    0x26d3f52: test   r14,r14
    0x26d3f55: je     26d3f9f
    0x26d3f57: mov    rdi,r14
    0x26d3f5a: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d3f5f: test   al,al
    0x26d3f61: jne    26d3f9f
    0x26d3f63: cmp    DWORD PTR [r15+0x24],0xffffffff
    0x26d3f68: je     26d3f9f
    0x26d3f6a: mov    rbx,rsp
    0x26d3f6d: mov    rdi,rbx
    0x26d3f70: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d3f75: mov    edi,DWORD PTR [r15+0x24]
    0x26d3f79: mov    rsi,rbx
    0x26d3f7c: call   1f8a5c0 <GameCore::Unit::Operations::BuildImprovement::MakeRequest(GameCore::ImprovementTypes, GameCore::Unit::Operations::Request*)@plt>
    0x26d3f81: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d3f86: mov    rbx,QWORD PTR [rax]
    0x26d3f89: mov    rdx,rsp
    0x26d3f8c: xor    ecx,ecx
    0x26d3f8e: mov    rdi,rax
    0x26d3f91: mov    rsi,r14
    0x26d3f94: call   QWORD PTR [rbx+0x68]
    0x26d3f97: mov    rdi,rsp
    0x26d3f9a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d3f9f: add    rsp,0x20
    0x26d3fa3: pop    rbx
    0x26d3fa4: pop    r14
    0x26d3fa6: pop    r15
    0x26d3fa8: ret
    0x26d3fa9: mov    rbx,rax
    0x26d3fac: mov    rdi,rsp
    0x26d3faf: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d3fb4: mov    rdi,rbx
    0x26d3fb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d3f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildProductionNode
// XP2 pending 0x26d3fc0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BuildProductionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d3fc0: push   rbp
    0x26d3fc1: push   r15
    0x26d3fc3: push   r14
    0x26d3fc5: push   r13
    0x26d3fc7: push   r12
    0x26d3fc9: push   rbx
    0x26d3fca: sub    rsp,0x18
    0x26d3fce: mov    rbp,rdx
    0x26d3fd1: mov    r14,rsi
    0x26d3fd4: mov    r15,rdi
    0x26d3fd7: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3fdc: test   rax,rax
    0x26d3fdf: je     26d402f
    0x26d3fe1: mov    DWORD PTR [r15+0x20],0xffffffff
    0x26d3fe9: mov    rdi,r15
    0x26d3fec: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d3ff1: mov    r12,rax
    0x26d3ff4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d3ff9: mov    rcx,QWORD PTR [rax]
    0x26d3ffc: mov    rdi,rax
    0x26d3fff: mov    rsi,r12
    0x26d4002: call   QWORD PTR [rcx+0x78]
    0x26d4005: mov    rbx,rax
    0x26d4008: mov    rax,QWORD PTR [rbx]
    0x26d400b: mov    rdi,rbx
    0x26d400e: call   QWORD PTR [rax+0x38]
    0x26d4011: mov    rdi,rax
    0x26d4014: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x26d4019: cmp    eax,0xffffffff
    0x26d401c: je     26d4039
    0x26d401e: mov    rdi,r14
    0x26d4021: call   1f7b880 <GameCore::Player::Instance::GetUnitModifiedWonderPercent() const@plt>
    0x26d4026: test   eax,eax
    0x26d4028: jg     26d405f
    0x26d402a: jmp    26d41dc
    0x26d402f: mov    ebx,0x4
    0x26d4034: jmp    26d4205
    0x26d4039: mov    rax,QWORD PTR [rbx]
    0x26d403c: mov    rdi,rbx
    0x26d403f: call   QWORD PTR [rax+0x38]
    0x26d4042: mov    rdi,rax
    0x26d4045: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26d404a: cmp    eax,0xffffffff
    0x26d404d: je     26d405f
    0x26d404f: mov    rdi,r14
    0x26d4052: call   1f29b40 <GameCore::Player::Instance::GetUnitModifiedDistrictPercent() const@plt>
    0x26d4057: test   eax,eax
    0x26d4059: jle    26d41dc
    0x26d405f: mov    rdi,rsp
    0x26d4062: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d4067: mov    rdi,r14
    0x26d406a: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d406f: mov    rbx,rax
    0x26d4072: mov    rdi,rbp
    0x26d4075: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d407a: mov    rdx,rsp
    0x26d407d: mov    rdi,rbx
    0x26d4080: mov    esi,eax
    0x26d4082: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d4087: mov    rdi,rsp
    0x26d408a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d408f: mov    ebx,0x1
    0x26d4094: test   eax,eax
    0x26d4096: je     26d41fd
    0x26d409c: mov    DWORD PTR [r15+0x20],0xffffffff
    0x26d40a4: mov    rbx,rsp
    0x26d40a7: mov    rdi,rbx
    0x26d40aa: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d40af: mov    rbp,rax
    0x26d40b2: mov    rdi,rbx
    0x26d40b5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d40ba: xor    ebx,ebx
    0x26d40bc: cmp    rbp,rax
    0x26d40bf: je     26d419e
    0x26d40c5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d40d0: mov    rdi,r14
    0x26d40d3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d40d8: mov    esi,DWORD PTR [rbp+0x0]
    0x26d40db: mov    rdi,rax
    0x26d40de: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d40e3: mov    r13,rax
    0x26d40e6: test   r13,r13
    0x26d40e9: je     26d4189
    0x26d40ef: mov    rdi,r13
    0x26d40f2: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26d40f7: test   eax,eax
    0x26d40f9: jle    26d4189
    0x26d40ff: mov    rdi,r13
    0x26d4102: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d4107: mov    rdi,rax
    0x26d410a: mov    rsi,r12
    0x26d410d: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d4112: test   al,al
    0x26d4114: jne    26d41e3
    0x26d411a: mov    rdi,r13
    0x26d411d: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d4122: test   rax,rax
    0x26d4125: je     26d4152
    0x26d4127: mov    rdi,r13
    0x26d412a: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d412f: mov    edx,0x1
    0x26d4134: mov    ecx,0x1
    0x26d4139: xor    r8d,r8d
    0x26d413c: xor    r9d,r9d
    0x26d413f: mov    rdi,rax
    0x26d4142: mov    rsi,r12
    0x26d4145: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d414a: test   al,al
    0x26d414c: jne    26d41e3
    0x26d4152: mov    rdi,r13
    0x26d4155: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d415a: test   rax,rax
    0x26d415d: je     26d4189
    0x26d415f: mov    rdi,r13
    0x26d4162: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d4167: mov    edx,0x1
    0x26d416c: xor    ecx,ecx
    0x26d416e: xor    r8d,r8d
    0x26d4171: xor    r9d,r9d
    0x26d4174: mov    rdi,rax
    0x26d4177: mov    rsi,r12
    0x26d417a: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d417f: mov    cl,0x1
    0x26d4181: test   al,al
    0x26d4183: jne    26d4187
    0x26d4185: mov    ecx,ebx
    0x26d4187: mov    ebx,ecx
    0x26d4189: add    rbp,0x4
    0x26d418d: mov    rdi,rsp
    0x26d4190: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d4195: cmp    rbp,rax
    0x26d4198: jne    26d40d0
    0x26d419e: mov    eax,DWORD PTR [r15+0x20]
    0x26d41a2: xor    r13d,r13d
    0x26d41a5: cmp    eax,0xffffffff
    0x26d41a8: je     26d41f4
    0x26d41aa: add    r15,0x10
    0x26d41ae: mov    rdi,r15
    0x26d41b1: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d41b6: mov    ebx,0x1
    0x26d41bb: test   rax,rax
    0x26d41be: je     26d41cd
    0x26d41c0: mov    rdi,r15
    0x26d41c3: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d41c8: cmp    BYTE PTR [rax],0x0
    0x26d41cb: je     26d41fd
    0x26d41cd: mov    esi,0xffffffff
    0x26d41d2: mov    rdi,r13
    0x26d41d5: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d41da: jmp    26d41fd
    0x26d41dc: mov    ebx,0x3
    0x26d41e1: jmp    26d4205
    0x26d41e3: mov    rdi,r13
    0x26d41e6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d41eb: mov    DWORD PTR [r15+0x20],eax
    0x26d41ef: cmp    eax,0xffffffff
    0x26d41f2: jne    26d41aa
    0x26d41f4: and    bl,0x1
    0x26d41f7: xor    bl,0x3
    0x26d41fa: movzx  ebx,bl
    0x26d41fd: mov    rdi,rsp
    0x26d4200: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d4205: mov    eax,ebx
    0x26d4207: add    rsp,0x18
    0x26d420b: pop    rbx
    0x26d420c: pop    r12
    0x26d420e: pop    r13
    0x26d4210: pop    r14
    0x26d4212: pop    r15
    0x26d4214: pop    rbp
    0x26d4215: ret
    0x26d4216: jmp    26d421c
    0x26d4218: jmp    26d421c
    0x26d421a: jmp    26d421c
    0x26d421c: mov    rbx,rax
    0x26d421f: mov    rdi,rsp
    0x26d4222: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d4227: mov    rdi,rbx
    0x26d422a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d3fc0";
}
// XP2 pending 0x26d4230
const char * GameCore::AI::BehaviorTree::BuildProductionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d4230: push   rbp
    0x26d4231: push   r14
    0x26d4233: push   rbx
    0x26d4234: mov    rbx,rcx
    0x26d4237: mov    ebp,esi
    0x26d4239: mov    r14,rdi
    0x26d423c: lea    rsi,[rip+0x728b0f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d4243: mov    rdi,rbx
    0x26d4246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d424b: add    ebp,0xfffffffd
    0x26d424e: cmp    ebp,0x2
    0x26d4251: jb     26d4288
    0x26d4253: mov    rdi,r14
    0x26d4256: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d425b: test   rax,rax
    0x26d425e: je     26d4288
    0x26d4260: mov    rdi,r14
    0x26d4263: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d4268: mov    ebp,DWORD PTR [rax]
    0x26d426a: mov    rdi,r14
    0x26d426d: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d4272: mov    ecx,DWORD PTR [rax+0x4]
    0x26d4275: lea    rsi,[rip+0x830958]        # 2f04bd4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x694>
    0x26d427c: xor    eax,eax
    0x26d427e: mov    rdi,rbx
    0x26d4281: mov    edx,ebp
    0x26d4283: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d4288: mov    rdi,rbx
    0x26d428b: pop    rbx
    0x26d428c: pop    r14
    0x26d428e: pop    rbp
    0x26d428f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d4230";
}
// XP2 pending 0x26d42a0
void GameCore::AI::BehaviorTree::BuildProductionNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d42a0: push   r15
    0x26d42a2: push   r14
    0x26d42a4: push   rbx
    0x26d42a5: sub    rsp,0x20
    0x26d42a9: mov    rbx,rcx
    0x26d42ac: mov    r14,rdi
    0x26d42af: mov    rdi,rbx
    0x26d42b2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d42b7: test   al,al
    0x26d42b9: jne    26d43d7
    0x26d42bf: mov    rdi,rbx
    0x26d42c2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d42c7: mov    esi,DWORD PTR [r14+0x20]
    0x26d42cb: mov    rdi,rax
    0x26d42ce: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d42d3: mov    r15,rax
    0x26d42d6: mov    rdi,r14
    0x26d42d9: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d42de: mov    rbx,rax
    0x26d42e1: test   r15,r15
    0x26d42e4: je     26d43d7
    0x26d42ea: mov    rdi,r15
    0x26d42ed: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d42f2: test   al,al
    0x26d42f4: jne    26d43d7
    0x26d42fa: mov    rdi,r15
    0x26d42fd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d4302: mov    rdi,rax
    0x26d4305: mov    rsi,rbx
    0x26d4308: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d430d: test   al,al
    0x26d430f: je     26d43d7
    0x26d4315: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d431a: mov    rcx,QWORD PTR [rax]
    0x26d431d: mov    rdi,rax
    0x26d4320: mov    rsi,rbx
    0x26d4323: call   QWORD PTR [rcx+0x78]
    0x26d4326: mov    r14,rax
    0x26d4329: mov    rax,QWORD PTR [r14]
    0x26d432c: mov    rdi,r14
    0x26d432f: call   QWORD PTR [rax+0x38]
    0x26d4332: mov    rdi,rax
    0x26d4335: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x26d433a: cmp    eax,0xffffffff
    0x26d433d: je     26d4380
    0x26d433f: mov    rdi,rsp
    0x26d4342: call   1eb55d0 <GameCore::Unit::Commands::WonderProduction::MakeRequest()@plt>
    0x26d4347: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d434c: mov    rbx,QWORD PTR [rax]
    0x26d434f: mov    rdx,rsp
    0x26d4352: xor    ecx,ecx
    0x26d4354: xor    r8d,r8d
    0x26d4357: mov    rdi,rax
    0x26d435a: mov    rsi,r15
    0x26d435d: call   QWORD PTR [rbx+0x50]
    0x26d4360: test   al,al
    0x26d4362: je     26d4378
    0x26d4364: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d4369: mov    rcx,QWORD PTR [rax]
    0x26d436c: mov    rdx,rsp
    0x26d436f: mov    rdi,rax
    0x26d4372: mov    rsi,r15
    0x26d4375: call   QWORD PTR [rcx+0x60]
    0x26d4378: mov    rdi,rsp
    0x26d437b: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d4380: mov    rax,QWORD PTR [r14]
    0x26d4383: mov    rdi,r14
    0x26d4386: call   QWORD PTR [rax+0x38]
    0x26d4389: mov    rdi,rax
    0x26d438c: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26d4391: cmp    eax,0xffffffff
    0x26d4394: je     26d43d7
    0x26d4396: mov    rdi,rsp
    0x26d4399: call   1f046b0 <GameCore::Unit::Commands::DistrictProduction::MakeRequest()@plt>
    0x26d439e: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d43a3: mov    rbx,QWORD PTR [rax]
    0x26d43a6: mov    rdx,rsp
    0x26d43a9: xor    ecx,ecx
    0x26d43ab: xor    r8d,r8d
    0x26d43ae: mov    rdi,rax
    0x26d43b1: mov    rsi,r15
    0x26d43b4: call   QWORD PTR [rbx+0x50]
    0x26d43b7: test   al,al
    0x26d43b9: je     26d43cf
    0x26d43bb: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d43c0: mov    rcx,QWORD PTR [rax]
    0x26d43c3: mov    rdx,rsp
    0x26d43c6: mov    rdi,rax
    0x26d43c9: mov    rsi,r15
    0x26d43cc: call   QWORD PTR [rcx+0x60]
    0x26d43cf: mov    rdi,rsp
    0x26d43d2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d43d7: add    rsp,0x20
    0x26d43db: pop    rbx
    0x26d43dc: pop    r14
    0x26d43de: pop    r15
    0x26d43e0: ret
    0x26d43e1: jmp    26d43e3
    0x26d43e3: mov    rbx,rax
    0x26d43e6: mov    rdi,rsp
    0x26d43e9: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d43ee: mov    rdi,rbx
    0x26d43f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d42a0";
}
#endif // XP2 scaffold
