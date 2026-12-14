#include "xp2/GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d5500
GameCore::AI::BehaviorTree::ACTION_STATE FindAvailableUnitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d5500: push   rbp
    0x26d5501: push   r15
    0x26d5503: push   r14
    0x26d5505: push   r13
    0x26d5507: push   r12
    0x26d5509: push   rbx
    0x26d550a: sub    rsp,0xa8
    0x26d5511: mov    rbp,r8
    0x26d5514: mov    QWORD PTR [rsp+0x18],rcx
    0x26d5519: mov    r14,rdi
    0x26d551c: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5521: mov    r15,rax
    0x26d5524: lea    rbx,[r14+0x30]
    0x26d5528: mov    rdi,rbx
    0x26d552b: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26d5530: test   rax,rax
    0x26d5533: mov    QWORD PTR [rsp+0x30],rbp
    0x26d5538: je     26d554b
    0x26d553a: mov    rdi,rbx
    0x26d553d: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26d5542: cmp    BYTE PTR [rax],0x0
    0x26d5545: setne  r12b
    0x26d5549: jmp    26d554e
    0x26d554b: xor    r12d,r12d
    0x26d554e: lea    rbx,[r14+0x40]
    0x26d5552: mov    rdi,rbx
    0x26d5555: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d555a: mov    r13d,0xffffffff
    0x26d5560: test   rax,rax
    0x26d5563: je     26d55c9
    0x26d5565: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d556a: mov    rbp,rax
    0x26d556d: mov    rdi,rbx
    0x26d5570: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d5575: mov    rdi,rax
    0x26d5578: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d557d: mov    rdi,rax
    0x26d5580: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d5585: mov    rdi,rbp
    0x26d5588: mov    esi,eax
    0x26d558a: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x26d558f: test   rax,rax
    0x26d5592: je     26d55c9
    0x26d5594: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d5599: mov    rbp,rax
    0x26d559c: mov    rdi,rbx
    0x26d559f: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d55a4: mov    rdi,rax
    0x26d55a7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d55ac: mov    rdi,rax
    0x26d55af: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d55b4: mov    rdi,rbp
    0x26d55b7: mov    esi,eax
    0x26d55b9: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x26d55be: mov    rdi,rax
    0x26d55c1: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26d55c6: mov    r13d,eax
    0x26d55c9: test   r15,r15
    0x26d55cc: je     26d560d
    0x26d55ce: mov    al,0x1
    0x26d55d0: mov    DWORD PTR [rsp+0xc],eax
    0x26d55d4: cmp    r13d,0xffffffff
    0x26d55d8: je     26d562b
    0x26d55da: mov    rdi,r15
    0x26d55dd: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d55e2: test   eax,eax
    0x26d55e4: jne    26d562b
    0x26d55e6: lea    rbx,[rsp+0x88]
    0x26d55ee: mov    edx,0xffffffff
    0x26d55f3: xor    ecx,ecx
    0x26d55f5: mov    rdi,rbx
    0x26d55f8: mov    esi,r13d
    0x26d55fb: call   1e7fe20 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d5600: mov    rdi,r15
    0x26d5603: mov    rsi,rbx
    0x26d5606: call   1f77780 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>&&)@plt>
    0x26d560b: jmp    26d562b
    0x26d560d: mov    DWORD PTR [rsp+0xc],0x0
    0x26d5615: cmp    r13d,0xffffffff
    0x26d5619: jne    26d562b
    0x26d561b: mov    eax,r12d
    0x26d561e: xor    al,0x1
    0x26d5620: mov    ebx,0x4
    0x26d5625: jne    26d5b46
    0x26d562b: lea    rbx,[r14+0x10]
    0x26d562f: mov    rdi,rbx
    0x26d5632: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d5637: test   rax,rax
    0x26d563a: je     26d5653
    0x26d563c: mov    rdi,rbx
    0x26d563f: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d5644: lea    rdi,[rsp+0x58]
    0x26d5649: mov    rsi,rax
    0x26d564c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d5651: jmp    26d565d
    0x26d5653: lea    rdi,[rsp+0x58]
    0x26d5658: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d565d: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d5662: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26d5667: mov    QWORD PTR [rsp+0x50],rax
    0x26d566c: test   r15,r15
    0x26d566f: je     26d567d
    0x26d5671: mov    rdi,r15
    0x26d5674: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5679: test   eax,eax
    0x26d567b: jne    26d56b9
    0x26d567d: cmp    r13d,0xffffffff
    0x26d5681: jne    26d56b9
    0x26d5683: mov    eax,r12d
    0x26d5686: xor    al,0x1
    0x26d5688: je     26d56b9
    0x26d568a: add    r14,0x20
    0x26d568e: mov    rdi,r14
    0x26d5691: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5696: mov    ebx,0x1
    0x26d569b: test   rax,rax
    0x26d569e: je     26d5b46
    0x26d56a4: mov    rdi,r14
    0x26d56a7: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d56ac: mov    rdi,rax
    0x26d56af: call   1f38f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d56b4: jmp    26d5b46
    0x26d56b9: lea    rdi,[rsp+0x38]
    0x26d56be: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d56c3: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d56c8: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d56cd: mov    rbx,rax
    0x26d56d0: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d56d5: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d56da: lea    rdx,[rsp+0x38]
    0x26d56df: mov    rdi,rbx
    0x26d56e2: mov    esi,eax
    0x26d56e4: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d56e9: mov    DWORD PTR [rsp+0x24],r13d
    0x26d56ee: mov    DWORD PTR [rsp+0x8],r12d
    0x26d56f3: lea    rbx,[rsp+0x38]
    0x26d56f8: mov    rdi,rbx
    0x26d56fb: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5700: mov    r12,rax
    0x26d5703: mov    rdi,rbx
    0x26d5706: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d570b: cmp    r12,rax
    0x26d570e: mov    QWORD PTR [rsp+0x10],r14
    0x26d5713: je     26d58d9
    0x26d5719: lea    rax,[r14+0x20]
    0x26d571d: mov    QWORD PTR [rsp+0x28],rax
    0x26d5722: xor    eax,eax
    0x26d5724: mov    QWORD PTR [rsp],rax
    0x26d5728: lea    rbx,[rsp+0x38]
    0x26d572d: nop    DWORD PTR [rax]
    0x26d5730: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5735: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d573a: mov    esi,DWORD PTR [r12]
    0x26d573e: mov    rdi,rax
    0x26d5741: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d5746: mov    rbp,rax
    0x26d5749: test   rbp,rbp
    0x26d574c: je     26d58a0
    0x26d5752: mov    rdi,rbp
    0x26d5755: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d575a: test   al,al
    0x26d575c: jne    26d58a0
    0x26d5762: cmp    BYTE PTR [rsp+0xc],0x0
    0x26d5767: je     26d5800
    0x26d576d: mov    rdi,r15
    0x26d5770: call   1f73e30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5775: mov    r14,rax
    0x26d5778: jmp    26d5784
    0x26d577a: nop    WORD PTR [rax+rax*1+0x0]
    0x26d5780: add    r14,0xc
    0x26d5784: mov    rdi,r15
    0x26d5787: call   1ec9b00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d578c: cmp    r14,rax
    0x26d578f: je     26d5800
    0x26d5791: mov    ebx,DWORD PTR [r14]
    0x26d5794: mov    rdi,rbp
    0x26d5797: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d579c: cmp    ebx,eax
    0x26d579e: jne    26d5780
    0x26d57a0: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d57a5: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d57aa: mov    cl,0x1
    0x26d57ac: mov    QWORD PTR [rsp],rcx
    0x26d57b0: test   rax,rax
    0x26d57b3: je     26d5780
    0x26d57b5: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d57ba: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d57bf: mov    rbx,rax
    0x26d57c2: mov    rdi,rbp
    0x26d57c5: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d57ca: mov    edx,0xffffffff
    0x26d57cf: xor    ecx,ecx
    0x26d57d1: mov    r13,r15
    0x26d57d4: lea    r15,[rsp+0x88]
    0x26d57dc: mov    rdi,r15
    0x26d57df: mov    esi,eax
    0x26d57e1: call   1e628a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d57e6: mov    rdi,rbx
    0x26d57e9: mov    rsi,r15
    0x26d57ec: mov    r15,r13
    0x26d57ef: call   1f615f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>&&)@plt>
    0x26d57f4: jmp    26d5780
    0x26d57f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d5800: mov    rdi,rbp
    0x26d5803: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d5808: lea    rbx,[rsp+0x38]
    0x26d580d: cmp    eax,DWORD PTR [rsp+0x24]
    0x26d5811: jne    26d5867
    0x26d5813: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d5818: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d581d: mov    cl,0x1
    0x26d581f: mov    QWORD PTR [rsp],rcx
    0x26d5823: test   rax,rax
    0x26d5826: je     26d5867
    0x26d5828: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d582d: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5832: mov    r14,rax
    0x26d5835: mov    rdi,rbp
    0x26d5838: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d583d: mov    edx,0xffffffff
    0x26d5842: xor    ecx,ecx
    0x26d5844: mov    r13,r15
    0x26d5847: lea    r15,[rsp+0x88]
    0x26d584f: mov    rdi,r15
    0x26d5852: mov    esi,eax
    0x26d5854: call   1e628a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d5859: mov    rdi,r14
    0x26d585c: mov    rsi,r15
    0x26d585f: mov    r15,r13
    0x26d5862: call   1f615f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>&&)@plt>
    0x26d5867: cmp    BYTE PTR [rsp+0x8],0x0
    0x26d586c: je     26d58a0
    0x26d586e: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d5873: mov    edx,0x1
    0x26d5878: xor    ecx,ecx
    0x26d587a: mov    rdi,rax
    0x26d587d: mov    rsi,rbp
    0x26d5880: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x26d5885: mov    cl,0x1
    0x26d5887: test   al,al
    0x26d5889: jne    26d5891
    0x26d588b: mov    rax,QWORD PTR [rsp]
    0x26d588f: mov    ecx,eax
    0x26d5891: mov    eax,ecx
    0x26d5893: mov    QWORD PTR [rsp],rax
    0x26d5897: nop    WORD PTR [rax+rax*1+0x0]
    0x26d58a0: add    r12,0x4
    0x26d58a4: mov    rdi,rbx
    0x26d58a7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d58ac: cmp    r12,rax
    0x26d58af: jne    26d5730
    0x26d58b5: cmp    BYTE PTR [rsp+0xc],0x0
    0x26d58ba: je     26d58e6
    0x26d58bc: lea    rdi,[rsp+0x70]
    0x26d58c1: mov    rsi,r15
    0x26d58c4: call   1ebc3a0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26d58c9: mov    r12,QWORD PTR [rsp+0x10]
    0x26d58ce: mov    ebx,DWORD PTR [rsp+0x8]
    0x26d58d2: mov    rbp,QWORD PTR [rsp+0x30]
    0x26d58d7: jmp    26d58fe
    0x26d58d9: xor    eax,eax
    0x26d58db: mov    QWORD PTR [rsp],rax
    0x26d58df: cmp    BYTE PTR [rsp+0xc],0x0
    0x26d58e4: jne    26d58bc
    0x26d58e6: lea    rdi,[rsp+0x70]
    0x26d58eb: call   1e6f6f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d58f0: mov    r12,QWORD PTR [rsp+0x10]
    0x26d58f5: mov    ebx,DWORD PTR [rsp+0x8]
    0x26d58f9: mov    rbp,QWORD PTR [rsp+0x30]
    0x26d58fe: movzx  ecx,bl
    0x26d5901: lea    rdi,[rsp+0x88]
    0x26d5909: lea    rsi,[rsp+0x70]
    0x26d590e: lea    rdx,[rsp+0x58]
    0x26d5913: call   1f7a750 <GameCore::AI::BehaviorTree::FindUnitsEvaluator::FindUnitsEvaluator(Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::PlotCoord const&, bool)@plt>
    0x26d5918: test   BYTE PTR [rsp],0x1
    0x26d591c: sete   al
    0x26d591f: or     al,bl
    0x26d5921: cmp    al,0x1
    0x26d5923: jne    26d5b25
    0x26d5929: mov    rdi,rbp
    0x26d592c: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x26d5931: mov    r14d,eax
    0x26d5934: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5939: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d593e: mov    r13,rax
    0x26d5941: mov    rdi,rbp
    0x26d5944: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d5949: mov    ebx,eax
    0x26d594b: lea    rdi,[rsp+0x60]
    0x26d5950: mov    rsi,rbp
    0x26d5953: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x26d5958: lea    rdi,[rsp+0x60]
    0x26d595d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26d5962: lea    rcx,[rsp+0x88]
    0x26d596a: xor    r9d,r9d
    0x26d596d: mov    rdi,r13
    0x26d5970: mov    esi,r14d
    0x26d5973: mov    edx,ebx
    0x26d5975: mov    r8d,eax
    0x26d5978: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x26d597d: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5982: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d5987: mov    rbx,rax
    0x26d598a: mov    rdi,rbp
    0x26d598d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d5992: lea    rdx,[rsp+0x38]
    0x26d5997: mov    rdi,rbx
    0x26d599a: mov    esi,eax
    0x26d599c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d59a1: lea    rbx,[rsp+0x38]
    0x26d59a6: mov    rdi,rbx
    0x26d59a9: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d59ae: mov    r14,rax
    0x26d59b1: mov    rdi,rbx
    0x26d59b4: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d59b9: cmp    r14,rax
    0x26d59bc: je     26d5b25
    0x26d59c2: add    r12,0x20
    0x26d59c6: mov    QWORD PTR [rsp+0x10],r12
    0x26d59cb: lea    rbp,[rsp+0x38]
    0x26d59d0: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d59d5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d59da: mov    esi,DWORD PTR [r14]
    0x26d59dd: mov    rdi,rax
    0x26d59e0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d59e5: mov    r12,rax
    0x26d59e8: test   r12,r12
    0x26d59eb: je     26d5b10
    0x26d59f1: cmp    QWORD PTR [rsp+0x50],0x0
    0x26d59f7: je     26d5a08
    0x26d59f9: xor    edx,edx
    0x26d59fb: mov    rdi,QWORD PTR [rsp+0x50]
    0x26d5a00: mov    rsi,r12
    0x26d5a03: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x26d5a08: cmp    BYTE PTR [rsp+0xc],0x0
    0x26d5a0d: je     26d5a8c
    0x26d5a0f: mov    rdi,r15
    0x26d5a12: call   1f73e30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5a17: mov    rbx,rax
    0x26d5a1a: jmp    26d5a24
    0x26d5a1c: nop    DWORD PTR [rax+0x0]
    0x26d5a20: add    rbx,0xc
    0x26d5a24: mov    rdi,r15
    0x26d5a27: call   1ec9b00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5a2c: cmp    rbx,rax
    0x26d5a2f: je     26d5a8c
    0x26d5a31: mov    ebp,DWORD PTR [rbx]
    0x26d5a33: mov    rdi,r12
    0x26d5a36: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d5a3b: cmp    ebp,eax
    0x26d5a3d: jne    26d5a20
    0x26d5a3f: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d5a44: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5a49: mov    cl,0x1
    0x26d5a4b: mov    QWORD PTR [rsp],rcx
    0x26d5a4f: test   rax,rax
    0x26d5a52: je     26d5a20
    0x26d5a54: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d5a59: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5a5e: mov    rbp,rax
    0x26d5a61: mov    rdi,r12
    0x26d5a64: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d5a69: mov    edx,0xffffffff
    0x26d5a6e: xor    ecx,ecx
    0x26d5a70: lea    r13,[rsp+0x60]
    0x26d5a75: mov    rdi,r13
    0x26d5a78: mov    esi,eax
    0x26d5a7a: call   1e628a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d5a7f: mov    rdi,rbp
    0x26d5a82: mov    rsi,r13
    0x26d5a85: call   1f615f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>&&)@plt>
    0x26d5a8a: jmp    26d5a20
    0x26d5a8c: mov    rdi,r12
    0x26d5a8f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d5a94: lea    rbp,[rsp+0x38]
    0x26d5a99: cmp    eax,DWORD PTR [rsp+0x24]
    0x26d5a9d: jne    26d5aea
    0x26d5a9f: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d5aa4: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5aa9: mov    cl,0x1
    0x26d5aab: mov    QWORD PTR [rsp],rcx
    0x26d5aaf: test   rax,rax
    0x26d5ab2: je     26d5aea
    0x26d5ab4: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d5ab9: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5abe: mov    rbx,rax
    0x26d5ac1: mov    rdi,r12
    0x26d5ac4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d5ac9: mov    edx,0xffffffff
    0x26d5ace: xor    ecx,ecx
    0x26d5ad0: lea    r12,[rsp+0x60]
    0x26d5ad5: mov    rdi,r12
    0x26d5ad8: mov    esi,eax
    0x26d5ada: call   1e628a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d5adf: mov    rdi,rbx
    0x26d5ae2: mov    rsi,r12
    0x26d5ae5: call   1f615f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>&&)@plt>
    0x26d5aea: cmp    BYTE PTR [rsp+0x8],0x0
    0x26d5aef: je     26d5b10
    0x26d5af1: mov    rdi,rbp
    0x26d5af4: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5af9: test   eax,eax
    0x26d5afb: je     26d5b10
    0x26d5afd: mov    al,0x1
    0x26d5aff: mov    QWORD PTR [rsp],rax
    0x26d5b03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d5b10: add    r14,0x4
    0x26d5b14: mov    rdi,rbp
    0x26d5b17: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5b1c: cmp    r14,rax
    0x26d5b1f: jne    26d59d0
    0x26d5b25: mov    rax,QWORD PTR [rsp]
    0x26d5b29: add    al,al
    0x26d5b2b: and    al,0x2
    0x26d5b2d: xor    al,0x3
    0x26d5b2f: movzx  ebx,al
    0x26d5b32: lea    rdi,[rsp+0x70]
    0x26d5b37: call   1f5bf60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d5b3c: lea    rdi,[rsp+0x38]
    0x26d5b41: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d5b46: mov    eax,ebx
    0x26d5b48: add    rsp,0xa8
    0x26d5b4f: pop    rbx
    0x26d5b50: pop    r12
    0x26d5b52: pop    r13
    0x26d5b54: pop    r14
    0x26d5b56: pop    r15
    0x26d5b58: pop    rbp
    0x26d5b59: ret
    0x26d5b5a: jmp    26d5b6c
    0x26d5b5c: jmp    26d5b7d
    0x26d5b5e: jmp    26d5b6c
    0x26d5b60: jmp    26d5b7d
    0x26d5b62: jmp    26d5b6c
    0x26d5b64: jmp    26d5b7d
    0x26d5b66: jmp    26d5b6c
    0x26d5b68: jmp    26d5b6c
    0x26d5b6a: jmp    26d5b7d
    0x26d5b6c: mov    rbx,rax
    0x26d5b6f: lea    rdi,[rsp+0x70]
    0x26d5b74: call   1f5bf60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d5b79: jmp    26d5b80
    0x26d5b7b: jmp    26d5b7d
    0x26d5b7d: mov    rbx,rax
    0x26d5b80: lea    rdi,[rsp+0x38]
    0x26d5b85: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d5b8a: mov    rdi,rbx
    0x26d5b8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d5500);
}

// XP2 pending 0x26d5ba0
const char * FindAvailableUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d5ba0: push   rbp
    0x26d5ba1: push   r15
    0x26d5ba3: push   r14
    0x26d5ba5: push   rbx
    0x26d5ba6: push   rax
    0x26d5ba7: mov    r15,rcx
    0x26d5baa: mov    ebp,esi
    0x26d5bac: mov    rbx,rdi
    0x26d5baf: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d5bb4: test   rax,rax
    0x26d5bb7: je     26d5bf0
    0x26d5bb9: mov    rdi,rbx
    0x26d5bbc: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d5bc1: mov    rdi,rax
    0x26d5bc4: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5bc9: test   eax,eax
    0x26d5bcb: je     26d5c02
    0x26d5bcd: mov    rdi,rbx
    0x26d5bd0: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d5bd5: xor    esi,esi
    0x26d5bd7: mov    rdi,rax
    0x26d5bda: call   1e3cfc0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d5bdf: mov    r14d,DWORD PTR [rax]
    0x26d5be2: cmp    ebp,0x1
    0x26d5be5: jne    26d5c13
    0x26d5be7: lea    rsi,[rip+0x82f04e]        # 2f04c3c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6fc>
    0x26d5bee: jmp    26d5c1a
    0x26d5bf0: lea    rax,[rip+0x72715b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d5bf7: add    rsp,0x8
    0x26d5bfb: pop    rbx
    0x26d5bfc: pop    r14
    0x26d5bfe: pop    r15
    0x26d5c00: pop    rbp
    0x26d5c01: ret
    0x26d5c02: lea    rsi,[rip+0x82f053]        # 2f04c5c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x71c>
    0x26d5c09: mov    rdi,r15
    0x26d5c0c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d5c11: jmp    26d5c66
    0x26d5c13: lea    rsi,[rip+0x82f02a]        # 2f04c44 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x704>
    0x26d5c1a: mov    rdi,r15
    0x26d5c1d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d5c22: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d5c27: mov    rdi,rax
    0x26d5c2a: mov    esi,r14d
    0x26d5c2d: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x26d5c32: test   rax,rax
    0x26d5c35: je     26d5c57
    0x26d5c37: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d5c3c: mov    rdi,rax
    0x26d5c3f: mov    esi,r14d
    0x26d5c42: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d5c47: mov    rdi,rax
    0x26d5c4a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26d5c4f: mov    rdi,r15
    0x26d5c52: mov    rsi,rax
    0x26d5c55: jmp    26d5c61
    0x26d5c57: lea    rsi,[rip+0x82eff0]        # 2f04c4e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x70e>
    0x26d5c5e: mov    rdi,r15
    0x26d5c61: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d5c66: mov    rdi,r15
    0x26d5c69: add    rsp,0x8
    0x26d5c6d: pop    rbx
    0x26d5c6e: pop    r14
    0x26d5c70: pop    r15
    0x26d5c72: pop    rbp
    0x26d5c73: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d5ba0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
