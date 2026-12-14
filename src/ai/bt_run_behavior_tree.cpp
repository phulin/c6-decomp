
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DecodeTriggerNode
// XP2 pending 0x26db490
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::DecodeTriggerNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26db490: push   rbp
    0x26db491: push   r15
    0x26db493: push   r14
    0x26db495: push   r13
    0x26db497: push   r12
    0x26db499: push   rbx
    0x26db49a: sub    rsp,0xb8
    0x26db4a1: mov    r13,r8
    0x26db4a4: mov    r12,rcx
    0x26db4a7: mov    rbx,rdi
    0x26db4aa: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26db4af: mov    QWORD PTR [rsp+0x58],rax
    0x26db4b4: lea    rdi,[rbx+0x10]
    0x26db4b8: call   1f713b0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26db4bd: mov    QWORD PTR [rsp+0x50],rax
    0x26db4c2: lea    rdi,[rbx+0x20]
    0x26db4c6: call   1eda550 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26db4cb: mov    QWORD PTR [rsp+0x60],rax
    0x26db4d0: lea    rdi,[rbx+0x30]
    0x26db4d4: call   1ede540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26db4d9: mov    QWORD PTR [rsp+0x68],rax
    0x26db4de: lea    rdi,[rbx+0x40]
    0x26db4e2: call   1eba7a0 <GameCore::AI::BehaviorTree::SharedData<unsigned int>::Get()@plt>
    0x26db4e7: mov    QWORD PTR [rsp+0x80],rax
    0x26db4ef: lea    rdi,[rbx+0x50]
    0x26db4f3: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26db4f8: mov    QWORD PTR [rsp+0x70],rax
    0x26db4fd: lea    rdi,[rbx+0x60]
    0x26db501: call   1e0d9e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26db506: mov    QWORD PTR [rsp+0x88],rax
    0x26db50e: lea    rdi,[rbx+0x70]
    0x26db512: call   1f4c600 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26db517: mov    rbp,rax
    0x26db51a: mov    DWORD PTR [rsp+0x94],0x0
    0x26db525: sub    rbx,0xffffffffffffff80
    0x26db529: mov    rdi,rbx
    0x26db52c: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26db531: test   rax,rax
    0x26db534: mov    QWORD PTR [rsp+0xa0],rbp
    0x26db53c: je     26db54b
    0x26db53e: mov    rdi,rbx
    0x26db541: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26db546: mov    r15,rax
    0x26db549: jmp    26db553
    0x26db54b: lea    r15,[rsp+0x94]
    0x26db553: mov    DWORD PTR [r15],0x0
    0x26db55a: mov    rdi,r13
    0x26db55d: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26db562: mov    r14,rax
    0x26db565: mov    ecx,DWORD PTR [r14+0xc0]
    0x26db56c: add    DWORD PTR [r15],ecx
    0x26db56f: mov    QWORD PTR [rsp+0xa8],r14
    0x26db577: mov    rax,QWORD PTR [rsp+0x58]
    0x26db57c: test   rax,rax
    0x26db57f: mov    QWORD PTR [rsp+0x98],r13
    0x26db587: mov    QWORD PTR [rsp+0x78],r12
    0x26db58c: mov    QWORD PTR [rsp+0x28],r15
    0x26db591: mov    QWORD PTR [rsp+0x8],r14
    0x26db596: mov    rbp,QWORD PTR [rsp+0x50]
    0x26db59b: je     26db641
    0x26db5a1: mov    r15,rax
    0x26db5a4: mov    rdi,r15
    0x26db5a7: call   1f25470 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26db5ac: cmp    DWORD PTR [r14+0x5c],0xffffffff
    0x26db5b1: je     26db657
    0x26db5b7: mov    rdi,r12
    0x26db5ba: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26db5bf: mov    esi,DWORD PTR [r14+0x5c]
    0x26db5c3: mov    rdi,rax
    0x26db5c6: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x26db5cb: mov    esi,DWORD PTR [r14+0x5c]
    0x26db5cf: xor    ecx,ecx
    0x26db5d1: test   eax,eax
    0x26db5d3: setle  cl
    0x26db5d6: lea    ecx,[rcx+rcx*1+0x1]
    0x26db5da: lea    rbx,[rsp+0x30]
    0x26db5df: mov    edx,0xffffffff
    0x26db5e4: mov    rdi,rbx
    0x26db5e7: call   1e7fe20 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26db5ec: mov    rdi,r15
    0x26db5ef: mov    rsi,rbx
    0x26db5f2: call   1f77780 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>&&)@plt>
    0x26db5f7: mov    rdi,QWORD PTR [r14+0x70]
    0x26db5fb: test   rdi,rdi
    0x26db5fe: je     26db674
    0x26db600: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db605: mov    edx,DWORD PTR [r14+0x5c]
    0x26db609: lea    rbx,[rsp+0x30]
    0x26db60e: mov    rdi,rbx
    0x26db611: mov    rsi,rax
    0x26db614: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x26db619: mov    rdi,rbx
    0x26db61c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26db621: mov    r15,QWORD PTR [rsp+0x28]
    0x26db626: add    DWORD PTR [r15],eax
    0x26db629: mov    r13b,0x1
    0x26db62c: mov    r12,QWORD PTR [rsp+0x68]
    0x26db631: cmp    DWORD PTR [r14+0x60],0xffffffff
    0x26db636: jne    26db78a
    0x26db63c: jmp    26db90f
    0x26db641: xor    r13d,r13d
    0x26db644: mov    r12,QWORD PTR [rsp+0x68]
    0x26db649: test   rbp,rbp
    0x26db64c: jne    26db918
    0x26db652: jmp    26dba2c
    0x26db657: xor    r13d,r13d
    0x26db65a: mov    r12,QWORD PTR [rsp+0x68]
    0x26db65f: mov    r15,QWORD PTR [rsp+0x28]
    0x26db664: cmp    DWORD PTR [r14+0x60],0xffffffff
    0x26db669: jne    26db78a
    0x26db66f: jmp    26db90f
    0x26db674: lea    rdi,[rsp+0x18]
    0x26db679: xor    esi,esi
    0x26db67b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26db680: mov    rdi,r12
    0x26db683: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26db688: mov    rdi,rax
    0x26db68b: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26db690: mov    rbx,rax
    0x26db693: mov    rdi,rbx
    0x26db696: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26db69b: mov    QWORD PTR [rsp+0x30],rax
    0x26db6a0: mov    rdi,rbx
    0x26db6a3: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26db6a8: mov    QWORD PTR [rsp+0x10],rax
    0x26db6ad: lea    rdi,[rsp+0x30]
    0x26db6b2: lea    rsi,[rsp+0x10]
    0x26db6b7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26db6bc: test   al,al
    0x26db6be: je     26db75b
    0x26db6c4: lea    rbx,[rsp+0x30]
    0x26db6c9: lea    r15,[rsp+0x20]
    0x26db6ce: lea    rbp,[rsp+0x18]
    0x26db6d3: mov    r13,rsp
    0x26db6d6: mov    r14,QWORD PTR [rsp+0x8]
    0x26db6db: nop    DWORD PTR [rax+rax*1+0x0]
    0x26db6e0: mov    rdi,rbx
    0x26db6e3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26db6e8: mov    r12,rax
    0x26db6eb: mov    rdi,r12
    0x26db6ee: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db6f3: mov    edx,DWORD PTR [r14+0x5c]
    0x26db6f7: mov    rdi,r15
    0x26db6fa: mov    rsi,rax
    0x26db6fd: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x26db702: mov    rdi,rbp
    0x26db705: mov    rsi,r15
    0x26db708: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26db70d: test   al,al
    0x26db70f: je     26db720
    0x26db711: mov    rdi,r13
    0x26db714: mov    rsi,rbp
    0x26db717: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26db71c: jmp    26db737
    0x26db71e: xchg   ax,ax
    0x26db720: mov    rdi,r12
    0x26db723: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db728: mov    edx,DWORD PTR [r14+0x5c]
    0x26db72c: mov    rdi,r13
    0x26db72f: mov    rsi,rax
    0x26db732: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x26db737: mov    rdi,rbp
    0x26db73a: mov    rsi,r13
    0x26db73d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26db742: mov    rdi,rbx
    0x26db745: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26db74a: mov    rdi,rbx
    0x26db74d: lea    rsi,[rsp+0x10]
    0x26db752: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26db757: test   al,al
    0x26db759: jne    26db6e0
    0x26db75b: lea    rdi,[rsp+0x18]
    0x26db760: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26db765: mov    r15,QWORD PTR [rsp+0x28]
    0x26db76a: add    DWORD PTR [r15],eax
    0x26db76d: mov    r13b,0x1
    0x26db770: mov    r14,QWORD PTR [rsp+0x8]
    0x26db775: mov    r12,QWORD PTR [rsp+0x68]
    0x26db77a: mov    rbp,QWORD PTR [rsp+0x50]
    0x26db77f: cmp    DWORD PTR [r14+0x60],0xffffffff
    0x26db784: je     26db90f
    0x26db78a: mov    rbp,QWORD PTR [rsp+0x78]
    0x26db78f: mov    rdi,rbp
    0x26db792: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26db797: mov    esi,DWORD PTR [r14+0x60]
    0x26db79b: mov    rdi,rax
    0x26db79e: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x26db7a3: mov    esi,DWORD PTR [r14+0x60]
    0x26db7a7: xor    ecx,ecx
    0x26db7a9: test   eax,eax
    0x26db7ab: setle  cl
    0x26db7ae: lea    ecx,[rcx+rcx*1+0x1]
    0x26db7b2: lea    rbx,[rsp+0x30]
    0x26db7b7: mov    edx,0xffffffff
    0x26db7bc: mov    rdi,rbx
    0x26db7bf: call   1e7fe20 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26db7c4: mov    rdi,QWORD PTR [rsp+0x58]
    0x26db7c9: mov    rsi,rbx
    0x26db7cc: call   1f77780 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>&&)@plt>
    0x26db7d1: mov    rdi,QWORD PTR [r14+0x70]
    0x26db7d5: test   rdi,rdi
    0x26db7d8: je     26db806
    0x26db7da: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db7df: mov    edx,DWORD PTR [r14+0x60]
    0x26db7e3: lea    rbx,[rsp+0x30]
    0x26db7e8: mov    rdi,rbx
    0x26db7eb: mov    rsi,rax
    0x26db7ee: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x26db7f3: mov    rdi,rbx
    0x26db7f6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26db7fb: add    DWORD PTR [r15],eax
    0x26db7fe: mov    r13b,0x1
    0x26db801: jmp    26db90a
    0x26db806: lea    rdi,[rsp+0x18]
    0x26db80b: xor    esi,esi
    0x26db80d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26db812: mov    rdi,rbp
    0x26db815: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26db81a: mov    rdi,rax
    0x26db81d: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26db822: mov    rbx,rax
    0x26db825: mov    rdi,rbx
    0x26db828: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26db82d: mov    QWORD PTR [rsp+0x30],rax
    0x26db832: mov    rdi,rbx
    0x26db835: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26db83a: mov    QWORD PTR [rsp+0x10],rax
    0x26db83f: lea    rdi,[rsp+0x30]
    0x26db844: lea    rsi,[rsp+0x10]
    0x26db849: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26db84e: test   al,al
    0x26db850: je     26db8eb
    0x26db856: lea    rbx,[rsp+0x30]
    0x26db85b: lea    r15,[rsp+0x20]
    0x26db860: lea    r13,[rsp+0x18]
    0x26db865: mov    r12,rsp
    0x26db868: mov    r14,QWORD PTR [rsp+0x8]
    0x26db86d: nop    DWORD PTR [rax]
    0x26db870: mov    rdi,rbx
    0x26db873: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26db878: mov    rbp,rax
    0x26db87b: mov    rdi,rbp
    0x26db87e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db883: mov    edx,DWORD PTR [r14+0x60]
    0x26db887: mov    rdi,r15
    0x26db88a: mov    rsi,rax
    0x26db88d: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x26db892: mov    rdi,r13
    0x26db895: mov    rsi,r15
    0x26db898: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26db89d: test   al,al
    0x26db89f: je     26db8b0
    0x26db8a1: mov    rdi,r12
    0x26db8a4: mov    rsi,r13
    0x26db8a7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26db8ac: jmp    26db8c7
    0x26db8ae: xchg   ax,ax
    0x26db8b0: mov    rdi,rbp
    0x26db8b3: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db8b8: mov    edx,DWORD PTR [r14+0x60]
    0x26db8bc: mov    rdi,r12
    0x26db8bf: mov    rsi,rax
    0x26db8c2: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x26db8c7: mov    rdi,r13
    0x26db8ca: mov    rsi,r12
    0x26db8cd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26db8d2: mov    rdi,rbx
    0x26db8d5: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26db8da: mov    rdi,rbx
    0x26db8dd: lea    rsi,[rsp+0x10]
    0x26db8e2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26db8e7: test   al,al
    0x26db8e9: jne    26db870
    0x26db8eb: lea    rdi,[rsp+0x18]
    0x26db8f0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26db8f5: mov    r15,QWORD PTR [rsp+0x28]
    0x26db8fa: add    DWORD PTR [r15],eax
    0x26db8fd: mov    r13b,0x1
    0x26db900: mov    r14,QWORD PTR [rsp+0x8]
    0x26db905: mov    r12,QWORD PTR [rsp+0x68]
    0x26db90a: mov    rbp,QWORD PTR [rsp+0x50]
    0x26db90f: test   rbp,rbp
    0x26db912: je     26dba2c
    0x26db918: mov    rdi,rbp
    0x26db91b: call   1f5d240 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26db920: mov    esi,DWORD PTR [r14+0x4]
    0x26db924: cmp    esi,0xffffffff
    0x26db927: je     26dba2c
    0x26db92d: test   r12,r12
    0x26db930: je     26dba39
    0x26db936: cmp    QWORD PTR [r14+0x70],0x0
    0x26db93b: je     26dba39
    0x26db941: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26db946: mov    esi,DWORD PTR [r14+0x4]
    0x26db94a: mov    rdi,rax
    0x26db94d: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26db952: mov    r15,rax
    0x26db955: mov    rdi,r15
    0x26db958: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x26db95d: test   rax,rax
    0x26db960: je     26dbade
    0x26db966: mov    rdi,rax
    0x26db969: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x26db96e: mov    ebp,eax
    0x26db970: mov    rdi,QWORD PTR [r14+0x70]
    0x26db974: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26db979: xor    ebx,ebx
    0x26db97b: xor    edx,edx
    0x26db97d: mov    ecx,0x1
    0x26db982: mov    rdi,rax
    0x26db985: mov    esi,ebp
    0x26db987: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x26db98c: test   eax,eax
    0x26db98e: je     26dbae0
    0x26db994: lea    rdi,[rsp+0x30]
    0x26db999: xor    ebx,ebx
    0x26db99b: mov    edx,0xffffffff
    0x26db9a0: xor    ecx,ecx
    0x26db9a2: mov    esi,ebp
    0x26db9a4: call   1ea33e0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority(GameCore::DistrictTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26db9a9: mov    rdi,r12
    0x26db9ac: lea    rsi,[rsp+0x30]
    0x26db9b1: call   1fb39f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>&&)@plt>
    0x26db9b6: mov    rdi,QWORD PTR [r14+0x70]
    0x26db9ba: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26db9bf: mov    r14,rax
    0x26db9c2: lea    rdi,[rsp+0x10]
    0x26db9c7: xor    esi,esi
    0x26db9c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26db9ce: cmp    QWORD PTR [rsp+0x70],0x0
    0x26db9d4: je     26dba22
    0x26db9d6: xor    ebx,ebx
    0x26db9d8: xor    edx,edx
    0x26db9da: mov    rdi,r14
    0x26db9dd: mov    esi,ebp
    0x26db9df: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x26db9e4: test   rax,rax
    0x26db9e7: je     26dba22
    0x26db9e9: xor    edx,edx
    0x26db9eb: mov    rdi,r14
    0x26db9ee: mov    esi,ebp
    0x26db9f0: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x26db9f5: lea    rdi,[rsp+0x30]
    0x26db9fa: mov    rsi,rax
    0x26db9fd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dba02: mov    rax,QWORD PTR [rsp+0x30]
    0x26dba07: mov    rcx,QWORD PTR [rsp+0x70]
    0x26dba0c: mov    QWORD PTR [rcx],rax
    0x26dba0f: lea    rdi,[rsp+0x10]
    0x26dba14: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dba19: mov    rcx,QWORD PTR [rsp+0x28]
    0x26dba1e: add    DWORD PTR [rcx],eax
    0x26dba20: mov    bl,0x1
    0x26dba22: mov    r14,QWORD PTR [rsp+0x8]
    0x26dba27: jmp    26dbae0
    0x26dba2c: mov    DWORD PTR [rsp+0x58],0x0
    0x26dba34: jmp    26dbb75
    0x26dba39: lea    r13,[rsp+0x30]
    0x26dba3e: xor    ebx,ebx
    0x26dba40: mov    edx,0xffffffff
    0x26dba45: xor    ecx,ecx
    0x26dba47: mov    rdi,r13
    0x26dba4a: call   1f77ac0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>::BehaviorTreePriority(GameCore::BuildingTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dba4f: mov    rdi,rbp
    0x26dba52: mov    rsi,r13
    0x26dba55: call   1ea0db0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>&&)@plt>
    0x26dba5a: cmp    QWORD PTR [rsp+0x70],0x0
    0x26dba60: je     26dba87
    0x26dba62: mov    rsi,QWORD PTR [r14+0x88]
    0x26dba69: test   rsi,rsi
    0x26dba6c: je     26dba87
    0x26dba6e: lea    rdi,[rsp+0x30]
    0x26dba73: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dba78: mov    rax,QWORD PTR [rsp+0x30]
    0x26dba7d: mov    rcx,QWORD PTR [rsp+0x70]
    0x26dba82: mov    QWORD PTR [rcx],rax
    0x26dba85: mov    bl,0x1
    0x26dba87: mov    DWORD PTR [rsp+0x58],ebx
    0x26dba8b: mov    r13b,0x1
    0x26dba8e: cmp    DWORD PTR [r14+0x8],0x0
    0x26dba93: mov    rax,QWORD PTR [rsp+0x60]
    0x26dba98: je     26dbaa8
    0x26dba9a: test   rax,rax
    0x26dba9d: jne    26dbb83
    0x26dbaa3: jmp    26dc2f9
    0x26dbaa8: mov    rdi,QWORD PTR [r14+0x70]
    0x26dbaac: test   rdi,rdi
    0x26dbaaf: je     26dc1c2
    0x26dbab5: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbaba: mov    edx,DWORD PTR [r14+0x4]
    0x26dbabe: lea    rbx,[rsp+0x30]
    0x26dbac3: mov    rdi,rbx
    0x26dbac6: mov    rsi,rax
    0x26dbac9: call   1f1a470 <GameCore::AI::CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes) const@plt>
    0x26dbace: mov    rdi,rbx
    0x26dbad1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dbad6: add    DWORD PTR [r15],eax
    0x26dbad9: jmp    26dbb75
    0x26dbade: xor    ebx,ebx
    0x26dbae0: cmp    QWORD PTR [r14+0x88],0x0
    0x26dbae8: mov    al,0x1
    0x26dbaea: mov    DWORD PTR [rsp+0x58],eax
    0x26dbaee: je     26dbaf4
    0x26dbaf0: mov    DWORD PTR [rsp+0x58],ebx
    0x26dbaf4: mov    rdi,r15
    0x26dbaf7: call   1fa5780 <GameCore::Definition::Building::GetPrereqBuildingCollection() const@plt>
    0x26dbafc: mov    rbp,rax
    0x26dbaff: mov    rdi,rbp
    0x26dbb02: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x26dbb07: mov    rbx,rax
    0x26dbb0a: mov    rdi,rbp
    0x26dbb0d: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x26dbb12: mov    rbp,rax
    0x26dbb15: cmp    rbx,rbp
    0x26dbb18: je     26dbb6b
    0x26dbb1a: lea    r14,[rsp+0x30]
    0x26dbb1f: mov    r15,QWORD PTR [rsp+0x28]
    0x26dbb24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dbb30: mov    rdi,QWORD PTR [rbx]
    0x26dbb33: test   rdi,rdi
    0x26dbb36: je     26dbb5b
    0x26dbb38: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x26dbb3d: mov    edx,0xffffffff
    0x26dbb42: xor    ecx,ecx
    0x26dbb44: mov    rdi,r14
    0x26dbb47: mov    esi,eax
    0x26dbb49: call   1f77ac0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>::BehaviorTreePriority(GameCore::BuildingTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dbb4e: mov    rdi,QWORD PTR [rsp+0x50]
    0x26dbb53: mov    rsi,r14
    0x26dbb56: call   1ea0db0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>&&)@plt>
    0x26dbb5b: add    rbx,0x8
    0x26dbb5f: cmp    rbp,rbx
    0x26dbb62: jne    26dbb30
    0x26dbb64: mov    r14,QWORD PTR [rsp+0x8]
    0x26dbb69: jmp    26dbb70
    0x26dbb6b: mov    r15,QWORD PTR [rsp+0x28]
    0x26dbb70: mov    rbp,QWORD PTR [rsp+0x50]
    0x26dbb75: mov    rax,QWORD PTR [rsp+0x60]
    0x26dbb7a: test   rax,rax
    0x26dbb7d: je     26dc2f9
    0x26dbb83: mov    rdi,rax
    0x26dbb86: call   1f3c900 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26dbb8b: cmp    DWORD PTR [r14+0x38],0xffffffff
    0x26dbb90: je     26dbbd7
    0x26dbb92: mov    rdi,QWORD PTR [r14+0x70]
    0x26dbb96: test   rdi,rdi
    0x26dbb99: je     26dbc9d
    0x26dbb9f: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbba4: mov    edx,DWORD PTR [r14+0x38]
    0x26dbba8: mov    rcx,QWORD PTR [r14+0x88]
    0x26dbbaf: lea    rbx,[rsp+0x30]
    0x26dbbb4: mov    rdi,rbx
    0x26dbbb7: mov    rsi,rax
    0x26dbbba: call   1e00860 <GameCore::AI::CityBuild::PresentValueOf(GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dbbbf: mov    rdi,rbx
    0x26dbbc2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dbbc7: add    DWORD PTR [r15],eax
    0x26dbbca: mov    DWORD PTR [rsp+0x24],0x0
    0x26dbbd2: jmp    26dbe3a
    0x26dbbd7: cmp    BYTE PTR [r14+0xb0],0x0
    0x26dbbdf: je     26dc2f9
    0x26dbbe5: mov    rdi,QWORD PTR [r14+0x70]
    0x26dbbe9: test   rdi,rdi
    0x26dbbec: je     26dc020
    0x26dbbf2: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbbf7: mov    rbx,rax
    0x26dbbfa: mov    rdi,rbx
    0x26dbbfd: call   1f1b400 <GameCore::AI::CityBuild::GetBestImprovementToMake() const@plt>
    0x26dbc02: mov    ebp,eax
    0x26dbc04: mov    edx,0xffffffff
    0x26dbc09: xor    ecx,ecx
    0x26dbc0b: mov    rdi,rbx
    0x26dbc0e: mov    esi,ebp
    0x26dbc10: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x26dbc15: mov    r14,rax
    0x26dbc18: cmp    ebp,0xffffffff
    0x26dbc1b: je     26dc1b3
    0x26dbc21: lea    r15,[rsp+0x30]
    0x26dbc26: mov    edx,0xffffffff
    0x26dbc2b: xor    ecx,ecx
    0x26dbc2d: mov    rdi,r15
    0x26dbc30: mov    esi,ebp
    0x26dbc32: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dbc37: mov    rdi,QWORD PTR [rsp+0x60]
    0x26dbc3c: mov    rsi,r15
    0x26dbc3f: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26dbc44: mov    r15,QWORD PTR [rsp+0x70]
    0x26dbc49: test   r15,r15
    0x26dbc4c: je     26dbc69
    0x26dbc4e: lea    rdi,[rsp+0x30]
    0x26dbc53: mov    rsi,r14
    0x26dbc56: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dbc5b: mov    rax,QWORD PTR [rsp+0x30]
    0x26dbc60: mov    QWORD PTR [r15],rax
    0x26dbc63: mov    al,0x1
    0x26dbc65: mov    DWORD PTR [rsp+0x58],eax
    0x26dbc69: lea    r15,[rsp+0x30]
    0x26dbc6e: mov    rdi,r15
    0x26dbc71: mov    rsi,rbx
    0x26dbc74: mov    edx,ebp
    0x26dbc76: mov    rcx,r14
    0x26dbc79: call   1e00860 <GameCore::AI::CityBuild::PresentValueOf(GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dbc7e: mov    rdi,r15
    0x26dbc81: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dbc86: mov    r15,QWORD PTR [rsp+0x28]
    0x26dbc8b: add    DWORD PTR [r15],eax
    0x26dbc8e: mov    r13b,0x1
    0x26dbc91: xor    ebx,ebx
    0x26dbc93: mov    r14,QWORD PTR [rsp+0x8]
    0x26dbc98: jmp    26dc1a0
    0x26dbc9d: mov    r12,rsp
    0x26dbca0: mov    DWORD PTR [rsp+0x24],0x0
    0x26dbca8: xor    esi,esi
    0x26dbcaa: mov    rdi,r12
    0x26dbcad: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dbcb2: mov    rdi,QWORD PTR [rsp+0x78]
    0x26dbcb7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dbcbc: mov    rdi,rax
    0x26dbcbf: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26dbcc4: mov    rbx,rax
    0x26dbcc7: mov    rdi,rbx
    0x26dbcca: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26dbccf: mov    QWORD PTR [rsp+0x30],rax
    0x26dbcd4: mov    rdi,rbx
    0x26dbcd7: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26dbcdc: mov    QWORD PTR [rsp+0x10],rax
    0x26dbce1: lea    rdi,[rsp+0x30]
    0x26dbce6: lea    rsi,[rsp+0x10]
    0x26dbceb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dbcf0: test   al,al
    0x26dbcf2: je     26dbe1b
    0x26dbcf8: mov    DWORD PTR [rsp+0x24],0x0
    0x26dbd00: lea    r14,[rsp+0x30]
    0x26dbd05: lea    r13,[rsp+0x20]
    0x26dbd0a: lea    r15,[rsp+0x10]
    0x26dbd0f: nop
    0x26dbd10: mov    rdi,r14
    0x26dbd13: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26dbd18: mov    rbp,rax
    0x26dbd1b: mov    rdi,rbp
    0x26dbd1e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbd23: mov    rbx,QWORD PTR [rsp+0x8]
    0x26dbd28: mov    edx,DWORD PTR [rbx+0x38]
    0x26dbd2b: mov    rcx,QWORD PTR [rbx+0x88]
    0x26dbd32: mov    rdi,r13
    0x26dbd35: mov    rsi,rax
    0x26dbd38: call   1e00860 <GameCore::AI::CityBuild::PresentValueOf(GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dbd3d: mov    rdi,rbp
    0x26dbd40: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbd45: mov    esi,DWORD PTR [rbx+0x38]
    0x26dbd48: mov    edx,0xffffffff
    0x26dbd4d: xor    ecx,ecx
    0x26dbd4f: mov    rdi,rax
    0x26dbd52: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x26dbd57: mov    rbx,rax
    0x26dbd5a: test   rbx,rbx
    0x26dbd5d: je     26dbe00
    0x26dbd63: mov    rdi,r12
    0x26dbd66: mov    rsi,r13
    0x26dbd69: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26dbd6e: test   al,al
    0x26dbd70: mov    rsi,r13
    0x26dbd73: cmovne rsi,r12
    0x26dbd77: mov    rdi,r12
    0x26dbd7a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26dbd7f: mov    rdi,r12
    0x26dbd82: mov    rsi,r13
    0x26dbd85: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26dbd8a: test   al,al
    0x26dbd8c: je     26dbe00
    0x26dbd8e: mov    rdi,r12
    0x26dbd91: mov    rsi,QWORD PTR [rip+0x14305f0]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x26dbd98: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26dbd9d: cmp    QWORD PTR [rsp+0x80],0x0
    0x26dbda6: je     26dbe00
    0x26dbda8: test   al,al
    0x26dbdaa: je     26dbe00
    0x26dbdac: mov    rdi,rbp
    0x26dbdaf: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x26dbdb4: mov    rcx,QWORD PTR [rsp+0x80]
    0x26dbdbc: mov    DWORD PTR [rcx],eax
    0x26dbdbe: mov    rbp,QWORD PTR [rsp+0x70]
    0x26dbdc3: test   rbp,rbp
    0x26dbdc6: je     26dbdec
    0x26dbdc8: lea    rdi,[rsp+0x18]
    0x26dbdcd: mov    rsi,rbx
    0x26dbdd0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dbdd5: mov    rax,QWORD PTR [rsp+0x18]
    0x26dbdda: mov    QWORD PTR [rbp+0x0],rax
    0x26dbdde: mov    al,0x1
    0x26dbde0: mov    DWORD PTR [rsp+0x24],eax
    0x26dbde4: mov    al,0x1
    0x26dbde6: mov    DWORD PTR [rsp+0x58],eax
    0x26dbdea: jmp    26dbe00
    0x26dbdec: mov    al,0x1
    0x26dbdee: mov    DWORD PTR [rsp+0x24],eax
    0x26dbdf2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dbe00: mov    rdi,r14
    0x26dbe03: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26dbe08: mov    rdi,r14
    0x26dbe0b: mov    rsi,r15
    0x26dbe0e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dbe13: test   al,al
    0x26dbe15: jne    26dbd10
    0x26dbe1b: mov    rdi,rsp
    0x26dbe1e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dbe23: mov    r15,QWORD PTR [rsp+0x28]
    0x26dbe28: add    DWORD PTR [r15],eax
    0x26dbe2b: mov    r14,QWORD PTR [rsp+0x8]
    0x26dbe30: mov    r12,QWORD PTR [rsp+0x68]
    0x26dbe35: mov    rbp,QWORD PTR [rsp+0x50]
    0x26dbe3a: mov    esi,DWORD PTR [r14+0x38]
    0x26dbe3e: lea    rbx,[rsp+0x30]
    0x26dbe43: mov    edx,0xffffffff
    0x26dbe48: xor    ecx,ecx
    0x26dbe4a: mov    rdi,rbx
    0x26dbe4d: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dbe52: mov    rdi,QWORD PTR [rsp+0x60]
    0x26dbe57: mov    rsi,rbx
    0x26dbe5a: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26dbe5f: mov    r13b,0x1
    0x26dbe62: mov    ebx,DWORD PTR [rsp+0x24]
    0x26dbe66: test   rbp,rbp
    0x26dbe69: jne    26dc304
    0x26dbe6f: test   r12,r12
    0x26dbe72: je     26dc304
    0x26dbe78: mov    rdi,r12
    0x26dbe7b: call   1e348c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26dbe80: cmp    DWORD PTR [r14+0x1c],0xffffffff
    0x26dbe85: je     26dc304
    0x26dbe8b: mov    DWORD PTR [rsp+0x24],ebx
    0x26dbe8f: mov    rdi,QWORD PTR [r14+0x70]
    0x26dbe93: test   rdi,rdi
    0x26dbe96: je     26dbec8
    0x26dbe98: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbe9d: mov    edx,DWORD PTR [r14+0x1c]
    0x26dbea1: mov    rcx,QWORD PTR [r14+0x88]
    0x26dbea8: lea    rbx,[rsp+0x30]
    0x26dbead: mov    rdi,rbx
    0x26dbeb0: mov    rsi,rax
    0x26dbeb3: call   1f11f10 <GameCore::AI::CityBuild::PresentValueOf(GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dbeb8: mov    rdi,rbx
    0x26dbebb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dbec0: add    DWORD PTR [r15],eax
    0x26dbec3: jmp    26dbff1
    0x26dbec8: lea    rdi,[rsp+0x18]
    0x26dbecd: xor    esi,esi
    0x26dbecf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dbed4: mov    rdi,QWORD PTR [rsp+0x78]
    0x26dbed9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dbede: mov    rdi,rax
    0x26dbee1: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26dbee6: mov    rbx,rax
    0x26dbee9: mov    rdi,rbx
    0x26dbeec: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26dbef1: mov    QWORD PTR [rsp+0x30],rax
    0x26dbef6: mov    rdi,rbx
    0x26dbef9: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26dbefe: mov    QWORD PTR [rsp+0x10],rax
    0x26dbf03: lea    rdi,[rsp+0x30]
    0x26dbf08: lea    rsi,[rsp+0x10]
    0x26dbf0d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dbf12: test   al,al
    0x26dbf14: je     26dbfd6
    0x26dbf1a: lea    rbx,[rsp+0x30]
    0x26dbf1f: lea    r15,[rsp+0x20]
    0x26dbf24: lea    r14,[rsp+0x18]
    0x26dbf29: mov    r12,rsp
    0x26dbf2c: mov    r13,QWORD PTR [rsp+0x8]
    0x26dbf31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dbf40: mov    rdi,rbx
    0x26dbf43: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26dbf48: mov    rbp,rax
    0x26dbf4b: mov    rdi,rbp
    0x26dbf4e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbf53: mov    edx,DWORD PTR [r13+0x1c]
    0x26dbf57: mov    rcx,QWORD PTR [r13+0x88]
    0x26dbf5e: mov    rdi,r15
    0x26dbf61: mov    rsi,rax
    0x26dbf64: call   1f11f10 <GameCore::AI::CityBuild::PresentValueOf(GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dbf69: mov    rdi,r14
    0x26dbf6c: mov    rsi,r15
    0x26dbf6f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26dbf74: test   al,al
    0x26dbf76: je     26dbf90
    0x26dbf78: mov    rdi,r12
    0x26dbf7b: mov    rsi,r14
    0x26dbf7e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26dbf83: jmp    26dbfae
    0x26dbf85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dbf90: mov    rdi,rbp
    0x26dbf93: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dbf98: mov    edx,DWORD PTR [r13+0x1c]
    0x26dbf9c: mov    rcx,QWORD PTR [r13+0x88]
    0x26dbfa3: mov    rdi,r12
    0x26dbfa6: mov    rsi,rax
    0x26dbfa9: call   1f11f10 <GameCore::AI::CityBuild::PresentValueOf(GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dbfae: mov    rdi,r14
    0x26dbfb1: mov    rsi,r12
    0x26dbfb4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26dbfb9: mov    rdi,rbx
    0x26dbfbc: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26dbfc1: mov    rdi,rbx
    0x26dbfc4: lea    rsi,[rsp+0x10]
    0x26dbfc9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dbfce: test   al,al
    0x26dbfd0: jne    26dbf40
    0x26dbfd6: lea    rdi,[rsp+0x18]
    0x26dbfdb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dbfe0: mov    rcx,QWORD PTR [rsp+0x28]
    0x26dbfe5: add    DWORD PTR [rcx],eax
    0x26dbfe7: mov    r14,QWORD PTR [rsp+0x8]
    0x26dbfec: mov    r12,QWORD PTR [rsp+0x68]
    0x26dbff1: mov    esi,DWORD PTR [r14+0x1c]
    0x26dbff5: lea    rbx,[rsp+0x30]
    0x26dbffa: mov    edx,0xffffffff
    0x26dbfff: xor    ecx,ecx
    0x26dc001: mov    rdi,rbx
    0x26dc004: call   1ea33e0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority(GameCore::DistrictTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dc009: mov    rdi,r12
    0x26dc00c: mov    rsi,rbx
    0x26dc00f: call   1fb39f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>&&)@plt>
    0x26dc014: mov    r13b,0x1
    0x26dc017: mov    ebx,DWORD PTR [rsp+0x24]
    0x26dc01b: jmp    26dc304
    0x26dc020: mov    rdi,rsp
    0x26dc023: xor    esi,esi
    0x26dc025: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dc02a: mov    rdi,QWORD PTR [rsp+0x78]
    0x26dc02f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dc034: mov    rbx,rax
    0x26dc037: mov    rdi,rbx
    0x26dc03a: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26dc03f: mov    QWORD PTR [rsp+0x30],rax
    0x26dc044: mov    rdi,rbx
    0x26dc047: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26dc04c: mov    QWORD PTR [rsp+0x10],rax
    0x26dc051: lea    rdi,[rsp+0x30]
    0x26dc056: lea    rsi,[rsp+0x10]
    0x26dc05b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dc060: mov    r14d,0xffffffff
    0x26dc066: test   al,al
    0x26dc068: je     26dc142
    0x26dc06e: mov    r14d,0xffffffff
    0x26dc074: lea    r15,[rsp+0x30]
    0x26dc079: nop    DWORD PTR [rax+0x0]
    0x26dc080: mov    rdi,r15
    0x26dc083: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26dc088: mov    rdi,rax
    0x26dc08b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dc090: mov    r12,rax
    0x26dc093: mov    rdi,r12
    0x26dc096: call   1f1b400 <GameCore::AI::CityBuild::GetBestImprovementToMake() const@plt>
    0x26dc09b: mov    ebx,eax
    0x26dc09d: mov    edx,0xffffffff
    0x26dc0a2: xor    ecx,ecx
    0x26dc0a4: mov    rdi,r12
    0x26dc0a7: mov    esi,ebx
    0x26dc0a9: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x26dc0ae: mov    rbp,rax
    0x26dc0b1: lea    rdi,[rsp+0x20]
    0x26dc0b6: mov    rsi,r12
    0x26dc0b9: mov    edx,ebx
    0x26dc0bb: mov    rcx,rbp
    0x26dc0be: call   1e00860 <GameCore::AI::CityBuild::PresentValueOf(GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26dc0c3: cmp    ebx,0xffffffff
    0x26dc0c6: je     26dc120
    0x26dc0c8: test   rbp,rbp
    0x26dc0cb: mov    r12,QWORD PTR [rsp+0x68]
    0x26dc0d0: je     26dc125
    0x26dc0d2: lea    rdi,[rsp+0x20]
    0x26dc0d7: mov    rsi,rsp
    0x26dc0da: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26dc0df: test   al,al
    0x26dc0e1: je     26dc125
    0x26dc0e3: mov    r14,QWORD PTR [rsp+0x70]
    0x26dc0e8: test   r14,r14
    0x26dc0eb: je     26dc108
    0x26dc0ed: lea    rdi,[rsp+0x18]
    0x26dc0f2: mov    rsi,rbp
    0x26dc0f5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dc0fa: mov    rax,QWORD PTR [rsp+0x18]
    0x26dc0ff: mov    QWORD PTR [r14],rax
    0x26dc102: mov    al,0x1
    0x26dc104: mov    DWORD PTR [rsp+0x58],eax
    0x26dc108: mov    rdi,rsp
    0x26dc10b: lea    rsi,[rsp+0x20]
    0x26dc110: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26dc115: mov    r14d,ebx
    0x26dc118: jmp    26dc125
    0x26dc11a: nop    WORD PTR [rax+rax*1+0x0]
    0x26dc120: mov    r12,QWORD PTR [rsp+0x68]
    0x26dc125: mov    rdi,r15
    0x26dc128: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26dc12d: mov    rdi,r15
    0x26dc130: lea    rsi,[rsp+0x10]
    0x26dc135: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dc13a: test   al,al
    0x26dc13c: jne    26dc080
    0x26dc142: mov    ebp,r14d
    0x26dc145: lea    rbx,[rsp+0x30]
    0x26dc14a: xor    esi,esi
    0x26dc14c: mov    rdi,rbx
    0x26dc14f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dc154: mov    rdi,rsp
    0x26dc157: mov    rsi,rbx
    0x26dc15a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26dc15f: test   al,al
    0x26dc161: mov    r15,QWORD PTR [rsp+0x28]
    0x26dc166: mov    r14,QWORD PTR [rsp+0x8]
    0x26dc16b: je     26dc19e
    0x26dc16d: lea    rbx,[rsp+0x30]
    0x26dc172: mov    edx,0xffffffff
    0x26dc177: xor    ecx,ecx
    0x26dc179: mov    rdi,rbx
    0x26dc17c: mov    esi,ebp
    0x26dc17e: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dc183: mov    rdi,QWORD PTR [rsp+0x60]
    0x26dc188: mov    rsi,rbx
    0x26dc18b: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26dc190: mov    rdi,rsp
    0x26dc193: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dc198: add    DWORD PTR [r15],eax
    0x26dc19b: mov    r13b,0x1
    0x26dc19e: xor    ebx,ebx
    0x26dc1a0: mov    rbp,QWORD PTR [rsp+0x50]
    0x26dc1a5: test   rbp,rbp
    0x26dc1a8: je     26dbe6f
    0x26dc1ae: jmp    26dc304
    0x26dc1b3: mov    r14,QWORD PTR [rsp+0x8]
    0x26dc1b8: mov    rbp,QWORD PTR [rsp+0x50]
    0x26dc1bd: jmp    26dc2f9
    0x26dc1c2: lea    rdi,[rsp+0x18]
    0x26dc1c7: xor    esi,esi
    0x26dc1c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dc1ce: mov    rdi,QWORD PTR [rsp+0x78]
    0x26dc1d3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dc1d8: mov    rdi,rax
    0x26dc1db: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26dc1e0: mov    rbx,rax
    0x26dc1e3: mov    rdi,rbx
    0x26dc1e6: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26dc1eb: mov    QWORD PTR [rsp+0x30],rax
    0x26dc1f0: mov    rdi,rbx
    0x26dc1f3: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26dc1f8: mov    QWORD PTR [rsp+0x10],rax
    0x26dc1fd: lea    rdi,[rsp+0x30]
    0x26dc202: lea    rsi,[rsp+0x10]
    0x26dc207: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dc20c: test   al,al
    0x26dc20e: je     26dc2c7
    0x26dc214: lea    rbx,[rsp+0x30]
    0x26dc219: lea    r13,[rsp+0x18]
    0x26dc21e: mov    rbp,rsp
    0x26dc221: mov    r15,QWORD PTR [rsp+0x8]
    0x26dc226: cs nop WORD PTR [rax+rax*1+0x0]
    0x26dc230: mov    r14,rbp
    0x26dc233: mov    rdi,rbx
    0x26dc236: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26dc23b: mov    rbp,rax
    0x26dc23e: mov    rdi,rbp
    0x26dc241: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dc246: mov    edx,DWORD PTR [r15+0x4]
    0x26dc24a: lea    r12,[rsp+0x20]
    0x26dc24f: mov    rdi,r12
    0x26dc252: mov    rsi,rax
    0x26dc255: call   1f1a470 <GameCore::AI::CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes) const@plt>
    0x26dc25a: mov    rdi,r13
    0x26dc25d: mov    rsi,r12
    0x26dc260: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26dc265: test   al,al
    0x26dc267: je     26dc280
    0x26dc269: mov    rbp,r14
    0x26dc26c: mov    rdi,rbp
    0x26dc26f: mov    rsi,r13
    0x26dc272: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26dc277: jmp    26dc29a
    0x26dc279: nop    DWORD PTR [rax+0x0]
    0x26dc280: mov    rdi,rbp
    0x26dc283: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26dc288: mov    edx,DWORD PTR [r15+0x4]
    0x26dc28c: mov    rbp,r14
    0x26dc28f: mov    rdi,rbp
    0x26dc292: mov    rsi,rax
    0x26dc295: call   1f1a470 <GameCore::AI::CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes) const@plt>
    0x26dc29a: mov    rdi,r13
    0x26dc29d: mov    rsi,rbp
    0x26dc2a0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26dc2a5: lea    rbx,[rsp+0x30]
    0x26dc2aa: mov    rdi,rbx
    0x26dc2ad: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26dc2b2: mov    rdi,rbx
    0x26dc2b5: lea    rsi,[rsp+0x10]
    0x26dc2ba: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26dc2bf: test   al,al
    0x26dc2c1: jne    26dc230
    0x26dc2c7: lea    rdi,[rsp+0x18]
    0x26dc2cc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26dc2d1: mov    r15,QWORD PTR [rsp+0x28]
    0x26dc2d6: add    DWORD PTR [r15],eax
    0x26dc2d9: mov    r14,QWORD PTR [rsp+0x8]
    0x26dc2de: mov    r12,QWORD PTR [rsp+0x68]
    0x26dc2e3: mov    rbp,QWORD PTR [rsp+0x50]
    0x26dc2e8: mov    rax,QWORD PTR [rsp+0x60]
    0x26dc2ed: mov    r13b,0x1
    0x26dc2f0: test   rax,rax
    0x26dc2f3: jne    26dbb83
    0x26dc2f9: xor    ebx,ebx
    0x26dc2fb: test   rbp,rbp
    0x26dc2fe: je     26dbe6f
    0x26dc304: mov    rbp,QWORD PTR [rsp+0x80]
    0x26dc30c: test   rbp,rbp
    0x26dc30f: je     26dc345
    0x26dc311: and    bl,0x1
    0x26dc314: mov    r15,QWORD PTR [rsp+0x88]
    0x26dc31c: mov    rbx,QWORD PTR [rsp+0x70]
    0x26dc321: jne    26dc33e
    0x26dc323: mov    DWORD PTR [rbp+0x0],0xffffffff
    0x26dc32a: mov    rdi,QWORD PTR [r14+0x70]
    0x26dc32e: test   rdi,rdi
    0x26dc331: je     26dc33e
    0x26dc333: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x26dc338: mov    DWORD PTR [rbp+0x0],eax
    0x26dc33b: mov    r13b,0x1
    0x26dc33e: test   rbx,rbx
    0x26dc341: jne    26dc357
    0x26dc343: jmp    26dc392
    0x26dc345: mov    r15,QWORD PTR [rsp+0x88]
    0x26dc34d: mov    rbx,QWORD PTR [rsp+0x70]
    0x26dc352: test   rbx,rbx
    0x26dc355: je     26dc392
    0x26dc357: mov    eax,DWORD PTR [rsp+0x58]
    0x26dc35b: and    al,0x1
    0x26dc35d: jne    26dc392
    0x26dc35f: lea    rdi,[rsp+0x30]
    0x26dc364: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26dc369: mov    rax,QWORD PTR [rsp+0x30]
    0x26dc36e: mov    QWORD PTR [rbx],rax
    0x26dc371: mov    rsi,QWORD PTR [r14+0x88]
    0x26dc378: test   rsi,rsi
    0x26dc37b: je     26dc392
    0x26dc37d: lea    rdi,[rsp+0x30]
    0x26dc382: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dc387: mov    rax,QWORD PTR [rsp+0x30]
    0x26dc38c: mov    QWORD PTR [rbx],rax
    0x26dc38f: mov    r13b,0x1
    0x26dc392: test   r15,r15
    0x26dc395: je     26dc45c
    0x26dc39b: mov    rdi,r15
    0x26dc39e: call   1e84240 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26dc3a3: mov    esi,DWORD PTR [r14+0x50]
    0x26dc3a7: cmp    esi,0xffffffff
    0x26dc3aa: je     26dc3ce
    0x26dc3ac: lea    rbx,[rsp+0x30]
    0x26dc3b1: mov    edx,0xffffffff
    0x26dc3b6: xor    ecx,ecx
    0x26dc3b8: mov    rdi,rbx
    0x26dc3bb: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dc3c0: mov    rdi,r15
    0x26dc3c3: mov    rsi,rbx
    0x26dc3c6: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26dc3cb: mov    r13b,0x1
    0x26dc3ce: test   r12,r12
    0x26dc3d1: je     26dc45c
    0x26dc3d7: mov    rdi,r12
    0x26dc3da: call   1eb2d70 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26dc3df: mov    rbx,rax
    0x26dc3e2: mov    rdi,r12
    0x26dc3e5: call   1f53f90 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26dc3ea: mov    r15,rax
    0x26dc3ed: cmp    rbx,r15
    0x26dc3f0: je     26dc45c
    0x26dc3f2: lea    r14,[rsp+0x30]
    0x26dc3f7: nop    WORD PTR [rax+rax*1+0x0]
    0x26dc400: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26dc405: mov    esi,DWORD PTR [rbx]
    0x26dc407: mov    rdi,rax
    0x26dc40a: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26dc40f: mov    rbp,rax
    0x26dc412: mov    rdi,rbp
    0x26dc415: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x26dc41a: test   rax,rax
    0x26dc41d: je     26dc453
    0x26dc41f: mov    rdi,rbp
    0x26dc422: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x26dc427: mov    rdi,rax
    0x26dc42a: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26dc42f: mov    edx,0xffffffff
    0x26dc434: xor    ecx,ecx
    0x26dc436: mov    rdi,r14
    0x26dc439: mov    esi,eax
    0x26dc43b: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dc440: mov    rdi,QWORD PTR [rsp+0x88]
    0x26dc448: mov    rsi,r14
    0x26dc44b: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26dc450: mov    r13b,0x1
    0x26dc453: add    rbx,0xc
    0x26dc457: cmp    r15,rbx
    0x26dc45a: jne    26dc400
    0x26dc45c: mov    rbp,QWORD PTR [rsp+0xa0]
    0x26dc464: test   rbp,rbp
    0x26dc467: je     26dc527
    0x26dc46d: mov    rdi,rbp
    0x26dc470: call   1f966b0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26dc475: mov    rax,QWORD PTR [rsp+0x8]
    0x26dc47a: mov    esi,DWORD PTR [rax+0x18]
    0x26dc47d: cmp    esi,0xffffffff
    0x26dc480: je     26dc4a4
    0x26dc482: lea    rbx,[rsp+0x30]
    0x26dc487: mov    edx,0xffffffff
    0x26dc48c: xor    ecx,ecx
    0x26dc48e: mov    rdi,rbx
    0x26dc491: call   1ea9a80 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority(GameCore::CivicTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dc496: mov    rdi,rbp
    0x26dc499: mov    rsi,rbx
    0x26dc49c: call   1e3e040 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>&&)@plt>
    0x26dc4a1: mov    r13b,0x1
    0x26dc4a4: test   r12,r12
    0x26dc4a7: je     26dc527
    0x26dc4ad: mov    rdi,r12
    0x26dc4b0: call   1eb2d70 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26dc4b5: mov    rbx,rax
    0x26dc4b8: mov    rdi,r12
    0x26dc4bb: call   1f53f90 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26dc4c0: mov    r15,rax
    0x26dc4c3: cmp    rbx,r15
    0x26dc4c6: je     26dc527
    0x26dc4c8: mov    r12,rbp
    0x26dc4cb: lea    r14,[rsp+0x30]
    0x26dc4d0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26dc4d5: mov    esi,DWORD PTR [rbx]
    0x26dc4d7: mov    rdi,rax
    0x26dc4da: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26dc4df: mov    rbp,rax
    0x26dc4e2: mov    rdi,rbp
    0x26dc4e5: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x26dc4ea: test   rax,rax
    0x26dc4ed: je     26dc51e
    0x26dc4ef: mov    rdi,rbp
    0x26dc4f2: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x26dc4f7: mov    rdi,rax
    0x26dc4fa: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x26dc4ff: mov    edx,0xffffffff
    0x26dc504: xor    ecx,ecx
    0x26dc506: mov    rdi,r14
    0x26dc509: mov    esi,eax
    0x26dc50b: call   1ea9a80 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority(GameCore::CivicTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26dc510: mov    rdi,r12
    0x26dc513: mov    rsi,r14
    0x26dc516: call   1e3e040 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>&&)@plt>
    0x26dc51b: mov    r13b,0x1
    0x26dc51e: add    rbx,0xc
    0x26dc522: cmp    r15,rbx
    0x26dc525: jne    26dc4d0
    0x26dc527: mov    rbp,QWORD PTR [rsp+0xa8]
    0x26dc52f: add    rbp,0x98
    0x26dc536: mov    rdi,rbp
    0x26dc539: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dc53e: test   eax,eax
    0x26dc540: je     26dc620
    0x26dc546: lea    rbx,[rsp+0x30]
    0x26dc54b: mov    rdi,rbx
    0x26dc54e: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26dc553: mov    rdi,rbx
    0x26dc556: call   1ebccf0 <GameCore::Unit::Commands::ExitFormation::MakeRequests(GameCore::Unit::Commands::Request*)@plt>
    0x26dc55b: mov    rdi,rbp
    0x26dc55e: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc563: mov    rbx,rax
    0x26dc566: mov    rdi,rbp
    0x26dc569: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc56e: mov    r15,rax
    0x26dc571: cmp    rbx,r15
    0x26dc574: je     26dc616
    0x26dc57a: lea    r14,[rsp+0x30]
    0x26dc57f: nop
    0x26dc580: mov    rdi,QWORD PTR [rsp+0x78]
    0x26dc585: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26dc58a: mov    esi,DWORD PTR [rbx]
    0x26dc58c: mov    rdi,rax
    0x26dc58f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26dc594: mov    rbp,rax
    0x26dc597: test   rbp,rbp
    0x26dc59a: je     26dc609
    0x26dc59c: mov    rdi,rbp
    0x26dc59f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26dc5a4: test   al,al
    0x26dc5a6: jne    26dc609
    0x26dc5a8: mov    rdi,rbp
    0x26dc5ab: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26dc5b0: mov    rdi,rax
    0x26dc5b3: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26dc5b8: cmp    eax,0x2
    0x26dc5bb: jb     26dc5ef
    0x26dc5bd: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26dc5c2: mov    r9,QWORD PTR [rax]
    0x26dc5c5: xor    ecx,ecx
    0x26dc5c7: xor    r8d,r8d
    0x26dc5ca: mov    rdi,rax
    0x26dc5cd: mov    rsi,rbp
    0x26dc5d0: mov    rdx,r14
    0x26dc5d3: call   QWORD PTR [r9+0x50]
    0x26dc5d7: test   al,al
    0x26dc5d9: je     26dc5ef
    0x26dc5db: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26dc5e0: mov    rcx,QWORD PTR [rax]
    0x26dc5e3: mov    rdi,rax
    0x26dc5e6: mov    rsi,rbp
    0x26dc5e9: mov    rdx,r14
    0x26dc5ec: call   QWORD PTR [rcx+0x60]
    0x26dc5ef: mov    rdi,QWORD PTR [rsp+0x98]
    0x26dc5f7: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dc5fc: mov    r13b,0x1
    0x26dc5ff: mov    rdi,rbp
    0x26dc602: mov    esi,eax
    0x26dc604: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26dc609: add    rbx,0x4
    0x26dc60d: cmp    r15,rbx
    0x26dc610: jne    26dc580
    0x26dc616: lea    rdi,[rsp+0x30]
    0x26dc61b: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26dc620: mov    rcx,QWORD PTR [rsp+0x28]
    0x26dc625: mov    rax,QWORD PTR [rsp+0x8]
    0x26dc62a: mov    eax,DWORD PTR [rax+0x8]
    0x26dc62d: test   eax,eax
    0x26dc62f: je     26dc635
    0x26dc631: add    DWORD PTR [rcx],eax
    0x26dc633: jmp    26dc640
    0x26dc635: test   r13b,0x1
    0x26dc639: jne    26dc640
    0x26dc63b: cmp    DWORD PTR [rcx],0x0
    0x26dc63e: jle    26dc679
    0x26dc640: mov    esi,DWORD PTR [rcx]
    0x26dc642: lea    rbx,[rsp+0xb0]
    0x26dc64a: mov    rdi,rbx
    0x26dc64d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dc652: mov    rdi,QWORD PTR [rsp+0x98]
    0x26dc65a: mov    rsi,rbx
    0x26dc65d: call   1e4bf90 <GameCore::AI::BehaviorTree::BehaviorTree::SetPresentValue(FixedPointT<8u>)@plt>
    0x26dc662: mov    eax,0x1
    0x26dc667: add    rsp,0xb8
    0x26dc66e: pop    rbx
    0x26dc66f: pop    r12
    0x26dc671: pop    r13
    0x26dc673: pop    r14
    0x26dc675: pop    r15
    0x26dc677: pop    rbp
    0x26dc678: ret
    0x26dc679: mov    eax,0x3
    0x26dc67e: jmp    26dc667
    0x26dc680: jmp    26dc684
    0x26dc682: jmp    26dc684
    0x26dc684: mov    rbx,rax
    0x26dc687: lea    rdi,[rsp+0x30]
    0x26dc68c: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26dc691: mov    rdi,rbx
    0x26dc694: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26db490";
}
// XP2 pending 0x26dc6a0
const char * GameCore::AI::BehaviorTree::DecodeTriggerNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dc6a0: push   rbp
    0x26dc6a1: push   r15
    0x26dc6a3: push   r14
    0x26dc6a5: push   r13
    0x26dc6a7: push   r12
    0x26dc6a9: push   rbx
    0x26dc6aa: sub    rsp,0x18
    0x26dc6ae: mov    r13,rcx
    0x26dc6b1: mov    r14,rdi
    0x26dc6b4: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6b9: mov    rbp,rax
    0x26dc6bc: lea    rdi,[r14+0x10]
    0x26dc6c0: call   1e71d70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6c5: mov    rbx,rax
    0x26dc6c8: lea    rdi,[r14+0x20]
    0x26dc6cc: call   1fa61c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6d1: mov    QWORD PTR [rsp+0x8],rax
    0x26dc6d6: lea    rdi,[r14+0x30]
    0x26dc6da: call   1e51c70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6df: mov    QWORD PTR [rsp+0x10],rax
    0x26dc6e4: lea    rsi,[rip+0x720667]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dc6eb: mov    rdi,r13
    0x26dc6ee: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dc6f3: mov    rdi,rsp
    0x26dc6f6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dc6fb: test   rbp,rbp
    0x26dc6fe: je     26dc771
    0x26dc700: mov    rdi,rbp
    0x26dc703: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc708: mov    r15,rax
    0x26dc70b: mov    rdi,rbp
    0x26dc70e: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc713: cmp    r15,rax
    0x26dc716: je     26dc771
    0x26dc718: mov    r12,rsp
    0x26dc71b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26dc720: cmp    DWORD PTR [r15],0xffffffff
    0x26dc724: je     26dc760
    0x26dc726: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26dc72b: mov    esi,DWORD PTR [r15]
    0x26dc72e: mov    rdi,rax
    0x26dc731: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26dc736: mov    rdi,rax
    0x26dc739: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26dc73e: mov    rcx,rax
    0x26dc741: xor    eax,eax
    0x26dc743: mov    rdi,r12
    0x26dc746: lea    rsi,[rip+0x828898]        # 2f04fe5 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x125>
    0x26dc74d: mov    rdx,rcx
    0x26dc750: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc755: mov    rdi,r13
    0x26dc758: mov    rsi,r12
    0x26dc75b: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc760: add    r15,0xc
    0x26dc764: mov    rdi,rbp
    0x26dc767: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc76c: cmp    r15,rax
    0x26dc76f: jne    26dc720
    0x26dc771: test   rbx,rbx
    0x26dc774: je     26dc7ed
    0x26dc776: mov    rdi,rbx
    0x26dc779: call   1e932e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc77e: mov    rbp,rax
    0x26dc781: mov    rdi,rbx
    0x26dc784: call   1e201d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc789: cmp    rbp,rax
    0x26dc78c: je     26dc7ed
    0x26dc78e: lea    r15,[rip+0x82885b]        # 2f04ff0 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x130>
    0x26dc795: mov    r12,rsp
    0x26dc798: nop    DWORD PTR [rax+rax*1+0x0]
    0x26dc7a0: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x26dc7a4: je     26dc7dc
    0x26dc7a6: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26dc7ab: mov    esi,DWORD PTR [rbp+0x0]
    0x26dc7ae: mov    rdi,rax
    0x26dc7b1: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26dc7b6: mov    rdi,rax
    0x26dc7b9: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x26dc7be: mov    rcx,rax
    0x26dc7c1: xor    eax,eax
    0x26dc7c3: mov    rdi,r12
    0x26dc7c6: mov    rsi,r15
    0x26dc7c9: mov    rdx,rcx
    0x26dc7cc: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc7d1: mov    rdi,r13
    0x26dc7d4: mov    rsi,r12
    0x26dc7d7: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc7dc: add    rbp,0xc
    0x26dc7e0: mov    rdi,rbx
    0x26dc7e3: call   1e201d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc7e8: cmp    rbp,rax
    0x26dc7eb: jne    26dc7a0
    0x26dc7ed: cmp    QWORD PTR [rsp+0x8],0x0
    0x26dc7f3: mov    r15,QWORD PTR [rsp+0x10]
    0x26dc7f8: je     26dc87d
    0x26dc7fe: mov    rbp,QWORD PTR [rsp+0x8]
    0x26dc803: mov    rdi,rbp
    0x26dc806: call   1e07740 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc80b: mov    rbx,rax
    0x26dc80e: mov    rdi,rbp
    0x26dc811: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc816: cmp    rbx,rax
    0x26dc819: je     26dc87d
    0x26dc81b: lea    rbp,[rip+0x8287dd]        # 2f04fff <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x13f>
    0x26dc822: mov    r12,rsp
    0x26dc825: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dc830: cmp    DWORD PTR [rbx],0xffffffff
    0x26dc833: je     26dc86a
    0x26dc835: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26dc83a: mov    esi,DWORD PTR [rbx]
    0x26dc83c: mov    rdi,rax
    0x26dc83f: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26dc844: mov    rdi,rax
    0x26dc847: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26dc84c: mov    rcx,rax
    0x26dc84f: xor    eax,eax
    0x26dc851: mov    rdi,r12
    0x26dc854: mov    rsi,rbp
    0x26dc857: mov    rdx,rcx
    0x26dc85a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc85f: mov    rdi,r13
    0x26dc862: mov    rsi,r12
    0x26dc865: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc86a: add    rbx,0xc
    0x26dc86e: mov    rdi,QWORD PTR [rsp+0x8]
    0x26dc873: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc878: cmp    rbx,rax
    0x26dc87b: jne    26dc830
    0x26dc87d: test   r15,r15
    0x26dc880: je     26dc8fb
    0x26dc882: mov    rdi,r15
    0x26dc885: call   1f6e7d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc88a: mov    rbx,rax
    0x26dc88d: mov    rdi,r15
    0x26dc890: call   1f78ac0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc895: cmp    rbx,rax
    0x26dc898: je     26dc8fb
    0x26dc89a: lea    rbp,[rip+0x82876c]        # 2f0500d <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x14d>
    0x26dc8a1: mov    r12,rsp
    0x26dc8a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dc8b0: cmp    DWORD PTR [rbx],0xffffffff
    0x26dc8b3: je     26dc8ea
    0x26dc8b5: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26dc8ba: mov    esi,DWORD PTR [rbx]
    0x26dc8bc: mov    rdi,rax
    0x26dc8bf: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26dc8c4: mov    rdi,rax
    0x26dc8c7: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x26dc8cc: mov    rcx,rax
    0x26dc8cf: xor    eax,eax
    0x26dc8d1: mov    rdi,r12
    0x26dc8d4: mov    rsi,rbp
    0x26dc8d7: mov    rdx,rcx
    0x26dc8da: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc8df: mov    rdi,r13
    0x26dc8e2: mov    rsi,r12
    0x26dc8e5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc8ea: add    rbx,0xc
    0x26dc8ee: mov    rdi,r15
    0x26dc8f1: call   1f78ac0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc8f6: cmp    rbx,rax
    0x26dc8f9: jne    26dc8b0
    0x26dc8fb: sub    r14,0xffffffffffffff80
    0x26dc8ff: mov    rdi,r14
    0x26dc902: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dc907: test   rax,rax
    0x26dc90a: je     26dc934
    0x26dc90c: mov    rdi,r14
    0x26dc90f: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dc914: mov    edx,DWORD PTR [rax]
    0x26dc916: lea    rsi,[rip+0x828708]        # 2f05025 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x165>
    0x26dc91d: mov    rdi,rsp
    0x26dc920: xor    eax,eax
    0x26dc922: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc927: mov    rsi,rsp
    0x26dc92a: mov    rdi,r13
    0x26dc92d: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc932: jmp    26dc943
    0x26dc934: lea    rsi,[rip+0x8286e1]        # 2f0501c <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x15c>
    0x26dc93b: mov    rdi,r13
    0x26dc93e: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dc943: mov    rdi,r13
    0x26dc946: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dc94b: mov    rbx,rax
    0x26dc94e: mov    rdi,rsp
    0x26dc951: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dc956: mov    rax,rbx
    0x26dc959: add    rsp,0x18
    0x26dc95d: pop    rbx
    0x26dc95e: pop    r12
    0x26dc960: pop    r13
    0x26dc962: pop    r14
    0x26dc964: pop    r15
    0x26dc966: pop    rbp
    0x26dc967: ret
    0x26dc968: jmp    26dc970
    0x26dc96a: jmp    26dc970
    0x26dc96c: jmp    26dc970
    0x26dc96e: jmp    26dc970
    0x26dc970: mov    rbx,rax
    0x26dc973: mov    rdi,rsp
    0x26dc976: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dc97b: mov    rdi,rbx
    0x26dc97e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dc6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::RunBehaviorTreeNode
// XP2 pending 0x26db330
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::RunBehaviorTreeNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26db330: push   rbp
    0x26db331: push   r15
    0x26db333: push   r14
    0x26db335: push   r13
    0x26db337: push   r12
    0x26db339: push   rbx
    0x26db33a: push   rax
    0x26db33b: mov    r14,r8
    0x26db33e: mov    r15d,edx
    0x26db341: mov    rbp,rdi
    0x26db344: mov    ebx,0x5
    0x26db349: test   r15d,r15d
    0x26db34c: jne    26db3ec
    0x26db352: mov    rdi,rbp
    0x26db355: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db35a: mov    ebx,0x4
    0x26db35f: test   rax,rax
    0x26db362: je     26db3ec
    0x26db368: mov    rdi,rbp
    0x26db36b: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db370: mov    r12,rax
    0x26db373: cmp    DWORD PTR [rbp+0x20],0x0
    0x26db377: jne    26db3b9
    0x26db379: cmp    BYTE PTR [rbp+0x24],0x0
    0x26db37d: jne    26db3b9
    0x26db37f: lea    r13,[rbp+0x10]
    0x26db383: mov    rdi,r13
    0x26db386: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db38b: test   rax,rax
    0x26db38e: je     26db3a5
    0x26db390: mov    rdi,r13
    0x26db393: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26db398: mov    rdi,rax
    0x26db39b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db3a0: mov    rdx,rax
    0x26db3a3: jmp    26db3a7
    0x26db3a5: xor    edx,edx
    0x26db3a7: mov    rdi,r14
    0x26db3aa: mov    rsi,r12
    0x26db3ad: call   1f3c770 <GameCore::AI::BehaviorTree::BehaviorTree::CreateChildTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, char const*)@plt>
    0x26db3b2: mov    DWORD PTR [rbp+0x20],eax
    0x26db3b5: mov    BYTE PTR [rbp+0x24],0x1
    0x26db3b9: mov    esi,DWORD PTR [rbp+0x20]
    0x26db3bc: mov    rdi,r14
    0x26db3bf: call   1e4b360 <GameCore::AI::BehaviorTree::BehaviorTree::GetChildTree(int)@plt>
    0x26db3c4: mov    rbp,rax
    0x26db3c7: test   rbp,rbp
    0x26db3ca: je     26db3ec
    0x26db3cc: mov    rdi,rbp
    0x26db3cf: call   1efcea0 <GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const@plt>
    0x26db3d4: mov    ebx,eax
    0x26db3d6: test   ebx,ebx
    0x26db3d8: jne    26db3ec
    0x26db3da: test   r15b,r15b
    0x26db3dd: jne    26db3ec
    0x26db3df: mov    rdi,rbp
    0x26db3e2: call   1e1f1f0 <GameCore::AI::BehaviorTree::BehaviorTree::Activate()@plt>
    0x26db3e7: mov    ebx,0x5
    0x26db3ec: mov    eax,ebx
    0x26db3ee: add    rsp,0x8
    0x26db3f2: pop    rbx
    0x26db3f3: pop    r12
    0x26db3f5: pop    r13
    0x26db3f7: pop    r14
    0x26db3f9: pop    r15
    0x26db3fb: pop    rbp
    0x26db3fc: ret
    */
    throw "TODO: reconstruct 0x26db330";
}
// XP2 pending 0x26db400
const char * GameCore::AI::BehaviorTree::RunBehaviorTreeNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26db400: push   rbp
    0x26db401: push   r15
    0x26db403: push   r14
    0x26db405: push   rbx
    0x26db406: push   rax
    0x26db407: mov    r15,rcx
    0x26db40a: mov    r14d,esi
    0x26db40d: mov    rbp,rdi
    0x26db410: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26db415: mov    rdi,rax
    0x26db418: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db41d: mov    rbx,rax
    0x26db420: lea    rdi,[rbp+0x10]
    0x26db424: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26db429: mov    rdi,rax
    0x26db42c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26db431: mov    rcx,rax
    0x26db434: lea    rsi,[rip+0x829b89]        # 2f04fc4 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x104>
    0x26db43b: xor    eax,eax
    0x26db43d: mov    rdi,r15
    0x26db440: mov    rdx,rbx
    0x26db443: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26db448: cmp    BYTE PTR [rbp+0x24],0x0
    0x26db44c: je     26db462
    0x26db44e: cmp    r14d,0x5
    0x26db452: je     26db459
    0x26db454: test   r14d,r14d
    0x26db457: jne    26db471
    0x26db459: lea    rsi,[rip+0x829b7c]        # 2f04fdc <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x11c>
    0x26db460: jmp    26db469
    0x26db462: lea    rsi,[rip+0x829b62]        # 2f04fcb <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x10b>
    0x26db469: mov    rdi,r15
    0x26db46c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26db471: mov    rdi,r15
    0x26db474: add    rsp,0x8
    0x26db478: pop    rbx
    0x26db479: pop    r14
    0x26db47b: pop    r15
    0x26db47d: pop    rbp
    0x26db47e: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26db400";
}
#endif // XP2 scaffold
