
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NavalEscortEvaluator
// XP2 pending 0x2702db0
GameCore::AI::BehaviorTree::NavalEscortEvaluator::NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range) {
    /* XP2 assembly
    0x2702db0: push   rbp
    0x2702db1: push   r15
    0x2702db3: push   r14
    0x2702db5: push   rbx
    0x2702db6: push   rax
    0x2702db7: mov    r14d,ecx
    0x2702dba: mov    r15,rdx
    0x2702dbd: mov    ebp,esi
    0x2702dbf: mov    rbx,rdi
    0x2702dc2: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x2702dc7: mov    rax,QWORD PTR [rip+0x141a502]        # 3b1d2d0 <vtable for GameCore::AI::BehaviorTree::NavalEscortEvaluator+0x68c28>
    0x2702dce: add    rax,0x10
    0x2702dd2: mov    QWORD PTR [rbx],rax
    0x2702dd5: mov    DWORD PTR [rbx+0x8],ebp
    0x2702dd8: lea    rdi,[rbx+0xc]
    0x2702ddc: mov    rsi,r15
    0x2702ddf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2702de4: mov    DWORD PTR [rbx+0x14],r14d
    0x2702de8: add    rsp,0x8
    0x2702dec: pop    rbx
    0x2702ded: pop    r14
    0x2702def: pop    r15
    0x2702df1: pop    rbp
    0x2702df2: ret
    */
    throw "TODO: reconstruct 0x2702db0";
}
// XP2 pending 0x2702f30
bool GameCore::AI::BehaviorTree::NavalEscortEvaluator::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x2702f30: push   rbp
    0x2702f31: push   r15
    0x2702f33: push   r14
    0x2702f35: push   r13
    0x2702f37: push   r12
    0x2702f39: push   rbx
    0x2702f3a: sub    rsp,0x38
    0x2702f3e: mov    r12,rsi
    0x2702f41: mov    r14,rdi
    0x2702f44: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2702f49: mov    QWORD PTR [rsp+0x18],rax
    0x2702f4e: lea    rbx,[rsp+0x20]
    0x2702f53: mov    rdi,rbx
    0x2702f56: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2702f5b: mov    rdi,r12
    0x2702f5e: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2702f63: mov    esi,eax
    0x2702f65: mov    rdi,rbx
    0x2702f68: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2702f6d: mov    rdi,r12
    0x2702f70: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2702f75: mov    rbx,rax
    0x2702f78: mov    rdi,r12
    0x2702f7b: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2702f80: mov    r13,rax
    0x2702f83: cmp    rbx,r13
    0x2702f86: je     270303d
    0x2702f8c: lea    rax,[r14+0xc]
    0x2702f90: mov    QWORD PTR [rsp+0x10],rax
    0x2702f95: xor    r15d,r15d
    0x2702f98: nop    DWORD PTR [rax+rax*1+0x0]
    0x2702fa0: mov    rdi,QWORD PTR [rbx]
    0x2702fa3: mov    QWORD PTR [rsp+0x8],rdi
    0x2702fa8: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2702fad: test   eax,eax
    0x2702faf: jne    2703030
    0x2702fb1: mov    rdi,QWORD PTR [rsp+0x8]
    0x2702fb6: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2702fbb: mov    rdi,rax
    0x2702fbe: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x2702fc3: cmp    eax,0x1
    0x2702fc6: jne    2703030
    0x2702fc8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2702fcd: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2702fd2: cmp    eax,0x3
    0x2702fd5: jne    2703030
    0x2702fd7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2702fdc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2702fe1: mov    rdi,QWORD PTR [rsp+0x18]
    0x2702fe6: mov    rsi,rax
    0x2702fe9: mov    rdx,QWORD PTR [rsp+0x10]
    0x2702fee: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2702ff3: mov    ebp,eax
    0x2702ff5: mov    eax,DWORD PTR [r14+0x14]
    0x2702ff9: test   eax,eax
    0x2702ffb: js     2703001
    0x2702ffd: cmp    ebp,eax
    0x2702fff: jge    2703030
    0x2703001: lea    rdi,[rsp+0x20]
    0x2703006: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270300b: cmp    ebp,r15d
    0x270300e: jl     2703016
    0x2703010: cmp    eax,DWORD PTR [r14+0x8]
    0x2703014: jae    2703030
    0x2703016: lea    rdi,[rsp+0x20]
    0x270301b: lea    rsi,[rsp+0x8]
    0x2703020: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2703025: cmp    ebp,r15d
    0x2703028: cmovge r15d,ebp
    0x270302c: nop    DWORD PTR [rax+0x0]
    0x2703030: add    rbx,0x8
    0x2703034: cmp    r13,rbx
    0x2703037: jne    2702fa0
    0x270303d: lea    rbx,[rsp+0x20]
    0x2703042: mov    rdi,rbx
    0x2703045: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270304a: mov    rdi,r12
    0x270304d: mov    rsi,rbx
    0x2703050: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2703055: mov    rdi,r12
    0x2703058: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270305d: test   eax,eax
    0x270305f: setne  bl
    0x2703062: lea    rdi,[rsp+0x20]
    0x2703067: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270306c: mov    eax,ebx
    0x270306e: add    rsp,0x38
    0x2703072: pop    rbx
    0x2703073: pop    r12
    0x2703075: pop    r13
    0x2703077: pop    r14
    0x2703079: pop    r15
    0x270307b: pop    rbp
    0x270307c: ret
    0x270307d: jmp    2703083
    0x270307f: jmp    2703083
    0x2703081: jmp    2703083
    0x2703083: mov    rbx,rax
    0x2703086: lea    rdi,[rsp+0x20]
    0x270308b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2703090: mov    rdi,rbx
    0x2703093: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2702f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OpRecruitEvaluator
// XP2 pending 0x2702b80
GameCore::AI::BehaviorTree::OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range) {
    /* XP2 assembly
    0x2702b80: push   rbp
    0x2702b81: push   r15
    0x2702b83: push   r14
    0x2702b85: push   rbx
    0x2702b86: push   rax
    0x2702b87: mov    r14d,ecx
    0x2702b8a: mov    r15d,edx
    0x2702b8d: mov    rbx,rsi
    0x2702b90: mov    rbp,rdi
    0x2702b93: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x2702b98: mov    rax,QWORD PTR [rip+0x14082e9]        # 3b0ae88 <vtable for GameCore::AI::BehaviorTree::OpRecruitEvaluator+0x56820>
    0x2702b9f: add    rax,0x10
    0x2702ba3: mov    QWORD PTR [rbp+0x0],rax
    0x2702ba7: mov    QWORD PTR [rbp+0x8],rbx
    0x2702bab: mov    BYTE PTR [rbp+0x10],r15b
    0x2702baf: mov    DWORD PTR [rbp+0x14],r14d
    0x2702bb3: add    rsp,0x8
    0x2702bb7: pop    rbx
    0x2702bb8: pop    r14
    0x2702bba: pop    r15
    0x2702bbc: pop    rbp
    0x2702bbd: ret
    */
    throw "TODO: reconstruct 0x2702b80";
}
// XP2 pending 0x2702ee0
bool GameCore::AI::BehaviorTree::OpRecruitEvaluator::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x2702ee0: mov    rax,QWORD PTR [rdi+0x8]
    0x2702ee4: mov    ecx,DWORD PTR [rdi+0x14]
    0x2702ee7: movzx  edx,BYTE PTR [rdi+0x10]
    0x2702eeb: mov    rdi,rax
    0x2702eee: jmp    1ef7460 <GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)@plt>
    */
    throw "TODO: reconstruct 0x2702ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationChangeTarget
// XP2 pending 0x26fdac0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationChangeTarget::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fdac0: push   rbp
    0x26fdac1: push   r15
    0x26fdac3: push   r14
    0x26fdac5: push   r13
    0x26fdac7: push   r12
    0x26fdac9: push   rbx
    0x26fdaca: sub    rsp,0x68
    0x26fdace: mov    r13,rsi
    0x26fdad1: mov    rbp,rdi
    0x26fdad4: mov    WORD PTR [rbp+0x50],0x0
    0x26fdada: mov    rdi,rdx
    0x26fdadd: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fdae2: mov    r15,rax
    0x26fdae5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fdaea: mov    rcx,QWORD PTR [rax]
    0x26fdaed: mov    esi,0x52137a3f
    0x26fdaf2: mov    rdi,rax
    0x26fdaf5: call   QWORD PTR [rcx+0x48]
    0x26fdaf8: mov    r12,rax
    0x26fdafb: xor    esi,esi
    0x26fdafd: mov    rdi,r15
    0x26fdb00: call   1effe90 <GameCore::AI::Operation::Operation::IsTargetValid(bool) const@plt>
    0x26fdb05: test   al,al
    0x26fdb07: je     26fdb3f
    0x26fdb09: lea    rbx,[rbp+0x40]
    0x26fdb0d: mov    rdi,rbx
    0x26fdb10: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdb15: test   rax,rax
    0x26fdb18: je     26fdbd4
    0x26fdb1e: mov    rdi,rbx
    0x26fdb21: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdb26: cmp    BYTE PTR [rax],0x0
    0x26fdb29: je     26fdbd4
    0x26fdb2f: mov    rdi,r15
    0x26fdb32: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fdb37: test   al,al
    0x26fdb39: je     26fdbd4
    0x26fdb3f: mov    rdi,r15
    0x26fdb42: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fdb47: mov    BYTE PTR [rbp+0x51],al
    0x26fdb4a: test   r12,r12
    0x26fdb4d: je     26fdc46
    0x26fdb53: mov    rax,QWORD PTR [r12]
    0x26fdb57: mov    rbx,r15
    0x26fdb5a: mov    rax,QWORD PTR [rax+0x10]
    0x26fdb5e: mov    QWORD PTR [rsp],rax
    0x26fdb62: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fdb67: mov    rdi,rax
    0x26fdb6a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fdb6f: mov    r14d,eax
    0x26fdb72: mov    rdi,r13
    0x26fdb75: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fdb7a: mov    r13d,eax
    0x26fdb7d: mov    r15,r12
    0x26fdb80: mov    r12,rbx
    0x26fdb83: mov    rdi,rbx
    0x26fdb86: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fdb8b: mov    rdi,rax
    0x26fdb8e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdb93: mov    rbx,rax
    0x26fdb96: cmp    BYTE PTR [rbp+0x51],0x0
    0x26fdb9a: lea    rax,[rip+0x809777]        # 2f07318 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x318>
    0x26fdba1: lea    r9,[rip+0x80975d]        # 2f07305 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x305>
    0x26fdba8: cmove  r9,rax
    0x26fdbac: lea    rsi,[rip+0x809722]        # 2f072d5 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x2d5>
    0x26fdbb3: xor    eax,eax
    0x26fdbb5: mov    rdi,r15
    0x26fdbb8: mov    edx,r14d
    0x26fdbbb: mov    ecx,r13d
    0x26fdbbe: mov    r8,rbx
    0x26fdbc1: call   QWORD PTR [rsp]
    0x26fdbc4: mov    al,BYTE PTR [rbp+0x51]
    0x26fdbc7: test   al,al
    0x26fdbc9: jne    26fdc51
    0x26fdbcf: jmp    26fdef8
    0x26fdbd4: lea    rbx,[rbp+0x20]
    0x26fdbd8: mov    rdi,rbx
    0x26fdbdb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdbe0: test   rax,rax
    0x26fdbe3: je     26fdbfe
    0x26fdbe5: mov    rdi,rbx
    0x26fdbe8: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fdbed: cmp    BYTE PTR [rax],0x0
    0x26fdbf0: je     26fdbfe
    0x26fdbf2: mov    rdi,r15
    0x26fdbf5: call   1f68f60 <GameCore::AI::Operation::Operation::MeetsMinimumRequirements() const@plt>
    0x26fdbfa: test   al,al
    0x26fdbfc: je     26fdc63
    0x26fdbfe: lea    rbx,[rbp+0x30]
    0x26fdc02: mov    rdi,rbx
    0x26fdc05: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fdc0a: test   rax,rax
    0x26fdc0d: mov    QWORD PTR [rsp+0x40],rbp
    0x26fdc12: je     26fdf0e
    0x26fdc18: mov    rdi,rbx
    0x26fdc1b: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fdc20: test   rax,rax
    0x26fdc23: je     26fdccd
    0x26fdc29: mov    rdi,rbx
    0x26fdc2c: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fdc31: mov    rdi,rax
    0x26fdc34: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdc39: mov    rdi,rax
    0x26fdc3c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26fdc41: jmp    26fdcd2
    0x26fdc46: mov    r12,r15
    0x26fdc49: test   al,al
    0x26fdc4b: je     26fdef8
    0x26fdc51: mov    rdi,r12
    0x26fdc54: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x26fdc59: mov    ebx,0x1
    0x26fdc5e: jmp    26fdefd
    0x26fdc63: mov    ebx,0x3
    0x26fdc68: test   r12,r12
    0x26fdc6b: je     26fdefd
    0x26fdc71: mov    rax,QWORD PTR [r12]
    0x26fdc75: mov    rax,QWORD PTR [rax+0x10]
    0x26fdc79: mov    QWORD PTR [rsp],rax
    0x26fdc7d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fdc82: mov    rdi,rax
    0x26fdc85: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fdc8a: mov    r14d,eax
    0x26fdc8d: mov    rdi,r13
    0x26fdc90: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fdc95: mov    rdi,r15
    0x26fdc98: mov    r15d,eax
    0x26fdc9b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fdca0: mov    rdi,rax
    0x26fdca3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdca8: mov    rbp,rax
    0x26fdcab: lea    rsi,[rip+0x809670]        # 2f07322 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x322>
    0x26fdcb2: xor    eax,eax
    0x26fdcb4: mov    rdi,r12
    0x26fdcb7: mov    edx,r14d
    0x26fdcba: mov    ebx,0x3
    0x26fdcbf: mov    ecx,r15d
    0x26fdcc2: mov    r8,rbp
    0x26fdcc5: call   QWORD PTR [rsp]
    0x26fdcc8: jmp    26fdefd
    0x26fdccd: mov    eax,0xffffffff
    0x26fdcd2: mov    QWORD PTR [rsp+0x18],r15
    0x26fdcd7: mov    QWORD PTR [rsp+0x20],r12
    0x26fdcdc: mov    DWORD PTR [rsp+0x3c],eax
    0x26fdce0: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26fdce5: mov    r14,rax
    0x26fdce8: mov    rdi,r14
    0x26fdceb: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x26fdcf0: mov    rbp,rax
    0x26fdcf3: mov    rdi,r14
    0x26fdcf6: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fdcfb: mov    rbx,rax
    0x26fdcfe: lea    rax,[rsp+0x3c]
    0x26fdd03: mov    QWORD PTR [rsp+0x30],rax
    0x26fdd08: cmp    rbp,rbx
    0x26fdd0b: je     26fdd41
    0x26fdd0d: lea    r15,[rsp+0x30]
    0x26fdd12: lea    r12,[rsp+0x28]
    0x26fdd17: nop    WORD PTR [rax+rax*1+0x0]
    0x26fdd20: mov    rax,QWORD PTR [rbp+0x0]
    0x26fdd24: mov    QWORD PTR [rsp+0x28],rax
    0x26fdd29: mov    rdi,r15
    0x26fdd2c: mov    rsi,r12
    0x26fdd2f: call   2702b60 <GameCore::AI::BehaviorTree::OperationChangeTarget::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_14::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x26fdd34: test   al,al
    0x26fdd36: jne    26fdd41
    0x26fdd38: add    rbp,0x8
    0x26fdd3c: cmp    rbx,rbp
    0x26fdd3f: jne    26fdd20
    0x26fdd41: mov    rdi,r14
    0x26fdd44: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fdd49: cmp    rbp,rax
    0x26fdd4c: je     26fdd5b
    0x26fdd4e: mov    rdi,QWORD PTR [rbp+0x0]
    0x26fdd52: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x26fdd57: mov    ebp,eax
    0x26fdd59: jmp    26fdd60
    0x26fdd5b: mov    ebp,0xffffffff
    0x26fdd60: mov    r12,QWORD PTR [rsp+0x20]
    0x26fdd65: mov    r15,QWORD PTR [rsp+0x18]
    0x26fdd6a: mov    rdi,r15
    0x26fdd6d: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fdd72: mov    rbx,rax
    0x26fdd75: mov    rdi,r15
    0x26fdd78: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fdd7d: mov    QWORD PTR [rsp+0x48],rax
    0x26fdd82: cmp    rbx,rax
    0x26fdd85: je     26fdea4
    0x26fdd8b: xor    eax,eax
    0x26fdd8d: mov    QWORD PTR [rsp],rax
    0x26fdd91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fdda0: mov    rdi,rbx
    0x26fdda3: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fdda8: mov    r12,rax
    0x26fddab: mov    rdi,rbx
    0x26fddae: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fddb3: mov    r15,rax
    0x26fddb6: cmp    r12,r15
    0x26fddb9: mov    QWORD PTR [rsp+0x50],rbx
    0x26fddbe: je     26fde7d
    0x26fddc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fddd0: mov    rdi,r13
    0x26fddd3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fddd8: mov    esi,DWORD PTR [r12]
    0x26fdddc: mov    rdi,rax
    0x26fdddf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fdde4: mov    rbx,rax
    0x26fdde7: test   rbx,rbx
    0x26fddea: je     26fde70
    0x26fddf0: mov    rdi,r13
    0x26fddf3: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x26fddf8: mov    rdi,rax
    0x26fddfb: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x26fde00: mov    rdi,rbx
    0x26fde03: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fde08: mov    edi,eax
    0x26fde0a: mov    esi,ebp
    0x26fde0c: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fde11: test   al,al
    0x26fde13: je     26fde70
    0x26fde15: mov    rdi,rbx
    0x26fde18: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fde1d: mov    cl,0x1
    0x26fde1f: mov    QWORD PTR [rsp],rcx
    0x26fde23: test   rax,rax
    0x26fde26: je     26fde70
    0x26fde28: mov    rdi,rbx
    0x26fde2b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fde30: mov    r14,r13
    0x26fde33: mov    r13,rax
    0x26fde36: mov    rdi,QWORD PTR [rsp+0x18]
    0x26fde3b: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26fde40: mov    ebx,0x1
    0x26fde45: mov    edx,0x1
    0x26fde4a: mov    ecx,0x1
    0x26fde4f: xor    r8d,r8d
    0x26fde52: xor    r9d,r9d
    0x26fde55: mov    rdi,r13
    0x26fde58: mov    r13,r14
    0x26fde5b: mov    rsi,rax
    0x26fde5e: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fde63: test   al,al
    0x26fde65: jne    26fdefd
    0x26fde6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fde70: add    r12,0x4
    0x26fde74: cmp    r15,r12
    0x26fde77: jne    26fddd0
    0x26fde7d: mov    rbx,QWORD PTR [rsp+0x50]
    0x26fde82: add    rbx,0x118
    0x26fde89: cmp    rbx,QWORD PTR [rsp+0x48]
    0x26fde8e: jne    26fdda0
    0x26fde94: test   BYTE PTR [rsp],0x1
    0x26fde98: mov    r12,QWORD PTR [rsp+0x20]
    0x26fde9d: mov    r15,QWORD PTR [rsp+0x18]
    0x26fdea2: jne    26fdf0e
    0x26fdea4: test   r12,r12
    0x26fdea7: je     26fdef8
    0x26fdea9: mov    rax,QWORD PTR [r12]
    0x26fdead: mov    rbx,r15
    0x26fdeb0: mov    r15,QWORD PTR [rax+0x10]
    0x26fdeb4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fdeb9: mov    rdi,rax
    0x26fdebc: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fdec1: mov    r14d,eax
    0x26fdec4: mov    rdi,r13
    0x26fdec7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fdecc: mov    ebp,eax
    0x26fdece: mov    rdi,rbx
    0x26fded1: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fded6: mov    rdi,rax
    0x26fded9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fdede: mov    rbx,rax
    0x26fdee1: lea    rsi,[rip+0x80946b]        # 2f07353 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x353>
    0x26fdee8: xor    eax,eax
    0x26fdeea: mov    rdi,r12
    0x26fdeed: mov    edx,r14d
    0x26fdef0: mov    ecx,ebp
    0x26fdef2: mov    r8,rbx
    0x26fdef5: call   r15
    0x26fdef8: mov    ebx,0x3
    0x26fdefd: mov    eax,ebx
    0x26fdeff: add    rsp,0x68
    0x26fdf03: pop    rbx
    0x26fdf04: pop    r12
    0x26fdf06: pop    r13
    0x26fdf08: pop    r14
    0x26fdf0a: pop    r15
    0x26fdf0c: pop    rbp
    0x26fdf0d: ret
    0x26fdf0e: mov    rdi,r15
    0x26fdf11: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fdf16: cmp    eax,0xffffffff
    0x26fdf19: je     26fdf37
    0x26fdf1b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26fdf20: mov    rbx,rax
    0x26fdf23: mov    rdi,r15
    0x26fdf26: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fdf2b: mov    rdi,rbx
    0x26fdf2e: mov    esi,eax
    0x26fdf30: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26fdf35: jmp    26fdf39
    0x26fdf37: xor    eax,eax
    0x26fdf39: mov    QWORD PTR [rsp],rax
    0x26fdf3d: mov    rdi,r13
    0x26fdf40: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x26fdf45: mov    rbp,rax
    0x26fdf48: mov    r14,QWORD PTR [rsp+0x40]
    0x26fdf4d: mov    rdi,r14
    0x26fdf50: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdf55: test   rax,rax
    0x26fdf58: je     26fdf71
    0x26fdf5a: mov    rdi,r14
    0x26fdf5d: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdf62: lea    rdi,[rsp+0x10]
    0x26fdf67: mov    rsi,rax
    0x26fdf6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26fdf6f: jmp    26fdf7d
    0x26fdf71: lea    rdi,[rsp+0x10]
    0x26fdf76: xor    esi,esi
    0x26fdf78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fdf7d: mov    rdi,r15
    0x26fdf80: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fdf85: lea    rbx,[rsp+0x60]
    0x26fdf8a: mov    rdi,rbx
    0x26fdf8d: mov    esi,eax
    0x26fdf8f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fdf94: lea    rdi,[rsp+0x30]
    0x26fdf99: lea    rdx,[rsp+0x10]
    0x26fdf9e: mov    rsi,rbp
    0x26fdfa1: mov    rcx,QWORD PTR [rsp]
    0x26fdfa5: mov    r8,rbx
    0x26fdfa8: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x26fdfad: mov    rdi,r13
    0x26fdfb0: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x26fdfb5: mov    rbp,rax
    0x26fdfb8: lea    rbx,[r14+0x10]
    0x26fdfbc: mov    rdi,rbx
    0x26fdfbf: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdfc4: test   rax,rax
    0x26fdfc7: je     26fdfe0
    0x26fdfc9: mov    rdi,rbx
    0x26fdfcc: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26fdfd1: lea    rdi,[rsp+0x8]
    0x26fdfd6: mov    rsi,rax
    0x26fdfd9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26fdfde: jmp    26fdfef
    0x26fdfe0: lea    rdi,[rsp+0x8]
    0x26fdfe5: mov    esi,0xffffffff
    0x26fdfea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fdfef: mov    rdi,r15
    0x26fdff2: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fdff7: lea    rbx,[rsp+0x58]
    0x26fdffc: mov    rdi,rbx
    0x26fdfff: mov    esi,eax
    0x26fe001: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fe006: lea    rdi,[rsp+0x28]
    0x26fe00b: lea    rdx,[rsp+0x8]
    0x26fe010: mov    rsi,rbp
    0x26fe013: mov    rcx,QWORD PTR [rsp]
    0x26fe017: mov    r8,rbx
    0x26fe01a: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x26fe01f: mov    rdi,r15
    0x26fe022: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fe027: mov    ebx,0x1
    0x26fe02c: test   eax,eax
    0x26fe02e: jle    26fdefd
    0x26fe034: mov    rdi,r15
    0x26fe037: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x26fe03c: mov    r14d,eax
    0x26fe03f: lea    rdi,[rsp+0x30]
    0x26fe044: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26fe049: mov    ebp,eax
    0x26fe04b: mov    rdi,r15
    0x26fe04e: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fe053: add    eax,ebp
    0x26fe055: cmp    r14d,eax
    0x26fe058: jge    26fe0fc
    0x26fe05e: mov    rdi,r15
    0x26fe061: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fe066: test   al,al
    0x26fe068: je     26fe0fc
    0x26fe06e: mov    rbp,QWORD PTR [rsp+0x40]
    0x26fe073: mov    BYTE PTR [rbp+0x51],0x1
    0x26fe077: test   r12,r12
    0x26fe07a: je     26fe0ef
    0x26fe07c: mov    rax,QWORD PTR [r12]
    0x26fe080: mov    rax,QWORD PTR [rax+0x10]
    0x26fe084: mov    QWORD PTR [rsp],rax
    0x26fe088: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fe08d: mov    rdi,rax
    0x26fe090: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fe095: mov    rbx,rbp
    0x26fe098: mov    r14d,eax
    0x26fe09b: mov    rdi,r13
    0x26fe09e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe0a3: mov    r13,r12
    0x26fe0a6: mov    r12d,eax
    0x26fe0a9: mov    rdi,r15
    0x26fe0ac: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fe0b1: mov    rdi,rax
    0x26fe0b4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fe0b9: mov    rbp,rax
    0x26fe0bc: cmp    BYTE PTR [rbx+0x51],0x0
    0x26fe0c0: lea    rax,[rip+0x809251]        # 2f07318 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x318>
    0x26fe0c7: lea    r9,[rip+0x809237]        # 2f07305 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x305>
    0x26fe0ce: cmove  r9,rax
    0x26fe0d2: lea    rsi,[rip+0x8092b3]        # 2f0738c <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x38c>
    0x26fe0d9: xor    eax,eax
    0x26fe0db: mov    rdi,r13
    0x26fe0de: mov    edx,r14d
    0x26fe0e1: mov    ebx,0x1
    0x26fe0e6: mov    ecx,r12d
    0x26fe0e9: mov    r8,rbp
    0x26fe0ec: call   QWORD PTR [rsp]
    0x26fe0ef: mov    rdi,r15
    0x26fe0f2: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x26fe0f7: jmp    26fdefd
    0x26fe0fc: mov    rdi,r15
    0x26fe0ff: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fe104: test   al,al
    0x26fe106: jne    26fdefd
    0x26fe10c: mov    rdi,r15
    0x26fe10f: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x26fe114: mov    r14d,eax
    0x26fe117: lea    rdi,[rsp+0x28]
    0x26fe11c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26fe121: mov    ebp,eax
    0x26fe123: mov    rdi,r15
    0x26fe126: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fe12b: add    eax,ebp
    0x26fe12d: cmp    r14d,eax
    0x26fe130: jge    26fdefd
    0x26fe136: mov    ebx,0x3
    0x26fe13b: test   r12,r12
    0x26fe13e: je     26fdefd
    0x26fe144: mov    rax,QWORD PTR [r12]
    0x26fe148: mov    rbx,r15
    0x26fe14b: mov    r15,QWORD PTR [rax+0x10]
    0x26fe14f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fe154: mov    rdi,rax
    0x26fe157: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fe15c: mov    r14d,eax
    0x26fe15f: mov    rdi,r13
    0x26fe162: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe167: mov    r13d,eax
    0x26fe16a: mov    rdi,rbx
    0x26fe16d: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fe172: mov    rdi,rax
    0x26fe175: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fe17a: mov    rbp,rax
    0x26fe17d: lea    rsi,[rip+0x809235]        # 2f073b9 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3b9>
    0x26fe184: xor    eax,eax
    0x26fe186: mov    rdi,r12
    0x26fe189: mov    edx,r14d
    0x26fe18c: mov    ebx,0x3
    0x26fe191: mov    ecx,r13d
    0x26fe194: mov    r8,rbp
    0x26fe197: call   r15
    0x26fe19a: jmp    26fdefd
    */
    throw "TODO: reconstruct 0x26fdac0";
}
// XP2 pending 0x26fe1a0
const char * GameCore::AI::BehaviorTree::OperationChangeTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe1a0: push   rbx
    0x26fe1a1: mov    rbx,rcx
    0x26fe1a4: cmp    BYTE PTR [rdi+0x50],0x0
    0x26fe1a8: je     26fe1b3
    0x26fe1aa: lea    rsi,[rip+0x809235]        # 2f073e6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3e6>
    0x26fe1b1: jmp    26fe1d7
    0x26fe1b3: cmp    BYTE PTR [rdi+0x51],0x0
    0x26fe1b7: je     26fe1c2
    0x26fe1b9: lea    rsi,[rip+0x80923e]        # 2f073fe <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x3fe>
    0x26fe1c0: jmp    26fe1d7
    0x26fe1c2: cmp    esi,0x3
    0x26fe1c5: jne    26fe1d0
    0x26fe1c7: lea    rsi,[rip+0x809240]        # 2f0740e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x40e>
    0x26fe1ce: jmp    26fe1d7
    0x26fe1d0: lea    rsi,[rip+0x82885d]        # 2f26a34 <GameCore::Configuration::Game::CurrentVersion+0x1158>
    0x26fe1d7: mov    rdi,rbx
    0x26fe1da: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fe1df: mov    rdi,rbx
    0x26fe1e2: pop    rbx
    0x26fe1e3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26fe1a0";
}
// XP2 pending 0x26fe1f0
void GameCore::AI::BehaviorTree::OperationChangeTarget::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe1f0: mov    rdi,rsi
    0x26fe1f3: jmp    1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    */
    throw "TODO: reconstruct 0x26fe1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationDiplomacy
// XP2 pending 0x26fe4c0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationDiplomacy::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fe4c0: push   rbp
    0x26fe4c1: push   r15
    0x26fe4c3: push   r14
    0x26fe4c5: push   r12
    0x26fe4c7: push   rbx
    0x26fe4c8: mov    r14,rsi
    0x26fe4cb: mov    rbx,rdi
    0x26fe4ce: mov    rdi,rdx
    0x26fe4d1: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fe4d6: mov    rbp,rax
    0x26fe4d9: mov    r12d,0x4
    0x26fe4df: test   rbp,rbp
    0x26fe4e2: je     26fe642
    0x26fe4e8: mov    rdi,rbx
    0x26fe4eb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe4f0: test   rax,rax
    0x26fe4f3: jne    26fe523
    0x26fe4f5: lea    rdi,[rbx+0x10]
    0x26fe4f9: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe4fe: test   rax,rax
    0x26fe501: jne    26fe523
    0x26fe503: lea    rdi,[rbx+0x20]
    0x26fe507: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe50c: test   rax,rax
    0x26fe50f: jne    26fe523
    0x26fe511: lea    rdi,[rbx+0x30]
    0x26fe515: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe51a: test   rax,rax
    0x26fe51d: je     26fe642
    0x26fe523: mov    rdi,rbp
    0x26fe526: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe52b: mov    r15d,eax
    0x26fe52e: cmp    r15d,0xffffffff
    0x26fe532: je     26fe642
    0x26fe538: lea    rbp,[rbx+0x10]
    0x26fe53c: mov    rdi,rbp
    0x26fe53f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe544: test   rax,rax
    0x26fe547: je     26fe577
    0x26fe549: mov    rdi,rbp
    0x26fe54c: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe551: cmp    BYTE PTR [rax],0x0
    0x26fe554: je     26fe577
    0x26fe556: mov    rdi,r14
    0x26fe559: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe55e: mov    rdi,rax
    0x26fe561: mov    esi,r15d
    0x26fe564: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe569: mov    r12d,0x1
    0x26fe56f: test   al,al
    0x26fe571: je     26fe642
    0x26fe577: lea    rbp,[rbx+0x30]
    0x26fe57b: mov    rdi,rbp
    0x26fe57e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe583: test   rax,rax
    0x26fe586: je     26fe5b6
    0x26fe588: mov    rdi,rbp
    0x26fe58b: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe590: cmp    BYTE PTR [rax],0x0
    0x26fe593: je     26fe5b6
    0x26fe595: mov    rdi,r14
    0x26fe598: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe59d: mov    rdi,rax
    0x26fe5a0: mov    esi,r15d
    0x26fe5a3: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe5a8: mov    r12d,0x3
    0x26fe5ae: test   al,al
    0x26fe5b0: je     26fe642
    0x26fe5b6: lea    rdi,[rbx+0x50]
    0x26fe5ba: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe5bf: mov    r12d,0x1
    0x26fe5c5: test   rax,rax
    0x26fe5c8: je     26fe642
    0x26fe5ca: mov    rdi,rbx
    0x26fe5cd: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe5d2: test   rax,rax
    0x26fe5d5: je     26fe60d
    0x26fe5d7: mov    rdi,rbx
    0x26fe5da: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe5df: cmp    BYTE PTR [rax],0x0
    0x26fe5e2: je     26fe60d
    0x26fe5e4: mov    rdi,r14
    0x26fe5e7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe5ec: mov    rdi,rax
    0x26fe5ef: mov    esi,r15d
    0x26fe5f2: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe5f7: test   al,al
    0x26fe5f9: jne    26fe642
    0x26fe5fb: mov    rdi,r14
    0x26fe5fe: mov    esi,r15d
    0x26fe601: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe606: mov    eax,0x1
    0x26fe60b: jmp    26fe645
    0x26fe60d: add    rbx,0x20
    0x26fe611: mov    rdi,rbx
    0x26fe614: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe619: test   rax,rax
    0x26fe61c: je     26fe642
    0x26fe61e: mov    rdi,rbx
    0x26fe621: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe626: cmp    BYTE PTR [rax],0x0
    0x26fe629: je     26fe642
    0x26fe62b: mov    rdi,r14
    0x26fe62e: mov    esi,r15d
    0x26fe631: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe636: movzx  eax,al
    0x26fe639: mov    r12d,0x2
    0x26fe63f: sub    r12d,eax
    0x26fe642: mov    eax,r12d
    0x26fe645: pop    rbx
    0x26fe646: pop    r12
    0x26fe648: pop    r14
    0x26fe64a: pop    r15
    0x26fe64c: pop    rbp
    0x26fe64d: ret
    */
    throw "TODO: reconstruct 0x26fe4c0";
}
// XP2 pending 0x26fe650
const char * GameCore::AI::BehaviorTree::OperationDiplomacy::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe650: push   rbp
    0x26fe651: push   r15
    0x26fe653: push   r14
    0x26fe655: push   rbx
    0x26fe656: push   rax
    0x26fe657: mov    r14,rcx
    0x26fe65a: mov    ebp,esi
    0x26fe65c: mov    rdi,rdx
    0x26fe65f: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fe664: mov    rbx,rax
    0x26fe667: cmp    ebp,0x4
    0x26fe66a: je     26fe6aa
    0x26fe66c: test   rbx,rbx
    0x26fe66f: je     26fe6aa
    0x26fe671: mov    rdi,rbx
    0x26fe674: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe679: mov    ebp,eax
    0x26fe67b: mov    rdi,rbx
    0x26fe67e: call   1e4a730 <GameCore::AI::Operation::Operation::GetOwner() const@plt>
    0x26fe683: mov    rbx,rax
    0x26fe686: cmp    ebp,0xffffffff
    0x26fe689: je     26fe6bc
    0x26fe68b: mov    rdi,rbx
    0x26fe68e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe693: mov    rdi,rax
    0x26fe696: mov    esi,ebp
    0x26fe698: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe69d: test   al,al
    0x26fe69f: je     26fe6cd
    0x26fe6a1: lea    r15,[rip+0x7311ea]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x26fe6a8: jmp    26fe6f3
    0x26fe6aa: lea    rax,[rip+0x6fe6a1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26fe6b1: add    rsp,0x8
    0x26fe6b5: pop    rbx
    0x26fe6b6: pop    r14
    0x26fe6b8: pop    r15
    0x26fe6ba: pop    rbp
    0x26fe6bb: ret
    0x26fe6bc: lea    rsi,[rip+0x808d66]        # 2f07429 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x429>
    0x26fe6c3: mov    rdi,r14
    0x26fe6c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fe6cb: jmp    26fe72f
    0x26fe6cd: mov    rdi,rbx
    0x26fe6d0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe6d5: mov    rdi,rax
    0x26fe6d8: mov    esi,ebp
    0x26fe6da: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x26fe6df: lea    rcx,[rip+0x7311ac]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x26fe6e6: lea    r15,[rip+0x6ff5cb]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x26fe6ed: test   al,al
    0x26fe6ef: cmovne r15,rcx
    0x26fe6f3: mov    rdi,rbx
    0x26fe6f6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe6fb: mov    rdi,rax
    0x26fe6fe: mov    esi,ebp
    0x26fe700: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe705: lea    rcx,[rip+0x6ff4d4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x26fe70c: lea    r8,[rip+0x6ff5a5]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x26fe713: test   al,al
    0x26fe715: cmovne r8,rcx
    0x26fe719: lea    rsi,[rip+0x808d1f]        # 2f0743f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x43f>
    0x26fe720: xor    eax,eax
    0x26fe722: mov    rdi,r14
    0x26fe725: mov    edx,ebp
    0x26fe727: mov    rcx,r15
    0x26fe72a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fe72f: mov    rdi,r14
    0x26fe732: add    rsp,0x8
    0x26fe736: pop    rbx
    0x26fe737: pop    r14
    0x26fe739: pop    r15
    0x26fe73b: pop    rbp
    0x26fe73c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26fe650";
}
// XP2 pending 0x26fe750
void GameCore::AI::BehaviorTree::OperationDiplomacy::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe750: push   rbp
    0x26fe751: push   r15
    0x26fe753: push   r14
    0x26fe755: push   r13
    0x26fe757: push   r12
    0x26fe759: push   rbx
    0x26fe75a: sub    rsp,0x48
    0x26fe75e: mov    r15,rcx
    0x26fe761: mov    r14,rsi
    0x26fe764: mov    rbx,rdi
    0x26fe767: mov    rdi,r14
    0x26fe76a: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fe76f: mov    r12,rax
    0x26fe772: mov    rdi,r12
    0x26fe775: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe77a: mov    ebp,eax
    0x26fe77c: mov    rdi,r15
    0x26fe77f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26fe784: test   al,al
    0x26fe786: je     26fe797
    0x26fe788: add    rsp,0x48
    0x26fe78c: pop    rbx
    0x26fe78d: pop    r12
    0x26fe78f: pop    r13
    0x26fe791: pop    r14
    0x26fe793: pop    r15
    0x26fe795: pop    rbp
    0x26fe796: ret
    0x26fe797: mov    rdi,rbx
    0x26fe79a: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe79f: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x26fe7a7: test   rax,rax
    0x26fe7aa: je     26fe7f2
    0x26fe7ac: mov    rdi,rbx
    0x26fe7af: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe7b4: cmp    BYTE PTR [rax],0x0
    0x26fe7b7: je     26fe7f2
    0x26fe7b9: mov    rdi,r15
    0x26fe7bc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe7c1: mov    rdi,rax
    0x26fe7c4: mov    esi,ebp
    0x26fe7c6: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x26fe7cb: test   al,al
    0x26fe7cd: jne    26fe788
    0x26fe7cf: mov    rdi,r15
    0x26fe7d2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe7d7: mov    rdi,rax
    0x26fe7da: mov    esi,ebp
    0x26fe7dc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe7e1: test   al,al
    0x26fe7e3: jne    26fe788
    0x26fe7e5: mov    rax,QWORD PTR [rip+0x141312c]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x26fe7ec: mov    eax,DWORD PTR [rax]
    0x26fe7ee: mov    DWORD PTR [rsp+0x14],eax
    0x26fe7f2: lea    r13,[rbx+0x20]
    0x26fe7f6: mov    rdi,r13
    0x26fe7f9: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe7fe: test   rax,rax
    0x26fe801: je     26fe844
    0x26fe803: mov    rdi,r13
    0x26fe806: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fe80b: cmp    BYTE PTR [rax],0x0
    0x26fe80e: je     26fe844
    0x26fe810: mov    esi,0x1
    0x26fe815: mov    rdi,r12
    0x26fe818: call   1eb62a0 <GameCore::AI::Operation::Operation::SetWarReady(bool)@plt>
    0x26fe81d: mov    rdi,r15
    0x26fe820: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26fe825: mov    rdi,rax
    0x26fe828: mov    esi,ebp
    0x26fe82a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26fe82f: test   al,al
    0x26fe831: jne    26fe788
    0x26fe837: mov    rax,QWORD PTR [rip+0x140daa2]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x26fe83e: mov    eax,DWORD PTR [rax]
    0x26fe840: mov    DWORD PTR [rsp+0x14],eax
    0x26fe844: cmp    DWORD PTR [rsp+0x14],0xffffffff
    0x26fe849: je     26fe788
    0x26fe84f: lea    r13,[rbx+0x50]
    0x26fe853: mov    rdi,r13
    0x26fe856: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe85b: test   rax,rax
    0x26fe85e: je     26fe898
    0x26fe860: mov    rdi,r13
    0x26fe863: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe868: mov    edx,DWORD PTR [rax]
    0x26fe86a: lea    rbp,[rsp+0x18]
    0x26fe86f: mov    rdi,rbp
    0x26fe872: mov    rsi,r14
    0x26fe875: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26fe87a: mov    rdi,rbp
    0x26fe87d: call   1ed4010 <GameCore::AI::Control::DiplomaticActionContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::DiplomaticActionContract>()@plt>
    0x26fe882: mov    rbp,rax
    0x26fe885: lea    rdi,[rsp+0x18]
    0x26fe88a: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe88f: test   rbp,rbp
    0x26fe892: jne    26fe788
    0x26fe898: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fe89d: mov    rdi,rax
    0x26fe8a0: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26fe8a5: mov    rdi,rax
    0x26fe8a8: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26fe8ad: lea    rbp,[rsp+0x18]
    0x26fe8b2: mov    edx,0x4
    0x26fe8b7: mov    rdi,rbp
    0x26fe8ba: mov    rsi,rax
    0x26fe8bd: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26fe8c2: mov    rdi,rbp
    0x26fe8c5: call   1ed4010 <GameCore::AI::Control::DiplomaticActionContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::DiplomaticActionContract>()@plt>
    0x26fe8ca: test   rax,rax
    0x26fe8cd: je     26fe99c
    0x26fe8d3: mov    QWORD PTR [rsp+0x28],rax
    0x26fe8d8: add    rbx,0x40
    0x26fe8dc: mov    rdi,rbx
    0x26fe8df: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fe8e4: test   rax,rax
    0x26fe8e7: mov    QWORD PTR [rsp+0x30],r13
    0x26fe8ec: je     26fe8fb
    0x26fe8ee: mov    rdi,rbx
    0x26fe8f1: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fe8f6: mov    r13d,DWORD PTR [rax]
    0x26fe8f9: jmp    26fe8fe
    0x26fe8fb: xor    r13d,r13d
    0x26fe8fe: mov    rdi,r15
    0x26fe901: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe906: mov    ebx,eax
    0x26fe908: mov    rdi,r12
    0x26fe90b: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26fe910: mov    ebp,eax
    0x26fe912: mov    rdi,r14
    0x26fe915: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fe91a: mov    DWORD PTR [rsp],r13d
    0x26fe91e: lea    rdi,[rsp+0x38]
    0x26fe923: mov    rsi,QWORD PTR [rsp+0x28]
    0x26fe928: mov    edx,ebx
    0x26fe92a: mov    ecx,ebp
    0x26fe92c: mov    r8d,DWORD PTR [rsp+0x14]
    0x26fe931: mov    r9d,eax
    0x26fe934: call   1e66590 <GameCore::AI::Control::DiplomaticActionContract::Initialize(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, unsigned int, int)@plt>
    0x26fe939: lea    rdi,[rsp+0x18]
    0x26fe93e: lea    rsi,[rsp+0x38]
    0x26fe943: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26fe948: lea    rdi,[rsp+0x38]
    0x26fe94d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe952: mov    rdi,r15
    0x26fe955: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26fe95a: lea    rsi,[rsp+0x18]
    0x26fe95f: mov    rdi,rax
    0x26fe962: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26fe967: mov    rbp,QWORD PTR [rsp+0x30]
    0x26fe96c: lea    rsi,[rsp+0x18]
    0x26fe971: mov    rdi,r14
    0x26fe974: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26fe979: mov    rdi,rbp
    0x26fe97c: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe981: test   rax,rax
    0x26fe984: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fe989: je     26fe99c
    0x26fe98b: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26fe990: mov    ebx,eax
    0x26fe992: mov    rdi,rbp
    0x26fe995: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26fe99a: mov    DWORD PTR [rax],ebx
    0x26fe99c: lea    rdi,[rsp+0x18]
    0x26fe9a1: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe9a6: jmp    26fe788
    0x26fe9ab: mov    rbx,rax
    0x26fe9ae: lea    rdi,[rsp+0x38]
    0x26fe9b3: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe9b8: jmp    26fe9c3
    0x26fe9ba: jmp    26fe9c0
    0x26fe9bc: jmp    26fe9c0
    0x26fe9be: jmp    26fe9c0
    0x26fe9c0: mov    rbx,rax
    0x26fe9c3: lea    rdi,[rsp+0x18]
    0x26fe9c8: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fe9cd: mov    rdi,rbx
    0x26fe9d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fe750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationIsReadyNode
// XP2 pending 0x26fe440
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationIsReadyNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fe440: push   rax
    0x26fe441: mov    rdi,r8
    0x26fe444: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fe449: test   rax,rax
    0x26fe44c: je     26fe463
    0x26fe44e: mov    rdi,rax
    0x26fe451: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x26fe456: xor    al,0x1
    0x26fe458: movzx  eax,al
    0x26fe45b: lea    eax,[rax+rax*1]
    0x26fe45e: add    eax,0x1
    0x26fe461: pop    rcx
    0x26fe462: ret
    0x26fe463: mov    eax,0x4
    0x26fe468: pop    rcx
    0x26fe469: ret
    */
    throw "TODO: reconstruct 0x26fe440";
}
// XP2 pending 0x26fe470
const char * GameCore::AI::BehaviorTree::OperationIsReadyNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe470: push   rbx
    0x26fe471: mov    rbx,rcx
    0x26fe474: cmp    esi,0x1
    0x26fe477: lea    rax,[rip+0x889d58]        # 2f881d6 <GameSummaryRepository_CurrentVersion+0xb66>
    0x26fe47e: lea    rdx,[rip+0x87dbef]        # 2f7c074 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x804>
    0x26fe485: cmove  rdx,rax
    0x26fe489: lea    rsi,[rip+0x808c66]        # 2f070f6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0xf6>
    0x26fe490: xor    eax,eax
    0x26fe492: mov    rdi,rbx
    0x26fe495: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fe49a: mov    rdi,rbx
    0x26fe49d: pop    rbx
    0x26fe49e: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26fe470";
}
// XP2 pending 0x26fe4b0
void GameCore::AI::BehaviorTree::OperationIsReadyNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe4b0: mov    rdi,rsi
    0x26fe4b3: jmp    1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    */
    throw "TODO: reconstruct 0x26fe4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationMakeFormation
// XP2 pending 0x26fc9a0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationMakeFormation::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fc9a0: push   rax
    0x26fc9a1: mov    rdi,rdx
    0x26fc9a4: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fc9a9: xor    ecx,ecx
    0x26fc9ab: test   rax,rax
    0x26fc9ae: sete   cl
    0x26fc9b1: lea    eax,[rcx+rcx*2]
    0x26fc9b4: add    eax,0x1
    0x26fc9b7: pop    rcx
    0x26fc9b8: ret
    */
    throw "TODO: reconstruct 0x26fc9a0";
}
// XP2 pending 0x26fc9c0
const char * GameCore::AI::BehaviorTree::OperationMakeFormation::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fc9c0: mov    rdi,rcx
    0x26fc9c3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26fc9c0";
}
// XP2 pending 0x26fc9d0
void GameCore::AI::BehaviorTree::OperationMakeFormation::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fc9d0: push   rbp
    0x26fc9d1: push   r15
    0x26fc9d3: push   r14
    0x26fc9d5: push   r13
    0x26fc9d7: push   r12
    0x26fc9d9: push   rbx
    0x26fc9da: sub    rsp,0x88
    0x26fc9e1: mov    rbp,rcx
    0x26fc9e4: mov    rbx,rsi
    0x26fc9e7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fc9ec: mov    QWORD PTR [rsp+0x48],rax
    0x26fc9f1: mov    rdi,rbx
    0x26fc9f4: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fc9f9: mov    r14,rax
    0x26fc9fc: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fca01: mov    rcx,QWORD PTR [rax]
    0x26fca04: mov    esi,0x52137a3f
    0x26fca09: mov    rdi,rax
    0x26fca0c: call   QWORD PTR [rcx+0x48]
    0x26fca0f: mov    QWORD PTR [rsp+0x18],rax
    0x26fca14: mov    rdi,r14
    0x26fca17: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fca1c: mov    rbx,rax
    0x26fca1f: mov    QWORD PTR [rsp+0x30],r14
    0x26fca24: mov    rdi,r14
    0x26fca27: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fca2c: mov    QWORD PTR [rsp+0x78],rax
    0x26fca31: cmp    rbx,rax
    0x26fca34: je     26fcf64
    0x26fca3a: lea    r15,[rsp+0x8]
    0x26fca3f: lea    r13,[rsp+0x50]
    0x26fca44: mov    QWORD PTR [rsp+0x10],rbp
    0x26fca49: nop    DWORD PTR [rax+0x0]
    0x26fca50: mov    rdi,rbx
    0x26fca53: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fca58: mov    r14,rax
    0x26fca5b: mov    rdi,rbx
    0x26fca5e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fca63: mov    QWORD PTR [rsp+0x80],rax
    0x26fca6b: cmp    r14,rax
    0x26fca6e: je     26fcf52
    0x26fca74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fca80: mov    rdi,rbp
    0x26fca83: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fca88: mov    esi,DWORD PTR [r14]
    0x26fca8b: mov    rdi,rax
    0x26fca8e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fca93: mov    r12,rax
    0x26fca96: test   r12,r12
    0x26fca99: je     26fcf40
    0x26fca9f: mov    rdi,r12
    0x26fcaa2: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fcaa7: test   al,al
    0x26fcaa9: jne    26fcf40
    0x26fcaaf: mov    rdi,r12
    0x26fcab2: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x26fcab7: test   al,al
    0x26fcab9: je     26fcf40
    0x26fcabf: mov    rdi,r15
    0x26fcac2: mov    rsi,r12
    0x26fcac5: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fcaca: xor    esi,esi
    0x26fcacc: mov    rdi,r13
    0x26fcacf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fcad4: mov    rdi,r15
    0x26fcad7: mov    rsi,r13
    0x26fcada: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fcadf: test   al,al
    0x26fcae1: je     26fcf40
    0x26fcae7: mov    rdi,r12
    0x26fcaea: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcaef: cmp    eax,0x2
    0x26fcaf2: je     26fcf40
    0x26fcaf8: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x26fcafd: mov    QWORD PTR [rsp],rax
    0x26fcb01: mov    rdi,rbp
    0x26fcb04: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcb09: mov    QWORD PTR [rsp+0x20],rbx
    0x26fcb0e: mov    r13d,eax
    0x26fcb11: mov    rdi,r12
    0x26fcb14: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fcb19: mov    r15d,eax
    0x26fcb1c: mov    rdi,r12
    0x26fcb1f: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcb24: cmp    eax,0x1
    0x26fcb27: mov    ecx,0x2
    0x26fcb2c: sbb    ecx,0x0
    0x26fcb2f: xor    r8d,r8d
    0x26fcb32: mov    rdi,QWORD PTR [rsp]
    0x26fcb36: mov    esi,r13d
    0x26fcb39: lea    r13,[rsp+0x50]
    0x26fcb3e: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcb43: mov    edx,r15d
    0x26fcb46: lea    r15,[rsp+0x8]
    0x26fcb4b: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x26fcb50: test   al,al
    0x26fcb52: je     26fcf40
    0x26fcb58: lea    rdi,[rsp+0x28]
    0x26fcb5d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fcb62: mov    rdi,rbx
    0x26fcb65: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fcb6a: mov    r15,rax
    0x26fcb6d: mov    rdi,rbx
    0x26fcb70: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fcb75: mov    r13,rax
    0x26fcb78: cmp    r15,r13
    0x26fcb7b: je     26fcc3f
    0x26fcb81: mov    DWORD PTR [rsp],0xffffffff
    0x26fcb88: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fcb90: mov    eax,DWORD PTR [r15]
    0x26fcb93: cmp    eax,DWORD PTR [r14]
    0x26fcb96: je     26fcc30
    0x26fcb9c: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcba1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fcba6: mov    esi,DWORD PTR [r15]
    0x26fcba9: mov    rdi,rax
    0x26fcbac: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fcbb1: mov    rbp,rax
    0x26fcbb4: test   rbp,rbp
    0x26fcbb7: je     26fcc30
    0x26fcbb9: mov    rdi,rbp
    0x26fcbbc: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fcbc1: mov    ebx,eax
    0x26fcbc3: mov    rdi,r12
    0x26fcbc6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fcbcb: cmp    ebx,eax
    0x26fcbcd: jne    26fcc30
    0x26fcbcf: mov    rdi,rbp
    0x26fcbd2: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcbd7: mov    ebx,eax
    0x26fcbd9: mov    rdi,r12
    0x26fcbdc: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcbe1: cmp    ebx,eax
    0x26fcbe3: jg     26fcc30
    0x26fcbe5: mov    rdi,r12
    0x26fcbe8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcbed: mov    rbx,rax
    0x26fcbf0: mov    rdi,rbp
    0x26fcbf3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcbf8: mov    rdi,QWORD PTR [rsp+0x48]
    0x26fcbfd: mov    rsi,rbx
    0x26fcc00: mov    rdx,rax
    0x26fcc03: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fcc08: mov    ebx,eax
    0x26fcc0a: cmp    DWORD PTR [rsp],0x0
    0x26fcc0e: js     26fcc15
    0x26fcc10: cmp    ebx,DWORD PTR [rsp]
    0x26fcc13: jge    26fcc30
    0x26fcc15: mov    rdi,rbp
    0x26fcc18: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcc1d: mov    rax,QWORD PTR [rax]
    0x26fcc20: mov    QWORD PTR [rsp+0x28],rax
    0x26fcc25: mov    DWORD PTR [rsp],ebx
    0x26fcc28: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fcc30: add    r15,0x4
    0x26fcc34: cmp    r13,r15
    0x26fcc37: jne    26fcb90
    0x26fcc3d: jmp    26fcc46
    0x26fcc3f: mov    DWORD PTR [rsp],0xffffffff
    0x26fcc46: lea    rdi,[rsp+0x28]
    0x26fcc4b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fcc50: test   al,al
    0x26fcc52: mov    rbp,QWORD PTR [rsp+0x10]
    0x26fcc57: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcc5c: lea    r15,[rsp+0x8]
    0x26fcc61: lea    r13,[rsp+0x50]
    0x26fcc66: je     26fcf40
    0x26fcc6c: cmp    DWORD PTR [rsp],0x2
    0x26fcc70: jl     26fcf26
    0x26fcc76: lea    rbp,[rsp+0x38]
    0x26fcc7b: mov    rdi,rbp
    0x26fcc7e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fcc83: mov    rdi,r12
    0x26fcc86: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcc8b: lea    rdi,[rsp+0x70]
    0x26fcc90: mov    rsi,rax
    0x26fcc93: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fcc98: mov    rdi,r12
    0x26fcc9b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fcca0: mov    edx,0x2
    0x26fcca5: xor    ecx,ecx
    0x26fcca7: mov    r8d,0x1
    0x26fccad: mov    rdi,rax
    0x26fccb0: lea    rsi,[rsp+0x28]
    0x26fccb5: mov    r9,rbp
    0x26fccb8: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fccbd: test   al,al
    0x26fccbf: je     26fcdac
    0x26fccc5: lea    rdi,[rsp+0x38]
    0x26fccca: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fcccf: test   al,al
    0x26fccd1: je     26fcdac
    0x26fccd7: mov    esi,DWORD PTR [rsp+0x38]
    0x26fccdb: mov    edx,DWORD PTR [rsp+0x3c]
    0x26fccdf: xor    ecx,ecx
    0x26fcce1: mov    rdi,r13
    0x26fcce4: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fcce9: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fccee: mov    rbp,QWORD PTR [rax]
    0x26fccf1: xor    ecx,ecx
    0x26fccf3: mov    rdi,rax
    0x26fccf6: mov    rsi,r12
    0x26fccf9: lea    rdx,[rsp+0x50]
    0x26fccfe: call   QWORD PTR [rbp+0x68]
    0x26fcd01: mov    rax,QWORD PTR [rsp+0x18]
    0x26fcd06: mov    rax,QWORD PTR [rax]
    0x26fcd09: mov    rax,QWORD PTR [rax+0x10]
    0x26fcd0d: mov    QWORD PTR [rsp],rax
    0x26fcd11: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fcd16: mov    rdi,rax
    0x26fcd19: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fcd1e: mov    DWORD PTR [rsp+0x44],eax
    0x26fcd22: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcd27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcd2c: mov    DWORD PTR [rsp+0x40],eax
    0x26fcd30: mov    rdi,QWORD PTR [rsp+0x30]
    0x26fcd35: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fcd3a: mov    rdi,rax
    0x26fcd3d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fcd42: mov    rbp,rax
    0x26fcd45: mov    r15d,DWORD PTR [rsp+0x70]
    0x26fcd4a: mov    ebx,DWORD PTR [rsp+0x74]
    0x26fcd4e: mov    rdi,r12
    0x26fcd51: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcd56: mov    r13d,DWORD PTR [rax]
    0x26fcd59: mov    rdi,r12
    0x26fcd5c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcd61: mov    r10d,DWORD PTR [rax+0x4]
    0x26fcd65: sub    rsp,0x8
    0x26fcd69: mov    eax,0x0
    0x26fcd6e: mov    rdi,QWORD PTR [rsp+0x20]
    0x26fcd73: lea    rsi,[rip+0x80a495]        # 2f0720f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x20f>
    0x26fcd7a: mov    edx,DWORD PTR [rsp+0x4c]
    0x26fcd7e: mov    ecx,DWORD PTR [rsp+0x48]
    0x26fcd82: mov    r8,rbp
    0x26fcd85: mov    r9d,r15d
    0x26fcd88: push   r10
    0x26fcd8a: push   r13
    0x26fcd8c: push   rbx
    0x26fcd8d: call   QWORD PTR [rsp+0x20]
    0x26fcd91: add    rsp,0x20
    0x26fcd95: lea    r13,[rsp+0x50]
    0x26fcd9a: mov    rdi,r13
    0x26fcd9d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fcda2: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcda7: lea    r15,[rsp+0x8]
    0x26fcdac: mov    rdi,r12
    0x26fcdaf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fcdb4: mov    rdi,QWORD PTR [rsp+0x48]
    0x26fcdb9: mov    rsi,rax
    0x26fcdbc: lea    rdx,[rsp+0x28]
    0x26fcdc1: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fcdc6: cmp    eax,0x1
    0x26fcdc9: jne    26fcf21
    0x26fcdcf: mov    rdi,r13
    0x26fcdd2: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fcdd7: mov    rdi,r12
    0x26fcdda: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x26fcddf: test   eax,eax
    0x26fcde1: je     26fce5d
    0x26fcde3: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcde8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcded: mov    ebx,eax
    0x26fcdef: mov    rdi,r12
    0x26fcdf2: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fcdf7: mov    edi,ebx
    0x26fcdf9: mov    esi,eax
    0x26fcdfb: lea    rdx,[rsp+0x50]
    0x26fce00: call   1f757e0 <GameCore::Unit::Commands::FormArmy::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26fce05: mov    rax,QWORD PTR [rsp+0x18]
    0x26fce0a: mov    rax,QWORD PTR [rax]
    0x26fce0d: mov    r13,QWORD PTR [rax+0x10]
    0x26fce11: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fce16: mov    rdi,rax
    0x26fce19: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fce1e: mov    r15d,eax
    0x26fce21: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fce26: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fce2b: mov    ebp,eax
    0x26fce2d: mov    rdi,QWORD PTR [rsp+0x30]
    0x26fce32: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fce37: mov    rdi,rax
    0x26fce3a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fce3f: mov    rbx,rax
    0x26fce42: xor    eax,eax
    0x26fce44: mov    rdi,QWORD PTR [rsp+0x18]
    0x26fce49: lea    rsi,[rip+0x80a427]        # 2f07277 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x277>
    0x26fce50: mov    edx,r15d
    0x26fce53: mov    ecx,ebp
    0x26fce55: mov    r8,rbx
    0x26fce58: call   r13
    0x26fce5b: jmp    26fced5
    0x26fce5d: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fce62: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fce67: mov    ebx,eax
    0x26fce69: mov    rdi,r12
    0x26fce6c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fce71: mov    edi,ebx
    0x26fce73: mov    esi,eax
    0x26fce75: lea    rdx,[rsp+0x50]
    0x26fce7a: call   1e657f0 <GameCore::Unit::Commands::FormCorps::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26fce7f: mov    rax,QWORD PTR [rsp+0x18]
    0x26fce84: mov    rax,QWORD PTR [rax]
    0x26fce87: mov    r13,QWORD PTR [rax+0x10]
    0x26fce8b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fce90: mov    rdi,rax
    0x26fce93: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fce98: mov    r15d,eax
    0x26fce9b: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fcea0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fcea5: mov    ebp,eax
    0x26fcea7: mov    rdi,QWORD PTR [rsp+0x30]
    0x26fceac: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fceb1: mov    rdi,rax
    0x26fceb4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fceb9: mov    rbx,rax
    0x26fcebc: xor    eax,eax
    0x26fcebe: mov    rdi,QWORD PTR [rsp+0x18]
    0x26fcec3: lea    rsi,[rip+0x80a37d]        # 2f07247 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x247>
    0x26fceca: mov    edx,r15d
    0x26fcecd: mov    ecx,ebp
    0x26fcecf: mov    r8,rbx
    0x26fced2: call   r13
    0x26fced5: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fceda: mov    rbp,QWORD PTR [rax]
    0x26fcedd: xor    ecx,ecx
    0x26fcedf: xor    r8d,r8d
    0x26fcee2: mov    rdi,rax
    0x26fcee5: mov    rsi,r12
    0x26fcee8: lea    rdx,[rsp+0x50]
    0x26fceed: call   QWORD PTR [rbp+0x50]
    0x26fcef0: test   al,al
    0x26fcef2: je     26fcf0a
    0x26fcef4: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fcef9: mov    rcx,QWORD PTR [rax]
    0x26fcefc: mov    rdi,rax
    0x26fceff: mov    rsi,r12
    0x26fcf02: lea    rdx,[rsp+0x50]
    0x26fcf07: call   QWORD PTR [rcx+0x60]
    0x26fcf0a: lea    r13,[rsp+0x50]
    0x26fcf0f: mov    rdi,r13
    0x26fcf12: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fcf17: mov    rbx,QWORD PTR [rsp+0x20]
    0x26fcf1c: lea    r15,[rsp+0x8]
    0x26fcf21: mov    rbp,QWORD PTR [rsp+0x10]
    0x26fcf26: mov    esi,0x1
    0x26fcf2b: mov    rdi,r12
    0x26fcf2e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26fcf33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fcf40: add    r14,0x4
    0x26fcf44: cmp    r14,QWORD PTR [rsp+0x80]
    0x26fcf4c: jne    26fca80
    0x26fcf52: add    rbx,0x118
    0x26fcf59: cmp    rbx,QWORD PTR [rsp+0x78]
    0x26fcf5e: jne    26fca50
    0x26fcf64: add    rsp,0x88
    0x26fcf6b: pop    rbx
    0x26fcf6c: pop    r12
    0x26fcf6e: pop    r13
    0x26fcf70: pop    r14
    0x26fcf72: pop    r15
    0x26fcf74: pop    rbp
    0x26fcf75: ret
    0x26fcf76: mov    rbx,rax
    0x26fcf79: lea    rdi,[rsp+0x50]
    0x26fcf7e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fcf83: jmp    26fcf92
    0x26fcf85: mov    rbx,rax
    0x26fcf88: lea    rdi,[rsp+0x50]
    0x26fcf8d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fcf92: mov    rdi,rbx
    0x26fcf95: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fc9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationMoveNode
// XP2 pending 0x26fa1d0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fa1d0: push   rbp
    0x26fa1d1: push   r15
    0x26fa1d3: push   r14
    0x26fa1d5: push   r13
    0x26fa1d7: push   r12
    0x26fa1d9: push   rbx
    0x26fa1da: sub    rsp,0x1a8
    0x26fa1e1: mov    r14,rdx
    0x26fa1e4: mov    QWORD PTR [rsp+0x88],rsi
    0x26fa1ec: mov    r12,rdi
    0x26fa1ef: mov    BYTE PTR [r12+0x70],0x0
    0x26fa1f5: mov    rdi,r14
    0x26fa1f8: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fa1fd: mov    r15,rax
    0x26fa200: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fa205: mov    QWORD PTR [rsp+0x60],rax
    0x26fa20a: lea    rbx,[r12+0x30]
    0x26fa20f: mov    rdi,rbx
    0x26fa212: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa217: test   rax,rax
    0x26fa21a: je     26fa228
    0x26fa21c: mov    rdi,rbx
    0x26fa21f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa224: mov    eax,DWORD PTR [rax]
    0x26fa226: jmp    26fa22d
    0x26fa228: mov    eax,0x1
    0x26fa22d: mov    DWORD PTR [rsp+0x54],eax
    0x26fa231: lea    rbx,[r12+0x10]
    0x26fa236: mov    rdi,rbx
    0x26fa239: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa23e: test   rax,rax
    0x26fa241: je     26fa25b
    0x26fa243: mov    rdi,rbx
    0x26fa246: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa24b: mov    eax,DWORD PTR [rax]
    0x26fa24d: test   eax,eax
    0x26fa24f: jns    26fa25d
    0x26fa251: mov    ebx,0x4
    0x26fa256: jmp    26fb670
    0x26fa25b: xor    eax,eax
    0x26fa25d: mov    DWORD PTR [rsp+0x6c],eax
    0x26fa261: cmp    DWORD PTR [r12+0x7c],0x0
    0x26fa267: jne    26fa359
    0x26fa26d: mov    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa276: lea    rbx,[r12+0x40]
    0x26fa27b: mov    rdi,rbx
    0x26fa27e: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fa283: test   rax,rax
    0x26fa286: je     26fa359
    0x26fa28c: mov    rdi,rbx
    0x26fa28f: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fa294: test   rax,rax
    0x26fa297: mov    QWORD PTR [rsp+0x78],r14
    0x26fa29c: je     26fa2b8
    0x26fa29e: mov    rdi,rbx
    0x26fa2a1: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fa2a6: mov    rdi,rax
    0x26fa2a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fa2ae: mov    rdi,rax
    0x26fa2b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26fa2b6: jmp    26fa2bd
    0x26fa2b8: mov    eax,0xffffffff
    0x26fa2bd: mov    QWORD PTR [rsp+0x38],r15
    0x26fa2c2: mov    DWORD PTR [rsp+0xb8],eax
    0x26fa2c9: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26fa2ce: mov    r14,rax
    0x26fa2d1: mov    rdi,r14
    0x26fa2d4: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x26fa2d9: mov    rbp,rax
    0x26fa2dc: mov    rdi,r14
    0x26fa2df: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fa2e4: mov    rbx,rax
    0x26fa2e7: lea    rax,[rsp+0xb8]
    0x26fa2ef: mov    QWORD PTR [rsp+0xd0],rax
    0x26fa2f7: cmp    rbp,rbx
    0x26fa2fa: je     26fa334
    0x26fa2fc: lea    r15,[rsp+0xd0]
    0x26fa304: lea    r13,[rsp+0xa0]
    0x26fa30c: nop    DWORD PTR [rax+0x0]
    0x26fa310: mov    rax,QWORD PTR [rbp+0x0]
    0x26fa314: mov    QWORD PTR [rsp+0xa0],rax
    0x26fa31c: mov    rdi,r15
    0x26fa31f: mov    rsi,r13
    0x26fa322: call   26fe9e0 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x26fa327: test   al,al
    0x26fa329: jne    26fa334
    0x26fa32b: add    rbp,0x8
    0x26fa32f: cmp    rbx,rbp
    0x26fa332: jne    26fa310
    0x26fa334: mov    rdi,r14
    0x26fa337: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fa33c: cmp    rbp,rax
    0x26fa33f: je     26fa34f
    0x26fa341: mov    rdi,QWORD PTR [rbp+0x0]
    0x26fa345: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x26fa34a: mov    DWORD PTR [r12+0x7c],eax
    0x26fa34f: mov    r14,QWORD PTR [rsp+0x78]
    0x26fa354: mov    r15,QWORD PTR [rsp+0x38]
    0x26fa359: cmp    DWORD PTR [r12+0x78],0x0
    0x26fa35f: jne    26fa399
    0x26fa361: mov    rdi,r15
    0x26fa364: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fa369: mov    rbx,rax
    0x26fa36c: mov    rdi,r15
    0x26fa36f: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fa374: mov    rbp,rax
    0x26fa377: cmp    rbx,rbp
    0x26fa37a: je     26fa399
    0x26fa37c: nop    DWORD PTR [rax+0x0]
    0x26fa380: mov    rdi,rbx
    0x26fa383: call   1f9ef30 <GameCore::AI::Operation::OperationTeam::AddUnitList()@plt>
    0x26fa388: mov    DWORD PTR [r12+0x78],eax
    0x26fa38d: add    rbx,0x118
    0x26fa394: cmp    rbp,rbx
    0x26fa397: jne    26fa380
    0x26fa399: cmp    DWORD PTR [r12+0x74],0x0
    0x26fa39f: jne    26fa3d9
    0x26fa3a1: mov    rdi,r15
    0x26fa3a4: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fa3a9: mov    rbx,rax
    0x26fa3ac: mov    rdi,r15
    0x26fa3af: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fa3b4: mov    rbp,rax
    0x26fa3b7: cmp    rbx,rbp
    0x26fa3ba: je     26fa3d9
    0x26fa3bc: nop    DWORD PTR [rax+0x0]
    0x26fa3c0: mov    rdi,rbx
    0x26fa3c3: call   1f9ef30 <GameCore::AI::Operation::OperationTeam::AddUnitList()@plt>
    0x26fa3c8: mov    DWORD PTR [r12+0x74],eax
    0x26fa3cd: add    rbx,0x118
    0x26fa3d4: cmp    rbp,rbx
    0x26fa3d7: jne    26fa3c0
    0x26fa3d9: mov    rdi,r15
    0x26fa3dc: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fa3e1: mov    r13,rax
    0x26fa3e4: mov    rdi,r15
    0x26fa3e7: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fa3ec: cmp    r13,rax
    0x26fa3ef: je     26fb662
    0x26fa3f5: lea    rcx,[r12+0x20]
    0x26fa3fa: mov    QWORD PTR [rsp+0x108],rcx
    0x26fa402: lea    rcx,[r12+0x50]
    0x26fa407: mov    QWORD PTR [rsp+0xf8],rcx
    0x26fa40f: mov    cl,0x1
    0x26fa411: mov    DWORD PTR [rsp+0x84],ecx
    0x26fa418: xor    ecx,ecx
    0x26fa41a: mov    QWORD PTR [rsp+0x70],rcx
    0x26fa41f: lea    rbp,[rsp+0xa0]
    0x26fa427: mov    QWORD PTR [rsp+0x100],rax
    0x26fa42f: mov    rdi,r15
    0x26fa432: call   1ee2a40 <GameCore::AI::Operation::Operation::IsEmergencyOperation() const@plt>
    0x26fa437: movzx  edx,al
    0x26fa43a: mov    rdi,r13
    0x26fa43d: mov    rsi,QWORD PTR [rsp+0x88]
    0x26fa445: call   1f3fb00 <GameCore::AI::Operation::OperationTeam::IsReady(GameCore::Player::Instance const*, bool) const@plt>
    0x26fa44a: test   al,al
    0x26fa44c: je     26fa45e
    0x26fa44e: mov    rdi,r13
    0x26fa451: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26fa456: test   eax,eax
    0x26fa458: je     26faaf9
    0x26fa45e: mov    rdi,r12
    0x26fa461: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa466: test   rax,rax
    0x26fa469: mov    DWORD PTR [rsp+0x2c],ebx
    0x26fa46d: je     26fa480
    0x26fa46f: mov    rdi,r12
    0x26fa472: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa477: mov    esi,DWORD PTR [rax]
    0x26fa479: jmp    26fa485
    0x26fa47b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fa480: mov    esi,0x1
    0x26fa485: mov    rdi,r13
    0x26fa488: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fa48d: lea    rbx,[rsp+0x30]
    0x26fa492: mov    rdi,rbx
    0x26fa495: mov    rsi,rax
    0x26fa498: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa49d: mov    rdi,rbx
    0x26fa4a0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fa4a5: test   al,al
    0x26fa4a7: je     26fb631
    0x26fa4ad: mov    rdi,rbp
    0x26fa4b0: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fa4b5: mov    esi,DWORD PTR [r12+0x78]
    0x26fa4ba: test   esi,esi
    0x26fa4bc: je     26fa510
    0x26fa4be: mov    rdi,r13
    0x26fa4c1: call   1e7c920 <GameCore::AI::Operation::OperationTeam::HasUnitList(unsigned int) const@plt>
    0x26fa4c6: test   al,al
    0x26fa4c8: je     26fa510
    0x26fa4ca: mov    esi,DWORD PTR [r12+0x78]
    0x26fa4cf: mov    rdi,r13
    0x26fa4d2: call   1f54c00 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int)@plt>
    0x26fa4d7: mov    rdi,rbp
    0x26fa4da: mov    rsi,rax
    0x26fa4dd: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26fa4e2: mov    esi,DWORD PTR [r12+0x78]
    0x26fa4e7: mov    rdi,r13
    0x26fa4ea: call   1e014c0 <GameCore::AI::Operation::OperationTeam::GetUnitListLocation(unsigned int)@plt>
    0x26fa4ef: mov    rdi,rax
    0x26fa4f2: lea    rsi,[rsp+0x30]
    0x26fa4f7: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fa4fc: test   al,al
    0x26fa4fe: je     26fa557
    0x26fa500: lea    rdi,[rsp+0xa0]
    0x26fa508: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26fa50d: jmp    26fa557
    0x26fa50f: nop
    0x26fa510: mov    rdi,r13
    0x26fa513: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26fa518: mov    rbx,rax
    0x26fa51b: mov    rdi,r13
    0x26fa51e: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26fa523: mov    rbp,rax
    0x26fa526: cmp    rbx,rbp
    0x26fa529: je     26fa557
    0x26fa52b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fa530: mov    eax,DWORD PTR [rbx]
    0x26fa532: mov    DWORD PTR [rsp+0xd0],eax
    0x26fa539: lea    rdi,[rsp+0xa0]
    0x26fa541: lea    rsi,[rsp+0xd0]
    0x26fa549: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26fa54e: add    rbx,0x4
    0x26fa552: cmp    rbp,rbx
    0x26fa555: jne    26fa530
    0x26fa557: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fa55f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fa564: lea    rbp,[rsp+0xa0]
    0x26fa56c: test   rax,rax
    0x26fa56f: je     26fa583
    0x26fa571: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fa579: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fa57e: cmp    BYTE PTR [rax],0x0
    0x26fa581: jne    26fa5b3
    0x26fa583: mov    rdi,r13
    0x26fa586: call   1e9cfb0 <GameCore::AI::Operation::OperationTeam::GetNewUnits() const@plt>
    0x26fa58b: mov    rdi,rax
    0x26fa58e: call   1e581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x26fa593: mov    rbx,rax
    0x26fa596: mov    rdi,r13
    0x26fa599: call   1e9cfb0 <GameCore::AI::Operation::OperationTeam::GetNewUnits() const@plt>
    0x26fa59e: mov    rdi,rax
    0x26fa5a1: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fa5a6: mov    rdi,rbp
    0x26fa5a9: mov    rsi,rbx
    0x26fa5ac: mov    edx,eax
    0x26fa5ae: call   1e74200 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const*, unsigned int)@plt>
    0x26fa5b3: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa5b9: sete   BYTE PTR [rsp+0x2b]
    0x26fa5be: lea    rbx,[rsp+0xb8]
    0x26fa5c6: mov    rdi,rbx
    0x26fa5c9: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fa5ce: mov    rdi,r13
    0x26fa5d1: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26fa5d6: mov    esi,eax
    0x26fa5d8: mov    rdi,rbx
    0x26fa5db: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fa5e0: mov    QWORD PTR [rsp+0x78],r14
    0x26fa5e5: mov    rdi,r13
    0x26fa5e8: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26fa5ed: mov    r14,rax
    0x26fa5f0: mov    QWORD PTR [rsp+0x38],r15
    0x26fa5f5: mov    rdi,r13
    0x26fa5f8: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26fa5fd: mov    r15,rax
    0x26fa600: cmp    r14,r15
    0x26fa603: mov    QWORD PTR [rsp+0xf0],r13
    0x26fa60b: je     26faabd
    0x26fa611: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fa620: mov    ebp,DWORD PTR [r14]
    0x26fa623: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fa62b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fa630: mov    rdi,rax
    0x26fa633: mov    esi,ebp
    0x26fa635: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fa63a: mov    QWORD PTR [rsp+0x58],rax
    0x26fa63f: test   rax,rax
    0x26fa642: je     26faab0
    0x26fa648: mov    rdi,rax
    0x26fa64b: call   1f2eec0 <GameCore::Unit::Instance::GetMovementModifiers() const@plt>
    0x26fa650: mov    rdi,rax
    0x26fa653: call   1e74ca0 <GameCore::Unit::MovementModifiers::CanParadrop() const@plt>
    0x26fa658: test   al,al
    0x26fa65a: jne    26faab0
    0x26fa660: lea    r13,[rsp+0xa0]
    0x26fa668: mov    rdi,r13
    0x26fa66b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fa670: mov    rbx,rax
    0x26fa673: mov    rdi,r13
    0x26fa676: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa67b: cmp    rbx,rax
    0x26fa67e: je     26fa69f
    0x26fa680: mov    r13,QWORD PTR [rsp+0xf0]
    0x26fa688: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fa690: cmp    DWORD PTR [rbx],ebp
    0x26fa692: je     26fa6a7
    0x26fa694: add    rbx,0x4
    0x26fa698: cmp    rax,rbx
    0x26fa69b: jne    26fa690
    0x26fa69d: jmp    26fa6a7
    0x26fa69f: mov    r13,QWORD PTR [rsp+0xf0]
    0x26fa6a7: lea    rdi,[rsp+0xa0]
    0x26fa6af: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa6b4: cmp    rbx,rax
    0x26fa6b7: je     26fa75e
    0x26fa6bd: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa6c3: je     26faab0
    0x26fa6c9: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa6ce: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fa6d3: mov    esi,DWORD PTR [r12+0x7c]
    0x26fa6d8: mov    edi,eax
    0x26fa6da: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fa6df: test   al,al
    0x26fa6e1: je     26fa770
    0x26fa6e7: lea    r13,[rsp+0xa0]
    0x26fa6ef: mov    rdi,r13
    0x26fa6f2: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fa6f7: mov    rbx,rax
    0x26fa6fa: mov    rdi,r13
    0x26fa6fd: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa702: mov    rbp,rax
    0x26fa705: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa70a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fa70f: mov    DWORD PTR [rsp+0xd0],eax
    0x26fa716: mov    rdi,rbx
    0x26fa719: mov    rsi,rbp
    0x26fa71c: lea    rdx,[rsp+0xd0]
    0x26fa724: call   1fa6f40 <unsigned int* std::__1::remove<unsigned int*, unsigned int>(unsigned int*, unsigned int*, unsigned int const&)@plt>
    0x26fa729: mov    rbx,rax
    0x26fa72c: mov    rdi,r13
    0x26fa72f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa734: mov    rdi,r13
    0x26fa737: mov    rsi,rbx
    0x26fa73a: mov    rdx,rax
    0x26fa73d: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fa742: mov    al,0x1
    0x26fa744: mov    QWORD PTR [rsp+0x70],rax
    0x26fa749: mov    r13,QWORD PTR [rsp+0xf0]
    0x26fa751: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa757: jne    26fa77c
    0x26fa759: jmp    26faab0
    0x26fa75e: lea    rdi,[rsp+0xb8]
    0x26fa766: lea    rsi,[rsp+0x58]
    0x26fa76b: call   1f195d0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const* const&)@plt>
    0x26fa770: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa776: je     26faab0
    0x26fa77c: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa781: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fa786: mov    esi,DWORD PTR [r12+0x7c]
    0x26fa78b: mov    edi,eax
    0x26fa78d: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fa792: test   al,al
    0x26fa794: je     26faab0
    0x26fa79a: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa79f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fa7a4: mov    rdi,rax
    0x26fa7a7: lea    rsi,[rsp+0x30]
    0x26fa7ac: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fa7b1: test   al,al
    0x26fa7b3: je     26fa7f1
    0x26fa7b5: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa7ba: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fa7bf: mov    rbx,rax
    0x26fa7c2: lea    rdi,[rsp+0x148]
    0x26fa7ca: lea    rsi,[rsp+0x30]
    0x26fa7cf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa7d4: mov    edx,0x14
    0x26fa7d9: mov    rdi,rbx
    0x26fa7dc: lea    rsi,[rsp+0x148]
    0x26fa7e4: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26fa7e9: test   eax,eax
    0x26fa7eb: je     26fa946
    0x26fa7f1: mov    rdi,r12
    0x26fa7f4: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa7f9: mov    BYTE PTR [rsp+0x2b],0x1
    0x26fa7fe: test   rax,rax
    0x26fa801: je     26faab0
    0x26fa807: mov    rdi,r12
    0x26fa80a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa80f: cmp    DWORD PTR [rax],0x0
    0x26fa812: jne    26faab0
    0x26fa818: mov    esi,0x1
    0x26fa81d: mov    rdi,r13
    0x26fa820: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fa825: lea    rdi,[rsp+0x110]
    0x26fa82d: mov    rsi,rax
    0x26fa830: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa835: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa83a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fa83f: mov    rdi,rax
    0x26fa842: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26fa847: mov    ebx,eax
    0x26fa849: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa84e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fa853: mov    edx,DWORD PTR [rax+0x4]
    0x26fa856: lea    rdi,[rsp+0xd0]
    0x26fa85e: mov    esi,ebx
    0x26fa860: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26fa865: lea    rdi,[rsp+0x30]
    0x26fa86a: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26fa86f: mov    edx,DWORD PTR [rsp+0x34]
    0x26fa873: lea    rdi,[rsp+0x40]
    0x26fa878: mov    esi,eax
    0x26fa87a: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26fa87f: lea    rdi,[rsp+0x110]
    0x26fa887: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26fa88c: mov    edx,DWORD PTR [rsp+0x114]
    0x26fa893: lea    rdi,[rsp+0x90]
    0x26fa89b: mov    esi,eax
    0x26fa89d: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26fa8a2: mov    esi,DWORD PTR [rsp+0xd0]
    0x26fa8a9: mov    edx,DWORD PTR [rsp+0xd4]
    0x26fa8b0: sub    esi,DWORD PTR [rsp+0x40]
    0x26fa8b4: sub    edx,DWORD PTR [rsp+0x44]
    0x26fa8b8: mov    ecx,DWORD PTR [rsp+0xd8]
    0x26fa8bf: sub    ecx,DWORD PTR [rsp+0x48]
    0x26fa8c3: lea    rdi,[rsp+0x128]
    0x26fa8cb: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x26fa8d0: mov    esi,DWORD PTR [rsp+0x40]
    0x26fa8d4: mov    edx,DWORD PTR [rsp+0x44]
    0x26fa8d8: sub    esi,DWORD PTR [rsp+0x90]
    0x26fa8df: sub    edx,DWORD PTR [rsp+0x94]
    0x26fa8e6: mov    ecx,DWORD PTR [rsp+0x48]
    0x26fa8ea: sub    ecx,DWORD PTR [rsp+0x98]
    0x26fa8f1: lea    rdi,[rsp+0x118]
    0x26fa8f9: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x26fa8fe: mov    eax,DWORD PTR [rsp+0x118]
    0x26fa905: mov    ecx,DWORD PTR [rsp+0x11c]
    0x26fa90c: imul   eax,DWORD PTR [rsp+0x128]
    0x26fa914: imul   ecx,DWORD PTR [rsp+0x12c]
    0x26fa91c: add    ecx,eax
    0x26fa91e: mov    eax,DWORD PTR [rsp+0x120]
    0x26fa925: imul   eax,DWORD PTR [rsp+0x130]
    0x26fa92d: add    eax,ecx
    0x26fa92f: mov    eax,0x1
    0x26fa934: mov    ecx,DWORD PTR [rsp+0x2c]
    0x26fa938: cmovs  ecx,eax
    0x26fa93b: jns    26faaa7
    0x26fa941: jmp    26fb4c6
    0x26fa946: mov    rdi,r12
    0x26fa949: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa94e: test   rax,rax
    0x26fa951: je     26fa964
    0x26fa953: mov    rdi,r12
    0x26fa956: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa95b: cmp    DWORD PTR [rax],0x1
    0x26fa95e: jne    26fb612
    0x26fa964: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fa969: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fa96e: test   al,al
    0x26fa970: je     26fa9cd
    0x26fa972: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fa977: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x26fa97c: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fa981: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26fa986: mov    rax,QWORD PTR [rax]
    0x26fa989: mov    QWORD PTR [rsp+0x30],rax
    0x26fa98e: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa993: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fa998: mov    rbx,rax
    0x26fa99b: lea    rdi,[rsp+0x140]
    0x26fa9a3: lea    rsi,[rsp+0x30]
    0x26fa9a8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa9ad: xor    edx,edx
    0x26fa9af: mov    rdi,rbx
    0x26fa9b2: lea    rsi,[rsp+0x140]
    0x26fa9ba: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26fa9bf: test   eax,eax
    0x26fa9c1: setne  al
    0x26fa9c4: test   al,al
    0x26fa9c6: je     26fa9d7
    0x26fa9c8: jmp    26faa8e
    0x26fa9cd: xor    eax,eax
    0x26fa9cf: test   al,al
    0x26fa9d1: jne    26faa8e
    0x26fa9d7: mov    ecx,DWORD PTR [r12+0x7c]
    0x26fa9dc: test   ecx,ecx
    0x26fa9de: jne    26faa8e
    0x26fa9e4: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa9e9: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26fa9ee: mov    ebp,0x3
    0x26fa9f3: test   rax,rax
    0x26fa9f6: je     26fb617
    0x26fa9fc: mov    rdi,QWORD PTR [rsp+0x58]
    0x26faa01: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26faa06: mov    rdi,rax
    0x26faa09: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x26faa0e: mov    rdi,rax
    0x26faa11: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x26faa16: mov    ebx,eax
    0x26faa18: mov    rdi,QWORD PTR [rsp+0x88]
    0x26faa20: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x26faa25: mov    rdi,rax
    0x26faa28: lea    rsi,[rsp+0x30]
    0x26faa2d: mov    edx,ebx
    0x26faa2f: call   1f5d0e0 <GameCore::AI::GrandStrategic::GetBestSettleLocationInArea(GameCore::PlotCoord&, unsigned int) const@plt>
    0x26faa34: test   eax,eax
    0x26faa36: jle    26fb617
    0x26faa3c: mov    rdi,QWORD PTR [rsp+0x58]
    0x26faa41: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26faa46: mov    rbx,rax
    0x26faa49: lea    rdi,[rsp+0x138]
    0x26faa51: lea    rsi,[rsp+0x30]
    0x26faa56: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26faa5b: xor    edx,edx
    0x26faa5d: mov    rdi,rbx
    0x26faa60: lea    rsi,[rsp+0x138]
    0x26faa68: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26faa6d: test   eax,eax
    0x26faa6f: je     26fb617
    0x26faa75: mov    BYTE PTR [rsp+0x2b],0x1
    0x26faa7a: mov    rdi,QWORD PTR [rsp+0x38]
    0x26faa7f: lea    rsi,[rsp+0x30]
    0x26faa84: mov    rdx,rsi
    0x26faa87: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x26faa8c: jmp    26faab0
    0x26faa8e: test   al,al
    0x26faa90: mov    eax,0x3
    0x26faa95: mov    ecx,DWORD PTR [rsp+0x2c]
    0x26faa99: cmove  ecx,eax
    0x26faa9c: mov    BYTE PTR [rsp+0x2b],0x1
    0x26faaa1: je     26fb4c6
    0x26faaa7: mov    DWORD PTR [rsp+0x2c],ecx
    0x26faaab: nop    DWORD PTR [rax+rax*1+0x0]
    0x26faab0: add    r14,0x4
    0x26faab4: cmp    r14,r15
    0x26faab7: jne    26fa620
    0x26faabd: mov    r14,QWORD PTR [rsp+0x78]
    0x26faac2: mov    rdi,r14
    0x26faac5: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x26faaca: mov    r15,QWORD PTR [rsp+0x38]
    0x26faacf: lea    rbp,[rsp+0xa0]
    0x26faad7: lea    rbx,[rsp+0xb8]
    0x26faadf: test   BYTE PTR [rsp+0x2b],0x1
    0x26faae4: jne    26fab06
    0x26faae6: xor    al,0x1
    0x26faae8: je     26fab06
    0x26faaea: mov    DWORD PTR [rsp+0x2c],0x3
    0x26faaf2: xor    ebx,ebx
    0x26faaf4: jmp    26fb5db
    0x26faaf9: mov    rax,QWORD PTR [rsp+0x100]
    0x26fab01: jmp    26fb600
    0x26fab06: mov    rdi,rbx
    0x26fab09: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fab0e: mov    r14,rax
    0x26fab11: mov    rdi,rbx
    0x26fab14: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fab19: lea    rcx,[rsp+0x60]
    0x26fab1e: mov    QWORD PTR [rsp+0xd0],rcx
    0x26fab26: mov    r15,rax
    0x26fab29: lea    rax,[rsp+0x30]
    0x26fab2e: mov    QWORD PTR [rsp+0xd8],rax
    0x26fab36: mov    rax,r15
    0x26fab39: sub    rax,r14
    0x26fab3c: mov    rbx,rax
    0x26fab3f: sar    rbx,0x3
    0x26fab43: mov    ebp,0x0
    0x26fab48: mov    r9d,0x0
    0x26fab4e: cmp    rax,0x401
    0x26fab54: jl     26fab64
    0x26fab56: mov    rdi,rbx
    0x26fab59: call   1e5ce30 <std::__1::pair<GameCore::Unit::Instance const**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance const*>(long)@plt>
    0x26fab5e: mov    rbp,rax
    0x26fab61: mov    r9,rdx
    0x26fab64: mov    rdi,r14
    0x26fab67: mov    rsi,r15
    0x26fab6a: lea    r14,[rsp+0xd0]
    0x26fab72: mov    rdx,r14
    0x26fab75: mov    rcx,rbx
    0x26fab78: mov    r8,rbp
    0x26fab7b: call   26fea00 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_1&, GameCore::Unit::Instance const**>(GameCore::Unit::Instance const**, GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_1&, std::__1::iterator_traits<GameCore::Unit::Instance const**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance const**>::value_type*, long)>
    0x26fab80: test   rbp,rbp
    0x26fab83: je     26fab8d
    0x26fab85: mov    rdi,rbp
    0x26fab88: call   1e79f60 <operator delete(void*)@plt>
    0x26fab8d: lea    rbx,[rsp+0xb8]
    0x26fab95: mov    rdi,rbx
    0x26fab98: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fab9d: test   BYTE PTR [rsp+0x84],0x1
    0x26faba5: mov    r15,QWORD PTR [rsp+0x38]
    0x26fabaa: je     26facd9
    0x26fabb0: test   eax,eax
    0x26fabb2: je     26facd9
    0x26fabb8: mov    rdi,rbx
    0x26fabbb: mov    rbx,QWORD PTR [rsp+0x60]
    0x26fabc0: xor    esi,esi
    0x26fabc2: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26fabc7: mov    rdi,QWORD PTR [rax]
    0x26fabca: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fabcf: lea    rbp,[rsp+0xa0]
    0x26fabd7: mov    rdi,rbx
    0x26fabda: mov    rsi,rax
    0x26fabdd: lea    rdx,[rsp+0x30]
    0x26fabe2: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fabe7: mov    r14d,eax
    0x26fabea: cmp    r14d,DWORD PTR [rsp+0x6c]
    0x26fabef: setle  al
    0x26fabf2: setle  BYTE PTR [r12+0x70]
    0x26fabf8: mov    bl,0x1
    0x26fabfa: jle    26fb0dd
    0x26fac00: mov    BYTE PTR [rsp+0x2a],al
    0x26fac04: xor    esi,esi
    0x26fac06: lea    rbx,[rsp+0xb8]
    0x26fac0e: mov    rdi,rbx
    0x26fac11: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26fac16: mov    r15,QWORD PTR [rax]
    0x26fac19: test   BYTE PTR [rsp+0x2b],0x1
    0x26fac1e: je     26fac77
    0x26fac20: mov    rdi,rbx
    0x26fac23: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fac28: mov    rbp,rax
    0x26fac2b: mov    rdi,rbx
    0x26fac2e: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fac33: mov    rbx,rax
    0x26fac36: mov    QWORD PTR [rsp+0xd0],r12
    0x26fac3e: cmp    rbp,rbx
    0x26fac41: je     26fac61
    0x26fac43: mov    rsi,QWORD PTR [rbp+0x0]
    0x26fac47: lea    rdi,[rsp+0xd0]
    0x26fac4f: call   26ff620 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_2::operator()(GameCore::Unit::Instance const*) const>
    0x26fac54: test   al,al
    0x26fac56: jne    26fac61
    0x26fac58: add    rbp,0x8
    0x26fac5c: cmp    rbx,rbp
    0x26fac5f: jne    26fac43
    0x26fac61: lea    rdi,[rsp+0xb8]
    0x26fac69: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fac6e: cmp    rbp,rax
    0x26fac71: je     26fac77
    0x26fac73: mov    r15,QWORD PTR [rbp+0x0]
    0x26fac77: mov    rdi,r15
    0x26fac7a: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fac7f: test   rax,rax
    0x26fac82: mov    ebx,DWORD PTR [rsp+0x6c]
    0x26fac86: lea    rbp,[rsp+0xa0]
    0x26fac8e: mov    cl,BYTE PTR [rsp+0x2a]
    0x26fac92: je     26facc1
    0x26fac94: mov    rdi,r15
    0x26fac97: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fac9c: mov    edx,0x1
    0x26faca1: mov    ecx,0x1
    0x26faca6: xor    r9d,r9d
    0x26faca9: mov    rdi,rax
    0x26facac: lea    rsi,[rsp+0x30]
    0x26facb1: mov    r8d,ebx
    0x26facb4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26facb9: cmp    r14d,ebx
    0x26facbc: setle  cl
    0x26facbf: or     cl,al
    0x26facc1: cmp    BYTE PTR [r12+0x70],0x0
    0x26facc7: je     26faebe
    0x26faccd: mov    ebx,ecx
    0x26faccf: mov    r15,QWORD PTR [rsp+0x38]
    0x26facd4: jmp    26fb0dd
    0x26facd9: lea    rbp,[rsp+0xa0]
    0x26face1: mov    rdi,rbp
    0x26face4: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26face9: test   eax,eax
    0x26faceb: je     26fad4c
    0x26faced: mov    rdi,r14
    0x26facf0: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26facf5: mov    rdi,rbp
    0x26facf8: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26facfd: mov    rdi,rbp
    0x26fad00: mov    rbp,rax
    0x26fad03: jmp    26fad11
    0x26fad05: add    rbp,0x4
    0x26fad09: lea    rdi,[rsp+0xa0]
    0x26fad11: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fad16: cmp    rbp,rax
    0x26fad19: je     26fad53
    0x26fad1b: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fad23: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fad28: mov    esi,DWORD PTR [rbp+0x0]
    0x26fad2b: mov    rdi,rax
    0x26fad2e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fad33: mov    QWORD PTR [rsp+0x40],rax
    0x26fad38: test   rax,rax
    0x26fad3b: je     26fad05
    0x26fad3d: mov    rdi,r14
    0x26fad40: lea    rsi,[rsp+0x40]
    0x26fad45: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fad4a: jmp    26fad05
    0x26fad4c: xor    ebx,ebx
    0x26fad4e: jmp    26fb0dd
    0x26fad53: mov    rdi,r14
    0x26fad56: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fad5b: test   eax,eax
    0x26fad5d: je     26fb0cb
    0x26fad63: mov    rdi,r14
    0x26fad66: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fad6b: mov    rdi,r14
    0x26fad6e: mov    r14,rax
    0x26fad71: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fad76: lea    rcx,[rsp+0x60]
    0x26fad7b: mov    QWORD PTR [rsp+0x40],rcx
    0x26fad80: mov    r15,rax
    0x26fad83: lea    rax,[rsp+0x30]
    0x26fad88: mov    QWORD PTR [rsp+0x48],rax
    0x26fad8d: mov    rax,r15
    0x26fad90: sub    rax,r14
    0x26fad93: mov    rbx,rax
    0x26fad96: sar    rbx,0x3
    0x26fad9a: mov    ebp,0x0
    0x26fad9f: mov    r9d,0x0
    0x26fada5: cmp    rax,0x401
    0x26fadab: jl     26fadbb
    0x26fadad: mov    rdi,rbx
    0x26fadb0: call   1e170a0 <std::__1::pair<GameCore::Unit::Instance**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance*>(long)@plt>
    0x26fadb5: mov    rbp,rax
    0x26fadb8: mov    r9,rdx
    0x26fadbb: mov    rdi,r14
    0x26fadbe: mov    rsi,r15
    0x26fadc1: lea    r14,[rsp+0x40]
    0x26fadc6: mov    rdx,r14
    0x26fadc9: mov    rcx,rbx
    0x26fadcc: mov    r8,rbp
    0x26fadcf: call   2700350 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_6&, GameCore::Unit::Instance**>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_6&, std::__1::iterator_traits<GameCore::Unit::Instance**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance**>::value_type*, long)>
    0x26fadd4: test   rbp,rbp
    0x26fadd7: je     26fade1
    0x26fadd9: mov    rdi,rbp
    0x26faddc: call   1e79f60 <operator delete(void*)@plt>
    0x26fade1: lea    rbx,[rsp+0xd0]
    0x26fade9: mov    rdi,rbx
    0x26fadec: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fadf1: mov    rax,QWORD PTR [rax]
    0x26fadf4: mov    QWORD PTR [rsp+0x40],rax
    0x26fadf9: lea    rdi,[rsp+0xb8]
    0x26fae01: mov    rsi,r14
    0x26fae04: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26fae09: mov    r15,QWORD PTR [rsp+0x38]
    0x26fae0e: mov    rdi,rbx
    0x26fae11: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fae16: mov    rdi,QWORD PTR [rax]
    0x26fae19: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fae1e: mov    r14d,eax
    0x26fae21: lea    rbp,[rsp+0xa0]
    0x26fae29: mov    rdi,rbp
    0x26fae2c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fae31: mov    rbx,rax
    0x26fae34: mov    rdi,rbp
    0x26fae37: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fae3c: mov    rbp,rax
    0x26fae3f: mov    DWORD PTR [rsp+0x40],r14d
    0x26fae44: cmp    rbx,rbp
    0x26fae47: je     26fae65
    0x26fae49: lea    r14,[rsp+0x40]
    0x26fae4e: mov    esi,DWORD PTR [rbx]
    0x26fae50: mov    rdi,r14
    0x26fae53: call   2700f70 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_7::operator()(unsigned int) const>
    0x26fae58: test   al,al
    0x26fae5a: jne    26fae65
    0x26fae5c: add    rbx,0x4
    0x26fae60: cmp    rbp,rbx
    0x26fae63: jne    26fae4e
    0x26fae65: lea    rbp,[rsp+0xa0]
    0x26fae6d: mov    rdi,rbp
    0x26fae70: mov    rsi,rbx
    0x26fae73: call   1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x26fae78: mov    rbx,QWORD PTR [rsp+0x60]
    0x26fae7d: xor    esi,esi
    0x26fae7f: lea    rdi,[rsp+0xb8]
    0x26fae87: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26fae8c: mov    rdi,QWORD PTR [rax]
    0x26fae8f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fae94: mov    rdi,rbx
    0x26fae97: mov    rsi,rax
    0x26fae9a: lea    rdx,[rsp+0x30]
    0x26fae9f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26faea4: cmp    eax,DWORD PTR [rsp+0x6c]
    0x26faea8: setle  bl
    0x26faeab: setle  BYTE PTR [r12+0x70]
    0x26faeb1: lea    r14,[rsp+0xd0]
    0x26faeb9: jmp    26fb0d5
    0x26faebe: mov    BYTE PTR [rsp+0x2a],cl
    0x26faec2: mov    rdi,rbp
    0x26faec5: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26faeca: test   eax,eax
    0x26faecc: mov    r15,QWORD PTR [rsp+0x38]
    0x26faed1: je     26fb4bb
    0x26faed7: lea    rdi,[rsp+0xd0]
    0x26faedf: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26faee4: mov    rdi,rbp
    0x26faee7: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26faeec: mov    r14,rax
    0x26faeef: mov    rdi,rbp
    0x26faef2: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26faef7: mov    r15,rax
    0x26faefa: cmp    r14,r15
    0x26faefd: jne    26faf4b
    0x26faeff: jmp    26faf90
    0x26faf04: mov    rbp,QWORD PTR [rsp+0x60]
    0x26faf09: mov    rdi,rbx
    0x26faf0c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26faf11: mov    rdi,rbp
    0x26faf14: mov    rsi,rax
    0x26faf17: lea    rdx,[rsp+0x30]
    0x26faf1c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26faf21: cmp    eax,DWORD PTR [rsp+0x6c]
    0x26faf25: jg     26faf87
    0x26faf27: mov    BYTE PTR [r12+0x70],0x1
    0x26faf2d: mov    QWORD PTR [rsp+0x40],rbx
    0x26faf32: lea    rdi,[rsp+0xb8]
    0x26faf3a: lea    rsi,[rsp+0x40]
    0x26faf3f: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26faf44: mov    BYTE PTR [rsp+0x2a],0x1
    0x26faf49: jmp    26faf87
    0x26faf4b: mov    rdi,QWORD PTR [rsp+0x88]
    0x26faf53: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26faf58: mov    esi,DWORD PTR [r14]
    0x26faf5b: mov    rdi,rax
    0x26faf5e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26faf63: mov    rbx,rax
    0x26faf66: test   rbx,rbx
    0x26faf69: je     26faf77
    0x26faf6b: mov    rdi,rbx
    0x26faf6e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26faf73: test   al,al
    0x26faf75: je     26faf04
    0x26faf77: lea    rdi,[rsp+0xd0]
    0x26faf7f: mov    rsi,r14
    0x26faf82: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26faf87: add    r14,0x4
    0x26faf8b: cmp    r15,r14
    0x26faf8e: jne    26faf4b
    0x26faf90: lea    rbp,[rsp+0xa0]
    0x26faf98: mov    rdi,rbp
    0x26faf9b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fafa0: mov    rbx,rax
    0x26fafa3: mov    rdi,rbp
    0x26fafa6: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fafab: mov    rdi,rbx
    0x26fafae: mov    rsi,rax
    0x26fafb1: lea    r14,[rsp+0xd0]
    0x26fafb9: mov    rdx,r14
    0x26fafbc: call   26fb760 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_3>(unsigned int*, unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_3)>
    0x26fafc1: mov    rbx,rax
    0x26fafc4: mov    rdi,rbp
    0x26fafc7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fafcc: mov    rdi,rbp
    0x26fafcf: mov    rsi,rbx
    0x26fafd2: mov    rdx,rax
    0x26fafd5: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fafda: cmp    BYTE PTR [r12+0x70],0x0
    0x26fafe0: je     26fb0b8
    0x26fafe6: lea    rbx,[rsp+0xb8]
    0x26fafee: mov    rdi,rbx
    0x26faff1: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26faff6: mov    r14,rax
    0x26faff9: mov    rdi,rbx
    0x26faffc: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb001: lea    rcx,[rsp+0x60]
    0x26fb006: mov    QWORD PTR [rsp+0x40],rcx
    0x26fb00b: mov    r15,rax
    0x26fb00e: lea    rax,[rsp+0x30]
    0x26fb013: mov    QWORD PTR [rsp+0x48],rax
    0x26fb018: mov    rax,r15
    0x26fb01b: sub    rax,r14
    0x26fb01e: mov    rbx,rax
    0x26fb021: sar    rbx,0x3
    0x26fb025: mov    ebp,0x0
    0x26fb02a: mov    r9d,0x0
    0x26fb030: cmp    rax,0x401
    0x26fb036: jl     26fb046
    0x26fb038: mov    rdi,rbx
    0x26fb03b: call   1e5ce30 <std::__1::pair<GameCore::Unit::Instance const**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance const*>(long)@plt>
    0x26fb040: mov    rbp,rax
    0x26fb043: mov    r9,rdx
    0x26fb046: mov    rdi,r14
    0x26fb049: mov    rsi,r15
    0x26fb04c: lea    rdx,[rsp+0x40]
    0x26fb051: mov    rcx,rbx
    0x26fb054: mov    r8,rbp
    0x26fb057: call   26ff690 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_4&, GameCore::Unit::Instance const**>(GameCore::Unit::Instance const**, GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_4&, std::__1::iterator_traits<GameCore::Unit::Instance const**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance const**>::value_type*, long)>
    0x26fb05c: test   rbp,rbp
    0x26fb05f: lea    r14,[rsp+0xd0]
    0x26fb067: je     26fb071
    0x26fb069: mov    rdi,rbp
    0x26fb06c: call   1e79f60 <operator delete(void*)@plt>
    0x26fb071: lea    rbp,[rsp+0xa0]
    0x26fb079: mov    rdi,rbp
    0x26fb07c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb081: mov    rbx,rax
    0x26fb084: mov    rdi,rbp
    0x26fb087: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb08c: mov    rdi,rbx
    0x26fb08f: mov    rsi,rax
    0x26fb092: lea    rdx,[rsp+0xb8]
    0x26fb09a: call   26fb7e0 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_5>(unsigned int*, unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_5)>
    0x26fb09f: mov    rbx,rax
    0x26fb0a2: mov    rdi,rbp
    0x26fb0a5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb0aa: mov    rdi,rbp
    0x26fb0ad: mov    rsi,rbx
    0x26fb0b0: mov    rdx,rax
    0x26fb0b3: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fb0b8: mov    rdi,r14
    0x26fb0bb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb0c0: mov    al,BYTE PTR [rsp+0x2a]
    0x26fb0c4: mov    ebx,eax
    0x26fb0c6: jmp    26faccf
    0x26fb0cb: xor    ebx,ebx
    0x26fb0cd: lea    rbp,[rsp+0xa0]
    0x26fb0d5: mov    rdi,r14
    0x26fb0d8: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb0dd: mov    rdi,QWORD PTR [rsp+0xf8]
    0x26fb0e5: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fb0ea: test   rax,rax
    0x26fb0ed: je     26fb11b
    0x26fb0ef: mov    rdi,QWORD PTR [rsp+0xf8]
    0x26fb0f7: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fb0fc: cmp    BYTE PTR [rax],0x0
    0x26fb0ff: je     26fb11b
    0x26fb101: mov    BYTE PTR [r12+0x70],0x0
    0x26fb107: mov    DWORD PTR [rsp+0x2c],0x2
    0x26fb10f: xor    ebx,ebx
    0x26fb111: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb116: jmp    26fb5db
    0x26fb11b: test   BYTE PTR [rsp+0x70],0x1
    0x26fb120: jne    26fb15a
    0x26fb122: and    bl,0x1
    0x26fb125: or     bl,BYTE PTR [r12+0x70]
    0x26fb12a: je     26fb15a
    0x26fb12c: mov    rdi,r12
    0x26fb12f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb134: test   rax,rax
    0x26fb137: je     26fb146
    0x26fb139: mov    rdi,r12
    0x26fb13c: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb141: cmp    DWORD PTR [rax],0x1
    0x26fb144: jne    26fb15a
    0x26fb146: xor    ebx,ebx
    0x26fb148: mov    DWORD PTR [rsp+0x2c],0x1
    0x26fb150: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb155: jmp    26fb5db
    0x26fb15a: lea    rbx,[rsp+0xb8]
    0x26fb162: mov    rdi,rbx
    0x26fb165: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb16a: mov    QWORD PTR [rsp+0x40],rax
    0x26fb16f: mov    rdi,rbx
    0x26fb172: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb177: mov    rbp,rax
    0x26fb17a: mov    rdi,rbx
    0x26fb17d: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb182: mov    rbx,rax
    0x26fb185: mov    eax,DWORD PTR [rsp+0x54]
    0x26fb189: mov    DWORD PTR [rsp+0x190],eax
    0x26fb190: lea    rdi,[rsp+0x194]
    0x26fb198: lea    rsi,[rsp+0x30]
    0x26fb19d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fb1a2: lea    rax,[rsp+0x60]
    0x26fb1a7: mov    QWORD PTR [rsp+0x1a0],rax
    0x26fb1af: cmp    rbp,rbx
    0x26fb1b2: je     26fb1d5
    0x26fb1b4: lea    r14,[rsp+0x190]
    0x26fb1bc: mov    rsi,QWORD PTR [rbp+0x0]
    0x26fb1c0: mov    rdi,r14
    0x26fb1c3: call   2700f80 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_8::operator()(GameCore::Unit::Instance const*) const>
    0x26fb1c8: test   al,al
    0x26fb1ca: je     26fb1d5
    0x26fb1cc: add    rbp,0x8
    0x26fb1d0: cmp    rbx,rbp
    0x26fb1d3: jne    26fb1bc
    0x26fb1d5: mov    QWORD PTR [rsp+0x90],rbp
    0x26fb1dd: test   BYTE PTR [rsp+0x84],0x1
    0x26fb1e5: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb1ea: je     26fb30e
    0x26fb1f0: mov    eax,DWORD PTR [rsp+0x54]
    0x26fb1f4: test   eax,eax
    0x26fb1f6: jle    26fb30e
    0x26fb1fc: mov    rbx,QWORD PTR [rsp+0x40]
    0x26fb201: mov    rbp,QWORD PTR [rsp+0x90]
    0x26fb209: cmp    rbx,rbp
    0x26fb20c: je     26fb30e
    0x26fb212: lea    rax,[rsp+0xb8]
    0x26fb21a: mov    rdi,rax
    0x26fb21d: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb222: lea    rcx,[rsp+0x40]
    0x26fb227: mov    QWORD PTR [rsp+0x150],rcx
    0x26fb22f: lea    rcx,[rsp+0x90]
    0x26fb237: mov    QWORD PTR [rsp+0x158],rcx
    0x26fb23f: lea    rcx,[rsp+0x60]
    0x26fb244: mov    QWORD PTR [rsp+0x160],rcx
    0x26fb24c: mov    rcx,QWORD PTR [rsp+0x160]
    0x26fb254: mov    QWORD PTR [rsp+0x10],rcx
    0x26fb259: movups xmm0,XMMWORD PTR [rsp+0x150]
    0x26fb261: movups XMMWORD PTR [rsp],xmm0
    0x26fb265: mov    rdi,rbp
    0x26fb268: mov    rsi,rax
    0x26fb26b: call   26fb860 <void ASL::StdLib::Sort::sort<GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_9>(GameCore::Unit::Instance const**, GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_9)>
    0x26fb270: mov    rax,rbp
    0x26fb273: sub    rax,rbx
    0x26fb276: mov    rbp,QWORD PTR [rsp+0x40]
    0x26fb27b: add    rax,rbp
    0x26fb27e: mov    QWORD PTR [rsp+0x90],rax
    0x26fb286: lea    rdi,[rsp+0xb8]
    0x26fb28e: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb293: lea    rcx,[rsp+0x40]
    0x26fb298: mov    QWORD PTR [rsp+0xd0],rcx
    0x26fb2a0: lea    rcx,[rsp+0x90]
    0x26fb2a8: mov    QWORD PTR [rsp+0xd8],rcx
    0x26fb2b0: lea    rcx,[rsp+0x54]
    0x26fb2b5: mov    QWORD PTR [rsp+0xe0],rcx
    0x26fb2bd: mov    rbx,rax
    0x26fb2c0: lea    rax,[rsp+0x60]
    0x26fb2c5: mov    QWORD PTR [rsp+0xe8],rax
    0x26fb2cd: cmp    rbp,rbx
    0x26fb2d0: je     26fb2f0
    0x26fb2d2: mov    rsi,QWORD PTR [rbp+0x0]
    0x26fb2d6: lea    rdi,[rsp+0xd0]
    0x26fb2de: call   2701ae0 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_10::operator()(GameCore::Unit::Instance const*) const>
    0x26fb2e3: test   al,al
    0x26fb2e5: je     26fb2f0
    0x26fb2e7: add    rbp,0x8
    0x26fb2eb: cmp    rbx,rbp
    0x26fb2ee: jne    26fb2d2
    0x26fb2f0: mov    rbx,QWORD PTR [rsp+0x90]
    0x26fb2f8: mov    QWORD PTR [rsp+0x40],rbx
    0x26fb2fd: mov    QWORD PTR [rsp+0x90],rbp
    0x26fb305: cmp    rbp,rbx
    0x26fb308: jne    26fb212
    0x26fb30e: mov    rbp,QWORD PTR [rsp+0x90]
    0x26fb316: lea    rdi,[rsp+0xb8]
    0x26fb31e: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb323: mov    rbx,rax
    0x26fb326: mov    al,0x1
    0x26fb328: test   BYTE PTR [rsp+0x84],0x1
    0x26fb330: je     26fb356
    0x26fb332: mov    ecx,DWORD PTR [rsp+0x54]
    0x26fb336: test   ecx,ecx
    0x26fb338: je     26fb356
    0x26fb33a: sub    rbx,rbp
    0x26fb33d: shr    rbx,0x2
    0x26fb341: and    ebx,0xfffffffe
    0x26fb344: lea    rdi,[rsp+0xb8]
    0x26fb34c: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fb351: cmp    ebx,eax
    0x26fb353: setb   al
    0x26fb356: and    BYTE PTR [r12+0x70],al
    0x26fb35b: mov    esi,DWORD PTR [r12+0x74]
    0x26fb360: mov    rdi,r13
    0x26fb363: call   1e7c920 <GameCore::AI::Operation::OperationTeam::HasUnitList(unsigned int) const@plt>
    0x26fb368: lea    rbp,[rsp+0xa0]
    0x26fb370: lea    rbx,[rsp+0xb8]
    0x26fb378: test   al,al
    0x26fb37a: je     26fb391
    0x26fb37c: mov    esi,DWORD PTR [r12+0x74]
    0x26fb381: mov    rdi,r13
    0x26fb384: call   1f54c00 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int)@plt>
    0x26fb389: mov    rdi,rax
    0x26fb38c: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26fb391: cmp    DWORD PTR [rsp+0x54],0x0
    0x26fb396: jle    26fb4af
    0x26fb39c: mov    rdi,rbp
    0x26fb39f: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fb3a4: test   eax,eax
    0x26fb3a6: je     26fb4af
    0x26fb3ac: mov    rdi,rbx
    0x26fb3af: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb3b4: mov    QWORD PTR [rsp+0x40],rax
    0x26fb3b9: mov    rdi,rbp
    0x26fb3bc: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb3c1: mov    rbx,rax
    0x26fb3c4: mov    rdi,rbp
    0x26fb3c7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb3cc: lea    rcx,[rsp+0x40]
    0x26fb3d1: mov    QWORD PTR [rsp+0x168],rcx
    0x26fb3d9: lea    rcx,[rsp+0x90]
    0x26fb3e1: mov    QWORD PTR [rsp+0x170],rcx
    0x26fb3e9: lea    rcx,[rsp+0x54]
    0x26fb3ee: mov    QWORD PTR [rsp+0x178],rcx
    0x26fb3f6: lea    rcx,[rsp+0x60]
    0x26fb3fb: mov    QWORD PTR [rsp+0x180],rcx
    0x26fb403: mov    rcx,QWORD PTR [rsp+0x88]
    0x26fb40b: mov    QWORD PTR [rsp+0x188],rcx
    0x26fb413: mov    rcx,QWORD PTR [rsp+0x188]
    0x26fb41b: mov    QWORD PTR [rsp+0x20],rcx
    0x26fb420: movups xmm0,XMMWORD PTR [rsp+0x168]
    0x26fb428: movups xmm1,XMMWORD PTR [rsp+0x178]
    0x26fb430: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26fb435: movups XMMWORD PTR [rsp],xmm0
    0x26fb439: mov    rdi,rbx
    0x26fb43c: mov    rsi,rax
    0x26fb43f: call   26fb890 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_11>(unsigned int*, unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_11)>
    0x26fb444: mov    r14,rax
    0x26fb447: mov    rdi,rbp
    0x26fb44a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb44f: mov    rbp,r14
    0x26fb452: cmp    r14,rax
    0x26fb455: je     26fb4d3
    0x26fb457: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fb45f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fb464: mov    esi,DWORD PTR [rbp+0x0]
    0x26fb467: mov    rdi,rax
    0x26fb46a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fb46f: test   rax,rax
    0x26fb472: je     26fb497
    0x26fb474: mov    rbx,QWORD PTR [rsp+0x60]
    0x26fb479: mov    rdi,rax
    0x26fb47c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fb481: mov    rdi,rbx
    0x26fb484: mov    rsi,rax
    0x26fb487: lea    rdx,[rsp+0x30]
    0x26fb48c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fb491: cmp    eax,DWORD PTR [rsp+0x6c]
    0x26fb495: jle    26fb4cd
    0x26fb497: add    rbp,0x4
    0x26fb49b: lea    rdi,[rsp+0xa0]
    0x26fb4a3: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb4a8: cmp    rbp,rax
    0x26fb4ab: jne    26fb457
    0x26fb4ad: jmp    26fb4d3
    0x26fb4af: xor    eax,eax
    0x26fb4b1: mov    QWORD PTR [rsp+0x70],rax
    0x26fb4b6: jmp    26fb5ce
    0x26fb4bb: mov    al,BYTE PTR [rsp+0x2a]
    0x26fb4bf: mov    ebx,eax
    0x26fb4c1: jmp    26fb0dd
    0x26fb4c6: mov    ebp,ecx
    0x26fb4c8: jmp    26fb617
    0x26fb4cd: mov    BYTE PTR [r12+0x70],0x1
    0x26fb4d3: lea    rbx,[rsp+0xa0]
    0x26fb4db: mov    rdi,rbx
    0x26fb4de: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb4e3: mov    rdi,rbx
    0x26fb4e6: mov    rsi,r14
    0x26fb4e9: mov    rdx,rax
    0x26fb4ec: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fb4f1: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fb4f7: je     26fb56b
    0x26fb4f9: mov    rdi,rbx
    0x26fb4fc: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb501: mov    rbp,rax
    0x26fb504: mov    rdi,rbx
    0x26fb507: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb50c: mov    r14,rax
    0x26fb50f: cmp    rbp,r14
    0x26fb512: je     26fb56b
    0x26fb514: xor    eax,eax
    0x26fb516: mov    QWORD PTR [rsp+0x70],rax
    0x26fb51b: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fb523: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fb528: mov    esi,DWORD PTR [rbp+0x0]
    0x26fb52b: mov    rdi,rax
    0x26fb52e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fb533: test   rax,rax
    0x26fb536: je     26fb560
    0x26fb538: mov    rdi,rax
    0x26fb53b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fb540: mov    esi,DWORD PTR [r12+0x7c]
    0x26fb545: mov    edi,eax
    0x26fb547: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fb54c: mov    cl,0x1
    0x26fb54e: test   al,al
    0x26fb550: jne    26fb559
    0x26fb552: mov    rax,QWORD PTR [rsp+0x70]
    0x26fb557: mov    ecx,eax
    0x26fb559: mov    eax,ecx
    0x26fb55b: mov    QWORD PTR [rsp+0x70],rax
    0x26fb560: add    rbp,0x4
    0x26fb564: cmp    r14,rbp
    0x26fb567: jne    26fb51b
    0x26fb569: jmp    26fb572
    0x26fb56b: xor    eax,eax
    0x26fb56d: mov    QWORD PTR [rsp+0x70],rax
    0x26fb572: mov    esi,DWORD PTR [r12+0x78]
    0x26fb577: mov    rdi,r13
    0x26fb57a: call   1e7c920 <GameCore::AI::Operation::OperationTeam::HasUnitList(unsigned int) const@plt>
    0x26fb57f: lea    rbp,[rsp+0xa0]
    0x26fb587: test   al,al
    0x26fb589: je     26fb5a3
    0x26fb58b: mov    esi,DWORD PTR [r12+0x78]
    0x26fb590: mov    rdi,r13
    0x26fb593: call   1f54c00 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int)@plt>
    0x26fb598: mov    rdi,rax
    0x26fb59b: mov    rsi,rbp
    0x26fb59e: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26fb5a3: mov    esi,DWORD PTR [r12+0x78]
    0x26fb5a8: mov    rdi,r13
    0x26fb5ab: call   1eb08b0 <GameCore::AI::Operation::OperationTeam::HasUnitListLocation(unsigned int) const@plt>
    0x26fb5b0: test   al,al
    0x26fb5b2: je     26fb5c9
    0x26fb5b4: mov    esi,DWORD PTR [r12+0x78]
    0x26fb5b9: mov    rdi,r13
    0x26fb5bc: call   1e014c0 <GameCore::AI::Operation::OperationTeam::GetUnitListLocation(unsigned int)@plt>
    0x26fb5c1: mov    rcx,QWORD PTR [rsp+0x30]
    0x26fb5c6: mov    QWORD PTR [rax],rcx
    0x26fb5c9: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb5ce: mov    bl,0x1
    0x26fb5d0: mov    DWORD PTR [rsp+0x84],0x0
    0x26fb5db: lea    rdi,[rsp+0xb8]
    0x26fb5e3: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb5e8: mov    rdi,rbp
    0x26fb5eb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb5f0: test   bl,bl
    0x26fb5f2: mov    rax,QWORD PTR [rsp+0x100]
    0x26fb5fa: mov    ebx,DWORD PTR [rsp+0x2c]
    0x26fb5fe: je     26fb670
    0x26fb600: add    r13,0x118
    0x26fb607: cmp    r13,rax
    0x26fb60a: jne    26fa42f
    0x26fb610: jmp    26fb656
    0x26fb612: mov    ebp,0x1
    0x26fb617: xor    ebx,ebx
    0x26fb619: mov    DWORD PTR [rsp+0x2c],ebp
    0x26fb61d: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb622: mov    r15,QWORD PTR [rsp+0x38]
    0x26fb627: lea    rbp,[rsp+0xa0]
    0x26fb62f: jmp    26fb5db
    0x26fb631: mov    rdi,r12
    0x26fb634: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb639: test   rax,rax
    0x26fb63c: je     26fb684
    0x26fb63e: mov    rdi,r12
    0x26fb641: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb646: xor    ecx,ecx
    0x26fb648: cmp    DWORD PTR [rax],0x0
    0x26fb64b: setne  cl
    0x26fb64e: lea    ebx,[rcx+rcx*1]
    0x26fb651: add    ebx,0x1
    0x26fb654: jmp    26fb670
    0x26fb656: mov    ebx,0x2
    0x26fb65b: test   BYTE PTR [rsp+0x70],0x1
    0x26fb660: jne    26fb670
    0x26fb662: cmp    BYTE PTR [r12+0x70],0x1
    0x26fb668: mov    ebx,0x1
    0x26fb66d: adc    ebx,0x0
    0x26fb670: mov    eax,ebx
    0x26fb672: add    rsp,0x1a8
    0x26fb679: pop    rbx
    0x26fb67a: pop    r12
    0x26fb67c: pop    r13
    0x26fb67e: pop    r14
    0x26fb680: pop    r15
    0x26fb682: pop    rbp
    0x26fb683: ret
    0x26fb684: mov    ebx,0x3
    0x26fb689: jmp    26fb670
    0x26fb68b: jmp    26fb6d2
    0x26fb68d: mov    rbx,rax
    0x26fb690: test   rbp,rbp
    0x26fb693: je     26fb6d5
    0x26fb695: mov    rdi,rbp
    0x26fb698: call   1e79f60 <operator delete(void*)@plt>
    0x26fb69d: jmp    26fb6d5
    0x26fb69f: jmp    26fb6d2
    0x26fb6a1: jmp    26fb733
    0x26fb6a6: jmp    26fb702
    0x26fb6a8: mov    rbx,rax
    0x26fb6ab: test   rbp,rbp
    0x26fb6ae: je     26fb705
    0x26fb6b0: mov    rdi,rbp
    0x26fb6b3: call   1e79f60 <operator delete(void*)@plt>
    0x26fb6b8: jmp    26fb705
    0x26fb6ba: jmp    26fb733
    0x26fb6bc: jmp    26fb733
    0x26fb6be: jmp    26fb733
    0x26fb6c0: jmp    26fb733
    0x26fb6c2: jmp    26fb733
    0x26fb6c4: jmp    26fb702
    0x26fb6c6: jmp    26fb733
    0x26fb6c8: jmp    26fb733
    0x26fb6ca: jmp    26fb733
    0x26fb6cc: jmp    26fb733
    0x26fb6ce: jmp    26fb733
    0x26fb6d0: jmp    26fb733
    0x26fb6d2: mov    rbx,rax
    0x26fb6d5: lea    rdi,[rsp+0xd0]
    0x26fb6dd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb6e2: jmp    26fb736
    0x26fb6e4: jmp    26fb733
    0x26fb6e6: jmp    26fb733
    0x26fb6e8: mov    rbx,rax
    0x26fb6eb: test   rbp,rbp
    0x26fb6ee: je     26fb736
    0x26fb6f0: mov    rdi,rbp
    0x26fb6f3: call   1e79f60 <operator delete(void*)@plt>
    0x26fb6f8: jmp    26fb736
    0x26fb6fa: jmp    26fb733
    0x26fb6fc: jmp    26fb733
    0x26fb6fe: jmp    26fb733
    0x26fb700: jmp    26fb733
    0x26fb702: mov    rbx,rax
    0x26fb705: lea    rdi,[rsp+0xd0]
    0x26fb70d: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb712: jmp    26fb736
    0x26fb714: jmp    26fb733
    0x26fb716: jmp    26fb733
    0x26fb718: mov    rbx,rax
    0x26fb71b: jmp    26fb743
    0x26fb71d: mov    rbx,rax
    0x26fb720: jmp    26fb743
    0x26fb722: mov    rbx,rax
    0x26fb725: jmp    26fb743
    0x26fb727: jmp    26fb733
    0x26fb729: mov    rbx,rax
    0x26fb72c: jmp    26fb743
    0x26fb72e: mov    rbx,rax
    0x26fb731: jmp    26fb743
    0x26fb733: mov    rbx,rax
    0x26fb736: lea    rdi,[rsp+0xb8]
    0x26fb73e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb743: lea    rdi,[rsp+0xa0]
    0x26fb74b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb750: mov    rdi,rbx
    0x26fb753: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fa1d0";
}
// XP2 pending 0x26fb920
const char * GameCore::AI::BehaviorTree::OperationMoveNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fb920: push   rbp
    0x26fb921: push   r15
    0x26fb923: push   r14
    0x26fb925: push   r13
    0x26fb927: push   r12
    0x26fb929: push   rbx
    0x26fb92a: push   rax
    0x26fb92b: mov    r14,rcx
    0x26fb92e: mov    rbp,rdx
    0x26fb931: mov    r12d,esi
    0x26fb934: mov    rbx,rdi
    0x26fb937: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26fb93c: test   rax,rax
    0x26fb93f: je     26fb94e
    0x26fb941: mov    rdi,rbx
    0x26fb944: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26fb949: mov    r13d,DWORD PTR [rax]
    0x26fb94c: jmp    26fb951
    0x26fb94e: xor    r13d,r13d
    0x26fb951: mov    rdi,rbp
    0x26fb954: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fb959: mov    r15,rax
    0x26fb95c: test   r15,r15
    0x26fb95f: je     26fb98a
    0x26fb961: lea    rbp,[rip+0x81d974]        # 2f192dc <typeinfo name for GameCore::AI::PlayerComponent+0x8c>
    0x26fb968: test   r12d,r12d
    0x26fb96b: je     26fbaae
    0x26fb971: cmp    r12d,0x5
    0x26fb975: je     26fbaae
    0x26fb97b: cmp    BYTE PTR [rbx+0x70],0x0
    0x26fb97f: je     26fb996
    0x26fb981: lea    rsi,[rip+0x80b7b3]        # 2f0713b <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x13b>
    0x26fb988: jmp    26fb99d
    0x26fb98a: lea    rbp,[rip+0x80b79d]        # 2f0712e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x12e>
    0x26fb991: jmp    26fbaae
    0x26fb996: lea    rsi,[rip+0x80b7b2]        # 2f0714f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x14f>
    0x26fb99d: mov    rdi,r14
    0x26fb9a0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fb9a5: mov    rdi,rsp
    0x26fb9a8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26fb9ad: mov    rdi,r15
    0x26fb9b0: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fb9b5: mov    rbx,rax
    0x26fb9b8: mov    rdi,r15
    0x26fb9bb: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fb9c0: mov    r15,rax
    0x26fb9c3: cmp    rbx,r15
    0x26fb9c6: je     26fba9b
    0x26fb9cc: mov    ebp,r13d
    0x26fb9cf: lea    r12,[rip+0x80b52a]        # 2f06f00 <typeinfo name for GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7+0x90>
    0x26fb9d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fb9e0: mov    rdi,rbx
    0x26fb9e3: mov    esi,r13d
    0x26fb9e6: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fb9eb: cmp    r13d,0x5
    0x26fb9ef: ja     26fba80
    0x26fb9f5: movsxd rcx,DWORD PTR [r12+rbp*4]
    0x26fb9f9: add    rcx,r12
    0x26fb9fc: jmp    rcx
    0x26fb9fe: mov    edx,DWORD PTR [rax]
    0x26fba00: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba03: xor    eax,eax
    0x26fba05: mov    rdi,rsp
    0x26fba08: lea    rsi,[rip+0x80b74b]        # 2f0715a <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x15a>
    0x26fba0f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba14: jmp    26fba80
    0x26fba16: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fba20: mov    edx,DWORD PTR [rax]
    0x26fba22: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba25: xor    eax,eax
    0x26fba27: mov    rdi,rsp
    0x26fba2a: lea    rsi,[rip+0x80b75e]        # 2f0718f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x18f>
    0x26fba31: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba36: jmp    26fba80
    0x26fba38: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fba40: mov    edx,DWORD PTR [rax]
    0x26fba42: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba45: xor    eax,eax
    0x26fba47: mov    rdi,rsp
    0x26fba4a: lea    rsi,[rip+0x80b71f]        # 2f07170 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x170>
    0x26fba51: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba56: jmp    26fba80
    0x26fba58: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fba60: mov    edx,DWORD PTR [rax]
    0x26fba62: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba65: xor    eax,eax
    0x26fba67: mov    rdi,rsp
    0x26fba6a: lea    rsi,[rip+0x80b717]        # 2f07188 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x188>
    0x26fba71: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba76: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fba80: mov    rdi,r14
    0x26fba83: mov    rsi,rsp
    0x26fba86: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26fba8b: add    rbx,0x118
    0x26fba92: cmp    r15,rbx
    0x26fba95: jne    26fb9e0
    0x26fba9b: mov    rdi,r14
    0x26fba9e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fbaa3: mov    rbp,rax
    0x26fbaa6: mov    rdi,rsp
    0x26fbaa9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26fbaae: mov    rax,rbp
    0x26fbab1: add    rsp,0x8
    0x26fbab5: pop    rbx
    0x26fbab6: pop    r12
    0x26fbab8: pop    r13
    0x26fbaba: pop    r14
    0x26fbabc: pop    r15
    0x26fbabe: pop    rbp
    0x26fbabf: ret
    0x26fbac0: jmp    26fbac6
    0x26fbac2: jmp    26fbac6
    0x26fbac4: jmp    26fbac6
    0x26fbac6: mov    rbx,rax
    0x26fbac9: mov    rdi,rsp
    0x26fbacc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26fbad1: mov    rdi,rbx
    0x26fbad4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fb920";
}
// XP2 pending 0x26fbae0
void GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fbae0: push   rbp
    0x26fbae1: push   r15
    0x26fbae3: push   r14
    0x26fbae5: push   r13
    0x26fbae7: push   r12
    0x26fbae9: push   rbx
    0x26fbaea: sub    rsp,0x1f8
    0x26fbaf1: mov    QWORD PTR [rsp+0x28],rcx
    0x26fbaf6: mov    rbx,rsi
    0x26fbaf9: mov    rbp,rdi
    0x26fbafc: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbb01: test   rax,rax
    0x26fbb04: mov    QWORD PTR [rsp+0x58],rbp
    0x26fbb09: je     26fbb1b
    0x26fbb0b: mov    rdi,rbp
    0x26fbb0e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbb13: mov    eax,DWORD PTR [rax]
    0x26fbb15: mov    DWORD PTR [rsp+0x44],eax
    0x26fbb19: jmp    26fbb23
    0x26fbb1b: mov    DWORD PTR [rsp+0x44],0x0
    0x26fbb23: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fbb28: mov    QWORD PTR [rsp],rax
    0x26fbb2c: mov    rdi,rbx
    0x26fbb2f: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fbb34: mov    rbx,rax
    0x26fbb37: mov    rdi,rbx
    0x26fbb3a: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fbb3f: mov    r13,rax
    0x26fbb42: mov    QWORD PTR [rsp+0x50],rbx
    0x26fbb47: mov    rdi,rbx
    0x26fbb4a: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fbb4f: mov    r14,rax
    0x26fbb52: cmp    r13,r14
    0x26fbb55: je     26fbbd0
    0x26fbb57: nop    WORD PTR [rax+rax*1+0x0]
    0x26fbb60: mov    rdi,r13
    0x26fbb63: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fbb68: mov    rbx,rax
    0x26fbb6b: mov    rdi,r13
    0x26fbb6e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fbb73: mov    r12,rax
    0x26fbb76: cmp    rbx,r12
    0x26fbb79: je     26fbbc4
    0x26fbb7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fbb80: mov    ebp,DWORD PTR [rbx]
    0x26fbb82: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fbb87: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fbb8c: mov    rdi,rax
    0x26fbb8f: mov    esi,ebp
    0x26fbb91: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fbb96: mov    r15,rax
    0x26fbb99: test   r15,r15
    0x26fbb9c: je     26fbbbb
    0x26fbb9e: mov    rdi,r15
    0x26fbba1: call   1f66b90 <GameCore::Unit::Instance::HasPendingOperations() const@plt>
    0x26fbba6: test   al,al
    0x26fbba8: je     26fbbbb
    0x26fbbaa: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fbbaf: mov    rcx,QWORD PTR [rax]
    0x26fbbb2: mov    rdi,rax
    0x26fbbb5: mov    rsi,r15
    0x26fbbb8: call   QWORD PTR [rcx+0x70]
    0x26fbbbb: add    rbx,0x4
    0x26fbbbf: cmp    r12,rbx
    0x26fbbc2: jne    26fbb80
    0x26fbbc4: add    r13,0x118
    0x26fbbcb: cmp    r13,r14
    0x26fbbce: jne    26fbb60
    0x26fbbd0: mov    rbp,QWORD PTR [rsp+0x50]
    0x26fbbd5: mov    rdi,rbp
    0x26fbbd8: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x26fbbdd: test   al,al
    0x26fbbdf: mov    r12,QWORD PTR [rsp+0x58]
    0x26fbbe4: je     26fbbfa
    0x26fbbe6: cmp    BYTE PTR [r12+0x70],0x0
    0x26fbbec: je     26fbbfa
    0x26fbbee: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fbbf4: je     26fc870
    0x26fbbfa: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fbbff: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26fbc04: test   al,al
    0x26fbc06: jne    26fc870
    0x26fbc0c: mov    rdi,rbp
    0x26fbc0f: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x26fbc14: mov    r14d,eax
    0x26fbc17: mov    rdi,rbp
    0x26fbc1a: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fbc1f: mov    r15d,eax
    0x26fbc22: lea    rbx,[r12+0x30]
    0x26fbc27: mov    rdi,rbx
    0x26fbc2a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbc2f: test   rax,rax
    0x26fbc32: je     26fbc44
    0x26fbc34: mov    rdi,rbx
    0x26fbc37: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbc3c: mov    eax,DWORD PTR [rax]
    0x26fbc3e: mov    DWORD PTR [rsp+0x34],eax
    0x26fbc42: jmp    26fbc4c
    0x26fbc44: mov    DWORD PTR [rsp+0x34],0x1
    0x26fbc4c: mov    rdi,rbp
    0x26fbc4f: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fbc54: mov    rbx,rax
    0x26fbc57: mov    rdi,rbp
    0x26fbc5a: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fbc5f: mov    r13,rax
    0x26fbc62: cmp    rbx,r13
    0x26fbc65: je     26fc870
    0x26fbc6b: lea    rax,[r12+0x60]
    0x26fbc70: mov    QWORD PTR [rsp+0x78],rax
    0x26fbc75: mov    DWORD PTR [rsp+0x74],r14d
    0x26fbc7a: mov    DWORD PTR [rsp+0x70],r15d
    0x26fbc7f: mov    QWORD PTR [rsp+0xb8],r13
    0x26fbc87: jmp    26fc500
    0x26fbc8c: mov    rdi,QWORD PTR [rsp]
    0x26fbc90: mov    rax,QWORD PTR [rdi]
    0x26fbc93: call   QWORD PTR [rax+0xc0]
    0x26fbc99: mov    rbx,rax
    0x26fbc9c: mov    r15,QWORD PTR [rsp+0x58]
    0x26fbca1: mov    rdi,rbp
    0x26fbca4: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26fbca9: mov    rdi,rbx
    0x26fbcac: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbcb1: mov    edx,eax
    0x26fbcb3: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26fbcb8: mov    r14,rax
    0x26fbcbb: mov    eax,DWORD PTR [rsp+0x70]
    0x26fbcbf: cmp    DWORD PTR [rsp+0x74],eax
    0x26fbcc3: jge    26fbcf2
    0x26fbcc5: xor    esi,esi
    0x26fbcc7: mov    rdi,rbp
    0x26fbcca: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26fbccf: test   eax,eax
    0x26fbcd1: je     26fbcec
    0x26fbcd3: mov    rdi,rbp
    0x26fbcd6: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbcdb: mov    esi,0x2
    0x26fbce0: mov    rdi,rax
    0x26fbce3: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26fbce8: test   al,al
    0x26fbcea: je     26fbcf2
    0x26fbcec: or     r13d,0x8
    0x26fbcf0: jmp    26fbd1d
    0x26fbcf2: xor    esi,esi
    0x26fbcf4: mov    rdi,rbp
    0x26fbcf7: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26fbcfc: test   eax,eax
    0x26fbcfe: jne    26fbd1d
    0x26fbd00: mov    rdi,rbp
    0x26fbd03: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbd08: mov    rdi,rax
    0x26fbd0b: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fbd10: mov    ecx,r13d
    0x26fbd13: or     ecx,0x8
    0x26fbd16: cmp    eax,0x1
    0x26fbd19: cmove  r13d,ecx
    0x26fbd1d: mov    rdi,rbp
    0x26fbd20: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fbd25: cmp    eax,0x2
    0x26fbd28: jne    26fbd4e
    0x26fbd2a: mov    rdi,rbp
    0x26fbd2d: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbd32: mov    esi,0x3
    0x26fbd37: mov    rdi,rax
    0x26fbd3a: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26fbd3f: mov    ecx,r13d
    0x26fbd42: or     ecx,0x8000
    0x26fbd48: test   al,al
    0x26fbd4a: cmove  r13d,ecx
    0x26fbd4e: mov    rdi,rbp
    0x26fbd51: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbd56: mov    rdi,rax
    0x26fbd59: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fbd5e: xor    ebx,ebx
    0x26fbd60: cmp    eax,0x1
    0x26fbd63: ja     26fbd86
    0x26fbd65: mov    rdi,rbp
    0x26fbd68: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fbd6d: mov    esi,DWORD PTR [r15+0x7c]
    0x26fbd71: mov    edi,eax
    0x26fbd73: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fbd78: test   al,al
    0x26fbd7a: jne    26fbd86
    0x26fbd7c: mov    rdi,rbp
    0x26fbd7f: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26fbd84: mov    ebx,eax
    0x26fbd86: mov    eax,DWORD PTR [rsp+0x34]
    0x26fbd8a: cmp    eax,ebx
    0x26fbd8c: cmovle ebx,eax
    0x26fbd8f: mov    rdi,rbp
    0x26fbd92: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fbd97: mov    rdi,rax
    0x26fbd9a: mov    rsi,r12
    0x26fbd9d: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fbda2: test   al,al
    0x26fbda4: je     26fbe37
    0x26fbdaa: mov    QWORD PTR [rsp+0x1b0],0x0
    0x26fbdb6: mov    edx,0x40
    0x26fbdbb: xor    ecx,ecx
    0x26fbdbd: mov    r8d,0x7fffffff
    0x26fbdc3: mov    rdi,rbp
    0x26fbdc6: mov    rsi,r12
    0x26fbdc9: lea    r9,[rsp+0x190]
    0x26fbdd1: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x26fbdd6: test   eax,eax
    0x26fbdd8: je     26fbdf2
    0x26fbdda: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fbddf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fbde4: mov    edi,eax
    0x26fbde6: mov    rsi,r14
    0x26fbde9: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x26fbdee: test   al,al
    0x26fbdf0: je     26fbe01
    0x26fbdf2: lea    rdi,[rsp+0x190]
    0x26fbdfa: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26fbdff: jmp    26fbe2b
    0x26fbe01: mov    rdi,rbp
    0x26fbe04: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbe09: xor    edx,edx
    0x26fbe0b: mov    rdi,rax
    0x26fbe0e: mov    rsi,r14
    0x26fbe11: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26fbe16: mov    r14d,eax
    0x26fbe19: lea    rdi,[rsp+0x190]
    0x26fbe21: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26fbe26: test   r14d,r14d
    0x26fbe29: je     26fbe37
    0x26fbe2b: test   ebx,ebx
    0x26fbe2d: mov    eax,0x1
    0x26fbe32: cmovle ebx,eax
    0x26fbe35: jmp    26fbe85
    0x26fbe37: cmp    DWORD PTR [rsp+0x34],0x0
    0x26fbe3c: jle    26fbe85
    0x26fbe3e: cmp    DWORD PTR [r15+0x7c],0xffffffff
    0x26fbe43: je     26fbe85
    0x26fbe45: mov    rdi,rbp
    0x26fbe48: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbe4d: mov    rdi,rax
    0x26fbe50: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fbe55: cmp    eax,0x1
    0x26fbe58: jne    26fbe85
    0x26fbe5a: mov    rdi,rbp
    0x26fbe5d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fbe62: mov    esi,DWORD PTR [r15+0x7c]
    0x26fbe66: mov    edi,eax
    0x26fbe68: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fbe6d: test   al,al
    0x26fbe6f: mov    r15,QWORD PTR [rsp+0x10]
    0x26fbe74: jne    26fbe80
    0x26fbe76: test   ebx,ebx
    0x26fbe78: mov    eax,0x1
    0x26fbe7d: cmovle ebx,eax
    0x26fbe80: mov    r14d,ebx
    0x26fbe83: jmp    26fbe8d
    0x26fbe85: mov    r14d,ebx
    0x26fbe88: mov    r15,QWORD PTR [rsp+0x10]
    0x26fbe8d: lea    rdi,[rsp+0xd0]
    0x26fbe95: mov    rsi,r12
    0x26fbe98: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fbe9d: test   r15,r15
    0x26fbea0: je     26fbf55
    0x26fbea6: mov    edx,0x2
    0x26fbeab: xor    ecx,ecx
    0x26fbead: mov    rdi,r15
    0x26fbeb0: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbeb5: mov    r8d,r14d
    0x26fbeb8: mov    r9,r12
    0x26fbebb: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fbec0: test   al,al
    0x26fbec2: je     26fbf55
    0x26fbec8: mov    rdi,QWORD PTR [rsp]
    0x26fbecc: mov    rax,QWORD PTR [rdi]
    0x26fbecf: mov    rsi,r12
    0x26fbed2: call   QWORD PTR [rax+0x78]
    0x26fbed5: mov    rdi,rax
    0x26fbed8: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbedd: test   rax,rax
    0x26fbee0: je     26fbfb1
    0x26fbee6: mov    rdi,QWORD PTR [rsp]
    0x26fbeea: mov    rax,QWORD PTR [rdi]
    0x26fbeed: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbef2: call   QWORD PTR [rax+0x78]
    0x26fbef5: mov    rdi,rax
    0x26fbef8: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbefd: test   rax,rax
    0x26fbf00: je     26fbfb1
    0x26fbf06: mov    rdi,QWORD PTR [rsp]
    0x26fbf0a: mov    rax,QWORD PTR [rdi]
    0x26fbf0d: mov    rsi,r12
    0x26fbf10: call   QWORD PTR [rax+0x78]
    0x26fbf13: mov    rdi,rax
    0x26fbf16: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbf1b: mov    rdi,rax
    0x26fbf1e: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x26fbf23: mov    ebx,eax
    0x26fbf25: mov    rdi,QWORD PTR [rsp]
    0x26fbf29: mov    rax,QWORD PTR [rdi]
    0x26fbf2c: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbf31: call   QWORD PTR [rax+0x78]
    0x26fbf34: mov    rdi,rax
    0x26fbf37: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbf3c: mov    rdi,rax
    0x26fbf3f: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x26fbf44: test   r14d,r14d
    0x26fbf47: jle    26fbfb1
    0x26fbf49: cmp    ebx,eax
    0x26fbf4b: mov    ebx,r14d
    0x26fbf4e: jne    26fbf60
    0x26fbf50: jmp    26fc087
    0x26fbf55: mov    ebx,r14d
    0x26fbf58: test   ebx,ebx
    0x26fbf5a: jle    26fc087
    0x26fbf60: mov    rax,QWORD PTR [rsp+0xd0]
    0x26fbf68: mov    QWORD PTR [rsp+0x20],rax
    0x26fbf6d: mov    DWORD PTR [rsp+0x108],0xffffffff
    0x26fbf78: mov    rdi,QWORD PTR [rsp]
    0x26fbf7c: mov    rax,QWORD PTR [rdi]
    0x26fbf7f: mov    rsi,r12
    0x26fbf82: call   QWORD PTR [rax+0x78]
    0x26fbf85: mov    rdi,rax
    0x26fbf88: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbf8d: test   rax,rax
    0x26fbf90: je     26fbfb9
    0x26fbf92: mov    rdi,QWORD PTR [rsp]
    0x26fbf96: mov    rax,QWORD PTR [rdi]
    0x26fbf99: mov    rsi,r12
    0x26fbf9c: call   QWORD PTR [rax+0x78]
    0x26fbf9f: mov    rdi,rax
    0x26fbfa2: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbfa7: mov    rdi,rax
    0x26fbfaa: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x26fbfaf: jmp    26fbfbe
    0x26fbfb1: mov    ebx,r14d
    0x26fbfb4: jmp    26fc087
    0x26fbfb9: mov    eax,0xffffffff
    0x26fbfbe: mov    BYTE PTR [rsp+0x90],0x0
    0x26fbfc6: mov    rbx,QWORD PTR [rsp]
    0x26fbfca: lea    rcx,[rsp+0x108]
    0x26fbfd2: mov    QWORD PTR [rsp+0x160],rcx
    0x26fbfda: lea    rcx,[rsp+0x90]
    0x26fbfe2: mov    QWORD PTR [rsp+0x168],rcx
    0x26fbfea: mov    rcx,rsp
    0x26fbfed: mov    QWORD PTR [rsp+0x170],rcx
    0x26fbff5: mov    QWORD PTR [rsp+0x178],r12
    0x26fbffd: mov    DWORD PTR [rsp+0x180],eax
    0x26fc004: mov    QWORD PTR [rsp+0x188],rbp
    0x26fc00c: sub    rsp,0x30
    0x26fc010: movups xmm0,XMMWORD PTR [rsp+0x190]
    0x26fc018: movups xmm1,XMMWORD PTR [rsp+0x1a0]
    0x26fc020: movups xmm2,XMMWORD PTR [rsp+0x1b0]
    0x26fc028: movups XMMWORD PTR [rsp+0x20],xmm2
    0x26fc02d: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26fc032: movups XMMWORD PTR [rsp],xmm0
    0x26fc036: lea    rbp,[rsp+0x1f0]
    0x26fc03e: mov    rdi,rbp
    0x26fc041: call   26fc950 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13, void>(GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13)>
    0x26fc046: add    rsp,0x30
    0x26fc04a: mov    rdi,rbx
    0x26fc04d: mov    rsi,r12
    0x26fc050: mov    ebx,r14d
    0x26fc053: mov    edx,ebx
    0x26fc055: mov    rcx,rbp
    0x26fc058: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26fc05d: mov    rdi,rbp
    0x26fc060: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26fc065: mov    rdi,r12
    0x26fc068: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fc06d: test   al,al
    0x26fc06f: jne    26fc082
    0x26fc071: mov    rax,QWORD PTR [rsp+0x18]
    0x26fc076: mov    rax,QWORD PTR [rax]
    0x26fc079: mov    QWORD PTR [rsp+0x20],rax
    0x26fc07e: or     r13d,0x10
    0x26fc082: mov    rbp,QWORD PTR [rsp+0x8]
    0x26fc087: mov    rdi,rbp
    0x26fc08a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc08f: lea    rdi,[rsp+0x88]
    0x26fc097: mov    rsi,rax
    0x26fc09a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fc09f: mov    esi,0x1
    0x26fc0a4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc0a9: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26fc0ae: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc0b3: call   1f2eec0 <GameCore::Unit::Instance::GetMovementModifiers() const@plt>
    0x26fc0b8: mov    rdi,rax
    0x26fc0bb: call   1e74ca0 <GameCore::Unit::MovementModifiers::CanParadrop() const@plt>
    0x26fc0c0: test   al,al
    0x26fc0c2: je     26fc102
    0x26fc0c4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc0c9: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fc0ce: mov    rdi,rax
    0x26fc0d1: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fc0d6: test   r15,r15
    0x26fc0d9: je     26fc102
    0x26fc0db: cmp    eax,0x1
    0x26fc0de: jne    26fc102
    0x26fc0e0: mov    edx,0x2
    0x26fc0e5: xor    ecx,ecx
    0x26fc0e7: xor    r9d,r9d
    0x26fc0ea: mov    rdi,r15
    0x26fc0ed: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fc0f2: mov    r8d,ebx
    0x26fc0f5: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fc0fa: test   al,al
    0x26fc0fc: je     26fc22e
    0x26fc102: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fc107: mov    rbx,rax
    0x26fc10a: mov    rax,QWORD PTR [rbx]
    0x26fc10d: mov    rbp,QWORD PTR [rax+0x68]
    0x26fc111: mov    esi,DWORD PTR [rsp+0x20]
    0x26fc115: mov    edx,DWORD PTR [rsp+0x24]
    0x26fc119: lea    r14,[rsp+0x108]
    0x26fc121: mov    rdi,r14
    0x26fc124: mov    ecx,r13d
    0x26fc127: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fc12c: xor    ecx,ecx
    0x26fc12e: mov    rdi,rbx
    0x26fc131: mov    rsi,QWORD PTR [rsp+0x8]
    0x26fc136: mov    rdx,r14
    0x26fc139: call   rbp
    0x26fc13b: mov    rdi,r14
    0x26fc13e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fc143: cmp    QWORD PTR [rsp+0x38],0x0
    0x26fc149: je     26fc4da
    0x26fc14f: mov    rax,QWORD PTR [rsp+0x38]
    0x26fc154: mov    rax,QWORD PTR [rax]
    0x26fc157: mov    rax,QWORD PTR [rax+0x10]
    0x26fc15b: mov    QWORD PTR [rsp+0x10],rax
    0x26fc160: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fc165: mov    rdi,rax
    0x26fc168: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fc16d: mov    DWORD PTR [rsp+0x6c],eax
    0x26fc171: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc176: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fc17b: mov    DWORD PTR [rsp+0x68],eax
    0x26fc17f: mov    rdi,QWORD PTR [rsp+0x50]
    0x26fc184: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fc189: mov    rdi,rax
    0x26fc18c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fc191: mov    QWORD PTR [rsp+0xb0],rax
    0x26fc199: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26fc19e: mov    rbx,rax
    0x26fc1a1: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc1a6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fc1ab: mov    rdi,rbx
    0x26fc1ae: mov    esi,eax
    0x26fc1b0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26fc1b5: mov    rdi,rax
    0x26fc1b8: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26fc1bd: mov    r13,rax
    0x26fc1c0: mov    r12d,DWORD PTR [rsp+0x88]
    0x26fc1c8: mov    ebp,DWORD PTR [rsp+0x8c]
    0x26fc1cf: mov    ebx,DWORD PTR [rsp+0x20]
    0x26fc1d3: mov    r14d,DWORD PTR [rsp+0x24]
    0x26fc1d8: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc1dd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc1e2: mov    r15d,DWORD PTR [rax]
    0x26fc1e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc1ea: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc1ef: mov    r10d,DWORD PTR [rax+0x4]
    0x26fc1f3: mov    eax,0x0
    0x26fc1f8: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fc1fd: lea    rsi,[rip+0x80afd7]        # 2f071db <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x1db>
    0x26fc204: mov    edx,DWORD PTR [rsp+0x6c]
    0x26fc208: mov    ecx,DWORD PTR [rsp+0x68]
    0x26fc20c: mov    r8,QWORD PTR [rsp+0xb0]
    0x26fc214: mov    r9,r13
    0x26fc217: push   r10
    0x26fc219: push   r15
    0x26fc21b: push   r14
    0x26fc21d: push   rbx
    0x26fc21e: push   rbp
    0x26fc21f: push   r12
    0x26fc221: call   QWORD PTR [rsp+0x40]
    0x26fc225: add    rsp,0x30
    0x26fc229: jmp    26fc4da
    0x26fc22e: lea    rdi,[rsp+0x90]
    0x26fc236: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fc23b: lea    rbx,[rsp+0x108]
    0x26fc243: mov    rdi,rbx
    0x26fc246: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x26fc24b: lea    rbp,[rsp+0x80]
    0x26fc253: mov    rdi,rbp
    0x26fc256: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fc25b: mov    rdi,rbp
    0x26fc25e: lea    rsi,[rsp+0x90]
    0x26fc266: call   1fb09e0 <GameCore::Unit::Commands::Paradrop::MakeRequests(GameCore::PlotCoord const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fc26b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fc270: mov    rbp,QWORD PTR [rax]
    0x26fc273: xor    ecx,ecx
    0x26fc275: mov    rdi,rax
    0x26fc278: mov    rsi,QWORD PTR [rsp+0x8]
    0x26fc27d: lea    rdx,[rsp+0x90]
    0x26fc285: mov    r8,rbx
    0x26fc288: call   QWORD PTR [rbp+0x50]
    0x26fc28b: test   al,al
    0x26fc28d: je     26fc396
    0x26fc293: mov    esi,0x7341ab55
    0x26fc298: mov    rdi,rbx
    0x26fc29b: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x26fc2a0: mov    rdi,rax
    0x26fc2a3: call   1ec9200 <int const* Data::TypedVariant::GetAs<int>() const@plt>
    0x26fc2a8: mov    r13,rax
    0x26fc2ab: mov    esi,0x7341ab55
    0x26fc2b0: mov    rdi,rbx
    0x26fc2b3: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x26fc2b8: mov    rdi,rax
    0x26fc2bb: call   1e4b770 <Data::TypedVariant::GetElementCount() const@plt>
    0x26fc2c0: mov    r14d,eax
    0x26fc2c3: mov    rdi,QWORD PTR [rsp]
    0x26fc2c7: mov    rax,QWORD PTR [rdi]
    0x26fc2ca: lea    rbp,[rsp+0x20]
    0x26fc2cf: mov    rsi,rbp
    0x26fc2d2: call   QWORD PTR [rax+0x78]
    0x26fc2d5: test   rax,rax
    0x26fc2d8: je     26fc2f4
    0x26fc2da: mov    rdi,QWORD PTR [rsp]
    0x26fc2de: mov    rax,QWORD PTR [rdi]
    0x26fc2e1: mov    rsi,rbp
    0x26fc2e4: call   QWORD PTR [rax+0x78]
    0x26fc2e7: mov    rdi,rax
    0x26fc2ea: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26fc2ef: mov    r15d,eax
    0x26fc2f2: jmp    26fc2fa
    0x26fc2f4: mov    r15d,0xffffffff
    0x26fc2fa: test   r14d,r14d
    0x26fc2fd: jle    26fc396
    0x26fc303: movsxd r14,r14d
    0x26fc306: mov    r12d,0xffffffff
    0x26fc30c: xor    ebx,ebx
    0x26fc30e: mov    ebp,0xffffffff
    0x26fc313: mov    rdi,QWORD PTR [rsp]
    0x26fc317: mov    edx,DWORD PTR [r13+rbx*4+0x0]
    0x26fc31c: mov    esi,r15d
    0x26fc31f: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x26fc324: test   ebp,ebp
    0x26fc326: js     26fc32c
    0x26fc328: cmp    eax,ebp
    0x26fc32a: jge    26fc333
    0x26fc32c: mov    r12d,DWORD PTR [r13+rbx*4+0x0]
    0x26fc331: mov    ebp,eax
    0x26fc333: add    rbx,0x1
    0x26fc337: cmp    rbx,r14
    0x26fc33a: jl     26fc313
    0x26fc33c: test   r12d,r12d
    0x26fc33f: lea    rbx,[rsp+0x108]
    0x26fc347: js     26fc396
    0x26fc349: mov    rdi,QWORD PTR [rsp]
    0x26fc34d: mov    rax,QWORD PTR [rdi]
    0x26fc350: mov    esi,r12d
    0x26fc353: call   QWORD PTR [rax+0x48]
    0x26fc356: lea    rdi,[rsp+0x80]
    0x26fc35e: mov    rsi,rax
    0x26fc361: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26fc366: lea    rdi,[rsp+0x80]
    0x26fc36e: lea    rsi,[rsp+0x90]
    0x26fc376: call   1fb09e0 <GameCore::Unit::Commands::Paradrop::MakeRequests(GameCore::PlotCoord const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fc37b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fc380: mov    rcx,QWORD PTR [rax]
    0x26fc383: mov    rdi,rax
    0x26fc386: mov    rsi,QWORD PTR [rsp+0x8]
    0x26fc38b: lea    rdx,[rsp+0x90]
    0x26fc393: call   QWORD PTR [rcx+0x68]
    0x26fc396: mov    rdi,rbx
    0x26fc399: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26fc39e: lea    rdi,[rsp+0x90]
    0x26fc3a6: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fc3ab: cmp    QWORD PTR [rsp+0x38],0x0
    0x26fc3b1: jne    26fc14f
    0x26fc3b7: jmp    26fc4da
    0x26fc3bc: nop    DWORD PTR [rax+0x0]
    0x26fc3c0: mov    QWORD PTR [rsp+0x48],rbp
    0x26fc3c5: mov    rdi,QWORD PTR [rbp+0x0]
    0x26fc3c9: mov    QWORD PTR [rsp+0x8],rdi
    0x26fc3ce: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fc3d3: mov    QWORD PTR [rsp+0x10],rax
    0x26fc3d8: mov    rax,QWORD PTR [rsp+0x18]
    0x26fc3dd: mov    r14d,DWORD PTR [rax]
    0x26fc3e0: mov    r13d,DWORD PTR [rax+0x4]
    0x26fc3e4: mov    rdi,QWORD PTR [rsp]
    0x26fc3e8: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x26fc3ed: mov    r15d,eax
    0x26fc3f0: mov    rdi,QWORD PTR [rsp]
    0x26fc3f4: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x26fc3f9: mov    ebp,eax
    0x26fc3fb: mov    rdi,QWORD PTR [rsp]
    0x26fc3ff: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x26fc404: mov    ebx,eax
    0x26fc406: mov    rdi,QWORD PTR [rsp]
    0x26fc40a: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x26fc40f: mov    r12d,eax
    0x26fc412: movzx  edx,bl
    0x26fc415: mov    edi,r14d
    0x26fc418: mov    esi,r15d
    0x26fc41b: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x26fc420: mov    r14d,eax
    0x26fc423: movzx  edx,r12b
    0x26fc427: mov    edi,r13d
    0x26fc42a: mov    esi,ebp
    0x26fc42c: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x26fc431: test   r14d,r14d
    0x26fc434: js     26fc460
    0x26fc436: cmp    eax,ebp
    0x26fc438: jge    26fc460
    0x26fc43a: cmp    r14d,r15d
    0x26fc43d: jge    26fc460
    0x26fc43f: test   eax,eax
    0x26fc441: js     26fc460
    0x26fc443: lea    r12,[rsp+0x20]
    0x26fc448: mov    rdi,r12
    0x26fc44b: mov    esi,r14d
    0x26fc44e: mov    edx,eax
    0x26fc450: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x26fc455: jmp    26fc46d
    0x26fc457: nop    WORD PTR [rax+rax*1+0x0]
    0x26fc460: lea    r12,[rsp+0x20]
    0x26fc465: mov    rdi,r12
    0x26fc468: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fc46d: mov    rdi,QWORD PTR [rsp+0x78]
    0x26fc472: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fc477: mov    rbp,QWORD PTR [rsp+0x8]
    0x26fc47c: test   rax,rax
    0x26fc47f: je     26fc4a3
    0x26fc481: mov    rdi,QWORD PTR [rsp+0x78]
    0x26fc486: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fc48b: cmp    BYTE PTR [rax],0x0
    0x26fc48e: je     26fc4a3
    0x26fc490: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc495: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x26fc49a: mov    ebx,0x1000
    0x26fc49f: test   al,al
    0x26fc4a1: je     26fc4a8
    0x26fc4a3: mov    ebx,0x1001
    0x26fc4a8: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x26fc4ad: mov    rdi,rax
    0x26fc4b0: call   1f56a60 <GameCore::Game::GlobalParameters::PLOT_WATER_DAMAGE_BASE() const@plt>
    0x26fc4b5: mov    r13d,ebx
    0x26fc4b8: or     r13d,0x80
    0x26fc4bf: test   eax,eax
    0x26fc4c1: cmovle r13d,ebx
    0x26fc4c5: test   rbp,rbp
    0x26fc4c8: je     26fc4da
    0x26fc4ca: mov    rdi,rbp
    0x26fc4cd: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fc4d2: test   al,al
    0x26fc4d4: je     26fbc8c
    0x26fc4da: mov    rbp,QWORD PTR [rsp+0x48]
    0x26fc4df: add    rbp,0x8
    0x26fc4e3: cmp    rbp,QWORD PTR [rsp+0xc8]
    0x26fc4eb: jne    26fc3c0
    0x26fc4f1: jmp    26fc823
    0x26fc4f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fc500: mov    rdi,rbx
    0x26fc503: mov    esi,DWORD PTR [rsp+0x44]
    0x26fc507: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fc50c: mov    QWORD PTR [rsp+0x18],rax
    0x26fc511: mov    rdi,rax
    0x26fc514: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fc519: test   al,al
    0x26fc51b: je     26fc860
    0x26fc521: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fc526: mov    rcx,QWORD PTR [rax]
    0x26fc529: mov    esi,0x52137a3f
    0x26fc52e: mov    rdi,rax
    0x26fc531: call   QWORD PTR [rcx+0x48]
    0x26fc534: mov    QWORD PTR [rsp+0x38],rax
    0x26fc539: lea    rdi,[rsp+0xf0]
    0x26fc541: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fc546: mov    esi,DWORD PTR [r12+0x74]
    0x26fc54b: test   esi,esi
    0x26fc54d: je     26fc567
    0x26fc54f: mov    rdi,rbx
    0x26fc552: call   1f6f410 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int) const@plt>
    0x26fc557: lea    rdi,[rsp+0xf0]
    0x26fc55f: mov    rsi,rax
    0x26fc562: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26fc567: lea    rdi,[rsp+0xd8]
    0x26fc56f: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fc574: mov    rdi,rbx
    0x26fc577: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fc57c: mov    rbp,rax
    0x26fc57f: mov    rdi,rbx
    0x26fc582: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fc587: mov    r13,rax
    0x26fc58a: mov    QWORD PTR [rsp+0xc0],rbx
    0x26fc592: cmp    rbp,r13
    0x26fc595: je     26fc76d
    0x26fc59b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fc5a0: mov    r14d,DWORD PTR [rbp+0x0]
    0x26fc5a4: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc5a9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fc5ae: mov    rdi,rax
    0x26fc5b1: mov    esi,r14d
    0x26fc5b4: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fc5b9: mov    QWORD PTR [rsp+0x108],rax
    0x26fc5c1: test   rax,rax
    0x26fc5c4: je     26fc760
    0x26fc5ca: mov    rdi,rax
    0x26fc5cd: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fc5d2: test   al,al
    0x26fc5d4: jne    26fc760
    0x26fc5da: mov    rsi,QWORD PTR [rsp+0x108]
    0x26fc5e2: lea    rdi,[rsp+0x60]
    0x26fc5e7: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fc5ec: xor    esi,esi
    0x26fc5ee: lea    rbx,[rsp+0x90]
    0x26fc5f6: mov    rdi,rbx
    0x26fc5f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fc5fe: lea    rdi,[rsp+0x60]
    0x26fc603: mov    rsi,rbx
    0x26fc606: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26fc60b: test   al,al
    0x26fc60d: jne    26fc760
    0x26fc613: lea    r15,[rsp+0xf0]
    0x26fc61b: mov    rdi,r15
    0x26fc61e: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fc623: mov    rbx,rax
    0x26fc626: mov    rdi,r15
    0x26fc629: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc62e: cmp    rbx,rax
    0x26fc631: je     26fc64e
    0x26fc633: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fc640: cmp    DWORD PTR [rbx],r14d
    0x26fc643: je     26fc64e
    0x26fc645: add    rbx,0x4
    0x26fc649: cmp    rax,rbx
    0x26fc64c: jne    26fc640
    0x26fc64e: lea    rdi,[rsp+0xf0]
    0x26fc656: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc65b: cmp    rbx,rax
    0x26fc65e: je     26fc745
    0x26fc664: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc66c: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26fc671: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc679: mov    esi,0x1
    0x26fc67e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26fc683: mov    rax,QWORD PTR [rsp+0x38]
    0x26fc688: test   rax,rax
    0x26fc68b: je     26fc760
    0x26fc691: mov    rax,QWORD PTR [rax]
    0x26fc694: mov    r15,QWORD PTR [rax+0x10]
    0x26fc698: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fc69d: mov    rdi,rax
    0x26fc6a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fc6a5: mov    DWORD PTR [rsp+0x8],eax
    0x26fc6a9: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc6ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fc6b3: mov    DWORD PTR [rsp+0x48],eax
    0x26fc6b7: mov    rdi,QWORD PTR [rsp+0x50]
    0x26fc6bc: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fc6c1: mov    rdi,rax
    0x26fc6c4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fc6c9: mov    QWORD PTR [rsp+0x10],rax
    0x26fc6ce: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26fc6d3: mov    rbx,rax
    0x26fc6d6: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc6de: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fc6e3: mov    rdi,rbx
    0x26fc6e6: mov    esi,eax
    0x26fc6e8: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26fc6ed: mov    rdi,rax
    0x26fc6f0: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26fc6f5: mov    r14,rax
    0x26fc6f8: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc700: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc705: mov    ebx,DWORD PTR [rax]
    0x26fc707: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc70f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc714: mov    r10d,DWORD PTR [rax+0x4]
    0x26fc718: mov    eax,0x0
    0x26fc71d: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fc722: lea    rsi,[rip+0x80aa7d]        # 2f071a6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x1a6>
    0x26fc729: mov    edx,DWORD PTR [rsp+0x8]
    0x26fc72d: mov    ecx,DWORD PTR [rsp+0x48]
    0x26fc731: mov    r8,QWORD PTR [rsp+0x10]
    0x26fc736: mov    r9,r14
    0x26fc739: push   r10
    0x26fc73b: push   rbx
    0x26fc73c: call   r15
    0x26fc73f: add    rsp,0x10
    0x26fc743: jmp    26fc760
    0x26fc745: lea    rdi,[rsp+0xd8]
    0x26fc74d: lea    rsi,[rsp+0x108]
    0x26fc755: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fc75a: nop    WORD PTR [rax+rax*1+0x0]
    0x26fc760: add    rbp,0x4
    0x26fc764: cmp    rbp,r13
    0x26fc767: jne    26fc5a0
    0x26fc76d: lea    rbx,[rsp+0xd8]
    0x26fc775: mov    rdi,rbx
    0x26fc778: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fc77d: mov    r14,rax
    0x26fc780: mov    rdi,rbx
    0x26fc783: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc788: mov    rcx,rsp
    0x26fc78b: mov    QWORD PTR [rsp+0x108],rcx
    0x26fc793: mov    r13,rax
    0x26fc796: mov    rax,QWORD PTR [rsp+0x18]
    0x26fc79b: mov    QWORD PTR [rsp+0x110],rax
    0x26fc7a3: mov    rax,r13
    0x26fc7a6: sub    rax,r14
    0x26fc7a9: mov    rbx,rax
    0x26fc7ac: sar    rbx,0x3
    0x26fc7b0: mov    ebp,0x0
    0x26fc7b5: mov    r9d,0x0
    0x26fc7bb: cmp    rax,0x401
    0x26fc7c1: jl     26fc7d1
    0x26fc7c3: mov    rdi,rbx
    0x26fc7c6: call   1e170a0 <std::__1::pair<GameCore::Unit::Instance**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance*>(long)@plt>
    0x26fc7cb: mov    rbp,rax
    0x26fc7ce: mov    r9,rdx
    0x26fc7d1: mov    rdi,r14
    0x26fc7d4: mov    rsi,r13
    0x26fc7d7: lea    rdx,[rsp+0x108]
    0x26fc7df: mov    rcx,rbx
    0x26fc7e2: mov    r8,rbp
    0x26fc7e5: call   2701c00 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_12&, GameCore::Unit::Instance**>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_12&, std::__1::iterator_traits<GameCore::Unit::Instance**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance**>::value_type*, long)>
    0x26fc7ea: test   rbp,rbp
    0x26fc7ed: je     26fc7f7
    0x26fc7ef: mov    rdi,rbp
    0x26fc7f2: call   1e79f60 <operator delete(void*)@plt>
    0x26fc7f7: lea    rbx,[rsp+0xd8]
    0x26fc7ff: mov    rdi,rbx
    0x26fc802: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fc807: mov    rbp,rax
    0x26fc80a: mov    rdi,rbx
    0x26fc80d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc812: mov    QWORD PTR [rsp+0xc8],rax
    0x26fc81a: cmp    rbp,rax
    0x26fc81d: jne    26fc3c0
    0x26fc823: lea    rdi,[rsp+0xd8]
    0x26fc82b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc830: lea    rdi,[rsp+0xf0]
    0x26fc838: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc83d: mov    r12,QWORD PTR [rsp+0x58]
    0x26fc842: mov    rbx,QWORD PTR [rsp+0xc0]
    0x26fc84a: mov    r13,QWORD PTR [rsp+0xb8]
    0x26fc852: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fc860: add    rbx,0x118
    0x26fc867: cmp    rbx,r13
    0x26fc86a: jne    26fc500
    0x26fc870: add    rsp,0x1f8
    0x26fc877: pop    rbx
    0x26fc878: pop    r12
    0x26fc87a: pop    r13
    0x26fc87c: pop    r14
    0x26fc87e: pop    r15
    0x26fc880: pop    rbp
    0x26fc881: ret
    0x26fc882: jmp    26fc898
    0x26fc884: jmp    26fc898
    0x26fc886: jmp    26fc898
    0x26fc888: jmp    26fc898
    0x26fc88a: jmp    26fc898
    0x26fc88c: mov    rbx,rax
    0x26fc88f: jmp    26fc8a8
    0x26fc891: jmp    26fc91f
    0x26fc896: jmp    26fc898
    0x26fc898: mov    rbx,rax
    0x26fc89b: lea    rdi,[rsp+0x108]
    0x26fc8a3: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26fc8a8: lea    rdi,[rsp+0x90]
    0x26fc8b0: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fc8b5: jmp    26fc922
    0x26fc8b7: mov    rbx,rax
    0x26fc8ba: lea    rdi,[rsp+0x1c0]
    0x26fc8c2: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26fc8c7: jmp    26fc922
    0x26fc8c9: jmp    26fc91f
    0x26fc8cb: mov    rbx,rax
    0x26fc8ce: lea    rdi,[rsp+0x108]
    0x26fc8d6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fc8db: jmp    26fc922
    0x26fc8dd: jmp    26fc91f
    0x26fc8df: jmp    26fc91f
    0x26fc8e1: mov    rbx,rax
    0x26fc8e4: lea    rdi,[rsp+0x190]
    0x26fc8ec: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26fc8f1: jmp    26fc922
    0x26fc8f3: jmp    26fc91f
    0x26fc8f5: mov    rbx,rax
    0x26fc8f8: test   rbp,rbp
    0x26fc8fb: je     26fc922
    0x26fc8fd: mov    rdi,rbp
    0x26fc900: call   1e79f60 <operator delete(void*)@plt>
    0x26fc905: jmp    26fc922
    0x26fc907: jmp    26fc91f
    0x26fc909: jmp    26fc91f
    0x26fc90b: jmp    26fc91f
    0x26fc90d: mov    rbx,rax
    0x26fc910: jmp    26fc92f
    0x26fc912: mov    rbx,rax
    0x26fc915: jmp    26fc92f
    0x26fc917: jmp    26fc91f
    0x26fc919: jmp    26fc91f
    0x26fc91b: jmp    26fc91f
    0x26fc91d: jmp    26fc91f
    0x26fc91f: mov    rbx,rax
    0x26fc922: lea    rdi,[rsp+0xd8]
    0x26fc92a: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc92f: lea    rdi,[rsp+0xf0]
    0x26fc937: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc93c: mov    rdi,rbx
    0x26fc93f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fbae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationNavalEscort
// XP2 pending 0x26fcfa0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationNavalEscort::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fcfa0: push   rbp
    0x26fcfa1: push   r15
    0x26fcfa3: push   r14
    0x26fcfa5: push   r13
    0x26fcfa7: push   r12
    0x26fcfa9: push   rbx
    0x26fcfaa: sub    rsp,0xe8
    0x26fcfb1: mov    r13,rdx
    0x26fcfb4: mov    r15,rsi
    0x26fcfb7: mov    r12,rdi
    0x26fcfba: mov    rdi,r13
    0x26fcfbd: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fcfc2: mov    rbx,rax
    0x26fcfc5: test   rbx,rbx
    0x26fcfc8: je     26fd1cc
    0x26fcfce: mov    QWORD PTR [r12+0x10],0x0
    0x26fcfd7: lea    rdi,[rsp+0x80]
    0x26fcfdf: call   1eb6d60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x26fcfe4: mov    rdi,rbx
    0x26fcfe7: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fcfec: mov    rbp,rax
    0x26fcfef: mov    rdi,rbx
    0x26fcff2: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fcff7: mov    QWORD PTR [rsp+0x48],rbx
    0x26fcffc: cmp    rbp,rax
    0x26fcfff: je     26fd1d6
    0x26fd005: xor    ecx,ecx
    0x26fd007: mov    QWORD PTR [rsp+0x8],rcx
    0x26fd00c: mov    QWORD PTR [rsp+0x40],rax
    0x26fd011: mov    rdi,rbp
    0x26fd014: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fd019: mov    r14,rax
    0x26fd01c: mov    QWORD PTR [rsp+0x20],rbp
    0x26fd021: mov    rdi,rbp
    0x26fd024: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fd029: mov    rbp,rax
    0x26fd02c: jmp    26fd034
    0x26fd02e: xchg   ax,ax
    0x26fd030: add    r14,0x4
    0x26fd034: cmp    r14,rbp
    0x26fd037: je     26fd1b0
    0x26fd03d: mov    rdi,r15
    0x26fd040: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fd045: mov    esi,DWORD PTR [r14]
    0x26fd048: mov    rdi,rax
    0x26fd04b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fd050: mov    rbx,rax
    0x26fd053: test   rbx,rbx
    0x26fd056: je     26fd030
    0x26fd058: mov    rdi,rbx
    0x26fd05b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fd060: test   al,al
    0x26fd062: jne    26fd030
    0x26fd064: mov    rdi,rbx
    0x26fd067: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd06c: cmp    eax,0x2
    0x26fd06f: jne    26fd12e
    0x26fd075: mov    rdi,rbx
    0x26fd078: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x26fd07d: test   al,al
    0x26fd07f: je     26fd12e
    0x26fd085: mov    rdi,rbx
    0x26fd088: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd08d: mov    rdi,rax
    0x26fd090: lea    rsi,[rsp+0x80]
    0x26fd098: call   1e6d100 <GameCore::Formation::Instance::GetUnits(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >*) const@plt>
    0x26fd09d: mov    QWORD PTR [rsp+0x18],r15
    0x26fd0a2: lea    rbx,[rsp+0x80]
    0x26fd0aa: mov    rdi,rbx
    0x26fd0ad: call   1ee41f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::begin()@plt>
    0x26fd0b2: mov    r15,rax
    0x26fd0b5: mov    rdi,rbx
    0x26fd0b8: call   1f2d120 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::end()@plt>
    0x26fd0bd: mov    rbx,rax
    0x26fd0c0: cmp    r15,rbx
    0x26fd0c3: je     26fd162
    0x26fd0c9: mov    QWORD PTR [rsp+0x10],rbp
    0x26fd0ce: mov    QWORD PTR [rsp+0x30],r13
    0x26fd0d3: mov    QWORD PTR [rsp+0x38],r12
    0x26fd0d8: xor    r12d,r12d
    0x26fd0db: xor    ebp,ebp
    0x26fd0dd: nop    DWORD PTR [rax]
    0x26fd0e0: mov    r13,QWORD PTR [r15]
    0x26fd0e3: mov    rdi,r13
    0x26fd0e6: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd0eb: cmp    eax,0x2
    0x26fd0ee: jne    26fd100
    0x26fd0f0: add    ebp,0x1
    0x26fd0f3: jmp    26fd10f
    0x26fd0f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fd100: mov    rdi,r13
    0x26fd103: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd108: cmp    eax,0x1
    0x26fd10b: adc    r12d,0x0
    0x26fd10f: add    r15,0x8
    0x26fd113: cmp    rbx,r15
    0x26fd116: jne    26fd0e0
    0x26fd118: test   r12d,r12d
    0x26fd11b: je     26fd16f
    0x26fd11d: mov    r12,QWORD PTR [rsp+0x38]
    0x26fd122: mov    r13,QWORD PTR [rsp+0x30]
    0x26fd127: mov    r15,QWORD PTR [rsp+0x18]
    0x26fd12c: jmp    26fd199
    0x26fd12e: mov    rdi,rbx
    0x26fd131: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd136: test   eax,eax
    0x26fd138: jne    26fd030
    0x26fd13e: mov    rdi,rbx
    0x26fd141: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd146: mov    rdi,rax
    0x26fd149: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fd14e: cmp    eax,0x1
    0x26fd151: jne    26fd030
    0x26fd157: add    DWORD PTR [r12+0x10],0xffffffff
    0x26fd15d: jmp    26fd030
    0x26fd162: add    DWORD PTR [r12+0x10],0x1
    0x26fd168: mov    r15,QWORD PTR [rsp+0x18]
    0x26fd16d: jmp    26fd19e
    0x26fd16f: mov    r12,QWORD PTR [rsp+0x38]
    0x26fd174: add    DWORD PTR [r12+0x10],0x1
    0x26fd17a: cmp    ebp,0x2
    0x26fd17d: mov    r13,QWORD PTR [rsp+0x30]
    0x26fd182: mov    r15,QWORD PTR [rsp+0x18]
    0x26fd187: jl     26fd199
    0x26fd189: mov    rax,QWORD PTR [rsp+0x8]
    0x26fd18e: lea    eax,[rax+rbp*1]
    0x26fd191: add    eax,0xffffffff
    0x26fd194: mov    QWORD PTR [rsp+0x8],rax
    0x26fd199: mov    rbp,QWORD PTR [rsp+0x10]
    0x26fd19e: add    r14,0x4
    0x26fd1a2: cmp    r14,rbp
    0x26fd1a5: jne    26fd03d
    0x26fd1ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fd1b0: mov    rbp,QWORD PTR [rsp+0x20]
    0x26fd1b5: add    rbp,0x118
    0x26fd1bc: mov    rax,QWORD PTR [rsp+0x40]
    0x26fd1c1: cmp    rbp,rax
    0x26fd1c4: jne    26fd011
    0x26fd1ca: jmp    26fd1dd
    0x26fd1cc: mov    eax,0x3
    0x26fd1d1: jmp    26fd2ec
    0x26fd1d6: xor    eax,eax
    0x26fd1d8: mov    QWORD PTR [rsp+0x8],rax
    0x26fd1dd: mov    rax,QWORD PTR [rsp+0x8]
    0x26fd1e2: sub    DWORD PTR [r12+0x10],eax
    0x26fd1e7: jle    26fd2da
    0x26fd1ed: lea    rdi,[rsp+0x50]
    0x26fd1f2: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd1f7: mov    r14,r15
    0x26fd1fa: mov    rdi,r15
    0x26fd1fd: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26fd202: mov    rbx,rax
    0x26fd205: mov    rdi,r13
    0x26fd208: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd20d: lea    rdx,[rsp+0x50]
    0x26fd212: mov    rdi,rbx
    0x26fd215: mov    esi,eax
    0x26fd217: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fd21c: lea    rdi,[rsp+0x50]
    0x26fd221: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd226: mov    DWORD PTR [rsp+0x20],eax
    0x26fd22a: mov    ebx,DWORD PTR [r12+0x10]
    0x26fd22f: mov    rdi,QWORD PTR [rsp+0x48]
    0x26fd234: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26fd239: lea    rdi,[rsp+0x68]
    0x26fd23e: mov    ecx,0xffffffff
    0x26fd243: mov    esi,ebx
    0x26fd245: mov    rdx,rax
    0x26fd248: call   1f26640 <GameCore::AI::BehaviorTree::NavalEscortEvaluator::NavalEscortEvaluator(unsigned int, GameCore::PlotCoord const&, int)@plt>
    0x26fd24d: mov    rdi,r14
    0x26fd250: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26fd255: mov    r15,rax
    0x26fd258: mov    rdi,r13
    0x26fd25b: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x26fd260: mov    ebx,eax
    0x26fd262: mov    rdi,r13
    0x26fd265: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd26a: mov    ebp,eax
    0x26fd26c: lea    rdi,[rsp+0x28]
    0x26fd271: mov    rsi,r13
    0x26fd274: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x26fd279: lea    rdi,[rsp+0x28]
    0x26fd27e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26fd283: lea    rcx,[rsp+0x68]
    0x26fd288: xor    r9d,r9d
    0x26fd28b: mov    rdi,r15
    0x26fd28e: mov    esi,ebx
    0x26fd290: mov    edx,ebp
    0x26fd292: mov    r8d,eax
    0x26fd295: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x26fd29a: mov    rdi,r14
    0x26fd29d: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26fd2a2: mov    rbx,rax
    0x26fd2a5: mov    rdi,r13
    0x26fd2a8: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd2ad: lea    rdx,[rsp+0x50]
    0x26fd2b2: mov    rdi,rbx
    0x26fd2b5: mov    esi,eax
    0x26fd2b7: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fd2bc: lea    rbx,[rsp+0x50]
    0x26fd2c1: mov    rdi,rbx
    0x26fd2c4: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd2c9: sub    eax,DWORD PTR [rsp+0x20]
    0x26fd2cd: mov    DWORD PTR [r12+0x14],eax
    0x26fd2d2: mov    rdi,rbx
    0x26fd2d5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fd2da: lea    rdi,[rsp+0x80]
    0x26fd2e2: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x26fd2e7: mov    eax,0x1
    0x26fd2ec: add    rsp,0xe8
    0x26fd2f3: pop    rbx
    0x26fd2f4: pop    r12
    0x26fd2f6: pop    r13
    0x26fd2f8: pop    r14
    0x26fd2fa: pop    r15
    0x26fd2fc: pop    rbp
    0x26fd2fd: ret
    0x26fd2fe: jmp    26fd31d
    0x26fd300: jmp    26fd308
    0x26fd302: jmp    26fd308
    0x26fd304: jmp    26fd31d
    0x26fd306: jmp    26fd31d
    0x26fd308: mov    rbx,rax
    0x26fd30b: lea    rdi,[rsp+0x50]
    0x26fd310: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fd315: jmp    26fd320
    0x26fd317: jmp    26fd31d
    0x26fd319: jmp    26fd31d
    0x26fd31b: jmp    26fd31d
    0x26fd31d: mov    rbx,rax
    0x26fd320: lea    rdi,[rsp+0x80]
    0x26fd328: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x26fd32d: mov    rdi,rbx
    0x26fd330: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fcfa0";
}
// XP2 pending 0x26fd340
const char * GameCore::AI::BehaviorTree::OperationNavalEscort::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fd340: push   rbx
    0x26fd341: mov    rbx,rcx
    0x26fd344: mov    edx,DWORD PTR [rdi+0x10]
    0x26fd347: mov    ecx,DWORD PTR [rdi+0x14]
    0x26fd34a: lea    rsi,[rip+0x809f55]        # 2f072a6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x2a6>
    0x26fd351: xor    eax,eax
    0x26fd353: mov    rdi,rbx
    0x26fd356: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fd35b: mov    rdi,rbx
    0x26fd35e: pop    rbx
    0x26fd35f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26fd340";
}
// XP2 pending 0x26fd370
void GameCore::AI::BehaviorTree::OperationNavalEscort::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fd370: push   rbp
    0x26fd371: push   r15
    0x26fd373: push   r14
    0x26fd375: push   r13
    0x26fd377: push   r12
    0x26fd379: push   rbx
    0x26fd37a: sub    rsp,0xd8
    0x26fd381: mov    r12,rcx
    0x26fd384: mov    rbx,rsi
    0x26fd387: mov    rbp,rdi
    0x26fd38a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fd38f: test   rax,rax
    0x26fd392: je     26fd3a1
    0x26fd394: mov    rdi,rbp
    0x26fd397: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fd39c: mov    r14d,DWORD PTR [rax]
    0x26fd39f: jmp    26fd3a7
    0x26fd3a1: mov    r14d,0x1
    0x26fd3a7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fd3ac: mov    QWORD PTR [rsp+0x90],rax
    0x26fd3b4: mov    rdi,rbx
    0x26fd3b7: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fd3bc: mov    rbp,rax
    0x26fd3bf: mov    rdi,r12
    0x26fd3c2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26fd3c7: test   al,al
    0x26fd3c9: je     26fd3dd
    0x26fd3cb: add    rsp,0xd8
    0x26fd3d2: pop    rbx
    0x26fd3d3: pop    r12
    0x26fd3d5: pop    r13
    0x26fd3d7: pop    r14
    0x26fd3d9: pop    r15
    0x26fd3db: pop    rbp
    0x26fd3dc: ret
    0x26fd3dd: mov    rdi,rbp
    0x26fd3e0: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fd3e5: mov    rdi,rax
    0x26fd3e8: mov    esi,r14d
    0x26fd3eb: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fd3f0: mov    QWORD PTR [rsp+0x30],rax
    0x26fd3f5: lea    rdi,[rsp+0x50]
    0x26fd3fa: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd3ff: mov    rdi,r12
    0x26fd402: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26fd407: mov    rbp,rax
    0x26fd40a: mov    rdi,rbx
    0x26fd40d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fd412: lea    rdx,[rsp+0x50]
    0x26fd417: mov    rdi,rbp
    0x26fd41a: mov    esi,eax
    0x26fd41c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fd421: lea    rdi,[rsp+0x38]
    0x26fd426: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd42b: lea    rdi,[rsp+0x50]
    0x26fd430: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd435: mov    esi,eax
    0x26fd437: lea    rdi,[rsp+0x38]
    0x26fd43c: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fd441: lea    rdi,[rsp+0xc0]
    0x26fd449: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd44e: lea    rdi,[rsp+0x50]
    0x26fd453: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd458: mov    esi,eax
    0x26fd45a: lea    rdi,[rsp+0xc0]
    0x26fd462: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fd467: lea    rdi,[rsp+0xa8]
    0x26fd46f: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fd474: lea    rdi,[rsp+0x50]
    0x26fd479: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fd47e: mov    esi,eax
    0x26fd480: lea    rdi,[rsp+0xa8]
    0x26fd488: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fd48d: lea    rbx,[rsp+0x50]
    0x26fd492: mov    rdi,rbx
    0x26fd495: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd49a: mov    rbp,rax
    0x26fd49d: mov    rdi,rbx
    0x26fd4a0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd4a5: mov    rbx,rax
    0x26fd4a8: cmp    rbp,rbx
    0x26fd4ab: je     26fd5a3
    0x26fd4b1: xor    r15d,r15d
    0x26fd4b4: mov    r13,rsp
    0x26fd4b7: lea    r14,[rsp+0x38]
    0x26fd4bc: nop    DWORD PTR [rax+0x0]
    0x26fd4c0: mov    rdi,r12
    0x26fd4c3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fd4c8: mov    esi,DWORD PTR [rbp+0x0]
    0x26fd4cb: mov    rdi,rax
    0x26fd4ce: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fd4d3: mov    QWORD PTR [rsp],rax
    0x26fd4d7: test   rax,rax
    0x26fd4da: je     26fd590
    0x26fd4e0: mov    rdi,rax
    0x26fd4e3: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fd4e8: test   al,al
    0x26fd4ea: jne    26fd590
    0x26fd4f0: mov    rdi,QWORD PTR [rsp]
    0x26fd4f4: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd4f9: mov    rdi,QWORD PTR [rsp]
    0x26fd4fd: test   eax,eax
    0x26fd4ff: je     26fd55b
    0x26fd501: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fd506: cmp    eax,0x2
    0x26fd509: jne    26fd590
    0x26fd50f: mov    rdi,QWORD PTR [rsp]
    0x26fd513: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x26fd518: test   al,al
    0x26fd51a: je     26fd590
    0x26fd51c: mov    rdi,QWORD PTR [rsp]
    0x26fd520: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd525: mov    rdi,rax
    0x26fd528: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x26fd52d: test   eax,eax
    0x26fd52f: je     26fd590
    0x26fd531: mov    rdi,QWORD PTR [rsp]
    0x26fd535: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd53a: mov    rdi,rax
    0x26fd53d: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x26fd542: mov    r15b,0x1
    0x26fd545: test   eax,eax
    0x26fd547: je     26fd590
    0x26fd549: lea    rdi,[rsp+0xa8]
    0x26fd551: mov    rsi,r13
    0x26fd554: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd559: jmp    26fd590
    0x26fd55b: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd560: mov    rdi,rax
    0x26fd563: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fd568: cmp    eax,0x2
    0x26fd56b: jb     26fd57f
    0x26fd56d: lea    rdi,[rsp+0xc0]
    0x26fd575: mov    rsi,r13
    0x26fd578: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd57d: jmp    26fd590
    0x26fd57f: mov    rdi,r14
    0x26fd582: mov    rsi,r13
    0x26fd585: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd58a: nop    WORD PTR [rax+rax*1+0x0]
    0x26fd590: add    rbp,0x4
    0x26fd594: cmp    rbx,rbp
    0x26fd597: jne    26fd4c0
    0x26fd59d: test   r15b,0x1
    0x26fd5a1: jne    26fd5e6
    0x26fd5a3: lea    rbp,[rsp+0x38]
    0x26fd5a8: mov    rdi,rbp
    0x26fd5ab: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd5b0: mov    rbx,rax
    0x26fd5b3: mov    rdi,rbp
    0x26fd5b6: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd5bb: mov    rbp,rax
    0x26fd5be: cmp    rbx,rbp
    0x26fd5c1: je     26fd5e6
    0x26fd5c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fd5d0: mov    rdi,QWORD PTR [rbx]
    0x26fd5d3: mov    esi,0xffffffff
    0x26fd5d8: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26fd5dd: add    rbx,0x8
    0x26fd5e1: cmp    rbp,rbx
    0x26fd5e4: jne    26fd5d0
    0x26fd5e6: lea    rbp,[rsp+0xc0]
    0x26fd5ee: mov    rdi,rbp
    0x26fd5f1: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd5f6: mov    rbx,rax
    0x26fd5f9: mov    rdi,rbp
    0x26fd5fc: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd601: mov    r12,rax
    0x26fd604: cmp    rbx,r12
    0x26fd607: je     26fd6cd
    0x26fd60d: lea    r14,[rsp+0xa0]
    0x26fd615: mov    r15,rsp
    0x26fd618: lea    r13,[rsp+0x68]
    0x26fd61d: nop    DWORD PTR [rax]
    0x26fd620: mov    rsi,QWORD PTR [rbx]
    0x26fd623: mov    rdi,r14
    0x26fd626: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fd62b: xor    esi,esi
    0x26fd62d: mov    rdi,r15
    0x26fd630: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fd635: mov    rdi,r14
    0x26fd638: mov    rsi,r15
    0x26fd63b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fd640: test   al,al
    0x26fd642: je     26fd6c0
    0x26fd644: mov    rax,QWORD PTR [rsp+0x30]
    0x26fd649: mov    esi,DWORD PTR [rax]
    0x26fd64b: mov    edx,DWORD PTR [rax+0x4]
    0x26fd64e: xor    ecx,ecx
    0x26fd650: mov    rdi,r15
    0x26fd653: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd658: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd65d: mov    rbp,QWORD PTR [rax]
    0x26fd660: mov    rsi,QWORD PTR [rbx]
    0x26fd663: xor    ecx,ecx
    0x26fd665: mov    rdi,rax
    0x26fd668: mov    rdx,r15
    0x26fd66b: call   QWORD PTR [rbp+0x68]
    0x26fd66e: mov    rdi,QWORD PTR [rbx]
    0x26fd671: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd676: mov    rdi,rax
    0x26fd679: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fd67e: cmp    eax,0x1
    0x26fd681: jne    26fd6b8
    0x26fd683: mov    rsi,QWORD PTR [rbx]
    0x26fd686: lea    rdi,[rsp+0x28]
    0x26fd68b: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fd690: xor    esi,esi
    0x26fd692: mov    rdi,r13
    0x26fd695: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fd69a: lea    rdi,[rsp+0x28]
    0x26fd69f: mov    rsi,r13
    0x26fd6a2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fd6a7: test   al,al
    0x26fd6a9: je     26fd6b8
    0x26fd6ab: lea    rdi,[rsp+0x38]
    0x26fd6b0: mov    rsi,rbx
    0x26fd6b3: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fd6b8: mov    rdi,r15
    0x26fd6bb: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd6c0: add    rbx,0x8
    0x26fd6c4: cmp    r12,rbx
    0x26fd6c7: jne    26fd620
    0x26fd6cd: lea    rbx,[rsp+0xa8]
    0x26fd6d5: mov    rdi,rbx
    0x26fd6d8: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd6dd: mov    r14,rax
    0x26fd6e0: mov    rdi,rbx
    0x26fd6e3: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd6e8: mov    r12,rax
    0x26fd6eb: cmp    r14,r12
    0x26fd6ee: je     26fd9ee
    0x26fd6f4: lea    r13,[rsp+0x38]
    0x26fd6f9: mov    QWORD PTR [rsp+0x88],r12
    0x26fd701: mov    rdi,r13
    0x26fd704: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fd709: mov    rbx,rax
    0x26fd70c: mov    rdi,r13
    0x26fd70f: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fd714: mov    rbp,rax
    0x26fd717: cmp    rbx,rbp
    0x26fd71a: je     26fd9e1
    0x26fd720: xor    r15d,r15d
    0x26fd723: xor    r12d,r12d
    0x26fd726: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fd730: mov    rdi,QWORD PTR [r14]
    0x26fd733: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd738: mov    r13,rax
    0x26fd73b: mov    rdi,QWORD PTR [rbx]
    0x26fd73e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd743: mov    rdi,QWORD PTR [rsp+0x90]
    0x26fd74b: mov    rsi,r13
    0x26fd74e: mov    rdx,rax
    0x26fd751: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fd756: test   r15,r15
    0x26fd759: je     26fd760
    0x26fd75b: cmp    eax,r12d
    0x26fd75e: jge    26fd766
    0x26fd760: mov    r15,QWORD PTR [rbx]
    0x26fd763: mov    r12d,eax
    0x26fd766: add    rbx,0x8
    0x26fd76a: cmp    rbp,rbx
    0x26fd76d: jne    26fd730
    0x26fd76f: test   r15,r15
    0x26fd772: mov    r12,QWORD PTR [rsp+0x88]
    0x26fd77a: lea    r13,[rsp+0x38]
    0x26fd77f: je     26fd9e1
    0x26fd785: mov    rdi,QWORD PTR [r14]
    0x26fd788: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd78d: mov    ebx,DWORD PTR [rax]
    0x26fd78f: mov    rdi,QWORD PTR [r14]
    0x26fd792: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd797: mov    edx,DWORD PTR [rax+0x4]
    0x26fd79a: xor    ecx,ecx
    0x26fd79c: mov    rdi,rsp
    0x26fd79f: mov    esi,ebx
    0x26fd7a1: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd7a6: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd7ab: mov    rbp,QWORD PTR [rax]
    0x26fd7ae: xor    ecx,ecx
    0x26fd7b0: mov    rdi,rax
    0x26fd7b3: mov    rsi,r15
    0x26fd7b6: mov    rdx,rsp
    0x26fd7b9: call   QWORD PTR [rbp+0x68]
    0x26fd7bc: mov    rdi,r15
    0x26fd7bf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd7c4: mov    rbx,rax
    0x26fd7c7: mov    rdi,QWORD PTR [r14]
    0x26fd7ca: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd7cf: mov    rdi,rbx
    0x26fd7d2: mov    rsi,rax
    0x26fd7d5: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fd7da: test   al,al
    0x26fd7dc: je     26fd842
    0x26fd7de: lea    rbx,[rsp+0x68]
    0x26fd7e3: mov    rdi,rbx
    0x26fd7e6: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fd7eb: lea    rbp,[rsp+0x98]
    0x26fd7f3: mov    rdi,rbp
    0x26fd7f6: mov    rsi,r15
    0x26fd7f9: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26fd7fe: mov    rdi,rbp
    0x26fd801: mov    rsi,rbx
    0x26fd804: call   1f52960 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::Player::UnitID const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fd809: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd80e: mov    rbp,QWORD PTR [rax]
    0x26fd811: xor    ecx,ecx
    0x26fd813: xor    r8d,r8d
    0x26fd816: mov    rdi,rax
    0x26fd819: mov    rsi,r15
    0x26fd81c: mov    rdx,rbx
    0x26fd81f: call   QWORD PTR [rbp+0x50]
    0x26fd822: test   al,al
    0x26fd824: je     26fd83a
    0x26fd826: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd82b: mov    rcx,QWORD PTR [rax]
    0x26fd82e: mov    rdi,rax
    0x26fd831: mov    rsi,r15
    0x26fd834: mov    rdx,rbx
    0x26fd837: call   QWORD PTR [rcx+0x68]
    0x26fd83a: mov    rdi,rbx
    0x26fd83d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fd842: mov    rdi,QWORD PTR [r14]
    0x26fd845: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd84a: lea    rdi,[rsp+0x20]
    0x26fd84f: mov    rsi,rax
    0x26fd852: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26fd857: xor    esi,esi
    0x26fd859: lea    rbx,[rsp+0x68]
    0x26fd85e: mov    rdi,rbx
    0x26fd861: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fd866: lea    rdi,[rsp+0x20]
    0x26fd86b: mov    rsi,rbx
    0x26fd86e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26fd873: test   al,al
    0x26fd875: je     26fd9d9
    0x26fd87b: mov    rdi,QWORD PTR [r14]
    0x26fd87e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd883: mov    rbx,rax
    0x26fd886: mov    rdi,r15
    0x26fd889: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd88e: mov    rdi,rbx
    0x26fd891: mov    rsi,rax
    0x26fd894: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fd899: test   al,al
    0x26fd89b: je     26fd97b
    0x26fd8a1: mov    rdi,r15
    0x26fd8a4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd8a9: mov    ebx,DWORD PTR [rax]
    0x26fd8ab: mov    rdi,r15
    0x26fd8ae: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd8b3: mov    edx,DWORD PTR [rax+0x4]
    0x26fd8b6: mov    ecx,0x8
    0x26fd8bb: lea    rdi,[rsp+0x68]
    0x26fd8c0: mov    esi,ebx
    0x26fd8c2: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd8c7: mov    rdi,rsp
    0x26fd8ca: lea    rbx,[rsp+0x68]
    0x26fd8cf: mov    rsi,rbx
    0x26fd8d2: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26fd8d7: mov    rdi,rbx
    0x26fd8da: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd8df: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd8e4: mov    rbp,QWORD PTR [rax]
    0x26fd8e7: mov    rsi,QWORD PTR [r14]
    0x26fd8ea: xor    ecx,ecx
    0x26fd8ec: mov    rdi,rax
    0x26fd8ef: mov    rdx,rsp
    0x26fd8f2: call   QWORD PTR [rbp+0x68]
    0x26fd8f5: mov    rdi,r15
    0x26fd8f8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd8fd: mov    rbx,rax
    0x26fd900: mov    rdi,QWORD PTR [r14]
    0x26fd903: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fd908: mov    rdi,rbx
    0x26fd90b: mov    rsi,rax
    0x26fd90e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fd913: test   al,al
    0x26fd915: je     26fd97b
    0x26fd917: lea    rbx,[rsp+0x68]
    0x26fd91c: mov    rdi,rbx
    0x26fd91f: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fd924: mov    rsi,QWORD PTR [r14]
    0x26fd927: lea    rbp,[rsp+0x98]
    0x26fd92f: mov    rdi,rbp
    0x26fd932: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26fd937: mov    rdi,rbp
    0x26fd93a: mov    rsi,rbx
    0x26fd93d: call   1f52960 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::Player::UnitID const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fd942: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd947: mov    rbp,QWORD PTR [rax]
    0x26fd94a: mov    rsi,QWORD PTR [r14]
    0x26fd94d: xor    ecx,ecx
    0x26fd94f: xor    r8d,r8d
    0x26fd952: mov    rdi,rax
    0x26fd955: mov    rdx,rbx
    0x26fd958: call   QWORD PTR [rbp+0x50]
    0x26fd95b: test   al,al
    0x26fd95d: je     26fd973
    0x26fd95f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fd964: mov    rcx,QWORD PTR [rax]
    0x26fd967: mov    rsi,QWORD PTR [r14]
    0x26fd96a: mov    rdi,rax
    0x26fd96d: mov    rdx,rbx
    0x26fd970: call   QWORD PTR [rcx+0x68]
    0x26fd973: mov    rdi,rbx
    0x26fd976: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fd97b: mov    rax,QWORD PTR [rsp+0x30]
    0x26fd980: mov    ebx,DWORD PTR [rax]
    0x26fd982: mov    ebp,DWORD PTR [rax+0x4]
    0x26fd985: mov    rdi,QWORD PTR [r14]
    0x26fd988: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fd98d: mov    rdi,rax
    0x26fd990: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x26fd995: lea    r15,[rsp+0x68]
    0x26fd99a: xor    ecx,ecx
    0x26fd99c: test   eax,eax
    0x26fd99e: setne  cl
    0x26fd9a1: shl    ecx,0x3
    0x26fd9a4: mov    rdi,r15
    0x26fd9a7: mov    esi,ebx
    0x26fd9a9: mov    edx,ebp
    0x26fd9ab: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fd9b0: mov    rdi,rsp
    0x26fd9b3: mov    rsi,r15
    0x26fd9b6: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26fd9bb: mov    rdi,r15
    0x26fd9be: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd9c3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fd9c8: mov    rbp,QWORD PTR [rax]
    0x26fd9cb: mov    rsi,QWORD PTR [r14]
    0x26fd9ce: xor    ecx,ecx
    0x26fd9d0: mov    rdi,rax
    0x26fd9d3: mov    rdx,rsp
    0x26fd9d6: call   QWORD PTR [rbp+0x68]
    0x26fd9d9: mov    rdi,rsp
    0x26fd9dc: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fd9e1: add    r14,0x8
    0x26fd9e5: cmp    r14,r12
    0x26fd9e8: jne    26fd701
    0x26fd9ee: lea    rdi,[rsp+0xa8]
    0x26fd9f6: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fd9fb: lea    rdi,[rsp+0xc0]
    0x26fda03: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda08: lea    rdi,[rsp+0x38]
    0x26fda0d: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda12: lea    rdi,[rsp+0x50]
    0x26fda17: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda1c: jmp    26fd3cb
    0x26fda21: jmp    26fda7d
    0x26fda23: mov    rbx,rax
    0x26fda26: jmp    26fda8d
    0x26fda28: mov    rbx,rax
    0x26fda2b: jmp    26fda8d
    0x26fda2d: mov    rbx,rax
    0x26fda30: jmp    26fda9a
    0x26fda32: mov    rbx,rax
    0x26fda35: jmp    26fda9a
    0x26fda37: mov    rbx,rax
    0x26fda3a: jmp    26fdaa4
    0x26fda3c: mov    rbx,rax
    0x26fda3f: jmp    26fdaa4
    0x26fda41: jmp    26fda6c
    0x26fda43: jmp    26fda51
    0x26fda45: jmp    26fda51
    0x26fda47: jmp    26fda6c
    0x26fda49: jmp    26fda6c
    0x26fda4b: jmp    26fda6c
    0x26fda4d: jmp    26fda6c
    0x26fda4f: jmp    26fda51
    0x26fda51: mov    rbx,rax
    0x26fda54: lea    rdi,[rsp+0x68]
    0x26fda59: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fda5e: jmp    26fda6f
    0x26fda60: jmp    26fda7d
    0x26fda62: jmp    26fda6c
    0x26fda64: jmp    26fda6c
    0x26fda66: jmp    26fda7d
    0x26fda68: jmp    26fda7d
    0x26fda6a: jmp    26fda7d
    0x26fda6c: mov    rbx,rax
    0x26fda6f: mov    rdi,rsp
    0x26fda72: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fda77: jmp    26fda80
    0x26fda79: jmp    26fda7d
    0x26fda7b: jmp    26fda7d
    0x26fda7d: mov    rbx,rax
    0x26fda80: lea    rdi,[rsp+0xa8]
    0x26fda88: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda8d: lea    rdi,[rsp+0xc0]
    0x26fda95: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fda9a: lea    rdi,[rsp+0x38]
    0x26fda9f: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fdaa4: lea    rdi,[rsp+0x50]
    0x26fdaa9: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fdaae: mov    rdi,rbx
    0x26fdab1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fd370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::RecruitUnitsNode
// XP2 pending 0x26f9550
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::RecruitUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f9550: push   rbp
    0x26f9551: push   r15
    0x26f9553: push   r14
    0x26f9555: push   r13
    0x26f9557: push   r12
    0x26f9559: push   rbx
    0x26f955a: sub    rsp,0x78
    0x26f955e: mov    r14,rcx
    0x26f9561: mov    ebx,esi
    0x26f9563: mov    r15,rdi
    0x26f9566: mov    QWORD PTR [rsp+0x30],r8
    0x26f956b: mov    rdi,r8
    0x26f956e: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f9573: mov    r12,rax
    0x26f9576: test   r12,r12
    0x26f9579: je     26f9587
    0x26f957b: test   ebx,ebx
    0x26f957d: je     26f9591
    0x26f957f: xor    r13d,r13d
    0x26f9582: jmp    26f9665
    0x26f9587: mov    ebx,0x4
    0x26f958c: jmp    26f9a9a
    0x26f9591: lea    rdi,[rsp+0x60]
    0x26f9596: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f959b: mov    rdi,r14
    0x26f959e: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f95a3: mov    rbx,rax
    0x26f95a6: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f95ab: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f95b0: lea    rdx,[rsp+0x60]
    0x26f95b5: mov    rdi,rbx
    0x26f95b8: mov    esi,eax
    0x26f95ba: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f95bf: lea    rdi,[rsp+0x60]
    0x26f95c4: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f95c9: cmp    eax,DWORD PTR [r15+0x80]
    0x26f95d0: jne    26f95d7
    0x26f95d2: xor    r13d,r13d
    0x26f95d5: jmp    26f963e
    0x26f95d7: lea    rbp,[rsp+0x60]
    0x26f95dc: mov    rdi,rbp
    0x26f95df: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f95e4: mov    rbx,rax
    0x26f95e7: mov    rdi,rbp
    0x26f95ea: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f95ef: mov    r13,rax
    0x26f95f2: cmp    rbx,r13
    0x26f95f5: je     26f962f
    0x26f95f7: nop    WORD PTR [rax+rax*1+0x0]
    0x26f9600: mov    ebp,DWORD PTR [rbx]
    0x26f9602: mov    rdi,r14
    0x26f9605: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f960a: mov    rdi,rax
    0x26f960d: mov    esi,ebp
    0x26f960f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f9614: test   rax,rax
    0x26f9617: je     26f9626
    0x26f9619: xor    edx,edx
    0x26f961b: mov    rdi,r12
    0x26f961e: mov    rsi,rax
    0x26f9621: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x26f9626: add    rbx,0x4
    0x26f962a: cmp    r13,rbx
    0x26f962d: jne    26f9600
    0x26f962f: mov    r13b,0x1
    0x26f9632: xor    esi,esi
    0x26f9634: xor    edx,edx
    0x26f9636: mov    rdi,r12
    0x26f9639: call   1ed2380 <GameCore::AI::Operation::Operation::UpdateUnits(bool, bool)@plt>
    0x26f963e: lea    rbx,[rsp+0x60]
    0x26f9643: mov    rdi,rbx
    0x26f9646: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f964b: mov    DWORD PTR [r15+0x80],eax
    0x26f9652: mov    DWORD PTR [r15+0x8c],0xffffffff
    0x26f965d: mov    rdi,rbx
    0x26f9660: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f9665: lea    rbx,[r15+0x60]
    0x26f9669: mov    rdi,rbx
    0x26f966c: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f9671: test   rax,rax
    0x26f9674: je     26f968a
    0x26f9676: mov    rdi,rbx
    0x26f9679: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f967e: cmp    BYTE PTR [rax],0x0
    0x26f9681: setne  al
    0x26f9684: mov    DWORD PTR [rsp+0x10],eax
    0x26f9688: jmp    26f9692
    0x26f968a: mov    DWORD PTR [rsp+0x10],0x0
    0x26f9692: mov    rdi,r15
    0x26f9695: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f969a: test   rax,rax
    0x26f969d: je     26f96b0
    0x26f969f: mov    rdi,r15
    0x26f96a2: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f96a7: cmp    BYTE PTR [rax],0x0
    0x26f96aa: setne  bpl
    0x26f96ae: jmp    26f96b2
    0x26f96b0: xor    ebp,ebp
    0x26f96b2: lea    rbx,[r15+0x30]
    0x26f96b6: mov    rdi,rbx
    0x26f96b9: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f96be: test   rax,rax
    0x26f96c1: je     26f96d5
    0x26f96c3: mov    rdi,rbx
    0x26f96c6: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f96cb: cmp    BYTE PTR [rax],0x0
    0x26f96ce: setne  BYTE PTR [rsp+0xf]
    0x26f96d3: jmp    26f96da
    0x26f96d5: mov    BYTE PTR [rsp+0xf],0x1
    0x26f96da: lea    rbx,[r15+0x20]
    0x26f96de: mov    rdi,rbx
    0x26f96e1: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f96e6: test   rax,rax
    0x26f96e9: mov    QWORD PTR [rsp+0x28],r15
    0x26f96ee: mov    DWORD PTR [rsp+0x14],r13d
    0x26f96f3: je     26f9701
    0x26f96f5: mov    rdi,rbx
    0x26f96f8: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f96fd: mov    ecx,DWORD PTR [rax]
    0x26f96ff: jmp    26f9706
    0x26f9701: mov    ecx,0xffffffff
    0x26f9706: mov    DWORD PTR [rsp+0x24],ebp
    0x26f970a: movzx  edx,bpl
    0x26f970e: lea    rdi,[rsp+0x60]
    0x26f9713: mov    QWORD PTR [rsp+0x18],r12
    0x26f9718: mov    rsi,r12
    0x26f971b: call   1e4c120 <GameCore::AI::BehaviorTree::OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation&, bool, int)@plt>
    0x26f9720: mov    rdi,r14
    0x26f9723: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f9728: mov    rbp,rax
    0x26f972b: mov    r13,r14
    0x26f972e: mov    r14,QWORD PTR [rsp+0x30]
    0x26f9733: mov    rdi,r14
    0x26f9736: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x26f973b: mov    ebx,eax
    0x26f973d: mov    rdi,r14
    0x26f9740: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f9745: mov    r15d,eax
    0x26f9748: lea    r12,[rsp+0x48]
    0x26f974d: mov    rdi,r12
    0x26f9750: mov    rsi,r14
    0x26f9753: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x26f9758: mov    rdi,r12
    0x26f975b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26f9760: movzx  r9d,BYTE PTR [rsp+0x10]
    0x26f9766: mov    rdi,rbp
    0x26f9769: mov    esi,ebx
    0x26f976b: mov    edx,r15d
    0x26f976e: lea    rcx,[rsp+0x60]
    0x26f9773: mov    r8d,eax
    0x26f9776: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x26f977b: lea    rdi,[rsp+0x48]
    0x26f9780: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f9785: mov    r12,r13
    0x26f9788: mov    rdi,r13
    0x26f978b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f9790: mov    rbx,rax
    0x26f9793: mov    rdi,r14
    0x26f9796: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f979b: mov    r15,QWORD PTR [rsp+0x28]
    0x26f97a0: lea    rdx,[rsp+0x48]
    0x26f97a5: mov    rdi,rbx
    0x26f97a8: mov    esi,eax
    0x26f97aa: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f97af: lea    rbx,[rsp+0x48]
    0x26f97b4: mov    rdi,rbx
    0x26f97b7: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f97bc: mov    DWORD PTR [r15+0x84],eax
    0x26f97c3: mov    rdi,rbx
    0x26f97c6: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f97cb: mov    rbp,rax
    0x26f97ce: mov    rdi,rbx
    0x26f97d1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f97d6: mov    r13,rax
    0x26f97d9: cmp    rbp,r13
    0x26f97dc: mov    r14,r12
    0x26f97df: je     26f982f
    0x26f97e1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f97f0: mov    ebx,DWORD PTR [rbp+0x0]
    0x26f97f3: mov    rdi,r14
    0x26f97f6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f97fb: mov    rdi,rax
    0x26f97fe: mov    esi,ebx
    0x26f9800: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f9805: mov    rbx,rax
    0x26f9808: test   rbx,rbx
    0x26f980b: je     26f9826
    0x26f980d: mov    rdi,rbx
    0x26f9810: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26f9815: mov    edi,eax
    0x26f9817: call   1e81280 <GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes)@plt>
    0x26f981c: mov    rdi,rbx
    0x26f981f: mov    esi,eax
    0x26f9821: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f9826: add    rbp,0x4
    0x26f982a: cmp    r13,rbp
    0x26f982d: jne    26f97f0
    0x26f982f: cmp    BYTE PTR [rsp+0x14],0x0
    0x26f9834: jne    26f9846
    0x26f9836: mov    eax,DWORD PTR [r15+0x84]
    0x26f983d: cmp    eax,DWORD PTR [r15+0x80]
    0x26f9844: jle    26f9857
    0x26f9846: mov    esi,0x1
    0x26f984b: xor    edx,edx
    0x26f984d: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9852: call   1ed2380 <GameCore::AI::Operation::Operation::UpdateUnits(bool, bool)@plt>
    0x26f9857: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f985c: mov    rcx,QWORD PTR [rax]
    0x26f985f: mov    esi,0x52137a3f
    0x26f9864: mov    rdi,rax
    0x26f9867: call   QWORD PTR [rcx+0x48]
    0x26f986a: mov    r13,rax
    0x26f986d: test   r13,r13
    0x26f9870: je     26f992a
    0x26f9876: mov    rax,QWORD PTR [r13+0x0]
    0x26f987a: mov    r15,QWORD PTR [rax+0x10]
    0x26f987e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f9883: mov    rdi,rax
    0x26f9886: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f988b: mov    DWORD PTR [rsp+0x10],eax
    0x26f988f: mov    rdi,r12
    0x26f9892: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9897: mov    DWORD PTR [rsp+0x14],eax
    0x26f989b: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f98a0: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f98a5: mov    rdi,rax
    0x26f98a8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f98ad: mov    r14,rax
    0x26f98b0: mov    rax,QWORD PTR [rsp+0x28]
    0x26f98b5: mov    r12d,DWORD PTR [rax+0x84]
    0x26f98bc: mov    ebx,r12d
    0x26f98bf: sub    ebx,DWORD PTR [rax+0x80]
    0x26f98c5: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f98ca: call   1e331d0 <GameCore::AI::Operation::Operation::GetNeededUnit() const@plt>
    0x26f98cf: cmp    eax,0xffffffff
    0x26f98d2: je     26f98fd
    0x26f98d4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26f98d9: mov    rbp,rax
    0x26f98dc: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f98e1: call   1e331d0 <GameCore::AI::Operation::Operation::GetNeededUnit() const@plt>
    0x26f98e6: mov    rdi,rbp
    0x26f98e9: mov    esi,eax
    0x26f98eb: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26f98f0: mov    rdi,rax
    0x26f98f3: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f98f8: mov    rbp,rax
    0x26f98fb: jmp    26f9904
    0x26f98fd: lea    rbp,[rip+0x7a63be]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x26f9904: lea    rsi,[rip+0x80d77a]        # 2f07085 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x85>
    0x26f990b: mov    eax,0x0
    0x26f9910: mov    rdi,r13
    0x26f9913: mov    edx,DWORD PTR [rsp+0x10]
    0x26f9917: mov    ecx,DWORD PTR [rsp+0x14]
    0x26f991b: mov    r8,r14
    0x26f991e: mov    r9d,r12d
    0x26f9921: push   rbp
    0x26f9922: push   rbx
    0x26f9923: call   r15
    0x26f9926: add    rsp,0x10
    0x26f992a: mov    rbp,QWORD PTR [rsp+0x28]
    0x26f992f: cmp    BYTE PTR [rbp+0x88],0x0
    0x26f9936: mov    r15,QWORD PTR [rsp+0x18]
    0x26f993b: je     26f994b
    0x26f993d: lea    rdi,[rsp+0x48]
    0x26f9942: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f9947: test   eax,eax
    0x26f9949: je     26f99c6
    0x26f994b: lea    rbx,[rbp+0x10]
    0x26f994f: mov    rdi,rbx
    0x26f9952: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9957: test   rax,rax
    0x26f995a: je     26f99b3
    0x26f995c: mov    rdi,rbx
    0x26f995f: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9964: mov    edx,DWORD PTR [rax]
    0x26f9966: lea    rdi,[rsp+0x38]
    0x26f996b: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f9970: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26f9975: lea    rdi,[rsp+0x38]
    0x26f997a: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26f997f: test   rax,rax
    0x26f9982: je     26f9a09
    0x26f9988: lea    rdi,[rsp+0x38]
    0x26f998d: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26f9992: mov    rdi,rax
    0x26f9995: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f999a: cmp    eax,0x4
    0x26f999d: jne    26f9a0e
    0x26f999f: lea    rdi,[rsp+0x38]
    0x26f99a4: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f99a9: mov    ebx,0x3
    0x26f99ae: jmp    26f9a90
    0x26f99b3: xor    r14d,r14d
    0x26f99b6: cmp    BYTE PTR [rsp+0xf],0x0
    0x26f99bb: jne    26f9a4d
    0x26f99c1: jmp    26f9a68
    0x26f99c6: lea    rdi,[rsp+0x48]
    0x26f99cb: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f99d0: test   eax,eax
    0x26f99d2: je     26f9acc
    0x26f99d8: cmp    BYTE PTR [rsp+0x24],0x0
    0x26f99dd: jne    26f994b
    0x26f99e3: mov    rdi,r15
    0x26f99e6: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x26f99eb: test   al,al
    0x26f99ed: mov    rbp,QWORD PTR [rsp+0x28]
    0x26f99f2: mov    r15,QWORD PTR [rsp+0x18]
    0x26f99f7: jne    26f994b
    0x26f99fd: mov    BYTE PTR [rbp+0x88],0x0
    0x26f9a04: jmp    26f994b
    0x26f9a09: xor    r14d,r14d
    0x26f9a0c: jmp    26f9a3c
    0x26f9a0e: lea    rdi,[rsp+0x38]
    0x26f9a13: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26f9a18: mov    rdi,rax
    0x26f9a1b: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f9a20: mov    r14b,0x1
    0x26f9a23: cmp    eax,0x7
    0x26f9a26: jne    26f9a3c
    0x26f9a28: mov    rdi,rbx
    0x26f9a2b: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9a30: mov    esi,DWORD PTR [rax]
    0x26f9a32: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f9a37: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26f9a3c: lea    rdi,[rsp+0x38]
    0x26f9a41: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9a46: cmp    BYTE PTR [rsp+0xf],0x0
    0x26f9a4b: je     26f9a68
    0x26f9a4d: mov    rdi,r15
    0x26f9a50: call   1e331d0 <GameCore::AI::Operation::Operation::GetNeededUnit() const@plt>
    0x26f9a55: cmp    eax,0xffffffff
    0x26f9a58: je     26f9a68
    0x26f9a5a: mov    rdi,r15
    0x26f9a5d: call   1e331d0 <GameCore::AI::Operation::Operation::GetNeededUnit() const@plt>
    0x26f9a62: mov    DWORD PTR [rbp+0x8c],eax
    0x26f9a68: cmp    BYTE PTR [rbp+0x88],0x0
    0x26f9a6f: jne    26f9a84
    0x26f9a71: mov    rdi,r15
    0x26f9a74: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x26f9a79: mov    ecx,DWORD PTR [rsp+0x24]
    0x26f9a7d: or     cl,al
    0x26f9a7f: cmp    cl,0x1
    0x26f9a82: jne    26f9aab
    0x26f9a84: mov    BYTE PTR [rbp+0x88],0x1
    0x26f9a8b: mov    ebx,0x1
    0x26f9a90: lea    rdi,[rsp+0x48]
    0x26f9a95: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f9a9a: mov    eax,ebx
    0x26f9a9c: add    rsp,0x78
    0x26f9aa0: pop    rbx
    0x26f9aa1: pop    r12
    0x26f9aa3: pop    r13
    0x26f9aa5: pop    r14
    0x26f9aa7: pop    r15
    0x26f9aa9: pop    rbp
    0x26f9aaa: ret
    0x26f9aab: test   r14b,r14b
    0x26f9aae: jne    26f9ac5
    0x26f9ab0: mov    ebx,0x3
    0x26f9ab5: cmp    BYTE PTR [rsp+0xf],0x0
    0x26f9aba: je     26f9a90
    0x26f9abc: cmp    DWORD PTR [rbp+0x8c],0xffffffff
    0x26f9ac3: je     26f9a90
    0x26f9ac5: mov    ebx,0x2
    0x26f9aca: jmp    26f9a90
    0x26f9acc: mov    ebx,0x3
    0x26f9ad1: jmp    26f9a90
    0x26f9ad3: jmp    26f9af6
    0x26f9ad5: jmp    26f9af6
    0x26f9ad7: mov    rbx,rax
    0x26f9ada: lea    rdi,[rsp+0x38]
    0x26f9adf: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9ae4: jmp    26f9af9
    0x26f9ae6: jmp    26f9aec
    0x26f9ae8: jmp    26f9af6
    0x26f9aea: jmp    26f9af6
    0x26f9aec: mov    rbx,rax
    0x26f9aef: lea    rdi,[rsp+0x60]
    0x26f9af4: jmp    26f9afe
    0x26f9af6: mov    rbx,rax
    0x26f9af9: lea    rdi,[rsp+0x48]
    0x26f9afe: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f9b03: mov    rdi,rbx
    0x26f9b06: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f9550";
}
// XP2 pending 0x26f9b10
const char * GameCore::AI::BehaviorTree::RecruitUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f9b10: push   rbp
    0x26f9b11: push   r15
    0x26f9b13: push   r14
    0x26f9b15: push   rbx
    0x26f9b16: push   rax
    0x26f9b17: mov    r15,rcx
    0x26f9b1a: mov    r14d,esi
    0x26f9b1d: mov    rbx,rdi
    0x26f9b20: mov    ebp,DWORD PTR [rbx+0x84]
    0x26f9b26: sub    ebp,DWORD PTR [rbx+0x80]
    0x26f9b2c: cmp    DWORD PTR [rbx+0x8c],0xffffffff
    0x26f9b33: je     26f9b55
    0x26f9b35: call   1ec9000 <GameCore::Definitions::GetUnitAiInfoDefinitions()@plt>
    0x26f9b3a: mov    esi,DWORD PTR [rbx+0x8c]
    0x26f9b40: mov    rdi,rax
    0x26f9b43: call   1e67eb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::At(unsigned int) const@plt>
    0x26f9b48: mov    rdi,rax
    0x26f9b4b: call   1f6d7e0 <GameCore::Definition::UnitAiInfo::GetUnitType() const@plt>
    0x26f9b50: mov    rcx,rax
    0x26f9b53: jmp    26f9b5c
    0x26f9b55: lea    rcx,[rip+0x7a6166]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x26f9b5c: mov    r8d,DWORD PTR [rbx+0x84]
    0x26f9b63: cmp    r14d,0x1
    0x26f9b67: lea    rax,[rip+0x88e668]        # 2f881d6 <GameSummaryRepository_CurrentVersion+0xb66>
    0x26f9b6e: lea    r9,[rip+0x8824ff]        # 2f7c074 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x804>
    0x26f9b75: cmove  r9,rax
    0x26f9b79: lea    rsi,[rip+0x80d54d]        # 2f070cd <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0xcd>
    0x26f9b80: xor    eax,eax
    0x26f9b82: mov    rdi,r15
    0x26f9b85: mov    edx,ebp
    0x26f9b87: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26f9b8c: mov    rdi,r15
    0x26f9b8f: add    rsp,0x8
    0x26f9b93: pop    rbx
    0x26f9b94: pop    r14
    0x26f9b96: pop    r15
    0x26f9b98: pop    rbp
    0x26f9b99: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f9b10";
}
// XP2 pending 0x26f9ba0
void GameCore::AI::BehaviorTree::RecruitUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f9ba0: push   rbp
    0x26f9ba1: push   r15
    0x26f9ba3: push   r14
    0x26f9ba5: push   r13
    0x26f9ba7: push   r12
    0x26f9ba9: push   rbx
    0x26f9baa: sub    rsp,0x148
    0x26f9bb1: mov    rbx,rcx
    0x26f9bb4: mov    QWORD PTR [rsp],rsi
    0x26f9bb8: mov    r15,rdi
    0x26f9bbb: mov    rdi,rbx
    0x26f9bbe: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f9bc3: test   al,al
    0x26f9bc5: mov    QWORD PTR [rsp+0x10],rbx
    0x26f9bca: jne    26f9e0b
    0x26f9bd0: cmp    DWORD PTR [r15+0x8c],0xffffffff
    0x26f9bd8: je     26f9e0b
    0x26f9bde: lea    r12,[r15+0x10]
    0x26f9be2: mov    rdi,r12
    0x26f9be5: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9bea: test   rax,rax
    0x26f9bed: je     26f9e0b
    0x26f9bf3: mov    rdi,r12
    0x26f9bf6: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9bfb: mov    edx,DWORD PTR [rax]
    0x26f9bfd: lea    r14,[rsp+0x40]
    0x26f9c02: mov    rdi,r14
    0x26f9c05: mov    rsi,QWORD PTR [rsp]
    0x26f9c09: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26f9c0e: mov    rdi,r14
    0x26f9c11: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26f9c16: mov    r14,rax
    0x26f9c19: lea    rdi,[rsp+0x40]
    0x26f9c1e: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9c23: test   r14,r14
    0x26f9c26: je     26f9c7c
    0x26f9c28: mov    rdi,r14
    0x26f9c2b: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f9c30: cmp    eax,0x3
    0x26f9c33: je     26f9c42
    0x26f9c35: mov    rdi,r14
    0x26f9c38: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f9c3d: cmp    eax,0x5
    0x26f9c40: jne    26f9c69
    0x26f9c42: mov    rdi,r14
    0x26f9c45: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x26f9c4a: cmp    eax,DWORD PTR [r15+0x8c]
    0x26f9c51: je     26f9e0b
    0x26f9c57: mov    rdi,r14
    0x26f9c5a: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x26f9c5f: mov    rdi,r14
    0x26f9c62: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f9c67: jmp    26f9c71
    0x26f9c69: mov    rdi,r14
    0x26f9c6c: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f9c71: mov    rdi,QWORD PTR [rsp]
    0x26f9c75: mov    esi,eax
    0x26f9c77: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26f9c7c: mov    QWORD PTR [rsp+0x8],r15
    0x26f9c81: lea    rbp,[r15+0x40]
    0x26f9c85: mov    rdi,rbp
    0x26f9c88: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9c8d: test   rax,rax
    0x26f9c90: je     26f9c9f
    0x26f9c92: mov    rdi,rbp
    0x26f9c95: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9c9a: mov    r13d,DWORD PTR [rax]
    0x26f9c9d: jmp    26f9ca2
    0x26f9c9f: xor    r13d,r13d
    0x26f9ca2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f9ca7: mov    rdi,rax
    0x26f9caa: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f9caf: mov    rdi,rax
    0x26f9cb2: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26f9cb7: lea    rbp,[rsp+0x40]
    0x26f9cbc: xor    edx,edx
    0x26f9cbe: mov    rdi,rbp
    0x26f9cc1: mov    rsi,rax
    0x26f9cc4: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26f9cc9: mov    rdi,rbp
    0x26f9ccc: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26f9cd1: mov    r14,rax
    0x26f9cd4: test   r14,r14
    0x26f9cd7: je     26f9da0
    0x26f9cdd: mov    QWORD PTR [rsp+0x18],r12
    0x26f9ce2: mov    rax,QWORD PTR [rsp+0x8]
    0x26f9ce7: mov    r15d,DWORD PTR [rax+0x8c]
    0x26f9cee: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26f9cf3: mov    rdi,rax
    0x26f9cf6: mov    esi,r15d
    0x26f9cf9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26f9cfe: mov    rdi,rax
    0x26f9d01: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x26f9d06: test   eax,eax
    0x26f9d08: lea    r12d,[r13+r13*2+0x0]
    0x26f9d0d: cmovle r12d,r13d
    0x26f9d11: mov    rdi,rbx
    0x26f9d14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9d19: mov    r13d,eax
    0x26f9d1c: mov    rdi,QWORD PTR [rsp]
    0x26f9d20: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f9d25: mov    ebp,eax
    0x26f9d27: mov    rdi,QWORD PTR [rsp]
    0x26f9d2b: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26f9d30: sub    rsp,0x8
    0x26f9d34: lea    rdi,[rsp+0xb8]
    0x26f9d3c: mov    rsi,r14
    0x26f9d3f: mov    edx,r15d
    0x26f9d42: mov    ecx,r13d
    0x26f9d45: mov    r8d,ebp
    0x26f9d48: mov    r9d,eax
    0x26f9d4b: push   0x1
    0x26f9d4d: push   0xffffffffffffffff
    0x26f9d4f: push   r12
    0x26f9d51: call   1e7f0e0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int, bool)@plt>
    0x26f9d56: add    rsp,0x20
    0x26f9d5a: lea    rdi,[rsp+0x40]
    0x26f9d5f: lea    rsi,[rsp+0xb0]
    0x26f9d67: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26f9d6c: lea    rdi,[rsp+0xb0]
    0x26f9d74: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9d79: mov    r15,QWORD PTR [rsp+0x8]
    0x26f9d7e: lea    rbp,[r15+0x50]
    0x26f9d82: mov    rdi,rbp
    0x26f9d85: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9d8a: mov    rbx,QWORD PTR [rsp+0x10]
    0x26f9d8f: test   rax,rax
    0x26f9d92: je     26f9daf
    0x26f9d94: mov    rdi,rbp
    0x26f9d97: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9d9c: mov    esi,DWORD PTR [rax]
    0x26f9d9e: jmp    26f9db4
    0x26f9da0: lea    rdi,[rsp+0x40]
    0x26f9da5: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9daa: jmp    26f9f84
    0x26f9daf: mov    esi,0xffffffff
    0x26f9db4: mov    rdi,r14
    0x26f9db7: call   1f593c0 <GameCore::AI::Control::Contract::SetTimeLimit(int)@plt>
    0x26f9dbc: lea    rsi,[rsp+0x40]
    0x26f9dc1: mov    rdi,QWORD PTR [rsp]
    0x26f9dc5: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26f9dca: mov    rdi,rbx
    0x26f9dcd: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f9dd2: lea    rsi,[rsp+0x40]
    0x26f9dd7: mov    rdi,rax
    0x26f9dda: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26f9ddf: lea    rdi,[rsp+0x40]
    0x26f9de4: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26f9de9: mov    rdi,rax
    0x26f9dec: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f9df1: mov    r14d,eax
    0x26f9df4: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9df9: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9dfe: mov    DWORD PTR [rax],r14d
    0x26f9e01: lea    rdi,[rsp+0x40]
    0x26f9e06: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9e0b: mov    rdi,rbx
    0x26f9e0e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f9e13: test   al,al
    0x26f9e15: jne    26f9f79
    0x26f9e1b: lea    rbx,[r15+0x70]
    0x26f9e1f: mov    rdi,rbx
    0x26f9e22: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f9e27: test   rax,rax
    0x26f9e2a: je     26f9f70
    0x26f9e30: mov    rdi,rbx
    0x26f9e33: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f9e38: mov    bl,BYTE PTR [rax]
    0x26f9e3a: mov    rdi,QWORD PTR [rsp]
    0x26f9e3e: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f9e43: mov    QWORD PTR [rsp+0x20],rax
    0x26f9e48: cmp    bl,0x0
    0x26f9e4b: je     26f9f79
    0x26f9e51: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f9e56: call   1fa45a0 <GameCore::AI::Operation::Operation::IsFullStrength() const@plt>
    0x26f9e5b: test   al,al
    0x26f9e5d: jne    26f9f79
    0x26f9e63: mov    r14,QWORD PTR [rsp+0x10]
    0x26f9e68: mov    rdi,r14
    0x26f9e6b: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26f9e70: mov    rbx,rax
    0x26f9e73: mov    rdi,rbx
    0x26f9e76: call   1e8ba00 <GameCore::AI::Military::GetLevyCosts() const@plt>
    0x26f9e7b: mov    rbp,rax
    0x26f9e7e: mov    rdi,rbx
    0x26f9e81: call   1ec3330 <GameCore::AI::Military::GetLevyValues() const@plt>
    0x26f9e86: mov    rbx,rax
    0x26f9e89: mov    rdi,r14
    0x26f9e8c: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x26f9e91: mov    QWORD PTR [rsp+0x30],rax
    0x26f9e96: mov    QWORD PTR [rsp+0x18],rbp
    0x26f9e9b: mov    rdi,rbp
    0x26f9e9e: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f9ea3: test   eax,eax
    0x26f9ea5: je     26f9f79
    0x26f9eab: xor    r12d,r12d
    0x26f9eae: lea    r13,[rsp+0x40]
    0x26f9eb3: mov    QWORD PTR [rsp+0x8],r15
    0x26f9eb8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f9ec0: mov    rdi,rbx
    0x26f9ec3: mov    rsi,r12
    0x26f9ec6: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26f9ecb: mov    r14,rax
    0x26f9ece: xor    esi,esi
    0x26f9ed0: mov    rdi,r13
    0x26f9ed3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f9ed8: mov    rdi,r14
    0x26f9edb: mov    rsi,r13
    0x26f9ede: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f9ee3: test   al,al
    0x26f9ee5: je     26f9f55
    0x26f9ee7: mov    rdi,rbx
    0x26f9eea: mov    rsi,r12
    0x26f9eed: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26f9ef2: mov    rbp,rax
    0x26f9ef5: lea    r14,[rsp+0xb0]
    0x26f9efd: mov    rdi,r14
    0x26f9f00: mov    rsi,QWORD PTR [rsp]
    0x26f9f04: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x26f9f09: lea    r15,[rsp+0x38]
    0x26f9f0e: mov    rdi,r15
    0x26f9f11: mov    rsi,rbp
    0x26f9f14: mov    rdx,r14
    0x26f9f17: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x26f9f1c: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9f21: mov    rsi,r12
    0x26f9f24: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26f9f29: mov    rdi,r15
    0x26f9f2c: mov    rsi,rax
    0x26f9f2f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f9f34: test   al,al
    0x26f9f36: je     26f9f50
    0x26f9f38: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f9f3d: mov    esi,r12d
    0x26f9f40: call   1eaa4d0 <GameCore::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes) const@plt>
    0x26f9f45: test   al,al
    0x26f9f47: mov    r15,QWORD PTR [rsp+0x8]
    0x26f9f4c: je     26f9f55
    0x26f9f4e: jmp    26f9f96
    0x26f9f50: mov    r15,QWORD PTR [rsp+0x8]
    0x26f9f55: add    r12,0x1
    0x26f9f59: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9f5e: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f9f63: mov    eax,eax
    0x26f9f65: cmp    r12,rax
    0x26f9f68: jb     26f9ec0
    0x26f9f6e: jmp    26f9f79
    0x26f9f70: mov    rdi,QWORD PTR [rsp]
    0x26f9f74: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f9f79: mov    DWORD PTR [r15+0x8c],0xffffffff
    0x26f9f84: add    rsp,0x148
    0x26f9f8b: pop    rbx
    0x26f9f8c: pop    r12
    0x26f9f8e: pop    r13
    0x26f9f90: pop    r14
    0x26f9f92: pop    r15
    0x26f9f94: pop    rbp
    0x26f9f95: ret
    0x26f9f96: lea    rdi,[rsp+0xb0]
    0x26f9f9e: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x26f9fa3: lea    rdi,[rsp+0x100]
    0x26f9fab: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x26f9fb0: lea    rdi,[rsp+0x100]
    0x26f9fb8: mov    esi,0x483191c
    0x26f9fbd: mov    edx,r12d
    0x26f9fc0: call   1e01df0 <Data::TypedVariantVectorMap::SetVariant(unsigned int, unsigned int)@plt>
    0x26f9fc5: mov    rbp,QWORD PTR [rsp+0x10]
    0x26f9fca: mov    rdi,rbp
    0x26f9fcd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9fd2: lea    rdx,[rsp+0x100]
    0x26f9fda: lea    rcx,[rsp+0xb0]
    0x26f9fe2: mov    esi,0xe6e2dbb2
    0x26f9fe7: mov    edi,eax
    0x26f9fe9: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x26f9fee: mov    rdi,rbp
    0x26f9ff1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9ff6: lea    rsi,[rsp+0xb0]
    0x26f9ffe: xor    edx,edx
    0x26fa000: xor    ecx,ecx
    0x26fa002: mov    edi,eax
    0x26fa004: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x26fa009: test   al,al
    0x26fa00b: je     26fa03d
    0x26fa00d: mov    rdi,rbp
    0x26fa010: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fa015: lea    rdi,[rsp+0x40]
    0x26fa01a: lea    rdx,[rsp+0xb0]
    0x26fa022: mov    esi,eax
    0x26fa024: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x26fa029: lea    rdi,[rsp+0x40]
    0x26fa02e: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x26fa033: lea    rdi,[rsp+0x40]
    0x26fa038: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x26fa03d: mov    rdi,rbp
    0x26fa040: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x26fa045: mov    rbp,rax
    0x26fa048: mov    rdi,rbp
    0x26fa04b: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x26fa050: mov    QWORD PTR [rsp+0x40],rax
    0x26fa055: mov    rdi,rbp
    0x26fa058: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x26fa05d: mov    QWORD PTR [rsp+0x28],rax
    0x26fa062: lea    rdi,[rsp+0x40]
    0x26fa067: lea    rsi,[rsp+0x28]
    0x26fa06c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x26fa071: test   al,al
    0x26fa073: je     26fa0cd
    0x26fa075: lea    r15,[rsp+0x40]
    0x26fa07a: lea    rbx,[rsp+0x28]
    0x26fa07f: mov    rdi,r15
    0x26fa082: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x26fa087: mov    rbp,rax
    0x26fa08a: mov    rdi,rbp
    0x26fa08d: call   1ebe810 <GameCore::Unit::Instance::IsLevied() const@plt>
    0x26fa092: test   al,al
    0x26fa094: je     26fa0b6
    0x26fa096: mov    rdi,rbp
    0x26fa099: call   1f7e020 <GameCore::Unit::IInstance::GetOriginalOwner() const@plt>
    0x26fa09e: cmp    eax,r12d
    0x26fa0a1: jne    26fa0b6
    0x26fa0a3: mov    rdi,QWORD PTR [rsp]
    0x26fa0a7: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fa0ac: mov    rdi,rbp
    0x26fa0af: mov    esi,eax
    0x26fa0b1: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26fa0b6: mov    rdi,r15
    0x26fa0b9: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x26fa0be: mov    rdi,r15
    0x26fa0c1: mov    rsi,rbx
    0x26fa0c4: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x26fa0c9: test   al,al
    0x26fa0cb: jne    26fa07f
    0x26fa0cd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fa0d2: mov    rcx,QWORD PTR [rax]
    0x26fa0d5: mov    esi,0x52137a3f
    0x26fa0da: mov    rdi,rax
    0x26fa0dd: call   QWORD PTR [rcx+0x48]
    0x26fa0e0: mov    rbp,rax
    0x26fa0e3: test   rbp,rbp
    0x26fa0e6: je     26fa139
    0x26fa0e8: mov    rax,QWORD PTR [rbp+0x0]
    0x26fa0ec: mov    rbx,QWORD PTR [rax+0x10]
    0x26fa0f0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fa0f5: mov    rdi,rax
    0x26fa0f8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fa0fd: mov    r13d,eax
    0x26fa100: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fa105: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fa10a: mov    r15d,eax
    0x26fa10d: mov    rdi,QWORD PTR [rsp+0x20]
    0x26fa112: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fa117: mov    rdi,rax
    0x26fa11a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fa11f: mov    r8,rax
    0x26fa122: lea    rsi,[rip+0x80cfd7]        # 2f07100 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x100>
    0x26fa129: xor    eax,eax
    0x26fa12b: mov    rdi,rbp
    0x26fa12e: mov    edx,r13d
    0x26fa131: mov    ecx,r15d
    0x26fa134: mov    r9d,r12d
    0x26fa137: call   rbx
    0x26fa139: lea    rdi,[rsp+0x100]
    0x26fa141: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26fa146: lea    rdi,[rsp+0xb0]
    0x26fa14e: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x26fa153: mov    r15,QWORD PTR [rsp+0x8]
    0x26fa158: jmp    26f9f79
    0x26fa15d: mov    rbx,rax
    0x26fa160: lea    rdi,[rsp+0x40]
    0x26fa165: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x26fa16a: jmp    26fa1aa
    0x26fa16c: jmp    26fa1a7
    0x26fa16e: jmp    26fa1a7
    0x26fa170: jmp    26fa1a7
    0x26fa172: mov    rbx,rax
    0x26fa175: jmp    26fa1b7
    0x26fa177: jmp    26fa1a7
    0x26fa179: jmp    26fa1a7
    0x26fa17b: mov    rbx,rax
    0x26fa17e: lea    rdi,[rsp+0xb0]
    0x26fa186: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fa18b: jmp    26fa19b
    0x26fa18d: jmp    26fa198
    0x26fa18f: jmp    26fa198
    0x26fa191: mov    rbx,rax
    0x26fa194: jmp    26fa19b
    0x26fa196: jmp    26fa198
    0x26fa198: mov    rbx,rax
    0x26fa19b: lea    rdi,[rsp+0x40]
    0x26fa1a0: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fa1a5: jmp    26fa1c4
    0x26fa1a7: mov    rbx,rax
    0x26fa1aa: lea    rdi,[rsp+0x100]
    0x26fa1b2: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26fa1b7: lea    rdi,[rsp+0xb0]
    0x26fa1bf: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x26fa1c4: mov    rdi,rbx
    0x26fa1c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f9ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::UseScriptedCommand
// XP2 pending 0x26fe200
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::UseScriptedCommand::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fe200: mov    eax,0x1
    0x26fe205: ret
    */
    throw "TODO: reconstruct 0x26fe200";
}
// XP2 pending 0x26fe210
const char * GameCore::AI::BehaviorTree::UseScriptedCommand::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe210: mov    rdi,rcx
    0x26fe213: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26fe210";
}
// XP2 pending 0x26fe220
void GameCore::AI::BehaviorTree::UseScriptedCommand::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe220: push   rbp
    0x26fe221: push   r15
    0x26fe223: push   r14
    0x26fe225: push   r13
    0x26fe227: push   r12
    0x26fe229: push   rbx
    0x26fe22a: sub    rsp,0x68
    0x26fe22e: mov    r15,rcx
    0x26fe231: mov    r14,rsi
    0x26fe234: mov    rdi,r15
    0x26fe237: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26fe23c: mov    rdi,rax
    0x26fe23f: call   1f13b30 <GameCore::AI::GrandStrategic::GetScriptedUnitCommands() const@plt>
    0x26fe244: mov    rbx,rax
    0x26fe247: mov    rdi,rbx
    0x26fe24a: call   1f62e80 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26fe24f: mov    rbp,rax
    0x26fe252: mov    rdi,rbx
    0x26fe255: call   1f405b0 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26fe25a: mov    QWORD PTR [rsp+0x8],rbp
    0x26fe25f: mov    QWORD PTR [rsp+0x18],rax
    0x26fe264: cmp    rbp,rax
    0x26fe267: je     26fe3f2
    0x26fe26d: lea    rbp,[rsp+0x50]
    0x26fe272: mov    QWORD PTR [rsp+0x10],r14
    0x26fe277: mov    rdi,rbp
    0x26fe27a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fe27f: mov    rdi,r15
    0x26fe282: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26fe287: mov    rbx,rax
    0x26fe28a: mov    rdi,r14
    0x26fe28d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fe292: mov    rdi,rbx
    0x26fe295: mov    esi,eax
    0x26fe297: mov    rdx,rbp
    0x26fe29a: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fe29f: lea    rdi,[rsp+0x30]
    0x26fe2a4: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fe2a9: mov    rdi,rbp
    0x26fe2ac: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fe2b1: mov    r14,rax
    0x26fe2b4: mov    rdi,rbp
    0x26fe2b7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fe2bc: mov    r12,rax
    0x26fe2bf: cmp    r14,r12
    0x26fe2c2: je     26fe3bd
    0x26fe2c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fe2d0: mov    ebx,DWORD PTR [r14]
    0x26fe2d3: mov    rdi,r15
    0x26fe2d6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fe2db: mov    rdi,rax
    0x26fe2de: mov    esi,ebx
    0x26fe2e0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fe2e5: mov    rbp,rax
    0x26fe2e8: test   rbp,rbp
    0x26fe2eb: je     26fe3b0
    0x26fe2f1: mov    rdi,rbp
    0x26fe2f4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fe2f9: test   al,al
    0x26fe2fb: jne    26fe3b0
    0x26fe301: mov    rdi,r15
    0x26fe304: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe309: mov    ebx,eax
    0x26fe30b: mov    rdi,rbp
    0x26fe30e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fe313: mov    edi,ebx
    0x26fe315: mov    esi,eax
    0x26fe317: lea    rdx,[rsp+0x30]
    0x26fe31c: call   1e56060 <GameCore::Unit::Commands::ExecuteScript::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26fe321: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fe326: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fe32b: mov    r13,rax
    0x26fe32e: mov    rax,QWORD PTR [rsp+0x38]
    0x26fe333: mov    QWORD PTR [rsp+0x20],rax
    0x26fe338: mov    rax,QWORD PTR [rsp+0x40]
    0x26fe33d: mov    QWORD PTR [rsp+0x28],rax
    0x26fe342: test   rax,rax
    0x26fe345: je     26fe350
    0x26fe347: lock add QWORD PTR [rax+0x8],0x1
    0x26fe350: lea    rbx,[rsp+0x20]
    0x26fe355: mov    rdi,rbx
    0x26fe358: call   1f50120 <GameCore::Unit::Commands::ExecuteScript::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x26fe35d: lea    rdi,[rax+0x10]
    0x26fe361: mov    rsi,r13
    0x26fe364: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x26fe369: mov    rdi,rbx
    0x26fe36c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x26fe371: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fe376: mov    rbx,QWORD PTR [rax]
    0x26fe379: xor    ecx,ecx
    0x26fe37b: xor    r8d,r8d
    0x26fe37e: mov    rdi,rax
    0x26fe381: mov    rsi,rbp
    0x26fe384: lea    rdx,[rsp+0x30]
    0x26fe389: call   QWORD PTR [rbx+0x50]
    0x26fe38c: test   al,al
    0x26fe38e: je     26fe3b0
    0x26fe390: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fe395: mov    rcx,QWORD PTR [rax]
    0x26fe398: mov    rdi,rax
    0x26fe39b: mov    rsi,rbp
    0x26fe39e: lea    rdx,[rsp+0x30]
    0x26fe3a3: call   QWORD PTR [rcx+0x60]
    0x26fe3a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fe3b0: add    r14,0x4
    0x26fe3b4: cmp    r12,r14
    0x26fe3b7: jne    26fe2d0
    0x26fe3bd: lea    rdi,[rsp+0x30]
    0x26fe3c2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fe3c7: lea    rbp,[rsp+0x50]
    0x26fe3cc: mov    rdi,rbp
    0x26fe3cf: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fe3d4: mov    rax,QWORD PTR [rsp+0x8]
    0x26fe3d9: add    rax,0x10
    0x26fe3dd: mov    QWORD PTR [rsp+0x8],rax
    0x26fe3e2: cmp    rax,QWORD PTR [rsp+0x18]
    0x26fe3e7: mov    r14,QWORD PTR [rsp+0x10]
    0x26fe3ec: jne    26fe277
    0x26fe3f2: add    rsp,0x68
    0x26fe3f6: pop    rbx
    0x26fe3f7: pop    r12
    0x26fe3f9: pop    r13
    0x26fe3fb: pop    r14
    0x26fe3fd: pop    r15
    0x26fe3ff: pop    rbp
    0x26fe400: ret
    0x26fe401: mov    rbx,rax
    0x26fe404: lea    rdi,[rsp+0x20]
    0x26fe409: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x26fe40e: jmp    26fe41d
    0x26fe410: mov    rbx,rax
    0x26fe413: jmp    26fe427
    0x26fe415: mov    rbx,rax
    0x26fe418: jmp    26fe427
    0x26fe41a: mov    rbx,rax
    0x26fe41d: lea    rdi,[rsp+0x30]
    0x26fe422: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fe427: lea    rdi,[rsp+0x50]
    0x26fe42c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fe431: mov    rdi,rbx
    0x26fe434: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26fe220";
}
#endif // XP2 scaffold
