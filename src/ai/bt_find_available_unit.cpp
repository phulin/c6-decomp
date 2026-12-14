
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindAvailableUnitNode
// XP2 pending 0x26d5500
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::FindAvailableUnitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    throw "TODO: reconstruct 0x26d5500";
}
// XP2 pending 0x26d5ba0
const char * GameCore::AI::BehaviorTree::FindAvailableUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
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
    throw "TODO: reconstruct 0x26d5ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindTargetsNode
// XP2 pending 0x26d5c80
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::FindTargetsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d5c80: push   rbp
    0x26d5c81: push   r15
    0x26d5c83: push   r14
    0x26d5c85: push   r13
    0x26d5c87: push   r12
    0x26d5c89: push   rbx
    0x26d5c8a: sub    rsp,0xf8
    0x26d5c91: mov    r15,r8
    0x26d5c94: mov    QWORD PTR [rsp+0x18],rcx
    0x26d5c99: mov    rbx,rdi
    0x26d5c9c: lea    rdi,[rbx+0x10]
    0x26d5ca0: call   1ede540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5ca5: mov    r13,rax
    0x26d5ca8: test   r13,r13
    0x26d5cab: je     26d5cb5
    0x26d5cad: mov    rdi,r13
    0x26d5cb0: call   1e348c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d5cb5: lea    rdi,[rbx+0x20]
    0x26d5cb9: call   1f713b0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5cbe: mov    r14,rax
    0x26d5cc1: test   r14,r14
    0x26d5cc4: je     26d5cce
    0x26d5cc6: mov    rdi,r14
    0x26d5cc9: call   1f5d240 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d5cce: lea    rbp,[rbx+0x30]
    0x26d5cd2: mov    rdi,rbp
    0x26d5cd5: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d5cda: test   rax,rax
    0x26d5cdd: je     26d5ced
    0x26d5cdf: mov    rdi,rbp
    0x26d5ce2: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d5ce7: mov    DWORD PTR [rax],0x64
    0x26d5ced: mov    rdi,rbx
    0x26d5cf0: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d5cf5: mov    ebp,0x3
    0x26d5cfa: test   rax,rax
    0x26d5cfd: je     26d6172
    0x26d5d03: mov    rdi,rbx
    0x26d5d06: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d5d0b: cmp    BYTE PTR [rax],0x0
    0x26d5d0e: je     26d6172
    0x26d5d14: mov    QWORD PTR [rsp+0x40],r14
    0x26d5d19: lea    rdi,[rsp+0x98]
    0x26d5d21: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d5d26: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5d2b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d5d30: mov    rbx,rax
    0x26d5d33: mov    rdi,r15
    0x26d5d36: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d5d3b: lea    rdx,[rsp+0x98]
    0x26d5d43: mov    rdi,rbx
    0x26d5d46: mov    esi,eax
    0x26d5d48: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d5d4d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26d5d52: mov    rdi,rax
    0x26d5d55: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26d5d5a: mov    r12,rax
    0x26d5d5d: lea    rdi,[rsp+0x80]
    0x26d5d65: call   1f46b20 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d5d6a: mov    QWORD PTR [rsp+0x68],r13
    0x26d5d6f: lea    rdi,[rsp+0x98]
    0x26d5d77: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5d7c: mov    esi,eax
    0x26d5d7e: lea    rdi,[rsp+0x80]
    0x26d5d86: call   1f051b0 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d5d8b: lea    rbp,[rsp+0x98]
    0x26d5d93: mov    rdi,rbp
    0x26d5d96: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5d9b: mov    rbx,rax
    0x26d5d9e: mov    rdi,rbp
    0x26d5da1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5da6: mov    rbp,rax
    0x26d5da9: cmp    rbx,rbp
    0x26d5dac: je     26d5dfe
    0x26d5dae: lea    r13,[rsp+0x80]
    0x26d5db6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d5dc0: mov    r15d,DWORD PTR [rbx]
    0x26d5dc3: mov    rdi,r13
    0x26d5dc6: call   1f7b4b0 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26d5dcb: mov    r14,rax
    0x26d5dce: mov    ecx,0xffffffff
    0x26d5dd3: mov    rdi,r14
    0x26d5dd6: mov    rsi,QWORD PTR [rsp+0x18]
    0x26d5ddb: mov    edx,r15d
    0x26d5dde: call   1f82100 <GameCore::AI::BehaviorTree::NearestCityJob::Initialize(GameCore::Player::Instance const&, unsigned int, GameCore::DistrictTypes)@plt>
    0x26d5de3: mov    rdi,r12
    0x26d5de6: mov    rsi,r14
    0x26d5de9: lea    rdx,[rip+0x82ee7e]        # 2f04c6e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x72e>
    0x26d5df0: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x26d5df5: add    rbx,0x4
    0x26d5df9: cmp    rbp,rbx
    0x26d5dfc: jne    26d5dc0
    0x26d5dfe: mov    rdi,r12
    0x26d5e01: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x26d5e06: mov    rdi,r12
    0x26d5e09: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x26d5e0e: lea    rdi,[rsp+0x10]
    0x26d5e13: xor    esi,esi
    0x26d5e15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26d5e1a: lea    rbx,[rsp+0x80]
    0x26d5e22: mov    rdi,rbx
    0x26d5e25: call   1ee06b0 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5e2a: mov    rbp,rax
    0x26d5e2d: mov    rdi,rbx
    0x26d5e30: call   1e3ba90 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5e35: mov    QWORD PTR [rsp+0x70],rax
    0x26d5e3a: cmp    rbp,rax
    0x26d5e3d: je     26d614b
    0x26d5e43: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x26d5e4b: xor    eax,eax
    0x26d5e4d: mov    QWORD PTR [rsp+0x38],rax
    0x26d5e52: lea    r12,[rsp+0xb0]
    0x26d5e5a: lea    r14,[rsp+0x78]
    0x26d5e5f: mov    DWORD PTR [rsp+0xc],0x0
    0x26d5e67: nop    WORD PTR [rax+rax*1+0x0]
    0x26d5e70: mov    rdi,r12
    0x26d5e73: mov    rsi,rbp
    0x26d5e76: call   1ed52a0 <GameCore::AI::BehaviorTree::NearestCityJob::NearestCityJob(GameCore::AI::BehaviorTree::NearestCityJob const&)@plt>
    0x26d5e7b: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5e80: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d5e85: mov    rbx,rax
    0x26d5e88: mov    rdi,r12
    0x26d5e8b: call   1f1d9e0 <GameCore::AI::BehaviorTree::NearestCityJob::GetUnit() const@plt>
    0x26d5e90: mov    rdi,rbx
    0x26d5e93: mov    esi,eax
    0x26d5e95: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d5e9a: mov    rbx,rax
    0x26d5e9d: test   rbx,rbx
    0x26d5ea0: je     26d60f0
    0x26d5ea6: mov    r15,r14
    0x26d5ea9: lea    r13,[rsp+0x28]
    0x26d5eae: mov    rdi,r13
    0x26d5eb1: mov    rsi,r12
    0x26d5eb4: call   1f8ab30 <GameCore::AI::BehaviorTree::NearestCityJob::GetPlot() const@plt>
    0x26d5eb9: mov    rdi,r13
    0x26d5ebc: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d5ec1: test   al,al
    0x26d5ec3: je     26d5ef0
    0x26d5ec5: mov    rdi,r13
    0x26d5ec8: mov    rsi,r12
    0x26d5ecb: call   1f8ab30 <GameCore::AI::BehaviorTree::NearestCityJob::GetPlot() const@plt>
    0x26d5ed0: mov    rdi,rbx
    0x26d5ed3: mov    rsi,r13
    0x26d5ed6: call   1e96040 <GameCore::Unit::Instance::SetAiGoal(GameCore::PlotCoord const&)@plt>
    0x26d5edb: mov    al,0x1
    0x26d5edd: mov    DWORD PTR [rsp+0xc],eax
    0x26d5ee1: mov    r14,r15
    0x26d5ee4: jmp    26d60f0
    0x26d5ee9: nop    DWORD PTR [rax+0x0]
    0x26d5ef0: mov    rdi,r12
    0x26d5ef3: call   1f853b0 <GameCore::AI::BehaviorTree::NearestCityJob::GetNeededDistrict() const@plt>
    0x26d5ef8: cmp    eax,0xffffffff
    0x26d5efb: je     26d5f49
    0x26d5efd: mov    esi,0x1
    0x26d5f02: mov    rdi,rbx
    0x26d5f05: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d5f0a: mov    r14,r15
    0x26d5f0d: mov    r15,QWORD PTR [rsp+0x68]
    0x26d5f12: test   r15,r15
    0x26d5f15: je     26d60f0
    0x26d5f1b: mov    rdi,r12
    0x26d5f1e: call   1f853b0 <GameCore::AI::BehaviorTree::NearestCityJob::GetNeededDistrict() const@plt>
    0x26d5f23: mov    edx,0xffffffff
    0x26d5f28: xor    ecx,ecx
    0x26d5f2a: lea    rbx,[rsp+0x28]
    0x26d5f2f: mov    rdi,rbx
    0x26d5f32: mov    esi,eax
    0x26d5f34: call   1ea33e0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority(GameCore::DistrictTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d5f39: mov    rdi,r15
    0x26d5f3c: mov    rsi,rbx
    0x26d5f3f: call   1fb39f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>&&)@plt>
    0x26d5f44: jmp    26d60f0
    0x26d5f49: mov    rdi,r12
    0x26d5f4c: call   1f57db0 <GameCore::AI::BehaviorTree::NearestCityJob::GetNeedsGreatWorkBuilding() const@plt>
    0x26d5f51: test   al,al
    0x26d5f53: mov    r14,r15
    0x26d5f56: je     26d60f0
    0x26d5f5c: mov    esi,0x1
    0x26d5f61: mov    rdi,rbx
    0x26d5f64: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d5f69: mov    al,0x1
    0x26d5f6b: mov    QWORD PTR [rsp+0x38],rax
    0x26d5f70: cmp    QWORD PTR [rsp+0x40],0x0
    0x26d5f76: je     26d60f0
    0x26d5f7c: mov    rdi,rbx
    0x26d5f7f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d5f84: mov    rdi,rax
    0x26d5f87: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x26d5f8c: mov    rdi,rax
    0x26d5f8f: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x26d5f94: mov    r13,rax
    0x26d5f97: mov    rdi,r13
    0x26d5f9a: call   1e7a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::begin() const@plt>
    0x26d5f9f: mov    rbx,rax
    0x26d5fa2: mov    rdi,r13
    0x26d5fa5: call   1e59a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::end() const@plt>
    0x26d5faa: mov    QWORD PTR [rsp+0x60],rax
    0x26d5faf: cmp    rbx,rax
    0x26d5fb2: je     26d60f0
    0x26d5fb8: mov    rdi,QWORD PTR [rbx]
    0x26d5fbb: test   rdi,rdi
    0x26d5fbe: je     26d60d8
    0x26d5fc4: call   1f2aae0 <GameCore::Definition::GreatWork::GetBuildingCollection() const@plt>
    0x26d5fc9: mov    r13,rax
    0x26d5fcc: mov    rdi,r13
    0x26d5fcf: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x26d5fd4: mov    QWORD PTR [rsp+0x20],rax
    0x26d5fd9: mov    rdi,r13
    0x26d5fdc: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x26d5fe1: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d5fe6: cmp    rcx,rax
    0x26d5fe9: je     26d60d8
    0x26d5fef: mov    QWORD PTR [rsp+0x58],rbx
    0x26d5ff4: mov    QWORD PTR [rsp+0x50],rax
    0x26d5ff9: mov    rdi,QWORD PTR [rcx]
    0x26d5ffc: test   rdi,rdi
    0x26d5fff: je     26d60cb
    0x26d6005: mov    QWORD PTR [rsp+0x20],rcx
    0x26d600a: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x26d600f: mov    r13d,eax
    0x26d6012: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d6017: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26d601c: mov    rbx,rax
    0x26d601f: mov    rdi,rbx
    0x26d6022: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26d6027: mov    QWORD PTR [rsp+0x28],rax
    0x26d602c: mov    rdi,rbx
    0x26d602f: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26d6034: mov    QWORD PTR [rsp+0x48],rax
    0x26d6039: lea    rbx,[rsp+0x28]
    0x26d603e: jmp    26d604d
    0x26d6040: lea    rbx,[rsp+0x28]
    0x26d6045: mov    rdi,rbx
    0x26d6048: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d604d: mov    rdi,rbx
    0x26d6050: lea    rsi,[rsp+0x48]
    0x26d6055: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d605a: test   al,al
    0x26d605c: je     26d60b9
    0x26d605e: mov    rdi,rbx
    0x26d6061: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d6066: mov    rdi,rax
    0x26d6069: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26d606e: mov    rbx,rax
    0x26d6071: xor    edx,edx
    0x26d6073: xor    ecx,ecx
    0x26d6075: mov    rdi,rbx
    0x26d6078: mov    esi,r13d
    0x26d607b: call   1efeff0 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::BuildingTypes, GameCore::PlotCoord*, FixedPointT<8u>*) const@plt>
    0x26d6080: mov    r14,r15
    0x26d6083: mov    rdi,r14
    0x26d6086: mov    rsi,rbx
    0x26d6089: mov    edx,r13d
    0x26d608c: mov    rcx,rax
    0x26d608f: call   1e52ca0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::BuildingTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26d6094: mov    rdi,r14
    0x26d6097: lea    rsi,[rsp+0x10]
    0x26d609c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26d60a1: test   al,al
    0x26d60a3: je     26d6040
    0x26d60a5: lea    rdi,[rsp+0x10]
    0x26d60aa: mov    rsi,r15
    0x26d60ad: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26d60b2: mov    DWORD PTR [rsp+0x14],r13d
    0x26d60b7: jmp    26d6040
    0x26d60b9: mov    r14,r15
    0x26d60bc: mov    rbx,QWORD PTR [rsp+0x58]
    0x26d60c1: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d60c6: mov    rax,QWORD PTR [rsp+0x50]
    0x26d60cb: add    rcx,0x8
    0x26d60cf: cmp    rcx,rax
    0x26d60d2: jne    26d5ff9
    0x26d60d8: add    rbx,0x8
    0x26d60dc: cmp    rbx,QWORD PTR [rsp+0x60]
    0x26d60e1: jne    26d5fb8
    0x26d60e7: nop    WORD PTR [rax+rax*1+0x0]
    0x26d60f0: mov    rdi,r12
    0x26d60f3: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d60f8: add    rbp,0x48
    0x26d60fc: cmp    rbp,QWORD PTR [rsp+0x70]
    0x26d6101: jne    26d5e70
    0x26d6107: mov    esi,DWORD PTR [rsp+0x14]
    0x26d610b: cmp    esi,0xffffffff
    0x26d610e: je     26d6145
    0x26d6110: mov    rbp,QWORD PTR [rsp+0x40]
    0x26d6115: test   rbp,rbp
    0x26d6118: je     26d6145
    0x26d611a: mov    rax,QWORD PTR [rsp+0x38]
    0x26d611f: and    al,0x1
    0x26d6121: je     26d6145
    0x26d6123: lea    rbx,[rsp+0xb0]
    0x26d612b: mov    edx,0xffffffff
    0x26d6130: xor    ecx,ecx
    0x26d6132: mov    rdi,rbx
    0x26d6135: call   1f77ac0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>::BehaviorTreePriority(GameCore::BuildingTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d613a: mov    rdi,rbp
    0x26d613d: mov    rsi,rbx
    0x26d6140: call   1ea0db0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>&&)@plt>
    0x26d6145: mov    ecx,DWORD PTR [rsp+0xc]
    0x26d6149: jmp    26d614d
    0x26d614b: xor    ecx,ecx
    0x26d614d: add    cl,cl
    0x26d614f: and    cl,0x2
    0x26d6152: xor    cl,0x3
    0x26d6155: movzx  ebp,cl
    0x26d6158: lea    rdi,[rsp+0x80]
    0x26d6160: call   1ea5990 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6165: lea    rdi,[rsp+0x98]
    0x26d616d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6172: mov    eax,ebp
    0x26d6174: add    rsp,0xf8
    0x26d617b: pop    rbx
    0x26d617c: pop    r12
    0x26d617e: pop    r13
    0x26d6180: pop    r14
    0x26d6182: pop    r15
    0x26d6184: pop    rbp
    0x26d6185: ret
    0x26d6186: jmp    26d61b8
    0x26d6188: jmp    26d61b8
    0x26d618a: mov    rbx,rax
    0x26d618d: jmp    26d61c8
    0x26d618f: mov    rbx,rax
    0x26d6192: jmp    26d61c8
    0x26d6194: jmp    26d61b8
    0x26d6196: jmp    26d61a6
    0x26d6198: jmp    26d61a6
    0x26d619a: jmp    26d61a6
    0x26d619c: jmp    26d61a6
    0x26d619e: jmp    26d61a6
    0x26d61a0: jmp    26d61a6
    0x26d61a2: jmp    26d61a6
    0x26d61a4: jmp    26d61b8
    0x26d61a6: mov    rbx,rax
    0x26d61a9: lea    rdi,[rsp+0xb0]
    0x26d61b1: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d61b6: jmp    26d61bb
    0x26d61b8: mov    rbx,rax
    0x26d61bb: lea    rdi,[rsp+0x80]
    0x26d61c3: call   1ea5990 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d61c8: lea    rdi,[rsp+0x98]
    0x26d61d0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d61d5: mov    rdi,rbx
    0x26d61d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d5c80";
}
// XP2 pending 0x26d61e0
const char * GameCore::AI::BehaviorTree::FindTargetsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d61e0: lea    rax,[rip+0x726b6b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d61e7: ret
    */
    throw "TODO: reconstruct 0x26d61e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindUnitsEvaluator
// XP2 pending 0x26d7280
GameCore::AI::BehaviorTree::FindUnitsEvaluator::FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable) {
    /* XP2 assembly
    0x26d7280: push   rbp
    0x26d7281: push   r15
    0x26d7283: push   r14
    0x26d7285: push   rbx
    0x26d7286: push   rax
    0x26d7287: mov    r14d,ecx
    0x26d728a: mov    r15,rdx
    0x26d728d: mov    rbp,rsi
    0x26d7290: mov    rbx,rdi
    0x26d7293: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x26d7298: mov    rax,QWORD PTR [rip+0x1440c79]        # 3b17f18 <vtable for GameCore::AI::BehaviorTree::FindUnitsEvaluator+0x64218>
    0x26d729f: add    rax,0x10
    0x26d72a3: mov    QWORD PTR [rbx],rax
    0x26d72a6: mov    QWORD PTR [rbx+0x8],rbp
    0x26d72aa: mov    QWORD PTR [rbx+0x10],r15
    0x26d72ae: mov    BYTE PTR [rbx+0x18],r14b
    0x26d72b2: add    rsp,0x8
    0x26d72b6: pop    rbx
    0x26d72b7: pop    r14
    0x26d72b9: pop    r15
    0x26d72bb: pop    rbp
    0x26d72bc: ret
    */
    throw "TODO: reconstruct 0x26d7280";
}
// XP2 pending 0x26d5220
bool GameCore::AI::BehaviorTree::FindUnitsEvaluator::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x26d5220: push   rbp
    0x26d5221: push   r15
    0x26d5223: push   r14
    0x26d5225: push   r13
    0x26d5227: push   r12
    0x26d5229: push   rbx
    0x26d522a: sub    rsp,0x48
    0x26d522e: mov    rbp,rsi
    0x26d5231: mov    rbx,rdi
    0x26d5234: mov    rdi,QWORD PTR [rbx+0x8]
    0x26d5238: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d523d: test   eax,eax
    0x26d523f: je     26d5405
    0x26d5245: lea    r14,[rsp+0x18]
    0x26d524a: mov    rdi,r14
    0x26d524d: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d5252: mov    rdi,rbp
    0x26d5255: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d525a: mov    esi,eax
    0x26d525c: mov    rdi,r14
    0x26d525f: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d5264: mov    rdi,rbp
    0x26d5267: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d526c: mov    r14,rax
    0x26d526f: mov    QWORD PTR [rsp+0x40],rbp
    0x26d5274: mov    rdi,rbp
    0x26d5277: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d527c: mov    r12,rax
    0x26d527f: cmp    r14,r12
    0x26d5282: je     26d52eb
    0x26d5284: mov    rax,QWORD PTR [r14]
    0x26d5287: mov    QWORD PTR [rsp+0x8],rax
    0x26d528c: mov    r15,rbx
    0x26d528f: mov    rbp,QWORD PTR [rbx+0x8]
    0x26d5293: mov    rdi,rbp
    0x26d5296: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d529b: mov    r13,rax
    0x26d529e: mov    rdi,rbp
    0x26d52a1: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d52a6: mov    rbp,rax
    0x26d52a9: cmp    r13,rbp
    0x26d52ac: je     26d52df
    0x26d52ae: xchg   ax,ax
    0x26d52b0: mov    ebx,DWORD PTR [r13+0x0]
    0x26d52b4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d52b9: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d52be: cmp    ebx,eax
    0x26d52c0: je     26d52d0
    0x26d52c2: add    r13,0xc
    0x26d52c6: cmp    rbp,r13
    0x26d52c9: jne    26d52b0
    0x26d52cb: jmp    26d52df
    0x26d52cd: nop    DWORD PTR [rax]
    0x26d52d0: lea    rdi,[rsp+0x18]
    0x26d52d5: lea    rsi,[rsp+0x8]
    0x26d52da: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26d52df: add    r14,0x8
    0x26d52e3: cmp    r14,r12
    0x26d52e6: mov    rbx,r15
    0x26d52e9: jne    26d5284
    0x26d52eb: mov    QWORD PTR [rsp+0x30],rbx
    0x26d52f0: mov    QWORD PTR [rsp+0x8],0x0
    0x26d52f9: lea    rbx,[rsp+0x18]
    0x26d52fe: mov    rdi,rbx
    0x26d5301: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5306: mov    r13,rax
    0x26d5309: mov    rdi,rbx
    0x26d530c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5311: mov    QWORD PTR [rsp+0x38],rax
    0x26d5316: cmp    r13,rax
    0x26d5319: je     26d53e0
    0x26d531f: mov    DWORD PTR [rsp+0x10],0x0
    0x26d5327: xor    r15d,r15d
    0x26d532a: mov    r14,QWORD PTR [r13+0x0]
    0x26d532e: mov    rax,QWORD PTR [rsp+0x30]
    0x26d5333: mov    rbx,QWORD PTR [rax+0x8]
    0x26d5337: mov    rdi,rbx
    0x26d533a: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d533f: mov    rbp,rax
    0x26d5342: mov    DWORD PTR [rsp+0x14],r15d
    0x26d5347: mov    rdi,rbx
    0x26d534a: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d534f: mov    r12,rax
    0x26d5352: cmp    rbp,r12
    0x26d5355: je     26d537d
    0x26d5357: nop    WORD PTR [rax+rax*1+0x0]
    0x26d5360: mov    r15d,DWORD PTR [rbp+0x0]
    0x26d5364: mov    ebx,DWORD PTR [rbp+0x8]
    0x26d5367: mov    rdi,r14
    0x26d536a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d536f: cmp    r15d,eax
    0x26d5372: je     26d537f
    0x26d5374: add    rbp,0xc
    0x26d5378: cmp    rbp,r12
    0x26d537b: jne    26d5360
    0x26d537d: xor    ebx,ebx
    0x26d537f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d5384: mov    r12,rax
    0x26d5387: mov    rax,QWORD PTR [rsp+0x30]
    0x26d538c: mov    rbp,QWORD PTR [rax+0x10]
    0x26d5390: mov    rdi,r14
    0x26d5393: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d5398: mov    rdi,r12
    0x26d539b: mov    rsi,rbp
    0x26d539e: mov    rdx,rax
    0x26d53a1: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d53a6: mov    r15d,DWORD PTR [rsp+0x14]
    0x26d53ab: cmp    ebx,r15d
    0x26d53ae: jg     26d53c5
    0x26d53b0: mov    rcx,QWORD PTR [rsp+0x8]
    0x26d53b5: test   rcx,rcx
    0x26d53b8: je     26d53c5
    0x26d53ba: cmp    ebx,r15d
    0x26d53bd: jne    26d53d1
    0x26d53bf: cmp    eax,DWORD PTR [rsp+0x10]
    0x26d53c3: jge    26d53d1
    0x26d53c5: mov    QWORD PTR [rsp+0x8],r14
    0x26d53ca: mov    r15d,ebx
    0x26d53cd: mov    DWORD PTR [rsp+0x10],eax
    0x26d53d1: add    r13,0x8
    0x26d53d5: cmp    r13,QWORD PTR [rsp+0x38]
    0x26d53da: jne    26d532a
    0x26d53e0: mov    rbx,QWORD PTR [rsp+0x40]
    0x26d53e5: mov    rdi,rbx
    0x26d53e8: call   1ed3450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d53ed: lea    rsi,[rsp+0x8]
    0x26d53f2: mov    rdi,rbx
    0x26d53f5: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26d53fa: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d5400: jmp    26d54b0
    0x26d5405: cmp    BYTE PTR [rbx+0x18],0x0
    0x26d5409: je     26d54bf
    0x26d540f: lea    rbx,[rsp+0x18]
    0x26d5414: mov    rdi,rbx
    0x26d5417: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d541c: mov    rdi,rbp
    0x26d541f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5424: mov    esi,eax
    0x26d5426: mov    rdi,rbx
    0x26d5429: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d542e: mov    rdi,rbp
    0x26d5431: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5436: mov    rbx,rax
    0x26d5439: mov    rdi,rbp
    0x26d543c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5441: mov    r14,rax
    0x26d5444: cmp    rbx,r14
    0x26d5447: je     26d5499
    0x26d5449: lea    r15,[rsp+0x18]
    0x26d544e: lea    r12,[rsp+0x8]
    0x26d5453: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d5460: mov    rax,QWORD PTR [rbx]
    0x26d5463: mov    QWORD PTR [rsp+0x8],rax
    0x26d5468: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d546d: mov    rsi,QWORD PTR [rsp+0x8]
    0x26d5472: mov    edx,0x1
    0x26d5477: xor    ecx,ecx
    0x26d5479: mov    rdi,rax
    0x26d547c: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x26d5481: test   al,al
    0x26d5483: je     26d5490
    0x26d5485: mov    rdi,r15
    0x26d5488: mov    rsi,r12
    0x26d548b: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26d5490: add    rbx,0x8
    0x26d5494: cmp    r14,rbx
    0x26d5497: jne    26d5460
    0x26d5499: lea    rsi,[rsp+0x18]
    0x26d549e: mov    rdi,rbp
    0x26d54a1: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26d54a6: mov    rdi,rbp
    0x26d54a9: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d54ae: test   eax,eax
    0x26d54b0: setne  bl
    0x26d54b3: lea    rdi,[rsp+0x18]
    0x26d54b8: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d54bd: jmp    26d54c1
    0x26d54bf: xor    ebx,ebx
    0x26d54c1: mov    eax,ebx
    0x26d54c3: add    rsp,0x48
    0x26d54c7: pop    rbx
    0x26d54c8: pop    r12
    0x26d54ca: pop    r13
    0x26d54cc: pop    r14
    0x26d54ce: pop    r15
    0x26d54d0: pop    rbp
    0x26d54d1: ret
    0x26d54d2: jmp    26d54e4
    0x26d54d4: jmp    26d54e4
    0x26d54d6: jmp    26d54e4
    0x26d54d8: jmp    26d54e4
    0x26d54da: jmp    26d54e4
    0x26d54dc: jmp    26d54e4
    0x26d54de: jmp    26d54e4
    0x26d54e0: jmp    26d54e4
    0x26d54e2: jmp    26d54e4
    0x26d54e4: mov    rbx,rax
    0x26d54e7: lea    rdi,[rsp+0x18]
    0x26d54ec: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d54f1: mov    rdi,rbx
    0x26d54f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d5220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasGreatPersonNode
// XP2 pending 0x26d6c70
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::HasGreatPersonNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6c70: push   rbp
    0x26d6c71: push   r15
    0x26d6c73: push   r14
    0x26d6c75: push   r13
    0x26d6c77: push   r12
    0x26d6c79: push   rbx
    0x26d6c7a: sub    rsp,0x18
    0x26d6c7e: mov    rbx,r8
    0x26d6c81: mov    r15,rcx
    0x26d6c84: mov    r14,rdi
    0x26d6c87: cmp    DWORD PTR [r14+0x10],0x0
    0x26d6c8c: jne    26d6cec
    0x26d6c8e: mov    rdi,r14
    0x26d6c91: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d6c96: mov    ebp,0xffffffff
    0x26d6c9b: test   rax,rax
    0x26d6c9e: je     26d6ce8
    0x26d6ca0: mov    rdi,r14
    0x26d6ca3: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d6ca8: mov    rdi,rax
    0x26d6cab: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26d6cb0: test   al,al
    0x26d6cb2: jne    26d6ce8
    0x26d6cb4: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x26d6cb9: mov    rbp,rax
    0x26d6cbc: mov    rdi,r14
    0x26d6cbf: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d6cc4: mov    rdi,rax
    0x26d6cc7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d6ccc: mov    rdi,rax
    0x26d6ccf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d6cd4: mov    rdi,rbp
    0x26d6cd7: mov    esi,eax
    0x26d6cd9: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x26d6cde: mov    rdi,rax
    0x26d6ce1: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x26d6ce6: mov    ebp,eax
    0x26d6ce8: mov    DWORD PTR [r14+0x10],ebp
    0x26d6cec: mov    rdi,rsp
    0x26d6cef: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6cf4: mov    rdi,r15
    0x26d6cf7: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d6cfc: mov    rbp,rax
    0x26d6cff: mov    rdi,rbx
    0x26d6d02: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6d07: mov    rdx,rsp
    0x26d6d0a: mov    rdi,rbp
    0x26d6d0d: mov    esi,eax
    0x26d6d0f: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6d14: mov    rbx,rsp
    0x26d6d17: mov    rdi,rbx
    0x26d6d1a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6d1f: mov    r13,rax
    0x26d6d22: mov    rdi,rbx
    0x26d6d25: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6d2a: mov    r12,rax
    0x26d6d2d: cmp    r13,r12
    0x26d6d30: je     26d6da9
    0x26d6d32: mov    ebp,0x1
    0x26d6d37: nop    WORD PTR [rax+rax*1+0x0]
    0x26d6d40: mov    ebx,DWORD PTR [r13+0x0]
    0x26d6d44: mov    rdi,r15
    0x26d6d47: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6d4c: mov    rdi,rax
    0x26d6d4f: mov    esi,ebx
    0x26d6d51: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6d56: mov    rbx,rax
    0x26d6d59: test   rbx,rbx
    0x26d6d5c: je     26d6da0
    0x26d6d5e: mov    rdi,rbx
    0x26d6d61: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6d66: test   al,al
    0x26d6d68: jne    26d6da0
    0x26d6d6a: mov    rdi,rbx
    0x26d6d6d: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d6d72: mov    rdi,rax
    0x26d6d75: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d6d7a: mov    ecx,DWORD PTR [r14+0x10]
    0x26d6d7e: cmp    eax,ecx
    0x26d6d80: je     26d6dae
    0x26d6d82: cmp    ecx,0xffffffff
    0x26d6d85: jne    26d6da0
    0x26d6d87: mov    rdi,rbx
    0x26d6d8a: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d6d8f: mov    rdi,rax
    0x26d6d92: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d6d97: cmp    eax,0xffffffff
    0x26d6d9a: jne    26d6dae
    0x26d6d9c: nop    DWORD PTR [rax+0x0]
    0x26d6da0: add    r13,0x4
    0x26d6da4: cmp    r12,r13
    0x26d6da7: jne    26d6d40
    0x26d6da9: mov    ebp,0x3
    0x26d6dae: mov    rdi,rsp
    0x26d6db1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6db6: mov    eax,ebp
    0x26d6db8: add    rsp,0x18
    0x26d6dbc: pop    rbx
    0x26d6dbd: pop    r12
    0x26d6dbf: pop    r13
    0x26d6dc1: pop    r14
    0x26d6dc3: pop    r15
    0x26d6dc5: pop    rbp
    0x26d6dc6: ret
    0x26d6dc7: jmp    26d6dcb
    0x26d6dc9: jmp    26d6dcb
    0x26d6dcb: mov    rbx,rax
    0x26d6dce: mov    rdi,rsp
    0x26d6dd1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6dd6: mov    rdi,rbx
    0x26d6dd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d6c70";
}
// XP2 pending 0x26d6de0
const char * GameCore::AI::BehaviorTree::HasGreatPersonNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6de0: push   r15
    0x26d6de2: push   r14
    0x26d6de4: push   rbx
    0x26d6de5: mov    r14,rcx
    0x26d6de8: mov    rbx,rdi
    0x26d6deb: cmp    esi,0x1
    0x26d6dee: lea    rax,[rip+0x758a9d]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x26d6df5: lea    r15,[rip+0x758a9a]        # 2e2f896 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x206>
    0x26d6dfc: cmove  r15,rax
    0x26d6e00: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x26d6e04: je     26d6e23
    0x26d6e06: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x26d6e0b: mov    esi,DWORD PTR [rbx+0x10]
    0x26d6e0e: mov    rdi,rax
    0x26d6e11: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x26d6e16: mov    rdi,rax
    0x26d6e19: call   1f37600 <GameCore::Definition::GreatPersonClass::GetGreatPersonClassType() const@plt>
    0x26d6e1e: mov    rcx,rax
    0x26d6e21: jmp    26d6e2a
    0x26d6e23: lea    rcx,[rip+0x82dea5]        # 2f04ccf <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x78f>
    0x26d6e2a: lea    rsi,[rip+0x8b05a3]        # 2f873d4 <typeinfo name for Platform::HeapAllocator<19, 0>+0x64>
    0x26d6e31: xor    eax,eax
    0x26d6e33: mov    rdi,r14
    0x26d6e36: mov    rdx,r15
    0x26d6e39: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d6e3e: mov    rdi,r14
    0x26d6e41: pop    rbx
    0x26d6e42: pop    r14
    0x26d6e44: pop    r15
    0x26d6e46: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d6de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasInquisitionNode
// XP2 pending 0x26d68e0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::HasInquisitionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d68e0: push   rax
    0x26d68e1: mov    rdi,rcx
    0x26d68e4: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x26d68e9: mov    rdi,rax
    0x26d68ec: call   1fb8e70 <GameCore::Player::Religion::HasLaunchedInquisition() const@plt>
    0x26d68f1: xor    al,0x1
    0x26d68f3: movzx  eax,al
    0x26d68f6: lea    eax,[rax+rax*1]
    0x26d68f9: add    eax,0x1
    0x26d68fc: pop    rcx
    0x26d68fd: ret
    */
    throw "TODO: reconstruct 0x26d68e0";
}
// XP2 pending 0x26d6900
const char * GameCore::AI::BehaviorTree::HasInquisitionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6900: push   rbx
    0x26d6901: mov    rbx,rcx
    0x26d6904: cmp    esi,0x1
    0x26d6907: lea    rax,[rip+0x82e0e4]        # 2f049f2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4b2>
    0x26d690e: lea    rsi,[rip+0x82e37b]        # 2f04c90 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x750>
    0x26d6915: cmove  rsi,rax
    0x26d6919: mov    rdi,rbx
    0x26d691c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d6921: mov    rdi,rbx
    0x26d6924: pop    rbx
    0x26d6925: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d6900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasValidTargetNode
// XP2 pending 0x26d61f0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::HasValidTargetNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d61f0: push   rbp
    0x26d61f1: push   r15
    0x26d61f3: push   r14
    0x26d61f5: push   r13
    0x26d61f7: push   r12
    0x26d61f9: push   rbx
    0x26d61fa: sub    rsp,0x88
    0x26d6201: mov    rbp,r8
    0x26d6204: mov    r14,rcx
    0x26d6207: lea    rdi,[rsp+0x8]
    0x26d620c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6211: mov    rdi,r14
    0x26d6214: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d6219: mov    rbx,rax
    0x26d621c: mov    rdi,rbp
    0x26d621f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6224: lea    rdx,[rsp+0x8]
    0x26d6229: mov    rdi,rbx
    0x26d622c: mov    esi,eax
    0x26d622e: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6233: lea    rbp,[rsp+0x8]
    0x26d6238: mov    rdi,rbp
    0x26d623b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6240: mov    rbx,rax
    0x26d6243: mov    rdi,rbp
    0x26d6246: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d624b: mov    r15,rax
    0x26d624e: cmp    rbx,r15
    0x26d6251: je     26d62fd
    0x26d6257: lea    r12,[rsp+0x20]
    0x26d625c: nop    DWORD PTR [rax+0x0]
    0x26d6260: mov    ebp,DWORD PTR [rbx]
    0x26d6262: mov    rdi,r14
    0x26d6265: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d626a: mov    rdi,rax
    0x26d626d: mov    esi,ebp
    0x26d626f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6274: mov    rbp,rax
    0x26d6277: test   rbp,rbp
    0x26d627a: je     26d62f0
    0x26d627c: mov    rdi,r12
    0x26d627f: mov    rsi,rbp
    0x26d6282: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d6287: mov    rdi,r12
    0x26d628a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d628f: test   al,al
    0x26d6291: je     26d62f0
    0x26d6293: mov    rdi,rbp
    0x26d6296: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d629b: mov    rdi,rax
    0x26d629e: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x26d62a3: test   al,al
    0x26d62a5: je     26d62f0
    0x26d62a7: mov    rdi,r12
    0x26d62aa: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x26d62af: mov    rdi,rbp
    0x26d62b2: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d62b7: mov    r13,rax
    0x26d62ba: mov    rdi,rsp
    0x26d62bd: mov    rsi,rbp
    0x26d62c0: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d62c5: mov    rdi,r13
    0x26d62c8: mov    rsi,rsp
    0x26d62cb: mov    rdx,r12
    0x26d62ce: call   1eacfa0 <GameCore::Unit::GreatPerson::CanActivate(GameCore::PlotCoord, GameCore::Requirements::Results&) const@plt>
    0x26d62d3: test   al,al
    0x26d62d5: jne    26d62f0
    0x26d62d7: mov    esi,0xffffffff
    0x26d62dc: mov    rdi,rbp
    0x26d62df: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d62e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d62f0: add    rbx,0x4
    0x26d62f4: cmp    r15,rbx
    0x26d62f7: jne    26d6260
    0x26d62fd: lea    rdi,[rsp+0x8]
    0x26d6302: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6307: mov    eax,0x1
    0x26d630c: add    rsp,0x88
    0x26d6313: pop    rbx
    0x26d6314: pop    r12
    0x26d6316: pop    r13
    0x26d6318: pop    r14
    0x26d631a: pop    r15
    0x26d631c: pop    rbp
    0x26d631d: ret
    0x26d631e: jmp    26d6324
    0x26d6320: jmp    26d6324
    0x26d6322: jmp    26d6324
    0x26d6324: mov    rbx,rax
    0x26d6327: lea    rdi,[rsp+0x8]
    0x26d632c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6331: mov    rdi,rbx
    0x26d6334: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d61f0";
}
// XP2 pending 0x26d6340
const char * GameCore::AI::BehaviorTree::HasValidTargetNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6340: lea    rax,[rip+0x726a0b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d6347: ret
    */
    throw "TODO: reconstruct 0x26d6340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsAtWarNode
// XP2 pending 0x26d6350
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::IsAtWarNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6350: push   rbp
    0x26d6351: push   r15
    0x26d6353: push   r14
    0x26d6355: push   r13
    0x26d6357: push   r12
    0x26d6359: push   rbx
    0x26d635a: sub    rsp,0x18
    0x26d635e: mov    r12,r8
    0x26d6361: mov    r13,rcx
    0x26d6364: mov    r14,rdi
    0x26d6367: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d636c: test   rax,rax
    0x26d636f: je     26d6381
    0x26d6371: mov    rdi,r14
    0x26d6374: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d6379: mov    eax,DWORD PTR [rax]
    0x26d637b: mov    DWORD PTR [rsp+0xc],eax
    0x26d637f: jmp    26d6389
    0x26d6381: mov    DWORD PTR [rsp+0xc],0x1
    0x26d6389: lea    rbx,[r14+0x10]
    0x26d638d: mov    rdi,rbx
    0x26d6390: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26d6395: test   rax,rax
    0x26d6398: je     26d63ae
    0x26d639a: mov    rdi,rbx
    0x26d639d: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26d63a2: cmp    BYTE PTR [rax],0x0
    0x26d63a5: setne  al
    0x26d63a8: mov    DWORD PTR [rsp+0x14],eax
    0x26d63ac: jmp    26d63b6
    0x26d63ae: mov    DWORD PTR [rsp+0x14],0x0
    0x26d63b6: lea    rbx,[r14+0x20]
    0x26d63ba: mov    rdi,rbx
    0x26d63bd: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63c2: test   rax,rax
    0x26d63c5: je     26d63d8
    0x26d63c7: mov    rdi,rbx
    0x26d63ca: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63cf: cmp    BYTE PTR [rax],0x0
    0x26d63d2: setne  bpl
    0x26d63d6: jmp    26d63da
    0x26d63d8: xor    ebp,ebp
    0x26d63da: lea    rdi,[r14+0x30]
    0x26d63de: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63e3: test   rax,rax
    0x26d63e6: je     26d63f9
    0x26d63e8: mov    rdi,rbx
    0x26d63eb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d63f0: cmp    BYTE PTR [rax],0x0
    0x26d63f3: setne  r15b
    0x26d63f7: jmp    26d63fc
    0x26d63f9: xor    r15d,r15d
    0x26d63fc: mov    rdi,r12
    0x26d63ff: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26d6404: mov    rbx,rax
    0x26d6407: mov    DWORD PTR [rsp+0x8],ebp
    0x26d640b: test   bpl,bpl
    0x26d640e: je     26d641f
    0x26d6410: mov    r12d,0x4
    0x26d6416: test   rbx,rbx
    0x26d6419: je     26d6529
    0x26d641f: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x26d6427: cmp    BYTE PTR [rsp+0x8],0x0
    0x26d642c: je     26d643a
    0x26d642e: mov    rdi,rbx
    0x26d6431: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d6436: mov    DWORD PTR [rsp+0x10],eax
    0x26d643a: mov    DWORD PTR [r14+0x40],0x0
    0x26d6442: test   rbx,rbx
    0x26d6445: setne  al
    0x26d6448: and    r15b,al
    0x26d644b: cmp    r15b,0x1
    0x26d644f: jne    26d6479
    0x26d6451: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26d6456: mov    rbp,rax
    0x26d6459: mov    rdi,rbx
    0x26d645c: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d6461: mov    rdi,rbp
    0x26d6464: mov    esi,eax
    0x26d6466: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x26d646b: mov    r12d,0x1
    0x26d6471: test   al,al
    0x26d6473: je     26d6529
    0x26d6479: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26d647e: mov    rdi,rax
    0x26d6481: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x26d6486: mov    rbx,rax
    0x26d6489: mov    rdi,rbx
    0x26d648c: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x26d6491: mov    rbp,rax
    0x26d6494: mov    rdi,rbx
    0x26d6497: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x26d649c: mov    rbx,rax
    0x26d649f: mov    r12d,0x3
    0x26d64a5: cmp    rbp,rbx
    0x26d64a8: je     26d6529
    0x26d64ae: xchg   ax,ax
    0x26d64b0: mov    r15d,DWORD PTR [rbp+0x0]
    0x26d64b4: mov    rdi,r13
    0x26d64b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d64bc: cmp    r15d,eax
    0x26d64bf: je     26d6520
    0x26d64c1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26d64c6: mov    rdi,rax
    0x26d64c9: mov    esi,r15d
    0x26d64cc: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x26d64d1: xor    al,0x1
    0x26d64d3: or     al,BYTE PTR [rsp+0x14]
    0x26d64d7: cmp    al,0x1
    0x26d64d9: jne    26d6520
    0x26d64db: mov    rdi,r13
    0x26d64de: mov    esi,r15d
    0x26d64e1: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26d64e6: test   al,al
    0x26d64e8: je     26d6520
    0x26d64ea: cmp    r15d,DWORD PTR [rsp+0x10]
    0x26d64ef: je     26d64f7
    0x26d64f1: mov    eax,DWORD PTR [rsp+0x8]
    0x26d64f5: jmp    26d64f9
    0x26d64f7: xor    eax,eax
    0x26d64f9: mov    DWORD PTR [rsp+0x8],eax
    0x26d64fd: test   al,0x1
    0x26d64ff: jne    26d6520
    0x26d6501: mov    eax,DWORD PTR [r14+0x40]
    0x26d6505: add    eax,0x1
    0x26d6508: mov    DWORD PTR [r14+0x40],eax
    0x26d650c: cmp    eax,DWORD PTR [rsp+0xc]
    0x26d6510: jge    26d653b
    0x26d6512: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d6520: add    rbp,0x4
    0x26d6524: cmp    rbx,rbp
    0x26d6527: jne    26d64b0
    0x26d6529: mov    eax,r12d
    0x26d652c: add    rsp,0x18
    0x26d6530: pop    rbx
    0x26d6531: pop    r12
    0x26d6533: pop    r13
    0x26d6535: pop    r14
    0x26d6537: pop    r15
    0x26d6539: pop    rbp
    0x26d653a: ret
    0x26d653b: mov    r12d,0x1
    0x26d6541: jmp    26d6529
    */
    throw "TODO: reconstruct 0x26d6350";
}
// XP2 pending 0x26d6550
const char * GameCore::AI::BehaviorTree::IsAtWarNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6550: push   rbx
    0x26d6551: mov    rbx,rcx
    0x26d6554: mov    edx,DWORD PTR [rdi+0x40]
    0x26d6557: lea    rsi,[rip+0x82e724]        # 2f04c82 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x742>
    0x26d655e: xor    eax,eax
    0x26d6560: mov    rdi,rbx
    0x26d6563: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d6568: mov    rdi,rbx
    0x26d656b: pop    rbx
    0x26d656c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d6550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsNearFalloutNode
// XP2 pending 0x26d6580
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6580: push   rbp
    0x26d6581: push   r15
    0x26d6583: push   r14
    0x26d6585: push   r13
    0x26d6587: push   r12
    0x26d6589: push   rbx
    0x26d658a: sub    rsp,0x98
    0x26d6591: mov    r14,r8
    0x26d6594: mov    rbx,rcx
    0x26d6597: mov    rbp,rdi
    0x26d659a: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26d659f: test   rax,rax
    0x26d65a2: je     26d65b4
    0x26d65a4: mov    rdi,rbp
    0x26d65a7: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26d65ac: mov    eax,DWORD PTR [rax]
    0x26d65ae: mov    DWORD PTR [rsp+0x24],eax
    0x26d65b2: jmp    26d65bc
    0x26d65b4: mov    DWORD PTR [rsp+0x24],0x1
    0x26d65bc: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x26d65c1: mov    QWORD PTR [rsp+0x38],rax
    0x26d65c6: mov    rdi,r14
    0x26d65c9: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26d65ce: mov    r14,rax
    0x26d65d1: test   r14,r14
    0x26d65d4: je     26d66ef
    0x26d65da: mov    BYTE PTR [rsp+0x23],0x0
    0x26d65df: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x26d65e4: mov    QWORD PTR [rsp+0x30],rax
    0x26d65e9: mov    rdi,r14
    0x26d65ec: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26d65f1: mov    r13,rax
    0x26d65f4: mov    rdi,r14
    0x26d65f7: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26d65fc: mov    QWORD PTR [rsp+0x28],rax
    0x26d6601: cmp    r13,rax
    0x26d6604: je     26d66dd
    0x26d660a: nop    WORD PTR [rax+rax*1+0x0]
    0x26d6610: mov    rdi,r13
    0x26d6613: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26d6618: mov    r14,rax
    0x26d661b: mov    rdi,r13
    0x26d661e: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26d6623: mov    r15,rax
    0x26d6626: cmp    r14,r15
    0x26d6629: je     26d66cb
    0x26d662f: nop
    0x26d6630: mov    rdi,rbx
    0x26d6633: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6638: mov    esi,DWORD PTR [r14]
    0x26d663b: mov    rdi,rax
    0x26d663e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6643: mov    r12,rax
    0x26d6646: test   r12,r12
    0x26d6649: je     26d66be
    0x26d664b: mov    rdi,r12
    0x26d664e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6653: test   al,al
    0x26d6655: jne    26d66be
    0x26d6657: mov    rdi,r12
    0x26d665a: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d665f: lea    rcx,[rsp+0x23]
    0x26d6664: mov    QWORD PTR [rsp+0x40],rcx
    0x26d6669: mov    QWORD PTR [rsp+0x48],r13
    0x26d666e: mov    rcx,QWORD PTR [rsp+0x38]
    0x26d6673: mov    QWORD PTR [rsp+0x50],rcx
    0x26d6678: mov    r12,rax
    0x26d667b: mov    eax,DWORD PTR [r14]
    0x26d667e: mov    DWORD PTR [rsp+0x58],eax
    0x26d6682: movups xmm0,XMMWORD PTR [rsp+0x40]
    0x26d6687: movups xmm1,XMMWORD PTR [rsp+0x50]
    0x26d668c: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26d6691: movups XMMWORD PTR [rsp],xmm0
    0x26d6695: lea    rbp,[rsp+0x60]
    0x26d669a: mov    rdi,rbp
    0x26d669d: call   26d6720 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0, void>(GameCore::AI::BehaviorTree::IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0)>
    0x26d66a2: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d66a7: mov    rsi,r12
    0x26d66aa: mov    edx,DWORD PTR [rsp+0x24]
    0x26d66ae: mov    rcx,rbp
    0x26d66b1: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26d66b6: mov    rdi,rbp
    0x26d66b9: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26d66be: add    r14,0x4
    0x26d66c2: cmp    r15,r14
    0x26d66c5: jne    26d6630
    0x26d66cb: add    r13,0x118
    0x26d66d2: cmp    r13,QWORD PTR [rsp+0x28]
    0x26d66d7: jne    26d6610
    0x26d66dd: xor    eax,eax
    0x26d66df: cmp    BYTE PTR [rsp+0x23],0x0
    0x26d66e4: sete   al
    0x26d66e7: lea    eax,[rax+rax*1]
    0x26d66ea: add    eax,0x1
    0x26d66ed: jmp    26d66f4
    0x26d66ef: mov    eax,0x3
    0x26d66f4: add    rsp,0x98
    0x26d66fb: pop    rbx
    0x26d66fc: pop    r12
    0x26d66fe: pop    r13
    0x26d6700: pop    r14
    0x26d6702: pop    r15
    0x26d6704: pop    rbp
    0x26d6705: ret
    0x26d6706: mov    rbx,rax
    0x26d6709: lea    rdi,[rsp+0x60]
    0x26d670e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26d6713: mov    rdi,rbx
    0x26d6716: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d6580";
}
// XP2 pending 0x26d6760
const char * GameCore::AI::BehaviorTree::IsNearFalloutNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6760: mov    rdi,rcx
    0x26d6763: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d6760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LaunchInquisitionNode
// XP2 pending 0x26d6930
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::LaunchInquisitionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6930: push   rbp
    0x26d6931: push   r15
    0x26d6933: push   r14
    0x26d6935: push   r12
    0x26d6937: push   rbx
    0x26d6938: sub    rsp,0x20
    0x26d693c: mov    rbp,rdx
    0x26d693f: mov    r15,rsi
    0x26d6942: mov    rbx,rdi
    0x26d6945: lea    rdi,[rsp+0x8]
    0x26d694a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d694f: mov    rdi,rbx
    0x26d6952: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6957: test   rax,rax
    0x26d695a: je     26d69c6
    0x26d695c: mov    rdi,rbx
    0x26d695f: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6964: mov    rdi,rax
    0x26d6967: call   1e1b200 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d696c: mov    esi,eax
    0x26d696e: lea    rdi,[rsp+0x8]
    0x26d6973: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d6978: mov    rdi,rbx
    0x26d697b: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6980: mov    rbp,rax
    0x26d6983: mov    rdi,rbp
    0x26d6986: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d698b: mov    rbx,rax
    0x26d698e: mov    rdi,rbp
    0x26d6991: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d6996: mov    rbp,rax
    0x26d6999: cmp    rbx,rbp
    0x26d699c: je     26d69e8
    0x26d699e: lea    r14,[rsp+0x8]
    0x26d69a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d69b0: mov    rdi,r14
    0x26d69b3: mov    rsi,rbx
    0x26d69b6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d69bb: add    rbx,0xc
    0x26d69bf: cmp    rbp,rbx
    0x26d69c2: jne    26d69b0
    0x26d69c4: jmp    26d69e8
    0x26d69c6: mov    rdi,r15
    0x26d69c9: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d69ce: mov    rbx,rax
    0x26d69d1: mov    rdi,rbp
    0x26d69d4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d69d9: lea    rdx,[rsp+0x8]
    0x26d69de: mov    rdi,rbx
    0x26d69e1: mov    esi,eax
    0x26d69e3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d69e8: lea    rbx,[rsp+0x8]
    0x26d69ed: mov    rdi,rbx
    0x26d69f0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d69f5: mov    rbp,rax
    0x26d69f8: mov    rdi,rbx
    0x26d69fb: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6a00: mov    r12,rax
    0x26d6a03: mov    r14d,0x3
    0x26d6a09: cmp    rbp,r12
    0x26d6a0c: je     26d6a6a
    0x26d6a0e: xchg   ax,ax
    0x26d6a10: mov    rdi,r15
    0x26d6a13: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6a18: mov    esi,DWORD PTR [rbp+0x0]
    0x26d6a1b: mov    rdi,rax
    0x26d6a1e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6a23: mov    rbx,rax
    0x26d6a26: test   rbx,rbx
    0x26d6a29: je     26d6a4b
    0x26d6a2b: mov    rdi,rbx
    0x26d6a2e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6a33: test   al,al
    0x26d6a35: jne    26d6a4b
    0x26d6a37: mov    rdi,rbx
    0x26d6a3a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26d6a3f: mov    rdi,rax
    0x26d6a42: call   1f44ef0 <GameCore::Definition::Unit::IsLaunchInquisition() const@plt>
    0x26d6a47: test   al,al
    0x26d6a49: jne    26d6a56
    0x26d6a4b: add    rbp,0x4
    0x26d6a4f: cmp    r12,rbp
    0x26d6a52: jne    26d6a10
    0x26d6a54: jmp    26d6a6a
    0x26d6a56: mov    rdi,rbx
    0x26d6a59: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26d6a5e: movzx  eax,al
    0x26d6a61: mov    r14d,0x2
    0x26d6a67: sub    r14d,eax
    0x26d6a6a: lea    rdi,[rsp+0x8]
    0x26d6a6f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6a74: mov    eax,r14d
    0x26d6a77: add    rsp,0x20
    0x26d6a7b: pop    rbx
    0x26d6a7c: pop    r12
    0x26d6a7e: pop    r14
    0x26d6a80: pop    r15
    0x26d6a82: pop    rbp
    0x26d6a83: ret
    0x26d6a84: jmp    26d6a8e
    0x26d6a86: jmp    26d6a8e
    0x26d6a88: jmp    26d6a8e
    0x26d6a8a: jmp    26d6a8e
    0x26d6a8c: jmp    26d6a8e
    0x26d6a8e: mov    rbx,rax
    0x26d6a91: lea    rdi,[rsp+0x8]
    0x26d6a96: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6a9b: mov    rdi,rbx
    0x26d6a9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d6930";
}
// XP2 pending 0x26d6c50
const char * GameCore::AI::BehaviorTree::LaunchInquisitionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6c50: cmp    esi,0x1
    0x26d6c53: lea    rcx,[rip+0x82e045]        # 2f04c9f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x75f>
    0x26d6c5a: lea    rax,[rip+0x82e054]        # 2f04cb5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x775>
    0x26d6c61: cmove  rax,rcx
    0x26d6c65: ret
    */
    throw "TODO: reconstruct 0x26d6c50";
}
// XP2 pending 0x26d6ab0
void GameCore::AI::BehaviorTree::LaunchInquisitionNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d6ab0: push   r15
    0x26d6ab2: push   r14
    0x26d6ab4: push   r12
    0x26d6ab6: push   rbx
    0x26d6ab7: sub    rsp,0x38
    0x26d6abb: mov    r14,rcx
    0x26d6abe: mov    r15,rsi
    0x26d6ac1: mov    rbx,rdi
    0x26d6ac4: mov    rdi,r14
    0x26d6ac7: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d6acc: test   al,al
    0x26d6ace: jne    26d6c0a
    0x26d6ad4: mov    rdi,rsp
    0x26d6ad7: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6adc: mov    rdi,rbx
    0x26d6adf: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6ae4: test   rax,rax
    0x26d6ae7: je     26d6b46
    0x26d6ae9: mov    rdi,rbx
    0x26d6aec: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6af1: mov    rdi,rax
    0x26d6af4: call   1e1b200 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d6af9: mov    esi,eax
    0x26d6afb: mov    rdi,rsp
    0x26d6afe: call   1e239d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d6b03: mov    rdi,rbx
    0x26d6b06: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d6b0b: mov    r15,rax
    0x26d6b0e: mov    rdi,r15
    0x26d6b11: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d6b16: mov    rbx,rax
    0x26d6b19: mov    rdi,r15
    0x26d6b1c: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d6b21: mov    r15,rax
    0x26d6b24: cmp    rbx,r15
    0x26d6b27: je     26d6b66
    0x26d6b29: mov    r12,rsp
    0x26d6b2c: nop    DWORD PTR [rax+0x0]
    0x26d6b30: mov    rdi,r12
    0x26d6b33: mov    rsi,rbx
    0x26d6b36: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d6b3b: add    rbx,0xc
    0x26d6b3f: cmp    r15,rbx
    0x26d6b42: jne    26d6b30
    0x26d6b44: jmp    26d6b66
    0x26d6b46: mov    rdi,r14
    0x26d6b49: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d6b4e: mov    rbx,rax
    0x26d6b51: mov    rdi,r15
    0x26d6b54: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6b59: mov    rdx,rsp
    0x26d6b5c: mov    rdi,rbx
    0x26d6b5f: mov    esi,eax
    0x26d6b61: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6b66: mov    r15,rsp
    0x26d6b69: mov    rdi,r15
    0x26d6b6c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6b71: mov    rbx,rax
    0x26d6b74: mov    rdi,r15
    0x26d6b77: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6b7c: mov    r12,rax
    0x26d6b7f: cmp    rbx,r12
    0x26d6b82: je     26d6c02
    0x26d6b84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d6b90: mov    rdi,r14
    0x26d6b93: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6b98: mov    esi,DWORD PTR [rbx]
    0x26d6b9a: mov    rdi,rax
    0x26d6b9d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6ba2: mov    r15,rax
    0x26d6ba5: test   r15,r15
    0x26d6ba8: je     26d6bc2
    0x26d6baa: mov    rdi,r15
    0x26d6bad: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6bb2: test   al,al
    0x26d6bb4: jne    26d6bc2
    0x26d6bb6: mov    rdi,r15
    0x26d6bb9: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26d6bbe: test   al,al
    0x26d6bc0: jne    26d6bcd
    0x26d6bc2: add    rbx,0x4
    0x26d6bc6: cmp    r12,rbx
    0x26d6bc9: jne    26d6b90
    0x26d6bcb: jmp    26d6c02
    0x26d6bcd: lea    rdi,[rsp+0x18]
    0x26d6bd2: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d6bd7: call   1f2d340 <GameCore::Unit::Operations::LaunchInquisition::GetOperationType()@plt>
    0x26d6bdc: mov    DWORD PTR [rsp+0x18],eax
    0x26d6be0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d6be5: mov    rbx,QWORD PTR [rax]
    0x26d6be8: lea    rdx,[rsp+0x18]
    0x26d6bed: xor    ecx,ecx
    0x26d6bef: mov    rdi,rax
    0x26d6bf2: mov    rsi,r15
    0x26d6bf5: call   QWORD PTR [rbx+0x68]
    0x26d6bf8: lea    rdi,[rsp+0x18]
    0x26d6bfd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d6c02: mov    rdi,rsp
    0x26d6c05: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6c0a: add    rsp,0x38
    0x26d6c0e: pop    rbx
    0x26d6c0f: pop    r12
    0x26d6c11: pop    r14
    0x26d6c13: pop    r15
    0x26d6c15: ret
    0x26d6c16: jmp    26d6c2f
    0x26d6c18: mov    rbx,rax
    0x26d6c1b: lea    rdi,[rsp+0x18]
    0x26d6c20: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d6c25: jmp    26d6c32
    0x26d6c27: jmp    26d6c2f
    0x26d6c29: jmp    26d6c2f
    0x26d6c2b: jmp    26d6c2f
    0x26d6c2d: jmp    26d6c2f
    0x26d6c2f: mov    rbx,rax
    0x26d6c32: mov    rdi,rsp
    0x26d6c35: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6c3a: mov    rdi,rbx
    0x26d6c3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d6ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LuaScriptNode
// XP2 pending 0x26d6770
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6770: push   r14
    0x26d6772: push   rbx
    0x26d6773: sub    rsp,0x68
    0x26d6777: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26d677c: mov    rbx,rax
    0x26d677f: test   rbx,rbx
    0x26d6782: je     26d682e
    0x26d6788: lea    rdi,[rsp+0x8]
    0x26d678d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d6792: mov    al,BYTE PTR [rip+0x152b230]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6798: test   al,al
    0x26d679a: je     26d683d
    0x26d67a0: lea    rsi,[rip+0x152b1a1]        # 3c01948 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d67a7: lea    rdi,[rsp+0x10]
    0x26d67ac: call   1f2be10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantManager*)@plt>
    0x26d67b1: mov    rdi,rsp
    0x26d67b4: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x26d67b9: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x26d67be: mov    r14,rax
    0x26d67c1: mov    rdi,rbx
    0x26d67c4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d67c9: mov    rbx,rax
    0x26d67cc: mov    rdi,rsp
    0x26d67cf: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x26d67d4: lea    rcx,[rsp+0x10]
    0x26d67d9: mov    rdi,r14
    0x26d67dc: mov    rsi,rbx
    0x26d67df: mov    rdx,rax
    0x26d67e2: call   1ed1640 <GameCore::Lua::Utility::CallProcessor(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, Data::TypedVariantMap&)@plt>
    0x26d67e7: mov    ebx,0x3
    0x26d67ec: test   al,al
    0x26d67ee: je     26d681a
    0x26d67f0: lea    rdi,[rsp+0x10]
    0x26d67f5: mov    esi,0x7301dd9e
    0x26d67fa: call   1ee7910 <Data::TypedVariantMap::FindVariant(unsigned int)@plt>
    0x26d67ff: test   rax,rax
    0x26d6802: je     26d6815
    0x26d6804: mov    rdi,rax
    0x26d6807: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x26d680c: mov    ebx,0x1
    0x26d6811: test   eax,eax
    0x26d6813: jg     26d681a
    0x26d6815: mov    ebx,0x3
    0x26d681a: mov    rdi,rsp
    0x26d681d: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x26d6822: lea    rdi,[rsp+0x10]
    0x26d6827: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26d682c: jmp    26d6833
    0x26d682e: mov    ebx,0x4
    0x26d6833: mov    eax,ebx
    0x26d6835: add    rsp,0x68
    0x26d6839: pop    rbx
    0x26d683a: pop    r14
    0x26d683c: ret
    0x26d683d: lea    rdi,[rip+0x152b184]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6844: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x26d6849: test   eax,eax
    0x26d684b: je     26d67a0
    0x26d6851: lea    rdi,[rip+0x152b0f0]        # 3c01948 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6858: call   1f18200 <Data::TypedVariantManager::TypedVariantManager()@plt>
    0x26d685d: mov    rdi,QWORD PTR [rip+0x143c114]        # 3b12978 <Data::VariantManager::~VariantManager()>
    0x26d6864: lea    rsi,[rip+0x152b0dd]        # 3c01948 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d686b: lea    rdx,[rip+0x1528a4e]        # 3bff2c0 <__dso_handle>
    0x26d6872: call   1f47140 <__cxa_atexit@plt>
    0x26d6877: lea    rdi,[rip+0x152b14a]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d687e: call   1fb1160 <__cxa_guard_release@plt>
    0x26d6883: jmp    26d67a0
    0x26d6888: mov    rbx,rax
    0x26d688b: lea    rdi,[rip+0x152b136]        # 3c019c8 <guard variable for GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::ms_kVariantManager>
    0x26d6892: call   1ee9f90 <__cxa_guard_abort@plt>
    0x26d6897: mov    rdi,rbx
    0x26d689a: call   1f76d40 <_Unwind_Resume@plt>
    0x26d689f: jmp    26d68a6
    0x26d68a1: mov    rbx,rax
    0x26d68a4: jmp    26d68b1
    0x26d68a6: mov    rbx,rax
    0x26d68a9: mov    rdi,rsp
    0x26d68ac: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x26d68b1: lea    rdi,[rsp+0x10]
    0x26d68b6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26d68bb: mov    rdi,rbx
    0x26d68be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d6770";
}
// XP2 pending 0x26d68d0
const char * GameCore::AI::BehaviorTree::LuaScriptNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d68d0: mov    rdi,rcx
    0x26d68d3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d68d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NearestCityJob
// XP2 pending 0x26d7460
GameCore::AI::BehaviorTree::NearestCityJob::NearestCityJob(const GameCore::AI::BehaviorTree::NearestCityJob &) {
    /* XP2 assembly
    0x26d7460: push   r14
    0x26d7462: push   rbx
    0x26d7463: push   rax
    0x26d7464: mov    r14,rsi
    0x26d7467: mov    rbx,rdi
    0x26d746a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x26d746f: mov    rax,QWORD PTR [rip+0x1437742]        # 3b0ebb8 <vtable for GameCore::AI::BehaviorTree::NearestCityJob+0x5ae00>
    0x26d7476: add    rax,0x10
    0x26d747a: mov    QWORD PTR [rbx],rax
    0x26d747d: mov    eax,DWORD PTR [r14+0x30]
    0x26d7481: mov    DWORD PTR [rbx+0x30],eax
    0x26d7484: mov    rax,QWORD PTR [r14+0x28]
    0x26d7488: mov    QWORD PTR [rbx+0x28],rax
    0x26d748c: lea    rdi,[rbx+0x34]
    0x26d7490: lea    rsi,[r14+0x34]
    0x26d7494: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d7499: mov    rax,QWORD PTR [r14+0x3c]
    0x26d749d: mov    QWORD PTR [rbx+0x3c],rax
    0x26d74a1: add    rsp,0x8
    0x26d74a5: pop    rbx
    0x26d74a6: pop    r14
    0x26d74a8: ret
    0x26d74a9: mov    r14,rax
    0x26d74ac: mov    rdi,rbx
    0x26d74af: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d74b4: mov    rdi,r14
    0x26d74b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d7460";
}
// XP2 pending 0x26d76e0
GameCore::AI::BehaviorTree::NearestCityJob::~NearestCityJob() {
    /* XP2 assembly
    0x26d76e0: push   rbx
    0x26d76e1: mov    rbx,rdi
    0x26d76e4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d76e9: mov    rdi,rbx
    0x26d76ec: pop    rbx
    0x26d76ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26d76e0";
}
// XP2 pending 0x26d8090
GameCore::AI::BehaviorTree::NearestCityJob::NearestCityJob(GameCore::AI::BehaviorTree::NearestCityJob &&) {
    /* XP2 assembly
    0x26d8090: push   r14
    0x26d8092: push   rbx
    0x26d8093: push   rax
    0x26d8094: mov    r14,rsi
    0x26d8097: mov    rbx,rdi
    0x26d809a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x26d809f: mov    rax,QWORD PTR [rip+0x1436b12]        # 3b0ebb8 <vtable for GameCore::AI::BehaviorTree::NearestCityJob+0x5ae00>
    0x26d80a6: add    rax,0x10
    0x26d80aa: mov    QWORD PTR [rbx],rax
    0x26d80ad: mov    eax,DWORD PTR [r14+0x30]
    0x26d80b1: mov    DWORD PTR [rbx+0x30],eax
    0x26d80b4: mov    rax,QWORD PTR [r14+0x28]
    0x26d80b8: mov    QWORD PTR [rbx+0x28],rax
    0x26d80bc: lea    rdi,[rbx+0x34]
    0x26d80c0: lea    rsi,[r14+0x34]
    0x26d80c4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d80c9: mov    rax,QWORD PTR [r14+0x3c]
    0x26d80cd: mov    QWORD PTR [rbx+0x3c],rax
    0x26d80d1: add    rsp,0x8
    0x26d80d5: pop    rbx
    0x26d80d6: pop    r14
    0x26d80d8: ret
    0x26d80d9: mov    r14,rax
    0x26d80dc: mov    rdi,rbx
    0x26d80df: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d80e4: mov    rdi,r14
    0x26d80e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d8090";
}
// XP2 pending 0x26d8130
GameCore::AI::BehaviorTree::NearestCityJob::NearestCityJob() {
    /* XP2 assembly
    0x26d8130: push   rbx
    0x26d8131: mov    rbx,rdi
    0x26d8134: call   1f4b010 <Platform::Job::Job()@plt>
    0x26d8139: mov    rax,QWORD PTR [rip+0x1436a78]        # 3b0ebb8 <vtable for GameCore::AI::BehaviorTree::NearestCityJob+0x5ae00>
    0x26d8140: add    rax,0x10
    0x26d8144: mov    QWORD PTR [rbx],rax
    0x26d8147: lea    rdi,[rbx+0x34]
    0x26d814b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d8150: mov    BYTE PTR [rbx+0x3c],0x0
    0x26d8154: mov    DWORD PTR [rbx+0x40],0xffffffff
    0x26d815b: pop    rbx
    0x26d815c: ret
    */
    throw "TODO: reconstruct 0x26d8130";
}
// XP2 pending 0x26d7400
void GameCore::AI::BehaviorTree::NearestCityJob::Initialize(const GameCore::Player::Instance & owner, GameCore::IDType unitId, GameCore::DistrictTypes goal) {
    /* XP2 assembly
    0x26d7400: push   rbp
    0x26d7401: push   r14
    0x26d7403: push   rbx
    0x26d7404: mov    r14d,ecx
    0x26d7407: mov    ebp,edx
    0x26d7409: mov    rbx,rdi
    0x26d740c: mov    rdi,rsi
    0x26d740f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d7414: mov    DWORD PTR [rbx+0x28],eax
    0x26d7417: mov    DWORD PTR [rbx+0x2c],ebp
    0x26d741a: mov    DWORD PTR [rbx+0x30],r14d
    0x26d741e: pop    rbx
    0x26d741f: pop    r14
    0x26d7421: pop    rbp
    0x26d7422: ret
    */
    throw "TODO: reconstruct 0x26d7400";
}
// XP2 pending 0x26d7700
void GameCore::AI::BehaviorTree::NearestCityJob::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x26d7700: push   rbp
    0x26d7701: push   r15
    0x26d7703: push   r14
    0x26d7705: push   r13
    0x26d7707: push   r12
    0x26d7709: push   rbx
    0x26d770a: sub    rsp,0xe8
    0x26d7711: mov    rbx,rdi
    0x26d7714: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d7719: mov    r14,rax
    0x26d771c: mov    edi,DWORD PTR [rbx+0x28]
    0x26d771f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26d7724: mov    rbp,rax
    0x26d7727: mov    rdi,rbp
    0x26d772a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d772f: mov    esi,DWORD PTR [rbx+0x2c]
    0x26d7732: mov    rdi,rax
    0x26d7735: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d773a: mov    r12,rax
    0x26d773d: test   r12,r12
    0x26d7740: je     26d7d4b
    0x26d7746: mov    rdi,r12
    0x26d7749: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d774e: test   al,al
    0x26d7750: jne    26d7d4b
    0x26d7756: mov    rdi,r12
    0x26d7759: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d775e: mov    rdi,rax
    0x26d7761: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d7766: test   al,al
    0x26d7768: je     26d7d4b
    0x26d776e: mov    r15d,DWORD PTR [rbx+0x30]
    0x26d7772: lea    rdi,[rsp+0x68]
    0x26d7777: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d777c: mov    rdi,r12
    0x26d777f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d7784: mov    rdi,rax
    0x26d7787: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d778c: cmp    eax,0xffffffff
    0x26d778f: mov    QWORD PTR [rsp+0x28],rbx
    0x26d7794: je     26d77c1
    0x26d7796: mov    rdi,r12
    0x26d7799: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d779e: mov    rdi,rax
    0x26d77a1: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x26d77a6: mov    rdi,rax
    0x26d77a9: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x26d77ae: mov    esi,DWORD PTR [rbx+0x28]
    0x26d77b1: mov    bl,0x1
    0x26d77b3: lea    rdx,[rsp+0x68]
    0x26d77b8: mov    edi,eax
    0x26d77ba: call   1e5a7f0 <GameCore::Unit::GreatPerson::GetActivationPlots(GameCore::GreatPersonIndividualTypes, GameCore::PlayerTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26d77bf: jmp    26d77c3
    0x26d77c1: xor    ebx,ebx
    0x26d77c3: mov    rdi,r12
    0x26d77c6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d77cb: lea    rdi,[rsp+0x50]
    0x26d77d0: mov    rsi,rax
    0x26d77d3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d77d8: mov    rdi,r12
    0x26d77db: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d77e0: mov    rdi,rax
    0x26d77e3: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26d77e8: mov    r13d,eax
    0x26d77eb: test   bl,bl
    0x26d77ed: mov    QWORD PTR [rsp+0x48],rbp
    0x26d77f2: je     26d797c
    0x26d77f8: lea    rbx,[rsp+0x68]
    0x26d77fd: mov    rdi,rbx
    0x26d7800: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d7805: mov    rbp,rax
    0x26d7808: mov    rdi,rbx
    0x26d780b: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d7810: mov    QWORD PTR [rsp+0x40],rax
    0x26d7815: cmp    rbp,rax
    0x26d7818: mov    QWORD PTR [rsp+0x38],r14
    0x26d781d: je     26d7ba3
    0x26d7823: mov    rax,QWORD PTR [rsp+0x28]
    0x26d7828: lea    rax,[rax+0x34]
    0x26d782c: mov    QWORD PTR [rsp+0x20],rax
    0x26d7831: mov    DWORD PTR [rsp],0x0
    0x26d7838: xor    ebx,ebx
    0x26d783a: mov    DWORD PTR [rsp+0x4],0x0
    0x26d7842: mov    DWORD PTR [rsp+0x1c],r13d
    0x26d7847: nop    WORD PTR [rax+rax*1+0x0]
    0x26d7850: mov    edx,DWORD PTR [rbp+0x0]
    0x26d7853: mov    rdi,r14
    0x26d7856: mov    esi,r13d
    0x26d7859: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x26d785e: mov    r15d,eax
    0x26d7861: test   bl,0x1
    0x26d7864: jne    26d7878
    0x26d7866: mov    eax,DWORD PTR [rsp+0x4]
    0x26d786a: and    al,0x1
    0x26d786c: je     26d7878
    0x26d786e: cmp    r15d,DWORD PTR [rsp]
    0x26d7872: jge    26d7968
    0x26d7878: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d787d: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d7882: mov    esi,DWORD PTR [rbp+0x0]
    0x26d7885: mov    rdi,rax
    0x26d7888: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26d788d: mov    r13d,eax
    0x26d7890: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d7895: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d789a: test   bl,0x1
    0x26d789d: jne    26d78b2
    0x26d789f: test   r13d,r13d
    0x26d78a2: jle    26d78b2
    0x26d78a4: test   al,al
    0x26d78a6: je     26d78b2
    0x26d78a8: mov    r13d,DWORD PTR [rsp+0x1c]
    0x26d78ad: jmp    26d7968
    0x26d78b2: lea    rdi,[rsp+0x80]
    0x26d78ba: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x26d78bf: mov    DWORD PTR [rsp+0x34],ebx
    0x26d78c3: mov    rax,QWORD PTR [r14]
    0x26d78c6: mov    esi,DWORD PTR [rbp+0x0]
    0x26d78c9: mov    rdi,r14
    0x26d78cc: call   QWORD PTR [rax+0x48]
    0x26d78cf: lea    rbx,[rsp+0x8]
    0x26d78d4: mov    rdi,rbx
    0x26d78d7: mov    rsi,rax
    0x26d78da: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d78df: mov    rdi,r12
    0x26d78e2: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d78e7: mov    r14,rax
    0x26d78ea: lea    rdi,[rsp+0x60]
    0x26d78ef: mov    rsi,rbx
    0x26d78f2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d78f7: mov    rdi,r14
    0x26d78fa: lea    rsi,[rsp+0x60]
    0x26d78ff: lea    rdx,[rsp+0x80]
    0x26d7907: call   1eacfa0 <GameCore::Unit::GreatPerson::CanActivate(GameCore::PlotCoord, GameCore::Requirements::Results&) const@plt>
    0x26d790c: test   al,al
    0x26d790e: je     26d7933
    0x26d7910: test   r13d,r13d
    0x26d7913: setg   al
    0x26d7916: mov    DWORD PTR [rsp+0x34],eax
    0x26d791a: mov    rax,QWORD PTR [rsp+0x8]
    0x26d791f: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d7924: mov    QWORD PTR [rcx],rax
    0x26d7927: mov    al,0x1
    0x26d7929: mov    DWORD PTR [rsp+0x4],eax
    0x26d792d: mov    DWORD PTR [rsp],r15d
    0x26d7931: jmp    26d795a
    0x26d7933: mov    eax,DWORD PTR [rsp+0x98]
    0x26d793a: cmp    eax,0xffffffff
    0x26d793d: jne    26d7947
    0x26d793f: mov    rax,QWORD PTR [rsp+0x28]
    0x26d7944: mov    eax,DWORD PTR [rax+0x40]
    0x26d7947: mov    rcx,QWORD PTR [rsp+0x28]
    0x26d794c: mov    DWORD PTR [rcx+0x40],eax
    0x26d794f: movzx  eax,BYTE PTR [rsp+0xad]
    0x26d7957: or     BYTE PTR [rcx+0x3c],al
    0x26d795a: mov    r13d,DWORD PTR [rsp+0x1c]
    0x26d795f: mov    r14,QWORD PTR [rsp+0x38]
    0x26d7964: mov    ebx,DWORD PTR [rsp+0x34]
    0x26d7968: add    rbp,0x4
    0x26d796c: cmp    QWORD PTR [rsp+0x40],rbp
    0x26d7971: jne    26d7850
    0x26d7977: jmp    26d7bb4
    0x26d797c: mov    rdi,rbp
    0x26d797f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26d7984: mov    rdi,rax
    0x26d7987: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26d798c: mov    rbp,rax
    0x26d798f: mov    rdi,rbp
    0x26d7992: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26d7997: mov    QWORD PTR [rsp+0x80],rax
    0x26d799f: mov    rdi,rbp
    0x26d79a2: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26d79a7: mov    QWORD PTR [rsp+0x8],rax
    0x26d79ac: lea    rdi,[rsp+0x80]
    0x26d79b4: lea    rsi,[rsp+0x8]
    0x26d79b9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d79be: test   al,al
    0x26d79c0: je     26d7d41
    0x26d79c6: mov    DWORD PTR [rsp],0x0
    0x26d79cd: lea    rbp,[rsp+0x80]
    0x26d79d5: mov    DWORD PTR [rsp+0x4],0x0
    0x26d79dd: mov    QWORD PTR [rsp+0x38],r14
    0x26d79e2: mov    ebx,r15d
    0x26d79e5: mov    rdi,rbp
    0x26d79e8: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d79ed: mov    r15,rax
    0x26d79f0: mov    rdi,r12
    0x26d79f3: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26d79f8: mov    r13d,eax
    0x26d79fb: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d7a00: mov    rdi,rax
    0x26d7a03: mov    rsi,r12
    0x26d7a06: call   1f80ba0 <GameCore::Unit::Upgrade::Manager::GetUpgradeUnitType(GameCore::Unit::Instance const*) const@plt>
    0x26d7a0b: mov    ebp,eax
    0x26d7a0d: cmp    ebp,0xffffffff
    0x26d7a10: je     26d7a67
    0x26d7a12: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d7a17: mov    rdi,rax
    0x26d7a1a: mov    esi,ebp
    0x26d7a1c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d7a21: mov    rdi,rax
    0x26d7a24: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x26d7a29: test   rax,rax
    0x26d7a2c: je     26d7a67
    0x26d7a2e: mov    rdi,rax
    0x26d7a31: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x26d7a36: mov    r14d,eax
    0x26d7a39: cmp    r14d,0xffffffff
    0x26d7a3d: je     26d7a67
    0x26d7a3f: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d7a44: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d7a49: mov    ebp,eax
    0x26d7a4b: mov    rdi,r12
    0x26d7a4e: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26d7a53: mov    edi,ebp
    0x26d7a55: mov    esi,eax
    0x26d7a57: mov    edx,r14d
    0x26d7a5a: call   1e8edc0 <GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::ResourceTypes)@plt>
    0x26d7a5f: test   al,al
    0x26d7a61: je     26d7b76
    0x26d7a67: mov    rdi,r15
    0x26d7a6a: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26d7a6f: lea    rdi,[rsp+0x10]
    0x26d7a74: mov    rsi,rax
    0x26d7a77: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d7a7c: test   r13d,r13d
    0x26d7a7f: jne    26d7acd
    0x26d7a81: mov    rdi,r15
    0x26d7a84: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x26d7a89: mov    esi,0xffffffff
    0x26d7a8e: mov    rdi,rax
    0x26d7a91: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x26d7a96: test   al,al
    0x26d7a98: jne    26d7acd
    0x26d7a9a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26d7a9f: mov    esi,0xcbecc739
    0x26d7aa4: mov    rdi,rax
    0x26d7aa7: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x26d7aac: test   rax,rax
    0x26d7aaf: je     26d7acd
    0x26d7ab1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26d7ab6: mov    esi,0xcbecc739
    0x26d7abb: mov    rdi,rax
    0x26d7abe: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x26d7ac3: mov    rdi,rax
    0x26d7ac6: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x26d7acb: mov    ebx,eax
    0x26d7acd: mov    rdi,r15
    0x26d7ad0: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26d7ad5: mov    r15d,ebx
    0x26d7ad8: xor    edx,edx
    0x26d7ada: mov    rdi,rax
    0x26d7add: mov    esi,r15d
    0x26d7ae0: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x26d7ae5: test   rax,rax
    0x26d7ae8: mov    r14,QWORD PTR [rsp+0x38]
    0x26d7aed: je     26d7aff
    0x26d7aef: mov    rdi,rax
    0x26d7af2: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7af7: mov    rax,QWORD PTR [rax]
    0x26d7afa: mov    QWORD PTR [rsp+0x10],rax
    0x26d7aff: mov    rdi,r14
    0x26d7b02: lea    rsi,[rsp+0x50]
    0x26d7b07: lea    rdx,[rsp+0x10]
    0x26d7b0c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d7b11: mov    ebp,eax
    0x26d7b13: test   BYTE PTR [rsp+0x4],0x1
    0x26d7b18: je     26d7b1f
    0x26d7b1a: cmp    ebp,DWORD PTR [rsp]
    0x26d7b1d: jge    26d7b79
    0x26d7b1f: test   r13d,r13d
    0x26d7b22: jne    26d7b5d
    0x26d7b24: mov    rax,QWORD PTR [r14]
    0x26d7b27: mov    rdi,r14
    0x26d7b2a: lea    rsi,[rsp+0x10]
    0x26d7b2f: call   QWORD PTR [rax+0x78]
    0x26d7b32: mov    rdi,rax
    0x26d7b35: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26d7b3a: test   al,al
    0x26d7b3c: jne    26d7b5d
    0x26d7b3e: mov    rax,QWORD PTR [r14]
    0x26d7b41: mov    rdi,r14
    0x26d7b44: lea    rsi,[rsp+0x10]
    0x26d7b49: call   QWORD PTR [rax+0x78]
    0x26d7b4c: mov    esi,0xffffffff
    0x26d7b51: mov    rdi,rax
    0x26d7b54: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x26d7b59: test   al,al
    0x26d7b5b: je     26d7b79
    0x26d7b5d: mov    rax,QWORD PTR [rsp+0x10]
    0x26d7b62: mov    rcx,QWORD PTR [rsp+0x28]
    0x26d7b67: mov    QWORD PTR [rcx+0x34],rax
    0x26d7b6b: mov    al,0x1
    0x26d7b6d: mov    DWORD PTR [rsp+0x4],eax
    0x26d7b71: mov    DWORD PTR [rsp],ebp
    0x26d7b74: jmp    26d7b79
    0x26d7b76: mov    r15d,ebx
    0x26d7b79: lea    rbp,[rsp+0x80]
    0x26d7b81: mov    rdi,rbp
    0x26d7b84: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d7b89: mov    rdi,rbp
    0x26d7b8c: lea    rsi,[rsp+0x8]
    0x26d7b91: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d7b96: test   al,al
    0x26d7b98: jne    26d79e2
    0x26d7b9e: jmp    26d7d41
    0x26d7ba3: mov    DWORD PTR [rsp+0x4],0x0
    0x26d7bab: xor    ebx,ebx
    0x26d7bad: mov    DWORD PTR [rsp],0x0
    0x26d7bb4: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d7bb9: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x26d7bbe: mov    rbp,rax
    0x26d7bc1: mov    rdi,rbp
    0x26d7bc4: call   1e8d250 <GameCore::Player::Districts::begin() const@plt>
    0x26d7bc9: mov    QWORD PTR [rsp+0x8],rax
    0x26d7bce: mov    rdi,rbp
    0x26d7bd1: call   1eeddf0 <GameCore::Player::Districts::end() const@plt>
    0x26d7bd6: mov    QWORD PTR [rsp+0x10],rax
    0x26d7bdb: lea    rdi,[rsp+0x8]
    0x26d7be0: lea    rsi,[rsp+0x10]
    0x26d7be5: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d7bea: test   al,al
    0x26d7bec: mov    rbp,QWORD PTR [rsp+0x28]
    0x26d7bf1: je     26d7d41
    0x26d7bf7: lea    rax,[rbp+0x34]
    0x26d7bfb: mov    QWORD PTR [rsp+0x20],rax
    0x26d7c00: lea    r15,[rsp+0x8]
    0x26d7c05: mov    rdi,r15
    0x26d7c08: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d7c0d: mov    r14,rax
    0x26d7c10: mov    rdi,r14
    0x26d7c13: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7c18: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d7c1d: lea    rsi,[rsp+0x50]
    0x26d7c22: mov    rdx,rax
    0x26d7c25: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d7c2a: mov    r13d,eax
    0x26d7c2d: test   bl,0x1
    0x26d7c30: jne    26d7c44
    0x26d7c32: mov    eax,DWORD PTR [rsp+0x4]
    0x26d7c36: and    al,0x1
    0x26d7c38: je     26d7c44
    0x26d7c3a: cmp    r13d,DWORD PTR [rsp]
    0x26d7c3e: jge    26d7d24
    0x26d7c44: mov    r15d,ebx
    0x26d7c47: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d7c4c: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d7c51: mov    rbx,rax
    0x26d7c54: mov    rdi,r14
    0x26d7c57: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7c5c: mov    rdi,rbx
    0x26d7c5f: mov    rsi,rax
    0x26d7c62: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d7c67: mov    DWORD PTR [rsp+0x40],eax
    0x26d7c6b: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d7c70: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d7c75: mov    ebx,r15d
    0x26d7c78: test   bl,0x1
    0x26d7c7b: jne    26d7c8c
    0x26d7c7d: cmp    DWORD PTR [rsp+0x40],0x0
    0x26d7c82: jle    26d7c8c
    0x26d7c84: test   al,al
    0x26d7c86: jne    26d7d1f
    0x26d7c8c: mov    r15,rbp
    0x26d7c8f: lea    rdi,[rsp+0x80]
    0x26d7c97: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x26d7c9c: mov    rdi,r12
    0x26d7c9f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d7ca4: mov    rbp,rax
    0x26d7ca7: mov    rdi,r14
    0x26d7caa: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7caf: lea    rdi,[rsp+0x58]
    0x26d7cb4: mov    rsi,rax
    0x26d7cb7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d7cbc: mov    rdi,rbp
    0x26d7cbf: lea    rsi,[rsp+0x58]
    0x26d7cc4: lea    rdx,[rsp+0x80]
    0x26d7ccc: call   1eacfa0 <GameCore::Unit::GreatPerson::CanActivate(GameCore::PlotCoord, GameCore::Requirements::Results&) const@plt>
    0x26d7cd1: test   al,al
    0x26d7cd3: je     26d7cff
    0x26d7cd5: mov    rdi,r14
    0x26d7cd8: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7cdd: cmp    DWORD PTR [rsp+0x40],0x0
    0x26d7ce2: setg   bl
    0x26d7ce5: mov    rax,QWORD PTR [rax]
    0x26d7ce8: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d7ced: mov    QWORD PTR [rcx],rax
    0x26d7cf0: mov    al,0x1
    0x26d7cf2: mov    DWORD PTR [rsp+0x4],eax
    0x26d7cf6: mov    DWORD PTR [rsp],r13d
    0x26d7cfa: mov    rbp,r15
    0x26d7cfd: jmp    26d7d1f
    0x26d7cff: mov    eax,DWORD PTR [rsp+0x98]
    0x26d7d06: cmp    eax,0xffffffff
    0x26d7d09: mov    rbp,r15
    0x26d7d0c: jne    26d7d11
    0x26d7d0e: mov    eax,DWORD PTR [rbp+0x40]
    0x26d7d11: mov    DWORD PTR [rbp+0x40],eax
    0x26d7d14: movzx  eax,BYTE PTR [rsp+0xad]
    0x26d7d1c: or     BYTE PTR [rbp+0x3c],al
    0x26d7d1f: lea    r15,[rsp+0x8]
    0x26d7d24: mov    rdi,r15
    0x26d7d27: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d7d2c: mov    rdi,r15
    0x26d7d2f: lea    rsi,[rsp+0x10]
    0x26d7d34: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d7d39: test   al,al
    0x26d7d3b: jne    26d7c05
    0x26d7d41: lea    rdi,[rsp+0x68]
    0x26d7d46: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d7d4b: add    rsp,0xe8
    0x26d7d52: pop    rbx
    0x26d7d53: pop    r12
    0x26d7d55: pop    r13
    0x26d7d57: pop    r14
    0x26d7d59: pop    r15
    0x26d7d5b: pop    rbp
    0x26d7d5c: ret
    0x26d7d5d: jmp    26d7d8b
    0x26d7d5f: jmp    26d7d8b
    0x26d7d61: jmp    26d7d8b
    0x26d7d63: jmp    26d7d8b
    0x26d7d65: jmp    26d7d8b
    0x26d7d67: jmp    26d7d8b
    0x26d7d69: jmp    26d7d8b
    0x26d7d6b: jmp    26d7d8b
    0x26d7d6d: jmp    26d7d8b
    0x26d7d6f: jmp    26d7d8b
    0x26d7d71: jmp    26d7d8b
    0x26d7d73: jmp    26d7d8b
    0x26d7d75: jmp    26d7d8b
    0x26d7d77: jmp    26d7d8b
    0x26d7d79: jmp    26d7d8b
    0x26d7d7b: jmp    26d7d8b
    0x26d7d7d: jmp    26d7d8b
    0x26d7d7f: jmp    26d7d8b
    0x26d7d81: jmp    26d7d8b
    0x26d7d83: jmp    26d7d8b
    0x26d7d85: jmp    26d7d8b
    0x26d7d87: jmp    26d7d8b
    0x26d7d89: jmp    26d7d8b
    0x26d7d8b: mov    rbx,rax
    0x26d7d8e: lea    rdi,[rsp+0x68]
    0x26d7d93: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d7d98: mov    rdi,rbx
    0x26d7d9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d7700";
}
// XP2 pending 0x26d74c0
GameCore::IDType GameCore::AI::BehaviorTree::NearestCityJob::GetUnit() const {
    /* XP2 assembly
    0x26d74c0: mov    eax,DWORD PTR [rdi+0x2c]
    0x26d74c3: ret
    */
    throw "TODO: reconstruct 0x26d74c0";
}
// XP2 pending 0x26d74d0
GameCore::PlotCoord GameCore::AI::BehaviorTree::NearestCityJob::GetPlot() const {
    /* XP2 assembly
    0x26d74d0: push   rbx
    0x26d74d1: mov    rbx,rdi
    0x26d74d4: add    rsi,0x34
    0x26d74d8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d74dd: mov    rax,rbx
    0x26d74e0: pop    rbx
    0x26d74e1: ret
    */
    throw "TODO: reconstruct 0x26d74d0";
}
// XP2 pending 0x26d7510
bool GameCore::AI::BehaviorTree::NearestCityJob::GetNeedsGreatWorkBuilding() const {
    /* XP2 assembly
    0x26d7510: mov    al,BYTE PTR [rdi+0x3c]
    0x26d7513: ret
    */
    throw "TODO: reconstruct 0x26d7510";
}
// XP2 pending 0x26d7500
GameCore::DistrictTypes GameCore::AI::BehaviorTree::NearestCityJob::GetNeededDistrict() const {
    /* XP2 assembly
    0x26d7500: mov    eax,DWORD PTR [rdi+0x40]
    0x26d7503: ret
    */
    throw "TODO: reconstruct 0x26d7500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::UseGreatPersonNode
// XP2 pending 0x26d6e50
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::UseGreatPersonNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6e50: mov    DWORD PTR [rdi],0xffffffff
    0x26d6e56: mov    eax,0x1
    0x26d6e5b: ret
    */
    throw "TODO: reconstruct 0x26d6e50";
}
// XP2 pending 0x26d7030
const char * GameCore::AI::BehaviorTree::UseGreatPersonNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d7030: cmp    DWORD PTR [rdi],0xffffffff
    0x26d7033: lea    rcx,[rip+0x82dcb8]        # 2f04cf2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x7b2>
    0x26d703a: lea    rax,[rip+0x82dc9f]        # 2f04ce0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x7a0>
    0x26d7041: cmove  rax,rcx
    0x26d7045: ret
    */
    throw "TODO: reconstruct 0x26d7030";
}
// XP2 pending 0x26d6e60
void GameCore::AI::BehaviorTree::UseGreatPersonNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d6e60: push   rbp
    0x26d6e61: push   r15
    0x26d6e63: push   r14
    0x26d6e65: push   r13
    0x26d6e67: push   r12
    0x26d6e69: push   rbx
    0x26d6e6a: sub    rsp,0x58
    0x26d6e6e: mov    r15,rcx
    0x26d6e71: mov    rbx,rsi
    0x26d6e74: mov    r14,rdi
    0x26d6e77: mov    rdi,r15
    0x26d6e7a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d6e7f: test   al,al
    0x26d6e81: jne    26d6fe5
    0x26d6e87: mov    rdi,rsp
    0x26d6e8a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6e8f: mov    rdi,r15
    0x26d6e92: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d6e97: mov    rbp,rax
    0x26d6e9a: mov    rdi,rbx
    0x26d6e9d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6ea2: mov    rdx,rsp
    0x26d6ea5: mov    rdi,rbp
    0x26d6ea8: mov    esi,eax
    0x26d6eaa: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6eaf: mov    rbp,rsp
    0x26d6eb2: mov    rdi,rbp
    0x26d6eb5: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6eba: mov    rbx,rax
    0x26d6ebd: mov    rdi,rbp
    0x26d6ec0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d6ec5: mov    r12,rax
    0x26d6ec8: cmp    rbx,r12
    0x26d6ecb: je     26d6fdd
    0x26d6ed1: lea    r13,[rsp+0x38]
    0x26d6ed6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d6ee0: mov    ebp,DWORD PTR [rbx]
    0x26d6ee2: mov    rdi,r15
    0x26d6ee5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6eea: mov    rdi,rax
    0x26d6eed: mov    esi,ebp
    0x26d6eef: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6ef4: mov    rbp,rax
    0x26d6ef7: test   rbp,rbp
    0x26d6efa: je     26d6fd0
    0x26d6f00: mov    rdi,rbp
    0x26d6f03: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6f08: test   al,al
    0x26d6f0a: jne    26d6fd0
    0x26d6f10: mov    rdi,rbp
    0x26d6f13: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x26d6f18: test   al,al
    0x26d6f1a: je     26d6fd0
    0x26d6f20: mov    rdi,rbp
    0x26d6f23: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d6f28: mov    rdi,rax
    0x26d6f2b: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d6f30: mov    DWORD PTR [r14],eax
    0x26d6f33: mov    rdi,r13
    0x26d6f36: call   1e918f0 <GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest()@plt>
    0x26d6f3b: lea    rdi,[rsp+0x18]
    0x26d6f40: call   1f82650 <GameCore::Unit::Operations::FoundReligion::MakeRequest()@plt>
    0x26d6f45: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d6f4a: mov    r9,QWORD PTR [rax]
    0x26d6f4d: xor    ecx,ecx
    0x26d6f4f: xor    r8d,r8d
    0x26d6f52: mov    rdi,rax
    0x26d6f55: mov    rsi,rbp
    0x26d6f58: mov    rdx,r13
    0x26d6f5b: call   QWORD PTR [r9+0x50]
    0x26d6f5f: test   al,al
    0x26d6f61: je     26d6f79
    0x26d6f63: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d6f68: mov    rcx,QWORD PTR [rax]
    0x26d6f6b: mov    rdi,rax
    0x26d6f6e: mov    rsi,rbp
    0x26d6f71: mov    rdx,r13
    0x26d6f74: call   QWORD PTR [rcx+0x60]
    0x26d6f77: jmp    26d6fb5
    0x26d6f79: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x26d6f7e: mov    r10,QWORD PTR [rax]
    0x26d6f81: xor    ecx,ecx
    0x26d6f83: xor    r8d,r8d
    0x26d6f86: xor    r9d,r9d
    0x26d6f89: mov    rdi,rax
    0x26d6f8c: mov    rsi,rbp
    0x26d6f8f: lea    rdx,[rsp+0x18]
    0x26d6f94: call   QWORD PTR [r10+0x50]
    0x26d6f98: test   al,al
    0x26d6f9a: je     26d6fb5
    0x26d6f9c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d6fa1: mov    r8,QWORD PTR [rax]
    0x26d6fa4: xor    ecx,ecx
    0x26d6fa6: mov    rdi,rax
    0x26d6fa9: mov    rsi,rbp
    0x26d6fac: lea    rdx,[rsp+0x18]
    0x26d6fb1: call   QWORD PTR [r8+0x68]
    0x26d6fb5: lea    rdi,[rsp+0x18]
    0x26d6fba: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d6fbf: mov    rdi,r13
    0x26d6fc2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d6fc7: nop    WORD PTR [rax+rax*1+0x0]
    0x26d6fd0: add    rbx,0x4
    0x26d6fd4: cmp    r12,rbx
    0x26d6fd7: jne    26d6ee0
    0x26d6fdd: mov    rdi,rsp
    0x26d6fe0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6fe5: add    rsp,0x58
    0x26d6fe9: pop    rbx
    0x26d6fea: pop    r12
    0x26d6fec: pop    r13
    0x26d6fee: pop    r14
    0x26d6ff0: pop    r15
    0x26d6ff2: pop    rbp
    0x26d6ff3: ret
    0x26d6ff4: jmp    26d7018
    0x26d6ff6: mov    rbx,rax
    0x26d6ff9: jmp    26d700a
    0x26d6ffb: jmp    26d7018
    0x26d6ffd: mov    rbx,rax
    0x26d7000: lea    rdi,[rsp+0x18]
    0x26d7005: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d700a: lea    rdi,[rsp+0x38]
    0x26d700f: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d7014: jmp    26d701b
    0x26d7016: jmp    26d7018
    0x26d7018: mov    rbx,rax
    0x26d701b: mov    rdi,rsp
    0x26d701e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d7023: mov    rdi,rbx
    0x26d7026: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d6e60";
}
#endif // XP2 scaffold
