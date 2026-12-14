
#if 0 // XP2 scaffold
// GameCore::AI::MayhemTracker
// XP2 pending 0x20f46c0
GameCore::AI::MayhemTracker::MayhemTracker() {
    /* XP2 assembly
    0x20f46c0: mov    DWORD PTR [rdi],0x0
    0x20f46c6: ret
    */
    throw "TODO: reconstruct 0x20f46c0";
}
// XP2 pending 0x20f46d0
GameCore::AI::MayhemTracker::~MayhemTracker() {
    /* XP2 assembly
    0x20f46d0: ret
    */
    throw "TODO: reconstruct 0x20f46d0";
}
// XP2 pending 0x20f46e0
void GameCore::AI::MayhemTracker::Reset(GameCore::AI::GlobalAi & globalAi) {
    /* XP2 assembly
    0x20f46e0: push   r14
    0x20f46e2: push   rbx
    0x20f46e3: push   rax
    0x20f46e4: mov    DWORD PTR [rdi],0x0
    0x20f46ea: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f46ef: mov    rbx,QWORD PTR [rax]
    0x20f46f2: lea    rdx,[rip+0xd223ab]        # 2e16aa4 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x34>
    0x20f46f9: lea    r8,[rip+0xd223f8]        # 2e16af8 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x88>
    0x20f4700: mov    esi,0x4be7ead8
    0x20f4705: xor    ecx,ecx
    0x20f4707: mov    rdi,rax
    0x20f470a: call   QWORD PTR [rbx+0x40]
    0x20f470d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4712: mov    rbx,rax
    0x20f4715: mov    rax,QWORD PTR [rbx]
    0x20f4718: mov    r14,QWORD PTR [rax+0x28]
    0x20f471c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4721: mov    rcx,QWORD PTR [rax]
    0x20f4724: mov    esi,0x10b39140
    0x20f4729: mov    rdi,rax
    0x20f472c: call   QWORD PTR [rcx+0x20]
    0x20f472f: movzx  edx,al
    0x20f4732: mov    esi,0x4be7ead8
    0x20f4737: mov    rdi,rbx
    0x20f473a: mov    rax,r14
    0x20f473d: add    rsp,0x8
    0x20f4741: pop    rbx
    0x20f4742: pop    r14
    0x20f4744: jmp    rax
    */
    throw "TODO: reconstruct 0x20f46e0";
}
// XP2 pending 0x2988a20
float GameCore::AI::MayhemTracker::GetMayhem() const {
    /* XP2 assembly
    0x2988a20: movss  xmm0,DWORD PTR [rdi]
    0x2988a24: ret
    */
    throw "TODO: reconstruct 0x2988a20";
}
// XP2 pending 0x20f4750
void GameCore::AI::MayhemTracker::LogCombatEvent(const GameCore::Combat::Results & results) {
    /* XP2 assembly
    0x20f4750: push   rbp
    0x20f4751: push   r15
    0x20f4753: push   r14
    0x20f4755: push   r13
    0x20f4757: push   r12
    0x20f4759: push   rbx
    0x20f475a: sub    rsp,0x48
    0x20f475e: mov    rbp,rsi
    0x20f4761: mov    QWORD PTR [rsp+0x8],rdi
    0x20f4766: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f476b: mov    rdi,rax
    0x20f476e: call   1f40980 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT() const@plt>
    0x20f4773: movss  DWORD PTR [rsp+0x1c],xmm0
    0x20f4779: xor    esi,esi
    0x20f477b: mov    rdi,rbp
    0x20f477e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f4783: mov    rbx,rax
    0x20f4786: mov    esi,0x1
    0x20f478b: mov    rdi,rbp
    0x20f478e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f4793: mov    r12,rax
    0x20f4796: mov    esi,0x2
    0x20f479b: mov    rdi,rbp
    0x20f479e: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47a3: xor    esi,esi
    0x20f47a5: mov    rdi,rbp
    0x20f47a8: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47ad: mov    r13,rax
    0x20f47b0: mov    esi,0x1
    0x20f47b5: mov    rdi,rbp
    0x20f47b8: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47bd: mov    r14,rax
    0x20f47c0: test   rbx,rbx
    0x20f47c3: je     20f47cf
    0x20f47c5: mov    rdi,rbx
    0x20f47c8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f47cd: jmp    20f47d7
    0x20f47cf: mov    rdi,r13
    0x20f47d2: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20f47d7: mov    r15d,eax
    0x20f47da: test   r12,r12
    0x20f47dd: je     20f47e9
    0x20f47df: mov    rdi,r12
    0x20f47e2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f47e7: jmp    20f4807
    0x20f47e9: test   r14,r14
    0x20f47ec: je     20f4a23
    0x20f47f2: mov    esi,0x1
    0x20f47f7: mov    rdi,rbp
    0x20f47fa: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x20f47ff: mov    rdi,rax
    0x20f4802: call   1ef5700 <GameCore::Combat::Member::GetPlayer() const@plt>
    0x20f4807: mov    QWORD PTR [rsp+0x10],rax
    0x20f480c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f4811: mov    rdi,rax
    0x20f4814: mov    esi,r15d
    0x20f4817: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x20f481c: test   al,al
    0x20f481e: jne    20f4836
    0x20f4820: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f4825: mov    rdi,rax
    0x20f4828: mov    rsi,QWORD PTR [rsp+0x10]
    0x20f482d: call   1f78b70 <GameCore::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const@plt>
    0x20f4832: test   al,al
    0x20f4834: je     20f4851
    0x20f4836: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f483b: mov    rdi,rax
    0x20f483e: call   1ee1cb0 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const@plt>
    0x20f4843: lea    rax,[rip+0xd2231b]        # 2e16b65 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xf5>
    0x20f484a: mov    QWORD PTR [rsp+0x20],rax
    0x20f484f: jmp    20f4863
    0x20f4851: lea    rax,[rip+0xd22312]        # 2e16b6a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xfa>
    0x20f4858: mov    QWORD PTR [rsp+0x20],rax
    0x20f485d: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x20f4863: mov    rax,QWORD PTR [rsp+0x8]
    0x20f4868: movss  xmm1,DWORD PTR [rax]
    0x20f486c: movss  DWORD PTR [rsp+0x1c],xmm0
    0x20f4872: addss  xmm1,xmm0
    0x20f4876: movss  DWORD PTR [rax],xmm1
    0x20f487a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f487f: mov    rcx,QWORD PTR [rax]
    0x20f4882: mov    esi,0x4be7ead8
    0x20f4887: mov    rdi,rax
    0x20f488a: call   QWORD PTR [rcx+0x48]
    0x20f488d: mov    rbp,rax
    0x20f4890: test   rbp,rbp
    0x20f4893: je     20f4976
    0x20f4899: mov    DWORD PTR [rsp+0x3c],r15d
    0x20f489e: mov    QWORD PTR [rsp+0x28],r13
    0x20f48a3: mov    QWORD PTR [rsp+0x30],r14
    0x20f48a8: mov    rax,QWORD PTR [rbp+0x0]
    0x20f48ac: mov    rax,QWORD PTR [rax+0x10]
    0x20f48b0: mov    QWORD PTR [rsp+0x40],rax
    0x20f48b5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f48ba: mov    rdi,rax
    0x20f48bd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f48c2: mov    DWORD PTR [rsp+0x38],eax
    0x20f48c6: lea    r14,[rip+0xd0604d]        # 2dfa91a <_fini+0x946>
    0x20f48cd: mov    r15,rbx
    0x20f48d0: mov    r13,r14
    0x20f48d3: test   r15,r15
    0x20f48d6: je     20f48fd
    0x20f48d8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f48dd: mov    rbx,rax
    0x20f48e0: mov    rdi,r15
    0x20f48e3: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f48e8: mov    rdi,rbx
    0x20f48eb: mov    esi,eax
    0x20f48ed: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f48f2: mov    rdi,rax
    0x20f48f5: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f48fa: mov    r13,rax
    0x20f48fd: test   r12,r12
    0x20f4900: je     20f4927
    0x20f4902: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4907: mov    rbx,rax
    0x20f490a: mov    rdi,r12
    0x20f490d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4912: mov    rdi,rbx
    0x20f4915: mov    esi,eax
    0x20f4917: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f491c: mov    rdi,rax
    0x20f491f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4924: mov    r14,rax
    0x20f4927: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x20f492d: cvtss2sd xmm0,xmm0
    0x20f4931: mov    rax,QWORD PTR [rsp+0x8]
    0x20f4936: movss  xmm1,DWORD PTR [rax]
    0x20f493a: cvtss2sd xmm1,xmm1
    0x20f493e: lea    rsi,[rip+0xd221fb]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f4945: mov    al,0x2
    0x20f4947: mov    rdi,rbp
    0x20f494a: mov    edx,DWORD PTR [rsp+0x38]
    0x20f494e: mov    rcx,QWORD PTR [rsp+0x20]
    0x20f4953: mov    r8d,DWORD PTR [rsp+0x3c]
    0x20f4958: mov    r9,r13
    0x20f495b: push   r14
    0x20f495d: push   QWORD PTR [rsp+0x18]
    0x20f4961: call   QWORD PTR [rsp+0x50]
    0x20f4965: add    rsp,0x10
    0x20f4969: mov    r14,QWORD PTR [rsp+0x30]
    0x20f496e: mov    r13,QWORD PTR [rsp+0x28]
    0x20f4973: mov    rbx,r15
    0x20f4976: test   rbx,rbx
    0x20f4979: je     20f4999
    0x20f497b: test   r12,r12
    0x20f497e: je     20f4999
    0x20f4980: mov    rdi,r12
    0x20f4983: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f4988: test   al,al
    0x20f498a: je     20f49f5
    0x20f498c: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4991: mov    rsi,rbx
    0x20f4994: mov    rdx,r12
    0x20f4997: jmp    20f4a10
    0x20f4999: test   r12,r12
    0x20f499c: je     20f49c3
    0x20f499e: test   r13,r13
    0x20f49a1: je     20f49c3
    0x20f49a3: mov    rdi,r12
    0x20f49a6: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f49ab: test   al,al
    0x20f49ad: je     20f4a60
    0x20f49b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f49b8: mov    rsi,r13
    0x20f49bb: mov    rdx,r12
    0x20f49be: jmp    20f4aa6
    0x20f49c3: test   rbx,rbx
    0x20f49c6: je     20f4ab9
    0x20f49cc: test   r14,r14
    0x20f49cf: je     20f4ab9
    0x20f49d5: mov    rdi,r14
    0x20f49d8: call   1e3c5e0 <GameCore::District::Instance::HasMaxDamage() const@plt>
    0x20f49dd: test   al,al
    0x20f49df: je     20f4a8f
    0x20f49e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f49ea: mov    rsi,rbx
    0x20f49ed: mov    rdx,r14
    0x20f49f0: jmp    20f4a77
    0x20f49f5: mov    rdi,rbx
    0x20f49f8: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f49fd: test   al,al
    0x20f49ff: je     20f4ab9
    0x20f4a05: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4a0a: mov    rsi,r12
    0x20f4a0d: mov    rdx,rbx
    0x20f4a10: add    rsp,0x48
    0x20f4a14: pop    rbx
    0x20f4a15: pop    r12
    0x20f4a17: pop    r13
    0x20f4a19: pop    r14
    0x20f4a1b: pop    r15
    0x20f4a1d: pop    rbp
    0x20f4a1e: jmp    1e5eaf0 <GameCore::AI::MayhemTracker::LogDeath(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x20f4a23: mov    QWORD PTR [rsp+0x20],rbx
    0x20f4a28: mov    QWORD PTR [rsp+0x28],r13
    0x20f4a2d: mov    QWORD PTR [rsp+0x30],r14
    0x20f4a32: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20f4a37: mov    r14,rax
    0x20f4a3a: mov    rax,QWORD PTR [r14]
    0x20f4a3d: mov    rbx,QWORD PTR [rax+0x78]
    0x20f4a41: mov    rdi,rbp
    0x20f4a44: call   1e1e390 <GameCore::Combat::Results::GetLocation() const@plt>
    0x20f4a49: mov    rdi,r14
    0x20f4a4c: mov    rsi,rax
    0x20f4a4f: call   rbx
    0x20f4a51: test   rax,rax
    0x20f4a54: je     20f4ac8
    0x20f4a56: mov    rdi,rax
    0x20f4a59: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x20f4a5e: jmp    20f4acd
    0x20f4a60: mov    rdi,r13
    0x20f4a63: call   1e3c5e0 <GameCore::District::Instance::HasMaxDamage() const@plt>
    0x20f4a68: test   al,al
    0x20f4a6a: je     20f4ab9
    0x20f4a6c: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4a71: mov    rsi,r12
    0x20f4a74: mov    rdx,r13
    0x20f4a77: mov    rcx,QWORD PTR [rsp+0x10]
    0x20f4a7c: add    rsp,0x48
    0x20f4a80: pop    rbx
    0x20f4a81: pop    r12
    0x20f4a83: pop    r13
    0x20f4a85: pop    r14
    0x20f4a87: pop    r15
    0x20f4a89: pop    rbp
    0x20f4a8a: jmp    1fa91f0 <GameCore::AI::MayhemTracker::LogDeath(GameCore::Unit::Instance const*, GameCore::District::Instance const*, GameCore::PlayerTypes)@plt>
    0x20f4a8f: mov    rdi,rbx
    0x20f4a92: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20f4a97: test   al,al
    0x20f4a99: je     20f4ab9
    0x20f4a9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x20f4aa0: mov    rsi,r14
    0x20f4aa3: mov    rdx,rbx
    0x20f4aa6: add    rsp,0x48
    0x20f4aaa: pop    rbx
    0x20f4aab: pop    r12
    0x20f4aad: pop    r13
    0x20f4aaf: pop    r14
    0x20f4ab1: pop    r15
    0x20f4ab3: pop    rbp
    0x20f4ab4: jmp    1e4aa90 <GameCore::AI::MayhemTracker::LogDeath(GameCore::District::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x20f4ab9: add    rsp,0x48
    0x20f4abd: pop    rbx
    0x20f4abe: pop    r12
    0x20f4ac0: pop    r13
    0x20f4ac2: pop    r14
    0x20f4ac4: pop    r15
    0x20f4ac6: pop    rbp
    0x20f4ac7: ret
    0x20f4ac8: mov    eax,0xffffffff
    0x20f4acd: mov    QWORD PTR [rsp+0x10],rax
    0x20f4ad2: mov    r14,QWORD PTR [rsp+0x30]
    0x20f4ad7: mov    r13,QWORD PTR [rsp+0x28]
    0x20f4adc: mov    rbx,QWORD PTR [rsp+0x20]
    0x20f4ae1: jmp    20f480c
    */
    throw "TODO: reconstruct 0x20f4750";
}
// XP2 pending 0x20f4f30
void GameCore::AI::MayhemTracker::LogCombatEvent(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender) {
    /* XP2 assembly
    0x20f4f30: push   rbp
    0x20f4f31: push   r15
    0x20f4f33: push   r14
    0x20f4f35: push   r13
    0x20f4f37: push   r12
    0x20f4f39: push   rbx
    0x20f4f3a: sub    rsp,0x28
    0x20f4f3e: mov    r14,rdx
    0x20f4f41: mov    r13,rsi
    0x20f4f44: mov    r12,rdi
    0x20f4f47: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4f4c: mov    rdi,rax
    0x20f4f4f: call   1f40980 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT() const@plt>
    0x20f4f54: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f4f5a: mov    rdi,r13
    0x20f4f5d: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4f62: test   al,al
    0x20f4f64: jne    20f4f72
    0x20f4f66: mov    rdi,r14
    0x20f4f69: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4f6e: test   al,al
    0x20f4f70: je     20f4f88
    0x20f4f72: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4f77: mov    rdi,rax
    0x20f4f7a: call   1ee1cb0 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_COMBAT_WITH_BARBARIANS() const@plt>
    0x20f4f7f: lea    r15,[rip+0xd21bdf]        # 2e16b65 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xf5>
    0x20f4f86: jmp    20f4f95
    0x20f4f88: lea    r15,[rip+0xd21bdb]        # 2e16b6a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xfa>
    0x20f4f8f: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f4f95: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f4f9b: movss  xmm1,DWORD PTR [r12]
    0x20f4fa1: addss  xmm1,xmm0
    0x20f4fa5: movss  DWORD PTR [r12],xmm1
    0x20f4fab: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4fb0: mov    rcx,QWORD PTR [rax]
    0x20f4fb3: mov    esi,0x4be7ead8
    0x20f4fb8: mov    rdi,rax
    0x20f4fbb: call   QWORD PTR [rcx+0x48]
    0x20f4fbe: mov    rbx,rax
    0x20f4fc1: test   rbx,rbx
    0x20f4fc4: je     20f508f
    0x20f4fca: mov    rax,QWORD PTR [rbx]
    0x20f4fcd: mov    rax,QWORD PTR [rax+0x10]
    0x20f4fd1: mov    QWORD PTR [rsp+0x20],rax
    0x20f4fd6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f4fdb: mov    rdi,rax
    0x20f4fde: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f4fe3: mov    DWORD PTR [rsp+0xc],eax
    0x20f4fe7: mov    rdi,r13
    0x20f4fea: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4fef: mov    DWORD PTR [rsp+0x8],eax
    0x20f4ff3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4ff8: mov    rbp,rax
    0x20f4ffb: mov    rdi,r13
    0x20f4ffe: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f5003: mov    rdi,rbp
    0x20f5006: mov    esi,eax
    0x20f5008: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f500d: mov    rdi,rax
    0x20f5010: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f5015: mov    QWORD PTR [rsp+0x18],rax
    0x20f501a: mov    rdi,r14
    0x20f501d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f5022: mov    QWORD PTR [rsp+0x10],rax
    0x20f5027: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f502c: mov    r13,r15
    0x20f502f: mov    r15,rax
    0x20f5032: mov    rdi,r14
    0x20f5035: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f503a: mov    rdi,r15
    0x20f503d: mov    esi,eax
    0x20f503f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f5044: mov    rdi,rax
    0x20f5047: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f504c: mov    rbp,rax
    0x20f504f: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f5055: cvtss2sd xmm0,xmm0
    0x20f5059: movss  xmm1,DWORD PTR [r12]
    0x20f505f: cvtss2sd xmm1,xmm1
    0x20f5063: lea    rsi,[rip+0xd21ad6]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f506a: mov    al,0x2
    0x20f506c: mov    rdi,rbx
    0x20f506f: mov    edx,DWORD PTR [rsp+0xc]
    0x20f5073: mov    rcx,r13
    0x20f5076: mov    r8d,DWORD PTR [rsp+0x8]
    0x20f507b: mov    r9,QWORD PTR [rsp+0x18]
    0x20f5080: push   rbp
    0x20f5081: push   QWORD PTR [rsp+0x18]
    0x20f5085: call   QWORD PTR [rsp+0x30]
    0x20f5089: add    rsp,0x38
    0x20f508d: jmp    20f5093
    0x20f508f: add    rsp,0x28
    0x20f5093: pop    rbx
    0x20f5094: pop    r12
    0x20f5096: pop    r13
    0x20f5098: pop    r14
    0x20f509a: pop    r15
    0x20f509c: pop    rbp
    0x20f509d: ret
    */
    throw "TODO: reconstruct 0x20f4f30";
}
// XP2 pending 0x20f4af0
void GameCore::AI::MayhemTracker::LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * deadDefender) {
    /* XP2 assembly
    0x20f4af0: push   rbp
    0x20f4af1: push   r15
    0x20f4af3: push   r14
    0x20f4af5: push   r13
    0x20f4af7: push   r12
    0x20f4af9: push   rbx
    0x20f4afa: sub    rsp,0x28
    0x20f4afe: mov    r14,rdx
    0x20f4b01: mov    r13,rsi
    0x20f4b04: mov    r12,rdi
    0x20f4b07: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4b0c: mov    rdi,rax
    0x20f4b0f: call   1f3e440 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH() const@plt>
    0x20f4b14: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f4b1a: mov    rdi,r13
    0x20f4b1d: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4b22: test   al,al
    0x20f4b24: jne    20f4b32
    0x20f4b26: mov    rdi,r14
    0x20f4b29: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4b2e: test   al,al
    0x20f4b30: je     20f4b48
    0x20f4b32: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4b37: mov    rdi,rax
    0x20f4b3a: call   1ec0d30 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH_WITH_BARBARIANS() const@plt>
    0x20f4b3f: lea    r15,[rip+0xd2202b]        # 2e16b71 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x101>
    0x20f4b46: jmp    20f4b55
    0x20f4b48: lea    r15,[rip+0xd22027]        # 2e16b76 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x106>
    0x20f4b4f: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f4b55: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f4b5b: movss  xmm1,DWORD PTR [r12]
    0x20f4b61: addss  xmm1,xmm0
    0x20f4b65: movss  DWORD PTR [r12],xmm1
    0x20f4b6b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4b70: mov    rcx,QWORD PTR [rax]
    0x20f4b73: mov    esi,0x4be7ead8
    0x20f4b78: mov    rdi,rax
    0x20f4b7b: call   QWORD PTR [rcx+0x48]
    0x20f4b7e: mov    rbx,rax
    0x20f4b81: test   rbx,rbx
    0x20f4b84: je     20f4c4f
    0x20f4b8a: mov    rax,QWORD PTR [rbx]
    0x20f4b8d: mov    rax,QWORD PTR [rax+0x10]
    0x20f4b91: mov    QWORD PTR [rsp+0x20],rax
    0x20f4b96: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f4b9b: mov    rdi,rax
    0x20f4b9e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f4ba3: mov    DWORD PTR [rsp+0xc],eax
    0x20f4ba7: mov    rdi,r13
    0x20f4baa: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4baf: mov    DWORD PTR [rsp+0x8],eax
    0x20f4bb3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4bb8: mov    rbp,rax
    0x20f4bbb: mov    rdi,r13
    0x20f4bbe: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4bc3: mov    rdi,rbp
    0x20f4bc6: mov    esi,eax
    0x20f4bc8: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f4bcd: mov    rdi,rax
    0x20f4bd0: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4bd5: mov    QWORD PTR [rsp+0x18],rax
    0x20f4bda: mov    rdi,r14
    0x20f4bdd: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4be2: mov    QWORD PTR [rsp+0x10],rax
    0x20f4be7: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4bec: mov    r13,r15
    0x20f4bef: mov    r15,rax
    0x20f4bf2: mov    rdi,r14
    0x20f4bf5: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4bfa: mov    rdi,r15
    0x20f4bfd: mov    esi,eax
    0x20f4bff: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f4c04: mov    rdi,rax
    0x20f4c07: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4c0c: mov    rbp,rax
    0x20f4c0f: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f4c15: cvtss2sd xmm0,xmm0
    0x20f4c19: movss  xmm1,DWORD PTR [r12]
    0x20f4c1f: cvtss2sd xmm1,xmm1
    0x20f4c23: lea    rsi,[rip+0xd21f16]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f4c2a: mov    al,0x2
    0x20f4c2c: mov    rdi,rbx
    0x20f4c2f: mov    edx,DWORD PTR [rsp+0xc]
    0x20f4c33: mov    rcx,r13
    0x20f4c36: mov    r8d,DWORD PTR [rsp+0x8]
    0x20f4c3b: mov    r9,QWORD PTR [rsp+0x18]
    0x20f4c40: push   rbp
    0x20f4c41: push   QWORD PTR [rsp+0x18]
    0x20f4c45: call   QWORD PTR [rsp+0x30]
    0x20f4c49: add    rsp,0x38
    0x20f4c4d: jmp    20f4c53
    0x20f4c4f: add    rsp,0x28
    0x20f4c53: pop    rbx
    0x20f4c54: pop    r12
    0x20f4c56: pop    r13
    0x20f4c58: pop    r14
    0x20f4c5a: pop    r15
    0x20f4c5c: pop    rbp
    0x20f4c5d: ret
    */
    throw "TODO: reconstruct 0x20f4af0";
}
// XP2 pending 0x20f4d90
void GameCore::AI::MayhemTracker::LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::District::Instance * deadDistrict, GameCore::PlayerTypes districtOwner) {
    /* XP2 assembly
    0x20f4d90: push   rbp
    0x20f4d91: push   r15
    0x20f4d93: push   r14
    0x20f4d95: push   r13
    0x20f4d97: push   r12
    0x20f4d99: push   rbx
    0x20f4d9a: sub    rsp,0x28
    0x20f4d9e: mov    r13d,ecx
    0x20f4da1: mov    rbp,rdx
    0x20f4da4: mov    r14,rsi
    0x20f4da7: mov    r12,rdi
    0x20f4daa: mov    rdi,rbp
    0x20f4dad: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20f4db2: mov    ebx,eax
    0x20f4db4: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f4db9: mov    rdi,rax
    0x20f4dbc: mov    esi,ebx
    0x20f4dbe: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f4dc3: mov    rdi,rax
    0x20f4dc6: call   1fa87a0 <GameCore::Definition::District::IsCityCenter() const@plt>
    0x20f4dcb: mov    ebx,eax
    0x20f4dcd: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4dd2: mov    rdi,rax
    0x20f4dd5: test   bl,bl
    0x20f4dd7: je     20f4de0
    0x20f4dd9: call   1f29b30 <GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH() const@plt>
    0x20f4dde: jmp    20f4de5
    0x20f4de0: call   1e84e10 <GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH() const@plt>
    0x20f4de5: movss  DWORD PTR [rsp+0x8],xmm0
    0x20f4deb: mov    rdi,r14
    0x20f4dee: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x20f4df3: test   al,al
    0x20f4df5: mov    QWORD PTR [rsp+0x20],rbp
    0x20f4dfa: je     20f4e0f
    0x20f4dfc: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4e01: mov    rdi,rax
    0x20f4e04: test   bl,bl
    0x20f4e06: je     20f4e1e
    0x20f4e08: call   1e6b310 <GameCore::Game::GlobalParameters::MAYHEM_CITY_DEATH_WITH_BARBARIANS() const@plt>
    0x20f4e0d: jmp    20f4e23
    0x20f4e0f: lea    r15,[rip+0xd21d6b]        # 2e16b81 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x111>
    0x20f4e16: movss  xmm0,DWORD PTR [rsp+0x8]
    0x20f4e1c: jmp    20f4e2a
    0x20f4e1e: call   1f5a020 <GameCore::Game::GlobalParameters::MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS() const@plt>
    0x20f4e23: lea    r15,[rip+0xd21d52]        # 2e16b7c <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x10c>
    0x20f4e2a: movss  DWORD PTR [rsp+0x8],xmm0
    0x20f4e30: movss  xmm1,DWORD PTR [r12]
    0x20f4e36: addss  xmm1,xmm0
    0x20f4e3a: movss  DWORD PTR [r12],xmm1
    0x20f4e40: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4e45: mov    rcx,QWORD PTR [rax]
    0x20f4e48: mov    esi,0x4be7ead8
    0x20f4e4d: mov    rdi,rax
    0x20f4e50: call   QWORD PTR [rcx+0x48]
    0x20f4e53: mov    rbp,rax
    0x20f4e56: test   rbp,rbp
    0x20f4e59: je     20f4f15
    0x20f4e5f: mov    rax,QWORD PTR [rbp+0x0]
    0x20f4e63: mov    rax,QWORD PTR [rax+0x10]
    0x20f4e67: mov    QWORD PTR [rsp+0x18],rax
    0x20f4e6c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f4e71: mov    rdi,rax
    0x20f4e74: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f4e79: mov    DWORD PTR [rsp+0xc],eax
    0x20f4e7d: mov    rdi,r14
    0x20f4e80: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4e85: mov    QWORD PTR [rsp+0x10],r13
    0x20f4e8a: mov    r13d,eax
    0x20f4e8d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4e92: mov    rbx,rax
    0x20f4e95: mov    rdi,r14
    0x20f4e98: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4e9d: mov    rdi,rbx
    0x20f4ea0: mov    esi,eax
    0x20f4ea2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f4ea7: mov    rdi,rax
    0x20f4eaa: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4eaf: mov    r14,rax
    0x20f4eb2: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f4eb7: mov    rbx,rax
    0x20f4eba: mov    rdi,QWORD PTR [rsp+0x20]
    0x20f4ebf: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20f4ec4: mov    rdi,rbx
    0x20f4ec7: mov    esi,eax
    0x20f4ec9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f4ece: mov    rdi,rax
    0x20f4ed1: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x20f4ed6: mov    rbx,rax
    0x20f4ed9: movss  xmm0,DWORD PTR [rsp+0x8]
    0x20f4edf: cvtss2sd xmm0,xmm0
    0x20f4ee3: movss  xmm1,DWORD PTR [r12]
    0x20f4ee9: cvtss2sd xmm1,xmm1
    0x20f4eed: lea    rsi,[rip+0xd21c4c]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f4ef4: mov    al,0x2
    0x20f4ef6: mov    rdi,rbp
    0x20f4ef9: mov    edx,DWORD PTR [rsp+0xc]
    0x20f4efd: mov    rcx,r15
    0x20f4f00: mov    r8d,r13d
    0x20f4f03: mov    r9,r14
    0x20f4f06: push   rbx
    0x20f4f07: push   QWORD PTR [rsp+0x18]
    0x20f4f0b: call   QWORD PTR [rsp+0x28]
    0x20f4f0f: add    rsp,0x38
    0x20f4f13: jmp    20f4f19
    0x20f4f15: add    rsp,0x28
    0x20f4f19: pop    rbx
    0x20f4f1a: pop    r12
    0x20f4f1c: pop    r13
    0x20f4f1e: pop    r14
    0x20f4f20: pop    r15
    0x20f4f22: pop    rbp
    0x20f4f23: ret
    */
    throw "TODO: reconstruct 0x20f4d90";
}
// XP2 pending 0x20f4c60
void GameCore::AI::MayhemTracker::LogDeath(const GameCore::District::Instance * attacker, const GameCore::Unit::Instance * deadUnit) {
    /* XP2 assembly
    0x20f4c60: push   rbp
    0x20f4c61: push   r15
    0x20f4c63: push   r14
    0x20f4c65: push   r13
    0x20f4c67: push   r12
    0x20f4c69: push   rbx
    0x20f4c6a: sub    rsp,0x28
    0x20f4c6e: mov    r15,rdx
    0x20f4c71: mov    r12,rsi
    0x20f4c74: mov    rbx,rdi
    0x20f4c77: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f4c7c: mov    rdi,rax
    0x20f4c7f: call   1f3e440 <GameCore::Game::GlobalParameters::MAYHEM_UNIT_DEATH() const@plt>
    0x20f4c84: movss  xmm1,DWORD PTR [rbx]
    0x20f4c88: movss  DWORD PTR [rsp+0x14],xmm0
    0x20f4c8e: addss  xmm1,xmm0
    0x20f4c92: movss  DWORD PTR [rbx],xmm1
    0x20f4c96: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f4c9b: mov    rcx,QWORD PTR [rax]
    0x20f4c9e: mov    esi,0x4be7ead8
    0x20f4ca3: mov    rdi,rax
    0x20f4ca6: call   QWORD PTR [rcx+0x48]
    0x20f4ca9: mov    r14,rax
    0x20f4cac: test   r14,r14
    0x20f4caf: je     20f4d75
    0x20f4cb5: mov    rax,QWORD PTR [r14]
    0x20f4cb8: mov    rax,QWORD PTR [rax+0x10]
    0x20f4cbc: mov    QWORD PTR [rsp+0x20],rax
    0x20f4cc1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f4cc6: mov    rdi,rax
    0x20f4cc9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f4cce: mov    DWORD PTR [rsp+0x10],eax
    0x20f4cd2: mov    rdi,r12
    0x20f4cd5: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20f4cda: mov    DWORD PTR [rsp+0xc],eax
    0x20f4cde: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f4ce3: mov    rbp,rax
    0x20f4ce6: mov    rdi,r12
    0x20f4ce9: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20f4cee: mov    rdi,rbp
    0x20f4cf1: mov    esi,eax
    0x20f4cf3: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f4cf8: mov    rdi,rax
    0x20f4cfb: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x20f4d00: mov    QWORD PTR [rsp+0x18],rax
    0x20f4d05: mov    rdi,r15
    0x20f4d08: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f4d0d: mov    r12d,eax
    0x20f4d10: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f4d15: mov    r13,rax
    0x20f4d18: mov    rdi,r15
    0x20f4d1b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f4d20: mov    rdi,r13
    0x20f4d23: mov    esi,eax
    0x20f4d25: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f4d2a: mov    rdi,rax
    0x20f4d2d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f4d32: mov    rbp,rax
    0x20f4d35: movss  xmm0,DWORD PTR [rsp+0x14]
    0x20f4d3b: cvtss2sd xmm0,xmm0
    0x20f4d3f: movss  xmm1,DWORD PTR [rbx]
    0x20f4d43: cvtss2sd xmm1,xmm1
    0x20f4d47: lea    rsi,[rip+0xd21df2]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f4d4e: lea    rcx,[rip+0xd21e21]        # 2e16b76 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x106>
    0x20f4d55: mov    al,0x2
    0x20f4d57: mov    rdi,r14
    0x20f4d5a: mov    edx,DWORD PTR [rsp+0x10]
    0x20f4d5e: mov    r8d,DWORD PTR [rsp+0xc]
    0x20f4d63: mov    r9,QWORD PTR [rsp+0x18]
    0x20f4d68: push   rbp
    0x20f4d69: push   r12
    0x20f4d6b: call   QWORD PTR [rsp+0x30]
    0x20f4d6f: add    rsp,0x38
    0x20f4d73: jmp    20f4d79
    0x20f4d75: add    rsp,0x28
    0x20f4d79: pop    rbx
    0x20f4d7a: pop    r12
    0x20f4d7c: pop    r13
    0x20f4d7e: pop    r14
    0x20f4d80: pop    r15
    0x20f4d82: pop    rbp
    0x20f4d83: ret
    */
    throw "TODO: reconstruct 0x20f4c60";
}
// XP2 pending 0x20f50a0
void GameCore::AI::MayhemTracker::LogNuclearLaunch(const GameCore::Unit::Instance * attacker, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes wmd) {
    /* XP2 assembly
    0x20f50a0: push   rbp
    0x20f50a1: push   r15
    0x20f50a3: push   r14
    0x20f50a5: push   r13
    0x20f50a7: push   r12
    0x20f50a9: push   rbx
    0x20f50aa: push   rax
    0x20f50ab: mov    r15,rsi
    0x20f50ae: mov    rbx,rdi
    0x20f50b1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f50b6: mov    rdi,rax
    0x20f50b9: call   1f3a010 <GameCore::Game::GlobalParameters::MAYHEM_NUCLEAR_LAUNCH() const@plt>
    0x20f50be: movss  xmm1,DWORD PTR [rbx]
    0x20f50c2: movss  DWORD PTR [rsp],xmm0
    0x20f50c7: addss  xmm1,xmm0
    0x20f50cb: movss  DWORD PTR [rbx],xmm1
    0x20f50cf: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f50d4: mov    rcx,QWORD PTR [rax]
    0x20f50d7: mov    esi,0x4be7ead8
    0x20f50dc: mov    rdi,rax
    0x20f50df: call   QWORD PTR [rcx+0x48]
    0x20f50e2: mov    r14,rax
    0x20f50e5: test   r14,r14
    0x20f50e8: je     20f5182
    0x20f50ee: mov    rax,QWORD PTR [r14]
    0x20f50f1: mov    r12,QWORD PTR [rax+0x10]
    0x20f50f5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f50fa: mov    rdi,rax
    0x20f50fd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5102: mov    r13d,eax
    0x20f5105: test   r15,r15
    0x20f5108: je     20f5191
    0x20f510e: mov    rdi,r15
    0x20f5111: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f5116: mov    DWORD PTR [rsp+0x4],eax
    0x20f511a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f511f: mov    rbp,rax
    0x20f5122: mov    rdi,r15
    0x20f5125: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f512a: mov    rdi,rbp
    0x20f512d: mov    esi,eax
    0x20f512f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f5134: mov    rdi,rax
    0x20f5137: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f513c: mov    rbp,rax
    0x20f513f: movss  xmm0,DWORD PTR [rsp]
    0x20f5144: cvtss2sd xmm0,xmm0
    0x20f5148: movss  xmm1,DWORD PTR [rbx]
    0x20f514c: cvtss2sd xmm1,xmm1
    0x20f5150: lea    rsi,[rip+0xd21a39]        # 2e16b90 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x120>
    0x20f5157: lea    rcx,[rip+0xd21a53]        # 2e16bb1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x141>
    0x20f515e: mov    al,0x2
    0x20f5160: mov    rdi,r14
    0x20f5163: mov    edx,r13d
    0x20f5166: mov    r8d,DWORD PTR [rsp+0x4]
    0x20f516b: mov    r9,rbp
    0x20f516e: mov    r11,r12
    0x20f5171: add    rsp,0x8
    0x20f5175: pop    rbx
    0x20f5176: pop    r12
    0x20f5178: pop    r13
    0x20f517a: pop    r14
    0x20f517c: pop    r15
    0x20f517e: pop    rbp
    0x20f517f: jmp    r11
    0x20f5182: add    rsp,0x8
    0x20f5186: pop    rbx
    0x20f5187: pop    r12
    0x20f5189: pop    r13
    0x20f518b: pop    r14
    0x20f518d: pop    r15
    0x20f518f: pop    rbp
    0x20f5190: ret
    0x20f5191: movss  xmm0,DWORD PTR [rsp]
    0x20f5196: cvtss2sd xmm0,xmm0
    0x20f519a: movss  xmm1,DWORD PTR [rbx]
    0x20f519e: cvtss2sd xmm1,xmm1
    0x20f51a2: lea    rsi,[rip+0xd21a17]        # 2e16bc0 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x150>
    0x20f51a9: lea    rcx,[rip+0xd21a01]        # 2e16bb1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x141>
    0x20f51b0: mov    al,0x2
    0x20f51b2: mov    rdi,r14
    0x20f51b5: mov    edx,r13d
    0x20f51b8: mov    r8,r12
    0x20f51bb: add    rsp,0x8
    0x20f51bf: pop    rbx
    0x20f51c0: pop    r12
    0x20f51c2: pop    r13
    0x20f51c4: pop    r14
    0x20f51c6: pop    r15
    0x20f51c8: pop    rbp
    0x20f51c9: jmp    r8
    */
    throw "TODO: reconstruct 0x20f50a0";
}
// XP2 pending 0x20f51d0
void GameCore::AI::MayhemTracker::LogWarDeclaration(const GameCore::Player::Instance * attacker, const GameCore::Player::Instance * defender, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x20f51d0: push   rbp
    0x20f51d1: push   r15
    0x20f51d3: push   r14
    0x20f51d5: push   r13
    0x20f51d7: push   r12
    0x20f51d9: push   rbx
    0x20f51da: sub    rsp,0x18
    0x20f51de: mov    ebp,ecx
    0x20f51e0: mov    r15,rdx
    0x20f51e3: mov    r13,rsi
    0x20f51e6: mov    r14,rdi
    0x20f51e9: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f51ee: mov    rdi,rax
    0x20f51f1: call   1ee5a80 <GameCore::Game::GlobalParameters::MAYHEM_DECLARATION_OF_WAR() const@plt>
    0x20f51f6: mov    ebx,eax
    0x20f51f8: mov    rdi,r13
    0x20f51fb: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f5200: test   al,al
    0x20f5202: jne    20f52dc
    0x20f5208: mov    rdi,r15
    0x20f520b: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f5210: test   al,al
    0x20f5212: jne    20f52dc
    0x20f5218: cvtsi2ss xmm1,ebx
    0x20f521c: cmp    ebp,0x73b8c966
    0x20f5222: je     20f5232
    0x20f5224: cmp    ebp,0x4396d725
    0x20f522a: jne    20f523a
    0x20f522c: addss  xmm1,xmm1
    0x20f5230: jmp    20f523a
    0x20f5232: mulss  xmm1,DWORD PTR [rip+0xd0711a]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20f523a: movss  DWORD PTR [rsp+0xc],xmm1
    0x20f5240: movss  xmm0,DWORD PTR [r14]
    0x20f5245: addss  xmm0,xmm1
    0x20f5249: movss  DWORD PTR [r14],xmm0
    0x20f524e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f5253: mov    rcx,QWORD PTR [rax]
    0x20f5256: mov    esi,0x4be7ead8
    0x20f525b: mov    rdi,rax
    0x20f525e: call   QWORD PTR [rcx+0x48]
    0x20f5261: mov    r12,rax
    0x20f5264: test   r12,r12
    0x20f5267: je     20f52dc
    0x20f5269: mov    rax,QWORD PTR [r12]
    0x20f526d: mov    rax,QWORD PTR [rax+0x10]
    0x20f5271: mov    QWORD PTR [rsp+0x10],rax
    0x20f5276: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f527b: mov    rdi,rax
    0x20f527e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5283: mov    DWORD PTR [rsp+0x8],eax
    0x20f5287: mov    rdi,r13
    0x20f528a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f528f: mov    ebp,eax
    0x20f5291: mov    rdi,r15
    0x20f5294: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f5299: mov    ebx,eax
    0x20f529b: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20f52a1: cvtss2sd xmm0,xmm0
    0x20f52a5: movss  xmm1,DWORD PTR [r14]
    0x20f52aa: cvtss2sd xmm1,xmm1
    0x20f52ae: lea    r9,[rip+0xd07a9d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f52b5: lea    rsi,[rip+0xd21884]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f52bc: lea    rcx,[rip+0xd21928]        # 2e16beb <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x17b>
    0x20f52c3: mov    al,0x2
    0x20f52c5: mov    rdi,r12
    0x20f52c8: mov    edx,DWORD PTR [rsp+0x8]
    0x20f52cc: mov    r8d,ebp
    0x20f52cf: push   r9
    0x20f52d1: push   rbx
    0x20f52d2: call   QWORD PTR [rsp+0x20]
    0x20f52d6: add    rsp,0x28
    0x20f52da: jmp    20f52e0
    0x20f52dc: add    rsp,0x18
    0x20f52e0: pop    rbx
    0x20f52e1: pop    r12
    0x20f52e3: pop    r13
    0x20f52e5: pop    r14
    0x20f52e7: pop    r15
    0x20f52e9: pop    rbp
    0x20f52ea: ret
    */
    throw "TODO: reconstruct 0x20f51d0";
}
// XP2 pending 0x20f53c0
void GameCore::AI::MayhemTracker::LogPeace(const GameCore::Player::Instance * team1, const GameCore::Player::Instance * team2) {
    /* XP2 assembly
    0x20f53c0: push   rbp
    0x20f53c1: push   r15
    0x20f53c3: push   r14
    0x20f53c5: push   r13
    0x20f53c7: push   r12
    0x20f53c9: push   rbx
    0x20f53ca: sub    rsp,0x18
    0x20f53ce: mov    r15,rdx
    0x20f53d1: mov    rbx,rsi
    0x20f53d4: mov    r14,rdi
    0x20f53d7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f53dc: mov    rdi,rax
    0x20f53df: call   1f3be00 <GameCore::Game::GlobalParameters::MAYHEM_PEACE() const@plt>
    0x20f53e4: mov    ebp,eax
    0x20f53e6: mov    rdi,rbx
    0x20f53e9: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f53ee: test   al,al
    0x20f53f0: jne    20f54aa
    0x20f53f6: mov    rdi,r15
    0x20f53f9: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f53fe: test   al,al
    0x20f5400: jne    20f54aa
    0x20f5406: cvtsi2ss xmm1,ebp
    0x20f540a: movss  xmm0,DWORD PTR [r14]
    0x20f540f: movss  DWORD PTR [rsp+0xc],xmm1
    0x20f5415: addss  xmm0,xmm1
    0x20f5419: movss  DWORD PTR [r14],xmm0
    0x20f541e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f5423: mov    rcx,QWORD PTR [rax]
    0x20f5426: mov    esi,0x4be7ead8
    0x20f542b: mov    rdi,rax
    0x20f542e: call   QWORD PTR [rcx+0x48]
    0x20f5431: mov    r12,rax
    0x20f5434: test   r12,r12
    0x20f5437: je     20f54aa
    0x20f5439: mov    rax,QWORD PTR [r12]
    0x20f543d: mov    rax,QWORD PTR [rax+0x10]
    0x20f5441: mov    QWORD PTR [rsp+0x10],rax
    0x20f5446: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f544b: mov    rdi,rax
    0x20f544e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5453: mov    r13d,eax
    0x20f5456: mov    rdi,rbx
    0x20f5459: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f545e: mov    ebx,eax
    0x20f5460: mov    rdi,r15
    0x20f5463: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f5468: mov    ebp,eax
    0x20f546a: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20f5470: cvtss2sd xmm0,xmm0
    0x20f5474: movss  xmm1,DWORD PTR [r14]
    0x20f5479: cvtss2sd xmm1,xmm1
    0x20f547d: lea    r9,[rip+0xd078ce]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f5484: lea    rsi,[rip+0xd216b5]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f548b: lea    rcx,[rip+0xd2179b]        # 2e16c2d <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1bd>
    0x20f5492: mov    al,0x2
    0x20f5494: mov    rdi,r12
    0x20f5497: mov    edx,r13d
    0x20f549a: mov    r8d,ebx
    0x20f549d: push   r9
    0x20f549f: push   rbp
    0x20f54a0: call   QWORD PTR [rsp+0x20]
    0x20f54a4: add    rsp,0x28
    0x20f54a8: jmp    20f54ae
    0x20f54aa: add    rsp,0x18
    0x20f54ae: pop    rbx
    0x20f54af: pop    r12
    0x20f54b1: pop    r13
    0x20f54b3: pop    r14
    0x20f54b5: pop    r15
    0x20f54b7: pop    rbp
    0x20f54b8: ret
    */
    throw "TODO: reconstruct 0x20f53c0";
}
// XP2 pending 0x20f54c0
void GameCore::AI::MayhemTracker::LogBuildingPillageEvent(const GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    /* XP2 assembly
    0x20f54c0: push   rbp
    0x20f54c1: push   r15
    0x20f54c3: push   r14
    0x20f54c5: push   r13
    0x20f54c7: push   r12
    0x20f54c9: push   rbx
    0x20f54ca: push   rax
    0x20f54cb: mov    r14d,edx
    0x20f54ce: mov    r15,rsi
    0x20f54d1: mov    rbx,rdi
    0x20f54d4: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f54d9: mov    rdi,rax
    0x20f54dc: call   1e9fac0 <GameCore::Game::GlobalParameters::MAYHEM_BUILDING_PILLAGED() const@plt>
    0x20f54e1: movss  xmm1,DWORD PTR [rbx]
    0x20f54e5: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f54eb: addss  xmm1,xmm0
    0x20f54ef: movss  DWORD PTR [rbx],xmm1
    0x20f54f3: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f54f8: mov    rcx,QWORD PTR [rax]
    0x20f54fb: mov    esi,0x4be7ead8
    0x20f5500: mov    rdi,rax
    0x20f5503: call   QWORD PTR [rcx+0x48]
    0x20f5506: mov    rbp,rax
    0x20f5509: test   rbp,rbp
    0x20f550c: je     20f5592
    0x20f5512: mov    rax,QWORD PTR [rbp+0x0]
    0x20f5516: mov    r13,QWORD PTR [rax+0x10]
    0x20f551a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f551f: mov    rdi,rax
    0x20f5522: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5527: mov    r12d,eax
    0x20f552a: mov    rdi,r15
    0x20f552d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20f5532: mov    r15d,eax
    0x20f5535: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20f553a: mov    rdi,rax
    0x20f553d: mov    esi,r14d
    0x20f5540: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20f5545: mov    rdi,rax
    0x20f5548: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x20f554d: mov    r10,rax
    0x20f5550: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f5556: cvtss2sd xmm0,xmm0
    0x20f555a: movss  xmm1,DWORD PTR [rbx]
    0x20f555e: cvtss2sd xmm1,xmm1
    0x20f5562: lea    rsi,[rip+0xd215d7]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f5569: lea    rcx,[rip+0xd216c8]        # 2e16c38 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1c8>
    0x20f5570: lea    r9,[rip+0xd077db]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f5577: mov    r8d,0xffffffff
    0x20f557d: mov    al,0x2
    0x20f557f: mov    rdi,rbp
    0x20f5582: mov    edx,r12d
    0x20f5585: push   r10
    0x20f5587: push   r15
    0x20f5589: call   r13
    0x20f558c: add    rsp,0x18
    0x20f5590: jmp    20f5596
    0x20f5592: add    rsp,0x8
    0x20f5596: pop    rbx
    0x20f5597: pop    r12
    0x20f5599: pop    r13
    0x20f559b: pop    r14
    0x20f559d: pop    r15
    0x20f559f: pop    rbp
    0x20f55a0: ret
    */
    throw "TODO: reconstruct 0x20f54c0";
}
// XP2 pending 0x20f55b0
void GameCore::AI::MayhemTracker::LogDistrictPillageEvent(const GameCore::District::Instance * district) {
    /* XP2 assembly
    0x20f55b0: push   rbp
    0x20f55b1: push   r15
    0x20f55b3: push   r14
    0x20f55b5: push   r13
    0x20f55b7: push   r12
    0x20f55b9: push   rbx
    0x20f55ba: sub    rsp,0x18
    0x20f55be: mov    r15,rsi
    0x20f55c1: mov    rbx,rdi
    0x20f55c4: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f55c9: mov    rdi,rax
    0x20f55cc: call   1e9fac0 <GameCore::Game::GlobalParameters::MAYHEM_BUILDING_PILLAGED() const@plt>
    0x20f55d1: movss  xmm1,DWORD PTR [rbx]
    0x20f55d5: movss  DWORD PTR [rsp+0xc],xmm0
    0x20f55db: addss  xmm1,xmm0
    0x20f55df: movss  DWORD PTR [rbx],xmm1
    0x20f55e3: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f55e8: mov    rcx,QWORD PTR [rax]
    0x20f55eb: mov    esi,0x4be7ead8
    0x20f55f0: mov    rdi,rax
    0x20f55f3: call   QWORD PTR [rcx+0x48]
    0x20f55f6: mov    r14,rax
    0x20f55f9: test   r14,r14
    0x20f55fc: je     20f5690
    0x20f5602: mov    rax,QWORD PTR [r14]
    0x20f5605: mov    rax,QWORD PTR [rax+0x10]
    0x20f5609: mov    QWORD PTR [rsp+0x10],rax
    0x20f560e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f5613: mov    rdi,rax
    0x20f5616: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f561b: mov    r12d,eax
    0x20f561e: mov    rdi,r15
    0x20f5621: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20f5626: mov    r13d,eax
    0x20f5629: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f562e: mov    rbp,rax
    0x20f5631: mov    rdi,r15
    0x20f5634: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20f5639: mov    rdi,rbp
    0x20f563c: mov    esi,eax
    0x20f563e: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f5643: mov    rdi,rax
    0x20f5646: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x20f564b: mov    rbp,rax
    0x20f564e: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20f5654: cvtss2sd xmm0,xmm0
    0x20f5658: movss  xmm1,DWORD PTR [rbx]
    0x20f565c: cvtss2sd xmm1,xmm1
    0x20f5660: lea    rsi,[rip+0xd214d9]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f5667: lea    rcx,[rip+0xd215dc]        # 2e16c4a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1da>
    0x20f566e: lea    r9,[rip+0xd076dd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f5675: mov    r8d,0xffffffff
    0x20f567b: mov    al,0x2
    0x20f567d: mov    rdi,r14
    0x20f5680: mov    edx,r12d
    0x20f5683: push   rbp
    0x20f5684: push   r13
    0x20f5686: call   QWORD PTR [rsp+0x20]
    0x20f568a: add    rsp,0x28
    0x20f568e: jmp    20f5694
    0x20f5690: add    rsp,0x18
    0x20f5694: pop    rbx
    0x20f5695: pop    r12
    0x20f5697: pop    r13
    0x20f5699: pop    r14
    0x20f569b: pop    r15
    0x20f569d: pop    rbp
    0x20f569e: ret
    */
    throw "TODO: reconstruct 0x20f55b0";
}
// XP2 pending 0x20f56a0
void GameCore::AI::MayhemTracker::LogPillageEvent(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement) {
    /* XP2 assembly
    0x20f56a0: push   rbp
    0x20f56a1: push   r15
    0x20f56a3: push   r14
    0x20f56a5: push   r13
    0x20f56a7: push   r12
    0x20f56a9: push   rbx
    0x20f56aa: push   rax
    0x20f56ab: mov    r14d,edx
    0x20f56ae: mov    r15,rsi
    0x20f56b1: mov    rbx,rdi
    0x20f56b4: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f56b9: mov    rdi,rax
    0x20f56bc: call   1f6adc0 <GameCore::Game::GlobalParameters::MAYHEM_IMPROVEMENT_PILLAGED() const@plt>
    0x20f56c1: movss  xmm1,DWORD PTR [rbx]
    0x20f56c5: movss  DWORD PTR [rsp+0x4],xmm0
    0x20f56cb: addss  xmm1,xmm0
    0x20f56cf: movss  DWORD PTR [rbx],xmm1
    0x20f56d3: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f56d8: mov    rcx,QWORD PTR [rax]
    0x20f56db: mov    esi,0x4be7ead8
    0x20f56e0: mov    rdi,rax
    0x20f56e3: call   QWORD PTR [rcx+0x48]
    0x20f56e6: mov    rbp,rax
    0x20f56e9: test   rbp,rbp
    0x20f56ec: je     20f5772
    0x20f56f2: mov    rax,QWORD PTR [rbp+0x0]
    0x20f56f6: mov    r13,QWORD PTR [rax+0x10]
    0x20f56fa: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f56ff: mov    rdi,rax
    0x20f5702: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5707: mov    r12d,eax
    0x20f570a: mov    rdi,r15
    0x20f570d: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x20f5712: mov    r15d,eax
    0x20f5715: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20f571a: mov    rdi,rax
    0x20f571d: mov    esi,r14d
    0x20f5720: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x20f5725: mov    rdi,rax
    0x20f5728: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x20f572d: mov    r10,rax
    0x20f5730: movss  xmm0,DWORD PTR [rsp+0x4]
    0x20f5736: cvtss2sd xmm0,xmm0
    0x20f573a: movss  xmm1,DWORD PTR [rbx]
    0x20f573e: cvtss2sd xmm1,xmm1
    0x20f5742: lea    rsi,[rip+0xd213f7]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f5749: lea    rcx,[rip+0xd2150c]        # 2e16c5c <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1ec>
    0x20f5750: lea    r9,[rip+0xd075fb]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f5757: mov    r8d,0xffffffff
    0x20f575d: mov    al,0x2
    0x20f575f: mov    rdi,rbp
    0x20f5762: mov    edx,r12d
    0x20f5765: push   r10
    0x20f5767: push   r15
    0x20f5769: call   r13
    0x20f576c: add    rsp,0x18
    0x20f5770: jmp    20f5776
    0x20f5772: add    rsp,0x8
    0x20f5776: pop    rbx
    0x20f5777: pop    r12
    0x20f5779: pop    r13
    0x20f577b: pop    r14
    0x20f577d: pop    r15
    0x20f577f: pop    rbp
    0x20f5780: ret
    */
    throw "TODO: reconstruct 0x20f56a0";
}
// XP2 pending 0x20f5790
void GameCore::AI::MayhemTracker::LogDenouncement(const GameCore::Player::Instance * team1, const GameCore::Player::Instance * team2) {
    /* XP2 assembly
    0x20f5790: push   rbp
    0x20f5791: push   r15
    0x20f5793: push   r14
    0x20f5795: push   r13
    0x20f5797: push   r12
    0x20f5799: push   rbx
    0x20f579a: sub    rsp,0x18
    0x20f579e: mov    r14,rdx
    0x20f57a1: mov    r15,rsi
    0x20f57a4: mov    r12,rdi
    0x20f57a7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f57ac: mov    rdi,rax
    0x20f57af: call   1f81d00 <GameCore::Game::GlobalParameters::MAYHEM_DENOUNCEMENT() const@plt>
    0x20f57b4: cvtsi2ss xmm1,eax
    0x20f57b8: movss  xmm0,DWORD PTR [r12]
    0x20f57be: movss  DWORD PTR [rsp+0xc],xmm1
    0x20f57c4: addss  xmm0,xmm1
    0x20f57c8: movss  DWORD PTR [r12],xmm0
    0x20f57ce: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f57d3: mov    rcx,QWORD PTR [rax]
    0x20f57d6: mov    esi,0x4be7ead8
    0x20f57db: mov    rdi,rax
    0x20f57de: call   QWORD PTR [rcx+0x48]
    0x20f57e1: mov    rbx,rax
    0x20f57e4: test   rbx,rbx
    0x20f57e7: je     20f585b
    0x20f57e9: mov    rax,QWORD PTR [rbx]
    0x20f57ec: mov    rax,QWORD PTR [rax+0x10]
    0x20f57f0: mov    QWORD PTR [rsp+0x10],rax
    0x20f57f5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f57fa: mov    rdi,rax
    0x20f57fd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5802: mov    r13d,eax
    0x20f5805: mov    rdi,r15
    0x20f5808: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f580d: mov    r15d,eax
    0x20f5810: mov    rdi,r14
    0x20f5813: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f5818: mov    ebp,eax
    0x20f581a: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20f5820: cvtss2sd xmm0,xmm0
    0x20f5824: movss  xmm1,DWORD PTR [r12]
    0x20f582a: cvtss2sd xmm1,xmm1
    0x20f582e: lea    r9,[rip+0xd0751d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f5835: lea    rsi,[rip+0xd21304]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f583c: lea    rcx,[rip+0xd2142e]        # 2e16c71 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x201>
    0x20f5843: mov    al,0x2
    0x20f5845: mov    rdi,rbx
    0x20f5848: mov    edx,r13d
    0x20f584b: mov    r8d,r15d
    0x20f584e: push   r9
    0x20f5850: push   rbp
    0x20f5851: call   QWORD PTR [rsp+0x20]
    0x20f5855: add    rsp,0x28
    0x20f5859: jmp    20f585f
    0x20f585b: add    rsp,0x18
    0x20f585f: pop    rbx
    0x20f5860: pop    r12
    0x20f5862: pop    r13
    0x20f5864: pop    r14
    0x20f5866: pop    r15
    0x20f5868: pop    rbp
    0x20f5869: ret
    */
    throw "TODO: reconstruct 0x20f5790";
}
// XP2 pending 0x20f5870
void GameCore::AI::MayhemTracker::LogCapture(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender) {
    /* XP2 assembly
    0x20f5870: push   rbp
    0x20f5871: push   r15
    0x20f5873: push   r14
    0x20f5875: push   r13
    0x20f5877: push   r12
    0x20f5879: push   rbx
    0x20f587a: sub    rsp,0x28
    0x20f587e: mov    r15,rdx
    0x20f5881: mov    r12,rsi
    0x20f5884: mov    rbx,rdi
    0x20f5887: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f588c: mov    rdi,rax
    0x20f588f: call   1e7aa90 <GameCore::Game::GlobalParameters::MAYHEM_CAPTURE_CIVILIAN() const@plt>
    0x20f5894: cvtsi2ss xmm1,eax
    0x20f5898: movss  xmm0,DWORD PTR [rbx]
    0x20f589c: movss  DWORD PTR [rsp+0x14],xmm1
    0x20f58a2: addss  xmm0,xmm1
    0x20f58a6: movss  DWORD PTR [rbx],xmm0
    0x20f58aa: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f58af: mov    rcx,QWORD PTR [rax]
    0x20f58b2: mov    esi,0x4be7ead8
    0x20f58b7: mov    rdi,rax
    0x20f58ba: call   QWORD PTR [rcx+0x48]
    0x20f58bd: mov    r14,rax
    0x20f58c0: test   r14,r14
    0x20f58c3: je     20f5989
    0x20f58c9: mov    rax,QWORD PTR [r14]
    0x20f58cc: mov    rax,QWORD PTR [rax+0x10]
    0x20f58d0: mov    QWORD PTR [rsp+0x20],rax
    0x20f58d5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f58da: mov    rdi,rax
    0x20f58dd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f58e2: mov    DWORD PTR [rsp+0x10],eax
    0x20f58e6: mov    rdi,r12
    0x20f58e9: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f58ee: mov    DWORD PTR [rsp+0xc],eax
    0x20f58f2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f58f7: mov    rbp,rax
    0x20f58fa: mov    rdi,r12
    0x20f58fd: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f5902: mov    rdi,rbp
    0x20f5905: mov    esi,eax
    0x20f5907: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f590c: mov    rdi,rax
    0x20f590f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f5914: mov    QWORD PTR [rsp+0x18],rax
    0x20f5919: mov    rdi,r15
    0x20f591c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20f5921: mov    r12d,eax
    0x20f5924: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f5929: mov    r13,rax
    0x20f592c: mov    rdi,r15
    0x20f592f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f5934: mov    rdi,r13
    0x20f5937: mov    esi,eax
    0x20f5939: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f593e: mov    rdi,rax
    0x20f5941: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x20f5946: mov    rbp,rax
    0x20f5949: movss  xmm0,DWORD PTR [rsp+0x14]
    0x20f594f: cvtss2sd xmm0,xmm0
    0x20f5953: movss  xmm1,DWORD PTR [rbx]
    0x20f5957: cvtss2sd xmm1,xmm1
    0x20f595b: lea    rsi,[rip+0xd211de]        # 2e16b40 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xd0>
    0x20f5962: lea    rcx,[rip+0xd21318]        # 2e16c81 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x211>
    0x20f5969: mov    al,0x2
    0x20f596b: mov    rdi,r14
    0x20f596e: mov    edx,DWORD PTR [rsp+0x10]
    0x20f5972: mov    r8d,DWORD PTR [rsp+0xc]
    0x20f5977: mov    r9,QWORD PTR [rsp+0x18]
    0x20f597c: push   rbp
    0x20f597d: push   r12
    0x20f597f: call   QWORD PTR [rsp+0x30]
    0x20f5983: add    rsp,0x38
    0x20f5987: jmp    20f598d
    0x20f5989: add    rsp,0x28
    0x20f598d: pop    rbx
    0x20f598e: pop    r12
    0x20f5990: pop    r13
    0x20f5992: pop    r14
    0x20f5994: pop    r15
    0x20f5996: pop    rbp
    0x20f5997: ret
    */
    throw "TODO: reconstruct 0x20f5870";
}
// XP2 pending 0x20f52f0
void GameCore::AI::MayhemTracker::LogPlayerDestruction(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20f52f0: push   rbp
    0x20f52f1: push   r15
    0x20f52f3: push   r14
    0x20f52f5: push   r12
    0x20f52f7: push   rbx
    0x20f52f8: sub    rsp,0x10
    0x20f52fc: mov    rbx,rsi
    0x20f52ff: mov    r14,rdi
    0x20f5302: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f5307: mov    rdi,rax
    0x20f530a: call   1eed3e0 <GameCore::Game::GlobalParameters::MAYHEM_PLAYER_DESTROYED() const@plt>
    0x20f530f: movss  DWORD PTR [rsp+0xc],xmm0
    0x20f5315: mov    rdi,rbx
    0x20f5318: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f531d: test   al,al
    0x20f531f: jne    20f53af
    0x20f5325: movss  xmm0,DWORD PTR [r14]
    0x20f532a: addss  xmm0,DWORD PTR [rsp+0xc]
    0x20f5330: movss  DWORD PTR [r14],xmm0
    0x20f5335: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f533a: mov    rcx,QWORD PTR [rax]
    0x20f533d: mov    esi,0x4be7ead8
    0x20f5342: mov    rdi,rax
    0x20f5345: call   QWORD PTR [rcx+0x48]
    0x20f5348: mov    r15,rax
    0x20f534b: test   r15,r15
    0x20f534e: je     20f53af
    0x20f5350: mov    rax,QWORD PTR [r15]
    0x20f5353: mov    r12,QWORD PTR [rax+0x10]
    0x20f5357: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f535c: mov    rdi,rax
    0x20f535f: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20f5364: mov    ebp,eax
    0x20f5366: mov    rdi,rbx
    0x20f5369: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f536e: mov    ebx,eax
    0x20f5370: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20f5376: cvtss2sd xmm0,xmm0
    0x20f537a: movss  xmm1,DWORD PTR [r14]
    0x20f537f: cvtss2sd xmm1,xmm1
    0x20f5383: lea    r9,[rip+0xd079c8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20f538a: lea    rsi,[rip+0xd21866]        # 2e16bf7 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x187>
    0x20f5391: lea    rcx,[rip+0xd21884]        # 2e16c1c <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x1ac>
    0x20f5398: mov    al,0x2
    0x20f539a: mov    rdi,r15
    0x20f539d: mov    edx,ebp
    0x20f539f: mov    r8d,ebx
    0x20f53a2: push   r9
    0x20f53a4: push   r9
    0x20f53a6: call   r12
    0x20f53a9: add    rsp,0x20
    0x20f53ad: jmp    20f53b3
    0x20f53af: add    rsp,0x10
    0x20f53b3: pop    rbx
    0x20f53b4: pop    r12
    0x20f53b6: pop    r14
    0x20f53b8: pop    r15
    0x20f53ba: pop    rbp
    0x20f53bb: ret
    */
    throw "TODO: reconstruct 0x20f52f0";
}
// XP2 pending 0x20f4660
AutoVariableString GameCore::AI::MayhemTracker::toString() const {
    /* XP2 assembly
    0x20f4660: push   r14
    0x20f4662: push   rbx
    0x20f4663: push   rax
    0x20f4664: mov    r14,rsi
    0x20f4667: mov    rbx,rdi
    0x20f466a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20f466f: mov    esi,0x10
    0x20f4674: mov    rdi,rbx
    0x20f4677: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20f467c: movss  xmm0,DWORD PTR [r14]
    0x20f4681: cvtss2sd xmm0,xmm0
    0x20f4685: lea    rsi,[rip+0xd22602]        # 2e16c8e <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x21e>
    0x20f468c: mov    al,0x1
    0x20f468e: mov    rdi,rbx
    0x20f4691: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20f4696: mov    rax,rbx
    0x20f4699: add    rsp,0x8
    0x20f469d: pop    rbx
    0x20f469e: pop    r14
    0x20f46a0: ret
    0x20f46a1: mov    r14,rax
    0x20f46a4: mov    rdi,rbx
    0x20f46a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20f46ac: mov    rdi,r14
    0x20f46af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f4660";
}
#endif // XP2 scaffold
