
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRaidingScoreNode
// XP2 pending 0x26b2e20
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BarbarianRaidingScoreNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b2e20: push   rbp
    0x26b2e21: push   r15
    0x26b2e23: push   r14
    0x26b2e25: push   r13
    0x26b2e27: push   r12
    0x26b2e29: push   rbx
    0x26b2e2a: sub    rsp,0x18
    0x26b2e2e: mov    r15,r8
    0x26b2e31: mov    r12,rcx
    0x26b2e34: mov    rbx,rdi
    0x26b2e37: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2e3c: mov    ebp,0x4
    0x26b2e41: test   rax,rax
    0x26b2e44: je     26b2f5f
    0x26b2e4a: lea    r14,[rbx+0x10]
    0x26b2e4e: mov    rdi,r14
    0x26b2e51: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2e56: test   rax,rax
    0x26b2e59: je     26b2f5f
    0x26b2e5f: lea    rbp,[rbx+0x20]
    0x26b2e63: mov    rdi,rbp
    0x26b2e66: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2e6b: test   rax,rax
    0x26b2e6e: je     26b2f2e
    0x26b2e74: mov    rdi,rbp
    0x26b2e77: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2e7c: cmp    BYTE PTR [rax],0x0
    0x26b2e7f: je     26b2f2e
    0x26b2e85: cmp    BYTE PTR [rbx+0x30],0x0
    0x26b2e89: jne    26b2f2e
    0x26b2e8f: mov    rdi,r15
    0x26b2e92: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2e97: cmp    QWORD PTR [rax+0x70],0x0
    0x26b2e9c: je     26b2f2e
    0x26b2ea2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26b2ea7: mov    rdi,rax
    0x26b2eaa: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26b2eaf: lea    r13,[rax+0xa8]
    0x26b2eb6: mov    rdi,rbx
    0x26b2eb9: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2ebe: mov    ebp,DWORD PTR [rax]
    0x26b2ec0: mov    rdi,r15
    0x26b2ec3: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2ec8: mov    rdx,QWORD PTR [rax+0x70]
    0x26b2ecc: mov    rdi,r13
    0x26b2ecf: mov    esi,ebp
    0x26b2ed1: call   1ea5a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::BarbarianNameTypes, GameCore::City::Instance const*)@plt>
    0x26b2ed6: mov    rdi,r12
    0x26b2ed9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b2ede: mov    ebp,eax
    0x26b2ee0: mov    rdi,rbx
    0x26b2ee3: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2ee8: mov    edx,DWORD PTR [rax]
    0x26b2eea: lea    r12,[rsp+0x10]
    0x26b2eef: mov    rdi,r12
    0x26b2ef2: mov    esi,ebp
    0x26b2ef4: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x26b2ef9: mov    rdi,rsp
    0x26b2efc: mov    esi,0xad786513
    0x26b2f01: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x26b2f06: mov    rdi,r15
    0x26b2f09: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2f0e: mov    rsi,QWORD PTR [rax+0x70]
    0x26b2f12: lea    rbp,[rsp+0x8]
    0x26b2f17: mov    rdi,rbp
    0x26b2f1a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x26b2f1f: mov    rdi,QWORD PTR [rsp]
    0x26b2f23: mov    rsi,rbp
    0x26b2f26: mov    rdx,r12
    0x26b2f29: call   1e36790 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x26b2f2e: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b2f33: mov    rbp,rax
    0x26b2f36: mov    rdi,rbx
    0x26b2f39: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2f3e: mov    esi,DWORD PTR [rax]
    0x26b2f40: mov    rdi,rbp
    0x26b2f43: call   1e51630 <GameCore::Barbarian::Manager::GetRaidScoreForTribe(int) const@plt>
    0x26b2f48: mov    ebx,eax
    0x26b2f4a: mov    rdi,r14
    0x26b2f4d: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2f52: xor    ecx,ecx
    0x26b2f54: cmp    ebx,DWORD PTR [rax]
    0x26b2f56: setl   cl
    0x26b2f59: lea    ebp,[rcx+rcx*1]
    0x26b2f5c: add    ebp,0x1
    0x26b2f5f: mov    eax,ebp
    0x26b2f61: add    rsp,0x18
    0x26b2f65: pop    rbx
    0x26b2f66: pop    r12
    0x26b2f68: pop    r13
    0x26b2f6a: pop    r14
    0x26b2f6c: pop    r15
    0x26b2f6e: pop    rbp
    0x26b2f6f: ret
    */
    throw "TODO: reconstruct 0x26b2e20";
}
// XP2 pending 0x26b2f70
const char * GameCore::AI::BehaviorTree::BarbarianRaidingScoreNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b2f70: push   rbp
    0x26b2f71: push   r15
    0x26b2f73: push   r14
    0x26b2f75: push   r12
    0x26b2f77: push   rbx
    0x26b2f78: mov    r14,rcx
    0x26b2f7b: mov    rbx,rdi
    0x26b2f7e: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b2f83: mov    rbp,rax
    0x26b2f86: mov    rdi,rbx
    0x26b2f89: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2f8e: mov    r15d,0xffffffff
    0x26b2f94: mov    r12d,0xffffffff
    0x26b2f9a: test   rax,rax
    0x26b2f9d: je     26b2fb4
    0x26b2f9f: mov    rdi,rbx
    0x26b2fa2: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fa7: mov    esi,DWORD PTR [rax]
    0x26b2fa9: mov    rdi,rbp
    0x26b2fac: call   1e51630 <GameCore::Barbarian::Manager::GetRaidScoreForTribe(int) const@plt>
    0x26b2fb1: mov    r12d,eax
    0x26b2fb4: mov    rdi,rbx
    0x26b2fb7: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fbc: test   rax,rax
    0x26b2fbf: je     26b2fcc
    0x26b2fc1: mov    rdi,rbx
    0x26b2fc4: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fc9: mov    r15d,DWORD PTR [rax]
    0x26b2fcc: add    rbx,0x10
    0x26b2fd0: mov    rdi,rbx
    0x26b2fd3: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fd8: test   rax,rax
    0x26b2fdb: je     26b2fea
    0x26b2fdd: mov    rdi,rbx
    0x26b2fe0: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fe5: mov    r8d,DWORD PTR [rax]
    0x26b2fe8: jmp    26b2ff0
    0x26b2fea: mov    r8d,0xffffffff
    0x26b2ff0: lea    rsi,[rip+0x850cba]        # 2f03cb1 <typeinfo name for GameCore::Unit::IManager+0x61>
    0x26b2ff7: xor    eax,eax
    0x26b2ff9: mov    rdi,r14
    0x26b2ffc: mov    edx,r15d
    0x26b2fff: mov    ecx,r12d
    0x26b3002: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b3007: mov    rdi,r14
    0x26b300a: pop    rbx
    0x26b300b: pop    r12
    0x26b300d: pop    r14
    0x26b300f: pop    r15
    0x26b3011: pop    rbp
    0x26b3012: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26b2f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRecruitNode
// XP2 pending 0x26b2ac0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BarbarianRecruitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b2ac0: push   rbp
    0x26b2ac1: push   r15
    0x26b2ac3: push   r14
    0x26b2ac5: push   r13
    0x26b2ac7: push   r12
    0x26b2ac9: push   rbx
    0x26b2aca: sub    rsp,0x78
    0x26b2ace: mov    r15,r8
    0x26b2ad1: mov    r14,rcx
    0x26b2ad4: mov    r13,rdi
    0x26b2ad7: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2adc: test   rax,rax
    0x26b2adf: je     26b2bb0
    0x26b2ae5: lea    rbx,[r13+0x10]
    0x26b2ae9: mov    rdi,rbx
    0x26b2aec: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2af1: xor    ebp,ebp
    0x26b2af3: mov    ecx,0x0
    0x26b2af8: test   rax,rax
    0x26b2afb: je     26b2b07
    0x26b2afd: mov    rdi,rbx
    0x26b2b00: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b05: mov    ecx,DWORD PTR [rax]
    0x26b2b07: mov    DWORD PTR [rsp+0x14],ecx
    0x26b2b0b: lea    rbx,[r13+0x20]
    0x26b2b0f: mov    rdi,rbx
    0x26b2b12: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b17: test   rax,rax
    0x26b2b1a: je     26b2b26
    0x26b2b1c: mov    rdi,rbx
    0x26b2b1f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b24: mov    ebp,DWORD PTR [rax]
    0x26b2b26: mov    DWORD PTR [rsp+0x10],ebp
    0x26b2b2a: lea    rbx,[r13+0x30]
    0x26b2b2e: mov    rdi,rbx
    0x26b2b31: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b36: xor    ebp,ebp
    0x26b2b38: mov    ecx,0x0
    0x26b2b3d: test   rax,rax
    0x26b2b40: je     26b2b4c
    0x26b2b42: mov    rdi,rbx
    0x26b2b45: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b4a: mov    ecx,DWORD PTR [rax]
    0x26b2b4c: mov    DWORD PTR [rsp+0xc],ecx
    0x26b2b50: lea    rbx,[r13+0x40]
    0x26b2b54: mov    rdi,rbx
    0x26b2b57: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b5c: test   rax,rax
    0x26b2b5f: je     26b2b6b
    0x26b2b61: mov    rdi,rbx
    0x26b2b64: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b69: mov    ebp,DWORD PTR [rax]
    0x26b2b6b: mov    DWORD PTR [rsp+0x8],ebp
    0x26b2b6f: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x26b2b74: mov    QWORD PTR [rsp+0x18],rax
    0x26b2b79: mov    rdi,r13
    0x26b2b7c: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b81: mov    ebp,DWORD PTR [rax]
    0x26b2b83: mov    rdi,r15
    0x26b2b86: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2b8b: mov    r12d,DWORD PTR [rax+0x34]
    0x26b2b8f: lea    rbx,[r13+0x50]
    0x26b2b93: mov    rdi,rbx
    0x26b2b96: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2b9b: test   rax,rax
    0x26b2b9e: je     26b2bbb
    0x26b2ba0: mov    rdi,rbx
    0x26b2ba3: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2ba8: cmp    BYTE PTR [rax],0x0
    0x26b2bab: setne  al
    0x26b2bae: jmp    26b2bbd
    0x26b2bb0: mov    r15d,0x4
    0x26b2bb6: jmp    26b2d78
    0x26b2bbb: xor    eax,eax
    0x26b2bbd: movzx  eax,al
    0x26b2bc0: lea    rdx,[rsp+0x14]
    0x26b2bc5: lea    rcx,[rsp+0x10]
    0x26b2bca: lea    r8,[rsp+0xc]
    0x26b2bcf: lea    r9,[rsp+0x8]
    0x26b2bd4: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2bd9: mov    esi,ebp
    0x26b2bdb: push   rax
    0x26b2bdc: push   r12
    0x26b2bde: call   1f2bc80 <GameCore::Barbarian::Manager::AdjustForceNeeded(int, unsigned int&, unsigned int&, unsigned int&, unsigned int&, GameCore::HandicapTypes, bool) const@plt>
    0x26b2be3: add    rsp,0x10
    0x26b2be7: mov    rdi,r13
    0x26b2bea: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2bef: mov    ebp,DWORD PTR [rax]
    0x26b2bf1: mov    rdi,r15
    0x26b2bf4: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2bf9: mov    r12d,DWORD PTR [rax+0x34]
    0x26b2bfd: mov    rdi,rbx
    0x26b2c00: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2c05: test   rax,rax
    0x26b2c08: je     26b2c1a
    0x26b2c0a: mov    rdi,rbx
    0x26b2c0d: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2c12: cmp    BYTE PTR [rax],0x0
    0x26b2c15: setne  al
    0x26b2c18: jmp    26b2c1c
    0x26b2c1a: xor    eax,eax
    0x26b2c1c: movzx  ecx,al
    0x26b2c1f: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2c24: mov    esi,ebp
    0x26b2c26: mov    edx,r12d
    0x26b2c29: call   1eb93c0 <GameCore::Barbarian::Manager::GetAttackForceForTribe(int, GameCore::HandicapTypes, bool) const@plt>
    0x26b2c2e: mov    rbx,rax
    0x26b2c31: mov    rdi,r13
    0x26b2c34: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2c39: mov    esi,DWORD PTR [rax]
    0x26b2c3b: mov    edx,DWORD PTR [rsp+0x14]
    0x26b2c3f: mov    ecx,DWORD PTR [rsp+0x10]
    0x26b2c43: mov    r8d,DWORD PTR [rsp+0xc]
    0x26b2c48: mov    r9d,DWORD PTR [rsp+0x8]
    0x26b2c4d: sub    rsp,0x8
    0x26b2c51: lea    rdi,[rsp+0x40]
    0x26b2c56: push   rbx
    0x26b2c57: call   1f1a750 <GameCore::AI::BehaviorTree::BarbarianRecruiter::BarbarianRecruiter(int, unsigned int, unsigned int, unsigned int, unsigned int, GameCore::Definition::BarbarianAttackForce const*)@plt>
    0x26b2c5c: add    rsp,0x10
    0x26b2c60: mov    rdi,r14
    0x26b2c63: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26b2c68: mov    rbx,rax
    0x26b2c6b: mov    rdi,r15
    0x26b2c6e: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x26b2c73: mov    ebp,eax
    0x26b2c75: mov    rdi,r15
    0x26b2c78: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b2c7d: lea    rcx,[rsp+0x38]
    0x26b2c82: xor    r8d,r8d
    0x26b2c85: xor    r9d,r9d
    0x26b2c88: mov    rdi,rbx
    0x26b2c8b: mov    esi,ebp
    0x26b2c8d: mov    edx,eax
    0x26b2c8f: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x26b2c94: lea    rdi,[rsp+0x20]
    0x26b2c99: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b2c9e: mov    rdi,r14
    0x26b2ca1: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26b2ca6: mov    rbx,rax
    0x26b2ca9: mov    rdi,r15
    0x26b2cac: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b2cb1: lea    rdx,[rsp+0x20]
    0x26b2cb6: mov    rdi,rbx
    0x26b2cb9: mov    esi,eax
    0x26b2cbb: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26b2cc0: lea    rdi,[rsp+0x20]
    0x26b2cc5: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2cca: test   eax,eax
    0x26b2ccc: je     26b2d3b
    0x26b2cce: mov    rdi,r15
    0x26b2cd1: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26b2cd6: mov    r12,rax
    0x26b2cd9: mov    r15d,0x1
    0x26b2cdf: test   r12,r12
    0x26b2ce2: je     26b2d64
    0x26b2ce8: lea    rbx,[rsp+0x20]
    0x26b2ced: mov    rdi,rbx
    0x26b2cf0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b2cf5: mov    rbp,rax
    0x26b2cf8: mov    rdi,rbx
    0x26b2cfb: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b2d00: mov    rbx,rax
    0x26b2d03: cmp    rbp,rbx
    0x26b2d06: je     26b2d64
    0x26b2d08: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b2d10: mov    rdi,r14
    0x26b2d13: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b2d18: mov    esi,DWORD PTR [rbp+0x0]
    0x26b2d1b: mov    rdi,rax
    0x26b2d1e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b2d23: xor    edx,edx
    0x26b2d25: mov    rdi,r12
    0x26b2d28: mov    rsi,rax
    0x26b2d2b: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x26b2d30: add    rbp,0x4
    0x26b2d34: cmp    rbx,rbp
    0x26b2d37: jne    26b2d10
    0x26b2d39: jmp    26b2d64
    0x26b2d3b: mov    rdi,r13
    0x26b2d3e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2d43: mov    ebx,DWORD PTR [rax]
    0x26b2d45: lea    rdi,[rsp+0x38]
    0x26b2d4a: call   1e77010 <GameCore::AI::BehaviorTree::BarbarianRecruiter::GetNeededUnitTags()@plt>
    0x26b2d4f: mov    r15d,0x2
    0x26b2d55: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2d5a: mov    esi,ebx
    0x26b2d5c: mov    rdx,rax
    0x26b2d5f: call   1ed51a0 <GameCore::Barbarian::Manager::SetNeededSpawns(int, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26b2d64: lea    rdi,[rsp+0x20]
    0x26b2d69: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2d6e: lea    rdi,[rsp+0x38]
    0x26b2d73: call   1f92390 <GameCore::AI::BehaviorTree::BarbarianRecruiter::~BarbarianRecruiter()@plt>
    0x26b2d78: mov    eax,r15d
    0x26b2d7b: add    rsp,0x78
    0x26b2d7f: pop    rbx
    0x26b2d80: pop    r12
    0x26b2d82: pop    r13
    0x26b2d84: pop    r14
    0x26b2d86: pop    r15
    0x26b2d88: pop    rbp
    0x26b2d89: ret
    0x26b2d8a: jmp    26b2d98
    0x26b2d8c: mov    rbx,rax
    0x26b2d8f: jmp    26b2da5
    0x26b2d91: jmp    26b2d98
    0x26b2d93: mov    rbx,rax
    0x26b2d96: jmp    26b2da5
    0x26b2d98: mov    rbx,rax
    0x26b2d9b: lea    rdi,[rsp+0x20]
    0x26b2da0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2da5: lea    rdi,[rsp+0x38]
    0x26b2daa: call   1f92390 <GameCore::AI::BehaviorTree::BarbarianRecruiter::~BarbarianRecruiter()@plt>
    0x26b2daf: mov    rdi,rbx
    0x26b2db2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b2ac0";
}
// XP2 pending 0x26b2dc0
const char * GameCore::AI::BehaviorTree::BarbarianRecruitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b2dc0: push   rbp
    0x26b2dc1: push   r14
    0x26b2dc3: push   rbx
    0x26b2dc4: mov    rbx,rcx
    0x26b2dc7: mov    r14d,esi
    0x26b2dca: mov    rbp,rdi
    0x26b2dcd: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2dd2: test   rax,rax
    0x26b2dd5: je     26b2de3
    0x26b2dd7: mov    rdi,rbp
    0x26b2dda: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2ddf: mov    edx,DWORD PTR [rax]
    0x26b2de1: jmp    26b2de8
    0x26b2de3: mov    edx,0xffffffff
    0x26b2de8: cmp    r14d,0x1
    0x26b2dec: lea    rax,[rip+0x85d30f]        # 2f10102 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x142>
    0x26b2df3: lea    rcx,[rip+0x850eaf]        # 2f03ca9 <typeinfo name for GameCore::Unit::IManager+0x59>
    0x26b2dfa: cmove  rcx,rax
    0x26b2dfe: lea    rsi,[rip+0x850e97]        # 2f03c9c <typeinfo name for GameCore::Unit::IManager+0x4c>
    0x26b2e05: xor    eax,eax
    0x26b2e07: mov    rdi,rbx
    0x26b2e0a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b2e0f: mov    rdi,rbx
    0x26b2e12: pop    rbx
    0x26b2e13: pop    r14
    0x26b2e15: pop    rbp
    0x26b2e16: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26b2dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRecruiter
// XP2 pending 0x26b34e0
GameCore::AI::BehaviorTree::BarbarianRecruiter::~BarbarianRecruiter() {
    /* XP2 assembly
    0x26b34e0: mov    rax,QWORD PTR [rip+0x1453ee9]        # 3b073d0 <vtable for GameCore::AI::BehaviorTree::BarbarianRecruiter+0x54060>
    0x26b34e7: add    rax,0x10
    0x26b34eb: mov    QWORD PTR [rdi],rax
    0x26b34ee: add    rdi,0x28
    0x26b34f2: jmp    1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26b34e0";
}
// XP2 pending 0x26b3460
GameCore::AI::BehaviorTree::BarbarianRecruiter::BarbarianRecruiter(int tribe, uint melee, uint ranged, uint siege, uint support, GameCore::Definition::BarbarianAttackForceReference def) {
    /* XP2 assembly
    0x26b3460: push   rbp
    0x26b3461: push   r15
    0x26b3463: push   r14
    0x26b3465: push   r13
    0x26b3467: push   r12
    0x26b3469: push   rbx
    0x26b346a: push   rax
    0x26b346b: mov    DWORD PTR [rsp+0x4],r9d
    0x26b3470: mov    r15d,r8d
    0x26b3473: mov    r12d,ecx
    0x26b3476: mov    r13d,edx
    0x26b3479: mov    ebx,esi
    0x26b347b: mov    rbp,rdi
    0x26b347e: mov    r14,QWORD PTR [rsp+0x40]
    0x26b3483: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x26b3488: mov    rax,QWORD PTR [rip+0x1453f41]        # 3b073d0 <vtable for GameCore::AI::BehaviorTree::BarbarianRecruiter+0x54060>
    0x26b348f: add    rax,0x10
    0x26b3493: mov    QWORD PTR [rbp+0x0],rax
    0x26b3497: mov    DWORD PTR [rbp+0x8],ebx
    0x26b349a: mov    DWORD PTR [rbp+0xc],r13d
    0x26b349e: mov    DWORD PTR [rbp+0x10],r12d
    0x26b34a2: mov    DWORD PTR [rbp+0x14],r15d
    0x26b34a6: mov    eax,DWORD PTR [rsp+0x4]
    0x26b34aa: mov    DWORD PTR [rbp+0x18],eax
    0x26b34ad: mov    QWORD PTR [rbp+0x20],r14
    0x26b34b1: add    rbp,0x28
    0x26b34b5: mov    rdi,rbp
    0x26b34b8: add    rsp,0x8
    0x26b34bc: pop    rbx
    0x26b34bd: pop    r12
    0x26b34bf: pop    r13
    0x26b34c1: pop    r14
    0x26b34c3: pop    r15
    0x26b34c5: pop    rbp
    0x26b34c6: jmp    1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x26b3460";
}
// XP2 pending 0x26b2420
bool GameCore::AI::BehaviorTree::BarbarianRecruiter::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x26b2420: push   rbp
    0x26b2421: push   r15
    0x26b2423: push   r14
    0x26b2425: push   r13
    0x26b2427: push   r12
    0x26b2429: push   rbx
    0x26b242a: sub    rsp,0xa8
    0x26b2431: mov    r15,rsi
    0x26b2434: mov    rbp,rdi
    0x26b2437: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b243c: mov    esi,DWORD PTR [rbp+0x8]
    0x26b243f: mov    rdi,rax
    0x26b2442: call   1f609d0 <GameCore::Barbarian::Manager::GetTribeType(int) const@plt>
    0x26b2447: mov    ebx,eax
    0x26b2449: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x26b244e: mov    rdi,rax
    0x26b2451: mov    esi,ebx
    0x26b2453: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x26b2458: mov    rdi,rax
    0x26b245b: call   1e1b4d0 <GameCore::Definition::BarbarianTribeName::GetTribeTypeReference() const@plt>
    0x26b2460: mov    rbx,rax
    0x26b2463: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b2467: test   rdi,rdi
    0x26b246a: je     26b2473
    0x26b246c: call   1f4fc10 <GameCore::Definition::BarbarianAttackForce::GetMeleeTag() const@plt>
    0x26b2471: jmp    26b247b
    0x26b2473: mov    rdi,rbx
    0x26b2476: call   1f9d6c0 <GameCore::Definition::BarbarianTribe::GetMeleeTag() const@plt>
    0x26b247b: mov    QWORD PTR [rsp+0x30],rax
    0x26b2480: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b2484: test   rdi,rdi
    0x26b2487: je     26b2490
    0x26b2489: call   1e30430 <GameCore::Definition::BarbarianAttackForce::GetRangeTag() const@plt>
    0x26b248e: jmp    26b2498
    0x26b2490: mov    rdi,rbx
    0x26b2493: call   1e69ee0 <GameCore::Definition::BarbarianTribe::GetRangedTag() const@plt>
    0x26b2498: mov    QWORD PTR [rsp+0x28],rax
    0x26b249d: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b24a1: test   rdi,rdi
    0x26b24a4: je     26b24ad
    0x26b24a6: call   1f74810 <GameCore::Definition::BarbarianAttackForce::GetSiegeTag() const@plt>
    0x26b24ab: jmp    26b24b5
    0x26b24ad: mov    rdi,rbx
    0x26b24b0: call   1e89d40 <GameCore::Definition::BarbarianTribe::GetSiegeTag() const@plt>
    0x26b24b5: mov    QWORD PTR [rsp+0x18],rax
    0x26b24ba: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b24be: test   rdi,rdi
    0x26b24c1: je     26b24ca
    0x26b24c3: call   1e91a20 <GameCore::Definition::BarbarianAttackForce::GetSupportTag() const@plt>
    0x26b24c8: jmp    26b24d2
    0x26b24ca: mov    rdi,rbx
    0x26b24cd: call   1ef2650 <GameCore::Definition::BarbarianTribe::GetSupportTag() const@plt>
    0x26b24d2: mov    QWORD PTR [rsp+0x20],rax
    0x26b24d7: lea    rbx,[rsp+0x80]
    0x26b24df: mov    rdi,rbx
    0x26b24e2: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b24e7: mov    esi,DWORD PTR [rbp+0xc]
    0x26b24ea: mov    rdi,rbx
    0x26b24ed: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b24f2: lea    rdi,[rsp+0x68]
    0x26b24f7: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b24fc: mov    esi,DWORD PTR [rbp+0x10]
    0x26b24ff: lea    rdi,[rsp+0x68]
    0x26b2504: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b2509: lea    rdi,[rsp+0x50]
    0x26b250e: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b2513: mov    esi,DWORD PTR [rbp+0x14]
    0x26b2516: lea    rdi,[rsp+0x50]
    0x26b251b: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b2520: lea    rdi,[rsp+0x38]
    0x26b2525: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b252a: mov    esi,DWORD PTR [rbp+0x18]
    0x26b252d: lea    rdi,[rsp+0x38]
    0x26b2532: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b2537: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x26b253c: mov    QWORD PTR [rsp+0x8],rax
    0x26b2541: mov    rdi,r15
    0x26b2544: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b2549: mov    r12,rax
    0x26b254c: mov    QWORD PTR [rsp+0x98],r15
    0x26b2554: mov    rdi,r15
    0x26b2557: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b255c: mov    QWORD PTR [rsp+0xa0],rax
    0x26b2564: cmp    r12,rax
    0x26b2567: je     26b2847
    0x26b256d: lea    r15,[rsp+0x50]
    0x26b2572: lea    r14,[rsp+0x38]
    0x26b2577: mov    QWORD PTR [rsp+0x10],rbp
    0x26b257c: nop    DWORD PTR [rax+0x0]
    0x26b2580: mov    rdi,QWORD PTR [r12]
    0x26b2584: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x26b2589: cmp    eax,DWORD PTR [rbp+0x8]
    0x26b258c: jne    26b2830
    0x26b2592: mov    rdi,QWORD PTR [r12]
    0x26b2596: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26b259b: mov    rdi,rax
    0x26b259e: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x26b25a3: mov    ebp,eax
    0x26b25a5: cmp    QWORD PTR [rsp+0x30],0x0
    0x26b25ab: je     26b25e0
    0x26b25ad: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b25b2: mov    esi,ebp
    0x26b25b4: mov    rdx,QWORD PTR [rsp+0x30]
    0x26b25b9: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b25be: test   al,al
    0x26b25c0: je     26b25e0
    0x26b25c2: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b25c7: mov    esi,ebp
    0x26b25c9: lea    rdx,[rip+0x8516bf]        # 2f03c8f <typeinfo name for GameCore::Unit::IManager+0x3f>
    0x26b25d0: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b25d5: test   al,al
    0x26b25d7: je     26b26c4
    0x26b25dd: nop    DWORD PTR [rax]
    0x26b25e0: cmp    QWORD PTR [rsp+0x28],0x0
    0x26b25e6: je     26b2630
    0x26b25e8: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b25ed: mov    esi,ebp
    0x26b25ef: mov    rdx,QWORD PTR [rsp+0x28]
    0x26b25f4: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b25f9: test   al,al
    0x26b25fb: je     26b2630
    0x26b25fd: lea    rbx,[rsp+0x68]
    0x26b2602: mov    rdi,rbx
    0x26b2605: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b260a: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b260f: cmp    eax,DWORD PTR [rcx+0x10]
    0x26b2612: jae    26b26f2
    0x26b2618: mov    rdi,rbx
    0x26b261b: mov    rsi,r12
    0x26b261e: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b2623: jmp    26b2830
    0x26b2628: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b2630: cmp    QWORD PTR [rsp+0x20],0x0
    0x26b2636: je     26b2676
    0x26b2638: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b263d: mov    esi,ebp
    0x26b263f: mov    rdx,QWORD PTR [rsp+0x20]
    0x26b2644: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b2649: test   al,al
    0x26b264b: je     26b2676
    0x26b264d: mov    rbx,r14
    0x26b2650: mov    rdi,rbx
    0x26b2653: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2658: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b265d: cmp    eax,DWORD PTR [rcx+0x18]
    0x26b2660: jae    26b274a
    0x26b2666: mov    rdi,rbx
    0x26b2669: mov    rsi,r12
    0x26b266c: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b2671: jmp    26b2830
    0x26b2676: cmp    QWORD PTR [rsp+0x18],0x0
    0x26b267c: je     26b2830
    0x26b2682: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b2687: mov    esi,ebp
    0x26b2689: mov    rdx,QWORD PTR [rsp+0x18]
    0x26b268e: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b2693: test   al,al
    0x26b2695: je     26b2830
    0x26b269b: mov    rbx,r15
    0x26b269e: mov    rdi,rbx
    0x26b26a1: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b26a6: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b26ab: cmp    eax,DWORD PTR [rcx+0x14]
    0x26b26ae: jae    26b27e3
    0x26b26b4: mov    rdi,rbx
    0x26b26b7: mov    rsi,r12
    0x26b26ba: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b26bf: jmp    26b2830
    0x26b26c4: lea    rbx,[rsp+0x80]
    0x26b26cc: mov    rdi,rbx
    0x26b26cf: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b26d4: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b26d9: cmp    eax,DWORD PTR [rcx+0xc]
    0x26b26dc: jae    26b279a
    0x26b26e2: mov    rdi,rbx
    0x26b26e5: mov    rsi,r12
    0x26b26e8: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b26ed: jmp    26b2830
    0x26b26f2: mov    rdi,rbx
    0x26b26f5: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b26fa: mov    rbp,rax
    0x26b26fd: mov    rdi,rbx
    0x26b2700: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b2705: mov    r13,rax
    0x26b2708: cmp    rbp,r13
    0x26b270b: je     26b2830
    0x26b2711: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b2720: mov    rdi,QWORD PTR [r12]
    0x26b2724: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2729: mov    ebx,eax
    0x26b272b: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b272f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2734: cmp    ebx,eax
    0x26b2736: jl     26b2823
    0x26b273c: add    rbp,0x8
    0x26b2740: cmp    r13,rbp
    0x26b2743: jne    26b2720
    0x26b2745: jmp    26b2830
    0x26b274a: mov    rdi,rbx
    0x26b274d: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b2752: mov    rbp,rax
    0x26b2755: mov    rdi,rbx
    0x26b2758: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b275d: mov    r13,rax
    0x26b2760: cmp    rbp,r13
    0x26b2763: je     26b2830
    0x26b2769: nop    DWORD PTR [rax+0x0]
    0x26b2770: mov    rdi,QWORD PTR [r12]
    0x26b2774: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2779: mov    ebx,eax
    0x26b277b: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b277f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2784: cmp    ebx,eax
    0x26b2786: jl     26b2823
    0x26b278c: add    rbp,0x8
    0x26b2790: cmp    r13,rbp
    0x26b2793: jne    26b2770
    0x26b2795: jmp    26b2830
    0x26b279a: mov    rdi,rbx
    0x26b279d: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b27a2: mov    rbp,rax
    0x26b27a5: mov    rdi,rbx
    0x26b27a8: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b27ad: mov    r13,rax
    0x26b27b0: cmp    rbp,r13
    0x26b27b3: je     26b2830
    0x26b27b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b27c0: mov    rdi,QWORD PTR [r12]
    0x26b27c4: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b27c9: mov    ebx,eax
    0x26b27cb: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b27cf: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b27d4: cmp    ebx,eax
    0x26b27d6: jl     26b2823
    0x26b27d8: add    rbp,0x8
    0x26b27dc: cmp    r13,rbp
    0x26b27df: jne    26b27c0
    0x26b27e1: jmp    26b2830
    0x26b27e3: mov    rdi,rbx
    0x26b27e6: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b27eb: mov    rbp,rax
    0x26b27ee: mov    rdi,rbx
    0x26b27f1: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b27f6: mov    r13,rax
    0x26b27f9: cmp    rbp,r13
    0x26b27fc: je     26b2830
    0x26b27fe: xchg   ax,ax
    0x26b2800: mov    rdi,QWORD PTR [r12]
    0x26b2804: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2809: mov    ebx,eax
    0x26b280b: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b280f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2814: cmp    ebx,eax
    0x26b2816: jl     26b2823
    0x26b2818: add    rbp,0x8
    0x26b281c: cmp    r13,rbp
    0x26b281f: jne    26b2800
    0x26b2821: jmp    26b2830
    0x26b2823: mov    rax,QWORD PTR [r12]
    0x26b2827: mov    QWORD PTR [rbp+0x0],rax
    0x26b282b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b2830: add    r12,0x8
    0x26b2834: cmp    r12,QWORD PTR [rsp+0xa0]
    0x26b283c: mov    rbp,QWORD PTR [rsp+0x10]
    0x26b2841: jne    26b2580
    0x26b2847: lea    rdi,[rsp+0x80]
    0x26b284f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2854: cmp    eax,DWORD PTR [rbp+0xc]
    0x26b2857: jb     26b288a
    0x26b2859: lea    rdi,[rsp+0x68]
    0x26b285e: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2863: cmp    eax,DWORD PTR [rbp+0x10]
    0x26b2866: jb     26b288a
    0x26b2868: lea    rdi,[rsp+0x38]
    0x26b286d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2872: cmp    eax,DWORD PTR [rbp+0x18]
    0x26b2875: jb     26b288a
    0x26b2877: lea    rdi,[rsp+0x50]
    0x26b287c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2881: cmp    eax,DWORD PTR [rbp+0x14]
    0x26b2884: jae    26b29ba
    0x26b288a: lea    r14,[rbp+0x28]
    0x26b288e: mov    rdi,r14
    0x26b2891: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2896: test   eax,eax
    0x26b2898: jne    26b2979
    0x26b289e: mov    esi,DWORD PTR [rbp+0x10]
    0x26b28a1: add    esi,DWORD PTR [rbp+0xc]
    0x26b28a4: add    esi,DWORD PTR [rbp+0x14]
    0x26b28a7: add    esi,DWORD PTR [rbp+0x18]
    0x26b28aa: mov    rdi,r14
    0x26b28ad: call   1edb2a0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b28b2: mov    rdi,rsp
    0x26b28b5: mov    rsi,QWORD PTR [rsp+0x30]
    0x26b28ba: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b28bf: mov    ebx,DWORD PTR [rbp+0xc]
    0x26b28c2: lea    rdi,[rsp+0x80]
    0x26b28ca: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b28cf: sub    ebx,eax
    0x26b28d1: mov    rsi,rsp
    0x26b28d4: mov    rdi,r14
    0x26b28d7: mov    edx,ebx
    0x26b28d9: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b28de: mov    rdi,rsp
    0x26b28e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b28e6: mov    rdi,rsp
    0x26b28e9: mov    rsi,QWORD PTR [rsp+0x28]
    0x26b28ee: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b28f3: mov    ebx,DWORD PTR [rbp+0x10]
    0x26b28f6: lea    rdi,[rsp+0x68]
    0x26b28fb: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2900: sub    ebx,eax
    0x26b2902: mov    rsi,rsp
    0x26b2905: mov    rdi,r14
    0x26b2908: mov    edx,ebx
    0x26b290a: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b290f: mov    rdi,rsp
    0x26b2912: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2917: mov    rdi,rsp
    0x26b291a: mov    rsi,QWORD PTR [rsp+0x18]
    0x26b291f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b2924: mov    ebx,DWORD PTR [rbp+0x14]
    0x26b2927: lea    rdi,[rsp+0x50]
    0x26b292c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2931: sub    ebx,eax
    0x26b2933: mov    rsi,rsp
    0x26b2936: mov    rdi,r14
    0x26b2939: mov    edx,ebx
    0x26b293b: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b2940: mov    rdi,rsp
    0x26b2943: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2948: mov    rdi,rsp
    0x26b294b: mov    rsi,QWORD PTR [rsp+0x20]
    0x26b2950: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b2955: mov    ebx,DWORD PTR [rbp+0x18]
    0x26b2958: lea    rdi,[rsp+0x38]
    0x26b295d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2962: sub    ebx,eax
    0x26b2964: mov    rsi,rsp
    0x26b2967: mov    rdi,r14
    0x26b296a: mov    edx,ebx
    0x26b296c: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b2971: mov    rdi,rsp
    0x26b2974: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2979: xor    ebx,ebx
    0x26b297b: lea    rdi,[rsp+0x38]
    0x26b2980: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2985: lea    rdi,[rsp+0x50]
    0x26b298a: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b298f: lea    rdi,[rsp+0x68]
    0x26b2994: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2999: lea    rdi,[rsp+0x80]
    0x26b29a1: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b29a6: mov    eax,ebx
    0x26b29a8: add    rsp,0xa8
    0x26b29af: pop    rbx
    0x26b29b0: pop    r12
    0x26b29b2: pop    r13
    0x26b29b4: pop    r14
    0x26b29b6: pop    r15
    0x26b29b8: pop    rbp
    0x26b29b9: ret
    0x26b29ba: lea    rsi,[rsp+0x80]
    0x26b29c2: mov    r14,QWORD PTR [rsp+0x98]
    0x26b29ca: mov    rdi,r14
    0x26b29cd: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26b29d2: lea    rbx,[rsp+0x68]
    0x26b29d7: mov    rdi,rbx
    0x26b29da: call   1f5a1a0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b29df: mov    rbp,rax
    0x26b29e2: mov    rdi,rbx
    0x26b29e5: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b29ea: mov    rdi,r14
    0x26b29ed: mov    rsi,rbp
    0x26b29f0: mov    edx,eax
    0x26b29f2: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x26b29f7: lea    rbx,[rsp+0x50]
    0x26b29fc: mov    rdi,rbx
    0x26b29ff: call   1f5a1a0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b2a04: mov    rbp,rax
    0x26b2a07: mov    rdi,rbx
    0x26b2a0a: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2a0f: mov    rdi,r14
    0x26b2a12: mov    rsi,rbp
    0x26b2a15: mov    edx,eax
    0x26b2a17: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x26b2a1c: lea    rbx,[rsp+0x38]
    0x26b2a21: mov    rdi,rbx
    0x26b2a24: call   1f5a1a0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b2a29: mov    rbp,rax
    0x26b2a2c: mov    rdi,rbx
    0x26b2a2f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2a34: mov    bl,0x1
    0x26b2a36: mov    rdi,r14
    0x26b2a39: mov    rsi,rbp
    0x26b2a3c: mov    edx,eax
    0x26b2a3e: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x26b2a43: jmp    26b297b
    0x26b2a48: jmp    26b2a54
    0x26b2a4a: jmp    26b2a89
    0x26b2a4c: jmp    26b2a54
    0x26b2a4e: jmp    26b2a89
    0x26b2a50: jmp    26b2a54
    0x26b2a52: jmp    26b2a89
    0x26b2a54: mov    rbx,rax
    0x26b2a57: mov    rdi,rsp
    0x26b2a5a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2a5f: jmp    26b2a8c
    0x26b2a61: jmp    26b2a89
    0x26b2a63: jmp    26b2a89
    0x26b2a65: jmp    26b2a89
    0x26b2a67: jmp    26b2a89
    0x26b2a69: mov    rbx,rax
    0x26b2a6c: jmp    26b2a96
    0x26b2a6e: mov    rbx,rax
    0x26b2a71: jmp    26b2a96
    0x26b2a73: mov    rbx,rax
    0x26b2a76: jmp    26b2aa0
    0x26b2a78: mov    rbx,rax
    0x26b2a7b: jmp    26b2aa0
    0x26b2a7d: mov    rbx,rax
    0x26b2a80: jmp    26b2aaa
    0x26b2a82: mov    rbx,rax
    0x26b2a85: jmp    26b2aaa
    0x26b2a87: jmp    26b2a89
    0x26b2a89: mov    rbx,rax
    0x26b2a8c: lea    rdi,[rsp+0x38]
    0x26b2a91: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2a96: lea    rdi,[rsp+0x50]
    0x26b2a9b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2aa0: lea    rdi,[rsp+0x68]
    0x26b2aa5: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2aaa: lea    rdi,[rsp+0x80]
    0x26b2ab2: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2ab7: mov    rdi,rbx
    0x26b2aba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b2420";
}
// XP2 pending 0x26b34d0
const GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList & GameCore::AI::BehaviorTree::BarbarianRecruiter::GetNeededUnitTags() {
    /* XP2 assembly
    0x26b34d0: lea    rax,[rdi+0x28]
    0x26b34d4: ret
    */
    throw "TODO: reconstruct 0x26b34d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianSpawnRateNode
// XP2 pending 0x26b3020
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BarbarianSpawnRateNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b3020: push   rax
    0x26b3021: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b3026: xor    ecx,ecx
    0x26b3028: test   rax,rax
    0x26b302b: sete   cl
    0x26b302e: lea    eax,[rcx+rcx*2]
    0x26b3031: add    eax,0x1
    0x26b3034: pop    rcx
    0x26b3035: ret
    */
    throw "TODO: reconstruct 0x26b3020";
}
// XP2 pending 0x26b3040
const char * GameCore::AI::BehaviorTree::BarbarianSpawnRateNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b3040: push   rbp
    0x26b3041: push   r15
    0x26b3043: push   r14
    0x26b3045: push   r12
    0x26b3047: push   rbx
    0x26b3048: mov    r14,rcx
    0x26b304b: mov    rbp,rdi
    0x26b304e: lea    rbx,[rbp+0x10]
    0x26b3052: mov    rdi,rbx
    0x26b3055: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b305a: mov    r15d,0xffffffff
    0x26b3060: mov    r12d,0xffffffff
    0x26b3066: test   rax,rax
    0x26b3069: je     26b3076
    0x26b306b: mov    rdi,rbx
    0x26b306e: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b3073: mov    r12d,DWORD PTR [rax]
    0x26b3076: mov    rdi,rbp
    0x26b3079: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b307e: test   rax,rax
    0x26b3081: je     26b308e
    0x26b3083: mov    rdi,rbp
    0x26b3086: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b308b: mov    r15d,DWORD PTR [rax]
    0x26b308e: lea    rsi,[rip+0x850c35]        # 2f03cca <typeinfo name for GameCore::Unit::IManager+0x7a>
    0x26b3095: xor    eax,eax
    0x26b3097: mov    rdi,r14
    0x26b309a: mov    edx,r15d
    0x26b309d: mov    ecx,r12d
    0x26b30a0: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b30a5: mov    rdi,r14
    0x26b30a8: pop    rbx
    0x26b30a9: pop    r12
    0x26b30ab: pop    r14
    0x26b30ad: pop    r15
    0x26b30af: pop    rbp
    0x26b30b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26b3040";
}
// XP2 pending 0x26b30c0
void GameCore::AI::BehaviorTree::BarbarianSpawnRateNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26b30c0: push   rbp
    0x26b30c1: push   r15
    0x26b30c3: push   r14
    0x26b30c5: push   r13
    0x26b30c7: push   r12
    0x26b30c9: push   rbx
    0x26b30ca: push   rax
    0x26b30cb: mov    r12,rsi
    0x26b30ce: mov    rbx,rdi
    0x26b30d1: lea    rbp,[rbx+0x10]
    0x26b30d5: mov    rdi,rbp
    0x26b30d8: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b30dd: test   rax,rax
    0x26b30e0: je     26b3132
    0x26b30e2: mov    rdi,rbp
    0x26b30e5: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b30ea: mov    r13d,DWORD PTR [rax]
    0x26b30ed: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x26b30f2: mov    r14,rax
    0x26b30f5: test   r13d,r13d
    0x26b30f8: js     26b3165
    0x26b30fa: mov    rdi,rbx
    0x26b30fd: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b3102: mov    r15d,DWORD PTR [rax]
    0x26b3105: mov    rdi,r12
    0x26b3108: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b310d: mov    r12d,DWORD PTR [rax+0x34]
    0x26b3111: lea    rbp,[rbx+0x20]
    0x26b3115: mov    rdi,rbp
    0x26b3118: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26b311d: test   rax,rax
    0x26b3120: je     26b3142
    0x26b3122: mov    rdi,rbp
    0x26b3125: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26b312a: cmp    BYTE PTR [rax],0x0
    0x26b312d: setne  al
    0x26b3130: jmp    26b3144
    0x26b3132: mov    r13d,0xffffffff
    0x26b3138: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x26b313d: mov    r14,rax
    0x26b3140: jmp    26b3165
    0x26b3142: xor    eax,eax
    0x26b3144: movzx  ecx,al
    0x26b3147: mov    rdi,r14
    0x26b314a: mov    esi,r15d
    0x26b314d: mov    edx,r12d
    0x26b3150: call   1eb93c0 <GameCore::Barbarian::Manager::GetAttackForceForTribe(int, GameCore::HandicapTypes, bool) const@plt>
    0x26b3155: test   rax,rax
    0x26b3158: je     26b3165
    0x26b315a: mov    rdi,rax
    0x26b315d: call   1f96070 <GameCore::Definition::BarbarianAttackForce::GetSpawnRate() const@plt>
    0x26b3162: mov    r13d,eax
    0x26b3165: mov    rdi,rbx
    0x26b3168: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b316d: mov    esi,DWORD PTR [rax]
    0x26b316f: mov    rdi,r14
    0x26b3172: mov    edx,r13d
    0x26b3175: add    rsp,0x8
    0x26b3179: pop    rbx
    0x26b317a: pop    r12
    0x26b317c: pop    r13
    0x26b317e: pop    r14
    0x26b3180: pop    r15
    0x26b3182: pop    rbp
    0x26b3183: jmp    1fa9d30 <GameCore::Barbarian::Manager::ChangeSpawnRate(int, int)@plt>
    */
    throw "TODO: reconstruct 0x26b30c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NotifyOwnerNode
// XP2 pending 0x26b23b0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::NotifyOwnerNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b23b0: mov    eax,0x1
    0x26b23b5: ret
    */
    throw "TODO: reconstruct 0x26b23b0";
}
// XP2 pending 0x26b23c0
const char * GameCore::AI::BehaviorTree::NotifyOwnerNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b23c0: lea    rax,[rip+0x74a98b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26b23c7: ret
    */
    throw "TODO: reconstruct 0x26b23c0";
}
// XP2 pending 0x26b23d0
void GameCore::AI::BehaviorTree::NotifyOwnerNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26b23d0: push   rbp
    0x26b23d1: push   r14
    0x26b23d3: push   rbx
    0x26b23d4: mov    rbx,rcx
    0x26b23d7: mov    r14,rsi
    0x26b23da: mov    rbp,rdi
    0x26b23dd: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b23e2: test   rax,rax
    0x26b23e5: je     26b23f3
    0x26b23e7: mov    rdi,rbp
    0x26b23ea: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b23ef: mov    ebp,DWORD PTR [rax]
    0x26b23f1: jmp    26b23f5
    0x26b23f3: xor    ebp,ebp
    0x26b23f5: mov    rdi,rbx
    0x26b23f8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26b23fd: lea    rbx,[rax+0x288]
    0x26b2404: mov    rdi,r14
    0x26b2407: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x26b240c: mov    rdi,rbx
    0x26b240f: mov    esi,eax
    0x26b2411: mov    edx,ebp
    0x26b2413: pop    rbx
    0x26b2414: pop    r14
    0x26b2416: pop    rbp
    0x26b2417: jmp    1fa0aa0 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(unsigned int, int)@plt>
    */
    throw "TODO: reconstruct 0x26b23d0";
}
#endif // XP2 scaffold
