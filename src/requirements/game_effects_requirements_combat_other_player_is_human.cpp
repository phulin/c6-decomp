
#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatOtherPlayerIsHuman
// XP2 pending 0x2506920
GameEffects::Requirements::CombatOtherPlayerIsHuman::CombatOtherPlayerIsHuman() {
    /* XP2 assembly
    0x2506920: push   rbx
    0x2506921: mov    rbx,rdi
    0x2506924: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2506929: mov    rax,QWORD PTR [rip+0x1608a60]        # 3b0f390 <vtable for GameEffects::Requirements::CombatOtherPlayerIsHuman+0xc3f48>
    0x2506930: add    rax,0x10
    0x2506934: mov    QWORD PTR [rbx],rax
    0x2506937: pop    rbx
    0x2506938: ret
    */
    throw "TODO: reconstruct 0x2506920";
}
// XP2 pending 0x2377d40
GameEffects::Requirements::CombatOtherPlayerIsHuman::~CombatOtherPlayerIsHuman() {
    /* XP2 assembly
    0x2377d40: push   rbx
    0x2377d41: mov    rbx,rdi
    0x2377d44: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2377d49: mov    rdi,rbx
    0x2377d4c: pop    rbx
    0x2377d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2377d40";
}
// XP2 pending 0x2377d10
const char * GameEffects::Requirements::CombatOtherPlayerIsHuman::GetTypeName() {
    /* XP2 assembly
    0x2377d10: lea    rax,[rip+0xb2403e]        # 2e9bd55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6625>
    0x2377d17: ret
    */
    throw "TODO: reconstruct 0x2377d10";
}
// XP2 pending 0x2377d20
void GameEffects::Requirements::CombatOtherPlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377d20: ret
    */
    throw "TODO: reconstruct 0x2377d20";
}
// XP2 pending 0x2377d30
bool GameEffects::Requirements::CombatOtherPlayerIsHuman::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2377d30: mov    al,0x1
    0x2377d32: ret
    */
    throw "TODO: reconstruct 0x2377d30";
}
// XP2 pending 0x2377d60
GameEffects::RequirementState GameEffects::Requirements::CombatOtherPlayerIsHuman::Test() {
    /* XP2 assembly
    0x2377d60: push   rbp
    0x2377d61: push   r14
    0x2377d63: push   rbx
    0x2377d64: mov    rbx,rdi
    0x2377d67: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2377d6c: mov    rdi,QWORD PTR [rax]
    0x2377d6f: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2377d74: mov    r14,rax
    0x2377d77: mov    rdi,rbx
    0x2377d7a: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2377d7f: mov    rdi,QWORD PTR [rax]
    0x2377d82: call   1e833a0 <GameEffects::IProposedCombatInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x2377d87: mov    rbx,rax
    0x2377d8a: test   r14,r14
    0x2377d8d: je     2377e99
    0x2377d93: test   rbx,rbx
    0x2377d96: je     2377e99
    0x2377d9c: mov    rax,QWORD PTR [r14]
    0x2377d9f: mov    rdi,r14
    0x2377da2: call   QWORD PTR [rax+0x8]
    0x2377da5: mov    r14,rax
    0x2377da8: mov    rax,QWORD PTR [rbx]
    0x2377dab: mov    rdi,rbx
    0x2377dae: call   QWORD PTR [rax+0x8]
    0x2377db1: mov    rbx,rax
    0x2377db4: test   r14,r14
    0x2377db7: je     2377e99
    0x2377dbd: test   rbx,rbx
    0x2377dc0: je     2377e99
    0x2377dc6: mov    rdi,QWORD PTR [rbx+0x8]
    0x2377dca: test   rdi,rdi
    0x2377dcd: je     2377de2
    0x2377dcf: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2377dd4: mov    ebp,eax
    0x2377dd6: mov    rdi,r14
    0x2377dd9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2377dde: cmp    ebp,eax
    0x2377de0: je     2377dfd
    0x2377de2: mov    rdi,QWORD PTR [rbx]
    0x2377de5: test   rdi,rdi
    0x2377de8: je     2377e14
    0x2377dea: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2377def: mov    ebp,eax
    0x2377df1: mov    rdi,r14
    0x2377df4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2377df9: cmp    ebp,eax
    0x2377dfb: jne    2377e14
    0x2377dfd: mov    rdi,QWORD PTR [rbx+0x18]
    0x2377e01: test   rdi,rdi
    0x2377e04: jne    2377e55
    0x2377e06: mov    rdi,QWORD PTR [rbx+0x10]
    0x2377e0a: test   rdi,rdi
    0x2377e0d: jne    2377e64
    0x2377e0f: jmp    2377e99
    0x2377e14: mov    rdi,QWORD PTR [rbx+0x18]
    0x2377e18: test   rdi,rdi
    0x2377e1b: je     2377e30
    0x2377e1d: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2377e22: mov    ebp,eax
    0x2377e24: mov    rdi,r14
    0x2377e27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2377e2c: cmp    ebp,eax
    0x2377e2e: je     2377e4c
    0x2377e30: mov    rdi,QWORD PTR [rbx+0x10]
    0x2377e34: test   rdi,rdi
    0x2377e37: je     2377e99
    0x2377e39: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2377e3e: mov    ebp,eax
    0x2377e40: mov    rdi,r14
    0x2377e43: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2377e48: cmp    ebp,eax
    0x2377e4a: jne    2377e99
    0x2377e4c: mov    rdi,QWORD PTR [rbx+0x8]
    0x2377e50: test   rdi,rdi
    0x2377e53: je     2377e5c
    0x2377e55: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2377e5a: jmp    2377e69
    0x2377e5c: mov    rdi,QWORD PTR [rbx]
    0x2377e5f: test   rdi,rdi
    0x2377e62: je     2377e99
    0x2377e64: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2377e69: mov    ebx,eax
    0x2377e6b: cmp    ebx,0xffffffff
    0x2377e6e: je     2377e99
    0x2377e70: mov    edi,ebx
    0x2377e72: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2377e77: mov    rdi,rax
    0x2377e7a: call   1fb0e60 <GameCore::Player::Instance::IsValid() const@plt>
    0x2377e7f: test   al,al
    0x2377e81: je     2377e99
    0x2377e83: mov    edi,ebx
    0x2377e85: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2377e8a: mov    rdi,rax
    0x2377e8d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2377e92: xor    al,0x1
    0x2377e94: movzx  eax,al
    0x2377e97: jmp    2377e9e
    0x2377e99: mov    eax,0x1
    0x2377e9e: pop    rbx
    0x2377e9f: pop    r14
    0x2377ea1: pop    rbp
    0x2377ea2: ret
    */
    throw "TODO: reconstruct 0x2377d60";
}
#endif // XP2 scaffold
