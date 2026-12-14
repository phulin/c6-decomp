
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LaunchNukesNode
// XP2 pending 0x26f0b40
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::LaunchNukesNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f0b40: push   rbp
    0x26f0b41: push   r15
    0x26f0b43: push   r14
    0x26f0b45: push   r13
    0x26f0b47: push   r12
    0x26f0b49: push   rbx
    0x26f0b4a: push   rax
    0x26f0b4b: mov    r13,rsi
    0x26f0b4e: mov    rdi,rdx
    0x26f0b51: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f0b56: mov    rbx,rax
    0x26f0b59: mov    ebp,0x3
    0x26f0b5e: test   rbx,rbx
    0x26f0b61: je     26f0c0e
    0x26f0b67: mov    rdi,rbx
    0x26f0b6a: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f0b6f: mov    r12,rax
    0x26f0b72: mov    rdi,rbx
    0x26f0b75: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f0b7a: mov    r15,rax
    0x26f0b7d: cmp    r12,r15
    0x26f0b80: je     26f0c0e
    0x26f0b86: cs nop WORD PTR [rax+rax*1+0x0]
    0x26f0b90: mov    rdi,r12
    0x26f0b93: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f0b98: mov    rbp,rax
    0x26f0b9b: mov    rdi,r12
    0x26f0b9e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f0ba3: mov    rbx,rax
    0x26f0ba6: cmp    rbp,rbx
    0x26f0ba9: je     26f0bf6
    0x26f0bab: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f0bb0: mov    rdi,r13
    0x26f0bb3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f0bb8: mov    esi,DWORD PTR [rbp+0x0]
    0x26f0bbb: mov    rdi,rax
    0x26f0bbe: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f0bc3: mov    r14,rax
    0x26f0bc6: test   r14,r14
    0x26f0bc9: je     26f0bed
    0x26f0bcb: mov    rdi,r14
    0x26f0bce: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f0bd3: test   al,al
    0x26f0bd5: jne    26f0bed
    0x26f0bd7: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f0bdc: xor    edx,edx
    0x26f0bde: mov    rdi,rax
    0x26f0be1: mov    rsi,r14
    0x26f0be4: call   1e17b80 <GameCore::Rules::Combat::Instance::CanUseWMD(GameCore::Unit::Instance const*, GameCore::Combat::Results*)@plt>
    0x26f0be9: test   al,al
    0x26f0beb: jne    26f0c09
    0x26f0bed: add    rbp,0x4
    0x26f0bf1: cmp    rbx,rbp
    0x26f0bf4: jne    26f0bb0
    0x26f0bf6: add    r12,0x118
    0x26f0bfd: cmp    r12,r15
    0x26f0c00: jne    26f0b90
    0x26f0c02: mov    ebp,0x3
    0x26f0c07: jmp    26f0c0e
    0x26f0c09: mov    ebp,0x1
    0x26f0c0e: mov    eax,ebp
    0x26f0c10: add    rsp,0x8
    0x26f0c14: pop    rbx
    0x26f0c15: pop    r12
    0x26f0c17: pop    r13
    0x26f0c19: pop    r14
    0x26f0c1b: pop    r15
    0x26f0c1d: pop    rbp
    0x26f0c1e: ret
    */
    throw "TODO: reconstruct 0x26f0b40";
}
// XP2 pending 0x26f0c20
const char * GameCore::AI::BehaviorTree::LaunchNukesNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f0c20: mov    rdi,rcx
    0x26f0c23: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f0c20";
}
// XP2 pending 0x26f0c30
void GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f0c30: push   rbp
    0x26f0c31: push   r15
    0x26f0c33: push   r14
    0x26f0c35: push   r13
    0x26f0c37: push   r12
    0x26f0c39: push   rbx
    0x26f0c3a: sub    rsp,0xe8
    0x26f0c41: mov    r12,rcx
    0x26f0c44: mov    r14,rdi
    0x26f0c47: mov    rdi,rsi
    0x26f0c4a: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f0c4f: mov    rbx,rax
    0x26f0c52: test   rbx,rbx
    0x26f0c55: je     26f0fc6
    0x26f0c5b: mov    rdi,rbx
    0x26f0c5e: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f0c63: lea    rdi,[rsp+0x40]
    0x26f0c68: mov    rsi,rax
    0x26f0c6b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f0c70: mov    rdi,rbx
    0x26f0c73: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f0c78: mov    rbp,rax
    0x26f0c7b: mov    rdi,rbx
    0x26f0c7e: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f0c83: mov    QWORD PTR [rsp+0x48],rax
    0x26f0c88: cmp    rbp,rax
    0x26f0c8b: je     26f0fc6
    0x26f0c91: mov    QWORD PTR [rsp+0x60],r12
    0x26f0c96: mov    QWORD PTR [rsp+0x58],r14
    0x26f0c9b: mov    rdi,rbp
    0x26f0c9e: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f0ca3: mov    r13,rax
    0x26f0ca6: mov    QWORD PTR [rsp+0x50],rbp
    0x26f0cab: mov    rdi,rbp
    0x26f0cae: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f0cb3: mov    QWORD PTR [rsp+0x70],rax
    0x26f0cb8: cmp    r13,rax
    0x26f0cbb: lea    rbp,[rsp+0xb0]
    0x26f0cc3: je     26f0faf
    0x26f0cc9: nop    DWORD PTR [rax+0x0]
    0x26f0cd0: mov    rdi,r12
    0x26f0cd3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f0cd8: mov    esi,DWORD PTR [r13+0x0]
    0x26f0cdc: mov    rdi,rax
    0x26f0cdf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f0ce4: mov    rbx,rax
    0x26f0ce7: test   rbx,rbx
    0x26f0cea: je     26f0fa0
    0x26f0cf0: mov    rdi,rbx
    0x26f0cf3: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f0cf8: test   al,al
    0x26f0cfa: jne    26f0fa0
    0x26f0d00: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f0d05: xor    edx,edx
    0x26f0d07: mov    rdi,rax
    0x26f0d0a: mov    rsi,rbx
    0x26f0d0d: call   1e17b80 <GameCore::Rules::Combat::Instance::CanUseWMD(GameCore::Unit::Instance const*, GameCore::Combat::Results*)@plt>
    0x26f0d12: test   al,al
    0x26f0d14: je     26f0fa0
    0x26f0d1a: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x26f0d1f: mov    QWORD PTR [rsp+0x38],rbx
    0x26f0d24: mov    rbx,rax
    0x26f0d27: mov    rdi,rbx
    0x26f0d2a: call   1eed9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::begin() const@plt>
    0x26f0d2f: mov    r15,rax
    0x26f0d32: mov    rdi,rbx
    0x26f0d35: call   1ec8430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::end() const@plt>
    0x26f0d3a: mov    rbx,rax
    0x26f0d3d: cmp    r15,rbx
    0x26f0d40: je     26f0fa0
    0x26f0d46: xor    eax,eax
    0x26f0d48: mov    DWORD PTR [rsp+0x20],0xffffffff
    0x26f0d50: mov    QWORD PTR [rsp+0x68],r13
    0x26f0d55: mov    QWORD PTR [rsp+0x30],rbx
    0x26f0d5a: nop    WORD PTR [rax+rax*1+0x0]
    0x26f0d60: mov    DWORD PTR [rsp+0x1c],eax
    0x26f0d64: mov    rdi,QWORD PTR [r15]
    0x26f0d67: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x26f0d6c: mov    ecx,DWORD PTR [rsp+0x1c]
    0x26f0d70: cmp    eax,ecx
    0x26f0d72: jle    26f0f10
    0x26f0d78: mov    DWORD PTR [rsp+0x24],eax
    0x26f0d7c: mov    rdi,r12
    0x26f0d7f: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x26f0d84: mov    rbx,rax
    0x26f0d87: mov    rdi,QWORD PTR [r15]
    0x26f0d8a: call   1e16ef0 <GameCore::Definition::WMD::GetCollectionIndex() const@plt>
    0x26f0d8f: mov    rdi,rbx
    0x26f0d92: mov    esi,eax
    0x26f0d94: call   1f29520 <GameCore::Player::WMDs::CanDeployWMD(GameCore::WMDTypes) const@plt>
    0x26f0d99: test   al,al
    0x26f0d9b: je     26f0f20
    0x26f0da1: mov    rdi,r14
    0x26f0da4: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f0da9: test   rax,rax
    0x26f0dac: je     26f0f2b
    0x26f0db2: mov    rdi,r14
    0x26f0db5: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f0dba: cmp    BYTE PTR [rax],0x0
    0x26f0dbd: je     26f0f2b
    0x26f0dc3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f0dc8: mov    QWORD PTR [rsp+0x78],rax
    0x26f0dcd: mov    rdi,r12
    0x26f0dd0: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f0dd5: mov    r13,rax
    0x26f0dd8: mov    rdi,r13
    0x26f0ddb: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x26f0de0: mov    rbx,rax
    0x26f0de3: mov    rdi,r13
    0x26f0de6: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x26f0deb: mov    r13,rax
    0x26f0dee: cmp    rbx,r13
    0x26f0df1: je     26f0eef
    0x26f0df7: sub    r13,rbx
    0x26f0dfa: add    rbx,0x4
    0x26f0dfe: mov    DWORD PTR [rsp+0x28],0x0
    0x26f0e06: cs nop WORD PTR [rax+rax*1+0x0]
    0x26f0e10: mov    eax,DWORD PTR [rbx-0x4]
    0x26f0e13: mov    rcx,QWORD PTR [rip+0x142ade6]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x26f0e1a: cmp    eax,DWORD PTR [rcx]
    0x26f0e1c: jl     26f0ee1
    0x26f0e22: mov    rcx,QWORD PTR [rip+0x141551f]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x26f0e29: cmp    eax,DWORD PTR [rcx]
    0x26f0e2b: jg     26f0ee1
    0x26f0e31: mov    DWORD PTR [rsp+0x2c],0x0
    0x26f0e39: mov    r14,QWORD PTR [rsp+0x78]
    0x26f0e3e: mov    rax,QWORD PTR [r14]
    0x26f0e41: mov    rdi,r14
    0x26f0e44: mov    rsi,rbx
    0x26f0e47: call   QWORD PTR [rax+0x78]
    0x26f0e4a: mov    r12,rax
    0x26f0e4d: lea    rax,[rsp+0x78]
    0x26f0e52: mov    QWORD PTR [rsp+0x98],rax
    0x26f0e5a: lea    rax,[rsp+0x2c]
    0x26f0e5f: mov    QWORD PTR [rsp+0xa0],rax
    0x26f0e67: mov    rax,QWORD PTR [rsp+0x38]
    0x26f0e6c: mov    QWORD PTR [rsp+0xa8],rax
    0x26f0e74: mov    rax,QWORD PTR [rsp+0xa8]
    0x26f0e7c: mov    QWORD PTR [rsp+0x10],rax
    0x26f0e81: movups xmm0,XMMWORD PTR [rsp+0x98]
    0x26f0e89: movups XMMWORD PTR [rsp],xmm0
    0x26f0e8d: mov    rdi,rbp
    0x26f0e90: call   26f1010 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0, void>(GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0)>
    0x26f0e95: mov    rdi,r14
    0x26f0e98: mov    rsi,r12
    0x26f0e9b: mov    edx,DWORD PTR [rsp+0x24]
    0x26f0e9f: mov    rcx,rbp
    0x26f0ea2: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26f0ea7: mov    rdi,rbp
    0x26f0eaa: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26f0eaf: mov    ebp,DWORD PTR [rsp+0x2c]
    0x26f0eb3: cmp    ebp,DWORD PTR [rsp+0x28]
    0x26f0eb7: jle    26f0ed9
    0x26f0eb9: mov    rax,QWORD PTR [rbx]
    0x26f0ebc: mov    QWORD PTR [rsp+0x40],rax
    0x26f0ec1: mov    rdi,QWORD PTR [r15]
    0x26f0ec4: call   1e16ef0 <GameCore::Definition::WMD::GetCollectionIndex() const@plt>
    0x26f0ec9: mov    DWORD PTR [rsp+0x20],eax
    0x26f0ecd: mov    DWORD PTR [rsp+0x28],ebp
    0x26f0ed1: mov    eax,DWORD PTR [rsp+0x24]
    0x26f0ed5: mov    DWORD PTR [rsp+0x1c],eax
    0x26f0ed9: lea    rbp,[rsp+0xb0]
    0x26f0ee1: add    rbx,0x28
    0x26f0ee5: add    r13,0xffffffffffffffd8
    0x26f0ee9: jne    26f0e10
    0x26f0eef: mov    eax,DWORD PTR [rsp+0x1c]
    0x26f0ef3: mov    r12,QWORD PTR [rsp+0x60]
    0x26f0ef8: mov    r14,QWORD PTR [rsp+0x58]
    0x26f0efd: mov    r13,QWORD PTR [rsp+0x68]
    0x26f0f02: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f0f07: jmp    26f0f40
    0x26f0f09: nop    DWORD PTR [rax+0x0]
    0x26f0f10: mov    eax,ecx
    0x26f0f12: jmp    26f0f40
    0x26f0f14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f0f20: mov    eax,DWORD PTR [rsp+0x1c]
    0x26f0f24: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f0f29: jmp    26f0f40
    0x26f0f2b: mov    rdi,QWORD PTR [r15]
    0x26f0f2e: call   1e16ef0 <GameCore::Definition::WMD::GetCollectionIndex() const@plt>
    0x26f0f33: mov    DWORD PTR [rsp+0x20],eax
    0x26f0f37: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f0f3c: mov    eax,DWORD PTR [rsp+0x24]
    0x26f0f40: add    r15,0x8
    0x26f0f44: cmp    r15,rbx
    0x26f0f47: jne    26f0d60
    0x26f0f4d: mov    r15d,DWORD PTR [rsp+0x20]
    0x26f0f52: cmp    r15d,0xffffffff
    0x26f0f56: je     26f0fa0
    0x26f0f58: lea    rbx,[rsp+0x78]
    0x26f0f5d: mov    rdi,rbx
    0x26f0f60: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f0f65: mov    edi,r15d
    0x26f0f68: lea    rsi,[rsp+0x40]
    0x26f0f6d: mov    rdx,rbx
    0x26f0f70: call   1f5eaf0 <GameCore::Unit::Operations::WMDStrike::MakeRequest(GameCore::WMDTypes, GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f0f75: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f0f7a: mov    rbx,QWORD PTR [rax]
    0x26f0f7d: xor    ecx,ecx
    0x26f0f7f: mov    rdi,rax
    0x26f0f82: mov    rsi,QWORD PTR [rsp+0x38]
    0x26f0f87: lea    rdx,[rsp+0x78]
    0x26f0f8c: call   QWORD PTR [rbx+0x68]
    0x26f0f8f: lea    rdi,[rsp+0x78]
    0x26f0f94: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f0f99: nop    DWORD PTR [rax+0x0]
    0x26f0fa0: add    r13,0x4
    0x26f0fa4: cmp    r13,QWORD PTR [rsp+0x70]
    0x26f0fa9: jne    26f0cd0
    0x26f0faf: mov    rbp,QWORD PTR [rsp+0x50]
    0x26f0fb4: add    rbp,0x118
    0x26f0fbb: cmp    rbp,QWORD PTR [rsp+0x48]
    0x26f0fc0: jne    26f0c9b
    0x26f0fc6: add    rsp,0xe8
    0x26f0fcd: pop    rbx
    0x26f0fce: pop    r12
    0x26f0fd0: pop    r13
    0x26f0fd2: pop    r14
    0x26f0fd4: pop    r15
    0x26f0fd6: pop    rbp
    0x26f0fd7: ret
    0x26f0fd8: mov    rbx,rax
    0x26f0fdb: lea    rdi,[rsp+0x78]
    0x26f0fe0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f0fe5: mov    rdi,rbx
    0x26f0fe8: call   1f76d40 <_Unwind_Resume@plt>
    0x26f0fed: mov    rbx,rax
    0x26f0ff0: lea    rdi,[rsp+0xb0]
    0x26f0ff8: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26f0ffd: mov    rdi,rbx
    0x26f1000: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f0c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::WillUseNukesNode
// XP2 pending 0x26f0ab0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::WillUseNukesNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f0ab0: push   rbp
    0x26f0ab1: push   rbx
    0x26f0ab2: push   rax
    0x26f0ab3: mov    rbx,rcx
    0x26f0ab6: mov    rdi,r8
    0x26f0ab9: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f0abe: mov    rcx,rax
    0x26f0ac1: mov    eax,0x3
    0x26f0ac6: test   rcx,rcx
    0x26f0ac9: je     26f0afc
    0x26f0acb: mov    rdi,rcx
    0x26f0ace: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f0ad3: mov    ebp,eax
    0x26f0ad5: cmp    ebp,0xffffffff
    0x26f0ad8: je     26f0af7
    0x26f0ada: mov    rdi,rbx
    0x26f0add: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x26f0ae2: mov    rdi,rax
    0x26f0ae5: mov    esi,ebp
    0x26f0ae7: call   1f2c150 <GameCore::AI::Diplomatic::WillUseNukesAgainst(GameCore::PlayerTypes) const@plt>
    0x26f0aec: mov    ecx,eax
    0x26f0aee: mov    eax,0x1
    0x26f0af3: test   cl,cl
    0x26f0af5: jne    26f0afc
    0x26f0af7: mov    eax,0x3
    0x26f0afc: add    rsp,0x8
    0x26f0b00: pop    rbx
    0x26f0b01: pop    rbp
    0x26f0b02: ret
    */
    throw "TODO: reconstruct 0x26f0ab0";
}
// XP2 pending 0x26f0b10
const char * GameCore::AI::BehaviorTree::WillUseNukesNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f0b10: push   rbx
    0x26f0b11: mov    rbx,rcx
    0x26f0b14: cmp    esi,0x1
    0x26f0b17: lea    rax,[rip+0x813ef7]        # 2f04a15 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4d5>
    0x26f0b1e: lea    rsi,[rip+0x8154d6]        # 2f05ffb <RecycledIDContainerVersion_Current+0xd7>
    0x26f0b25: cmove  rsi,rax
    0x26f0b29: mov    rdi,rbx
    0x26f0b2c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26f0b31: mov    rdi,rbx
    0x26f0b34: pop    rbx
    0x26f0b35: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f0b10";
}
#endif // XP2 scaffold
