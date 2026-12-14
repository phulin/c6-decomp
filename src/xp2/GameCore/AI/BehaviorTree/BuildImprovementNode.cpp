#include "xp2/GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d3340
GameCore::AI::BehaviorTree::ACTION_STATE BuildImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    xp2::unimplemented(0x26d3340);
}

// XP2 pending 0x26d3750
const char * BuildImprovementNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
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
    xp2::unimplemented(0x26d3750);
}

// XP2 pending 0x26d37e0
void BuildImprovementNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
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
    xp2::unimplemented(0x26d37e0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
