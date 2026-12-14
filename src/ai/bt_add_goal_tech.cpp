
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::AddGoalTechNode
// XP2 pending 0x26d0000
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::AddGoalTechNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d0000: push   rbp
    0x26d0001: push   r15
    0x26d0003: push   r14
    0x26d0005: push   r13
    0x26d0007: push   r12
    0x26d0009: push   rbx
    0x26d000a: sub    rsp,0xb8
    0x26d0011: mov    rbp,rdx
    0x26d0014: mov    QWORD PTR [rsp+0x38],rsi
    0x26d0019: mov    r15,rdi
    0x26d001c: call   1f05740 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d0021: mov    QWORD PTR [rsp+0x10],rax
    0x26d0026: lea    rdi,[r15+0x10]
    0x26d002a: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d002f: mov    QWORD PTR [rsp+0x18],rax
    0x26d0034: lea    rdi,[r15+0x20]
    0x26d0038: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d003d: mov    QWORD PTR [rsp+0x28],rax
    0x26d0042: lea    rdi,[r15+0x30]
    0x26d0046: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d004b: mov    QWORD PTR [rsp+0x30],rax
    0x26d0050: lea    rdi,[r15+0x40]
    0x26d0054: call   1eb9ae0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d0059: mov    r13,rax
    0x26d005c: lea    rdi,[r15+0x60]
    0x26d0060: call   1e4d110 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d0065: mov    r14,rax
    0x26d0068: lea    rbx,[r15+0x50]
    0x26d006c: mov    rdi,rbx
    0x26d006f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d0074: test   rax,rax
    0x26d0077: je     26d008b
    0x26d0079: mov    rdi,rbx
    0x26d007c: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d0081: cmp    BYTE PTR [rax],0x0
    0x26d0084: setne  BYTE PTR [rsp+0xf]
    0x26d0089: jmp    26d0090
    0x26d008b: mov    BYTE PTR [rsp+0xf],0x1
    0x26d0090: mov    BYTE PTR [r15+0x90],0x0
    0x26d0098: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d009d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d00a2: mov    DWORD PTR [r15+0xa4],eax
    0x26d00a9: mov    edx,DWORD PTR [r15+0x94]
    0x26d00b0: lea    rbx,[rsp+0x58]
    0x26d00b5: mov    rdi,rbx
    0x26d00b8: mov    rsi,rbp
    0x26d00bb: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26d00c0: xor    esi,esi
    0x26d00c2: mov    rdi,rbx
    0x26d00c5: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26d00ca: test   al,al
    0x26d00cc: mov    rbx,QWORD PTR [rsp+0x10]
    0x26d00d1: je     26d0129
    0x26d00d3: lea    rdi,[rsp+0x58]
    0x26d00d8: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26d00dd: mov    rdi,rax
    0x26d00e0: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26d00e5: cmp    eax,0x7
    0x26d00e8: ja     26d0129
    0x26d00ea: mov    ecx,0x95
    0x26d00ef: bt     ecx,eax
    0x26d00f2: jae    26d04a4
    0x26d00f8: lea    rdi,[rsp+0x58]
    0x26d00fd: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26d0102: mov    rdi,rax
    0x26d0105: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26d010a: mov    rdi,rbp
    0x26d010d: mov    esi,eax
    0x26d010f: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26d0114: lea    rdi,[rsp+0x58]
    0x26d0119: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x26d011e: mov    DWORD PTR [r15+0x94],0x0
    0x26d0129: mov    edx,DWORD PTR [r15+0x9c]
    0x26d0130: lea    rdi,[rsp+0x40]
    0x26d0135: mov    rsi,rbp
    0x26d0138: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26d013d: lea    rdi,[rsp+0x58]
    0x26d0142: lea    rsi,[rsp+0x40]
    0x26d0147: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26d014c: lea    rdi,[rsp+0x40]
    0x26d0151: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0156: lea    rdi,[rsp+0x58]
    0x26d015b: xor    esi,esi
    0x26d015d: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26d0162: test   al,al
    0x26d0164: je     26d01bc
    0x26d0166: lea    rdi,[rsp+0x58]
    0x26d016b: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26d0170: mov    rdi,rax
    0x26d0173: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26d0178: cmp    eax,0x7
    0x26d017b: ja     26d01bc
    0x26d017d: mov    ecx,0x95
    0x26d0182: bt     ecx,eax
    0x26d0185: jae    26d04b8
    0x26d018b: lea    rdi,[rsp+0x58]
    0x26d0190: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26d0195: mov    rdi,rax
    0x26d0198: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26d019d: mov    rdi,rbp
    0x26d01a0: mov    esi,eax
    0x26d01a2: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26d01a7: lea    rdi,[rsp+0x58]
    0x26d01ac: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x26d01b1: mov    DWORD PTR [r15+0x9c],0x0
    0x26d01bc: cmp    DWORD PTR [r15+0x98],0x0
    0x26d01c4: je     26d043e
    0x26d01ca: cmp    DWORD PTR [r15+0xa0],0x0
    0x26d01d2: je     26d0457
    0x26d01d8: test   rbx,rbx
    0x26d01db: jne    26d0204
    0x26d01dd: cmp    QWORD PTR [rsp+0x18],0x0
    0x26d01e3: jne    26d0204
    0x26d01e5: cmp    QWORD PTR [rsp+0x28],0x0
    0x26d01eb: jne    26d0204
    0x26d01ed: cmp    QWORD PTR [rsp+0x30],0x0
    0x26d01f3: jne    26d0204
    0x26d01f5: mov    r12d,0x4
    0x26d01fb: test   r13,r13
    0x26d01fe: je     26d0be5
    0x26d0204: lea    rdi,[rsp+0x40]
    0x26d0209: call   1e77710 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d020e: test   r13,r13
    0x26d0211: je     26d026d
    0x26d0213: mov    rdi,r13
    0x26d0216: call   1e50be0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d021b: mov    rbp,rax
    0x26d021e: mov    rdi,r13
    0x26d0221: call   1f9e5f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d0226: mov    rbx,rax
    0x26d0229: cmp    rbp,rbx
    0x26d022c: je     26d026d
    0x26d022e: lea    r12,[rsp+0x40]
    0x26d0233: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d0240: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d0245: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26d024a: mov    esi,DWORD PTR [rbp+0x0]
    0x26d024d: mov    rdi,rax
    0x26d0250: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d0255: test   al,al
    0x26d0257: jne    26d0264
    0x26d0259: mov    rdi,r12
    0x26d025c: mov    rsi,rbp
    0x26d025f: call   1f00bb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes> const&)@plt>
    0x26d0264: add    rbp,0xc
    0x26d0268: cmp    rbx,rbp
    0x26d026b: jne    26d0240
    0x26d026d: lea    rdi,[rsp+0x88]
    0x26d0275: call   1fb4bf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d027a: test   r14,r14
    0x26d027d: je     26d02dd
    0x26d027f: mov    rdi,r14
    0x26d0282: call   1e915f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d0287: mov    rbp,rax
    0x26d028a: mov    rdi,r14
    0x26d028d: call   1e79c60 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d0292: mov    rbx,rax
    0x26d0295: cmp    rbp,rbx
    0x26d0298: je     26d02dd
    0x26d029a: lea    r14,[rsp+0x88]
    0x26d02a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d02b0: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d02b5: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x26d02ba: mov    esi,DWORD PTR [rbp+0x0]
    0x26d02bd: mov    rdi,rax
    0x26d02c0: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x26d02c5: test   al,al
    0x26d02c7: jne    26d02d4
    0x26d02c9: mov    rdi,r14
    0x26d02cc: mov    rsi,rbp
    0x26d02cf: call   1e267d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes> const&)@plt>
    0x26d02d4: add    rbp,0xc
    0x26d02d8: cmp    rbx,rbp
    0x26d02db: jne    26d02b0
    0x26d02dd: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x26d02e2: mov    rbx,QWORD PTR [rsp+0x38]
    0x26d02e7: mov    rdi,rbx
    0x26d02ea: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26d02ef: mov    QWORD PTR [rsp+0x20],rax
    0x26d02f4: mov    rdi,rbx
    0x26d02f7: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x26d02fc: mov    QWORD PTR [rsp+0x80],rax
    0x26d0304: mov    rdi,rbx
    0x26d0307: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x26d030c: mov    QWORD PTR [rsp+0xb0],rax
    0x26d0314: mov    rbx,QWORD PTR [rsp+0x10]
    0x26d0319: test   rbx,rbx
    0x26d031c: je     26d0470
    0x26d0322: mov    rdi,rbx
    0x26d0325: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d032a: mov    rbp,rax
    0x26d032d: mov    rdi,rbx
    0x26d0330: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d0335: cmp    rbp,rax
    0x26d0338: je     26d0470
    0x26d033e: lea    r14,[rsp+0x68]
    0x26d0343: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d0350: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d0355: mov    esi,DWORD PTR [rbp+0x0]
    0x26d0358: mov    rdi,rax
    0x26d035b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d0360: mov    r13,rax
    0x26d0363: mov    rdi,r13
    0x26d0366: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x26d036b: test   rax,rax
    0x26d036e: je     26d0393
    0x26d0370: mov    rdi,rax
    0x26d0373: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d0378: mov    ebx,eax
    0x26d037a: cmp    ebx,0xffffffff
    0x26d037d: je     26d0393
    0x26d037f: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d0384: mov    esi,ebx
    0x26d0386: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d038b: test   al,al
    0x26d038d: je     26d0419
    0x26d0393: xor    r12d,r12d
    0x26d0396: mov    rdi,r13
    0x26d0399: call   1f49520 <GameCore::Definition::Unit::GetPrereqCivicReference() const@plt>
    0x26d039e: test   rax,rax
    0x26d03a1: je     26d03f0
    0x26d03a3: mov    rdi,rax
    0x26d03a6: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x26d03ab: mov    ebx,eax
    0x26d03ad: cmp    ebx,0xffffffff
    0x26d03b0: je     26d03f0
    0x26d03b2: mov    rdi,QWORD PTR [rsp+0x80]
    0x26d03ba: mov    esi,ebx
    0x26d03bc: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x26d03c1: test   al,al
    0x26d03c3: jne    26d03f0
    0x26d03c5: mov    edx,DWORD PTR [rbp+0x4]
    0x26d03c8: mov    ecx,DWORD PTR [rbp+0x8]
    0x26d03cb: mov    rdi,r14
    0x26d03ce: mov    esi,ebx
    0x26d03d0: call   1ea9a80 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority(GameCore::CivicTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d03d5: lea    rdi,[rsp+0x88]
    0x26d03dd: mov    rsi,r14
    0x26d03e0: call   1e3e040 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>&&)@plt>
    0x26d03e5: mov    r12b,0x1
    0x26d03e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d03f0: test   r12b,r12b
    0x26d03f3: sete   al
    0x26d03f6: or     al,BYTE PTR [rsp+0xf]
    0x26d03fa: je     26d0bc8
    0x26d0400: add    rbp,0xc
    0x26d0404: mov    rdi,QWORD PTR [rsp+0x10]
    0x26d0409: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d040e: cmp    rbp,rax
    0x26d0411: jne    26d0350
    0x26d0417: jmp    26d0470
    0x26d0419: mov    edx,DWORD PTR [rbp+0x4]
    0x26d041c: mov    ecx,DWORD PTR [rbp+0x8]
    0x26d041f: mov    rdi,r14
    0x26d0422: mov    esi,ebx
    0x26d0424: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0429: lea    rdi,[rsp+0x40]
    0x26d042e: mov    rsi,r14
    0x26d0431: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d0436: mov    r12b,0x1
    0x26d0439: jmp    26d0396
    0x26d043e: mov    DWORD PTR [r15+0x98],0xffffffff
    0x26d0449: cmp    DWORD PTR [r15+0xa0],0x0
    0x26d0451: jne    26d01d8
    0x26d0457: mov    DWORD PTR [r15+0xa0],0xffffffff
    0x26d0462: test   rbx,rbx
    0x26d0465: je     26d01dd
    0x26d046b: jmp    26d0204
    0x26d0470: cmp    QWORD PTR [rsp+0x18],0x0
    0x26d0476: je     26d05b9
    0x26d047c: mov    rbx,QWORD PTR [rsp+0x18]
    0x26d0481: mov    rdi,rbx
    0x26d0484: call   1e932e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d0489: mov    rbp,rax
    0x26d048c: mov    rdi,rbx
    0x26d048f: call   1e201d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d0494: cmp    rbp,rax
    0x26d0497: je     26d05b9
    0x26d049d: lea    r14,[rsp+0x68]
    0x26d04a2: jmp    26d04f0
    0x26d04a4: mov    r12d,0x2
    0x26d04aa: cmp    eax,0x5
    0x26d04ad: je     26d0be5
    0x26d04b3: jmp    26d0129
    0x26d04b8: mov    r12d,0x2
    0x26d04be: cmp    eax,0x5
    0x26d04c1: je     26d0be5
    0x26d04c7: jmp    26d01bc
    0x26d04cc: mov    edx,DWORD PTR [rbp+0x4]
    0x26d04cf: mov    ecx,DWORD PTR [rbp+0x8]
    0x26d04d2: mov    rdi,r14
    0x26d04d5: mov    esi,ebx
    0x26d04d7: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d04dc: lea    rdi,[rsp+0x40]
    0x26d04e1: mov    rsi,r14
    0x26d04e4: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d04e9: mov    r13b,0x1
    0x26d04ec: jmp    26d053c
    0x26d04ee: xchg   ax,ax
    0x26d04f0: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x26d04f4: je     26d05a2
    0x26d04fa: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26d04ff: mov    esi,DWORD PTR [rbp+0x0]
    0x26d0502: mov    rdi,rax
    0x26d0505: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26d050a: mov    r12,rax
    0x26d050d: mov    rdi,r12
    0x26d0510: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x26d0515: test   rax,rax
    0x26d0518: je     26d0539
    0x26d051a: mov    rdi,rax
    0x26d051d: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d0522: mov    ebx,eax
    0x26d0524: cmp    ebx,0xffffffff
    0x26d0527: je     26d0539
    0x26d0529: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d052e: mov    esi,ebx
    0x26d0530: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d0535: test   al,al
    0x26d0537: je     26d04cc
    0x26d0539: xor    r13d,r13d
    0x26d053c: mov    rdi,r12
    0x26d053f: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x26d0544: test   rax,rax
    0x26d0547: je     26d0590
    0x26d0549: mov    rdi,rax
    0x26d054c: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x26d0551: mov    ebx,eax
    0x26d0553: cmp    ebx,0xffffffff
    0x26d0556: je     26d0590
    0x26d0558: mov    rdi,QWORD PTR [rsp+0x80]
    0x26d0560: mov    esi,ebx
    0x26d0562: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x26d0567: test   al,al
    0x26d0569: jne    26d0590
    0x26d056b: mov    edx,DWORD PTR [rbp+0x4]
    0x26d056e: mov    ecx,DWORD PTR [rbp+0x8]
    0x26d0571: mov    rdi,r14
    0x26d0574: mov    esi,ebx
    0x26d0576: call   1ea9a80 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority(GameCore::CivicTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d057b: lea    rdi,[rsp+0x88]
    0x26d0583: mov    rsi,r14
    0x26d0586: call   1e3e040 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>&&)@plt>
    0x26d058b: mov    r13b,0x1
    0x26d058e: xchg   ax,ax
    0x26d0590: test   r13b,r13b
    0x26d0593: sete   al
    0x26d0596: or     al,BYTE PTR [rsp+0xf]
    0x26d059a: cmp    al,0x1
    0x26d059c: jne    26d0bc8
    0x26d05a2: add    rbp,0xc
    0x26d05a6: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d05ab: call   1e201d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d05b0: cmp    rbp,rax
    0x26d05b3: jne    26d04f0
    0x26d05b9: mov    rbx,QWORD PTR [rsp+0x28]
    0x26d05be: test   rbx,rbx
    0x26d05c1: mov    r13,QWORD PTR [rsp+0x30]
    0x26d05c6: je     26d0975
    0x26d05cc: mov    rdi,rbx
    0x26d05cf: call   1e07740 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d05d4: mov    r12,rax
    0x26d05d7: mov    rdi,rbx
    0x26d05da: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d05df: mov    QWORD PTR [rsp+0xa8],rax
    0x26d05e7: cmp    r12,rax
    0x26d05ea: je     26d0975
    0x26d05f0: mov    ebx,DWORD PTR [r12]
    0x26d05f4: mov    eax,DWORD PTR [r12+0x4]
    0x26d05f9: mov    DWORD PTR [rsp+0x18],eax
    0x26d05fd: mov    eax,DWORD PTR [r12+0x8]
    0x26d0602: mov    DWORD PTR [rsp+0x28],eax
    0x26d0606: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26d060b: mov    rdi,rax
    0x26d060e: mov    esi,ebx
    0x26d0610: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26d0615: mov    rbp,rax
    0x26d0618: mov    rdi,rbp
    0x26d061b: call   1ef74e0 <GameCore::Definition::Improvement::GetPrereqTechReference() const@plt>
    0x26d0620: test   rax,rax
    0x26d0623: je     26d0648
    0x26d0625: mov    rdi,rax
    0x26d0628: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d062d: mov    ebx,eax
    0x26d062f: cmp    ebx,0xffffffff
    0x26d0632: je     26d0648
    0x26d0634: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d0639: mov    esi,ebx
    0x26d063b: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d0640: test   al,al
    0x26d0642: je     26d083f
    0x26d0648: mov    DWORD PTR [rsp+0x10],0x0
    0x26d0650: mov    rdi,rbp
    0x26d0653: call   1eabd00 <GameCore::Definition::Improvement::GetPrereqCivicReference() const@plt>
    0x26d0658: test   rax,rax
    0x26d065b: je     26d06ac
    0x26d065d: mov    rdi,rax
    0x26d0660: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x26d0665: mov    ebx,eax
    0x26d0667: cmp    ebx,0xffffffff
    0x26d066a: je     26d06ac
    0x26d066c: mov    rdi,QWORD PTR [rsp+0x80]
    0x26d0674: mov    esi,ebx
    0x26d0676: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x26d067b: test   al,al
    0x26d067d: jne    26d06ac
    0x26d067f: lea    r14,[rsp+0x68]
    0x26d0684: mov    rdi,r14
    0x26d0687: mov    esi,ebx
    0x26d0689: mov    edx,DWORD PTR [rsp+0x18]
    0x26d068d: mov    ecx,DWORD PTR [rsp+0x28]
    0x26d0691: call   1ea9a80 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>::BehaviorTreePriority(GameCore::CivicTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0696: lea    rdi,[rsp+0x88]
    0x26d069e: mov    rsi,r14
    0x26d06a1: call   1e3e040 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>&&)@plt>
    0x26d06a6: mov    al,0x1
    0x26d06a8: mov    DWORD PTR [rsp+0x10],eax
    0x26d06ac: test   r13,r13
    0x26d06af: je     26d094f
    0x26d06b5: mov    rdi,r13
    0x26d06b8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d06bd: test   al,al
    0x26d06bf: je     26d094f
    0x26d06c5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d06ca: mov    rcx,QWORD PTR [rax]
    0x26d06cd: mov    rdi,rax
    0x26d06d0: mov    rsi,r13
    0x26d06d3: call   QWORD PTR [rcx+0x78]
    0x26d06d6: mov    r13,rax
    0x26d06d9: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d06de: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x26d06e3: mov    rbx,rax
    0x26d06e6: mov    rdi,r13
    0x26d06e9: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26d06ee: mov    rdi,rbx
    0x26d06f1: mov    esi,eax
    0x26d06f3: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x26d06f8: mov    ebx,eax
    0x26d06fa: cmp    ebx,0xffffffff
    0x26d06fd: je     26d086e
    0x26d0703: mov    QWORD PTR [rsp+0x78],rbp
    0x26d0708: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x26d070d: mov    rdi,rax
    0x26d0710: mov    esi,ebx
    0x26d0712: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x26d0717: mov    r14,rax
    0x26d071a: mov    rdi,QWORD PTR [rsp+0x78]
    0x26d071f: call   1ed9490 <GameCore::Definition::Improvement::GetValidResources() const@plt>
    0x26d0724: mov    rbp,rax
    0x26d0727: mov    rdi,rbp
    0x26d072a: call   1e4a870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::begin() const@plt>
    0x26d072f: mov    rbx,rax
    0x26d0732: mov    rdi,rbp
    0x26d0735: call   1eb9610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::end() const@plt>
    0x26d073a: mov    rbp,rax
    0x26d073d: cmp    rbx,rbp
    0x26d0740: je     26d076f
    0x26d0742: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d0750: mov    rdi,QWORD PTR [rbx]
    0x26d0753: test   rdi,rdi
    0x26d0756: je     26d0766
    0x26d0758: call   1f4eef0 <GameCore::Definition::Improvement_ValidResource::GetResourceReference() const@plt>
    0x26d075d: cmp    rax,r14
    0x26d0760: je     26d0873
    0x26d0766: add    rbx,0x8
    0x26d076a: cmp    rbp,rbx
    0x26d076d: jne    26d0750
    0x26d076f: mov    QWORD PTR [rsp+0xa0],r13
    0x26d0777: mov    rdi,r14
    0x26d077a: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x26d077f: mov    rbx,rax
    0x26d0782: mov    rdi,rbx
    0x26d0785: call   1e01b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::begin() const@plt>
    0x26d078a: mov    r14,rax
    0x26d078d: mov    rdi,rbx
    0x26d0790: call   1e5c5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::end() const@plt>
    0x26d0795: mov    r13,rax
    0x26d0798: cmp    r14,r13
    0x26d079b: je     26d0c04
    0x26d07a1: mov    ebx,DWORD PTR [rsp+0x10]
    0x26d07a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d07b0: mov    rdi,QWORD PTR [r14]
    0x26d07b3: test   rdi,rdi
    0x26d07b6: je     26d0820
    0x26d07b8: call   1f338a0 <GameCore::Definition::Resource_Harvest::GetPrereqTechReference() const@plt>
    0x26d07bd: test   rax,rax
    0x26d07c0: je     26d0820
    0x26d07c2: mov    rdi,QWORD PTR [r14]
    0x26d07c5: call   1f338a0 <GameCore::Definition::Resource_Harvest::GetPrereqTechReference() const@plt>
    0x26d07ca: mov    rdi,rax
    0x26d07cd: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d07d2: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d07d7: mov    esi,eax
    0x26d07d9: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d07de: test   al,al
    0x26d07e0: jne    26d0820
    0x26d07e2: mov    rdi,QWORD PTR [r14]
    0x26d07e5: call   1f338a0 <GameCore::Definition::Resource_Harvest::GetPrereqTechReference() const@plt>
    0x26d07ea: mov    rdi,rax
    0x26d07ed: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d07f2: lea    rbx,[rsp+0x68]
    0x26d07f7: mov    rdi,rbx
    0x26d07fa: mov    esi,eax
    0x26d07fc: mov    edx,DWORD PTR [rsp+0x18]
    0x26d0800: mov    ecx,DWORD PTR [rsp+0x28]
    0x26d0804: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0809: lea    rdi,[rsp+0x40]
    0x26d080e: mov    rsi,rbx
    0x26d0811: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d0816: mov    bl,0x1
    0x26d0818: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d0820: add    r14,0x8
    0x26d0824: cmp    r13,r14
    0x26d0827: jne    26d07b0
    0x26d0829: mov    DWORD PTR [rsp+0x10],ebx
    0x26d082d: xor    r14d,r14d
    0x26d0830: mov    rbp,QWORD PTR [rsp+0x78]
    0x26d0835: mov    r13,QWORD PTR [rsp+0xa0]
    0x26d083d: jmp    26d0887
    0x26d083f: lea    r14,[rsp+0x68]
    0x26d0844: mov    rdi,r14
    0x26d0847: mov    esi,ebx
    0x26d0849: mov    edx,DWORD PTR [rsp+0x18]
    0x26d084d: mov    ecx,DWORD PTR [rsp+0x28]
    0x26d0851: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0856: lea    rdi,[rsp+0x40]
    0x26d085b: mov    rsi,r14
    0x26d085e: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d0863: mov    al,0x1
    0x26d0865: mov    DWORD PTR [rsp+0x10],eax
    0x26d0869: jmp    26d0650
    0x26d086e: xor    r14d,r14d
    0x26d0871: jmp    26d0887
    0x26d0873: mov    rdi,QWORD PTR [rbx]
    0x26d0876: call   1f39530 <GameCore::Definition::Improvement_ValidResource::IsMustRemoveFeature() const@plt>
    0x26d087b: mov    r14d,eax
    0x26d087e: xor    r14b,0x1
    0x26d0882: mov    rbp,QWORD PTR [rsp+0x78]
    0x26d0887: mov    rdi,r13
    0x26d088a: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26d088f: mov    ebx,eax
    0x26d0891: test   r14b,r14b
    0x26d0894: jne    26d094a
    0x26d089a: cmp    ebx,0xffffffff
    0x26d089d: je     26d094a
    0x26d08a3: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x26d08a8: mov    rdi,rax
    0x26d08ab: mov    esi,ebx
    0x26d08ad: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x26d08b2: mov    r14,rax
    0x26d08b5: mov    rdi,rbp
    0x26d08b8: call   1e33f90 <GameCore::Definition::Improvement::GetValidFeatures() const@plt>
    0x26d08bd: mov    rdi,rax
    0x26d08c0: mov    rsi,r14
    0x26d08c3: call   1e8a4b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::Contains(GameCore::Definition::Feature const*) const@plt>
    0x26d08c8: test   al,al
    0x26d08ca: mov    r13,QWORD PTR [rsp+0x30]
    0x26d08cf: jne    26d094f
    0x26d08d1: mov    rdi,r14
    0x26d08d4: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x26d08d9: test   al,al
    0x26d08db: mov    ebx,DWORD PTR [rsp+0x10]
    0x26d08df: je     26d0c04
    0x26d08e5: mov    rdi,r14
    0x26d08e8: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x26d08ed: test   rax,rax
    0x26d08f0: je     26d0953
    0x26d08f2: mov    rdi,r14
    0x26d08f5: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x26d08fa: mov    rdi,rax
    0x26d08fd: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d0902: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d0907: mov    esi,eax
    0x26d0909: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d090e: test   al,al
    0x26d0910: jne    26d0953
    0x26d0912: mov    rdi,r14
    0x26d0915: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x26d091a: mov    rdi,rax
    0x26d091d: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d0922: lea    rbx,[rsp+0x68]
    0x26d0927: mov    rdi,rbx
    0x26d092a: mov    esi,eax
    0x26d092c: mov    edx,DWORD PTR [rsp+0x18]
    0x26d0930: mov    ecx,DWORD PTR [rsp+0x28]
    0x26d0934: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0939: lea    rdi,[rsp+0x40]
    0x26d093e: mov    rsi,rbx
    0x26d0941: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d0946: mov    bl,0x1
    0x26d0948: jmp    26d0953
    0x26d094a: mov    r13,QWORD PTR [rsp+0x30]
    0x26d094f: mov    ebx,DWORD PTR [rsp+0x10]
    0x26d0953: test   bl,0x1
    0x26d0956: sete   al
    0x26d0959: or     al,BYTE PTR [rsp+0xf]
    0x26d095d: je     26d0bc8
    0x26d0963: add    r12,0xc
    0x26d0967: cmp    r12,QWORD PTR [rsp+0xa8]
    0x26d096f: jne    26d05f0
    0x26d0975: test   r13,r13
    0x26d0978: je     26d0b0f
    0x26d097e: mov    rdi,r13
    0x26d0981: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d0986: test   al,al
    0x26d0988: je     26d0b0f
    0x26d098e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d0993: mov    rcx,QWORD PTR [rax]
    0x26d0996: mov    rdi,rax
    0x26d0999: mov    rsi,r13
    0x26d099c: call   QWORD PTR [rcx+0x78]
    0x26d099f: mov    r14,rax
    0x26d09a2: mov    rdi,r14
    0x26d09a5: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26d09aa: mov    rdi,QWORD PTR [rsp+0xb0]
    0x26d09b2: mov    esi,eax
    0x26d09b4: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x26d09b9: mov    ebx,eax
    0x26d09bb: cmp    ebx,0xffffffff
    0x26d09be: je     26d0a7e
    0x26d09c4: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x26d09c9: mov    rdi,rax
    0x26d09cc: mov    esi,ebx
    0x26d09ce: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x26d09d3: mov    rdi,rax
    0x26d09d6: call   1e027b0 <GameCore::Definition::Resource::GetImprovementCollection() const@plt>
    0x26d09db: mov    rbx,rax
    0x26d09de: mov    rdi,rbx
    0x26d09e1: call   1e4a870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::begin() const@plt>
    0x26d09e6: mov    rbp,rax
    0x26d09e9: mov    rdi,rbx
    0x26d09ec: call   1eb9610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::end() const@plt>
    0x26d09f1: mov    rbx,rax
    0x26d09f4: cmp    rbp,rbx
    0x26d09f7: je     26d0a7e
    0x26d09fd: lea    r12,[rsp+0x68]
    0x26d0a02: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d0a06: call   1f2eeb0 <GameCore::Definition::Improvement_ValidResource::GetImprovementReference() const@plt>
    0x26d0a0b: mov    rdi,rax
    0x26d0a0e: call   1e6c250 <GameCore::Definition::Improvement::GetPrereqTech() const@plt>
    0x26d0a13: test   rax,rax
    0x26d0a16: je     26d0a64
    0x26d0a18: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d0a1c: call   1f2eeb0 <GameCore::Definition::Improvement_ValidResource::GetImprovementReference() const@plt>
    0x26d0a21: mov    rdi,rax
    0x26d0a24: call   1ef74e0 <GameCore::Definition::Improvement::GetPrereqTechReference() const@plt>
    0x26d0a29: mov    rdi,rax
    0x26d0a2c: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d0a31: mov    r13d,eax
    0x26d0a34: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d0a39: mov    esi,r13d
    0x26d0a3c: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d0a41: test   al,al
    0x26d0a43: jne    26d0a64
    0x26d0a45: mov    edx,0xffffffff
    0x26d0a4a: xor    ecx,ecx
    0x26d0a4c: mov    rdi,r12
    0x26d0a4f: mov    esi,r13d
    0x26d0a52: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0a57: lea    rdi,[rsp+0x40]
    0x26d0a5c: mov    rsi,r12
    0x26d0a5f: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d0a64: mov    rdi,QWORD PTR [rbp+0x0]
    0x26d0a68: call   1f39530 <GameCore::Definition::Improvement_ValidResource::IsMustRemoveFeature() const@plt>
    0x26d0a6d: add    rbp,0x8
    0x26d0a71: cmp    rbx,rbp
    0x26d0a74: jne    26d0a02
    0x26d0a76: test   al,al
    0x26d0a78: je     26d0b0f
    0x26d0a7e: mov    rdi,r14
    0x26d0a81: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26d0a86: cmp    eax,0xffffffff
    0x26d0a89: je     26d0b0f
    0x26d0a8f: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x26d0a94: mov    rbx,rax
    0x26d0a97: mov    rdi,r14
    0x26d0a9a: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26d0a9f: mov    rdi,rbx
    0x26d0aa2: mov    esi,eax
    0x26d0aa4: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x26d0aa9: mov    rbx,rax
    0x26d0aac: mov    rdi,rbx
    0x26d0aaf: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x26d0ab4: test   al,al
    0x26d0ab6: je     26d0b0f
    0x26d0ab8: mov    rdi,rbx
    0x26d0abb: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x26d0ac0: test   rax,rax
    0x26d0ac3: je     26d0b0f
    0x26d0ac5: mov    rdi,rbx
    0x26d0ac8: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x26d0acd: mov    rdi,rax
    0x26d0ad0: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x26d0ad5: mov    ebx,eax
    0x26d0ad7: cmp    ebx,0xffffffff
    0x26d0ada: je     26d0b0f
    0x26d0adc: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d0ae1: mov    esi,ebx
    0x26d0ae3: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x26d0ae8: test   al,al
    0x26d0aea: jne    26d0b0f
    0x26d0aec: lea    rbp,[rsp+0x68]
    0x26d0af1: mov    edx,0xffffffff
    0x26d0af6: xor    ecx,ecx
    0x26d0af8: mov    rdi,rbp
    0x26d0afb: mov    esi,ebx
    0x26d0afd: call   1e467a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>::BehaviorTreePriority(GameCore::TechTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d0b02: lea    rdi,[rsp+0x40]
    0x26d0b07: mov    rsi,rbp
    0x26d0b0a: call   1f7a930 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>&&)@plt>
    0x26d0b0f: lea    rdi,[rsp+0x40]
    0x26d0b14: call   1e02b50 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d0b19: mov    ebx,0xffffffff
    0x26d0b1e: mov    ecx,0xffffffff
    0x26d0b23: test   eax,eax
    0x26d0b25: je     26d0b58
    0x26d0b27: lea    r14,[rsp+0x40]
    0x26d0b2c: mov    rdi,r14
    0x26d0b2f: call   1e048c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d0b34: mov    rbp,rax
    0x26d0b37: mov    rdi,r14
    0x26d0b3a: call   1e909b0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d0b3f: mov    rdi,rbp
    0x26d0b42: mov    rsi,rax
    0x26d0b45: call   1f7e370 <void ASL::StdLib::Sort::sort<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>*>(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>*, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>*)@plt>
    0x26d0b4a: lea    rdi,[rsp+0x40]
    0x26d0b4f: xor    esi,esi
    0x26d0b51: call   1f3e540 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x26d0b56: mov    ecx,DWORD PTR [rax]
    0x26d0b58: mov    DWORD PTR [r15+0x98],ecx
    0x26d0b5f: lea    rdi,[rsp+0x88]
    0x26d0b67: call   1e91970 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d0b6c: test   eax,eax
    0x26d0b6e: je     26d0ba7
    0x26d0b70: lea    rbx,[rsp+0x88]
    0x26d0b78: mov    rdi,rbx
    0x26d0b7b: call   1e0f890 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d0b80: mov    rbp,rax
    0x26d0b83: mov    rdi,rbx
    0x26d0b86: call   1ebab00 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d0b8b: mov    rdi,rbp
    0x26d0b8e: mov    rsi,rax
    0x26d0b91: call   1e27f70 <void ASL::StdLib::Sort::sort<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>*>(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>*, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>*)@plt>
    0x26d0b96: lea    rdi,[rsp+0x88]
    0x26d0b9e: xor    esi,esi
    0x26d0ba0: call   1f70280 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x26d0ba5: mov    ebx,DWORD PTR [rax]
    0x26d0ba7: mov    DWORD PTR [r15+0xa0],ebx
    0x26d0bae: and    ebx,DWORD PTR [r15+0x98]
    0x26d0bb5: xor    eax,eax
    0x26d0bb7: cmp    ebx,0xffffffff
    0x26d0bba: sete   al
    0x26d0bbd: mov    r12d,0x2
    0x26d0bc3: sub    r12d,eax
    0x26d0bc6: jmp    26d0bce
    0x26d0bc8: mov    r12d,0x1
    0x26d0bce: lea    rdi,[rsp+0x88]
    0x26d0bd6: call   1f288c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d0bdb: lea    rdi,[rsp+0x40]
    0x26d0be0: call   1e1f3c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d0be5: lea    rdi,[rsp+0x58]
    0x26d0bea: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0bef: mov    eax,r12d
    0x26d0bf2: add    rsp,0xb8
    0x26d0bf9: pop    rbx
    0x26d0bfa: pop    r12
    0x26d0bfc: pop    r13
    0x26d0bfe: pop    r14
    0x26d0c00: pop    r15
    0x26d0c02: pop    rbp
    0x26d0c03: ret
    0x26d0c04: mov    r12d,0x3
    0x26d0c0a: jmp    26d0bce
    0x26d0c0c: jmp    26d0c72
    0x26d0c0e: jmp    26d0c72
    0x26d0c10: jmp    26d0c72
    0x26d0c12: jmp    26d0c72
    0x26d0c14: jmp    26d0c72
    0x26d0c16: jmp    26d0c72
    0x26d0c18: jmp    26d0c72
    0x26d0c1a: jmp    26d0c72
    0x26d0c1c: jmp    26d0c72
    0x26d0c1e: jmp    26d0c72
    0x26d0c20: jmp    26d0c72
    0x26d0c22: jmp    26d0c84
    0x26d0c24: jmp    26d0c39
    0x26d0c26: mov    rbx,rax
    0x26d0c29: lea    rdi,[rsp+0x40]
    0x26d0c2e: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0c33: jmp    26d0c91
    0x26d0c35: jmp    26d0c39
    0x26d0c37: jmp    26d0c39
    0x26d0c39: mov    rbx,rax
    0x26d0c3c: jmp    26d0c91
    0x26d0c3e: jmp    26d0c72
    0x26d0c40: jmp    26d0c72
    0x26d0c42: jmp    26d0c72
    0x26d0c44: jmp    26d0c72
    0x26d0c46: jmp    26d0c72
    0x26d0c48: jmp    26d0c72
    0x26d0c4a: jmp    26d0c72
    0x26d0c4c: jmp    26d0c72
    0x26d0c4e: jmp    26d0c72
    0x26d0c50: jmp    26d0c72
    0x26d0c52: jmp    26d0c72
    0x26d0c54: jmp    26d0c72
    0x26d0c56: jmp    26d0c72
    0x26d0c58: jmp    26d0c72
    0x26d0c5a: jmp    26d0c72
    0x26d0c5c: jmp    26d0c72
    0x26d0c5e: jmp    26d0c72
    0x26d0c60: jmp    26d0c72
    0x26d0c62: jmp    26d0c72
    0x26d0c64: jmp    26d0c72
    0x26d0c66: jmp    26d0c72
    0x26d0c68: jmp    26d0c72
    0x26d0c6a: jmp    26d0c72
    0x26d0c6c: jmp    26d0c72
    0x26d0c6e: jmp    26d0c72
    0x26d0c70: jmp    26d0c72
    0x26d0c72: mov    rbx,rax
    0x26d0c75: lea    rdi,[rsp+0x88]
    0x26d0c7d: call   1f288c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d0c82: jmp    26d0c87
    0x26d0c84: mov    rbx,rax
    0x26d0c87: lea    rdi,[rsp+0x40]
    0x26d0c8c: call   1e1f3c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d0c91: lea    rdi,[rsp+0x58]
    0x26d0c96: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0c9b: mov    rdi,rbx
    0x26d0c9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d0000";
}
// XP2 pending 0x26d0cb0
const char * GameCore::AI::BehaviorTree::AddGoalTechNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d0cb0: push   r15
    0x26d0cb2: push   r14
    0x26d0cb4: push   r13
    0x26d0cb6: push   r12
    0x26d0cb8: push   rbx
    0x26d0cb9: sub    rsp,0x10
    0x26d0cbd: mov    r12,rcx
    0x26d0cc0: mov    r14,rdx
    0x26d0cc3: mov    r15,rdi
    0x26d0cc6: mov    edx,DWORD PTR [r15+0x94]
    0x26d0ccd: mov    rbx,rsp
    0x26d0cd0: mov    rdi,rbx
    0x26d0cd3: mov    rsi,r14
    0x26d0cd6: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26d0cdb: mov    rdi,rbx
    0x26d0cde: call   1fb4f70 <GameCore::AI::Control::TechResearchContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::TechResearchContract>() const@plt>
    0x26d0ce3: mov    rbx,rax
    0x26d0ce6: mov    rdi,rsp
    0x26d0ce9: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0cee: lea    rsi,[rip+0x72c05d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d0cf5: mov    rdi,r12
    0x26d0cf8: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0cfd: test   rbx,rbx
    0x26d0d00: je     26d0d94
    0x26d0d06: mov    rdi,rbx
    0x26d0d09: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0d0e: cmp    eax,0xffffffff
    0x26d0d11: je     26d0d5c
    0x26d0d13: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x26d0d18: mov    r13,rax
    0x26d0d1b: mov    rdi,rbx
    0x26d0d1e: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0d23: mov    rdi,r13
    0x26d0d26: mov    esi,eax
    0x26d0d28: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x26d0d2d: test   rax,rax
    0x26d0d30: je     26d0d5c
    0x26d0d32: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x26d0d37: mov    r13,rax
    0x26d0d3a: mov    rdi,rbx
    0x26d0d3d: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0d42: mov    rdi,r13
    0x26d0d45: mov    esi,eax
    0x26d0d47: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x26d0d4c: mov    rdi,rax
    0x26d0d4f: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x26d0d54: mov    rdi,r12
    0x26d0d57: mov    rsi,rax
    0x26d0d5a: jmp    26d0d66
    0x26d0d5c: lea    rsi,[rip+0x833d61]        # 2f04ac4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x584>
    0x26d0d63: mov    rdi,r12
    0x26d0d66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0d6b: mov    rdi,rbx
    0x26d0d6e: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26d0d73: add    eax,0xfffffffe
    0x26d0d76: cmp    eax,0x5
    0x26d0d79: ja     26d0db7
    0x26d0d7b: lea    rcx,[rip+0x833d12]        # 2f04a94 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x554>
    0x26d0d82: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26d0d86: add    rax,rcx
    0x26d0d89: jmp    rax
    0x26d0d8b: lea    rsi,[rip+0x833d44]        # 2f04ad6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x596>
    0x26d0d92: jmp    26d0dc7
    0x26d0d94: lea    rsi,[rip+0x833d75]        # 2f04b10 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5d0>
    0x26d0d9b: mov    rdi,r12
    0x26d0d9e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0da3: jmp    26d0dcf
    0x26d0da5: lea    rsi,[rip+0x833d36]        # 2f04ae2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a2>
    0x26d0dac: jmp    26d0dc7
    0x26d0dae: lea    rsi,[rip+0x833d38]        # 2f04aed <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ad>
    0x26d0db5: jmp    26d0dc7
    0x26d0db7: lea    rsi,[rip+0x833d41]        # 2f04aff <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5bf>
    0x26d0dbe: jmp    26d0dc7
    0x26d0dc0: lea    rsi,[rip+0x833d31]        # 2f04af8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5b8>
    0x26d0dc7: mov    rdi,r12
    0x26d0dca: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d0dcf: mov    edx,DWORD PTR [r15+0x9c]
    0x26d0dd6: mov    rbx,rsp
    0x26d0dd9: mov    rdi,rbx
    0x26d0ddc: mov    rsi,r14
    0x26d0ddf: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26d0de4: mov    rdi,rbx
    0x26d0de7: call   1e6b860 <GameCore::AI::Control::CivicResearchContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::CivicResearchContract>() const@plt>
    0x26d0dec: mov    rbx,rax
    0x26d0def: mov    rdi,rsp
    0x26d0df2: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0df7: lea    rsi,[rip+0x7c4f41]        # 2e95d3f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60f>
    0x26d0dfe: mov    rdi,r12
    0x26d0e01: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d0e06: test   rbx,rbx
    0x26d0e09: je     26d0e42
    0x26d0e0b: mov    rdi,rbx
    0x26d0e0e: call   1f90040 <GameCore::AI::Control::CivicResearchContract::GetCivic() const@plt>
    0x26d0e13: cmp    eax,0xffffffff
    0x26d0e16: je     26d0e4b
    0x26d0e18: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x26d0e1d: mov    r14,rax
    0x26d0e20: mov    rdi,rbx
    0x26d0e23: call   1f90040 <GameCore::AI::Control::CivicResearchContract::GetCivic() const@plt>
    0x26d0e28: mov    rdi,r14
    0x26d0e2b: mov    esi,eax
    0x26d0e2d: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x26d0e32: mov    rdi,rax
    0x26d0e35: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x26d0e3a: mov    rdi,r12
    0x26d0e3d: mov    rsi,rax
    0x26d0e40: jmp    26d0e55
    0x26d0e42: lea    rsi,[rip+0x833cd9]        # 2f04b22 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5e2>
    0x26d0e49: jmp    26d0ea5
    0x26d0e4b: lea    rsi,[rip+0x833c72]        # 2f04ac4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x584>
    0x26d0e52: mov    rdi,r12
    0x26d0e55: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0e5a: mov    rdi,rbx
    0x26d0e5d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26d0e62: add    eax,0xfffffffe
    0x26d0e65: cmp    eax,0x5
    0x26d0e68: ja     26d0e95
    0x26d0e6a: lea    rcx,[rip+0x833c3b]        # 2f04aac <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x56c>
    0x26d0e71: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26d0e75: add    rax,rcx
    0x26d0e78: jmp    rax
    0x26d0e7a: lea    rsi,[rip+0x833c55]        # 2f04ad6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x596>
    0x26d0e81: jmp    26d0ea5
    0x26d0e83: lea    rsi,[rip+0x833c58]        # 2f04ae2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a2>
    0x26d0e8a: jmp    26d0ea5
    0x26d0e8c: lea    rsi,[rip+0x833c5a]        # 2f04aed <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ad>
    0x26d0e93: jmp    26d0ea5
    0x26d0e95: lea    rsi,[rip+0x833c63]        # 2f04aff <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5bf>
    0x26d0e9c: jmp    26d0ea5
    0x26d0e9e: lea    rsi,[rip+0x833c53]        # 2f04af8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5b8>
    0x26d0ea5: mov    rdi,r12
    0x26d0ea8: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d0ead: mov    rdi,r12
    0x26d0eb0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d0eb5: add    rsp,0x10
    0x26d0eb9: pop    rbx
    0x26d0eba: pop    r12
    0x26d0ebc: pop    r13
    0x26d0ebe: pop    r14
    0x26d0ec0: pop    r15
    0x26d0ec2: ret
    0x26d0ec3: jmp    26d0ec5
    0x26d0ec5: mov    rbx,rax
    0x26d0ec8: mov    rdi,rsp
    0x26d0ecb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0ed0: mov    rdi,rbx
    0x26d0ed3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d0cb0";
}
// XP2 pending 0x26d0ee0
void GameCore::AI::BehaviorTree::AddGoalTechNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d0ee0: push   rbp
    0x26d0ee1: push   r15
    0x26d0ee3: push   r14
    0x26d0ee5: push   r13
    0x26d0ee7: push   r12
    0x26d0ee9: push   rbx
    0x26d0eea: sub    rsp,0x38
    0x26d0eee: mov    QWORD PTR [rsp+0x20],rcx
    0x26d0ef3: mov    r15,rsi
    0x26d0ef6: mov    r14,rdi
    0x26d0ef9: mov    edx,DWORD PTR [r14+0x94]
    0x26d0f00: lea    rbx,[rsp+0x8]
    0x26d0f05: mov    rdi,rbx
    0x26d0f08: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26d0f0d: mov    rdi,rbx
    0x26d0f10: call   1f12c10 <GameCore::AI::Control::TechResearchContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::TechResearchContract>()@plt>
    0x26d0f15: mov    rbp,rax
    0x26d0f18: lea    rdi,[rsp+0x8]
    0x26d0f1d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0f22: mov    rbx,r14
    0x26d0f25: sub    rbx,0xffffffffffffff80
    0x26d0f29: mov    rdi,rbx
    0x26d0f2c: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d0f31: test   rax,rax
    0x26d0f34: jne    26d0f44
    0x26d0f36: cmp    BYTE PTR [r14+0x90],0x0
    0x26d0f3e: je     26d121b
    0x26d0f44: mov    rdi,rbx
    0x26d0f47: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d0f4c: mov    eax,DWORD PTR [rax]
    0x26d0f4e: mov    DWORD PTR [rsp+0x1c],eax
    0x26d0f52: mov    ebx,DWORD PTR [r14+0x98]
    0x26d0f59: cmp    ebx,0xffffffff
    0x26d0f5c: je     26d10ad
    0x26d0f62: test   rbp,rbp
    0x26d0f65: je     26d0f77
    0x26d0f67: mov    rdi,rbp
    0x26d0f6a: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0f6f: cmp    ebx,eax
    0x26d0f71: je     26d10ad
    0x26d0f77: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26d0f7c: mov    rdi,rax
    0x26d0f7f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26d0f84: mov    rdi,rax
    0x26d0f87: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26d0f8c: lea    rbx,[rsp+0x8]
    0x26d0f91: mov    edx,0x1
    0x26d0f96: mov    rdi,rbx
    0x26d0f99: mov    rsi,rax
    0x26d0f9c: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26d0fa1: mov    rdi,rbx
    0x26d0fa4: call   1f12c10 <GameCore::AI::Control::TechResearchContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::TechResearchContract>()@plt>
    0x26d0fa9: mov    rbp,rax
    0x26d0fac: test   rbp,rbp
    0x26d0faf: je     26d10a3
    0x26d0fb5: mov    r13d,DWORD PTR [r14+0x98]
    0x26d0fbc: mov    rdi,r15
    0x26d0fbf: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26d0fc4: mov    r12d,eax
    0x26d0fc7: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d0fcc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d0fd1: lea    rdi,[rsp+0x28]
    0x26d0fd6: mov    rsi,rbp
    0x26d0fd9: mov    edx,r13d
    0x26d0fdc: mov    ecx,r12d
    0x26d0fdf: mov    r8d,DWORD PTR [rsp+0x1c]
    0x26d0fe4: mov    r9d,eax
    0x26d0fe7: call   1ec1ac0 <GameCore::AI::Control::TechResearchContract::Initialize(GameCore::TechTypes, int, int, GameCore::PlayerTypes)@plt>
    0x26d0fec: lea    rdi,[rsp+0x8]
    0x26d0ff1: lea    rsi,[rsp+0x28]
    0x26d0ff6: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26d0ffb: lea    rdi,[rsp+0x28]
    0x26d1000: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d1005: mov    rdi,r15
    0x26d1008: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d100d: mov    rdi,rbp
    0x26d1010: mov    esi,eax
    0x26d1012: call   1e6f080 <GameCore::AI::Control::Contract::Claim(unsigned int)@plt>
    0x26d1017: lea    rsi,[rsp+0x8]
    0x26d101c: mov    rdi,r15
    0x26d101f: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26d1024: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d1029: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d102e: lea    rsi,[rsp+0x8]
    0x26d1033: mov    rdi,rax
    0x26d1036: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26d103b: lea    rdi,[rsp+0x8]
    0x26d1040: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26d1045: mov    rdi,rax
    0x26d1048: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26d104d: mov    DWORD PTR [r14+0x94],eax
    0x26d1054: lea    rbp,[r14+0x70]
    0x26d1058: mov    rdi,rbp
    0x26d105b: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d1060: test   rax,rax
    0x26d1063: je     26d10a3
    0x26d1065: mov    rdi,rbp
    0x26d1068: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d106d: mov    rbp,rax
    0x26d1070: lea    rdi,[rsp+0x8]
    0x26d1075: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26d107a: mov    rdi,rax
    0x26d107d: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26d1082: lea    rbx,[rsp+0x28]
    0x26d1087: mov    edx,0xffffffff
    0x26d108c: xor    ecx,ecx
    0x26d108e: mov    rdi,rbx
    0x26d1091: mov    esi,eax
    0x26d1093: call   1e628a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d1098: mov    rdi,rbp
    0x26d109b: mov    rsi,rbx
    0x26d109e: call   1f615f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>&&)@plt>
    0x26d10a3: lea    rdi,[rsp+0x8]
    0x26d10a8: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d10ad: mov    edx,DWORD PTR [r14+0x9c]
    0x26d10b4: lea    rbx,[rsp+0x8]
    0x26d10b9: mov    rdi,rbx
    0x26d10bc: mov    rsi,r15
    0x26d10bf: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26d10c4: mov    rdi,rbx
    0x26d10c7: call   1e364a0 <GameCore::AI::Control::CivicResearchContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::CivicResearchContract>()@plt>
    0x26d10cc: mov    rbp,rax
    0x26d10cf: lea    rdi,[rsp+0x8]
    0x26d10d4: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d10d9: mov    ebx,DWORD PTR [r14+0xa0]
    0x26d10e0: cmp    ebx,0xffffffff
    0x26d10e3: je     26d120c
    0x26d10e9: test   rbp,rbp
    0x26d10ec: je     26d10fe
    0x26d10ee: mov    rdi,rbp
    0x26d10f1: call   1f90040 <GameCore::AI::Control::CivicResearchContract::GetCivic() const@plt>
    0x26d10f6: cmp    ebx,eax
    0x26d10f8: je     26d120c
    0x26d10fe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26d1103: mov    rdi,rax
    0x26d1106: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26d110b: mov    rdi,rax
    0x26d110e: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26d1113: lea    rbx,[rsp+0x8]
    0x26d1118: mov    edx,0x2
    0x26d111d: mov    rdi,rbx
    0x26d1120: mov    rsi,rax
    0x26d1123: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26d1128: mov    rdi,rbx
    0x26d112b: call   1e364a0 <GameCore::AI::Control::CivicResearchContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::CivicResearchContract>()@plt>
    0x26d1130: mov    r12,rax
    0x26d1133: test   r12,r12
    0x26d1136: je     26d1202
    0x26d113c: mov    r13d,DWORD PTR [r14+0xa0]
    0x26d1143: mov    rdi,r15
    0x26d1146: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26d114b: mov    ebp,eax
    0x26d114d: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d1152: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d1157: lea    rdi,[rsp+0x28]
    0x26d115c: mov    rsi,r12
    0x26d115f: mov    edx,r13d
    0x26d1162: mov    ecx,ebp
    0x26d1164: mov    r8d,DWORD PTR [rsp+0x1c]
    0x26d1169: mov    r9d,eax
    0x26d116c: call   1e26bf0 <GameCore::AI::Control::CivicResearchContract::Initialize(GameCore::CivicTypes, int, int, GameCore::PlayerTypes)@plt>
    0x26d1171: lea    rdi,[rsp+0x8]
    0x26d1176: lea    rsi,[rsp+0x28]
    0x26d117b: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26d1180: lea    rdi,[rsp+0x28]
    0x26d1185: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d118a: lea    rsi,[rsp+0x8]
    0x26d118f: mov    rdi,r15
    0x26d1192: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26d1197: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d119c: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d11a1: lea    rsi,[rsp+0x8]
    0x26d11a6: mov    rdi,rax
    0x26d11a9: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26d11ae: mov    rdi,r12
    0x26d11b1: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26d11b6: mov    DWORD PTR [r14+0x9c],eax
    0x26d11bd: add    r14,0x70
    0x26d11c1: mov    rdi,r14
    0x26d11c4: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d11c9: test   rax,rax
    0x26d11cc: je     26d1202
    0x26d11ce: mov    rdi,r14
    0x26d11d1: call   1e5f630 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d11d6: mov    rbx,rax
    0x26d11d9: mov    rdi,r12
    0x26d11dc: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26d11e1: lea    rbp,[rsp+0x28]
    0x26d11e6: mov    edx,0xffffffff
    0x26d11eb: xor    ecx,ecx
    0x26d11ed: mov    rdi,rbp
    0x26d11f0: mov    esi,eax
    0x26d11f2: call   1e628a0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>::BehaviorTreePriority(unsigned int, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d11f7: mov    rdi,rbx
    0x26d11fa: mov    rsi,rbp
    0x26d11fd: call   1f615f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>&&)@plt>
    0x26d1202: lea    rdi,[rsp+0x8]
    0x26d1207: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d120c: add    rsp,0x38
    0x26d1210: pop    rbx
    0x26d1211: pop    r12
    0x26d1213: pop    r13
    0x26d1215: pop    r14
    0x26d1217: pop    r15
    0x26d1219: pop    rbp
    0x26d121a: ret
    0x26d121b: mov    DWORD PTR [rsp+0x1c],0x0
    0x26d1223: jmp    26d0f52
    0x26d1228: jmp    26d122a
    0x26d122a: mov    rbx,rax
    0x26d122d: lea    rdi,[rsp+0x28]
    0x26d1232: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d1237: jmp    26d124a
    0x26d1239: jmp    26d1247
    0x26d123b: jmp    26d1247
    0x26d123d: jmp    26d1247
    0x26d123f: jmp    26d1247
    0x26d1241: jmp    26d1247
    0x26d1243: jmp    26d1247
    0x26d1245: jmp    26d1247
    0x26d1247: mov    rbx,rax
    0x26d124a: lea    rdi,[rsp+0x8]
    0x26d124f: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d1254: mov    rdi,rbx
    0x26d1257: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d0ee0";
}
#endif // XP2 scaffold
