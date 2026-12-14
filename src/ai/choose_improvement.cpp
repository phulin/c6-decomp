
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ChooseImprovementNode
// XP2 pending 0x26de530
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ChooseImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26de530: push   rbp
    0x26de531: push   r15
    0x26de533: push   r14
    0x26de535: push   r13
    0x26de537: push   r12
    0x26de539: push   rbx
    0x26de53a: sub    rsp,0x58
    0x26de53e: mov    QWORD PTR [rsp+0x28],rcx
    0x26de543: mov    ebx,esi
    0x26de545: mov    rbp,rdi
    0x26de548: cmp    ebx,0x5
    0x26de54b: je     26de555
    0x26de54d: test   ebx,ebx
    0x26de54f: jne    26de97d
    0x26de555: mov    rdi,rbp
    0x26de558: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26de55d: mov    r14,rax
    0x26de560: mov    ebx,0x4
    0x26de565: test   r14,r14
    0x26de568: je     26de97d
    0x26de56e: mov    rdi,r14
    0x26de571: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26de576: test   eax,eax
    0x26de578: je     26de961
    0x26de57e: cmp    DWORD PTR [rbp+0x40],0x0
    0x26de582: mov    QWORD PTR [rsp+0x30],rbp
    0x26de587: mov    QWORD PTR [rsp+0x20],r14
    0x26de58c: jne    26de628
    0x26de592: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26de597: mov    r12,rax
    0x26de59a: lea    rdi,[rip+0x71bfdd]        # 2dfa57e <_fini+0x5aa>
    0x26de5a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26de5a6: mov    DWORD PTR [rsp+0x44],eax
    0x26de5aa: mov    rdi,r12
    0x26de5ad: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x26de5b2: mov    rbp,rax
    0x26de5b5: mov    rdi,r12
    0x26de5b8: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x26de5bd: mov    r15,rax
    0x26de5c0: lea    rax,[rsp+0x44]
    0x26de5c5: mov    QWORD PTR [rsp+0x10],rax
    0x26de5ca: cmp    rbp,r15
    0x26de5cd: je     26de601
    0x26de5cf: lea    r13,[rsp+0x10]
    0x26de5d4: lea    r14,[rsp+0x38]
    0x26de5d9: nop    DWORD PTR [rax+0x0]
    0x26de5e0: mov    rax,QWORD PTR [rbp+0x0]
    0x26de5e4: mov    QWORD PTR [rsp+0x38],rax
    0x26de5e9: mov    rdi,r13
    0x26de5ec: mov    rsi,r14
    0x26de5ef: call   26deb30 <GameCore::AI::BehaviorTree::ChooseImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0::operator()(GameCore::Definition::Unit const* const&) const>
    0x26de5f4: test   al,al
    0x26de5f6: jne    26de601
    0x26de5f8: add    rbp,0x8
    0x26de5fc: cmp    r15,rbp
    0x26de5ff: jne    26de5e0
    0x26de601: mov    rdi,r12
    0x26de604: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x26de609: cmp    rbp,rax
    0x26de60c: mov    r14,QWORD PTR [rsp+0x20]
    0x26de611: je     26de98e
    0x26de617: mov    rdi,QWORD PTR [rbp+0x0]
    0x26de61b: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26de620: mov    rbp,QWORD PTR [rsp+0x30]
    0x26de625: mov    DWORD PTR [rbp+0x40],eax
    0x26de628: mov    rdi,r14
    0x26de62b: call   1e07740 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26de630: mov    r13,rax
    0x26de633: mov    rdi,r14
    0x26de636: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26de63b: cmp    r13,rax
    0x26de63e: je     26de968
    0x26de644: mov    rcx,rbp
    0x26de647: lea    rbp,[rcx+0x30]
    0x26de64b: lea    rax,[rcx+0x10]
    0x26de64f: mov    QWORD PTR [rsp+0x50],rax
    0x26de654: lea    rax,[rcx+0x20]
    0x26de658: mov    QWORD PTR [rsp+0x48],rax
    0x26de65d: mov    DWORD PTR [rsp+0xc],0x0
    0x26de665: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26de670: mov    r15,QWORD PTR [rsp+0x28]
    0x26de675: mov    rdi,r15
    0x26de678: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26de67d: mov    r12,r13
    0x26de680: mov    esi,DWORD PTR [r13+0x0]
    0x26de684: mov    rdi,rax
    0x26de687: call   1e12310 <GameCore::Player::Techs::HasTechFor(GameCore::ImprovementTypes) const@plt>
    0x26de68c: mov    rdi,r15
    0x26de68f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26de694: mov    rdi,rax
    0x26de697: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x26de69c: mov    QWORD PTR [rsp+0x38],rax
    0x26de6a1: mov    rdi,r15
    0x26de6a4: lea    r15,[rsp+0x38]
    0x26de6a9: lea    rbx,[rsp+0x10]
    0x26de6ae: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26de6b3: mov    rdi,rax
    0x26de6b6: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x26de6bb: mov    QWORD PTR [rsp+0x10],rax
    0x26de6c0: mov    rdi,r15
    0x26de6c3: mov    rsi,rbx
    0x26de6c6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26de6cb: test   al,al
    0x26de6cd: je     26de943
    0x26de6d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26de6e0: mov    rdi,r15
    0x26de6e3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x26de6e8: mov    rdi,rax
    0x26de6eb: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26de6f0: mov    esi,DWORD PTR [r13+0x0]
    0x26de6f4: mov    edx,0xffffffff
    0x26de6f9: xor    ecx,ecx
    0x26de6fb: mov    rdi,rax
    0x26de6fe: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x26de703: mov    r14,rax
    0x26de706: test   r14,r14
    0x26de709: je     26de749
    0x26de70b: mov    rdi,r15
    0x26de70e: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x26de713: mov    rdi,rax
    0x26de716: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x26de71b: mov    edi,eax
    0x26de71d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26de722: mov    rdi,rax
    0x26de725: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x26de72a: mov    r12,rbp
    0x26de72d: mov    rbp,rax
    0x26de730: mov    rdi,r14
    0x26de733: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26de738: mov    rdi,rbp
    0x26de73b: mov    rbp,r12
    0x26de73e: mov    esi,eax
    0x26de740: call   1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    0x26de745: test   al,al
    0x26de747: jne    26de780
    0x26de749: mov    rdi,r15
    0x26de74c: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26de751: mov    rdi,QWORD PTR [rsp+0x28]
    0x26de756: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26de75b: mov    rdi,rax
    0x26de75e: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x26de763: mov    QWORD PTR [rsp+0x10],rax
    0x26de768: mov    rdi,r15
    0x26de76b: mov    rsi,rbx
    0x26de76e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26de773: test   al,al
    0x26de775: jne    26de6e0
    0x26de77b: jmp    26de93e
    0x26de780: mov    rdi,rbp
    0x26de783: call   1eda550 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26de788: test   rax,rax
    0x26de78b: je     26de7c9
    0x26de78d: mov    rdi,rbp
    0x26de790: call   1eda550 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26de795: mov    rdi,rax
    0x26de798: call   1f3c900 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26de79d: mov    rdi,rbp
    0x26de7a0: call   1eda550 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26de7a5: mov    rbp,rax
    0x26de7a8: mov    esi,DWORD PTR [r13+0x0]
    0x26de7ac: mov    edx,0xffffffff
    0x26de7b1: xor    ecx,ecx
    0x26de7b3: mov    rdi,rbx
    0x26de7b6: call   1f846a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>::BehaviorTreePriority(GameCore::ImprovementTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26de7bb: mov    rdi,rbp
    0x26de7be: mov    rbp,r12
    0x26de7c1: mov    rsi,rbx
    0x26de7c4: call   1ee4160 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>&&)@plt>
    0x26de7c9: mov    rdi,QWORD PTR [rsp+0x50]
    0x26de7ce: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26de7d3: test   rax,rax
    0x26de7d6: je     26de8af
    0x26de7dc: mov    rax,QWORD PTR [rsp+0x30]
    0x26de7e1: mov    r15d,DWORD PTR [rax+0x40]
    0x26de7e5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26de7ea: mov    rdi,rax
    0x26de7ed: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x26de7f2: mov    ebp,DWORD PTR [r13+0x0]
    0x26de7f6: mov    rdi,QWORD PTR [rsp+0x28]
    0x26de7fb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26de800: xor    ecx,ecx
    0x26de802: mov    edi,ebp
    0x26de804: mov    esi,eax
    0x26de806: mov    edx,r15d
    0x26de809: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x26de80e: mov    cl,0x1
    0x26de810: mov    DWORD PTR [rsp+0xc],ecx
    0x26de814: test   al,al
    0x26de816: jne    26de8cf
    0x26de81c: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26de821: mov    esi,DWORD PTR [r13+0x0]
    0x26de825: mov    rdi,rax
    0x26de828: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26de82d: mov    rdi,rax
    0x26de830: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x26de835: mov    rbp,rax
    0x26de838: mov    rdi,rbp
    0x26de83b: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x26de840: mov    r15,rax
    0x26de843: mov    rdi,rbp
    0x26de846: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x26de84b: mov    rbx,rax
    0x26de84e: cmp    r15,rbx
    0x26de851: je     26de89a
    0x26de853: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26de860: cmp    QWORD PTR [r15],0x0
    0x26de864: je     26de891
    0x26de866: mov    rdi,QWORD PTR [rsp+0x28]
    0x26de86b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26de870: mov    rbp,rax
    0x26de873: mov    rdi,QWORD PTR [r15]
    0x26de876: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x26de87b: mov    rdi,rax
    0x26de87e: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26de883: mov    rdi,rbp
    0x26de886: mov    esi,eax
    0x26de888: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x26de88d: test   al,al
    0x26de88f: jne    26de8b7
    0x26de891: add    r15,0x8
    0x26de895: cmp    rbx,r15
    0x26de898: jne    26de860
    0x26de89a: mov    DWORD PTR [rsp+0xc],0x0
    0x26de8a2: lea    rbx,[rsp+0x10]
    0x26de8a7: mov    r15d,0xffffffff
    0x26de8ad: jmp    26de8cf
    0x26de8af: mov    al,0x1
    0x26de8b1: mov    DWORD PTR [rsp+0xc],eax
    0x26de8b5: jmp    26de90f
    0x26de8b7: mov    rdi,QWORD PTR [r15]
    0x26de8ba: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x26de8bf: mov    rdi,rax
    0x26de8c2: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26de8c7: mov    r15d,eax
    0x26de8ca: lea    rbx,[rsp+0x10]
    0x26de8cf: mov    rbp,QWORD PTR [rsp+0x50]
    0x26de8d4: mov    rdi,rbp
    0x26de8d7: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26de8dc: mov    rdi,rax
    0x26de8df: call   1f25470 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26de8e4: mov    rdi,rbp
    0x26de8e7: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26de8ec: mov    rbp,rax
    0x26de8ef: mov    edx,0xffffffff
    0x26de8f4: xor    ecx,ecx
    0x26de8f6: mov    rdi,rbx
    0x26de8f9: mov    esi,r15d
    0x26de8fc: call   1e7fe20 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26de901: mov    rdi,rbp
    0x26de904: mov    rsi,rbx
    0x26de907: call   1f77780 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>&&)@plt>
    0x26de90c: mov    rbp,r12
    0x26de90f: mov    r15,QWORD PTR [rsp+0x48]
    0x26de914: mov    rdi,r15
    0x26de917: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26de91c: test   rax,rax
    0x26de91f: je     26de93e
    0x26de921: lea    rdi,[rsp+0x10]
    0x26de926: mov    rsi,r14
    0x26de929: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26de92e: mov    rdi,r15
    0x26de931: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26de936: mov    rcx,QWORD PTR [rsp+0x10]
    0x26de93b: mov    QWORD PTR [rax],rcx
    0x26de93e: mov    r14,QWORD PTR [rsp+0x20]
    0x26de943: test   BYTE PTR [rsp+0xc],0x1
    0x26de948: jne    26de970
    0x26de94a: add    r13,0xc
    0x26de94e: mov    rdi,r14
    0x26de951: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26de956: cmp    r13,rax
    0x26de959: jne    26de670
    0x26de95f: jmp    26de970
    0x26de961: mov    ebx,0x3
    0x26de966: jmp    26de97d
    0x26de968: mov    DWORD PTR [rsp+0xc],0x0
    0x26de970: mov    eax,DWORD PTR [rsp+0xc]
    0x26de974: add    al,al
    0x26de976: and    al,0x2
    0x26de978: xor    al,0x3
    0x26de97a: movzx  ebx,al
    0x26de97d: mov    eax,ebx
    0x26de97f: add    rsp,0x58
    0x26de983: pop    rbx
    0x26de984: pop    r12
    0x26de986: pop    r13
    0x26de988: pop    r14
    0x26de98a: pop    r15
    0x26de98c: pop    rbp
    0x26de98d: ret
    0x26de98e: mov    rax,QWORD PTR [rsp+0x30]
    0x26de993: mov    DWORD PTR [rax+0x40],0xffffffff
    0x26de99a: jmp    26de97d
    */
    throw "TODO: reconstruct 0x26de530";
}
// XP2 pending 0x26de9a0
const char * GameCore::AI::BehaviorTree::ChooseImprovementNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26de9a0: push   rbp
    0x26de9a1: push   r14
    0x26de9a3: push   rbx
    0x26de9a4: sub    rsp,0x10
    0x26de9a8: mov    r14,rcx
    0x26de9ab: mov    ebp,esi
    0x26de9ad: mov    rbx,rdi
    0x26de9b0: lea    rsi,[rip+0x71e39b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26de9b7: mov    rdi,r14
    0x26de9ba: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26de9bf: cmp    ebp,0x3
    0x26de9c2: jne    26dea8e
    0x26de9c8: mov    rdi,rbx
    0x26de9cb: call   1e43bd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26de9d0: test   rax,rax
    0x26de9d3: je     26de9ed
    0x26de9d5: mov    rdi,rbx
    0x26de9d8: call   1e43bd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26de9dd: mov    rdi,rax
    0x26de9e0: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26de9e5: test   eax,eax
    0x26de9e7: je     26deafb
    0x26de9ed: mov    rdi,rbx
    0x26de9f0: call   1e43bd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26de9f5: test   rax,rax
    0x26de9f8: je     26deb0a
    0x26de9fe: lea    rsi,[rip+0x8266f8]        # 2f050fd <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x23d>
    0x26dea05: mov    rdi,r14
    0x26dea08: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dea0d: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26dea12: mov    rbp,rax
    0x26dea15: mov    rdi,rbx
    0x26dea18: call   1e43bd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26dea1d: xor    esi,esi
    0x26dea1f: mov    rdi,rax
    0x26dea22: call   1f882d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dea27: mov    esi,DWORD PTR [rax]
    0x26dea29: mov    rdi,rbp
    0x26dea2c: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26dea31: mov    rdi,rax
    0x26dea34: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26dea39: mov    rdi,r14
    0x26dea3c: mov    rsi,rax
    0x26dea3f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dea44: lea    rdi,[rsp+0x8]
    0x26dea49: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dea4e: mov    rdi,rbx
    0x26dea51: call   1e43bd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26dea56: mov    rdi,rax
    0x26dea59: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dea5e: mov    ecx,eax
    0x26dea60: lea    rsi,[rip+0x8266a9]        # 2f05110 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x250>
    0x26dea67: lea    rdi,[rsp+0x8]
    0x26dea6c: xor    eax,eax
    0x26dea6e: mov    edx,ecx
    0x26dea70: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dea75: lea    rsi,[rsp+0x8]
    0x26dea7a: mov    rdi,r14
    0x26dea7d: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dea82: lea    rdi,[rsp+0x8]
    0x26dea87: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dea8c: jmp    26deb0a
    0x26dea8e: add    rbx,0x30
    0x26dea92: mov    rdi,rbx
    0x26dea95: call   1fa61c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dea9a: test   rax,rax
    0x26dea9d: je     26deb0a
    0x26dea9f: mov    rdi,rbx
    0x26deaa2: call   1fa61c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26deaa7: mov    rdi,rax
    0x26deaaa: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26deaaf: test   eax,eax
    0x26deab1: je     26deb0a
    0x26deab3: lea    rsi,[rip+0x826616]        # 2f050d0 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x210>
    0x26deaba: mov    rdi,r14
    0x26deabd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26deac2: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26deac7: mov    rbp,rax
    0x26deaca: mov    rdi,rbx
    0x26deacd: call   1fa61c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dead2: xor    esi,esi
    0x26dead4: mov    rdi,rax
    0x26dead7: call   1f882d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26deadc: mov    esi,DWORD PTR [rax]
    0x26deade: mov    rdi,rbp
    0x26deae1: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26deae6: mov    rdi,rax
    0x26deae9: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26deaee: mov    rdi,r14
    0x26deaf1: mov    rsi,rax
    0x26deaf4: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26deaf9: jmp    26deb0a
    0x26deafb: lea    rsi,[rip+0x8265e3]        # 2f050e5 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x225>
    0x26deb02: mov    rdi,r14
    0x26deb05: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26deb0a: mov    rdi,r14
    0x26deb0d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26deb12: add    rsp,0x10
    0x26deb16: pop    rbx
    0x26deb17: pop    r14
    0x26deb19: pop    rbp
    0x26deb1a: ret
    0x26deb1b: mov    rbx,rax
    0x26deb1e: lea    rdi,[rsp+0x8]
    0x26deb23: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26deb28: mov    rdi,rbx
    0x26deb2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26de9a0";
}
#endif // XP2 scaffold
