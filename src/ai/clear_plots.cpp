
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CheckPlotNode
// XP2 pending 0x26debc0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26debc0: push   rbp
    0x26debc1: push   r15
    0x26debc3: push   r14
    0x26debc5: push   r13
    0x26debc7: push   r12
    0x26debc9: push   rbx
    0x26debca: sub    rsp,0xa8
    0x26debd1: mov    r12,rcx
    0x26debd4: mov    r13,rdi
    0x26debd7: mov    DWORD PTR [r13+0x74],0xffffffff
    0x26debdf: lea    rbp,[r13+0x40]
    0x26debe3: mov    rdi,rbp
    0x26debe6: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26debeb: test   rax,rax
    0x26debee: je     26debfb
    0x26debf0: mov    rdi,rbp
    0x26debf3: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26debf8: mov    BYTE PTR [rax],0x0
    0x26debfb: mov    rdi,r13
    0x26debfe: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dec03: mov    ebx,0x1
    0x26dec08: test   rax,rax
    0x26dec0b: je     26df40b
    0x26dec11: mov    rdi,r13
    0x26dec14: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dec19: mov    rdi,rax
    0x26dec1c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26dec21: test   al,al
    0x26dec23: je     26df40b
    0x26dec29: mov    QWORD PTR [rsp+0x50],rbp
    0x26dec2e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26dec33: mov    rbx,rax
    0x26dec36: mov    rax,QWORD PTR [rbx]
    0x26dec39: mov    rbp,QWORD PTR [rax+0x78]
    0x26dec3d: mov    rdi,r13
    0x26dec40: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dec45: mov    rdi,rbx
    0x26dec48: mov    rsi,rax
    0x26dec4b: call   rbp
    0x26dec4d: mov    rbx,rax
    0x26dec50: test   rbx,rbx
    0x26dec53: je     26df406
    0x26dec59: lea    rdi,[r13+0x60]
    0x26dec5d: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26dec62: mov    rbp,rax
    0x26dec65: test   rbp,rbp
    0x26dec68: je     26dec80
    0x26dec6a: lea    rdi,[rsp+0x20]
    0x26dec6f: mov    rsi,rbx
    0x26dec72: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dec77: mov    rax,QWORD PTR [rsp+0x20]
    0x26dec7c: mov    QWORD PTR [rbp+0x0],rax
    0x26dec80: mov    QWORD PTR [rsp+0x40],rbp
    0x26dec85: mov    QWORD PTR [rsp+0x48],rbx
    0x26dec8a: cmp    DWORD PTR [r13+0x70],0x0
    0x26dec8f: mov    QWORD PTR [rsp+0x10],r12
    0x26dec94: je     26deed8
    0x26dec9a: lea    rbx,[r13+0x50]
    0x26dec9e: mov    rdi,rbx
    0x26deca1: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26deca6: test   rax,rax
    0x26deca9: je     26dece9
    0x26decab: mov    rdi,rbx
    0x26decae: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26decb3: mov    rdi,rax
    0x26decb6: call   1f25470 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26decbb: mov    rdi,rbx
    0x26decbe: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26decc3: mov    rbx,rax
    0x26decc6: mov    esi,DWORD PTR [r13+0x70]
    0x26decca: lea    rbp,[rsp+0x20]
    0x26deccf: mov    edx,0xffffffff
    0x26decd4: xor    ecx,ecx
    0x26decd6: mov    rdi,rbp
    0x26decd9: call   1e7fe20 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26decde: mov    rdi,rbx
    0x26dece1: mov    rsi,rbp
    0x26dece4: call   1f77780 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>&&)@plt>
    0x26dece9: lea    r15,[r13+0x10]
    0x26deced: mov    rdi,r15
    0x26decf0: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26decf5: mov    r14d,0xffffffff
    0x26decfb: mov    ebp,0xffffffff
    0x26ded00: test   rax,rax
    0x26ded03: je     26ded32
    0x26ded05: mov    rdi,r15
    0x26ded08: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded0d: mov    rdi,rax
    0x26ded10: call   1e2c250 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ded15: mov    ebp,0xffffffff
    0x26ded1a: test   eax,eax
    0x26ded1c: je     26ded32
    0x26ded1e: mov    rdi,r15
    0x26ded21: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded26: xor    esi,esi
    0x26ded28: mov    rdi,rax
    0x26ded2b: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26ded30: mov    ebp,DWORD PTR [rax]
    0x26ded32: lea    rbx,[r13+0x20]
    0x26ded36: mov    rdi,rbx
    0x26ded39: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded3e: test   rax,rax
    0x26ded41: je     26ded6c
    0x26ded43: mov    rdi,rbx
    0x26ded46: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded4b: mov    rdi,rax
    0x26ded4e: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ded53: test   eax,eax
    0x26ded55: je     26ded6c
    0x26ded57: mov    rdi,rbx
    0x26ded5a: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded5f: xor    esi,esi
    0x26ded61: mov    rdi,rax
    0x26ded64: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26ded69: mov    r14d,DWORD PTR [rax]
    0x26ded6c: lea    r12,[r13+0x30]
    0x26ded70: mov    rdi,r12
    0x26ded73: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded78: mov    ecx,0xffffffff
    0x26ded7d: test   rax,rax
    0x26ded80: je     26dedaf
    0x26ded82: mov    rdi,r12
    0x26ded85: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded8a: mov    rdi,rax
    0x26ded8d: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ded92: mov    ecx,0xffffffff
    0x26ded97: test   eax,eax
    0x26ded99: je     26dedaf
    0x26ded9b: mov    rdi,r12
    0x26ded9e: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26deda3: xor    esi,esi
    0x26deda5: mov    rdi,rax
    0x26deda8: call   1f882d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dedad: mov    ecx,DWORD PTR [rax]
    0x26dedaf: mov    eax,r14d
    0x26dedb2: and    eax,ebp
    0x26dedb4: cmp    eax,0xffffffff
    0x26dedb7: jne    26dedf6
    0x26dedb9: cmp    ecx,0xffffffff
    0x26dedbc: jne    26dedf6
    0x26dedbe: mov    rdi,r15
    0x26dedc1: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dedc6: test   rax,rax
    0x26dedc9: jne    26df39a
    0x26dedcf: mov    rdi,rbx
    0x26dedd2: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dedd7: test   rax,rax
    0x26dedda: jne    26df39a
    0x26dede0: mov    rdi,r12
    0x26dede3: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dede8: test   rax,rax
    0x26dedeb: jne    26df39a
    0x26dedf1: jmp    26df21e
    0x26dedf6: mov    r12d,ecx
    0x26dedf9: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x26dedfe: mov    rdi,rax
    0x26dee01: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x26dee06: mov    r15,rax
    0x26dee09: cmp    ebp,0xffffffff
    0x26dee0c: je     26dee67
    0x26dee0e: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dee13: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dee18: sub    rsp,0x8
    0x26dee1c: mov    r8d,0x0
    0x26dee22: mov    r9d,0x0
    0x26dee28: mov    rdi,r15
    0x26dee2b: mov    rbx,QWORD PTR [rsp+0x50]
    0x26dee30: mov    rsi,rbx
    0x26dee33: mov    edx,ebp
    0x26dee35: mov    ecx,eax
    0x26dee37: push   0x0
    0x26dee39: push   0x0
    0x26dee3b: push   0x0
    0x26dee3d: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x26dee42: add    rsp,0x20
    0x26dee46: test   al,al
    0x26dee48: jne    26df39a
    0x26dee4e: mov    rax,QWORD PTR [rbx]
    0x26dee51: mov    rdi,rbx
    0x26dee54: call   QWORD PTR [rax+0x38]
    0x26dee57: mov    rdi,rax
    0x26dee5a: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26dee5f: cmp    eax,ebp
    0x26dee61: je     26df39a
    0x26dee67: cmp    r14d,0xffffffff
    0x26dee6b: mov    rbp,QWORD PTR [rsp+0x48]
    0x26dee70: je     26df2ae
    0x26dee76: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26dee7b: mov    rdi,rax
    0x26dee7e: mov    esi,r14d
    0x26dee81: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26dee86: mov    rbx,rax
    0x26dee89: mov    rdi,rbx
    0x26dee8c: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x26dee91: test   al,al
    0x26dee93: je     26df23a
    0x26dee99: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dee9e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26deea3: mov    r8d,0x0
    0x26deea9: mov    r9d,0x0
    0x26deeaf: mov    rdi,r15
    0x26deeb2: mov    rsi,rbp
    0x26deeb5: mov    edx,r14d
    0x26deeb8: mov    ecx,eax
    0x26deeba: push   0x0
    0x26deebc: push   0x0
    0x26deebe: push   0x1
    0x26deec0: push   0x0
    0x26deec2: call   1edde00 <GameCore::Map::Improvement::Builder::CanHaveWonder(GameCore::Map::Plot::Instance const*, GameCore::BuildingTypes, GameCore::PlayerTypes, bool, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x26deec7: add    rsp,0x20
    0x26deecb: test   al,al
    0x26deecd: jne    26df39a
    0x26deed3: jmp    26df2ae
    0x26deed8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26deedd: mov    rbx,rax
    0x26deee0: lea    rbp,[r13+0x30]
    0x26deee4: mov    rdi,rbp
    0x26deee7: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26deeec: test   rax,rax
    0x26deeef: je     26df0a0
    0x26deef5: mov    rdi,rbp
    0x26deef8: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26deefd: mov    rdi,rax
    0x26def00: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26def05: test   eax,eax
    0x26def07: je     26df0a0
    0x26def0d: mov    rdi,rbp
    0x26def10: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26def15: xor    esi,esi
    0x26def17: mov    rdi,rax
    0x26def1a: call   1f882d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26def1f: mov    ebp,DWORD PTR [rax]
    0x26def21: cmp    ebp,0xffffffff
    0x26def24: je     26df0a0
    0x26def2a: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26def2f: mov    rdi,rax
    0x26def32: mov    esi,ebp
    0x26def34: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26def39: mov    rdi,rax
    0x26def3c: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x26def41: mov    rbx,rax
    0x26def44: mov    rdi,rbx
    0x26def47: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x26def4c: mov    rbp,rax
    0x26def4f: mov    rdi,rbx
    0x26def52: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x26def57: mov    r15,rax
    0x26def5a: cmp    rbp,r15
    0x26def5d: je     26df406
    0x26def63: mov    eax,0xffffffff
    0x26def68: mov    DWORD PTR [rsp+0x18],0x0
    0x26def70: lea    r12,[rsp+0x20]
    0x26def75: mov    QWORD PTR [rsp+0x38],r15
    0x26def7a: nop    WORD PTR [rax+rax*1+0x0]
    0x26def80: mov    rdi,QWORD PTR [rbp+0x0]
    0x26def84: test   rdi,rdi
    0x26def87: je     26df081
    0x26def8d: mov    DWORD PTR [rsp+0xc],eax
    0x26def91: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x26def96: mov    rdi,rax
    0x26def99: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26def9e: mov    ebx,eax
    0x26defa0: mov    rdi,QWORD PTR [rsp+0x10]
    0x26defa5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26defaa: mov    rdi,rax
    0x26defad: mov    esi,ebx
    0x26defaf: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x26defb4: mov    r14d,eax
    0x26defb7: mov    eax,DWORD PTR [rsp+0xc]
    0x26defbb: cmp    eax,0xffffffff
    0x26defbe: je     26defcb
    0x26defc0: cmp    r14d,DWORD PTR [rsp+0x18]
    0x26defc5: jge    26df081
    0x26defcb: mov    rdi,QWORD PTR [rsp+0x10]
    0x26defd0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26defd5: mov    r15,rax
    0x26defd8: mov    rdi,r15
    0x26defdb: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26defe0: mov    QWORD PTR [rsp+0x20],rax
    0x26defe5: mov    rdi,r15
    0x26defe8: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26defed: mov    QWORD PTR [rsp+0x30],rax
    0x26deff2: mov    rdi,r12
    0x26deff5: lea    rsi,[rsp+0x30]
    0x26deffa: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26defff: mov    r15b,0x1
    0x26df002: test   al,al
    0x26df004: je     26df066
    0x26df006: cs nop WORD PTR [rax+rax*1+0x0]
    0x26df010: mov    rdi,r12
    0x26df013: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26df018: mov    rdi,rax
    0x26df01b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x26df020: sub    rsp,0x8
    0x26df024: mov    edx,0x1
    0x26df029: mov    ecx,0x0
    0x26df02e: xor    r8d,r8d
    0x26df031: xor    r9d,r9d
    0x26df034: mov    rdi,rax
    0x26df037: mov    esi,ebx
    0x26df039: push   0x0
    0x26df03b: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x26df040: add    rsp,0x10
    0x26df044: test   al,al
    0x26df046: jne    26df063
    0x26df048: mov    rdi,r12
    0x26df04b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26df050: mov    rdi,r12
    0x26df053: lea    rsi,[rsp+0x30]
    0x26df058: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26df05d: test   al,al
    0x26df05f: jne    26df010
    0x26df061: jmp    26df066
    0x26df063: xor    r15d,r15d
    0x26df066: test   r15b,r15b
    0x26df069: mov    eax,DWORD PTR [rsp+0xc]
    0x26df06d: cmove  eax,ebx
    0x26df070: mov    ecx,DWORD PTR [rsp+0x18]
    0x26df074: cmove  ecx,r14d
    0x26df078: mov    DWORD PTR [rsp+0x18],ecx
    0x26df07c: mov    r15,QWORD PTR [rsp+0x38]
    0x26df081: add    rbp,0x8
    0x26df085: cmp    rbp,r15
    0x26df088: jne    26def80
    0x26df08e: cmp    eax,0xffffffff
    0x26df091: je     26df406
    0x26df097: mov    DWORD PTR [r13+0x70],eax
    0x26df09b: jmp    26dec9a
    0x26df0a0: mov    rdi,rbx
    0x26df0a3: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x26df0a8: mov    rbp,rax
    0x26df0ab: mov    rdi,rbx
    0x26df0ae: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x26df0b3: mov    r14,rax
    0x26df0b6: cmp    rbp,r14
    0x26df0b9: je     26df228
    0x26df0bf: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x26df0c7: xor    eax,eax
    0x26df0c9: mov    QWORD PTR [rsp+0x18],rax
    0x26df0ce: lea    r15,[rsp+0x20]
    0x26df0d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26df0e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df0e4: call   1ece700 <GameCore::Definition::Unit::GetBuildCharges() const@plt>
    0x26df0e9: test   eax,eax
    0x26df0eb: jle    26df200
    0x26df0f1: mov    rdi,r12
    0x26df0f4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df0f9: mov    rbx,rax
    0x26df0fc: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df100: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df105: mov    rdi,rbx
    0x26df108: mov    esi,eax
    0x26df10a: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x26df10f: test   al,al
    0x26df111: je     26df200
    0x26df117: mov    rdi,r12
    0x26df11a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df11f: mov    rbx,rax
    0x26df122: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df126: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df12b: mov    rdi,rbx
    0x26df12e: mov    esi,eax
    0x26df130: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x26df135: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x26df13a: je     26df146
    0x26df13c: cmp    eax,DWORD PTR [rsp+0x18]
    0x26df140: jge    26df200
    0x26df146: mov    DWORD PTR [rsp+0x38],eax
    0x26df14a: mov    rdi,r12
    0x26df14d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26df152: mov    r12,rax
    0x26df155: mov    rdi,r12
    0x26df158: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26df15d: mov    QWORD PTR [rsp+0x20],rax
    0x26df162: mov    rdi,r12
    0x26df165: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26df16a: mov    QWORD PTR [rsp+0x30],rax
    0x26df16f: mov    rdi,r15
    0x26df172: lea    r12,[rsp+0x30]
    0x26df177: jmp    26df18b
    0x26df179: nop    DWORD PTR [rax+0x0]
    0x26df180: mov    rdi,r15
    0x26df183: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26df188: mov    rdi,r15
    0x26df18b: mov    rsi,r12
    0x26df18e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26df193: test   al,al
    0x26df195: je     26df1f1
    0x26df197: mov    rdi,r15
    0x26df19a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26df19f: mov    rdi,rax
    0x26df1a2: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x26df1a7: mov    rbx,rax
    0x26df1aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df1ae: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df1b3: sub    rsp,0x8
    0x26df1b7: mov    edx,0x1
    0x26df1bc: mov    ecx,0x0
    0x26df1c1: xor    r8d,r8d
    0x26df1c4: xor    r9d,r9d
    0x26df1c7: mov    rdi,rbx
    0x26df1ca: mov    esi,eax
    0x26df1cc: push   0x0
    0x26df1ce: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x26df1d3: add    rsp,0x10
    0x26df1d7: test   al,al
    0x26df1d9: je     26df180
    0x26df1db: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df1df: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df1e4: mov    DWORD PTR [rsp+0xc],eax
    0x26df1e8: mov    eax,DWORD PTR [rsp+0x38]
    0x26df1ec: mov    QWORD PTR [rsp+0x18],rax
    0x26df1f1: mov    r12,QWORD PTR [rsp+0x10]
    0x26df1f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26df200: add    rbp,0x8
    0x26df204: cmp    rbp,r14
    0x26df207: jne    26df0e0
    0x26df20d: mov    eax,DWORD PTR [rsp+0xc]
    0x26df211: mov    DWORD PTR [r13+0x70],eax
    0x26df215: cmp    eax,0xffffffff
    0x26df218: jne    26dec9a
    0x26df21e: mov    ebx,0x4
    0x26df223: jmp    26df40b
    0x26df228: mov    DWORD PTR [r13+0x70],0xffffffff
    0x26df230: mov    ebx,0x4
    0x26df235: jmp    26df40b
    0x26df23a: mov    rdi,rbx
    0x26df23d: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x26df242: test   rax,rax
    0x26df245: je     26df2ae
    0x26df247: mov    rdi,rbx
    0x26df24a: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x26df24f: mov    rdi,rax
    0x26df252: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x26df257: mov    ebx,eax
    0x26df259: mov    rax,QWORD PTR [rbp+0x0]
    0x26df25d: mov    rdi,rbp
    0x26df260: call   QWORD PTR [rax+0x38]
    0x26df263: mov    rdi,rax
    0x26df266: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26df26b: cmp    eax,ebx
    0x26df26d: je     26df39a
    0x26df273: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df278: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df27d: sub    rsp,0x8
    0x26df281: mov    r8d,0x0
    0x26df287: mov    r9d,0x0
    0x26df28d: mov    rdi,r15
    0x26df290: mov    rsi,rbp
    0x26df293: mov    edx,ebx
    0x26df295: mov    ecx,eax
    0x26df297: push   0x0
    0x26df299: push   0x0
    0x26df29b: push   0x0
    0x26df29d: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x26df2a2: add    rsp,0x20
    0x26df2a6: test   al,al
    0x26df2a8: jne    26df39a
    0x26df2ae: cmp    r12d,0xffffffff
    0x26df2b2: je     26df2d5
    0x26df2b4: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df2b9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df2be: xor    r8d,r8d
    0x26df2c1: mov    rdi,r15
    0x26df2c4: mov    rsi,rbp
    0x26df2c7: mov    edx,r12d
    0x26df2ca: mov    ecx,eax
    0x26df2cc: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x26df2d1: test   al,al
    0x26df2d3: jne    26df2f6
    0x26df2d5: mov    rdi,rbp
    0x26df2d8: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x26df2dd: test   al,al
    0x26df2df: je     26df3a1
    0x26df2e5: mov    rdi,rbp
    0x26df2e8: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df2ed: cmp    r12d,eax
    0x26df2f0: jne    26df3a1
    0x26df2f6: mov    rdi,rbp
    0x26df2f9: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x26df2fe: cmp    QWORD PTR [rsp+0x40],0x0
    0x26df304: je     26df39a
    0x26df30a: test   al,al
    0x26df30c: mov    ebx,0x1
    0x26df311: je     26df40b
    0x26df317: mov    BYTE PTR [rsp+0x20],0x0
    0x26df31c: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df321: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df326: mov    ebx,eax
    0x26df328: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x26df32d: mov    rcx,QWORD PTR [rsp+0x40]
    0x26df332: mov    QWORD PTR [rsp+0x58],rcx
    0x26df337: mov    DWORD PTR [rsp+0x60],ebx
    0x26df33b: mov    rbx,rax
    0x26df33e: lea    rax,[rsp+0x20]
    0x26df343: mov    QWORD PTR [rsp+0x68],rax
    0x26df348: sub    rsp,0x20
    0x26df34c: mov    rax,QWORD PTR [rsp+0x88]
    0x26df354: mov    QWORD PTR [rsp+0x10],rax
    0x26df359: movups xmm0,XMMWORD PTR [rsp+0x78]
    0x26df35e: movups XMMWORD PTR [rsp],xmm0
    0x26df362: lea    r14,[rsp+0x90]
    0x26df36a: mov    rdi,r14
    0x26df36d: call   26df480 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0, void>(GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0)>
    0x26df372: add    rsp,0x20
    0x26df376: mov    edx,0x1
    0x26df37b: mov    rdi,rbx
    0x26df37e: mov    rsi,rbp
    0x26df381: mov    rcx,r14
    0x26df384: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26df389: lea    rdi,[rsp+0x70]
    0x26df38e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26df393: mov    ebx,0x1
    0x26df398: jmp    26df40b
    0x26df39a: mov    ebx,0x1
    0x26df39f: jmp    26df40b
    0x26df3a1: mov    rdi,rbp
    0x26df3a4: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df3a9: cmp    eax,0xffffffff
    0x26df3ac: jne    26df406
    0x26df3ae: mov    rdi,rbp
    0x26df3b1: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26df3b6: cmp    eax,0xffffffff
    0x26df3b9: je     26df41f
    0x26df3bb: mov    rdi,rbp
    0x26df3be: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26df3c3: mov    DWORD PTR [r13+0x74],eax
    0x26df3c7: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df3cc: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26df3d1: test   al,al
    0x26df3d3: jne    26df406
    0x26df3d5: mov    rdi,rbp
    0x26df3d8: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26df3dd: cmp    eax,0xffffffff
    0x26df3e0: jne    26df406
    0x26df3e2: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df3e7: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x26df3ec: mov    rbx,rax
    0x26df3ef: mov    rdi,rbp
    0x26df3f2: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26df3f7: mov    rdi,rbx
    0x26df3fa: mov    esi,eax
    0x26df3fc: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x26df401: cmp    eax,0xffffffff
    0x26df404: je     26df44d
    0x26df406: mov    ebx,0x3
    0x26df40b: mov    eax,ebx
    0x26df40d: add    rsp,0xa8
    0x26df414: pop    rbx
    0x26df415: pop    r12
    0x26df417: pop    r13
    0x26df419: pop    r14
    0x26df41b: pop    r15
    0x26df41d: pop    rbp
    0x26df41e: ret
    0x26df41f: mov    rdi,rbp
    0x26df422: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26df427: cmp    eax,0xffffffff
    0x26df42a: je     26df3c7
    0x26df42c: mov    rdi,QWORD PTR [rsp+0x50]
    0x26df431: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26df436: test   rax,rax
    0x26df439: je     26df3c7
    0x26df43b: mov    rdi,QWORD PTR [rsp+0x50]
    0x26df440: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26df445: mov    BYTE PTR [rax],0x1
    0x26df448: jmp    26df3c7
    0x26df44d: mov    rdi,rbp
    0x26df450: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df455: mov    ebx,0x4
    0x26df45a: cmp    eax,0xffffffff
    0x26df45d: jne    26df40b
    0x26df45f: jmp    26df406
    0x26df461: mov    rbx,rax
    0x26df464: lea    rdi,[rsp+0x70]
    0x26df469: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26df46e: mov    rdi,rbx
    0x26df471: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26debc0";
}
// XP2 pending 0x26df4b0
const char * GameCore::AI::BehaviorTree::CheckPlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26df4b0: push   rbp
    0x26df4b1: push   r15
    0x26df4b3: push   r14
    0x26df4b5: push   rbx
    0x26df4b6: push   rax
    0x26df4b7: mov    rbx,rcx
    0x26df4ba: mov    rbp,rdi
    0x26df4bd: lea    rsi,[rip+0x71d88e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26df4c4: mov    rdi,rbx
    0x26df4c7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df4cc: mov    rdi,rbp
    0x26df4cf: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4d4: test   rax,rax
    0x26df4d7: je     26df513
    0x26df4d9: mov    rdi,rbp
    0x26df4dc: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4e1: mov    r14d,DWORD PTR [rax]
    0x26df4e4: mov    rdi,rbp
    0x26df4e7: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4ec: mov    r15d,DWORD PTR [rax+0x4]
    0x26df4f0: cmp    DWORD PTR [rbp+0x74],0xffffffff
    0x26df4f4: je     26df524
    0x26df4f6: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x26df4fb: mov    esi,DWORD PTR [rbp+0x74]
    0x26df4fe: mov    rdi,rax
    0x26df501: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x26df506: mov    rdi,rax
    0x26df509: call   1e34400 <GameCore::Definition::Feature::GetFeatureType() const@plt>
    0x26df50e: mov    r8,rax
    0x26df511: jmp    26df52b
    0x26df513: lea    rsi,[rip+0x825d9c]        # 2f052b6 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x86>
    0x26df51a: mov    rdi,rbx
    0x26df51d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df522: jmp    26df542
    0x26df524: lea    r8,[rip+0x71d3b6]        # 2dfc8e1 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x111>
    0x26df52b: lea    rsi,[rip+0x825d9c]        # 2f052ce <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x9e>
    0x26df532: xor    eax,eax
    0x26df534: mov    rdi,rbx
    0x26df537: mov    edx,r14d
    0x26df53a: mov    ecx,r15d
    0x26df53d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26df542: mov    rdi,rbx
    0x26df545: add    rsp,0x8
    0x26df549: pop    rbx
    0x26df54a: pop    r14
    0x26df54c: pop    r15
    0x26df54e: pop    rbp
    0x26df54f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26df4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ClearPlotNode
// XP2 pending 0x26df560
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ClearPlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26df560: push   rbp
    0x26df561: push   r15
    0x26df563: push   r14
    0x26df565: push   r13
    0x26df567: push   r12
    0x26df569: push   rbx
    0x26df56a: sub    rsp,0x28
    0x26df56e: mov    rbx,rdx
    0x26df571: mov    r12,rsi
    0x26df574: mov    r14,rdi
    0x26df577: lea    rdi,[r14+0x20]
    0x26df57b: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df580: mov    QWORD PTR [rsp+0x8],rax
    0x26df585: mov    DWORD PTR [r14+0x40],0xffffffff
    0x26df58d: lea    rdi,[rsp+0x10]
    0x26df592: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26df597: mov    rdi,r14
    0x26df59a: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26df59f: test   rax,rax
    0x26df5a2: je     26df5ee
    0x26df5a4: mov    rdi,r14
    0x26df5a7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26df5ac: mov    rbx,rax
    0x26df5af: mov    rdi,rbx
    0x26df5b2: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26df5b7: mov    rbp,rax
    0x26df5ba: mov    rdi,rbx
    0x26df5bd: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26df5c2: cmp    rbp,rax
    0x26df5c5: je     26df610
    0x26df5c7: lea    r13,[rsp+0x10]
    0x26df5cc: nop    DWORD PTR [rax+0x0]
    0x26df5d0: mov    rdi,r13
    0x26df5d3: mov    rsi,rbp
    0x26df5d6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26df5db: add    rbp,0xc
    0x26df5df: mov    rdi,rbx
    0x26df5e2: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26df5e7: cmp    rbp,rax
    0x26df5ea: jne    26df5d0
    0x26df5ec: jmp    26df610
    0x26df5ee: mov    rdi,r12
    0x26df5f1: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26df5f6: mov    rbp,rax
    0x26df5f9: mov    rdi,rbx
    0x26df5fc: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26df601: lea    rdx,[rsp+0x10]
    0x26df606: mov    rdi,rbp
    0x26df609: mov    esi,eax
    0x26df60b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26df610: lea    rbp,[rsp+0x10]
    0x26df615: mov    rdi,rbp
    0x26df618: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26df61d: mov    rbx,rax
    0x26df620: mov    rdi,rbp
    0x26df623: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26df628: xor    r15d,r15d
    0x26df62b: cmp    rbx,rax
    0x26df62e: je     26df735
    0x26df634: lea    r13,[rsp+0x10]
    0x26df639: nop    DWORD PTR [rax+0x0]
    0x26df640: mov    rdi,r12
    0x26df643: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df648: mov    esi,DWORD PTR [rbx]
    0x26df64a: mov    rdi,rax
    0x26df64d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26df652: mov    rbp,rax
    0x26df655: test   rbp,rbp
    0x26df658: je     26df720
    0x26df65e: mov    rdi,rbp
    0x26df661: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26df666: test   al,al
    0x26df668: jne    26df720
    0x26df66e: mov    rdi,rbp
    0x26df671: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x26df676: test   eax,eax
    0x26df678: jle    26df720
    0x26df67e: cmp    QWORD PTR [rsp+0x8],0x0
    0x26df684: je     26df75c
    0x26df68a: mov    rdi,rbp
    0x26df68d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26df692: mov    rdi,rax
    0x26df695: mov    rsi,QWORD PTR [rsp+0x8]
    0x26df69a: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26df69f: test   al,al
    0x26df6a1: jne    26df75c
    0x26df6a7: mov    rdi,rbp
    0x26df6aa: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6af: test   rax,rax
    0x26df6b2: je     26df6dd
    0x26df6b4: mov    rdi,rbp
    0x26df6b7: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6bc: mov    edx,0x1
    0x26df6c1: mov    ecx,0x1
    0x26df6c6: xor    r8d,r8d
    0x26df6c9: xor    r9d,r9d
    0x26df6cc: mov    rdi,rax
    0x26df6cf: mov    rsi,QWORD PTR [rsp+0x8]
    0x26df6d4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26df6d9: test   al,al
    0x26df6db: jne    26df75c
    0x26df6dd: mov    rdi,rbp
    0x26df6e0: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6e5: test   rax,rax
    0x26df6e8: je     26df720
    0x26df6ea: mov    rdi,rbp
    0x26df6ed: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26df6f2: mov    edx,0x1
    0x26df6f7: xor    ecx,ecx
    0x26df6f9: xor    r8d,r8d
    0x26df6fc: xor    r9d,r9d
    0x26df6ff: mov    rdi,rax
    0x26df702: mov    rsi,QWORD PTR [rsp+0x8]
    0x26df707: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26df70c: mov    cl,0x1
    0x26df70e: test   al,al
    0x26df710: jne    26df715
    0x26df712: mov    ecx,r15d
    0x26df715: mov    r15d,ecx
    0x26df718: nop    DWORD PTR [rax+rax*1+0x0]
    0x26df720: add    rbx,0x4
    0x26df724: mov    rdi,r13
    0x26df727: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26df72c: cmp    rbx,rax
    0x26df72f: jne    26df640
    0x26df735: and    r15b,0x1
    0x26df739: xor    r15b,0x3
    0x26df73d: movzx  ebx,r15b
    0x26df741: lea    rdi,[rsp+0x10]
    0x26df746: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26df74b: mov    eax,ebx
    0x26df74d: add    rsp,0x28
    0x26df751: pop    rbx
    0x26df752: pop    r12
    0x26df754: pop    r13
    0x26df756: pop    r14
    0x26df758: pop    r15
    0x26df75a: pop    rbp
    0x26df75b: ret
    0x26df75c: mov    rdi,rbp
    0x26df75f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26df764: mov    DWORD PTR [r14+0x40],eax
    0x26df768: mov    ebx,0x1
    0x26df76d: jmp    26df741
    0x26df76f: jmp    26df779
    0x26df771: jmp    26df779
    0x26df773: jmp    26df779
    0x26df775: jmp    26df779
    0x26df777: jmp    26df779
    0x26df779: mov    rbx,rax
    0x26df77c: lea    rdi,[rsp+0x10]
    0x26df781: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26df786: mov    rdi,rbx
    0x26df789: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26df560";
}
// XP2 pending 0x26df790
const char * GameCore::AI::BehaviorTree::ClearPlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26df790: push   r14
    0x26df792: push   rbx
    0x26df793: push   rax
    0x26df794: mov    rbx,rcx
    0x26df797: mov    r14,rdi
    0x26df79a: lea    rsi,[rip+0x71d5b1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26df7a1: mov    rdi,rbx
    0x26df7a4: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df7a9: mov    edx,DWORD PTR [r14+0x40]
    0x26df7ad: lea    rsi,[rip+0x825b29]        # 2f052dd <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xad>
    0x26df7b4: xor    eax,eax
    0x26df7b6: mov    rdi,rbx
    0x26df7b9: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26df7be: mov    rdi,rbx
    0x26df7c1: add    rsp,0x8
    0x26df7c5: pop    rbx
    0x26df7c6: pop    r14
    0x26df7c8: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26df790";
}
// XP2 pending 0x26df7d0
void GameCore::AI::BehaviorTree::ClearPlotNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26df7d0: push   r15
    0x26df7d2: push   r14
    0x26df7d4: push   r13
    0x26df7d6: push   r12
    0x26df7d8: push   rbx
    0x26df7d9: sub    rsp,0x20
    0x26df7dd: mov    rbx,rcx
    0x26df7e0: mov    r14,rdi
    0x26df7e3: mov    rdi,rbx
    0x26df7e6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df7eb: mov    esi,DWORD PTR [r14+0x40]
    0x26df7ef: mov    rdi,rax
    0x26df7f2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26df7f7: mov    r12,rax
    0x26df7fa: mov    rdi,rbx
    0x26df7fd: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26df802: test   r12,r12
    0x26df805: je     26df905
    0x26df80b: test   al,al
    0x26df80d: jne    26df905
    0x26df813: mov    rdi,r12
    0x26df816: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26df81b: test   al,al
    0x26df81d: jne    26df905
    0x26df823: mov    rdi,r12
    0x26df826: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26df82b: mov    rdi,rax
    0x26df82e: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df833: cmp    eax,0xffffffff
    0x26df836: je     26df862
    0x26df838: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26df83d: mov    rbx,rax
    0x26df840: mov    rax,QWORD PTR [rbx]
    0x26df843: mov    r13,QWORD PTR [rax+0x68]
    0x26df847: mov    r15,rsp
    0x26df84a: mov    rdi,r15
    0x26df84d: call   1f3e280 <GameCore::Unit::Operations::RemoveImprovement::MakeRequest()@plt>
    0x26df852: xor    ecx,ecx
    0x26df854: mov    rdi,rbx
    0x26df857: mov    rsi,r12
    0x26df85a: mov    rdx,r15
    0x26df85d: call   r13
    0x26df860: jmp    26df8d2
    0x26df862: lea    r15,[r14+0x30]
    0x26df866: mov    rdi,r15
    0x26df869: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df86e: test   rax,rax
    0x26df871: je     26df8aa
    0x26df873: mov    rdi,r15
    0x26df876: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df87b: cmp    BYTE PTR [rax],0x0
    0x26df87e: je     26df8aa
    0x26df880: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26df885: mov    rbx,rax
    0x26df888: mov    rax,QWORD PTR [rbx]
    0x26df88b: mov    r13,QWORD PTR [rax+0x68]
    0x26df88f: mov    r15,rsp
    0x26df892: mov    rdi,r15
    0x26df895: call   1ea3bd0 <GameCore::Unit::Operations::HarvestResource::MakeRequest()@plt>
    0x26df89a: xor    ecx,ecx
    0x26df89c: mov    rdi,rbx
    0x26df89f: mov    rsi,r12
    0x26df8a2: mov    rdx,r15
    0x26df8a5: call   r13
    0x26df8a8: jmp    26df8d2
    0x26df8aa: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26df8af: mov    rbx,rax
    0x26df8b2: mov    rax,QWORD PTR [rbx]
    0x26df8b5: mov    r13,QWORD PTR [rax+0x68]
    0x26df8b9: mov    r15,rsp
    0x26df8bc: mov    rdi,r15
    0x26df8bf: call   1f26c10 <GameCore::Unit::Operations::RemoveFeature::MakeRequest()@plt>
    0x26df8c4: xor    ecx,ecx
    0x26df8c6: mov    rdi,rbx
    0x26df8c9: mov    rsi,r12
    0x26df8cc: mov    rdx,r15
    0x26df8cf: call   r13
    0x26df8d2: mov    rdi,rsp
    0x26df8d5: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26df8da: add    r14,0x10
    0x26df8de: mov    rdi,r14
    0x26df8e1: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df8e6: test   rax,rax
    0x26df8e9: je     26df905
    0x26df8eb: mov    rdi,r14
    0x26df8ee: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26df8f3: cmp    BYTE PTR [rax],0x0
    0x26df8f6: je     26df905
    0x26df8f8: mov    esi,0xffffffff
    0x26df8fd: mov    rdi,r12
    0x26df900: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26df905: add    rsp,0x20
    0x26df909: pop    rbx
    0x26df90a: pop    r12
    0x26df90c: pop    r13
    0x26df90e: pop    r14
    0x26df910: pop    r15
    0x26df912: ret
    0x26df913: jmp    26df917
    0x26df915: jmp    26df917
    0x26df917: mov    rbx,rax
    0x26df91a: mov    rdi,rsp
    0x26df91d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26df922: mov    rdi,rbx
    0x26df925: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26df7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::PurchasePlotNode
// XP2 pending 0x26df930
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::PurchasePlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26df930: push   rbp
    0x26df931: push   r15
    0x26df933: push   r14
    0x26df935: push   r13
    0x26df937: push   r12
    0x26df939: push   rbx
    0x26df93a: sub    rsp,0x18
    0x26df93e: mov    r12,rdx
    0x26df941: mov    r14,rsi
    0x26df944: mov    r15,rdi
    0x26df947: mov    BYTE PTR [r15+0x34],0x0
    0x26df94c: lea    rbx,[r15+0x10]
    0x26df950: mov    rdi,rbx
    0x26df953: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df958: test   rax,rax
    0x26df95b: je     26dfa0a
    0x26df961: mov    rdi,rbx
    0x26df964: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df969: mov    rdi,rax
    0x26df96c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26df971: mov    ecx,eax
    0x26df973: mov    eax,0x1
    0x26df978: test   cl,cl
    0x26df97a: je     26dfa0f
    0x26df980: mov    edx,DWORD PTR [r15+0x30]
    0x26df984: test   edx,edx
    0x26df986: je     26df9b6
    0x26df988: lea    r13,[rsp+0x8]
    0x26df98d: mov    rdi,r13
    0x26df990: mov    rsi,r12
    0x26df993: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26df998: xor    esi,esi
    0x26df99a: mov    rdi,r13
    0x26df99d: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26df9a2: mov    ebp,eax
    0x26df9a4: mov    rdi,r13
    0x26df9a7: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26df9ac: mov    eax,0x2
    0x26df9b1: test   bpl,bpl
    0x26df9b4: jne    26dfa0f
    0x26df9b6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26df9bb: mov    rbp,rax
    0x26df9be: mov    rax,QWORD PTR [rbp+0x0]
    0x26df9c2: mov    r12,QWORD PTR [rax+0x78]
    0x26df9c6: mov    rdi,rbx
    0x26df9c9: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26df9ce: mov    rdi,rbp
    0x26df9d1: mov    rsi,rax
    0x26df9d4: call   r12
    0x26df9d7: mov    rdi,rax
    0x26df9da: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26df9df: mov    ebx,eax
    0x26df9e1: mov    rdi,r14
    0x26df9e4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df9e9: mov    ecx,eax
    0x26df9eb: mov    eax,0x1
    0x26df9f0: cmp    ebx,ecx
    0x26df9f2: je     26dfa0f
    0x26df9f4: mov    eax,0x3
    0x26df9f9: cmp    ebx,0xffffffff
    0x26df9fc: jne    26dfa0f
    0x26df9fe: mov    BYTE PTR [r15+0x34],0x1
    0x26dfa03: mov    eax,0x2
    0x26dfa08: jmp    26dfa0f
    0x26dfa0a: mov    eax,0x4
    0x26dfa0f: add    rsp,0x18
    0x26dfa13: pop    rbx
    0x26dfa14: pop    r12
    0x26dfa16: pop    r13
    0x26dfa18: pop    r14
    0x26dfa1a: pop    r15
    0x26dfa1c: pop    rbp
    0x26dfa1d: ret
    */
    throw "TODO: reconstruct 0x26df930";
}
// XP2 pending 0x26dfa20
const char * GameCore::AI::BehaviorTree::PurchasePlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dfa20: push   r15
    0x26dfa22: push   r14
    0x26dfa24: push   rbx
    0x26dfa25: sub    rsp,0x10
    0x26dfa29: mov    r14,rcx
    0x26dfa2c: mov    rbx,rdi
    0x26dfa2f: or     esi,0x1
    0x26dfa32: cmp    esi,0x5
    0x26dfa35: jne    26dfa43
    0x26dfa37: lea    rbx,[rip+0x71d314]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dfa3e: jmp    26dfb37
    0x26dfa43: mov    eax,DWORD PTR [rbx+0x30]
    0x26dfa46: mov    r15,rsp
    0x26dfa49: mov    rdi,r15
    0x26dfa4c: mov    rsi,rdx
    0x26dfa4f: mov    edx,eax
    0x26dfa51: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26dfa56: mov    rdi,r15
    0x26dfa59: call   1f9cae0 <GameCore::AI::Control::PurchasePlotContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>() const@plt>
    0x26dfa5e: mov    r15,rax
    0x26dfa61: mov    rdi,rsp
    0x26dfa64: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfa69: test   r15,r15
    0x26dfa6c: je     26dfac1
    0x26dfa6e: mov    edi,DWORD PTR [rbx+0x38]
    0x26dfa71: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26dfa76: add    rbx,0x10
    0x26dfa7a: mov    rdi,rbx
    0x26dfa7d: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26dfa82: mov    edx,DWORD PTR [rax]
    0x26dfa84: mov    ecx,DWORD PTR [rax+0x4]
    0x26dfa87: lea    rsi,[rip+0x825874]        # 2f05302 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xd2>
    0x26dfa8e: xor    eax,eax
    0x26dfa90: mov    rdi,r14
    0x26dfa93: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dfa98: mov    rdi,r15
    0x26dfa9b: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26dfaa0: add    eax,0xfffffffe
    0x26dfaa3: cmp    eax,0x5
    0x26dfaa6: ja     26dfae5
    0x26dfaa8: lea    rcx,[rip+0x825681]        # 2f05130 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x270>
    0x26dfaaf: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26dfab3: add    rax,rcx
    0x26dfab6: jmp    rax
    0x26dfab8: lea    rsi,[rip+0x825019]        # 2f04ad8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x598>
    0x26dfabf: jmp    26dfaec
    0x26dfac1: lea    rbx,[rip+0x825826]        # 2f052ee <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xbe>
    0x26dfac8: jmp    26dfb37
    0x26dfaca: lea    rsi,[rip+0x825013]        # 2f04ae4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a4>
    0x26dfad1: jmp    26dfaec
    0x26dfad3: lea    rsi,[rip+0x825015]        # 2f04aef <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5af>
    0x26dfada: jmp    26dfaec
    0x26dfadc: lea    rsi,[rip+0x825017]        # 2f04afa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ba>
    0x26dfae3: jmp    26dfaec
    0x26dfae5: lea    rsi,[rip+0x825015]        # 2f04b01 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5c1>
    0x26dfaec: mov    rdi,r14
    0x26dfaef: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dfaf4: mov    rdi,rsp
    0x26dfaf7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dfafc: mov    rdi,r15
    0x26dfaff: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dfb04: mov    ecx,eax
    0x26dfb06: lea    rsi,[rip+0x825806]        # 2f05313 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xe3>
    0x26dfb0d: mov    rdi,rsp
    0x26dfb10: xor    eax,eax
    0x26dfb12: mov    edx,ecx
    0x26dfb14: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dfb19: mov    rsi,rsp
    0x26dfb1c: mov    rdi,r14
    0x26dfb1f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dfb24: mov    rdi,r14
    0x26dfb27: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dfb2c: mov    rbx,rax
    0x26dfb2f: mov    rdi,rsp
    0x26dfb32: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dfb37: mov    rax,rbx
    0x26dfb3a: add    rsp,0x10
    0x26dfb3e: pop    rbx
    0x26dfb3f: pop    r14
    0x26dfb41: pop    r15
    0x26dfb43: ret
    0x26dfb44: mov    rbx,rax
    0x26dfb47: mov    rdi,rsp
    0x26dfb4a: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfb4f: mov    rdi,rbx
    0x26dfb52: call   1f76d40 <_Unwind_Resume@plt>
    0x26dfb57: mov    rbx,rax
    0x26dfb5a: mov    rdi,rsp
    0x26dfb5d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dfb62: mov    rdi,rbx
    0x26dfb65: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dfa20";
}
// XP2 pending 0x26dfb70
void GameCore::AI::BehaviorTree::PurchasePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26dfb70: push   rbp
    0x26dfb71: push   r15
    0x26dfb73: push   r14
    0x26dfb75: push   r13
    0x26dfb77: push   r12
    0x26dfb79: push   rbx
    0x26dfb7a: sub    rsp,0x28
    0x26dfb7e: mov    rbx,rcx
    0x26dfb81: mov    r14,rsi
    0x26dfb84: mov    r15,rdi
    0x26dfb87: mov    rdi,rbx
    0x26dfb8a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dfb8f: test   al,al
    0x26dfb91: jne    26dfcdc
    0x26dfb97: cmp    BYTE PTR [r15+0x34],0x0
    0x26dfb9c: je     26dfcdc
    0x26dfba2: mov    edx,DWORD PTR [r15+0x30]
    0x26dfba6: mov    rbp,rsp
    0x26dfba9: mov    rdi,rbp
    0x26dfbac: mov    rsi,r14
    0x26dfbaf: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dfbb4: mov    rdi,rbp
    0x26dfbb7: call   1f9e670 <GameCore::AI::Control::PurchasePlotContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>()@plt>
    0x26dfbbc: mov    rbp,rax
    0x26dfbbf: mov    rdi,rsp
    0x26dfbc2: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfbc7: test   rbp,rbp
    0x26dfbca: jne    26dfcdc
    0x26dfbd0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26dfbd5: mov    rdi,rax
    0x26dfbd8: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26dfbdd: mov    rdi,rax
    0x26dfbe0: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26dfbe5: mov    rbp,rsp
    0x26dfbe8: mov    edx,0x3
    0x26dfbed: mov    rdi,rbp
    0x26dfbf0: mov    rsi,rax
    0x26dfbf3: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26dfbf8: mov    rdi,rbp
    0x26dfbfb: call   1f9e670 <GameCore::AI::Control::PurchasePlotContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::PurchasePlotContract>()@plt>
    0x26dfc00: mov    r12,rax
    0x26dfc03: test   r12,r12
    0x26dfc06: je     26dfcd4
    0x26dfc0c: mov    rdi,r14
    0x26dfc0f: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26dfc14: mov    DWORD PTR [rsp+0x14],eax
    0x26dfc18: lea    rdi,[r15+0x10]
    0x26dfc1c: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfc21: mov    rbp,rax
    0x26dfc24: mov    rdi,rbx
    0x26dfc27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dfc2c: mov    r13d,eax
    0x26dfc2f: mov    rdi,r14
    0x26dfc32: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dfc37: lea    rdi,[rsp+0x18]
    0x26dfc3c: mov    rsi,r12
    0x26dfc3f: mov    rdx,rbp
    0x26dfc42: mov    ecx,r13d
    0x26dfc45: mov    r8d,eax
    0x26dfc48: mov    r9d,DWORD PTR [rsp+0x14]
    0x26dfc4d: call   1ea5700 <GameCore::AI::Control::PurchasePlotContract::Initialize(GameCore::PlotCoord const&, GameCore::PlayerTypes, unsigned int, int)@plt>
    0x26dfc52: mov    rdi,rsp
    0x26dfc55: lea    rsi,[rsp+0x18]
    0x26dfc5a: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26dfc5f: lea    rdi,[rsp+0x18]
    0x26dfc64: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfc69: mov    rdi,rbx
    0x26dfc6c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dfc71: mov    DWORD PTR [r15+0x38],eax
    0x26dfc75: mov    rdi,rbx
    0x26dfc78: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26dfc7d: mov    rsi,rsp
    0x26dfc80: mov    rdi,rax
    0x26dfc83: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26dfc88: mov    rsi,rsp
    0x26dfc8b: mov    rdi,r14
    0x26dfc8e: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26dfc93: mov    rdi,rsp
    0x26dfc96: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dfc9b: mov    rdi,rax
    0x26dfc9e: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dfca3: mov    DWORD PTR [r15+0x30],eax
    0x26dfca7: add    r15,0x20
    0x26dfcab: mov    rdi,r15
    0x26dfcae: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dfcb3: test   rax,rax
    0x26dfcb6: je     26dfcd4
    0x26dfcb8: mov    rdi,rsp
    0x26dfcbb: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dfcc0: mov    rdi,rax
    0x26dfcc3: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dfcc8: mov    ebx,eax
    0x26dfcca: mov    rdi,r15
    0x26dfccd: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dfcd2: mov    DWORD PTR [rax],ebx
    0x26dfcd4: mov    rdi,rsp
    0x26dfcd7: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfcdc: add    rsp,0x28
    0x26dfce0: pop    rbx
    0x26dfce1: pop    r12
    0x26dfce3: pop    r13
    0x26dfce5: pop    r14
    0x26dfce7: pop    r15
    0x26dfce9: pop    rbp
    0x26dfcea: ret
    0x26dfceb: mov    rbx,rax
    0x26dfcee: lea    rdi,[rsp+0x18]
    0x26dfcf3: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfcf8: jmp    26dfd03
    0x26dfcfa: jmp    26dfd00
    0x26dfcfc: jmp    26dfd00
    0x26dfcfe: jmp    26dfd00
    0x26dfd00: mov    rbx,rax
    0x26dfd03: mov    rdi,rsp
    0x26dfd06: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dfd0b: mov    rdi,rbx
    0x26dfd0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dfb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ReservePlotNode
// XP2 pending 0x26dfd20
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ReservePlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dfd20: push   rbp
    0x26dfd21: push   r15
    0x26dfd23: push   r14
    0x26dfd25: push   r13
    0x26dfd27: push   r12
    0x26dfd29: push   rbx
    0x26dfd2a: sub    rsp,0x38
    0x26dfd2e: mov    r14,r8
    0x26dfd31: mov    r12,rcx
    0x26dfd34: mov    rbx,rdi
    0x26dfd37: mov    rdi,r12
    0x26dfd3a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dfd3f: mov    r13d,0x1
    0x26dfd45: test   al,al
    0x26dfd47: jne    26dfff7
    0x26dfd4d: lea    r15,[rbx+0x30]
    0x26dfd51: mov    rdi,r15
    0x26dfd54: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26dfd59: mov    DWORD PTR [rsp+0x8],0x0
    0x26dfd61: mov    ecx,0x0
    0x26dfd66: test   rax,rax
    0x26dfd69: je     26dfd85
    0x26dfd6b: mov    rdi,r15
    0x26dfd6e: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26dfd73: mov    rdi,rax
    0x26dfd76: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dfd7b: mov    rdi,rax
    0x26dfd7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26dfd83: mov    ecx,eax
    0x26dfd85: mov    DWORD PTR [rsp+0xc],ecx
    0x26dfd89: lea    rbp,[rbx+0x20]
    0x26dfd8d: mov    rdi,rbp
    0x26dfd90: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfd95: test   rax,rax
    0x26dfd98: je     26dfda8
    0x26dfd9a: mov    rdi,rbp
    0x26dfd9d: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfda2: mov    eax,DWORD PTR [rax]
    0x26dfda4: mov    DWORD PTR [rsp+0x8],eax
    0x26dfda8: mov    eax,DWORD PTR [rbx+0x40]
    0x26dfdab: add    eax,0x1
    0x26dfdae: cmp    eax,0x2
    0x26dfdb1: jae    26dfe56
    0x26dfdb7: mov    rdi,rbx
    0x26dfdba: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfdbf: test   rax,rax
    0x26dfdc2: je     26dfff7
    0x26dfdc8: mov    rdi,rbx
    0x26dfdcb: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfdd0: mov    rdi,rax
    0x26dfdd3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26dfdd8: test   al,al
    0x26dfdda: je     26dfff7
    0x26dfde0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26dfde5: mov    rbp,rax
    0x26dfde8: mov    rax,QWORD PTR [rbp+0x0]
    0x26dfdec: mov    r15,QWORD PTR [rax+0x78]
    0x26dfdf0: mov    rdi,rbx
    0x26dfdf3: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dfdf8: mov    rdi,rbp
    0x26dfdfb: mov    rsi,rax
    0x26dfdfe: call   r15
    0x26dfe01: mov    r15,rax
    0x26dfe04: test   r15,r15
    0x26dfe07: je     26dfff1
    0x26dfe0d: lea    r13,[rbx+0x10]
    0x26dfe11: mov    rdi,r13
    0x26dfe14: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfe19: test   rax,rax
    0x26dfe1c: je     26dfea5
    0x26dfe22: mov    rdi,r12
    0x26dfe25: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dfe2a: mov    rbp,rax
    0x26dfe2d: mov    rdi,r13
    0x26dfe30: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfe35: mov    esi,DWORD PTR [rax]
    0x26dfe37: mov    rdi,rbp
    0x26dfe3a: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dfe3f: test   rax,rax
    0x26dfe42: je     26dfea5
    0x26dfe44: mov    rdi,r13
    0x26dfe47: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dfe4c: mov    eax,DWORD PTR [rax]
    0x26dfe4e: mov    DWORD PTR [rbx+0x40],eax
    0x26dfe51: jmp    26dff25
    0x26dfe56: cmp    DWORD PTR [rbx+0x44],0x0
    0x26dfe5a: js     26dfdb7
    0x26dfe60: mov    rdi,r12
    0x26dfe63: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dfe68: mov    esi,DWORD PTR [rbx+0x40]
    0x26dfe6b: mov    rdi,rax
    0x26dfe6e: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dfe73: test   rax,rax
    0x26dfe76: je     26dfff1
    0x26dfe7c: mov    rdi,rax
    0x26dfe7f: call   1e79070 <GameCore::City::Instance::EditCityBuildAI()@plt>
    0x26dfe84: mov    rbp,rax
    0x26dfe87: mov    r15d,DWORD PTR [rbx+0x44]
    0x26dfe8b: mov    rdi,r14
    0x26dfe8e: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dfe93: mov    rdi,rbp
    0x26dfe96: mov    esi,r15d
    0x26dfe99: mov    edx,eax
    0x26dfe9b: call   1f357d0 <GameCore::AI::CityBuild::ReleaseReservation(int, unsigned int)@plt>
    0x26dfea0: jmp    26dfdb7
    0x26dfea5: lea    rdi,[rsp+0x10]
    0x26dfeaa: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26dfeaf: mov    rdi,r12
    0x26dfeb2: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26dfeb7: mov    r13,rax
    0x26dfeba: mov    rdi,r14
    0x26dfebd: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dfec2: lea    rdx,[rsp+0x10]
    0x26dfec7: mov    rdi,r13
    0x26dfeca: mov    esi,eax
    0x26dfecc: call   1fad720 <GameCore::AI::Control::Manager::GetMyCities(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26dfed1: lea    rdi,[rsp+0x10]
    0x26dfed6: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dfedb: test   eax,eax
    0x26dfedd: je     26dfeef
    0x26dfedf: lea    rdi,[rsp+0x10]
    0x26dfee4: xor    esi,esi
    0x26dfee6: call   1f6e600 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x26dfeeb: mov    eax,DWORD PTR [rax]
    0x26dfeed: jmp    26dff18
    0x26dfeef: mov    rax,QWORD PTR [r15]
    0x26dfef2: mov    rdi,r15
    0x26dfef5: call   QWORD PTR [rax+0x38]
    0x26dfef8: lea    rdi,[rsp+0x30]
    0x26dfefd: mov    rsi,rax
    0x26dff00: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26dff05: lea    rdi,[rsp+0x30]
    0x26dff0a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26dff0f: cmp    eax,0xffffffff
    0x26dff12: je     26dffe7
    0x26dff18: mov    DWORD PTR [rbx+0x40],eax
    0x26dff1b: lea    rdi,[rsp+0x10]
    0x26dff20: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dff25: mov    rax,QWORD PTR [r15]
    0x26dff28: mov    rdi,r15
    0x26dff2b: call   QWORD PTR [rax+0x38]
    0x26dff2e: lea    rbp,[rsp+0x10]
    0x26dff33: mov    rdi,rbp
    0x26dff36: mov    rsi,rax
    0x26dff39: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26dff3e: mov    rdi,rbp
    0x26dff41: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x26dff46: mov    ebp,eax
    0x26dff48: mov    rdi,r12
    0x26dff4b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dff50: mov    r13d,0x4
    0x26dff56: cmp    ebp,eax
    0x26dff58: jne    26dfff7
    0x26dff5e: mov    rdi,r12
    0x26dff61: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dff66: test   al,al
    0x26dff68: jne    26dfff1
    0x26dff6e: mov    rdi,r12
    0x26dff71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dff76: mov    esi,DWORD PTR [rbx+0x40]
    0x26dff79: mov    rdi,rax
    0x26dff7c: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dff81: test   rax,rax
    0x26dff84: je     26dfff1
    0x26dff86: mov    rdi,rax
    0x26dff89: call   1e79070 <GameCore::City::Instance::EditCityBuildAI()@plt>
    0x26dff8e: mov    r12,rax
    0x26dff91: mov    rsi,r15
    0x26dff94: lea    r15,[rsp+0x10]
    0x26dff99: mov    rdi,r15
    0x26dff9c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dffa1: mov    rdi,r14
    0x26dffa4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dffa9: mov    ebp,eax
    0x26dffab: lea    r14,[rsp+0x28]
    0x26dffb0: mov    rdi,r14
    0x26dffb3: mov    esi,DWORD PTR [rsp+0x8]
    0x26dffb7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26dffbc: mov    rdi,r12
    0x26dffbf: mov    rsi,r15
    0x26dffc2: mov    edx,ebp
    0x26dffc4: mov    rcx,r14
    0x26dffc7: mov    r8d,DWORD PTR [rsp+0xc]
    0x26dffcc: call   1f70400 <GameCore::AI::CityBuild::TryReservePlot(GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, unsigned int)@plt>
    0x26dffd1: mov    r13d,eax
    0x26dffd4: mov    DWORD PTR [rbx+0x44],r13d
    0x26dffd8: test   r13d,r13d
    0x26dffdb: js     26dfff1
    0x26dffdd: shr    r13d,0x1e
    0x26dffe1: or     r13d,0x1
    0x26dffe5: jmp    26dfff7
    0x26dffe7: lea    rdi,[rsp+0x10]
    0x26dffec: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dfff1: mov    r13d,0x3
    0x26dfff7: mov    eax,r13d
    0x26dfffa: add    rsp,0x38
    0x26dfffe: pop    rbx
    0x26dffff: pop    r12
    0x26e0001: pop    r13
    0x26e0003: pop    r14
    0x26e0005: pop    r15
    0x26e0007: pop    rbp
    0x26e0008: ret
    0x26e0009: jmp    26e000b
    0x26e000b: mov    rbx,rax
    0x26e000e: lea    rdi,[rsp+0x10]
    0x26e0013: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e0018: mov    rdi,rbx
    0x26e001b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dfd20";
}
// XP2 pending 0x26e0020
const char * GameCore::AI::BehaviorTree::ReservePlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e0020: push   rbp
    0x26e0021: push   r15
    0x26e0023: push   r14
    0x26e0025: push   rbx
    0x26e0026: push   rax
    0x26e0027: mov    rbx,rcx
    0x26e002a: mov    r15d,esi
    0x26e002d: mov    rbp,rdi
    0x26e0030: lea    rsi,[rip+0x71cd1b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26e0037: mov    rdi,rbx
    0x26e003a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26e003f: mov    rdi,rbp
    0x26e0042: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e0047: test   rax,rax
    0x26e004a: je     26e0071
    0x26e004c: mov    rdi,rbp
    0x26e004f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e0054: mov    r14d,DWORD PTR [rax]
    0x26e0057: mov    rdi,rbp
    0x26e005a: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26e005f: mov    ecx,DWORD PTR [rax+0x4]
    0x26e0062: cmp    r15d,0x3
    0x26e0066: jne    26e0082
    0x26e0068: lea    rsi,[rip+0x8252db]        # 2f0534a <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x11a>
    0x26e006f: jmp    26e0089
    0x26e0071: lea    rsi,[rip+0x8252a3]        # 2f0531b <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0xeb>
    0x26e0078: mov    rdi,rbx
    0x26e007b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26e0080: jmp    26e0096
    0x26e0082: lea    rsi,[rip+0x8252ac]        # 2f05335 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x105>
    0x26e0089: xor    eax,eax
    0x26e008b: mov    rdi,rbx
    0x26e008e: mov    edx,r14d
    0x26e0091: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26e0096: mov    rdi,rbx
    0x26e0099: add    rsp,0x8
    0x26e009d: pop    rbx
    0x26e009e: pop    r14
    0x26e00a0: pop    r15
    0x26e00a2: pop    rbp
    0x26e00a3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26e0020";
}
// XP2 pending 0x26e00b0
void GameCore::AI::BehaviorTree::ReservePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26e00b0: ret
    */
    throw "TODO: reconstruct 0x26e00b0";
}
#endif // XP2 scaffold
