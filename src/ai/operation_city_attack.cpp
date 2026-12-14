
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CanAlphaStrikeCityNode
// XP2 pending 0x26f4bc0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::CanAlphaStrikeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f4bc0: push   rbp
    0x26f4bc1: push   r15
    0x26f4bc3: push   r14
    0x26f4bc5: push   r13
    0x26f4bc7: push   r12
    0x26f4bc9: push   rbx
    0x26f4bca: sub    rsp,0x68
    0x26f4bce: mov    r14,rcx
    0x26f4bd1: mov    rdi,r8
    0x26f4bd4: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f4bd9: mov    rbp,rax
    0x26f4bdc: mov    ebx,0x3
    0x26f4be1: test   rbp,rbp
    0x26f4be4: je     26f4e6c
    0x26f4bea: mov    rdi,rbp
    0x26f4bed: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f4bf2: test   al,al
    0x26f4bf4: jne    26f4e6c
    0x26f4bfa: mov    rdi,rbp
    0x26f4bfd: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f4c02: lea    rbx,[rsp+0x38]
    0x26f4c07: mov    rdi,rbx
    0x26f4c0a: mov    rsi,rax
    0x26f4c0d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f4c12: mov    rdi,rbx
    0x26f4c15: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f4c1a: mov    ebx,0x3
    0x26f4c1f: test   al,al
    0x26f4c21: je     26f4e6c
    0x26f4c27: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4c2c: mov    rcx,QWORD PTR [rax]
    0x26f4c2f: lea    rsi,[rsp+0x38]
    0x26f4c34: mov    rdi,rax
    0x26f4c37: call   QWORD PTR [rcx+0x78]
    0x26f4c3a: mov    rcx,QWORD PTR [rax]
    0x26f4c3d: mov    rdi,rax
    0x26f4c40: call   QWORD PTR [rcx+0x38]
    0x26f4c43: lea    rbx,[rsp+0x60]
    0x26f4c48: mov    rdi,rbx
    0x26f4c4b: mov    rsi,rax
    0x26f4c4e: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f4c53: mov    rdi,rbx
    0x26f4c56: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x26f4c5b: test   rax,rax
    0x26f4c5e: je     26f4e67
    0x26f4c64: mov    QWORD PTR [rsp+0x20],rax
    0x26f4c69: mov    rdi,rax
    0x26f4c6c: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x26f4c71: lea    rdi,[rsp+0x30]
    0x26f4c76: mov    rsi,rax
    0x26f4c79: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x26f4c7e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4c83: mov    rdi,rbp
    0x26f4c86: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f4c8b: mov    rbx,rax
    0x26f4c8e: mov    rdi,rbp
    0x26f4c91: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f4c96: mov    QWORD PTR [rsp+0x10],rax
    0x26f4c9b: xor    r15d,r15d
    0x26f4c9e: cmp    rbx,rax
    0x26f4ca1: je     26f4e04
    0x26f4ca7: lea    rbp,[rsp+0x40]
    0x26f4cac: mov    rdi,rbp
    0x26f4caf: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f4cb4: mov    rdi,rbx
    0x26f4cb7: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26f4cbc: mov    esi,eax
    0x26f4cbe: mov    rdi,rbp
    0x26f4cc1: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f4cc6: mov    rdi,rbx
    0x26f4cc9: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f4cce: mov    rbp,rax
    0x26f4cd1: mov    rdi,rbx
    0x26f4cd4: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f4cd9: mov    r13,rax
    0x26f4cdc: jmp    26f4ce4
    0x26f4cde: xchg   ax,ax
    0x26f4ce0: add    rbp,0x4
    0x26f4ce4: cmp    rbp,r13
    0x26f4ce7: je     26f4de5
    0x26f4ced: mov    rdi,r14
    0x26f4cf0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f4cf5: mov    esi,DWORD PTR [rbp+0x0]
    0x26f4cf8: mov    rdi,rax
    0x26f4cfb: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f4d00: mov    r12,rax
    0x26f4d03: test   r12,r12
    0x26f4d06: je     26f4ce0
    0x26f4d08: mov    rdi,r12
    0x26f4d0b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f4d10: test   al,al
    0x26f4d12: jne    26f4ce0
    0x26f4d14: mov    rdi,r12
    0x26f4d17: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f4d1c: test   al,al
    0x26f4d1e: je     26f4ce0
    0x26f4d20: mov    rdi,r12
    0x26f4d23: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f4d28: test   rax,rax
    0x26f4d2b: je     26f4dcc
    0x26f4d31: mov    DWORD PTR [rsp+0xc],r15d
    0x26f4d36: mov    r15,rbx
    0x26f4d39: mov    rdi,r12
    0x26f4d3c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f4d41: mov    QWORD PTR [rsp+0x18],rax
    0x26f4d46: lea    rbx,[rsp+0x58]
    0x26f4d4b: mov    rdi,rbx
    0x26f4d4e: lea    rsi,[rsp+0x30]
    0x26f4d53: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x26f4d58: mov    rax,QWORD PTR [rip+0x141f3b9]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x26f4d5f: mov    edx,DWORD PTR [rax]
    0x26f4d61: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f4d66: mov    rsi,rbx
    0x26f4d69: call   1f99d80 <GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID, GameCore::AI::AiTargetType) const@plt>
    0x26f4d6e: test   rax,rax
    0x26f4d71: je     26f4d92
    0x26f4d73: movsxd rcx,DWORD PTR [rax+0x18]
    0x26f4d77: test   rcx,rcx
    0x26f4d7a: jle    26f4d92
    0x26f4d7c: lea    rdx,[rax+0x64]
    0x26f4d80: cmp    ecx,0x1
    0x26f4d83: mov    rbx,r15
    0x26f4d86: jne    26f4d9c
    0x26f4d88: mov    rsi,rdx
    0x26f4d8b: mov    r15d,DWORD PTR [rsp+0xc]
    0x26f4d90: jmp    26f4dc9
    0x26f4d92: mov    rbx,r15
    0x26f4d95: mov    r15d,DWORD PTR [rsp+0xc]
    0x26f4d9a: jmp    26f4dcc
    0x26f4d9c: add    rax,0x68
    0x26f4da0: lea    rcx,[rcx*4-0x4]
    0x26f4da8: mov    r15d,DWORD PTR [rsp+0xc]
    0x26f4dad: nop    DWORD PTR [rax]
    0x26f4db0: mov    edi,DWORD PTR [rdx]
    0x26f4db2: mov    rsi,rax
    0x26f4db5: cmp    edi,DWORD PTR [rax]
    0x26f4db7: jl     26f4dbc
    0x26f4db9: mov    rsi,rdx
    0x26f4dbc: add    rax,0x4
    0x26f4dc0: mov    rdx,rsi
    0x26f4dc3: add    rcx,0xfffffffffffffffc
    0x26f4dc7: jne    26f4db0
    0x26f4dc9: add    r15d,DWORD PTR [rsi]
    0x26f4dcc: mov    QWORD PTR [rsp+0x28],r12
    0x26f4dd1: lea    rdi,[rsp+0x40]
    0x26f4dd6: lea    rsi,[rsp+0x28]
    0x26f4ddb: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26f4de0: jmp    26f4ce0
    0x26f4de5: lea    rbp,[rsp+0x40]
    0x26f4dea: mov    rdi,rbp
    0x26f4ded: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4df2: add    rbx,0x118
    0x26f4df9: cmp    rbx,QWORD PTR [rsp+0x10]
    0x26f4dfe: jne    26f4cac
    0x26f4e04: cvtsi2ss xmm0,r15d
    0x26f4e09: movss  DWORD PTR [rsp+0x10],xmm0
    0x26f4e0f: mov    rbx,QWORD PTR [rsp+0x20]
    0x26f4e14: mov    rdi,rbx
    0x26f4e17: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x26f4e1c: mov    esi,0x5e97d629
    0x26f4e21: mov    rdi,rax
    0x26f4e24: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x26f4e29: mov    ebp,eax
    0x26f4e2b: mov    rdi,rbx
    0x26f4e2e: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x26f4e33: mov    esi,0x5e97d629
    0x26f4e38: mov    rdi,rax
    0x26f4e3b: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x26f4e40: sub    ebp,eax
    0x26f4e42: xorps  xmm0,xmm0
    0x26f4e45: cvtsi2ss xmm0,ebp
    0x26f4e49: mulss  xmm0,DWORD PTR [rip+0x707503]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x26f4e51: xor    eax,eax
    0x26f4e53: movss  xmm1,DWORD PTR [rsp+0x10]
    0x26f4e59: ucomiss xmm1,xmm0
    0x26f4e5c: setb   al
    0x26f4e5f: lea    ebx,[rax+rax*1]
    0x26f4e62: add    ebx,0x1
    0x26f4e65: jmp    26f4e6c
    0x26f4e67: mov    ebx,0x3
    0x26f4e6c: mov    eax,ebx
    0x26f4e6e: add    rsp,0x68
    0x26f4e72: pop    rbx
    0x26f4e73: pop    r12
    0x26f4e75: pop    r13
    0x26f4e77: pop    r14
    0x26f4e79: pop    r15
    0x26f4e7b: pop    rbp
    0x26f4e7c: ret
    0x26f4e7d: jmp    26f4e89
    0x26f4e7f: jmp    26f4e89
    0x26f4e81: jmp    26f4e89
    0x26f4e83: jmp    26f4e89
    0x26f4e85: jmp    26f4e89
    0x26f4e87: jmp    26f4e89
    0x26f4e89: mov    rbx,rax
    0x26f4e8c: lea    rdi,[rsp+0x40]
    0x26f4e91: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4e96: mov    rdi,rbx
    0x26f4e99: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f4bc0";
}
// XP2 pending 0x26f4ea0
const char * GameCore::AI::BehaviorTree::CanAlphaStrikeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4ea0: cmp    esi,0x1
    0x26f4ea3: lea    rcx,[rip+0x8115be]        # 2f06468 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x388>
    0x26f4eaa: lea    rax,[rip+0x8115c8]        # 2f06479 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x399>
    0x26f4eb1: cmove  rax,rcx
    0x26f4eb5: ret
    */
    throw "TODO: reconstruct 0x26f4ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsCityThreatenedNode
// XP2 pending 0x26f4ae0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::IsCityThreatenedNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f4ae0: push   rbx
    0x26f4ae1: sub    rsp,0x10
    0x26f4ae5: mov    rdi,r8
    0x26f4ae8: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f4aed: mov    rbx,rax
    0x26f4af0: test   rbx,rbx
    0x26f4af3: je     26f4b8d
    0x26f4af9: mov    rdi,rbx
    0x26f4afc: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f4b01: mov    ecx,eax
    0x26f4b03: mov    eax,0x1
    0x26f4b08: test   cl,cl
    0x26f4b0a: jne    26f4b92
    0x26f4b10: mov    rdi,rbx
    0x26f4b13: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f4b18: mov    rbx,rsp
    0x26f4b1b: mov    rdi,rbx
    0x26f4b1e: mov    rsi,rax
    0x26f4b21: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f4b26: mov    rdi,rbx
    0x26f4b29: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f4b2e: mov    ecx,eax
    0x26f4b30: mov    eax,0x1
    0x26f4b35: test   cl,cl
    0x26f4b37: je     26f4b92
    0x26f4b39: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4b3e: mov    rcx,QWORD PTR [rax]
    0x26f4b41: mov    rsi,rsp
    0x26f4b44: mov    rdi,rax
    0x26f4b47: call   QWORD PTR [rcx+0x78]
    0x26f4b4a: mov    rcx,QWORD PTR [rax]
    0x26f4b4d: mov    rdi,rax
    0x26f4b50: call   QWORD PTR [rcx+0x38]
    0x26f4b53: lea    rbx,[rsp+0x8]
    0x26f4b58: mov    rdi,rbx
    0x26f4b5b: mov    rsi,rax
    0x26f4b5e: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f4b63: mov    rdi,rbx
    0x26f4b66: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x26f4b6b: test   rax,rax
    0x26f4b6e: je     26f4b8d
    0x26f4b70: mov    rdi,rax
    0x26f4b73: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26f4b78: mov    rdi,rax
    0x26f4b7b: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x26f4b80: xor    al,0x1
    0x26f4b82: movzx  eax,al
    0x26f4b85: lea    eax,[rax+rax*1]
    0x26f4b88: add    eax,0x1
    0x26f4b8b: jmp    26f4b92
    0x26f4b8d: mov    eax,0x3
    0x26f4b92: add    rsp,0x10
    0x26f4b96: pop    rbx
    0x26f4b97: ret
    */
    throw "TODO: reconstruct 0x26f4ae0";
}
// XP2 pending 0x26f4ba0
const char * GameCore::AI::BehaviorTree::IsCityThreatenedNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4ba0: cmp    esi,0x1
    0x26f4ba3: lea    rcx,[rip+0x8118a2]        # 2f0644c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x36c>
    0x26f4baa: lea    rax,[rip+0x8118ad]        # 2f0645e <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x37e>
    0x26f4bb1: cmove  rax,rcx
    0x26f4bb5: ret
    */
    throw "TODO: reconstruct 0x26f4ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationAirstrikeCityNode
// XP2 pending 0x26f54e0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f54e0: push   rbp
    0x26f54e1: push   r14
    0x26f54e3: push   rbx
    0x26f54e4: sub    rsp,0x10
    0x26f54e8: mov    rdi,rdx
    0x26f54eb: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f54f0: mov    rbp,rax
    0x26f54f3: mov    rdi,rbp
    0x26f54f6: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f54fb: mov    ebx,0x1
    0x26f5500: test   al,al
    0x26f5502: jne    26f5580
    0x26f5504: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f5509: mov    rbx,rax
    0x26f550c: mov    rax,QWORD PTR [rbx]
    0x26f550f: mov    r14,QWORD PTR [rax+0x78]
    0x26f5513: mov    rdi,rbp
    0x26f5516: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f551b: mov    rdi,rbx
    0x26f551e: mov    rsi,rax
    0x26f5521: call   r14
    0x26f5524: mov    rbx,rax
    0x26f5527: mov    rax,QWORD PTR [rbx]
    0x26f552a: mov    rdi,rbx
    0x26f552d: call   QWORD PTR [rax+0x38]
    0x26f5530: mov    rdi,rax
    0x26f5533: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26f5538: mov    ebp,eax
    0x26f553a: mov    rdi,rbx
    0x26f553d: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x26f5542: test   al,al
    0x26f5544: jne    26f557b
    0x26f5546: mov    ebx,0x3
    0x26f554b: cmp    ebp,0xffffffff
    0x26f554e: je     26f5580
    0x26f5550: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26f5555: mov    rdi,rax
    0x26f5558: mov    esi,ebp
    0x26f555a: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26f555f: lea    rbp,[rsp+0x8]
    0x26f5564: mov    rdi,rbp
    0x26f5567: mov    rsi,rax
    0x26f556a: call   1e3e270 <GameCore::Definition::District::IsZOC() const@plt>
    0x26f556f: mov    rdi,rbp
    0x26f5572: call   1f54f20 <GameCore::Optional<bool>::operator!() const@plt>
    0x26f5577: test   al,al
    0x26f5579: jne    26f5580
    0x26f557b: mov    ebx,0x1
    0x26f5580: mov    eax,ebx
    0x26f5582: add    rsp,0x10
    0x26f5586: pop    rbx
    0x26f5587: pop    r14
    0x26f5589: pop    rbp
    0x26f558a: ret
    */
    throw "TODO: reconstruct 0x26f54e0";
}
// XP2 pending 0x26f5590
const char * GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f5590: push   rbx
    0x26f5591: mov    rbx,rcx
    0x26f5594: mov    edx,DWORD PTR [rdi+0x50]
    0x26f5597: test   edx,edx
    0x26f5599: je     26f55ac
    0x26f559b: lea    rsi,[rip+0x810f84]        # 2f06526 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x446>
    0x26f55a2: xor    eax,eax
    0x26f55a4: mov    rdi,rbx
    0x26f55a7: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26f55ac: mov    rdi,rbx
    0x26f55af: pop    rbx
    0x26f55b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f5590";
}
// XP2 pending 0x26f55c0
void GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f55c0: push   rbp
    0x26f55c1: push   r15
    0x26f55c3: push   r14
    0x26f55c5: push   r13
    0x26f55c7: push   r12
    0x26f55c9: push   rbx
    0x26f55ca: sub    rsp,0x108
    0x26f55d1: mov    r13,rcx
    0x26f55d4: mov    r12,rsi
    0x26f55d7: mov    rbp,rdi
    0x26f55da: mov    rdi,r12
    0x26f55dd: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f55e2: mov    rbx,rax
    0x26f55e5: test   rbx,rbx
    0x26f55e8: je     26f55fe
    0x26f55ea: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f55ef: mov    r14,rax
    0x26f55f2: mov    rdi,r13
    0x26f55f5: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f55fa: test   al,al
    0x26f55fc: je     26f5610
    0x26f55fe: add    rsp,0x108
    0x26f5605: pop    rbx
    0x26f5606: pop    r12
    0x26f5608: pop    r13
    0x26f560a: pop    r14
    0x26f560c: pop    r15
    0x26f560e: pop    rbp
    0x26f560f: ret
    0x26f5610: mov    QWORD PTR [rsp],rbp
    0x26f5614: mov    QWORD PTR [rsp+0x58],r14
    0x26f5619: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f561e: mov    rcx,QWORD PTR [rax]
    0x26f5621: mov    esi,0x52137a3f
    0x26f5626: mov    rdi,rax
    0x26f5629: call   QWORD PTR [rcx+0x48]
    0x26f562c: mov    QWORD PTR [rsp+0x50],rax
    0x26f5631: lea    r14,[rsp+0xa8]
    0x26f5639: mov    rdi,r14
    0x26f563c: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f5641: mov    esi,0xa
    0x26f5646: mov    rdi,r14
    0x26f5649: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f564e: mov    rdi,rbx
    0x26f5651: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f5656: mov    r15,rax
    0x26f5659: mov    QWORD PTR [rsp+0x8],rbx
    0x26f565e: mov    rdi,rbx
    0x26f5661: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f5666: cmp    r15,rax
    0x26f5669: mov    QWORD PTR [rsp+0x70],r12
    0x26f566e: je     26f5821
    0x26f5674: lea    r14,[rsp+0x30]
    0x26f5679: mov    r12,rax
    0x26f567c: mov    rdi,r15
    0x26f567f: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f5684: mov    rbx,rax
    0x26f5687: mov    rdi,r15
    0x26f568a: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f568f: mov    rbp,rax
    0x26f5692: cmp    rbx,rbp
    0x26f5695: je     26f5719
    0x26f569b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f56a0: mov    rdi,r13
    0x26f56a3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f56a8: mov    esi,DWORD PTR [rbx]
    0x26f56aa: mov    rdi,rax
    0x26f56ad: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f56b2: mov    QWORD PTR [rsp+0x30],rax
    0x26f56b7: test   rax,rax
    0x26f56ba: je     26f5710
    0x26f56bc: mov    rdi,rax
    0x26f56bf: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f56c4: cmp    eax,0x1
    0x26f56c7: jne    26f5710
    0x26f56c9: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f56ce: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f56d3: test   eax,eax
    0x26f56d5: jle    26f5710
    0x26f56d7: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f56dc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f56e1: test   al,al
    0x26f56e3: jne    26f5710
    0x26f56e5: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f56ea: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f56ef: test   al,al
    0x26f56f1: je     26f5710
    0x26f56f3: lea    rdi,[rsp+0xa8]
    0x26f56fb: mov    rsi,r14
    0x26f56fe: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26f5703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f5710: add    rbx,0x4
    0x26f5714: cmp    rbp,rbx
    0x26f5717: jne    26f56a0
    0x26f5719: mov    rbp,r13
    0x26f571c: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5721: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5726: mov    r13,rax
    0x26f5729: mov    rdi,rbp
    0x26f572c: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x26f5731: mov    rbx,rax
    0x26f5734: mov    rdi,rbx
    0x26f5737: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x26f573c: mov    QWORD PTR [rsp+0x30],rax
    0x26f5741: mov    rdi,rbx
    0x26f5744: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x26f5749: mov    QWORD PTR [rsp+0x10],rax
    0x26f574e: jmp    26f5758
    0x26f5750: mov    rdi,r14
    0x26f5753: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x26f5758: mov    rdi,r14
    0x26f575b: lea    rsi,[rsp+0x10]
    0x26f5760: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x26f5765: test   al,al
    0x26f5767: je     26f5806
    0x26f576d: mov    rdi,r14
    0x26f5770: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x26f5775: mov    rbx,rax
    0x26f5778: mov    rdi,rbx
    0x26f577b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x26f5780: cmp    eax,0xffffffff
    0x26f5783: jne    26f5750
    0x26f5785: mov    rdi,rbx
    0x26f5788: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f578d: cmp    eax,0x1
    0x26f5790: jne    26f5750
    0x26f5792: mov    rdi,rbx
    0x26f5795: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f579a: test   eax,eax
    0x26f579c: jle    26f5750
    0x26f579e: mov    rdi,rbx
    0x26f57a1: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f57a6: test   al,al
    0x26f57a8: jne    26f5750
    0x26f57aa: mov    rdi,rbx
    0x26f57ad: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f57b2: test   al,al
    0x26f57b4: je     26f5750
    0x26f57b6: mov    rdi,rbx
    0x26f57b9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f57be: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f57c3: mov    rsi,rax
    0x26f57c6: mov    rdx,r13
    0x26f57c9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f57ce: mov    DWORD PTR [rsp+0x68],eax
    0x26f57d2: mov    rdi,rbx
    0x26f57d5: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f57da: cmp    DWORD PTR [rsp+0x68],eax
    0x26f57de: jg     26f5750
    0x26f57e4: mov    QWORD PTR [rsp+0x80],rbx
    0x26f57ec: lea    rdi,[rsp+0xa8]
    0x26f57f4: lea    rsi,[rsp+0x80]
    0x26f57fc: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x26f5801: jmp    26f5750
    0x26f5806: add    r15,0x118
    0x26f580d: mov    rax,r12
    0x26f5810: cmp    r15,rax
    0x26f5813: mov    r13,rbp
    0x26f5816: mov    r12,QWORD PTR [rsp+0x70]
    0x26f581b: jne    26f5679
    0x26f5821: lea    rdi,[rsp+0xa8]
    0x26f5829: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f582e: test   eax,eax
    0x26f5830: je     26f5f33
    0x26f5836: lea    rdi,[rsp+0x80]
    0x26f583e: call   1e80540 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f5843: mov    rbp,QWORD PTR [rsp]
    0x26f5847: mov    DWORD PTR [rsp+0x30],0xffffffff
    0x26f584f: lea    rdi,[rsp+0x80]
    0x26f5857: lea    rdx,[rsp+0x30]
    0x26f585c: mov    esi,0x3
    0x26f5861: call   1eafea0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::AiTargetType const&)@plt>
    0x26f5866: mov    r14,QWORD PTR [rsp+0x8]
    0x26f586b: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5870: mov    rdi,rbp
    0x26f5873: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5878: test   rax,rax
    0x26f587b: je     26f58c4
    0x26f587d: mov    DWORD PTR [rsp+0x30],0x0
    0x26f5885: mov    DWORD PTR [rsp+0x10],0x2
    0x26f588d: mov    rdi,rbp
    0x26f5890: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5895: mov    eax,DWORD PTR [rax]
    0x26f5897: lea    ecx,[rax-0x1]
    0x26f589a: cmp    eax,0x3
    0x26f589d: cmovge ecx,DWORD PTR [rsp+0x10]
    0x26f58a2: test   ecx,ecx
    0x26f58a4: cmovle ecx,DWORD PTR [rsp+0x30]
    0x26f58a9: mov    rax,QWORD PTR [rip+0x14110f8]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x26f58b0: mov    ebx,DWORD PTR [rax]
    0x26f58b2: movsxd rsi,ecx
    0x26f58b5: lea    rdi,[rsp+0x80]
    0x26f58bd: call   1eeffc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f58c2: mov    DWORD PTR [rax],ebx
    0x26f58c4: lea    rbx,[rbp+0x10]
    0x26f58c8: mov    rdi,rbx
    0x26f58cb: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f58d0: test   rax,rax
    0x26f58d3: je     26f591c
    0x26f58d5: mov    DWORD PTR [rsp+0x30],0x0
    0x26f58dd: mov    DWORD PTR [rsp+0x10],0x2
    0x26f58e5: mov    rdi,rbx
    0x26f58e8: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f58ed: mov    eax,DWORD PTR [rax]
    0x26f58ef: lea    ecx,[rax-0x1]
    0x26f58f2: cmp    eax,0x3
    0x26f58f5: cmovge ecx,DWORD PTR [rsp+0x10]
    0x26f58fa: test   ecx,ecx
    0x26f58fc: cmovle ecx,DWORD PTR [rsp+0x30]
    0x26f5901: mov    rax,QWORD PTR [rip+0x141e810]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x26f5908: mov    ebx,DWORD PTR [rax]
    0x26f590a: movsxd rsi,ecx
    0x26f590d: lea    rdi,[rsp+0x80]
    0x26f5915: call   1eeffc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f591a: mov    DWORD PTR [rax],ebx
    0x26f591c: add    rbp,0x20
    0x26f5920: mov    rdi,rbp
    0x26f5923: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5928: test   rax,rax
    0x26f592b: je     26f5974
    0x26f592d: mov    DWORD PTR [rsp+0x30],0x0
    0x26f5935: mov    DWORD PTR [rsp+0x10],0x2
    0x26f593d: mov    rdi,rbp
    0x26f5940: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5945: mov    eax,DWORD PTR [rax]
    0x26f5947: lea    ecx,[rax-0x1]
    0x26f594a: cmp    eax,0x3
    0x26f594d: cmovge ecx,DWORD PTR [rsp+0x10]
    0x26f5952: test   ecx,ecx
    0x26f5954: cmovle ecx,DWORD PTR [rsp+0x30]
    0x26f5959: mov    rax,QWORD PTR [rip+0x1415408]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x26f5960: mov    ebx,DWORD PTR [rax]
    0x26f5962: movsxd rsi,ecx
    0x26f5965: lea    rdi,[rsp+0x80]
    0x26f596d: call   1eeffc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f5972: mov    DWORD PTR [rax],ebx
    0x26f5974: mov    rdi,r14
    0x26f5977: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f597c: mov    r14,rax
    0x26f597f: mov    QWORD PTR [rsp+0x68],r13
    0x26f5984: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f5989: mov    rdi,rax
    0x26f598c: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f5991: mov    DWORD PTR [rsp+0x7c],eax
    0x26f5995: lea    rbx,[rsp+0x80]
    0x26f599d: mov    rdi,rbx
    0x26f59a0: call   1fb5c50 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f59a5: mov    r13,rax
    0x26f59a8: mov    rdi,rbx
    0x26f59ab: call   1e59150 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f59b0: mov    rbp,rax
    0x26f59b3: cmp    r13,rbp
    0x26f59b6: je     26f5c21
    0x26f59bc: lea    r12,[rsp+0xf8]
    0x26f59c4: mov    QWORD PTR [rsp+0xe0],r14
    0x26f59cc: mov    QWORD PTR [rsp+0xd8],rbp
    0x26f59d4: cmp    DWORD PTR [r13+0x0],0xffffffff
    0x26f59d9: je     26f5c14
    0x26f59df: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f59e4: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f59e9: mov    rdi,rax
    0x26f59ec: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26f59f1: mov    rbx,rax
    0x26f59f4: mov    QWORD PTR [rsp+0xf0],r15
    0x26f59fc: mov    rdi,r12
    0x26f59ff: mov    rsi,r14
    0x26f5a02: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f5a07: mov    eax,DWORD PTR [r13+0x0]
    0x26f5a0b: mov    DWORD PTR [rsp+0x100],eax
    0x26f5a12: mov    DWORD PTR [rsp+0x104],0x3
    0x26f5a1d: lea    rdi,[rsp+0x30]
    0x26f5a22: mov    rsi,rbx
    0x26f5a25: lea    rdx,[rsp+0xf0]
    0x26f5a2d: call   26f6200 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1>(GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1) const>
    0x26f5a32: lea    rbx,[rsp+0x30]
    0x26f5a37: mov    rdi,rbx
    0x26f5a3a: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x26f5a3f: mov    r12,rax
    0x26f5a42: mov    rdi,rbx
    0x26f5a45: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x26f5a4a: cmp    r12,rax
    0x26f5a4d: mov    QWORD PTR [rsp+0x98],rax
    0x26f5a55: je     26f5bf2
    0x26f5a5b: lea    rbx,[rsp+0xa8]
    0x26f5a63: mov    rdi,rbx
    0x26f5a66: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f5a6b: mov    r14,rax
    0x26f5a6e: mov    rdi,rbx
    0x26f5a71: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f5a76: mov    rbp,rax
    0x26f5a79: cmp    r14,rbp
    0x26f5a7c: je     26f5bdd
    0x26f5a82: lea    rax,[r12+0x4]
    0x26f5a87: mov    QWORD PTR [rsp],rax
    0x26f5a8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f5a90: mov    rdi,QWORD PTR [r14]
    0x26f5a93: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f5a98: test   al,al
    0x26f5a9a: je     26f5bd0
    0x26f5aa0: mov    rdi,QWORD PTR [r14]
    0x26f5aa3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5aa8: mov    rdi,r15
    0x26f5aab: mov    rsi,rax
    0x26f5aae: mov    rdx,QWORD PTR [rsp]
    0x26f5ab2: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5ab7: mov    ebx,eax
    0x26f5ab9: mov    rdi,QWORD PTR [r14]
    0x26f5abc: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f5ac1: cmp    ebx,eax
    0x26f5ac3: jg     26f5bd0
    0x26f5ac9: lea    rbx,[rsp+0x10]
    0x26f5ace: mov    rdi,rbx
    0x26f5ad1: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f5ad6: mov    rdi,QWORD PTR [rsp]
    0x26f5ada: mov    rsi,rbx
    0x26f5add: call   1e48210 <GameCore::Unit::Operations::AirAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f5ae2: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f5ae7: mov    rbx,QWORD PTR [rax]
    0x26f5aea: mov    rsi,QWORD PTR [r14]
    0x26f5aed: xor    ecx,ecx
    0x26f5aef: mov    rdi,rax
    0x26f5af2: lea    rdx,[rsp+0x10]
    0x26f5af7: call   QWORD PTR [rbx+0x68]
    0x26f5afa: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f5b00: je     26f5bbd
    0x26f5b06: mov    rax,QWORD PTR [rsp+0x50]
    0x26f5b0b: mov    rax,QWORD PTR [rax]
    0x26f5b0e: mov    rax,QWORD PTR [rax+0x10]
    0x26f5b12: mov    QWORD PTR [rsp+0xd0],rax
    0x26f5b1a: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f5b1f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f5b24: mov    DWORD PTR [rsp+0xa4],eax
    0x26f5b2b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5b30: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5b35: mov    rdi,rax
    0x26f5b38: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f5b3d: mov    QWORD PTR [rsp+0xc8],rax
    0x26f5b45: mov    rdi,QWORD PTR [r14]
    0x26f5b48: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f5b4d: mov    rdi,rax
    0x26f5b50: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f5b55: mov    r15,rax
    0x26f5b58: mov    rdi,QWORD PTR [r14]
    0x26f5b5b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5b60: mov    ebx,DWORD PTR [rax]
    0x26f5b62: mov    rdi,QWORD PTR [r14]
    0x26f5b65: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5b6a: mov    eax,DWORD PTR [rax+0x4]
    0x26f5b6d: mov    QWORD PTR [rsp+0xc0],rax
    0x26f5b75: mov    r11d,DWORD PTR [r12+0x4]
    0x26f5b7a: mov    r10d,DWORD PTR [r12+0x8]
    0x26f5b7f: mov    eax,0x0
    0x26f5b84: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f5b89: lea    rsi,[rip+0x8109a2]        # 2f06532 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x452>
    0x26f5b90: mov    edx,DWORD PTR [rsp+0x7c]
    0x26f5b94: mov    ecx,DWORD PTR [rsp+0xa4]
    0x26f5b9b: mov    r8,QWORD PTR [rsp+0xc8]
    0x26f5ba3: mov    r9,r15
    0x26f5ba6: push   r10
    0x26f5ba8: push   r11
    0x26f5baa: push   QWORD PTR [rsp+0xd0]
    0x26f5bb1: push   rbx
    0x26f5bb2: call   QWORD PTR [rsp+0xf0]
    0x26f5bb9: add    rsp,0x20
    0x26f5bbd: lea    rdi,[rsp+0x10]
    0x26f5bc2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f5bc7: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5bcc: nop    DWORD PTR [rax+0x0]
    0x26f5bd0: add    r14,0x8
    0x26f5bd4: cmp    rbp,r14
    0x26f5bd7: jne    26f5a90
    0x26f5bdd: add    r12,0x28
    0x26f5be1: mov    rax,QWORD PTR [rsp+0x98]
    0x26f5be9: cmp    r12,rax
    0x26f5bec: jne    26f5a5b
    0x26f5bf2: lea    rdi,[rsp+0x30]
    0x26f5bf7: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f5bfc: mov    r14,QWORD PTR [rsp+0xe0]
    0x26f5c04: mov    rbp,QWORD PTR [rsp+0xd8]
    0x26f5c0c: lea    r12,[rsp+0xf8]
    0x26f5c14: add    r13,0x4
    0x26f5c18: cmp    r13,rbp
    0x26f5c1b: jne    26f59d4
    0x26f5c21: lea    rbx,[rsp+0xa8]
    0x26f5c29: mov    rdi,rbx
    0x26f5c2c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f5c31: mov    r14,rax
    0x26f5c34: mov    rdi,rbx
    0x26f5c37: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f5c3c: mov    r13,rax
    0x26f5c3f: cmp    r14,r13
    0x26f5c42: je     26f5f21
    0x26f5c48: lea    r12,[rsp+0x30]
    0x26f5c4d: mov    rdi,QWORD PTR [r14]
    0x26f5c50: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f5c55: test   al,al
    0x26f5c57: je     26f5f14
    0x26f5c5d: mov    rdi,r12
    0x26f5c60: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x26f5c65: mov    esi,0x40
    0x26f5c6a: mov    rdi,r12
    0x26f5c6d: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x26f5c72: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x26f5c77: mov    rbx,rax
    0x26f5c7a: mov    rbp,QWORD PTR [r14]
    0x26f5c7d: mov    rdi,rbp
    0x26f5c80: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f5c85: mov    rdi,rbx
    0x26f5c88: mov    rsi,rbp
    0x26f5c8b: mov    rdx,rax
    0x26f5c8e: mov    rcx,r12
    0x26f5c91: call   1f1fc70 <GameCore::Rules::Movement::Instance::GetReBaseLocations(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, eastl::vector<unsigned int, eastl::allocator>&)@plt>
    0x26f5c96: mov    rdi,QWORD PTR [r14]
    0x26f5c99: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5c9e: mov    rbx,rax
    0x26f5ca1: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5ca6: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5cab: mov    rdi,r15
    0x26f5cae: mov    rsi,rbx
    0x26f5cb1: mov    rdx,rax
    0x26f5cb4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5cb9: mov    r12d,eax
    0x26f5cbc: mov    QWORD PTR [rsp],r13
    0x26f5cc0: mov    rdi,QWORD PTR [r14]
    0x26f5cc3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5cc8: lea    rdi,[rsp+0x60]
    0x26f5ccd: mov    rsi,rax
    0x26f5cd0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f5cd5: lea    rbx,[rsp+0x30]
    0x26f5cda: mov    rdi,rbx
    0x26f5cdd: call   1e275e0 <eastl::vector<unsigned int, eastl::allocator>::begin()@plt>
    0x26f5ce2: mov    rbp,rax
    0x26f5ce5: mov    rdi,rbx
    0x26f5ce8: call   1ef15f0 <eastl::vector<unsigned int, eastl::allocator>::end()@plt>
    0x26f5ced: mov    r13,rax
    0x26f5cf0: cmp    rbp,r13
    0x26f5cf3: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5cf8: je     26f5db8
    0x26f5cfe: mov    rax,QWORD PTR [r15]
    0x26f5d01: mov    esi,DWORD PTR [rbp+0x0]
    0x26f5d04: mov    rdi,r15
    0x26f5d07: call   QWORD PTR [rax+0x48]
    0x26f5d0a: mov    rbx,rax
    0x26f5d0d: lea    rdi,[rsp+0xe8]
    0x26f5d15: mov    rsi,rbx
    0x26f5d18: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5d1d: mov    rdi,QWORD PTR [r14]
    0x26f5d20: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5d25: lea    rdi,[rsp+0xe8]
    0x26f5d2d: mov    rsi,rax
    0x26f5d30: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f5d35: test   al,al
    0x26f5d37: je     26f5dab
    0x26f5d39: test   r12d,r12d
    0x26f5d3c: js     26f5d6a
    0x26f5d3e: lea    rdi,[rsp+0x10]
    0x26f5d43: mov    rsi,rbx
    0x26f5d46: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5d4b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5d50: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5d55: mov    rdi,r15
    0x26f5d58: lea    rsi,[rsp+0x10]
    0x26f5d5d: mov    rdx,rax
    0x26f5d60: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5d65: cmp    eax,r12d
    0x26f5d68: jge    26f5dab
    0x26f5d6a: lea    rdi,[rsp+0x10]
    0x26f5d6f: mov    rsi,rbx
    0x26f5d72: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5d77: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5d7c: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5d81: mov    rdi,r15
    0x26f5d84: lea    rsi,[rsp+0x10]
    0x26f5d89: mov    rdx,rax
    0x26f5d8c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5d91: mov    r12d,eax
    0x26f5d94: lea    rdi,[rsp+0x10]
    0x26f5d99: mov    rsi,rbx
    0x26f5d9c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5da1: mov    rax,QWORD PTR [rsp+0x10]
    0x26f5da6: mov    QWORD PTR [rsp+0x60],rax
    0x26f5dab: add    rbp,0x4
    0x26f5daf: cmp    r13,rbp
    0x26f5db2: jne    26f5cfe
    0x26f5db8: lea    rdi,[rsp+0x60]
    0x26f5dbd: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f5dc2: test   al,al
    0x26f5dc4: je     26f5eee
    0x26f5dca: mov    rdi,QWORD PTR [r14]
    0x26f5dcd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5dd2: lea    rdi,[rsp+0x60]
    0x26f5dd7: mov    rsi,rax
    0x26f5dda: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f5ddf: test   al,al
    0x26f5de1: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5de6: je     26f5eee
    0x26f5dec: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f5df2: je     26f5e91
    0x26f5df8: mov    rax,QWORD PTR [rsp+0x50]
    0x26f5dfd: mov    rax,QWORD PTR [rax]
    0x26f5e00: mov    r12,QWORD PTR [rax+0x10]
    0x26f5e04: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f5e09: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f5e0e: mov    r15d,eax
    0x26f5e11: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5e16: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5e1b: mov    rdi,rax
    0x26f5e1e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f5e23: mov    r13,rax
    0x26f5e26: mov    rdi,QWORD PTR [r14]
    0x26f5e29: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f5e2e: mov    rdi,rax
    0x26f5e31: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f5e36: mov    rbx,rax
    0x26f5e39: mov    rdi,QWORD PTR [r14]
    0x26f5e3c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5e41: mov    ebp,DWORD PTR [rax]
    0x26f5e43: mov    rdi,QWORD PTR [r14]
    0x26f5e46: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5e4b: mov    r10d,DWORD PTR [rax+0x4]
    0x26f5e4f: mov    r11d,DWORD PTR [rsp+0x60]
    0x26f5e54: mov    QWORD PTR [rsp+0x98],r12
    0x26f5e5c: mov    r12d,DWORD PTR [rsp+0x64]
    0x26f5e61: mov    eax,0x0
    0x26f5e66: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f5e6b: lea    rsi,[rip+0x8106fa]        # 2f0656c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x48c>
    0x26f5e72: mov    edx,DWORD PTR [rsp+0x7c]
    0x26f5e76: mov    ecx,r15d
    0x26f5e79: mov    r8,r13
    0x26f5e7c: mov    r9,rbx
    0x26f5e7f: push   r12
    0x26f5e81: push   r11
    0x26f5e83: push   r10
    0x26f5e85: push   rbp
    0x26f5e86: call   QWORD PTR [rsp+0xb8]
    0x26f5e8d: add    rsp,0x20
    0x26f5e91: lea    rbx,[rsp+0x10]
    0x26f5e96: mov    rdi,rbx
    0x26f5e99: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f5e9e: lea    rdi,[rsp+0x60]
    0x26f5ea3: mov    rsi,rbx
    0x26f5ea6: call   1ea7970 <GameCore::Unit::Operations::ReBase::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f5eab: mov    r13,QWORD PTR [rsp]
    0x26f5eaf: lea    r12,[rsp+0x30]
    0x26f5eb4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f5eb9: mov    rbp,QWORD PTR [rax]
    0x26f5ebc: mov    rsi,QWORD PTR [r14]
    0x26f5ebf: xor    ecx,ecx
    0x26f5ec1: mov    rdi,rax
    0x26f5ec4: mov    rdx,rbx
    0x26f5ec7: call   QWORD PTR [rbp+0x68]
    0x26f5eca: mov    rdi,QWORD PTR [r14]
    0x26f5ecd: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f5ed2: mov    rdi,QWORD PTR [r14]
    0x26f5ed5: mov    esi,0x1
    0x26f5eda: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f5edf: mov    rdi,rbx
    0x26f5ee2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f5ee7: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5eec: jmp    26f5f0c
    0x26f5eee: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f5ef3: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f5ef8: mov    r13,QWORD PTR [rsp]
    0x26f5efc: lea    r12,[rsp+0x30]
    0x26f5f01: mov    rsi,QWORD PTR [r14]
    0x26f5f04: mov    rdi,rax
    0x26f5f07: call   1f3f740 <GameCore::AI::Operation::Operation::RemoveUnit(GameCore::Unit::Instance*)@plt>
    0x26f5f0c: mov    rdi,r12
    0x26f5f0f: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x26f5f14: add    r14,0x8
    0x26f5f18: cmp    r14,r13
    0x26f5f1b: jne    26f5c4d
    0x26f5f21: lea    rdi,[rsp+0x80]
    0x26f5f29: call   1f20cc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5f2e: jmp    26f6100
    0x26f5f33: mov    r14,QWORD PTR [rsp]
    0x26f5f37: mov    edx,DWORD PTR [r14+0x50]
    0x26f5f3b: lea    rdi,[rsp+0x30]
    0x26f5f40: mov    rsi,r12
    0x26f5f43: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26f5f48: lea    rdi,[rsp+0x30]
    0x26f5f4d: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26f5f52: test   rax,rax
    0x26f5f55: je     26f5f8d
    0x26f5f57: lea    rdi,[rsp+0x30]
    0x26f5f5c: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26f5f61: mov    rdi,rax
    0x26f5f64: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f5f69: cmp    eax,0x3
    0x26f5f6c: je     26f60f6
    0x26f5f72: lea    rdi,[rsp+0x30]
    0x26f5f77: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26f5f7c: mov    rdi,rax
    0x26f5f7f: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f5f84: cmp    eax,0x5
    0x26f5f87: je     26f60f6
    0x26f5f8d: lea    rbx,[r14+0x30]
    0x26f5f91: mov    rdi,rbx
    0x26f5f94: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26f5f99: test   rax,rax
    0x26f5f9c: je     26f5fb3
    0x26f5f9e: mov    rdi,rbx
    0x26f5fa1: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26f5fa6: mov    rdi,rax
    0x26f5fa9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f5fae: mov    rbx,rax
    0x26f5fb1: jmp    26f5fba
    0x26f5fb3: lea    rbx,[rip+0x8105ec]        # 2f065a6 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4c6>
    0x26f5fba: mov    rdi,r13
    0x26f5fbd: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26f5fc2: mov    rdi,rax
    0x26f5fc5: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x26f5fca: mov    rbp,rax
    0x26f5fcd: mov    rdi,rbx
    0x26f5fd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26f5fd5: mov    rdi,rbp
    0x26f5fd8: mov    esi,eax
    0x26f5fda: call   1e67c80 <GameCore::AI::UnitProduction::GetBestUnitWith(unsigned int) const@plt>
    0x26f5fdf: mov    ebp,eax
    0x26f5fe1: cmp    ebp,0xffffffff
    0x26f5fe4: je     26f60f6
    0x26f5fea: lea    rbx,[r14+0x40]
    0x26f5fee: mov    rdi,rbx
    0x26f5ff1: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5ff6: test   rax,rax
    0x26f5ff9: je     26f6008
    0x26f5ffb: mov    rdi,rbx
    0x26f5ffe: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f6003: mov    r12d,DWORD PTR [rax]
    0x26f6006: jmp    26f600b
    0x26f6008: xor    r12d,r12d
    0x26f600b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f6010: mov    rdi,rax
    0x26f6013: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f6018: mov    rdi,rax
    0x26f601b: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26f6020: lea    rdi,[rsp+0x10]
    0x26f6025: xor    edx,edx
    0x26f6027: mov    rsi,rax
    0x26f602a: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26f602f: lea    rdi,[rsp+0x10]
    0x26f6034: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26f6039: mov    rbx,rax
    0x26f603c: test   rbx,rbx
    0x26f603f: je     26f60ec
    0x26f6045: mov    rdi,r13
    0x26f6048: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f604d: mov    r14d,eax
    0x26f6050: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f6055: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f605a: mov    r15d,eax
    0x26f605d: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f6062: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26f6067: sub    rsp,0x8
    0x26f606b: lea    rdi,[rsp+0x88]
    0x26f6073: mov    rsi,rbx
    0x26f6076: mov    edx,ebp
    0x26f6078: mov    ecx,r14d
    0x26f607b: mov    r8d,r15d
    0x26f607e: mov    r9d,eax
    0x26f6081: push   0x1
    0x26f6083: push   0xffffffffffffffff
    0x26f6085: push   r12
    0x26f6087: call   1e7f0e0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int, bool)@plt>
    0x26f608c: add    rsp,0x20
    0x26f6090: lea    rdi,[rsp+0x10]
    0x26f6095: lea    rsi,[rsp+0x80]
    0x26f609d: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26f60a2: mov    rbx,QWORD PTR [rsp]
    0x26f60a6: lea    rdi,[rsp+0x80]
    0x26f60ae: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f60b3: lea    rsi,[rsp+0x10]
    0x26f60b8: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f60bd: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26f60c2: mov    rdi,r13
    0x26f60c5: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f60ca: lea    rsi,[rsp+0x10]
    0x26f60cf: mov    rdi,rax
    0x26f60d2: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26f60d7: lea    rdi,[rsp+0x10]
    0x26f60dc: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26f60e1: mov    rdi,rax
    0x26f60e4: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f60e9: mov    DWORD PTR [rbx+0x50],eax
    0x26f60ec: lea    rdi,[rsp+0x10]
    0x26f60f1: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f60f6: lea    rdi,[rsp+0x30]
    0x26f60fb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6100: lea    rdi,[rsp+0xa8]
    0x26f6108: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f610d: jmp    26f55fe
    0x26f6112: mov    rbx,rax
    0x26f6115: lea    rdi,[rsp+0x80]
    0x26f611d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6122: jmp    26f613a
    0x26f6124: jmp    26f6153
    0x26f6126: jmp    26f6153
    0x26f6128: jmp    26f6137
    0x26f612a: jmp    26f61e5
    0x26f612f: jmp    26f6153
    0x26f6131: jmp    26f61ad
    0x26f6133: jmp    26f61ad
    0x26f6135: jmp    26f61ad
    0x26f6137: mov    rbx,rax
    0x26f613a: lea    rdi,[rsp+0x10]
    0x26f613f: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6144: jmp    26f6156
    0x26f6146: jmp    26f6153
    0x26f6148: jmp    26f61ad
    0x26f614a: jmp    26f61ad
    0x26f614c: jmp    26f61ad
    0x26f614e: jmp    26f61e5
    0x26f6153: mov    rbx,rax
    0x26f6156: lea    rdi,[rsp+0x30]
    0x26f615b: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6160: jmp    26f61e8
    0x26f6165: jmp    26f61ad
    0x26f6167: jmp    26f61e5
    0x26f6169: jmp    26f61e5
    0x26f616b: jmp    26f61e5
    0x26f616d: jmp    26f619e
    0x26f616f: mov    rbx,rax
    0x26f6172: lea    rdi,[rsp+0x10]
    0x26f6177: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f617c: jmp    26f61a1
    0x26f617e: jmp    26f61e5
    0x26f6180: jmp    26f619e
    0x26f6182: jmp    26f619e
    0x26f6184: jmp    26f61ad
    0x26f6186: jmp    26f619e
    0x26f6188: jmp    26f61ad
    0x26f618a: jmp    26f619e
    0x26f618c: jmp    26f619e
    0x26f618e: jmp    26f619e
    0x26f6190: jmp    26f61c5
    0x26f6192: jmp    26f61c5
    0x26f6194: jmp    26f61c5
    0x26f6196: jmp    26f619e
    0x26f6198: jmp    26f61e5
    0x26f619a: jmp    26f61e5
    0x26f619c: jmp    26f61e5
    0x26f619e: mov    rbx,rax
    0x26f61a1: lea    rdi,[rsp+0x30]
    0x26f61a6: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x26f61ab: jmp    26f61d2
    0x26f61ad: mov    rbx,rax
    0x26f61b0: jmp    26f61d2
    0x26f61b2: jmp    26f61e5
    0x26f61b4: jmp    26f61e5
    0x26f61b6: mov    rbx,rax
    0x26f61b9: lea    rdi,[rsp+0x10]
    0x26f61be: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f61c3: jmp    26f61c8
    0x26f61c5: mov    rbx,rax
    0x26f61c8: lea    rdi,[rsp+0x30]
    0x26f61cd: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f61d2: lea    rdi,[rsp+0x80]
    0x26f61da: call   1f20cc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f61df: jmp    26f61e8
    0x26f61e1: jmp    26f61e5
    0x26f61e3: jmp    26f61e5
    0x26f61e5: mov    rbx,rax
    0x26f61e8: lea    rdi,[rsp+0xa8]
    0x26f61f0: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f61f5: mov    rdi,rbx
    0x26f61f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f55c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationAttackCityNode
// XP2 pending 0x26f4ec0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationAttackCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f4ec0: push   rbp
    0x26f4ec1: push   r15
    0x26f4ec3: push   r14
    0x26f4ec5: push   r12
    0x26f4ec7: push   rbx
    0x26f4ec8: sub    rsp,0x20
    0x26f4ecc: mov    r15,rdx
    0x26f4ecf: mov    r14,rsi
    0x26f4ed2: mov    rdi,r15
    0x26f4ed5: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f4eda: mov    rbx,rax
    0x26f4edd: mov    rdi,rbx
    0x26f4ee0: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f4ee5: mov    ebp,0x1
    0x26f4eea: test   al,al
    0x26f4eec: jne    26f4fb5
    0x26f4ef2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4ef7: mov    rbp,rax
    0x26f4efa: mov    rax,QWORD PTR [rbp+0x0]
    0x26f4efe: mov    r12,QWORD PTR [rax+0x78]
    0x26f4f02: mov    rdi,rbx
    0x26f4f05: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f4f0a: mov    rdi,rbp
    0x26f4f0d: mov    rsi,rax
    0x26f4f10: call   r12
    0x26f4f13: mov    rbp,rax
    0x26f4f16: mov    rax,QWORD PTR [rbp+0x0]
    0x26f4f1a: mov    rdi,rbp
    0x26f4f1d: call   QWORD PTR [rax+0x38]
    0x26f4f20: mov    rdi,rax
    0x26f4f23: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26f4f28: mov    ebx,eax
    0x26f4f2a: mov    rdi,rbp
    0x26f4f2d: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x26f4f32: test   al,al
    0x26f4f34: jne    26f4f69
    0x26f4f36: mov    ebp,0x3
    0x26f4f3b: cmp    ebx,0xffffffff
    0x26f4f3e: je     26f4fb5
    0x26f4f40: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26f4f45: mov    rdi,rax
    0x26f4f48: mov    esi,ebx
    0x26f4f4a: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26f4f4f: mov    rbx,rsp
    0x26f4f52: mov    rdi,rbx
    0x26f4f55: mov    rsi,rax
    0x26f4f58: call   1e3e270 <GameCore::Definition::District::IsZOC() const@plt>
    0x26f4f5d: mov    rdi,rbx
    0x26f4f60: call   1f54f20 <GameCore::Optional<bool>::operator!() const@plt>
    0x26f4f65: test   al,al
    0x26f4f67: jne    26f4fb5
    0x26f4f69: lea    rdi,[rsp+0x8]
    0x26f4f6e: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f4f73: mov    rdi,r14
    0x26f4f76: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f4f7b: mov    rbx,rax
    0x26f4f7e: mov    rdi,r15
    0x26f4f81: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f4f86: lea    rdx,[rsp+0x8]
    0x26f4f8b: mov    rdi,rbx
    0x26f4f8e: mov    esi,eax
    0x26f4f90: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f4f95: lea    rbx,[rsp+0x8]
    0x26f4f9a: mov    rdi,rbx
    0x26f4f9d: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f4fa2: xor    ebp,ebp
    0x26f4fa4: test   eax,eax
    0x26f4fa6: sete   bpl
    0x26f4faa: or     ebp,0x2
    0x26f4fad: mov    rdi,rbx
    0x26f4fb0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4fb5: mov    eax,ebp
    0x26f4fb7: add    rsp,0x20
    0x26f4fbb: pop    rbx
    0x26f4fbc: pop    r12
    0x26f4fbe: pop    r14
    0x26f4fc0: pop    r15
    0x26f4fc2: pop    rbp
    0x26f4fc3: ret
    0x26f4fc4: mov    rbx,rax
    0x26f4fc7: lea    rdi,[rsp+0x8]
    0x26f4fcc: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4fd1: mov    rdi,rbx
    0x26f4fd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f4ec0";
}
// XP2 pending 0x26f4fe0
const char * GameCore::AI::BehaviorTree::OperationAttackCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4fe0: mov    rdi,rcx
    0x26f4fe3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f4fe0";
}
// XP2 pending 0x26f4ff0
void GameCore::AI::BehaviorTree::OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f4ff0: push   rbp
    0x26f4ff1: push   r15
    0x26f4ff3: push   r14
    0x26f4ff5: push   r13
    0x26f4ff7: push   r12
    0x26f4ff9: push   rbx
    0x26f4ffa: sub    rsp,0xc8
    0x26f5001: mov    r12,rcx
    0x26f5004: mov    rdi,rsi
    0x26f5007: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f500c: mov    r15,rax
    0x26f500f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f5014: mov    r13,rax
    0x26f5017: mov    rdi,r12
    0x26f501a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f501f: test   al,al
    0x26f5021: jne    26f53bd
    0x26f5027: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f502c: mov    rcx,QWORD PTR [rax]
    0x26f502f: mov    esi,0x52137a3f
    0x26f5034: mov    rdi,rax
    0x26f5037: call   QWORD PTR [rcx+0x48]
    0x26f503a: mov    QWORD PTR [rsp+0x8],rax
    0x26f503f: mov    rdi,r15
    0x26f5042: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f5047: mov    rbx,rax
    0x26f504a: mov    rdi,r15
    0x26f504d: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f5052: mov    r14,rax
    0x26f5055: cmp    rbx,r14
    0x26f5058: je     26f53bd
    0x26f505e: lea    rbp,[rsp+0x60]
    0x26f5063: mov    QWORD PTR [rsp+0x30],r14
    0x26f5068: mov    rdi,rbp
    0x26f506b: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f5070: mov    rdi,rbx
    0x26f5073: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26f5078: mov    esi,eax
    0x26f507a: mov    rdi,rbp
    0x26f507d: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f5082: mov    rdi,rbx
    0x26f5085: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f508a: mov    rbp,rax
    0x26f508d: mov    rdi,rbx
    0x26f5090: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f5095: mov    r14,rax
    0x26f5098: mov    QWORD PTR [rsp+0x38],rbx
    0x26f509d: cmp    rbp,r14
    0x26f50a0: je     26f5109
    0x26f50a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f50b0: mov    rdi,r12
    0x26f50b3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f50b8: mov    esi,DWORD PTR [rbp+0x0]
    0x26f50bb: mov    rdi,rax
    0x26f50be: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f50c3: mov    rbx,rax
    0x26f50c6: test   rbx,rbx
    0x26f50c9: je     26f5100
    0x26f50cb: mov    rdi,rbx
    0x26f50ce: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f50d3: test   al,al
    0x26f50d5: jne    26f5100
    0x26f50d7: mov    rdi,rbx
    0x26f50da: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f50df: test   al,al
    0x26f50e1: je     26f5100
    0x26f50e3: mov    QWORD PTR [rsp+0x78],rbx
    0x26f50e8: lea    rdi,[rsp+0x60]
    0x26f50ed: lea    rsi,[rsp+0x78]
    0x26f50f2: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26f50f7: nop    WORD PTR [rax+rax*1+0x0]
    0x26f5100: add    rbp,0x4
    0x26f5104: cmp    r14,rbp
    0x26f5107: jne    26f50b0
    0x26f5109: mov    rdi,r15
    0x26f510c: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5111: mov    rbx,rax
    0x26f5114: mov    rdi,r12
    0x26f5117: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f511c: mov    rdi,rax
    0x26f511f: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26f5124: mov    rbp,rax
    0x26f5127: mov    QWORD PTR [rsp+0xb0],r13
    0x26f512f: lea    rdi,[rsp+0xb8]
    0x26f5137: mov    rsi,rbx
    0x26f513a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f513f: mov    DWORD PTR [rsp+0xc0],0x3
    0x26f514a: lea    rdi,[rsp+0x78]
    0x26f514f: mov    rsi,rbp
    0x26f5152: lea    rdx,[rsp+0xb0]
    0x26f515a: call   26f5430 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0>(GameCore::AI::BehaviorTree::OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0) const>
    0x26f515f: lea    rbx,[rsp+0x98]
    0x26f5167: mov    rdi,rbx
    0x26f516a: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f516f: mov    rdi,r12
    0x26f5172: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f5177: xor    r8d,r8d
    0x26f517a: mov    r9d,0x1
    0x26f5180: mov    rdi,rax
    0x26f5183: lea    rsi,[rsp+0x60]
    0x26f5188: lea    rdx,[rsp+0x78]
    0x26f518d: mov    rcx,rbx
    0x26f5190: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26f5195: mov    QWORD PTR [rsp+0x28],r13
    0x26f519a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f519f: mov    rdi,rax
    0x26f51a2: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f51a7: mov    DWORD PTR [rsp+0x14],eax
    0x26f51ab: mov    QWORD PTR [rsp+0x18],r12
    0x26f51b0: mov    QWORD PTR [rsp+0x20],r15
    0x26f51b5: mov    rdi,rbx
    0x26f51b8: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f51bd: mov    r12,rax
    0x26f51c0: mov    rdi,rbx
    0x26f51c3: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f51c8: mov    QWORD PTR [rsp+0x58],rax
    0x26f51cd: cmp    r12,rax
    0x26f51d0: je     26f52dc
    0x26f51d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26f51e0: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f51e6: je     26f52cd
    0x26f51ec: mov    eax,DWORD PTR [r12+0x2c]
    0x26f51f1: test   eax,eax
    0x26f51f3: js     26f52cd
    0x26f51f9: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f51fe: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f5203: mov    rbx,rax
    0x26f5206: mov    rdi,r12
    0x26f5209: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f520e: mov    rdi,rbx
    0x26f5211: mov    esi,eax
    0x26f5213: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f5218: mov    rbx,rax
    0x26f521b: mov    rax,QWORD PTR [rsp+0x8]
    0x26f5220: mov    rax,QWORD PTR [rax]
    0x26f5223: mov    rax,QWORD PTR [rax+0x10]
    0x26f5227: mov    QWORD PTR [rsp+0x50],rax
    0x26f522c: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f5231: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f5236: mov    r14d,eax
    0x26f5239: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f523e: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5243: mov    rdi,rax
    0x26f5246: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f524b: mov    rbp,rax
    0x26f524e: mov    rdi,rbx
    0x26f5251: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f5256: mov    rdi,rax
    0x26f5259: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f525e: mov    r13,rax
    0x26f5261: mov    rdi,rbx
    0x26f5264: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5269: mov    r15d,DWORD PTR [rax]
    0x26f526c: mov    rdi,rbx
    0x26f526f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5274: mov    eax,DWORD PTR [rax+0x4]
    0x26f5277: mov    QWORD PTR [rsp+0x48],rax
    0x26f527c: mov    eax,DWORD PTR [r12+0x10]
    0x26f5281: mov    QWORD PTR [rsp+0x40],rax
    0x26f5286: mov    ebx,DWORD PTR [r12+0x14]
    0x26f528b: mov    r10d,DWORD PTR [r12+0x18]
    0x26f5290: mov    r11d,DWORD PTR [r12+0x1c]
    0x26f5295: mov    eax,0x0
    0x26f529a: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f529f: lea    rsi,[rip+0x8111dc]        # 2f06482 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x3a2>
    0x26f52a6: mov    edx,DWORD PTR [rsp+0x14]
    0x26f52aa: mov    ecx,r14d
    0x26f52ad: mov    r8,rbp
    0x26f52b0: mov    r9,r13
    0x26f52b3: push   r11
    0x26f52b5: push   r10
    0x26f52b7: push   rbx
    0x26f52b8: push   QWORD PTR [rsp+0x58]
    0x26f52bc: push   QWORD PTR [rsp+0x68]
    0x26f52c0: push   r15
    0x26f52c2: call   QWORD PTR [rsp+0x80]
    0x26f52c9: add    rsp,0x30
    0x26f52cd: add    r12,0x38
    0x26f52d1: cmp    QWORD PTR [rsp+0x58],r12
    0x26f52d6: jne    26f51e0
    0x26f52dc: mov    r12,QWORD PTR [rsp+0x18]
    0x26f52e1: mov    rdi,r12
    0x26f52e4: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f52e9: mov    rdi,rax
    0x26f52ec: lea    rbp,[rsp+0x98]
    0x26f52f4: mov    rsi,rbp
    0x26f52f7: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26f52fc: mov    r15,QWORD PTR [rsp+0x20]
    0x26f5301: mov    rdi,r15
    0x26f5304: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f5309: mov    rbx,rax
    0x26f530c: mov    rdi,r15
    0x26f530f: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f5314: cmp    rbx,rax
    0x26f5317: je     26f5359
    0x26f5319: mov    rdi,rbp
    0x26f531c: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5321: lea    rdi,[rsp+0x78]
    0x26f5326: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f532b: lea    rbp,[rsp+0x60]
    0x26f5330: mov    rdi,rbp
    0x26f5333: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5338: mov    rbx,QWORD PTR [rsp+0x38]
    0x26f533d: add    rbx,0x118
    0x26f5344: mov    r14,QWORD PTR [rsp+0x30]
    0x26f5349: cmp    rbx,r14
    0x26f534c: mov    r13,QWORD PTR [rsp+0x28]
    0x26f5351: jne    26f5068
    0x26f5357: jmp    26f53bd
    0x26f5359: mov    rax,QWORD PTR [rsp+0x8]
    0x26f535e: mov    rax,QWORD PTR [rax]
    0x26f5361: mov    r14,QWORD PTR [rax+0x10]
    0x26f5365: mov    rdi,r12
    0x26f5368: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f536d: mov    ebx,eax
    0x26f536f: mov    rdi,r15
    0x26f5372: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5377: mov    rdi,rax
    0x26f537a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f537f: mov    rbp,rax
    0x26f5382: lea    rsi,[rip+0x811140]        # 2f064c9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x3e9>
    0x26f5389: xor    eax,eax
    0x26f538b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5390: mov    edx,DWORD PTR [rsp+0x14]
    0x26f5394: mov    ecx,ebx
    0x26f5396: mov    r8,rbp
    0x26f5399: call   r14
    0x26f539c: lea    rdi,[rsp+0x98]
    0x26f53a4: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f53a9: lea    rdi,[rsp+0x78]
    0x26f53ae: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f53b3: lea    rdi,[rsp+0x60]
    0x26f53b8: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f53bd: add    rsp,0xc8
    0x26f53c4: pop    rbx
    0x26f53c5: pop    r12
    0x26f53c7: pop    r13
    0x26f53c9: pop    r14
    0x26f53cb: pop    r15
    0x26f53cd: pop    rbp
    0x26f53ce: ret
    0x26f53cf: jmp    26f5402
    0x26f53d1: jmp    26f5402
    0x26f53d3: mov    rbx,rax
    0x26f53d6: jmp    26f5412
    0x26f53d8: mov    rbx,rax
    0x26f53db: jmp    26f541c
    0x26f53dd: mov    rbx,rax
    0x26f53e0: jmp    26f541c
    0x26f53e2: mov    rbx,rax
    0x26f53e5: jmp    26f541c
    0x26f53e7: mov    rbx,rax
    0x26f53ea: jmp    26f541c
    0x26f53ec: jmp    26f5402
    0x26f53ee: mov    rbx,rax
    0x26f53f1: jmp    26f541c
    0x26f53f3: mov    rbx,rax
    0x26f53f6: jmp    26f541c
    0x26f53f8: mov    rbx,rax
    0x26f53fb: jmp    26f541c
    0x26f53fd: mov    rbx,rax
    0x26f5400: jmp    26f541c
    0x26f5402: mov    rbx,rax
    0x26f5405: lea    rdi,[rsp+0x98]
    0x26f540d: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5412: lea    rdi,[rsp+0x78]
    0x26f5417: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f541c: lea    rdi,[rsp+0x60]
    0x26f5421: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5426: mov    rdi,rbx
    0x26f5429: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f4ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationGarrisonCityNode
// XP2 pending 0x26f62b0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationGarrisonCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f62b0: push   rbp
    0x26f62b1: push   r14
    0x26f62b3: push   rbx
    0x26f62b4: sub    rsp,0x20
    0x26f62b8: mov    rbx,rdx
    0x26f62bb: mov    r14,rsi
    0x26f62be: mov    rdi,rbx
    0x26f62c1: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f62c6: mov    rdi,rax
    0x26f62c9: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f62ce: mov    ebp,0x1
    0x26f62d3: test   al,al
    0x26f62d5: jne    26f6323
    0x26f62d7: lea    rdi,[rsp+0x8]
    0x26f62dc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f62e1: mov    rdi,r14
    0x26f62e4: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f62e9: mov    rbp,rax
    0x26f62ec: mov    rdi,rbx
    0x26f62ef: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f62f4: lea    rdx,[rsp+0x8]
    0x26f62f9: mov    rdi,rbp
    0x26f62fc: mov    esi,eax
    0x26f62fe: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f6303: lea    rbx,[rsp+0x8]
    0x26f6308: mov    rdi,rbx
    0x26f630b: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f6310: xor    ebp,ebp
    0x26f6312: test   eax,eax
    0x26f6314: sete   bpl
    0x26f6318: or     ebp,0x2
    0x26f631b: mov    rdi,rbx
    0x26f631e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6323: mov    eax,ebp
    0x26f6325: add    rsp,0x20
    0x26f6329: pop    rbx
    0x26f632a: pop    r14
    0x26f632c: pop    rbp
    0x26f632d: ret
    0x26f632e: mov    rbx,rax
    0x26f6331: lea    rdi,[rsp+0x8]
    0x26f6336: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f633b: mov    rdi,rbx
    0x26f633e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f62b0";
}
// XP2 pending 0x26f6350
const char * GameCore::AI::BehaviorTree::OperationGarrisonCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f6350: mov    rdi,rcx
    0x26f6353: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f6350";
}
// XP2 pending 0x26f6360
void GameCore::AI::BehaviorTree::OperationGarrisonCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f6360: push   rbp
    0x26f6361: push   r15
    0x26f6363: push   r14
    0x26f6365: push   r13
    0x26f6367: push   r12
    0x26f6369: push   rbx
    0x26f636a: sub    rsp,0x78
    0x26f636e: mov    rbp,rcx
    0x26f6371: mov    rbx,rsi
    0x26f6374: mov    rdi,rbx
    0x26f6377: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f637c: mov    QWORD PTR [rsp+0x50],rax
    0x26f6381: mov    rdi,rax
    0x26f6384: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f6389: lea    rdi,[rsp+0x8]
    0x26f638e: mov    rsi,rax
    0x26f6391: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f6396: lea    rdi,[rsp+0x60]
    0x26f639b: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f63a0: mov    QWORD PTR [rsp+0x58],rbp
    0x26f63a5: mov    rdi,rbp
    0x26f63a8: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f63ad: mov    rbp,rax
    0x26f63b0: mov    rdi,rbx
    0x26f63b3: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f63b8: lea    rdx,[rsp+0x60]
    0x26f63bd: mov    rdi,rbp
    0x26f63c0: mov    esi,eax
    0x26f63c2: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f63c7: lea    rbx,[rsp+0x60]
    0x26f63cc: mov    rdi,rbx
    0x26f63cf: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f63d4: mov    r12,rax
    0x26f63d7: mov    rdi,rbx
    0x26f63da: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f63df: mov    r13,rax
    0x26f63e2: xor    eax,eax
    0x26f63e4: cmp    r12,r13
    0x26f63e7: je     26f6585
    0x26f63ed: mov    QWORD PTR [rsp+0x20],rax
    0x26f63f2: lea    rbp,[rsp+0x8]
    0x26f63f7: xor    r15d,r15d
    0x26f63fa: mov    DWORD PTR [rsp+0x14],0x0
    0x26f6402: mov    DWORD PTR [rsp+0x4],0x0
    0x26f640a: xor    ebx,ebx
    0x26f640c: xor    eax,eax
    0x26f640e: mov    QWORD PTR [rsp+0x18],rax
    0x26f6413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f6420: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f6425: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f642a: mov    esi,DWORD PTR [r12]
    0x26f642e: mov    rdi,rax
    0x26f6431: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f6436: mov    r14,rax
    0x26f6439: mov    rdi,r14
    0x26f643c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6441: mov    rdi,rax
    0x26f6444: mov    rsi,rbp
    0x26f6447: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f644c: test   al,al
    0x26f644e: je     26f6490
    0x26f6450: xor    esi,esi
    0x26f6452: mov    rdi,r14
    0x26f6455: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f645a: mov    QWORD PTR [rsp+0x20],rax
    0x26f645f: mov    rbx,rbp
    0x26f6462: mov    rdi,r14
    0x26f6465: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f646a: mov    ebp,eax
    0x26f646c: mov    rdi,r14
    0x26f646f: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f6474: mov    r15d,eax
    0x26f6477: add    r15d,0xfffffffb
    0x26f647b: cmp    ebp,r15d
    0x26f647e: cmovge r15d,ebp
    0x26f6482: mov    rbp,rbx
    0x26f6485: jmp    26f6573
    0x26f648a: nop    WORD PTR [rax+rax*1+0x0]
    0x26f6490: mov    rdi,r14
    0x26f6493: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f6498: test   rax,rax
    0x26f649b: je     26f6570
    0x26f64a1: mov    rdi,r14
    0x26f64a4: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f64a9: mov    edx,0x1
    0x26f64ae: xor    ecx,ecx
    0x26f64b0: xor    r8d,r8d
    0x26f64b3: xor    r9d,r9d
    0x26f64b6: mov    rdi,rax
    0x26f64b9: mov    rsi,rbp
    0x26f64bc: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f64c1: test   al,al
    0x26f64c3: je     26f6570
    0x26f64c9: mov    rdi,r14
    0x26f64cc: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f64d1: cmp    eax,DWORD PTR [rsp+0x4]
    0x26f64d5: jle    26f64f2
    0x26f64d7: mov    rdi,r14
    0x26f64da: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f64df: cmp    eax,r15d
    0x26f64e2: jle    26f64f2
    0x26f64e4: mov    rdi,r14
    0x26f64e7: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f64ec: mov    DWORD PTR [rsp+0x4],eax
    0x26f64f0: jmp    26f6519
    0x26f64f2: mov    rdi,r14
    0x26f64f5: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f64fa: test   r15d,r15d
    0x26f64fd: jne    26f651e
    0x26f64ff: add    eax,0xfffffffb
    0x26f6502: cmp    eax,DWORD PTR [rsp+0x4]
    0x26f6506: jle    26f651e
    0x26f6508: mov    rdi,r14
    0x26f650b: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f6510: mov    DWORD PTR [rsp+0x4],eax
    0x26f6514: add    DWORD PTR [rsp+0x4],0xfffffffb
    0x26f6519: mov    QWORD PTR [rsp+0x18],r14
    0x26f651e: xor    esi,esi
    0x26f6520: mov    rdi,r14
    0x26f6523: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f6528: cmp    eax,DWORD PTR [rsp+0x14]
    0x26f652c: jle    26f6570
    0x26f652e: xor    esi,esi
    0x26f6530: mov    rdi,r14
    0x26f6533: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f6538: cmp    eax,DWORD PTR [rsp+0x20]
    0x26f653c: jle    26f6570
    0x26f653e: xor    esi,esi
    0x26f6540: mov    rdi,r14
    0x26f6543: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f6548: mov    DWORD PTR [rsp+0x14],eax
    0x26f654c: mov    eax,DWORD PTR [rsp+0x4]
    0x26f6550: or     eax,r15d
    0x26f6553: mov    rax,QWORD PTR [rsp+0x18]
    0x26f6558: cmovne r14,rax
    0x26f655c: test   rax,rax
    0x26f655f: cmove  rax,r14
    0x26f6563: mov    QWORD PTR [rsp+0x18],rax
    0x26f6568: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f6570: mov    r14,rbx
    0x26f6573: add    r12,0x4
    0x26f6577: mov    rbx,r14
    0x26f657a: cmp    r13,r12
    0x26f657d: jne    26f6420
    0x26f6583: jmp    26f65a7
    0x26f6585: mov    QWORD PTR [rsp+0x18],rax
    0x26f658a: xor    r14d,r14d
    0x26f658d: mov    DWORD PTR [rsp+0x4],0x0
    0x26f6595: mov    DWORD PTR [rsp+0x14],0x0
    0x26f659d: xor    r15d,r15d
    0x26f65a0: xor    eax,eax
    0x26f65a2: mov    QWORD PTR [rsp+0x20],rax
    0x26f65a7: mov    rbx,QWORD PTR [rsp+0x50]
    0x26f65ac: mov    rdi,rbx
    0x26f65af: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f65b4: mov    rbp,rax
    0x26f65b7: mov    rdi,rbx
    0x26f65ba: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f65bf: mov    rbx,rax
    0x26f65c2: mov    r13,QWORD PTR [rsp+0x18]
    0x26f65c7: mov    r12b,0x1
    0x26f65ca: cmp    rbp,rbx
    0x26f65cd: je     26f65f0
    0x26f65cf: nop
    0x26f65d0: mov    rdi,rbp
    0x26f65d3: call   1ed6fa0 <GameCore::AI::Operation::OperationTeam::GetStrengthAdvantage() const@plt>
    0x26f65d8: cmp    eax,0xa
    0x26f65db: jle    26f65e0
    0x26f65dd: xor    r12d,r12d
    0x26f65e0: add    rbp,0x118
    0x26f65e7: cmp    rbx,rbp
    0x26f65ea: jne    26f65d0
    0x26f65ec: and    r12b,0x1
    0x26f65f0: test   r14,r14
    0x26f65f3: je     26f661b
    0x26f65f5: mov    esi,0x1
    0x26f65fa: mov    rdi,r14
    0x26f65fd: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f6602: cmp    r15d,DWORD PTR [rsp+0x4]
    0x26f6607: jge    26f6766
    0x26f660d: test   r13,r13
    0x26f6610: jne    26f6786
    0x26f6616: jmp    26f68b0
    0x26f661b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f6620: mov    rcx,QWORD PTR [rax]
    0x26f6623: mov    rdi,rax
    0x26f6626: call   QWORD PTR [rcx+0xc0]
    0x26f662c: lea    rsi,[rsp+0x8]
    0x26f6631: xor    edx,edx
    0x26f6633: mov    rdi,rax
    0x26f6636: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f663b: mov    rbx,rax
    0x26f663e: mov    rdi,rbx
    0x26f6641: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x26f6646: mov    rbp,rax
    0x26f6649: mov    rdi,rbx
    0x26f664c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x26f6651: mov    rbx,rax
    0x26f6654: cmp    rbp,rbx
    0x26f6657: je     26f669a
    0x26f6659: nop    DWORD PTR [rax+0x0]
    0x26f6660: mov    rdi,rbp
    0x26f6663: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x26f6668: mov    r14,rax
    0x26f666b: test   r14,r14
    0x26f666e: je     26f6691
    0x26f6670: mov    rdi,r14
    0x26f6673: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x26f6678: test   eax,eax
    0x26f667a: je     26f65f5
    0x26f6680: mov    rdi,r14
    0x26f6683: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x26f6688: cmp    eax,0x3
    0x26f668b: je     26f65f5
    0x26f6691: add    rbp,0x8
    0x26f6695: cmp    rbx,rbp
    0x26f6698: jne    26f6660
    0x26f669a: test   r13,r13
    0x26f669d: je     26f6908
    0x26f66a3: mov    esi,0x1
    0x26f66a8: mov    rdi,r13
    0x26f66ab: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f66b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f66b5: mov    rcx,QWORD PTR [rax]
    0x26f66b8: mov    rdi,rax
    0x26f66bb: call   QWORD PTR [rcx+0xc0]
    0x26f66c1: mov    rbx,rax
    0x26f66c4: mov    rdi,r13
    0x26f66c7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f66cc: lea    rsi,[rsp+0x8]
    0x26f66d1: mov    rdi,rbx
    0x26f66d4: mov    edx,eax
    0x26f66d6: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f66db: xor    edx,edx
    0x26f66dd: mov    rdi,r13
    0x26f66e0: mov    rsi,rax
    0x26f66e3: call   1e35a90 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Unit::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f66e8: test   eax,eax
    0x26f66ea: jne    26f6908
    0x26f66f0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f66f5: mov    rbx,rax
    0x26f66f8: mov    rax,QWORD PTR [rbx]
    0x26f66fb: mov    rbp,QWORD PTR [rax+0x68]
    0x26f66ff: mov    esi,DWORD PTR [rsp+0x8]
    0x26f6703: mov    edx,DWORD PTR [rsp+0xc]
    0x26f6707: lea    rdi,[rsp+0x30]
    0x26f670c: xor    ecx,ecx
    0x26f670e: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f6713: lea    rdx,[rsp+0x30]
    0x26f6718: xor    ecx,ecx
    0x26f671a: mov    rdi,rbx
    0x26f671d: mov    rsi,r13
    0x26f6720: call   rbp
    0x26f6722: lea    rdi,[rsp+0x30]
    0x26f6727: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f672c: mov    rdi,r13
    0x26f672f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6734: lea    rsi,[rsp+0x8]
    0x26f6739: mov    rdi,rax
    0x26f673c: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f6741: test   al,al
    0x26f6743: je     26f6908
    0x26f6749: mov    rdi,r13
    0x26f674c: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f6751: test   eax,eax
    0x26f6753: jne    26f6908
    0x26f6759: mov    rdi,r13
    0x26f675c: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f6761: jmp    26f6908
    0x26f6766: test   r13,r13
    0x26f6769: je     26f68b0
    0x26f676f: test   r15d,r15d
    0x26f6772: jg     26f68b0
    0x26f6778: mov    eax,DWORD PTR [rsp+0x14]
    0x26f677c: cmp    DWORD PTR [rsp+0x20],eax
    0x26f6780: jge    26f68b0
    0x26f6786: mov    esi,0x1
    0x26f678b: mov    rdi,r13
    0x26f678e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f6793: lea    rbx,[rsp+0x28]
    0x26f6798: mov    rdi,rbx
    0x26f679b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f67a0: mov    rdi,r13
    0x26f67a3: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f67a8: lea    rsi,[rsp+0x8]
    0x26f67ad: mov    edx,0x1
    0x26f67b2: mov    ecx,0x1
    0x26f67b7: mov    r8d,0x1
    0x26f67bd: mov    rdi,rax
    0x26f67c0: mov    r9,rbx
    0x26f67c3: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f67c8: lea    rdi,[rsp+0x28]
    0x26f67cd: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f67d2: test   al,al
    0x26f67d4: je     26f682b
    0x26f67d6: mov    rdi,r13
    0x26f67d9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f67de: lea    rdi,[rsp+0x28]
    0x26f67e3: mov    rsi,rax
    0x26f67e6: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f67eb: test   al,al
    0x26f67ed: je     26f682b
    0x26f67ef: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f67f4: mov    rbx,rax
    0x26f67f7: mov    rax,QWORD PTR [rbx]
    0x26f67fa: mov    rbp,QWORD PTR [rax+0x68]
    0x26f67fe: mov    esi,DWORD PTR [rsp+0x28]
    0x26f6802: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f6806: lea    rdi,[rsp+0x30]
    0x26f680b: xor    ecx,ecx
    0x26f680d: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f6812: lea    rdx,[rsp+0x30]
    0x26f6817: xor    ecx,ecx
    0x26f6819: mov    rdi,rbx
    0x26f681c: mov    rsi,r13
    0x26f681f: call   rbp
    0x26f6821: lea    rdi,[rsp+0x30]
    0x26f6826: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f682b: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f6830: mov    rbx,rax
    0x26f6833: mov    rax,QWORD PTR [rbx]
    0x26f6836: mov    rbp,QWORD PTR [rax+0x68]
    0x26f683a: mov    esi,DWORD PTR [rsp+0x8]
    0x26f683e: mov    edx,DWORD PTR [rsp+0xc]
    0x26f6842: lea    rdi,[rsp+0x30]
    0x26f6847: xor    ecx,ecx
    0x26f6849: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f684e: lea    rdx,[rsp+0x30]
    0x26f6853: xor    ecx,ecx
    0x26f6855: mov    rdi,rbx
    0x26f6858: mov    rsi,r13
    0x26f685b: call   rbp
    0x26f685d: lea    rdi,[rsp+0x30]
    0x26f6862: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f6867: mov    rdi,r13
    0x26f686a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f686f: lea    rsi,[rsp+0x8]
    0x26f6874: mov    rdi,rax
    0x26f6877: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f687c: test   al,al
    0x26f687e: je     26f6888
    0x26f6880: mov    rdi,r13
    0x26f6883: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f6888: mov    esi,0x4
    0x26f688d: mov    rdi,r13
    0x26f6890: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f6895: mov    rdi,r14
    0x26f6898: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26f689d: mov    edi,eax
    0x26f689f: call   1e81280 <GameCore::AI::UnitProduction::DefaultUnitAi(GameCore::UnitTypes)@plt>
    0x26f68a4: mov    rdi,r14
    0x26f68a7: mov    esi,eax
    0x26f68a9: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f68ae: jmp    26f6908
    0x26f68b0: mov    rdi,r14
    0x26f68b3: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f68b8: test   r12b,r12b
    0x26f68bb: je     26f68fb
    0x26f68bd: test   eax,eax
    0x26f68bf: jne    26f68fb
    0x26f68c1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f68c6: mov    rbx,rax
    0x26f68c9: mov    rax,QWORD PTR [rbx]
    0x26f68cc: mov    rbp,QWORD PTR [rax+0x68]
    0x26f68d0: lea    rdi,[rsp+0x30]
    0x26f68d5: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x26f68da: lea    rdx,[rsp+0x30]
    0x26f68df: xor    ecx,ecx
    0x26f68e1: mov    rdi,rbx
    0x26f68e4: mov    rsi,r14
    0x26f68e7: call   rbp
    0x26f68e9: lea    rdi,[rsp+0x30]
    0x26f68ee: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f68f3: mov    rdi,r14
    0x26f68f6: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f68fb: mov    esi,0x4
    0x26f6900: mov    rdi,r14
    0x26f6903: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x26f6908: lea    rdi,[rsp+0x60]
    0x26f690d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6912: add    rsp,0x78
    0x26f6916: pop    rbx
    0x26f6917: pop    r12
    0x26f6919: pop    r13
    0x26f691b: pop    r14
    0x26f691d: pop    r15
    0x26f691f: pop    rbp
    0x26f6920: ret
    0x26f6921: jmp    26f692f
    0x26f6923: jmp    26f6954
    0x26f6925: jmp    26f692f
    0x26f6927: jmp    26f6954
    0x26f6929: jmp    26f692f
    0x26f692b: jmp    26f6954
    0x26f692d: jmp    26f6954
    0x26f692f: mov    rbx,rax
    0x26f6932: lea    rdi,[rsp+0x30]
    0x26f6937: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f693c: jmp    26f6957
    0x26f693e: jmp    26f6954
    0x26f6940: jmp    26f6954
    0x26f6942: jmp    26f6954
    0x26f6944: jmp    26f6954
    0x26f6946: jmp    26f6954
    0x26f6948: jmp    26f6954
    0x26f694a: jmp    26f6954
    0x26f694c: jmp    26f6954
    0x26f694e: jmp    26f6954
    0x26f6950: jmp    26f6954
    0x26f6952: jmp    26f6954
    0x26f6954: mov    rbx,rax
    0x26f6957: lea    rdi,[rsp+0x60]
    0x26f695c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6961: mov    rdi,rbx
    0x26f6964: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f6360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationPillageCityNode
// XP2 pending 0x26f6970
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationPillageCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f6970: push   rbp
    0x26f6971: push   r15
    0x26f6973: push   r14
    0x26f6975: push   r13
    0x26f6977: push   r12
    0x26f6979: push   rbx
    0x26f697a: sub    rsp,0x18
    0x26f697e: mov    r15,rdx
    0x26f6981: mov    r14,rsi
    0x26f6984: mov    rbx,rdi
    0x26f6987: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f698c: mov    bpl,0x1
    0x26f698f: mov    r13b,0x1
    0x26f6992: test   rax,rax
    0x26f6995: je     26f69a6
    0x26f6997: mov    rdi,rbx
    0x26f699a: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f699f: cmp    BYTE PTR [rax],0x0
    0x26f69a2: setne  r13b
    0x26f69a6: lea    r12,[rbx+0x10]
    0x26f69aa: mov    rdi,r12
    0x26f69ad: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69b2: test   rax,rax
    0x26f69b5: je     26f69c6
    0x26f69b7: mov    rdi,r12
    0x26f69ba: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69bf: cmp    BYTE PTR [rax],0x0
    0x26f69c2: setne  bpl
    0x26f69c6: add    rbx,0x20
    0x26f69ca: mov    rdi,rbx
    0x26f69cd: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69d2: test   rax,rax
    0x26f69d5: je     26f69ef
    0x26f69d7: mov    rdi,rbx
    0x26f69da: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69df: or     r13b,bpl
    0x26f69e2: jne    26f69ef
    0x26f69e4: mov    al,BYTE PTR [rax]
    0x26f69e6: mov    ebx,0x4
    0x26f69eb: test   al,al
    0x26f69ed: je     26f6a50
    0x26f69ef: mov    rdi,r15
    0x26f69f2: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f69f7: mov    rdi,rax
    0x26f69fa: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f69ff: mov    ebx,0x1
    0x26f6a04: test   al,al
    0x26f6a06: jne    26f6a50
    0x26f6a08: mov    rdi,rsp
    0x26f6a0b: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f6a10: mov    rdi,r14
    0x26f6a13: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f6a18: mov    rbx,rax
    0x26f6a1b: mov    rdi,r15
    0x26f6a1e: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f6a23: mov    rdx,rsp
    0x26f6a26: mov    rdi,rbx
    0x26f6a29: mov    esi,eax
    0x26f6a2b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f6a30: mov    r14,rsp
    0x26f6a33: mov    rdi,r14
    0x26f6a36: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f6a3b: xor    ecx,ecx
    0x26f6a3d: test   eax,eax
    0x26f6a3f: sete   cl
    0x26f6a42: lea    ebx,[rcx+rcx*1]
    0x26f6a45: add    ebx,0x1
    0x26f6a48: mov    rdi,r14
    0x26f6a4b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6a50: mov    eax,ebx
    0x26f6a52: add    rsp,0x18
    0x26f6a56: pop    rbx
    0x26f6a57: pop    r12
    0x26f6a59: pop    r13
    0x26f6a5b: pop    r14
    0x26f6a5d: pop    r15
    0x26f6a5f: pop    rbp
    0x26f6a60: ret
    0x26f6a61: mov    rbx,rax
    0x26f6a64: mov    rdi,rsp
    0x26f6a67: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6a6c: mov    rdi,rbx
    0x26f6a6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f6970";
}
// XP2 pending 0x26f6a80
const char * GameCore::AI::BehaviorTree::OperationPillageCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f6a80: mov    rdi,rcx
    0x26f6a83: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f6a80";
}
// XP2 pending 0x26f6a90
void GameCore::AI::BehaviorTree::OperationPillageCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f6a90: push   rbp
    0x26f6a91: push   r15
    0x26f6a93: push   r14
    0x26f6a95: push   r13
    0x26f6a97: push   r12
    0x26f6a99: push   rbx
    0x26f6a9a: sub    rsp,0x108
    0x26f6aa1: mov    rbx,rcx
    0x26f6aa4: mov    r14,rdi
    0x26f6aa7: mov    rdi,rsi
    0x26f6aaa: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f6aaf: mov    r12,rax
    0x26f6ab2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f6ab7: mov    QWORD PTR [rsp+0x58],rax
    0x26f6abc: mov    rdi,rbx
    0x26f6abf: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f6ac4: test   al,al
    0x26f6ac6: jne    26f7577
    0x26f6acc: mov    rbp,QWORD PTR [rsp+0x58]
    0x26f6ad1: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6ad5: mov    r15,QWORD PTR [rax+0x78]
    0x26f6ad9: mov    rdi,r12
    0x26f6adc: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f6ae1: mov    rdi,rbp
    0x26f6ae4: mov    rsi,rax
    0x26f6ae7: call   r15
    0x26f6aea: test   rax,rax
    0x26f6aed: je     26f6b19
    0x26f6aef: mov    rcx,QWORD PTR [rax]
    0x26f6af2: mov    rdi,rax
    0x26f6af5: call   QWORD PTR [rcx+0x38]
    0x26f6af8: lea    rbp,[rsp+0x90]
    0x26f6b00: mov    rdi,rbp
    0x26f6b03: mov    rsi,rax
    0x26f6b06: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f6b0b: mov    rdi,rbp
    0x26f6b0e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f6b13: mov    DWORD PTR [rsp+0x2c],eax
    0x26f6b17: jmp    26f6b21
    0x26f6b19: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x26f6b21: mov    rdi,r14
    0x26f6b24: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b29: mov    BYTE PTR [rsp+0x7],0x1
    0x26f6b2e: mov    BYTE PTR [rsp+0x6],0x1
    0x26f6b33: test   rax,rax
    0x26f6b36: je     26f6b48
    0x26f6b38: mov    rdi,r14
    0x26f6b3b: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b40: cmp    BYTE PTR [rax],0x0
    0x26f6b43: setne  BYTE PTR [rsp+0x6]
    0x26f6b48: lea    rbp,[r14+0x10]
    0x26f6b4c: mov    rdi,rbp
    0x26f6b4f: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b54: test   rax,rax
    0x26f6b57: je     26f6b69
    0x26f6b59: mov    rdi,rbp
    0x26f6b5c: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b61: cmp    BYTE PTR [rax],0x0
    0x26f6b64: setne  BYTE PTR [rsp+0x7]
    0x26f6b69: add    r14,0x20
    0x26f6b6d: mov    rdi,r14
    0x26f6b70: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b75: test   rax,rax
    0x26f6b78: je     26f6b8c
    0x26f6b7a: mov    rdi,r14
    0x26f6b7d: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b82: cmp    BYTE PTR [rax],0x0
    0x26f6b85: setne  BYTE PTR [rsp+0x5]
    0x26f6b8a: jmp    26f6b91
    0x26f6b8c: mov    BYTE PTR [rsp+0x5],0x1
    0x26f6b91: mov    r14d,DWORD PTR [rsp+0x2c]
    0x26f6b96: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f6b9b: mov    rcx,QWORD PTR [rax]
    0x26f6b9e: mov    esi,0x52137a3f
    0x26f6ba3: mov    rdi,rax
    0x26f6ba6: call   QWORD PTR [rcx+0x48]
    0x26f6ba9: mov    QWORD PTR [rsp+0x50],rax
    0x26f6bae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f6bb3: mov    rdi,rax
    0x26f6bb6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f6bbb: mov    DWORD PTR [rsp+0x6c],eax
    0x26f6bbf: mov    rdi,rbx
    0x26f6bc2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f6bc7: mov    rbp,rax
    0x26f6bca: mov    rdi,rbp
    0x26f6bcd: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x26f6bd2: mov    rdi,rbp
    0x26f6bd5: mov    rbp,rax
    0x26f6bd8: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x26f6bdd: mov    QWORD PTR [rsp+0xb8],rax
    0x26f6be5: cmp    rbp,rax
    0x26f6be8: je     26f7577
    0x26f6bee: mov    QWORD PTR [rsp+0x80],r12
    0x26f6bf6: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f6bfe: xchg   ax,ax
    0x26f6c00: cmp    BYTE PTR [rsp+0x7],0x0
    0x26f6c05: je     26f6c15
    0x26f6c07: mov    eax,DWORD PTR [rbp+0x0]
    0x26f6c0a: mov    rcx,QWORD PTR [rip+0x140fd97]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x26f6c11: cmp    eax,DWORD PTR [rcx]
    0x26f6c13: je     26f6c47
    0x26f6c15: cmp    BYTE PTR [rsp+0x6],0x0
    0x26f6c1a: je     26f6c2a
    0x26f6c1c: mov    eax,DWORD PTR [rbp+0x0]
    0x26f6c1f: mov    rcx,QWORD PTR [rip+0x1414142]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x26f6c26: cmp    eax,DWORD PTR [rcx]
    0x26f6c28: je     26f6c47
    0x26f6c2a: cmp    BYTE PTR [rsp+0x5],0x0
    0x26f6c2f: je     26f7565
    0x26f6c35: mov    eax,DWORD PTR [rbp+0x0]
    0x26f6c38: mov    rcx,QWORD PTR [rip+0x1416a99]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f6c3f: cmp    eax,DWORD PTR [rcx]
    0x26f6c41: jne    26f7565
    0x26f6c47: lea    rdi,[rsp+0x48]
    0x26f6c4c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f6c51: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f6c56: mov    rax,QWORD PTR [rdi]
    0x26f6c59: mov    QWORD PTR [rsp+0x38],rbp
    0x26f6c5e: lea    rsi,[rbp+0x4]
    0x26f6c62: mov    QWORD PTR [rsp+0x30],rsi
    0x26f6c67: call   QWORD PTR [rax+0x78]
    0x26f6c6a: mov    rbp,rax
    0x26f6c6d: mov    rdi,rbp
    0x26f6c70: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26f6c75: mov    r15d,eax
    0x26f6c78: cmp    r14d,0xffffffff
    0x26f6c7c: je     26f6cac
    0x26f6c7e: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6c82: mov    rdi,rbp
    0x26f6c85: call   QWORD PTR [rax+0x38]
    0x26f6c88: lea    r13,[rsp+0x90]
    0x26f6c90: mov    rdi,r13
    0x26f6c93: mov    rsi,rax
    0x26f6c96: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f6c9b: mov    rdi,r13
    0x26f6c9e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f6ca3: cmp    eax,r14d
    0x26f6ca6: jne    26f7560
    0x26f6cac: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6cb1: mov    eax,DWORD PTR [rax]
    0x26f6cb3: mov    rcx,QWORD PTR [rip+0x140fcee]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x26f6cba: cmp    eax,DWORD PTR [rcx]
    0x26f6cbc: jne    26f6cce
    0x26f6cbe: mov    rdi,rbp
    0x26f6cc1: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x26f6cc6: test   al,al
    0x26f6cc8: jne    26f7560
    0x26f6cce: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6cd3: mov    eax,DWORD PTR [rax]
    0x26f6cd5: mov    rcx,QWORD PTR [rip+0x141408c]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x26f6cdc: cmp    eax,DWORD PTR [rcx]
    0x26f6cde: jne    26f6d2f
    0x26f6ce0: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6ce4: mov    rdi,rbp
    0x26f6ce7: call   QWORD PTR [rax+0x38]
    0x26f6cea: mov    rdi,rax
    0x26f6ced: call   1e961e0 <GameCore::Map::Plot::CityAttributes::IsDistrictComplete() const@plt>
    0x26f6cf2: test   al,al
    0x26f6cf4: je     26f7560
    0x26f6cfa: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6cfe: mov    rdi,rbp
    0x26f6d01: call   QWORD PTR [rax+0x38]
    0x26f6d04: mov    rdi,rax
    0x26f6d07: call   1f1f810 <GameCore::Map::Plot::CityAttributes::IsDistrictPillaged() const@plt>
    0x26f6d0c: test   al,al
    0x26f6d0e: jne    26f7560
    0x26f6d14: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6d18: mov    rdi,rbp
    0x26f6d1b: call   QWORD PTR [rax+0x38]
    0x26f6d1e: mov    rdi,rax
    0x26f6d21: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x26f6d26: cmp    eax,0xffffffff
    0x26f6d29: jne    26f7560
    0x26f6d2f: mov    rdi,r12
    0x26f6d32: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f6d37: mov    rbp,rax
    0x26f6d3a: mov    rdi,r12
    0x26f6d3d: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f6d42: mov    QWORD PTR [rsp+0x60],rax
    0x26f6d47: cmp    rbp,rax
    0x26f6d4a: je     26f7310
    0x26f6d50: xor    r15b,0x1
    0x26f6d54: xor    eax,eax
    0x26f6d56: mov    QWORD PTR [rsp+0x88],rax
    0x26f6d5e: xor    eax,eax
    0x26f6d60: mov    QWORD PTR [rsp+0x8],rax
    0x26f6d65: xor    eax,eax
    0x26f6d67: mov    QWORD PTR [rsp+0x78],rax
    0x26f6d6c: nop    DWORD PTR [rax+0x0]
    0x26f6d70: mov    rdi,rbp
    0x26f6d73: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f6d78: mov    r14,rax
    0x26f6d7b: mov    rdi,rbp
    0x26f6d7e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f6d83: mov    r12,rax
    0x26f6d86: cmp    r14,r12
    0x26f6d89: je     26f713d
    0x26f6d8f: nop
    0x26f6d90: mov    rdi,rbx
    0x26f6d93: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f6d98: mov    esi,DWORD PTR [r14]
    0x26f6d9b: mov    rdi,rax
    0x26f6d9e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f6da3: mov    r13,rax
    0x26f6da6: test   r13,r13
    0x26f6da9: je     26f7130
    0x26f6daf: mov    rdi,r13
    0x26f6db2: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f6db7: cmp    eax,0x2
    0x26f6dba: setne  al
    0x26f6dbd: or     al,r15b
    0x26f6dc0: cmp    al,0x1
    0x26f6dc2: jne    26f7130
    0x26f6dc8: mov    rdi,r13
    0x26f6dcb: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f6dd0: test   eax,eax
    0x26f6dd2: jg     26f7130
    0x26f6dd8: mov    rdi,r13
    0x26f6ddb: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f6de0: mov    rdi,rax
    0x26f6de3: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26f6de8: cmp    eax,0x1
    0x26f6deb: ja     26f7130
    0x26f6df1: mov    rdi,r13
    0x26f6df4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f6df9: test   al,al
    0x26f6dfb: jne    26f7130
    0x26f6e01: mov    QWORD PTR [rsp+0x20],rbp
    0x26f6e06: lea    rbp,[rsp+0xc8]
    0x26f6e0e: mov    rdi,rbp
    0x26f6e11: mov    rsi,r13
    0x26f6e14: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f6e19: xor    esi,esi
    0x26f6e1b: lea    rbx,[rsp+0x90]
    0x26f6e23: mov    rdi,rbx
    0x26f6e26: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f6e2b: mov    rdi,rbp
    0x26f6e2e: mov    rsi,rbx
    0x26f6e31: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f6e36: test   al,al
    0x26f6e38: je     26f6e5b
    0x26f6e3a: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6e3f: mov    eax,DWORD PTR [rax]
    0x26f6e41: mov    rcx,QWORD PTR [rip+0x1416890]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f6e48: cmp    eax,DWORD PTR [rcx]
    0x26f6e4a: jne    26f6e6d
    0x26f6e4c: mov    rbx,QWORD PTR [rsp+0xb0]
    0x26f6e54: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f6e59: jmp    26f6e92
    0x26f6e5b: mov    rbx,QWORD PTR [rsp+0xb0]
    0x26f6e63: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f6e68: jmp    26f7130
    0x26f6e6d: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f6e72: mov    rdi,rax
    0x26f6e75: mov    rsi,r13
    0x26f6e78: call   1f3bde0 <GameCore::Rules::Combat::Instance::CanPillage(GameCore::Unit::Instance const*)@plt>
    0x26f6e7d: test   al,al
    0x26f6e7f: mov    rbx,QWORD PTR [rsp+0xb0]
    0x26f6e87: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f6e8c: je     26f7130
    0x26f6e92: mov    rdi,r13
    0x26f6e95: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6e9a: mov    rdi,rax
    0x26f6e9d: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f6ea2: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f6ea7: test   al,al
    0x26f6ea9: jne    26f7130
    0x26f6eaf: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x26f6eb4: mov    QWORD PTR [rsp+0x18],rax
    0x26f6eb9: mov    rcx,QWORD PTR [rax]
    0x26f6ebc: mov    rax,QWORD PTR [rcx+0x50]
    0x26f6ec0: mov    QWORD PTR [rsp+0x10],rax
    0x26f6ec5: lea    rax,[rsp+0x90]
    0x26f6ecd: mov    rdi,rax
    0x26f6ed0: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f6ed5: xor    ecx,ecx
    0x26f6ed7: xor    r8d,r8d
    0x26f6eda: xor    r9d,r9d
    0x26f6edd: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f6ee2: mov    rsi,r13
    0x26f6ee5: lea    rdx,[rsp+0x90]
    0x26f6eed: call   QWORD PTR [rsp+0x10]
    0x26f6ef1: lea    rdi,[rsp+0x90]
    0x26f6ef9: mov    BYTE PTR [rsp+0x10],al
    0x26f6efd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f6f02: cmp    BYTE PTR [rsp+0x10],0x0
    0x26f6f07: je     26f7130
    0x26f6f0d: mov    rdi,r13
    0x26f6f10: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f6f15: lea    rdi,[rsp+0x40]
    0x26f6f1a: mov    rsi,rax
    0x26f6f1d: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f6f22: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f6f27: mov    rdi,rax
    0x26f6f2a: mov    rsi,r13
    0x26f6f2d: call   1f98b90 <GameCore::Rules::Combat::Instance::GetMinimumCoastalRaidMovement(GameCore::Unit::Instance const*)@plt>
    0x26f6f32: mov    rdi,r13
    0x26f6f35: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f6f3a: test   eax,eax
    0x26f6f3c: je     26f6f48
    0x26f6f3e: mov    DWORD PTR [rsp+0x18],0x0
    0x26f6f46: jmp    26f6f5c
    0x26f6f48: mov    rdi,r13
    0x26f6f4b: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x26f6f50: mov    rdi,rax
    0x26f6f53: call   1ecf330 <GameCore::Unit::CombatModifiers::CanConductRaid() const@plt>
    0x26f6f58: mov    DWORD PTR [rsp+0x18],eax
    0x26f6f5c: mov    rdi,r13
    0x26f6f5f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6f64: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f6f69: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f6f6e: mov    QWORD PTR [rsp+0x70],rax
    0x26f6f73: mov    rdx,rax
    0x26f6f76: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f6f7b: mov    DWORD PTR [rsp+0x10],eax
    0x26f6f7f: lea    rdi,[rsp+0x40]
    0x26f6f84: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26f6f89: add    eax,eax
    0x26f6f8b: cmp    DWORD PTR [rsp+0x10],eax
    0x26f6f8f: jl     26f6fa7
    0x26f6f91: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6f96: mov    eax,DWORD PTR [rax]
    0x26f6f98: mov    rcx,QWORD PTR [rip+0x1416739]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f6f9f: cmp    eax,DWORD PTR [rcx]
    0x26f6fa1: jne    26f7130
    0x26f6fa7: lea    rdi,[rsp+0x90]
    0x26f6faf: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f6fb4: mov    rdi,r13
    0x26f6fb7: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f6fbc: test   rax,rax
    0x26f6fbf: je     26f70a9
    0x26f6fc5: movzx  eax,BYTE PTR [rsp+0x18]
    0x26f6fca: mov    DWORD PTR [rsp+0x10],eax
    0x26f6fce: mov    rdi,r13
    0x26f6fd1: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f6fd6: mov    edx,0x2
    0x26f6fdb: mov    ecx,0x1
    0x26f6fe0: mov    rdi,rax
    0x26f6fe3: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f6fe8: mov    r8d,DWORD PTR [rsp+0x10]
    0x26f6fed: lea    r9,[rsp+0x90]
    0x26f6ff5: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f6ffa: test   al,al
    0x26f6ffc: je     26f70a9
    0x26f7002: mov    rdi,r13
    0x26f7005: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f700a: mov    QWORD PTR [rsp+0xf0],0x0
    0x26f7016: xor    edx,edx
    0x26f7018: xor    ecx,ecx
    0x26f701a: mov    r8d,0x7fffffff
    0x26f7020: mov    rdi,rax
    0x26f7023: lea    rsi,[rsp+0x90]
    0x26f702b: lea    rbp,[rsp+0xd0]
    0x26f7033: mov    r9,rbp
    0x26f7036: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x26f703b: mov    rdi,rbp
    0x26f703e: mov    ebp,eax
    0x26f7040: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26f7045: test   ebp,ebp
    0x26f7047: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f704c: je     26f70a9
    0x26f704e: lea    rdi,[rsp+0x48]
    0x26f7053: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f7058: test   al,al
    0x26f705a: je     26f7080
    0x26f705c: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f7061: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f7066: lea    rdx,[rsp+0x90]
    0x26f706e: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f7073: cmp    eax,DWORD PTR [rsp+0x88]
    0x26f707a: jge    26f7130
    0x26f7080: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f7085: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f708a: lea    rdx,[rsp+0x90]
    0x26f7092: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f7097: mov    QWORD PTR [rsp+0x88],rax
    0x26f709f: mov    rax,QWORD PTR [rsp+0x90]
    0x26f70a7: jmp    26f710e
    0x26f70a9: mov    rax,QWORD PTR [rsp+0x38]
    0x26f70ae: mov    eax,DWORD PTR [rax]
    0x26f70b0: mov    rcx,QWORD PTR [rip+0x1416621]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f70b7: cmp    eax,DWORD PTR [rcx]
    0x26f70b9: jne    26f7130
    0x26f70bb: lea    rdi,[rsp+0x48]
    0x26f70c0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f70c5: test   al,al
    0x26f70c7: je     26f70e6
    0x26f70c9: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f70ce: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f70d3: mov    rdx,QWORD PTR [rsp+0x30]
    0x26f70d8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f70dd: cmp    eax,DWORD PTR [rsp+0x88]
    0x26f70e4: jge    26f7130
    0x26f70e6: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f70eb: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f70f0: mov    rbp,QWORD PTR [rsp+0x30]
    0x26f70f5: mov    rdx,rbp
    0x26f70f8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f70fd: mov    QWORD PTR [rsp+0x88],rax
    0x26f7105: mov    rax,QWORD PTR [rbp+0x0]
    0x26f7109: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f710e: mov    QWORD PTR [rsp+0x48],rax
    0x26f7113: mov    eax,DWORD PTR [rsp+0x18]
    0x26f7117: mov    QWORD PTR [rsp+0x78],rax
    0x26f711c: mov    QWORD PTR [rsp+0x8],r13
    0x26f7121: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7130: add    r14,0x4
    0x26f7134: cmp    r12,r14
    0x26f7137: jne    26f6d90
    0x26f713d: add    rbp,0x118
    0x26f7144: cmp    rbp,QWORD PTR [rsp+0x60]
    0x26f7149: jne    26f6d70
    0x26f714f: lea    rdi,[rsp+0x48]
    0x26f7154: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f7159: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f715f: mov    r12,QWORD PTR [rsp+0x80]
    0x26f7167: mov    r14d,DWORD PTR [rsp+0x2c]
    0x26f716c: je     26f7560
    0x26f7172: test   al,al
    0x26f7174: je     26f7560
    0x26f717a: mov    esi,0x1
    0x26f717f: mov    r12,QWORD PTR [rsp+0x8]
    0x26f7184: mov    rdi,r12
    0x26f7187: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f718c: mov    rdi,r12
    0x26f718f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7194: lea    rdi,[rsp+0x40]
    0x26f7199: mov    rsi,rax
    0x26f719c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f71a1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f71a6: mov    rbp,rax
    0x26f71a9: mov    rax,QWORD PTR [rbp+0x0]
    0x26f71ad: mov    r14,QWORD PTR [rax+0x68]
    0x26f71b1: mov    esi,DWORD PTR [rsp+0x48]
    0x26f71b5: mov    edx,DWORD PTR [rsp+0x4c]
    0x26f71b9: xor    ecx,ecx
    0x26f71bb: lea    r15,[rsp+0x90]
    0x26f71c3: mov    rdi,r15
    0x26f71c6: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f71cb: xor    ecx,ecx
    0x26f71cd: mov    rdi,rbp
    0x26f71d0: mov    rsi,r12
    0x26f71d3: mov    rdx,r15
    0x26f71d6: call   r14
    0x26f71d9: mov    rdi,r15
    0x26f71dc: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f71e1: test   BYTE PTR [rsp+0x78],0x1
    0x26f71e6: jne    26f731f
    0x26f71ec: mov    rdi,r12
    0x26f71ef: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f71f4: mov    rdi,rax
    0x26f71f7: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f71fc: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f7201: test   al,al
    0x26f7203: je     26f7442
    0x26f7209: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f720e: mov    rbp,rax
    0x26f7211: mov    rax,QWORD PTR [rbp+0x0]
    0x26f7215: mov    r14,QWORD PTR [rax+0x68]
    0x26f7219: mov    rdi,r15
    0x26f721c: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f7221: xor    ecx,ecx
    0x26f7223: mov    rdi,rbp
    0x26f7226: mov    rsi,r12
    0x26f7229: mov    rdx,r15
    0x26f722c: call   r14
    0x26f722f: mov    rdi,r15
    0x26f7232: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f7237: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f723d: je     26f7442
    0x26f7243: mov    r14,QWORD PTR [rsp+0x50]
    0x26f7248: mov    rax,QWORD PTR [r14]
    0x26f724b: mov    rax,QWORD PTR [rax+0x10]
    0x26f724f: mov    QWORD PTR [rsp+0x20],rax
    0x26f7254: mov    rdi,rbx
    0x26f7257: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f725c: mov    DWORD PTR [rsp+0x60],eax
    0x26f7260: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f7268: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f726d: mov    rdi,rax
    0x26f7270: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f7275: mov    QWORD PTR [rsp+0x18],rax
    0x26f727a: mov    rdi,r12
    0x26f727d: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f7282: mov    rdi,rax
    0x26f7285: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f728a: mov    r15,rax
    0x26f728d: mov    eax,DWORD PTR [rsp+0x40]
    0x26f7291: mov    QWORD PTR [rsp+0x10],rax
    0x26f7296: mov    eax,DWORD PTR [rsp+0x44]
    0x26f729a: mov    QWORD PTR [rsp+0x70],rax
    0x26f729f: mov    rax,QWORD PTR [rsp+0x38]
    0x26f72a4: mov    ecx,DWORD PTR [rax+0x4]
    0x26f72a7: mov    QWORD PTR [rsp+0x78],rcx
    0x26f72ac: mov    r13d,DWORD PTR [rax+0x8]
    0x26f72b0: mov    rdi,r12
    0x26f72b3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f72b8: mov    r12d,DWORD PTR [rax]
    0x26f72bb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f72c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f72c5: mov    ebp,DWORD PTR [rax+0x4]
    0x26f72c8: mov    eax,0x0
    0x26f72cd: mov    rdi,r14
    0x26f72d0: lea    rsi,[rip+0x80f2e2]        # 2f065b9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4d9>
    0x26f72d7: mov    edx,DWORD PTR [rsp+0x6c]
    0x26f72db: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f72df: mov    r8,QWORD PTR [rsp+0x18]
    0x26f72e4: mov    r9,r15
    0x26f72e7: push   rbp
    0x26f72e8: push   r12
    0x26f72ea: mov    r12,QWORD PTR [rsp+0x18]
    0x26f72ef: push   r13
    0x26f72f1: push   QWORD PTR [rsp+0x90]
    0x26f72f8: push   QWORD PTR [rsp+0x90]
    0x26f72ff: push   QWORD PTR [rsp+0x38]
    0x26f7303: call   QWORD PTR [rsp+0x50]
    0x26f7307: add    rsp,0x30
    0x26f730b: jmp    26f7442
    0x26f7310: lea    rdi,[rsp+0x48]
    0x26f7315: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f731a: jmp    26f7560
    0x26f731f: mov    rdi,r15
    0x26f7322: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f7327: lea    rdi,[rsp+0xc0]
    0x26f732f: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f7334: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f7339: lea    rdi,[rsp+0xc0]
    0x26f7341: lea    rsi,[rsp+0x90]
    0x26f7349: call   1ecf700 <GameCore::Unit::Operations::CoastalRaid::MakeRequest(GameCore::PlotCoord, GameCore::Unit::Operations::Request*)@plt>
    0x26f734e: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f7353: mov    rbp,QWORD PTR [rax]
    0x26f7356: xor    ecx,ecx
    0x26f7358: mov    rdi,rax
    0x26f735b: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f7360: lea    rdx,[rsp+0x90]
    0x26f7368: call   QWORD PTR [rbp+0x68]
    0x26f736b: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f7371: je     26f7430
    0x26f7377: mov    rax,QWORD PTR [rsp+0x50]
    0x26f737c: mov    rax,QWORD PTR [rax]
    0x26f737f: mov    rax,QWORD PTR [rax+0x10]
    0x26f7383: mov    QWORD PTR [rsp+0x20],rax
    0x26f7388: mov    rdi,rbx
    0x26f738b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f7390: mov    DWORD PTR [rsp+0x60],eax
    0x26f7394: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f739c: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f73a1: mov    rdi,rax
    0x26f73a4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f73a9: mov    QWORD PTR [rsp+0x10],rax
    0x26f73ae: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f73b3: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f73b8: mov    rdi,rax
    0x26f73bb: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f73c0: mov    rbp,rax
    0x26f73c3: mov    eax,DWORD PTR [rsp+0x40]
    0x26f73c7: mov    QWORD PTR [rsp+0x18],rax
    0x26f73cc: mov    r12d,DWORD PTR [rsp+0x44]
    0x26f73d1: mov    rax,QWORD PTR [rsp+0x38]
    0x26f73d6: mov    r14d,DWORD PTR [rax+0x4]
    0x26f73da: mov    r13d,DWORD PTR [rax+0x8]
    0x26f73de: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f73e3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f73e8: mov    r15d,DWORD PTR [rax]
    0x26f73eb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f73f0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f73f5: mov    r10d,DWORD PTR [rax+0x4]
    0x26f73f9: mov    eax,0x0
    0x26f73fe: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7403: lea    rsi,[rip+0x80f1af]        # 2f065b9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4d9>
    0x26f740a: mov    edx,DWORD PTR [rsp+0x6c]
    0x26f740e: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f7412: mov    r8,QWORD PTR [rsp+0x10]
    0x26f7417: mov    r9,rbp
    0x26f741a: push   r10
    0x26f741c: push   r15
    0x26f741e: push   r13
    0x26f7420: push   r14
    0x26f7422: push   r12
    0x26f7424: push   QWORD PTR [rsp+0x40]
    0x26f7428: call   QWORD PTR [rsp+0x50]
    0x26f742c: add    rsp,0x30
    0x26f7430: lea    rdi,[rsp+0x90]
    0x26f7438: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f743d: mov    r12,QWORD PTR [rsp+0x8]
    0x26f7442: mov    rdi,r12
    0x26f7445: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f744a: mov    rdi,rax
    0x26f744d: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f7452: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f7457: test   al,al
    0x26f7459: je     26f7463
    0x26f745b: mov    rdi,r12
    0x26f745e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f7463: mov    rdi,r12
    0x26f7466: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f746b: lea    rdi,[rsp+0x40]
    0x26f7470: mov    rsi,rax
    0x26f7473: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f7478: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f747e: je     26f7547
    0x26f7484: test   al,al
    0x26f7486: je     26f7547
    0x26f748c: mov    r14,QWORD PTR [rsp+0x50]
    0x26f7491: mov    rax,QWORD PTR [r14]
    0x26f7494: mov    rax,QWORD PTR [rax+0x10]
    0x26f7498: mov    QWORD PTR [rsp+0x20],rax
    0x26f749d: mov    rdi,rbx
    0x26f74a0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f74a5: mov    DWORD PTR [rsp+0x60],eax
    0x26f74a9: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f74b1: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f74b6: mov    rdi,rax
    0x26f74b9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f74be: mov    QWORD PTR [rsp+0x10],rax
    0x26f74c3: mov    rdi,r12
    0x26f74c6: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f74cb: mov    rdi,rax
    0x26f74ce: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f74d3: mov    r15,rax
    0x26f74d6: mov    eax,DWORD PTR [rsp+0x40]
    0x26f74da: mov    QWORD PTR [rsp+0x30],rax
    0x26f74df: mov    eax,DWORD PTR [rsp+0x44]
    0x26f74e3: mov    QWORD PTR [rsp+0x18],rax
    0x26f74e8: mov    rax,QWORD PTR [rsp+0x38]
    0x26f74ed: mov    ecx,DWORD PTR [rax+0x4]
    0x26f74f0: mov    QWORD PTR [rsp+0x8],rcx
    0x26f74f5: mov    r13d,DWORD PTR [rax+0x8]
    0x26f74f9: mov    rdi,r12
    0x26f74fc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7501: mov    rdi,r12
    0x26f7504: mov    r12d,DWORD PTR [rax]
    0x26f7507: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f750c: mov    ebp,DWORD PTR [rax+0x4]
    0x26f750f: mov    eax,0x0
    0x26f7514: mov    rdi,r14
    0x26f7517: lea    rsi,[rip+0x80f09b]        # 2f065b9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4d9>
    0x26f751e: mov    edx,DWORD PTR [rsp+0x6c]
    0x26f7522: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f7526: mov    r8,QWORD PTR [rsp+0x10]
    0x26f752b: mov    r9,r15
    0x26f752e: push   rbp
    0x26f752f: push   r12
    0x26f7531: push   r13
    0x26f7533: push   QWORD PTR [rsp+0x20]
    0x26f7537: push   QWORD PTR [rsp+0x38]
    0x26f753b: push   QWORD PTR [rsp+0x58]
    0x26f753f: call   QWORD PTR [rsp+0x50]
    0x26f7543: add    rsp,0x30
    0x26f7547: mov    r12,QWORD PTR [rsp+0x80]
    0x26f754f: mov    r14d,DWORD PTR [rsp+0x2c]
    0x26f7554: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7560: mov    rbp,QWORD PTR [rsp+0x38]
    0x26f7565: add    rbp,0x28
    0x26f7569: cmp    rbp,QWORD PTR [rsp+0xb8]
    0x26f7571: jne    26f6c00
    0x26f7577: add    rsp,0x108
    0x26f757e: pop    rbx
    0x26f757f: pop    r12
    0x26f7581: pop    r13
    0x26f7583: pop    r14
    0x26f7585: pop    r15
    0x26f7587: pop    rbp
    0x26f7588: ret
    0x26f7589: mov    rbx,rax
    0x26f758c: jmp    26f75ad
    0x26f758e: mov    rbx,rax
    0x26f7591: lea    rdi,[rsp+0xd0]
    0x26f7599: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26f759e: jmp    26f75ba
    0x26f75a0: mov    rbx,rax
    0x26f75a3: jmp    26f75ad
    0x26f75a5: mov    rbx,rax
    0x26f75a8: jmp    26f75ad
    0x26f75aa: mov    rbx,rax
    0x26f75ad: lea    rdi,[rsp+0x90]
    0x26f75b5: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f75ba: mov    rdi,rbx
    0x26f75bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f6a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationSiegeCityNode
// XP2 pending 0x26f75d0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationSiegeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f75d0: push   rbp
    0x26f75d1: push   r15
    0x26f75d3: push   r14
    0x26f75d5: push   rbx
    0x26f75d6: sub    rsp,0x18
    0x26f75da: mov    r15,rdx
    0x26f75dd: mov    r14,rsi
    0x26f75e0: mov    rdi,r15
    0x26f75e3: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f75e8: mov    rbx,rax
    0x26f75eb: mov    rdi,rbx
    0x26f75ee: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f75f3: mov    ebp,0x1
    0x26f75f8: test   al,al
    0x26f75fa: jne    26f7658
    0x26f75fc: mov    rdi,rbx
    0x26f75ff: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f7604: cmp    eax,0xffffffff
    0x26f7607: je     26f7653
    0x26f7609: mov    rdi,rsp
    0x26f760c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f7611: mov    rdi,r14
    0x26f7614: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f7619: mov    rbp,rax
    0x26f761c: mov    rdi,r15
    0x26f761f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f7624: mov    rdx,rsp
    0x26f7627: mov    rdi,rbp
    0x26f762a: mov    esi,eax
    0x26f762c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f7631: mov    rbx,rsp
    0x26f7634: mov    rdi,rbx
    0x26f7637: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f763c: xor    ecx,ecx
    0x26f763e: test   eax,eax
    0x26f7640: sete   cl
    0x26f7643: lea    ebp,[rcx+rcx*1]
    0x26f7646: add    ebp,0x1
    0x26f7649: mov    rdi,rbx
    0x26f764c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f7651: jmp    26f7658
    0x26f7653: mov    ebp,0x4
    0x26f7658: mov    eax,ebp
    0x26f765a: add    rsp,0x18
    0x26f765e: pop    rbx
    0x26f765f: pop    r14
    0x26f7661: pop    r15
    0x26f7663: pop    rbp
    0x26f7664: ret
    0x26f7665: mov    rbx,rax
    0x26f7668: mov    rdi,rsp
    0x26f766b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f7670: mov    rdi,rbx
    0x26f7673: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f75d0";
}
// XP2 pending 0x26f7680
const char * GameCore::AI::BehaviorTree::OperationSiegeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f7680: mov    rdi,rcx
    0x26f7683: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f7680";
}
// XP2 pending 0x26f7690
void GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f7690: push   rbp
    0x26f7691: push   r15
    0x26f7693: push   r14
    0x26f7695: push   r13
    0x26f7697: push   r12
    0x26f7699: push   rbx
    0x26f769a: sub    rsp,0x308
    0x26f76a1: mov    r12,rcx
    0x26f76a4: mov    rbp,rsi
    0x26f76a7: mov    rdi,rbp
    0x26f76aa: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f76af: mov    rbx,rax
    0x26f76b2: mov    rdi,rbx
    0x26f76b5: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f76ba: mov    QWORD PTR [rsp+0x38],rax
    0x26f76bf: mov    QWORD PTR [rsp+0x40],rbx
    0x26f76c4: mov    rdi,rbx
    0x26f76c7: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f76cc: mov    r14d,eax
    0x26f76cf: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f76d4: mov    rcx,QWORD PTR [rax]
    0x26f76d7: mov    esi,0x52137a3f
    0x26f76dc: mov    rdi,rax
    0x26f76df: call   QWORD PTR [rcx+0x48]
    0x26f76e2: mov    QWORD PTR [rsp+0x8],rax
    0x26f76e7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f76ec: mov    rdi,rax
    0x26f76ef: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f76f4: mov    DWORD PTR [rsp+0x2c],eax
    0x26f76f8: lea    rdi,[rsp+0x98]
    0x26f7700: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f7705: mov    rdi,r12
    0x26f7708: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f770d: mov    rbx,rax
    0x26f7710: mov    rdi,rbp
    0x26f7713: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f7718: lea    rdx,[rsp+0x98]
    0x26f7720: mov    rdi,rbx
    0x26f7723: mov    esi,eax
    0x26f7725: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f772a: mov    rdi,r12
    0x26f772d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f7732: mov    QWORD PTR [rsp+0x50],rax
    0x26f7737: cmp    r14d,0xffffffff
    0x26f773b: mov    QWORD PTR [rsp+0x48],r12
    0x26f7740: je     26f77b2
    0x26f7742: mov    edi,r14d
    0x26f7745: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26f774a: mov    rbx,rax
    0x26f774d: mov    rdi,rbx
    0x26f7750: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x26f7755: test   al,al
    0x26f7757: je     26f77bd
    0x26f7759: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f775e: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x26f7763: mov    rbx,rax
    0x26f7766: test   rbx,rbx
    0x26f7769: je     26f77b2
    0x26f776b: mov    rdi,rbx
    0x26f776e: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x26f7773: test   al,al
    0x26f7775: je     26f77b2
    0x26f7777: mov    rdi,rbx
    0x26f777a: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x26f777f: mov    rbp,rax
    0x26f7782: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x26f7787: mov    rbx,rax
    0x26f778a: mov    rdi,rbp
    0x26f778d: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26f7792: mov    rdi,rbx
    0x26f7795: mov    rsi,rax
    0x26f7798: call   1fa18b0 <GameCore::FreeCities::Manager::GetFreeCityAt(GameCore::PlotCoord const&) const@plt>
    0x26f779d: test   rax,rax
    0x26f77a0: je     26f77b2
    0x26f77a2: mov    rdi,rax
    0x26f77a5: call   1fb8ce8 <GameCore::FreeCities::Instance::GetUrbanDefenses() const@plt>
    0x26f77aa: test   eax,eax
    0x26f77ac: setg   r15b
    0x26f77b0: jmp    26f7819
    0x26f77b2: xor    r12d,r12d
    0x26f77b5: xor    r14d,r14d
    0x26f77b8: xor    r15d,r15d
    0x26f77bb: jmp    26f781f
    0x26f77bd: mov    rdi,rbx
    0x26f77c0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26f77c5: mov    rdi,rax
    0x26f77c8: call   1e1c480 <GameCore::Player::Cities::GetCityUrbanDefenses() const@plt>
    0x26f77cd: test   eax,eax
    0x26f77cf: setg   r15b
    0x26f77d3: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f77d8: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x26f77dd: mov    rbx,rax
    0x26f77e0: test   rbx,rbx
    0x26f77e3: je     26f7819
    0x26f77e5: mov    rdi,rbx
    0x26f77e8: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x26f77ed: test   al,al
    0x26f77ef: je     26f7819
    0x26f77f1: mov    rdi,rbx
    0x26f77f4: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x26f77f9: mov    rbp,rax
    0x26f77fc: test   rbp,rbp
    0x26f77ff: je     26f7819
    0x26f7801: mov    rdi,rbp
    0x26f7804: call   1e9d540 <GameCore::City::Instance::GetPreventBypassOuterDefenses() const@plt>
    0x26f7809: mov    r14d,eax
    0x26f780c: mov    rdi,rbp
    0x26f780f: call   1f623c0 <GameCore::City::Instance::GetPreventMeleeAttackOuterDefenses() const@plt>
    0x26f7814: mov    r12d,eax
    0x26f7817: jmp    26f781f
    0x26f7819: xor    r12d,r12d
    0x26f781c: xor    r14d,r14d
    0x26f781f: lea    rbx,[rsp+0x98]
    0x26f7827: mov    rdi,rbx
    0x26f782a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f782f: mov    rbp,rax
    0x26f7832: mov    rdi,rbx
    0x26f7835: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f783a: mov    r13,rax
    0x26f783d: cmp    rbp,r13
    0x26f7840: je     26f7a2d
    0x26f7846: or     r14b,r15b
    0x26f7849: or     r12b,r14b
    0x26f784c: lea    r14,[rsp+0x60]
    0x26f7851: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7860: mov    esi,DWORD PTR [rbp+0x0]
    0x26f7863: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7868: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f786d: mov    r15,rax
    0x26f7870: test   r15,r15
    0x26f7873: je     26f7a20
    0x26f7879: mov    rdi,r15
    0x26f787c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f7881: test   al,al
    0x26f7883: jne    26f7a20
    0x26f7889: mov    rdi,r15
    0x26f788c: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f7891: test   al,al
    0x26f7893: je     26f7a20
    0x26f7899: mov    rdi,r15
    0x26f789c: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x26f78a1: mov    rbx,rax
    0x26f78a4: test   r12b,r12b
    0x26f78a7: jne    26f7a20
    0x26f78ad: mov    rdi,rbx
    0x26f78b0: call   1e0a7b0 <GameCore::Unit::CombatModifiers::IsBypassWalls() const@plt>
    0x26f78b5: test   al,al
    0x26f78b7: jne    26f78e1
    0x26f78b9: mov    rdi,rbx
    0x26f78bc: call   1f3ed80 <GameCore::Unit::CombatModifiers::IsEnableWallAttack() const@plt>
    0x26f78c1: test   al,al
    0x26f78c3: jne    26f78e1
    0x26f78c5: mov    rdi,r15
    0x26f78c8: call   1e3e4a0 <GameCore::Unit::Instance::HasAnyBypassWallsPromotionClass() const@plt>
    0x26f78cd: test   al,al
    0x26f78cf: jne    26f78e1
    0x26f78d1: mov    rdi,r15
    0x26f78d4: call   1e2cf10 <GameCore::Unit::Instance::HasAnyEnableWallAttackPromotionClass() const@plt>
    0x26f78d9: test   al,al
    0x26f78db: je     26f7a20
    0x26f78e1: mov    DWORD PTR [rsp+0x20],r12d
    0x26f78e6: mov    rdi,r15
    0x26f78e9: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f78ee: mov    rbx,rax
    0x26f78f1: mov    rdi,r14
    0x26f78f4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f78f9: mov    edx,0x1
    0x26f78fe: xor    ecx,ecx
    0x26f7900: mov    r8d,0x1
    0x26f7906: mov    rdi,rbx
    0x26f7909: mov    rsi,QWORD PTR [rsp+0x38]
    0x26f790e: mov    r9,r14
    0x26f7911: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f7916: test   al,al
    0x26f7918: je     26f7a0f
    0x26f791e: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f7924: je     26f79c3
    0x26f792a: mov    rax,QWORD PTR [rsp+0x8]
    0x26f792f: mov    rax,QWORD PTR [rax]
    0x26f7932: mov    r12,QWORD PTR [rax+0x10]
    0x26f7936: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f793b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f7940: mov    DWORD PTR [rsp+0x18],eax
    0x26f7944: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f7949: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f794e: mov    rdi,rax
    0x26f7951: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f7956: mov    QWORD PTR [rsp+0x10],rax
    0x26f795b: mov    rdi,r15
    0x26f795e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f7963: mov    rdi,rax
    0x26f7966: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f796b: mov    r14,rax
    0x26f796e: mov    rdi,r15
    0x26f7971: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7976: mov    ebx,DWORD PTR [rax]
    0x26f7978: mov    rdi,r15
    0x26f797b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7980: mov    eax,DWORD PTR [rax+0x4]
    0x26f7983: mov    QWORD PTR [rsp+0x30],rax
    0x26f7988: mov    r11d,DWORD PTR [rsp+0x60]
    0x26f798d: mov    r10d,DWORD PTR [rsp+0x64]
    0x26f7992: mov    eax,0x0
    0x26f7997: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f799c: lea    rsi,[rip+0x80ec62]        # 2f06605 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x525>
    0x26f79a3: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f79a7: mov    ecx,DWORD PTR [rsp+0x18]
    0x26f79ab: mov    r8,QWORD PTR [rsp+0x10]
    0x26f79b0: mov    r9,r14
    0x26f79b3: push   r10
    0x26f79b5: push   r11
    0x26f79b7: push   QWORD PTR [rsp+0x40]
    0x26f79bb: push   rbx
    0x26f79bc: call   r12
    0x26f79bf: add    rsp,0x20
    0x26f79c3: mov    esi,0x1
    0x26f79c8: mov    rdi,r15
    0x26f79cb: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f79d0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f79d5: mov    rbx,rax
    0x26f79d8: mov    rax,QWORD PTR [rbx]
    0x26f79db: mov    r14,QWORD PTR [rax+0x68]
    0x26f79df: mov    esi,DWORD PTR [rsp+0x60]
    0x26f79e3: mov    edx,DWORD PTR [rsp+0x64]
    0x26f79e7: xor    ecx,ecx
    0x26f79e9: lea    r12,[rsp+0x190]
    0x26f79f1: mov    rdi,r12
    0x26f79f4: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f79f9: xor    ecx,ecx
    0x26f79fb: mov    rdi,rbx
    0x26f79fe: mov    rsi,r15
    0x26f7a01: mov    rdx,r12
    0x26f7a04: call   r14
    0x26f7a07: mov    rdi,r12
    0x26f7a0a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f7a0f: lea    r14,[rsp+0x60]
    0x26f7a14: mov    r12d,DWORD PTR [rsp+0x20]
    0x26f7a19: nop    DWORD PTR [rax+0x0]
    0x26f7a20: add    rbp,0x4
    0x26f7a24: cmp    r13,rbp
    0x26f7a27: jne    26f7860
    0x26f7a2d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f7a32: mov    r13,rax
    0x26f7a35: mov    rax,QWORD PTR [r13+0x0]
    0x26f7a39: mov    rdi,r13
    0x26f7a3c: mov    rsi,QWORD PTR [rsp+0x38]
    0x26f7a41: call   QWORD PTR [rax+0x78]
    0x26f7a44: mov    rcx,QWORD PTR [rax]
    0x26f7a47: mov    rdi,rax
    0x26f7a4a: call   QWORD PTR [rcx+0x38]
    0x26f7a4d: lea    rdi,[rsp+0xc8]
    0x26f7a55: mov    rsi,rax
    0x26f7a58: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x26f7a5d: lea    rdi,[rsp+0xc8]
    0x26f7a65: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x26f7a6a: mov    r12,rax
    0x26f7a6d: test   r12,r12
    0x26f7a70: je     26f7c2d
    0x26f7a76: mov    rdi,r12
    0x26f7a79: call   1ef91f0 <GameCore::District::Instance::IsBesieged() const@plt>
    0x26f7a7e: test   al,al
    0x26f7a80: je     26f7c4c
    0x26f7a86: mov    rdi,r12
    0x26f7a89: call   1ef91f0 <GameCore::District::Instance::IsBesieged() const@plt>
    0x26f7a8e: test   al,al
    0x26f7a90: je     26f7c2d
    0x26f7a96: lea    rbp,[rsp+0x98]
    0x26f7a9e: mov    rdi,rbp
    0x26f7aa1: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f7aa6: mov    rbx,rax
    0x26f7aa9: mov    rdi,rbp
    0x26f7aac: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f7ab1: mov    r13,rax
    0x26f7ab4: cmp    rbx,r13
    0x26f7ab7: je     26f7c2d
    0x26f7abd: lea    r14,[rsp+0x190]
    0x26f7ac5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7ad0: mov    esi,DWORD PTR [rbx]
    0x26f7ad2: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7ad7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f7adc: mov    rbp,rax
    0x26f7adf: test   rbp,rbp
    0x26f7ae2: je     26f7c20
    0x26f7ae8: mov    rdi,rbp
    0x26f7aeb: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f7af0: test   al,al
    0x26f7af2: je     26f7c20
    0x26f7af8: mov    rdi,rbp
    0x26f7afb: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f7b00: test   al,al
    0x26f7b02: jne    26f7c20
    0x26f7b08: mov    rdi,rbp
    0x26f7b0b: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f7b10: test   eax,eax
    0x26f7b12: jle    26f7c20
    0x26f7b18: mov    rdi,r14
    0x26f7b1b: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f7b20: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f7b25: mov    r15,r14
    0x26f7b28: mov    rsi,r14
    0x26f7b2b: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f7b30: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x26f7b35: mov    r10,QWORD PTR [rax]
    0x26f7b38: xor    ecx,ecx
    0x26f7b3a: xor    r8d,r8d
    0x26f7b3d: xor    r9d,r9d
    0x26f7b40: mov    rdi,rax
    0x26f7b43: mov    rsi,rbp
    0x26f7b46: mov    rdx,r15
    0x26f7b49: call   QWORD PTR [r10+0x50]
    0x26f7b4d: test   al,al
    0x26f7b4f: je     26f7c12
    0x26f7b55: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f7b5b: je     26f7bee
    0x26f7b61: mov    rax,QWORD PTR [rsp+0x8]
    0x26f7b66: mov    rax,QWORD PTR [rax]
    0x26f7b69: mov    rax,QWORD PTR [rax+0x10]
    0x26f7b6d: mov    QWORD PTR [rsp+0x20],rax
    0x26f7b72: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f7b77: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f7b7c: mov    DWORD PTR [rsp+0x18],eax
    0x26f7b80: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f7b85: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f7b8a: mov    rdi,rax
    0x26f7b8d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f7b92: mov    QWORD PTR [rsp+0x10],rax
    0x26f7b97: mov    rdi,rbp
    0x26f7b9a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f7b9f: mov    rdi,rax
    0x26f7ba2: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f7ba7: mov    r14,rax
    0x26f7baa: mov    rdi,rbp
    0x26f7bad: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7bb2: mov    r12d,DWORD PTR [rax]
    0x26f7bb5: mov    rdi,rbp
    0x26f7bb8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7bbd: mov    r10d,DWORD PTR [rax+0x4]
    0x26f7bc1: mov    eax,0x0
    0x26f7bc6: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f7bcb: lea    rsi,[rip+0x80eab4]        # 2f06686 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x5a6>
    0x26f7bd2: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f7bd6: mov    ecx,DWORD PTR [rsp+0x18]
    0x26f7bda: mov    r8,QWORD PTR [rsp+0x10]
    0x26f7bdf: mov    r9,r14
    0x26f7be2: push   r10
    0x26f7be4: push   r12
    0x26f7be6: call   QWORD PTR [rsp+0x30]
    0x26f7bea: add    rsp,0x10
    0x26f7bee: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f7bf3: mov    r8,QWORD PTR [rax]
    0x26f7bf6: xor    ecx,ecx
    0x26f7bf8: mov    rdi,rax
    0x26f7bfb: mov    rsi,rbp
    0x26f7bfe: mov    rdx,r15
    0x26f7c01: call   QWORD PTR [r8+0x68]
    0x26f7c05: mov    esi,0x1
    0x26f7c0a: mov    rdi,rbp
    0x26f7c0d: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f7c12: mov    r14,r15
    0x26f7c15: mov    rdi,r14
    0x26f7c18: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f7c1d: nop    DWORD PTR [rax]
    0x26f7c20: add    rbx,0x4
    0x26f7c24: cmp    r13,rbx
    0x26f7c27: jne    26f7ad0
    0x26f7c2d: lea    rdi,[rsp+0x98]
    0x26f7c35: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f7c3a: add    rsp,0x308
    0x26f7c41: pop    rbx
    0x26f7c42: pop    r12
    0x26f7c44: pop    r13
    0x26f7c46: pop    r14
    0x26f7c48: pop    r15
    0x26f7c4a: pop    rbp
    0x26f7c4b: ret
    0x26f7c4c: lea    rbx,[rsp+0x190]
    0x26f7c54: mov    ebp,0xc0
    0x26f7c59: nop    DWORD PTR [rax+0x0]
    0x26f7c60: mov    rdi,rbx
    0x26f7c63: call   26f8250 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::CoverageRecord::CoverageRecord()>
    0x26f7c68: add    rbx,0x20
    0x26f7c6c: add    rbp,0xffffffffffffffe0
    0x26f7c70: jne    26f7c60
    0x26f7c72: lea    rbx,[rsp+0x190]
    0x26f7c7a: xor    ebp,ebp
    0x26f7c7c: nop    DWORD PTR [rax+0x0]
    0x26f7c80: mov    rdi,r12
    0x26f7c83: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26f7c88: mov    rdi,rbx
    0x26f7c8b: mov    rsi,r13
    0x26f7c8e: mov    rdx,rax
    0x26f7c91: mov    ecx,ebp
    0x26f7c93: call   26f8260 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::CoverageRecord::Initialize(GameCore::Map::Instance const*, GameCore::PlotCoord const&, int)>
    0x26f7c98: add    rbp,0x1
    0x26f7c9c: add    rbx,0x20
    0x26f7ca0: cmp    rbp,0x6
    0x26f7ca4: jb     26f7c80
    0x26f7ca6: lea    r15,[rsp+0xe8]
    0x26f7cae: mov    rdi,r15
    0x26f7cb1: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f7cb6: lea    rbx,[rsp+0x98]
    0x26f7cbe: mov    rdi,rbx
    0x26f7cc1: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f7cc6: mov    rbp,rax
    0x26f7cc9: mov    rdi,rbx
    0x26f7ccc: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f7cd1: mov    rbx,rax
    0x26f7cd4: cmp    rbp,rbx
    0x26f7cd7: je     26f7d49
    0x26f7cd9: lea    r14,[rsp+0xe8]
    0x26f7ce1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7cf0: mov    esi,DWORD PTR [rbp+0x0]
    0x26f7cf3: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7cf8: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f7cfd: mov    QWORD PTR [rsp+0x60],rax
    0x26f7d02: test   rax,rax
    0x26f7d05: je     26f7d40
    0x26f7d07: mov    rdi,rax
    0x26f7d0a: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f7d0f: test   al,al
    0x26f7d11: je     26f7d40
    0x26f7d13: mov    rdi,QWORD PTR [rsp+0x60]
    0x26f7d18: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f7d1d: test   eax,eax
    0x26f7d1f: jne    26f7d40
    0x26f7d21: mov    rdi,QWORD PTR [rsp+0x60]
    0x26f7d26: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f7d2b: test   rax,rax
    0x26f7d2e: je     26f7d40
    0x26f7d30: mov    rdi,r14
    0x26f7d33: lea    rsi,[rsp+0x60]
    0x26f7d38: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26f7d3d: nop    DWORD PTR [rax]
    0x26f7d40: add    rbp,0x4
    0x26f7d44: cmp    rbx,rbp
    0x26f7d47: jne    26f7cf0
    0x26f7d49: mov    QWORD PTR [rsp+0x88],r15
    0x26f7d51: lea    rbp,[rsp+0x190]
    0x26f7d59: mov    QWORD PTR [rsp+0x90],rbp
    0x26f7d61: mov    rdi,r15
    0x26f7d64: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f7d69: mov    QWORD PTR [rsp+0xd0],r15
    0x26f7d71: mov    QWORD PTR [rsp+0xd8],rbp
    0x26f7d79: mov    ebx,eax
    0x26f7d7b: lea    rax,[rsp+0x88]
    0x26f7d83: mov    QWORD PTR [rsp+0xe0],rax
    0x26f7d8b: sub    rsp,0x20
    0x26f7d8f: mov    rax,QWORD PTR [rsp+0x100]
    0x26f7d97: mov    QWORD PTR [rsp+0x10],rax
    0x26f7d9c: movups xmm0,XMMWORD PTR [rsp+0xf0]
    0x26f7da4: movups XMMWORD PTR [rsp],xmm0
    0x26f7da8: lea    rdi,[rsp+0x180]
    0x26f7db0: call   26f83c0 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2)>
    0x26f7db5: add    rsp,0x20
    0x26f7db9: lea    rdi,[rsp+0x130]
    0x26f7dc1: mov    rsi,r15
    0x26f7dc4: mov    rdx,rbp
    0x26f7dc7: call   26f83f0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3)>
    0x26f7dcc: lea    rbp,[rsp+0x2b0]
    0x26f7dd4: mov    rdi,rbp
    0x26f7dd7: call   26f8410 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4)>
    0x26f7ddc: lea    rdi,[rsp+0x100]
    0x26f7de4: call   26f8420 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_5, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_5)>
    0x26f7de9: mov    rsi,QWORD PTR [rsp+0x88]
    0x26f7df1: mov    rdx,QWORD PTR [rsp+0x90]
    0x26f7df9: lea    r14,[rsp+0x280]
    0x26f7e01: mov    rdi,r14
    0x26f7e04: call   26f8430 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_6, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_6)>
    0x26f7e09: lea    r15,[rsp+0x250]
    0x26f7e11: mov    rdi,r15
    0x26f7e14: call   26f8450 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7, void>(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7)>
    0x26f7e19: lea    rdi,[rsp+0x60]
    0x26f7e1e: mov    edx,0x6
    0x26f7e23: mov    esi,ebx
    0x26f7e25: lea    rcx,[rsp+0x160]
    0x26f7e2d: lea    r8,[rsp+0x130]
    0x26f7e35: mov    r9,rbp
    0x26f7e38: push   0x3
    0x26f7e3a: push   r15
    0x26f7e3c: push   r14
    0x26f7e3e: lea    rax,[rsp+0x118]
    0x26f7e46: push   rax
    0x26f7e47: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x26f7e4c: add    rsp,0x20
    0x26f7e50: lea    rdi,[rsp+0x250]
    0x26f7e58: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x26f7e5d: lea    rdi,[rsp+0x280]
    0x26f7e65: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x26f7e6a: lea    rdi,[rsp+0x100]
    0x26f7e72: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x26f7e77: lea    rdi,[rsp+0x2b0]
    0x26f7e7f: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x26f7e84: lea    rdi,[rsp+0x130]
    0x26f7e8c: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x26f7e91: lea    rdi,[rsp+0x160]
    0x26f7e99: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x26f7e9e: xor    r15d,r15d
    0x26f7ea1: xor    ecx,ecx
    0x26f7ea3: jmp    26f7eb7
    0x26f7ea5: mov    r15,QWORD PTR [rsp+0x80]
    0x26f7ead: mov    rcx,QWORD PTR [rsp+0x30]
    0x26f7eb2: jmp    26f8124
    0x26f7eb7: mov    rbp,r15
    0x26f7eba: shl    rbp,0x5
    0x26f7ebe: cmp    QWORD PTR [rsp+rbp*1+0x1a8],0x0
    0x26f7ec7: je     26f8124
    0x26f7ecd: mov    QWORD PTR [rsp+0x30],rcx
    0x26f7ed2: mov    rax,QWORD PTR [r13+0x0]
    0x26f7ed6: mov    rdi,r13
    0x26f7ed9: call   QWORD PTR [rax+0xc0]
    0x26f7edf: mov    rbx,rax
    0x26f7ee2: lea    r14,[rsp+rbp*1]
    0x26f7ee6: add    r14,0x1a8
    0x26f7eed: mov    rdi,QWORD PTR [r14]
    0x26f7ef0: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f7ef5: lea    rsi,[rsp+rbp*1]
    0x26f7ef9: add    rsi,0x190
    0x26f7f00: mov    rdi,rbx
    0x26f7f03: mov    QWORD PTR [rsp+0x10],rsi
    0x26f7f08: mov    edx,eax
    0x26f7f0a: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f7f0f: mov    rbx,rax
    0x26f7f12: mov    QWORD PTR [rsp+0x18],rbp
    0x26f7f17: mov    rdi,rbx
    0x26f7f1a: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x26f7f1f: mov    rbp,rax
    0x26f7f22: mov    QWORD PTR [rsp+0x80],r15
    0x26f7f2a: mov    rdi,rbx
    0x26f7f2d: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x26f7f32: mov    QWORD PTR [rsp+0x20],rax
    0x26f7f37: cmp    rbp,rax
    0x26f7f3a: je     26f7f9a
    0x26f7f3c: lea    rdi,[rsp+0xc0]
    0x26f7f44: mov    rsi,rbp
    0x26f7f47: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x26f7f4c: mov    r15d,0xc0
    0x26f7f52: lea    rbx,[rsp+0x190]
    0x26f7f5a: nop    WORD PTR [rax+rax*1+0x0]
    0x26f7f60: lea    rdi,[rsp+0xc0]
    0x26f7f68: mov    rsi,rbx
    0x26f7f6b: call   26f9160 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_8::operator()(GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::CoverageRecord const&) const>
    0x26f7f70: test   al,al
    0x26f7f72: jne    26f7f7e
    0x26f7f74: add    rbx,0x20
    0x26f7f78: add    r15,0xffffffffffffffe0
    0x26f7f7c: jne    26f7f60
    0x26f7f7e: lea    rax,[rsp+0x250]
    0x26f7f86: cmp    rbx,rax
    0x26f7f89: jne    26f7ea5
    0x26f7f8f: add    rbp,0x8
    0x26f7f93: cmp    rbp,QWORD PTR [rsp+0x20]
    0x26f7f98: jne    26f7f3c
    0x26f7f9a: mov    r14,QWORD PTR [r14]
    0x26f7f9d: mov    rdi,r14
    0x26f7fa0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7fa5: mov    rbp,QWORD PTR [rsp+0x18]
    0x26f7faa: lea    rdi,[rsp+0x58]
    0x26f7faf: mov    rsi,rax
    0x26f7fb2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f7fb7: mov    esi,0x1
    0x26f7fbc: mov    rdi,r14
    0x26f7fbf: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f7fc4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f7fc9: mov    rbx,rax
    0x26f7fcc: mov    rax,QWORD PTR [rbx]
    0x26f7fcf: mov    r15,QWORD PTR [rax+0x68]
    0x26f7fd3: mov    rax,QWORD PTR [rsp+0x10]
    0x26f7fd8: mov    esi,DWORD PTR [rax]
    0x26f7fda: mov    edx,DWORD PTR [rsp+rbp*1+0x194]
    0x26f7fe1: mov    ecx,0x10
    0x26f7fe6: lea    rbp,[rsp+0x2e8]
    0x26f7fee: mov    rdi,rbp
    0x26f7ff1: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f7ff6: xor    ecx,ecx
    0x26f7ff8: mov    rdi,rbx
    0x26f7ffb: mov    rsi,r14
    0x26f7ffe: mov    rdx,rbp
    0x26f8001: call   r15
    0x26f8004: mov    rdi,rbp
    0x26f8007: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f800c: mov    rdi,r14
    0x26f800f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f8014: mov    rbp,QWORD PTR [rsp+0x18]
    0x26f8019: lea    rdi,[rsp+0x58]
    0x26f801e: mov    rsi,rax
    0x26f8021: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f8026: mov    bl,0x1
    0x26f8028: test   al,al
    0x26f802a: jne    26f8033
    0x26f802c: mov    rcx,QWORD PTR [rsp+0x30]
    0x26f8031: mov    ebx,ecx
    0x26f8033: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f8039: je     26f811a
    0x26f803f: test   al,al
    0x26f8041: je     26f811a
    0x26f8047: mov    rax,QWORD PTR [rsp+0x8]
    0x26f804c: mov    rax,QWORD PTR [rax]
    0x26f804f: mov    rbx,QWORD PTR [rax+0x10]
    0x26f8053: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f8058: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f805d: mov    DWORD PTR [rsp+0x20],eax
    0x26f8061: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f8066: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f806b: mov    rdi,rax
    0x26f806e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f8073: mov    QWORD PTR [rsp+0x30],rax
    0x26f8078: mov    rdi,r14
    0x26f807b: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f8080: mov    rdi,rax
    0x26f8083: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f8088: mov    QWORD PTR [rsp+0xb8],rax
    0x26f8090: lea    rax,[rsp+rbp*1]
    0x26f8094: add    rax,0x194
    0x26f809a: mov    ecx,DWORD PTR [rsp+0x58]
    0x26f809e: mov    QWORD PTR [rsp+0x18],rcx
    0x26f80a3: mov    ecx,DWORD PTR [rsp+0x5c]
    0x26f80a7: mov    QWORD PTR [rsp+0xb0],rcx
    0x26f80af: mov    rcx,QWORD PTR [rsp+0x10]
    0x26f80b4: mov    ecx,DWORD PTR [rcx]
    0x26f80b6: mov    QWORD PTR [rsp+0x10],rcx
    0x26f80bb: mov    ebp,DWORD PTR [rax]
    0x26f80bd: mov    rdi,r14
    0x26f80c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f80c5: mov    r15d,DWORD PTR [rax]
    0x26f80c8: mov    rdi,r14
    0x26f80cb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f80d0: mov    r10d,DWORD PTR [rax+0x4]
    0x26f80d4: mov    r11,rbx
    0x26f80d7: mov    bl,0x1
    0x26f80d9: mov    eax,0x0
    0x26f80de: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f80e3: lea    rsi,[rip+0x80e552]        # 2f0663c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x55c>
    0x26f80ea: mov    edx,DWORD PTR [rsp+0x2c]
    0x26f80ee: mov    ecx,DWORD PTR [rsp+0x20]
    0x26f80f2: mov    r8,QWORD PTR [rsp+0x30]
    0x26f80f7: mov    r9,QWORD PTR [rsp+0xb8]
    0x26f80ff: push   r10
    0x26f8101: push   r15
    0x26f8103: push   rbp
    0x26f8104: push   QWORD PTR [rsp+0x28]
    0x26f8108: push   QWORD PTR [rsp+0xd0]
    0x26f810f: push   QWORD PTR [rsp+0x40]
    0x26f8113: call   r11
    0x26f8116: add    rsp,0x30
    0x26f811a: mov    ecx,ebx
    0x26f811c: mov    r15,QWORD PTR [rsp+0x80]
    0x26f8124: add    r15,0x1
    0x26f8128: cmp    r15,0x6
    0x26f812c: jb     26f7eb7
    0x26f8132: xor    r15d,r15d
    0x26f8135: test   cl,0x1
    0x26f8138: mov    ecx,0x0
    0x26f813d: jne    26f7eb7
    0x26f8143: lea    rdi,[rsp+0x60]
    0x26f8148: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x26f814d: lea    rdi,[rsp+0xe8]
    0x26f8155: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f815a: jmp    26f7a86
    0x26f815f: mov    rbx,rax
    0x26f8162: lea    rdi,[rsp+0x250]
    0x26f816a: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x26f816f: lea    rdi,[rsp+0x280]
    0x26f8177: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x26f817c: lea    rdi,[rsp+0x100]
    0x26f8184: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x26f8189: lea    rdi,[rsp+0x2b0]
    0x26f8191: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x26f8196: lea    rdi,[rsp+0x130]
    0x26f819e: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x26f81a3: lea    rdi,[rsp+0x160]
    0x26f81ab: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x26f81b0: jmp    26f8213
    0x26f81b2: jmp    26f822a
    0x26f81b4: jmp    26f822a
    0x26f81b6: jmp    26f822a
    0x26f81b8: jmp    26f822a
    0x26f81ba: jmp    26f822a
    0x26f81bc: jmp    26f822a
    0x26f81be: jmp    26f822a
    0x26f81c0: jmp    26f822a
    0x26f81c2: jmp    26f822a
    0x26f81c4: jmp    26f822a
    0x26f81c6: jmp    26f822a
    0x26f81c8: jmp    26f822a
    0x26f81ca: jmp    26f822a
    0x26f81cc: mov    rbx,rax
    0x26f81cf: lea    rdi,[rsp+0x2e8]
    0x26f81d7: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f81dc: jmp    26f8204
    0x26f81de: jmp    26f8201
    0x26f81e0: jmp    26f8201
    0x26f81e2: jmp    26f822a
    0x26f81e4: jmp    26f8201
    0x26f81e6: jmp    26f8201
    0x26f81e8: mov    rbx,rax
    0x26f81eb: jmp    26f81f2
    0x26f81ed: jmp    26f822a
    0x26f81ef: mov    rbx,rax
    0x26f81f2: lea    rdi,[rsp+0x190]
    0x26f81fa: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f81ff: jmp    26f822d
    0x26f8201: mov    rbx,rax
    0x26f8204: lea    rdi,[rsp+0x60]
    0x26f8209: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x26f820e: jmp    26f8213
    0x26f8210: mov    rbx,rax
    0x26f8213: lea    rdi,[rsp+0xe8]
    0x26f821b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f8220: jmp    26f822d
    0x26f8222: jmp    26f822a
    0x26f8224: jmp    26f822a
    0x26f8226: jmp    26f822a
    0x26f8228: jmp    26f822a
    0x26f822a: mov    rbx,rax
    0x26f822d: lea    rdi,[rsp+0x98]
    0x26f8235: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f823a: mov    rdi,rbx
    0x26f823d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f7690";
}
#endif // XP2 scaffold
