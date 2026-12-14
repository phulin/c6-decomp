
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildFromCityNode
// XP2 pending 0x26dccd0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BuildFromCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dccd0: push   rbp
    0x26dccd1: push   r15
    0x26dccd3: push   r14
    0x26dccd5: push   r13
    0x26dccd7: push   r12
    0x26dccd9: push   rbx
    0x26dccda: sub    rsp,0x48
    0x26dccde: mov    r14,rdx
    0x26dcce1: mov    r13,rsi
    0x26dcce4: mov    r15,rdi
    0x26dcce7: call   1f05740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dccec: mov    r12,rax
    0x26dccef: lea    rdi,[r15+0x10]
    0x26dccf3: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dccf8: mov    rbx,rax
    0x26dccfb: lea    rdi,[r15+0x60]
    0x26dccff: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dcd04: mov    BYTE PTR [r15+0x98],0x0
    0x26dcd0c: test   r12,r12
    0x26dcd0f: jne    26dcd24
    0x26dcd11: test   rbx,rbx
    0x26dcd14: jne    26dcd24
    0x26dcd16: mov    ecx,0x4
    0x26dcd1b: test   rax,rax
    0x26dcd1e: je     26dd078
    0x26dcd24: lea    rbp,[r15+0x40]
    0x26dcd28: mov    rdi,rbp
    0x26dcd2b: mov    QWORD PTR [rsp+0x8],rax
    0x26dcd30: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dcd35: test   rax,rax
    0x26dcd38: je     26dcd98
    0x26dcd3a: mov    rdi,rbp
    0x26dcd3d: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dcd42: mov    edx,DWORD PTR [rax]
    0x26dcd44: lea    rbp,[rsp+0x38]
    0x26dcd49: mov    rdi,rbp
    0x26dcd4c: mov    rsi,r14
    0x26dcd4f: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dcd54: xor    esi,esi
    0x26dcd56: mov    rdi,rbp
    0x26dcd59: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dcd5e: mov    rbp,r15
    0x26dcd61: mov    r15,r13
    0x26dcd64: mov    r13d,eax
    0x26dcd67: lea    rdi,[rsp+0x38]
    0x26dcd6c: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dcd71: mov    ecx,0x2
    0x26dcd76: test   r13b,r13b
    0x26dcd79: mov    r13,r15
    0x26dcd7c: mov    r15,rbp
    0x26dcd7f: jne    26dd078
    0x26dcd85: mov    ecx,0x3
    0x26dcd8a: cmp    DWORD PTR [r15+0x90],0x0
    0x26dcd92: jne    26dd078
    0x26dcd98: lea    rdi,[rsp+0x20]
    0x26dcd9d: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26dcda2: mov    rdi,r13
    0x26dcda5: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26dcdaa: mov    rbp,rax
    0x26dcdad: mov    rdi,r14
    0x26dcdb0: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dcdb5: lea    rdx,[rsp+0x20]
    0x26dcdba: mov    rdi,rbp
    0x26dcdbd: mov    esi,eax
    0x26dcdbf: call   1fad720 <GameCore::AI::Control::Manager::GetMyCities(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26dcdc4: lea    rdi,[rsp+0x20]
    0x26dcdc9: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcdce: test   eax,eax
    0x26dcdd0: je     26dcdf4
    0x26dcdd2: lea    rdi,[rsp+0x20]
    0x26dcdd7: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcddc: mov    ecx,0xffffffff
    0x26dcde1: cmp    eax,0x2
    0x26dcde4: jb     26dce16
    0x26dcde6: lea    rdi,[rsp+0x20]
    0x26dcdeb: xor    esi,esi
    0x26dcded: call   1f6e600 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x26dcdf2: jmp    26dce0d
    0x26dcdf4: lea    rbp,[r15+0x20]
    0x26dcdf8: mov    rdi,rbp
    0x26dcdfb: call   1f132f0 <GameCore::AI::BehaviorTree::SharedData<unsigned int const>::Get()@plt>
    0x26dce00: test   rax,rax
    0x26dce03: je     26dce11
    0x26dce05: mov    rdi,rbp
    0x26dce08: call   1f132f0 <GameCore::AI::BehaviorTree::SharedData<unsigned int const>::Get()@plt>
    0x26dce0d: mov    ecx,DWORD PTR [rax]
    0x26dce0f: jmp    26dce16
    0x26dce11: mov    ecx,0xffffffff
    0x26dce16: mov    rbp,rbx
    0x26dce19: xor    r14d,r14d
    0x26dce1c: mov    DWORD PTR [rsp+0x1c],ecx
    0x26dce20: mov    DWORD PTR [r15+0x94],ecx
    0x26dce27: mov    ebx,0xffffffff
    0x26dce2c: test   r12,r12
    0x26dce2f: je     26dce65
    0x26dce31: mov    rdi,r12
    0x26dce34: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dce39: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x26dce41: test   eax,eax
    0x26dce43: je     26dce6d
    0x26dce45: xor    esi,esi
    0x26dce47: mov    rdi,r12
    0x26dce4a: call   1e3cfc0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dce4f: mov    eax,DWORD PTR [rax]
    0x26dce51: mov    DWORD PTR [rsp+0x18],eax
    0x26dce55: xor    esi,esi
    0x26dce57: mov    rdi,r12
    0x26dce5a: call   1e3cfc0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dce5f: mov    r14d,DWORD PTR [rax+0x4]
    0x26dce63: jmp    26dce6d
    0x26dce65: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x26dce6d: mov    r12,rbp
    0x26dce70: test   r12,r12
    0x26dce73: mov    QWORD PTR [rsp+0x10],r13
    0x26dce78: je     26dceb0
    0x26dce7a: mov    rdi,r12
    0x26dce7d: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dce82: test   eax,eax
    0x26dce84: je     26dceb0
    0x26dce86: xor    esi,esi
    0x26dce88: mov    rdi,r12
    0x26dce8b: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dce90: mov    ebx,DWORD PTR [rax]
    0x26dce92: xor    esi,esi
    0x26dce94: mov    rdi,r12
    0x26dce97: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dce9c: cmp    r14d,DWORD PTR [rax+0x4]
    0x26dcea0: jg     26dceb0
    0x26dcea2: xor    esi,esi
    0x26dcea4: mov    rdi,rbp
    0x26dcea7: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dceac: mov    r14d,DWORD PTR [rax+0x4]
    0x26dceb0: mov    r13d,0xffffffff
    0x26dceb6: mov    rbp,QWORD PTR [rsp+0x8]
    0x26dcebb: test   rbp,rbp
    0x26dcebe: je     26dcef5
    0x26dcec0: mov    rdi,rbp
    0x26dcec3: call   1e2c250 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dcec8: test   eax,eax
    0x26dceca: je     26dcef5
    0x26dcecc: xor    esi,esi
    0x26dcece: mov    rdi,rbp
    0x26dced1: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dced6: mov    r13d,DWORD PTR [rax]
    0x26dced9: xor    esi,esi
    0x26dcedb: mov    rdi,rbp
    0x26dcede: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dcee3: cmp    r14d,DWORD PTR [rax+0x4]
    0x26dcee7: jg     26dcef5
    0x26dcee9: xor    esi,esi
    0x26dceeb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26dcef0: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dcef5: mov    DWORD PTR [rsp+0x8],ebx
    0x26dcef9: mov    eax,ebx
    0x26dcefb: mov    ebx,DWORD PTR [rsp+0x18]
    0x26dceff: and    eax,ebx
    0x26dcf01: mov    ebp,0x1
    0x26dcf06: cmp    eax,0xffffffff
    0x26dcf09: jne    26dcf15
    0x26dcf0b: cmp    r13d,0xffffffff
    0x26dcf0f: je     26dd06c
    0x26dcf15: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dcf1a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dcf1f: mov    rdi,rax
    0x26dcf22: mov    esi,DWORD PTR [rsp+0x1c]
    0x26dcf26: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26dcf2b: mov    r14,rax
    0x26dcf2e: test   r14,r14
    0x26dcf31: je     26dcfb2
    0x26dcf33: cmp    DWORD PTR [rsp+0x8],0xffffffff
    0x26dcf38: je     26dcf6e
    0x26dcf3a: mov    rdi,r14
    0x26dcf3d: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x26dcf42: mov    rdi,rax
    0x26dcf45: mov    esi,DWORD PTR [rsp+0x8]
    0x26dcf49: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x26dcf4e: test   al,al
    0x26dcf50: je     26dcf6e
    0x26dcf52: mov    rdi,r14
    0x26dcf55: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x26dcf5a: mov    rdi,rax
    0x26dcf5d: mov    esi,DWORD PTR [rsp+0x8]
    0x26dcf61: call   1fb8f40 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x26dcf66: test   al,al
    0x26dcf68: je     26dd06c
    0x26dcf6e: cmp    r13d,0xffffffff
    0x26dcf72: je     26dcfb2
    0x26dcf74: mov    rdi,r14
    0x26dcf77: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26dcf7c: mov    edx,0x1
    0x26dcf81: xor    ecx,ecx
    0x26dcf83: mov    rdi,rax
    0x26dcf86: mov    esi,r13d
    0x26dcf89: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x26dcf8e: test   al,al
    0x26dcf90: je     26dcfb2
    0x26dcf92: mov    rdi,r14
    0x26dcf95: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26dcf9a: mov    rdi,rax
    0x26dcf9d: mov    esi,r13d
    0x26dcfa0: call   1fa75c0 <GameCore::City::Districts::AreAllPillaged(GameCore::DistrictTypes) const@plt>
    0x26dcfa5: mov    ebp,0x1
    0x26dcfaa: test   al,al
    0x26dcfac: je     26dd06c
    0x26dcfb2: cmp    ebx,0xffffffff
    0x26dcfb5: je     26dcfe7
    0x26dcfb7: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dcfbc: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26dcfc1: mov    rdi,rax
    0x26dcfc4: mov    esi,ebx
    0x26dcfc6: call   1f7c590 <GameCore::Player::Techs::HasTechFor(GameCore::UnitTypes) const@plt>
    0x26dcfcb: test   al,al
    0x26dcfcd: je     26dcfe7
    0x26dcfcf: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dcfd4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x26dcfd9: mov    rdi,rax
    0x26dcfdc: mov    esi,ebx
    0x26dcfde: call   1e28400 <GameCore::Player::Culture::HasCivicsFor(GameCore::UnitTypes) const@plt>
    0x26dcfe3: test   al,al
    0x26dcfe5: jne    26dd05f
    0x26dcfe7: cmp    DWORD PTR [rsp+0x8],0xffffffff
    0x26dcfec: je     26dd022
    0x26dcfee: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dcff3: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26dcff8: mov    rdi,rax
    0x26dcffb: mov    esi,DWORD PTR [rsp+0x8]
    0x26dcfff: call   1eff7a0 <GameCore::Player::Techs::HasTechFor(GameCore::BuildingTypes) const@plt>
    0x26dd004: test   al,al
    0x26dd006: je     26dd022
    0x26dd008: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dd00d: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x26dd012: mov    rdi,rax
    0x26dd015: mov    esi,DWORD PTR [rsp+0x8]
    0x26dd019: call   1fa69c0 <GameCore::Player::Culture::HasCivicsFor(GameCore::BuildingTypes) const@plt>
    0x26dd01e: test   al,al
    0x26dd020: jne    26dd05f
    0x26dd022: mov    ebp,0x3
    0x26dd027: cmp    r13d,0xffffffff
    0x26dd02b: je     26dd06c
    0x26dd02d: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dd032: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26dd037: mov    rdi,rax
    0x26dd03a: mov    esi,r13d
    0x26dd03d: call   1ec9430 <GameCore::Player::Techs::HasTechFor(GameCore::DistrictTypes) const@plt>
    0x26dd042: test   al,al
    0x26dd044: je     26dd06c
    0x26dd046: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dd04b: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x26dd050: mov    rdi,rax
    0x26dd053: mov    esi,r13d
    0x26dd056: call   1fa4110 <GameCore::Player::Culture::HasCivicsFor(GameCore::DistrictTypes) const@plt>
    0x26dd05b: test   al,al
    0x26dd05d: je     26dd06c
    0x26dd05f: mov    BYTE PTR [r15+0x98],0x1
    0x26dd067: mov    ebp,0x2
    0x26dd06c: lea    rdi,[rsp+0x20]
    0x26dd071: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dd076: mov    ecx,ebp
    0x26dd078: mov    eax,ecx
    0x26dd07a: add    rsp,0x48
    0x26dd07e: pop    rbx
    0x26dd07f: pop    r12
    0x26dd081: pop    r13
    0x26dd083: pop    r14
    0x26dd085: pop    r15
    0x26dd087: pop    rbp
    0x26dd088: ret
    0x26dd089: jmp    26dd091
    0x26dd08b: jmp    26dd091
    0x26dd08d: jmp    26dd091
    0x26dd08f: jmp    26dd091
    0x26dd091: mov    rbx,rax
    0x26dd094: lea    rdi,[rsp+0x20]
    0x26dd099: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26dd09e: mov    rdi,rbx
    0x26dd0a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dccd0";
}
// XP2 pending 0x26dd0b0
const char * GameCore::AI::BehaviorTree::BuildFromCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dd0b0: push   r15
    0x26dd0b2: push   r14
    0x26dd0b4: push   rbx
    0x26dd0b5: sub    rsp,0x20
    0x26dd0b9: mov    r14,rcx
    0x26dd0bc: mov    rbx,rdi
    0x26dd0bf: or     esi,0x1
    0x26dd0c2: cmp    esi,0x5
    0x26dd0c5: jne    26dd0d3
    0x26dd0c7: lea    rbx,[rip+0x71fc84]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dd0ce: jmp    26dd278
    0x26dd0d3: mov    eax,DWORD PTR [rbx+0x90]
    0x26dd0d9: lea    r15,[rsp+0x10]
    0x26dd0de: mov    rdi,r15
    0x26dd0e1: mov    rsi,rdx
    0x26dd0e4: mov    edx,eax
    0x26dd0e6: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26dd0eb: mov    rdi,r15
    0x26dd0ee: call   1f47b80 <GameCore::AI::Control::UnitRequestContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>() const@plt>
    0x26dd0f3: mov    r15,rax
    0x26dd0f6: lea    rdi,[rsp+0x10]
    0x26dd0fb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd100: test   r15,r15
    0x26dd103: je     26dd141
    0x26dd105: mov    edi,DWORD PTR [rbx+0x9c]
    0x26dd10b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26dd110: mov    rdi,r15
    0x26dd113: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x26dd118: cmp    eax,0xffffffff
    0x26dd11b: je     26dd14d
    0x26dd11d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26dd122: mov    rbx,rax
    0x26dd125: mov    rdi,r15
    0x26dd128: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x26dd12d: mov    rdi,rbx
    0x26dd130: mov    esi,eax
    0x26dd132: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26dd137: mov    rdi,rax
    0x26dd13a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26dd13f: jmp    26dd1b1
    0x26dd141: lea    rbx,[rip+0x827f00]        # 2f05048 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x188>
    0x26dd148: jmp    26dd278
    0x26dd14d: mov    rdi,r15
    0x26dd150: call   1e6ec90 <GameCore::AI::Control::UnitRequestContract::GetBuilding() const@plt>
    0x26dd155: cmp    eax,0xffffffff
    0x26dd158: je     26dd17e
    0x26dd15a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26dd15f: mov    rbx,rax
    0x26dd162: mov    rdi,r15
    0x26dd165: call   1e6ec90 <GameCore::AI::Control::UnitRequestContract::GetBuilding() const@plt>
    0x26dd16a: mov    rdi,rbx
    0x26dd16d: mov    esi,eax
    0x26dd16f: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26dd174: mov    rdi,rax
    0x26dd177: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x26dd17c: jmp    26dd1b1
    0x26dd17e: mov    rdi,r15
    0x26dd181: call   1f86b60 <GameCore::AI::Control::UnitRequestContract::GetDistrict() const@plt>
    0x26dd186: cmp    eax,0xffffffff
    0x26dd189: je     26dd285
    0x26dd18f: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26dd194: mov    rbx,rax
    0x26dd197: mov    rdi,r15
    0x26dd19a: call   1f86b60 <GameCore::AI::Control::UnitRequestContract::GetDistrict() const@plt>
    0x26dd19f: mov    rdi,rbx
    0x26dd1a2: mov    esi,eax
    0x26dd1a4: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26dd1a9: mov    rdi,rax
    0x26dd1ac: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x26dd1b1: mov    rdi,r14
    0x26dd1b4: mov    rsi,rax
    0x26dd1b7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dd1bc: lea    rsi,[rip+0x82502f]        # 2f021f2 <typeinfo name for GameCore::ObjectPairing::Manager+0xa2>
    0x26dd1c3: mov    rdi,r14
    0x26dd1c6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dd1cb: mov    rdi,r15
    0x26dd1ce: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26dd1d3: add    eax,0xfffffffe
    0x26dd1d6: cmp    eax,0x5
    0x26dd1d9: ja     26dd20f
    0x26dd1db: lea    rcx,[rip+0x827e4e]        # 2f05030 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x170>
    0x26dd1e2: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26dd1e6: add    rax,rcx
    0x26dd1e9: jmp    rax
    0x26dd1eb: lea    rsi,[rip+0x8278e6]        # 2f04ad8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x598>
    0x26dd1f2: jmp    26dd216
    0x26dd1f4: lea    rsi,[rip+0x8278e9]        # 2f04ae4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a4>
    0x26dd1fb: jmp    26dd216
    0x26dd1fd: lea    rsi,[rip+0x8278eb]        # 2f04aef <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5af>
    0x26dd204: jmp    26dd216
    0x26dd206: lea    rsi,[rip+0x8278ed]        # 2f04afa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ba>
    0x26dd20d: jmp    26dd216
    0x26dd20f: lea    rsi,[rip+0x8278eb]        # 2f04b01 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5c1>
    0x26dd216: mov    rdi,r14
    0x26dd219: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dd21e: lea    rdi,[rsp+0x10]
    0x26dd223: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dd228: lea    rdi,[rsp+0x8]
    0x26dd22d: mov    rsi,r15
    0x26dd230: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x26dd235: lea    rdi,[rsp+0x8]
    0x26dd23a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x26dd23f: cvtss2sd xmm0,xmm0
    0x26dd243: lea    rsi,[rip+0x827e0b]        # 2f05055 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x195>
    0x26dd24a: lea    rdi,[rsp+0x10]
    0x26dd24f: mov    al,0x1
    0x26dd251: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dd256: lea    rsi,[rsp+0x10]
    0x26dd25b: mov    rdi,r14
    0x26dd25e: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dd263: mov    rdi,r14
    0x26dd266: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dd26b: mov    rbx,rax
    0x26dd26e: lea    rdi,[rsp+0x10]
    0x26dd273: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dd278: mov    rax,rbx
    0x26dd27b: add    rsp,0x20
    0x26dd27f: pop    rbx
    0x26dd280: pop    r14
    0x26dd282: pop    r15
    0x26dd284: ret
    0x26dd285: lea    rsi,[rip+0x827838]        # 2f04ac4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x584>
    0x26dd28c: mov    rdi,r14
    0x26dd28f: jmp    26dd1b7
    0x26dd294: mov    rbx,rax
    0x26dd297: lea    rdi,[rsp+0x10]
    0x26dd29c: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd2a1: mov    rdi,rbx
    0x26dd2a4: call   1f76d40 <_Unwind_Resume@plt>
    0x26dd2a9: jmp    26dd2ab
    0x26dd2ab: mov    rbx,rax
    0x26dd2ae: lea    rdi,[rsp+0x10]
    0x26dd2b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dd2b8: mov    rdi,rbx
    0x26dd2bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dd0b0";
}
// XP2 pending 0x26dd2c0
void GameCore::AI::BehaviorTree::BuildFromCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26dd2c0: push   rbp
    0x26dd2c1: push   r15
    0x26dd2c3: push   r14
    0x26dd2c5: push   r13
    0x26dd2c7: push   r12
    0x26dd2c9: push   rbx
    0x26dd2ca: sub    rsp,0x58
    0x26dd2ce: mov    rbx,rcx
    0x26dd2d1: mov    r14,rsi
    0x26dd2d4: mov    r15,rdi
    0x26dd2d7: mov    rdi,rbx
    0x26dd2da: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26dd2df: test   al,al
    0x26dd2e1: jne    26dd753
    0x26dd2e7: cmp    BYTE PTR [r15+0x98],0x0
    0x26dd2ef: je     26dd753
    0x26dd2f5: mov    edx,DWORD PTR [r15+0x90]
    0x26dd2fc: lea    rbp,[rsp+0x8]
    0x26dd301: mov    rdi,rbp
    0x26dd304: mov    rsi,r14
    0x26dd307: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dd30c: mov    rdi,rbp
    0x26dd30f: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26dd314: mov    rbp,rax
    0x26dd317: lea    rdi,[rsp+0x8]
    0x26dd31c: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd321: test   rbp,rbp
    0x26dd324: jne    26dd753
    0x26dd32a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26dd32f: mov    rdi,rax
    0x26dd332: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26dd337: mov    rdi,rax
    0x26dd33a: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26dd33f: lea    rbp,[rsp+0x8]
    0x26dd344: xor    edx,edx
    0x26dd346: mov    rdi,rbp
    0x26dd349: mov    rsi,rax
    0x26dd34c: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26dd351: mov    rdi,rbp
    0x26dd354: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26dd359: mov    r12,rax
    0x26dd35c: test   r12,r12
    0x26dd35f: je     26dd749
    0x26dd365: mov    rbp,r15
    0x26dd368: sub    rbp,0xffffffffffffff80
    0x26dd36c: mov    rdi,rbp
    0x26dd36f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dd374: test   rax,rax
    0x26dd377: je     26dd386
    0x26dd379: mov    rdi,rbp
    0x26dd37c: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26dd381: mov    r13d,DWORD PTR [rax]
    0x26dd384: jmp    26dd389
    0x26dd386: xor    r13d,r13d
    0x26dd389: lea    rbp,[r15+0x50]
    0x26dd38d: mov    rdi,rbp
    0x26dd390: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd395: test   rax,rax
    0x26dd398: je     26dd3ab
    0x26dd39a: mov    rdi,rbp
    0x26dd39d: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd3a2: mov    eax,DWORD PTR [rax]
    0x26dd3a4: mov    QWORD PTR [rsp+0x40],rax
    0x26dd3a9: jmp    26dd3b8
    0x26dd3ab: mov    rdi,r14
    0x26dd3ae: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26dd3b3: mov    QWORD PTR [rsp+0x40],rax
    0x26dd3b8: lea    rbp,[r15+0x60]
    0x26dd3bc: mov    rdi,rbp
    0x26dd3bf: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd3c4: test   rax,rax
    0x26dd3c7: je     26dd443
    0x26dd3c9: mov    rdi,rbp
    0x26dd3cc: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd3d1: mov    rdi,rax
    0x26dd3d4: call   1e2c250 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dd3d9: test   eax,eax
    0x26dd3db: je     26dd443
    0x26dd3dd: mov    QWORD PTR [rsp+0x18],r12
    0x26dd3e2: mov    QWORD PTR [rsp+0x20],r13
    0x26dd3e7: mov    rdi,rbp
    0x26dd3ea: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd3ef: xor    esi,esi
    0x26dd3f1: mov    rdi,rax
    0x26dd3f4: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dd3f9: mov    r12d,DWORD PTR [rax]
    0x26dd3fc: lea    r13,[r15+0x70]
    0x26dd400: mov    rdi,r13
    0x26dd403: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dd408: test   rax,rax
    0x26dd40b: je     26dd56e
    0x26dd411: mov    rdi,r13
    0x26dd414: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dd419: mov    rdi,rax
    0x26dd41c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26dd421: test   al,al
    0x26dd423: je     26dd56e
    0x26dd429: mov    rdi,r13
    0x26dd42c: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dd431: lea    rdi,[rsp+0x38]
    0x26dd436: mov    rsi,rax
    0x26dd439: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26dd43e: jmp    26dd578
    0x26dd443: mov    rdi,r15
    0x26dd446: call   1f05740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd44b: test   rax,rax
    0x26dd44e: je     26dd4c5
    0x26dd450: mov    rdi,r15
    0x26dd453: call   1f05740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd458: mov    rdi,rax
    0x26dd45b: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dd460: test   eax,eax
    0x26dd462: je     26dd4c5
    0x26dd464: mov    QWORD PTR [rsp+0x20],r13
    0x26dd469: mov    rdi,r15
    0x26dd46c: call   1f05740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd471: xor    esi,esi
    0x26dd473: mov    rdi,rax
    0x26dd476: call   1e3cfc0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dd47b: mov    ebp,DWORD PTR [rax]
    0x26dd47d: mov    rdi,rbx
    0x26dd480: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26dd485: mov    rdi,rax
    0x26dd488: mov    esi,ebp
    0x26dd48a: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x26dd48f: mov    r13d,eax
    0x26dd492: cmp    r13d,0xffffffff
    0x26dd496: je     26dd749
    0x26dd49c: lea    rbp,[r15+0x30]
    0x26dd4a0: mov    rdi,rbp
    0x26dd4a3: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd4a8: test   rax,rax
    0x26dd4ab: je     26dd654
    0x26dd4b1: mov    rdi,rbp
    0x26dd4b4: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd4b9: cmp    BYTE PTR [rax],0x0
    0x26dd4bc: sete   bpl
    0x26dd4c0: jmp    26dd656
    0x26dd4c5: lea    rbp,[r15+0x10]
    0x26dd4c9: mov    rdi,rbp
    0x26dd4cc: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd4d1: test   rax,rax
    0x26dd4d4: je     26dd6b9
    0x26dd4da: mov    rdi,rbp
    0x26dd4dd: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd4e2: mov    rdi,rax
    0x26dd4e5: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26dd4ea: test   eax,eax
    0x26dd4ec: je     26dd6b9
    0x26dd4f2: mov    rdi,rbp
    0x26dd4f5: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dd4fa: xor    esi,esi
    0x26dd4fc: mov    rdi,rax
    0x26dd4ff: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dd504: mov    ebp,DWORD PTR [rax]
    0x26dd506: mov    rdi,rbx
    0x26dd509: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26dd50e: mov    rdi,rax
    0x26dd511: mov    esi,ebp
    0x26dd513: call   1f3ba00 <GameCore::Player::Cities::GetBuildBuilding(GameCore::BuildingTypes) const@plt>
    0x26dd518: mov    QWORD PTR [rsp+0x20],r13
    0x26dd51d: cmp    eax,0xffffffff
    0x26dd520: je     26dd749
    0x26dd526: mov    DWORD PTR [rsp+0x18],eax
    0x26dd52a: lea    rbp,[r15+0x70]
    0x26dd52e: mov    rdi,rbp
    0x26dd531: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dd536: test   rax,rax
    0x26dd539: je     26dd5e3
    0x26dd53f: mov    rdi,rbp
    0x26dd542: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dd547: mov    rdi,rax
    0x26dd54a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26dd54f: test   al,al
    0x26dd551: je     26dd5e3
    0x26dd557: mov    rdi,rbp
    0x26dd55a: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dd55f: lea    rdi,[rsp+0x38]
    0x26dd564: mov    rsi,rax
    0x26dd567: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26dd56c: jmp    26dd5ed
    0x26dd56e: lea    rdi,[rsp+0x38]
    0x26dd573: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26dd578: lea    rdi,[rsp+0x50]
    0x26dd57d: lea    rsi,[rsp+0x38]
    0x26dd582: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26dd587: mov    rdi,rbx
    0x26dd58a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dd58f: mov    r13d,eax
    0x26dd592: mov    rdi,r14
    0x26dd595: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dd59a: mov    ebp,DWORD PTR [r15+0x94]
    0x26dd5a1: sub    rsp,0x8
    0x26dd5a5: lea    rdi,[rsp+0x30]
    0x26dd5aa: lea    rcx,[rsp+0x58]
    0x26dd5af: mov    rsi,QWORD PTR [rsp+0x20]
    0x26dd5b4: mov    edx,r12d
    0x26dd5b7: mov    r8d,r13d
    0x26dd5ba: mov    r9d,eax
    0x26dd5bd: push   rbp
    0x26dd5be: push   QWORD PTR [rsp+0x30]
    0x26dd5c2: push   QWORD PTR [rsp+0x58]
    0x26dd5c6: call   1fae7f0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::DistrictTypes, GameCore::PlotCoord, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int)@plt>
    0x26dd5cb: add    rsp,0x20
    0x26dd5cf: lea    rdi,[rsp+0x8]
    0x26dd5d4: lea    rsi,[rsp+0x28]
    0x26dd5d9: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26dd5de: jmp    26dd6af
    0x26dd5e3: lea    rdi,[rsp+0x38]
    0x26dd5e8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26dd5ed: lea    rdi,[rsp+0x48]
    0x26dd5f2: lea    rsi,[rsp+0x38]
    0x26dd5f7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26dd5fc: mov    rdi,rbx
    0x26dd5ff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dd604: mov    r13d,eax
    0x26dd607: mov    rdi,r14
    0x26dd60a: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dd60f: mov    ebp,DWORD PTR [r15+0x94]
    0x26dd616: sub    rsp,0x8
    0x26dd61a: lea    rdi,[rsp+0x30]
    0x26dd61f: lea    rcx,[rsp+0x50]
    0x26dd624: mov    rsi,r12
    0x26dd627: mov    edx,DWORD PTR [rsp+0x20]
    0x26dd62b: mov    r8d,r13d
    0x26dd62e: mov    r9d,eax
    0x26dd631: push   rbp
    0x26dd632: push   QWORD PTR [rsp+0x30]
    0x26dd636: push   QWORD PTR [rsp+0x58]
    0x26dd63a: call   1e644f0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::BuildingTypes, GameCore::PlotCoord, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int)@plt>
    0x26dd63f: add    rsp,0x20
    0x26dd643: lea    rdi,[rsp+0x8]
    0x26dd648: lea    rsi,[rsp+0x28]
    0x26dd64d: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26dd652: jmp    26dd6af
    0x26dd654: xor    ebp,ebp
    0x26dd656: mov    rdi,rbx
    0x26dd659: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dd65e: mov    DWORD PTR [rsp+0x18],eax
    0x26dd662: mov    rdi,r14
    0x26dd665: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26dd66a: mov    r10d,DWORD PTR [r15+0x94]
    0x26dd671: sub    rsp,0x8
    0x26dd675: movzx  ebp,bpl
    0x26dd679: lea    rdi,[rsp+0x30]
    0x26dd67e: mov    rsi,r12
    0x26dd681: mov    edx,r13d
    0x26dd684: mov    ecx,DWORD PTR [rsp+0x20]
    0x26dd688: mov    r8d,eax
    0x26dd68b: mov    r9,QWORD PTR [rsp+0x48]
    0x26dd690: push   rbp
    0x26dd691: push   r10
    0x26dd693: push   QWORD PTR [rsp+0x38]
    0x26dd697: call   1e7f0e0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int, bool)@plt>
    0x26dd69c: add    rsp,0x20
    0x26dd6a0: lea    rdi,[rsp+0x8]
    0x26dd6a5: lea    rsi,[rsp+0x28]
    0x26dd6aa: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26dd6af: lea    rdi,[rsp+0x28]
    0x26dd6b4: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd6b9: mov    rdi,rbx
    0x26dd6bc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dd6c1: mov    DWORD PTR [r15+0x9c],eax
    0x26dd6c8: mov    rdi,rbx
    0x26dd6cb: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26dd6d0: lea    rsi,[rsp+0x8]
    0x26dd6d5: mov    rdi,rax
    0x26dd6d8: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26dd6dd: lea    rdi,[rsp+0x8]
    0x26dd6e2: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dd6e7: mov    rdi,rax
    0x26dd6ea: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dd6ef: mov    DWORD PTR [r15+0x90],eax
    0x26dd6f6: lea    rdi,[rsp+0x8]
    0x26dd6fb: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dd700: mov    rdi,rax
    0x26dd703: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26dd708: cmp    eax,0x3
    0x26dd70b: jne    26dd749
    0x26dd70d: lea    rsi,[rsp+0x8]
    0x26dd712: mov    rdi,r14
    0x26dd715: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26dd71a: add    r15,0x40
    0x26dd71e: mov    rdi,r15
    0x26dd721: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd726: test   rax,rax
    0x26dd729: je     26dd749
    0x26dd72b: lea    rdi,[rsp+0x8]
    0x26dd730: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dd735: mov    rdi,rax
    0x26dd738: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26dd73d: mov    ebx,eax
    0x26dd73f: mov    rdi,r15
    0x26dd742: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd747: mov    DWORD PTR [rax],ebx
    0x26dd749: lea    rdi,[rsp+0x8]
    0x26dd74e: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd753: add    rsp,0x58
    0x26dd757: pop    rbx
    0x26dd758: pop    r12
    0x26dd75a: pop    r13
    0x26dd75c: pop    r14
    0x26dd75e: pop    r15
    0x26dd760: pop    rbp
    0x26dd761: ret
    0x26dd762: mov    rbx,rax
    0x26dd765: jmp    26dd775
    0x26dd767: mov    rbx,rax
    0x26dd76a: jmp    26dd775
    0x26dd76c: jmp    26dd796
    0x26dd76e: jmp    26dd796
    0x26dd770: jmp    26dd796
    0x26dd772: mov    rbx,rax
    0x26dd775: lea    rdi,[rsp+0x28]
    0x26dd77a: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd77f: jmp    26dd799
    0x26dd781: jmp    26dd796
    0x26dd783: jmp    26dd796
    0x26dd785: jmp    26dd796
    0x26dd787: jmp    26dd796
    0x26dd789: jmp    26dd796
    0x26dd78b: jmp    26dd796
    0x26dd78d: jmp    26dd796
    0x26dd78f: jmp    26dd796
    0x26dd791: mov    rbx,rax
    0x26dd794: jmp    26dd799
    0x26dd796: mov    rbx,rax
    0x26dd799: lea    rdi,[rsp+0x8]
    0x26dd79e: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd7a3: mov    rdi,rbx
    0x26dd7a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dd2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CancelContractNode
// XP2 pending 0x26dd7b0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::CancelContractNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dd7b0: push   rax
    0x26dd7b1: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd7b6: xor    ecx,ecx
    0x26dd7b8: test   rax,rax
    0x26dd7bb: sete   cl
    0x26dd7be: lea    eax,[rcx+rcx*2]
    0x26dd7c1: add    eax,0x1
    0x26dd7c4: pop    rcx
    0x26dd7c5: ret
    */
    throw "TODO: reconstruct 0x26dd7b0";
}
// XP2 pending 0x26dd7d0
const char * GameCore::AI::BehaviorTree::CancelContractNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dd7d0: push   rbp
    0x26dd7d1: push   r15
    0x26dd7d3: push   r14
    0x26dd7d5: push   rbx
    0x26dd7d6: sub    rsp,0x18
    0x26dd7da: mov    r14,rcx
    0x26dd7dd: mov    r15,rdx
    0x26dd7e0: mov    rbx,rdi
    0x26dd7e3: or     esi,0x1
    0x26dd7e6: lea    rbp,[rip+0x71f565]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dd7ed: cmp    esi,0x5
    0x26dd7f0: je     26dd862
    0x26dd7f2: mov    rdi,rbx
    0x26dd7f5: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dd7fa: test   rax,rax
    0x26dd7fd: je     26dd862
    0x26dd7ff: mov    rdi,rbx
    0x26dd802: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dd807: mov    ebp,DWORD PTR [rax]
    0x26dd809: lea    rbx,[rsp+0x8]
    0x26dd80e: mov    rdi,rbx
    0x26dd811: mov    rsi,r15
    0x26dd814: mov    edx,ebp
    0x26dd816: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26dd81b: xor    esi,esi
    0x26dd81d: mov    rdi,rbx
    0x26dd820: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dd825: test   al,al
    0x26dd827: je     26dd83e
    0x26dd829: lea    rsi,[rip+0x82782f]        # 2f0505f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x19f>
    0x26dd830: xor    eax,eax
    0x26dd832: mov    rdi,r14
    0x26dd835: mov    edx,ebp
    0x26dd837: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dd83c: jmp    26dd84d
    0x26dd83e: lea    rsi,[rip+0x827830]        # 2f05075 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1b5>
    0x26dd845: mov    rdi,r14
    0x26dd848: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dd84d: mov    rdi,r14
    0x26dd850: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dd855: mov    rbp,rax
    0x26dd858: lea    rdi,[rsp+0x8]
    0x26dd85d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd862: mov    rax,rbp
    0x26dd865: add    rsp,0x18
    0x26dd869: pop    rbx
    0x26dd86a: pop    r14
    0x26dd86c: pop    r15
    0x26dd86e: pop    rbp
    0x26dd86f: ret
    0x26dd870: mov    rbx,rax
    0x26dd873: lea    rdi,[rsp+0x8]
    0x26dd878: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd87d: mov    rdi,rbx
    0x26dd880: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dd7d0";
}
// XP2 pending 0x26dd890
void GameCore::AI::BehaviorTree::CancelContractNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26dd890: push   r14
    0x26dd892: push   rbx
    0x26dd893: sub    rsp,0x18
    0x26dd897: mov    rbx,rsi
    0x26dd89a: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd89f: mov    edx,DWORD PTR [rax]
    0x26dd8a1: lea    r14,[rsp+0x8]
    0x26dd8a6: mov    rdi,r14
    0x26dd8a9: mov    rsi,rbx
    0x26dd8ac: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dd8b1: xor    esi,esi
    0x26dd8b3: mov    rdi,r14
    0x26dd8b6: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dd8bb: test   al,al
    0x26dd8bd: je     26dd8d1
    0x26dd8bf: lea    rdi,[rsp+0x8]
    0x26dd8c4: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dd8c9: mov    rdi,rax
    0x26dd8cc: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x26dd8d1: lea    rdi,[rsp+0x8]
    0x26dd8d6: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd8db: add    rsp,0x18
    0x26dd8df: pop    rbx
    0x26dd8e0: pop    r14
    0x26dd8e2: ret
    0x26dd8e3: mov    rbx,rax
    0x26dd8e6: lea    rdi,[rsp+0x8]
    0x26dd8eb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd8f0: mov    rdi,rbx
    0x26dd8f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26dd890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LockUnitsNode
// XP2 pending 0x26dd900
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::LockUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dd900: push   rbp
    0x26dd901: push   r15
    0x26dd903: push   r14
    0x26dd905: push   r12
    0x26dd907: push   rbx
    0x26dd908: mov    rbx,r8
    0x26dd90b: mov    r14,rcx
    0x26dd90e: mov    rbp,rdi
    0x26dd911: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd916: test   rax,rax
    0x26dd919: je     26dd928
    0x26dd91b: mov    rdi,rbp
    0x26dd91e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd923: cmp    BYTE PTR [rax],0x0
    0x26dd926: je     26dd92c
    0x26dd928: xor    esi,esi
    0x26dd92a: jmp    26dd931
    0x26dd92c: mov    esi,0x1
    0x26dd931: mov    rdi,rbx
    0x26dd934: call   1f8ee90 <GameCore::AI::BehaviorTree::BehaviorTree::SetAllowRecruiting(bool)@plt>
    0x26dd939: add    rbp,0x10
    0x26dd93d: mov    rdi,rbp
    0x26dd940: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd945: mov    r15d,0x1
    0x26dd94b: test   rax,rax
    0x26dd94e: je     26dd9b3
    0x26dd950: mov    rdi,rbp
    0x26dd953: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd958: cmp    BYTE PTR [rax],0x0
    0x26dd95b: je     26dd9b3
    0x26dd95d: mov    rdi,rbx
    0x26dd960: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26dd965: mov    rbx,rax
    0x26dd968: test   rbx,rbx
    0x26dd96b: je     26dd9ad
    0x26dd96d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26dd972: mov    rdi,rax
    0x26dd975: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26dd97a: lea    r12,[rax+0x1080]
    0x26dd981: mov    rdi,rbx
    0x26dd984: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26dd989: mov    ebp,eax
    0x26dd98b: mov    rdi,rbx
    0x26dd98e: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26dd993: mov    rdi,rax
    0x26dd996: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dd99b: mov    rdi,r12
    0x26dd99e: mov    rsi,r14
    0x26dd9a1: mov    edx,ebp
    0x26dd9a3: mov    rcx,rax
    0x26dd9a6: call   1f72450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)@plt>
    0x26dd9ab: jmp    26dd9b3
    0x26dd9ad: mov    r15d,0x4
    0x26dd9b3: mov    eax,r15d
    0x26dd9b6: pop    rbx
    0x26dd9b7: pop    r12
    0x26dd9b9: pop    r14
    0x26dd9bb: pop    r15
    0x26dd9bd: pop    rbp
    0x26dd9be: ret
    */
    throw "TODO: reconstruct 0x26dd900";
}
// XP2 pending 0x26dd9c0
const char * GameCore::AI::BehaviorTree::LockUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dd9c0: push   r14
    0x26dd9c2: push   rbx
    0x26dd9c3: push   rax
    0x26dd9c4: mov    r14,rcx
    0x26dd9c7: mov    rbx,rdi
    0x26dd9ca: or     esi,0x1
    0x26dd9cd: cmp    esi,0x5
    0x26dd9d0: jne    26dd9e1
    0x26dd9d2: lea    rax,[rip+0x71f379]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dd9d9: add    rsp,0x8
    0x26dd9dd: pop    rbx
    0x26dd9de: pop    r14
    0x26dd9e0: ret
    0x26dd9e1: mov    rdi,rbx
    0x26dd9e4: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26dd9e9: test   rax,rax
    0x26dd9ec: je     26dd9fb
    0x26dd9ee: mov    rdi,rbx
    0x26dd9f1: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26dd9f6: cmp    BYTE PTR [rax],0x0
    0x26dd9f9: je     26dda0e
    0x26dd9fb: lea    rsi,[rip+0x82767f]        # 2f05081 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1c1>
    0x26dda02: xor    eax,eax
    0x26dda04: mov    rdi,r14
    0x26dda07: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dda0c: jmp    26dda1d
    0x26dda0e: lea    rsi,[rip+0x827679]        # 2f0508e <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1ce>
    0x26dda15: mov    rdi,r14
    0x26dda18: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dda1d: mov    rdi,r14
    0x26dda20: add    rsp,0x8
    0x26dda24: pop    rbx
    0x26dda25: pop    r14
    0x26dda27: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26dd9c0";
}
#endif // XP2 scaffold
