#include "xp2/GameCore/AI/TacticalAiRecruiter.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21a34e0
TacticalAiRecruiter::TacticalAiRecruiter() {
    /* XP2 assembly
    0x21a34e0: push   rbx
    0x21a34e1: mov    rbx,rdi
    0x21a34e4: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x21a34e9: mov    rax,QWORD PTR [rip+0x196ee20]        # 3b12310 <vtable for GameCore::AI::TacticalAiRecruiter+0xf19d8>
    0x21a34f0: add    rax,0x10
    0x21a34f4: mov    QWORD PTR [rbx],rax
    0x21a34f7: pop    rbx
    0x21a34f8: ret
    */
    xp2::unimplemented(0x21a34e0);
}

// XP2 pending 0x21a3d10
bool TacticalAiRecruiter::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x21a3d10: push   r15
    0x21a3d12: push   r14
    0x21a3d14: push   r13
    0x21a3d16: push   r12
    0x21a3d18: push   rbx
    0x21a3d19: mov    r14,rsi
    0x21a3d1c: mov    rdi,r14
    0x21a3d1f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21a3d24: mov    r13,rax
    0x21a3d27: mov    rdi,r14
    0x21a3d2a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a3d2f: cmp    r13,rax
    0x21a3d32: je     21a3ec7
    0x21a3d38: mov    r12,QWORD PTR [rip+0x196e411]        # 3b12150 <GameCore::PSEUDOYIELD_UNIT_EXPLORER-0xee5cc>
    0x21a3d3f: jmp    21a3e30
    0x21a3d44: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d48: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x21a3d4d: cmp    eax,0x2
    0x21a3d50: jne    21a3dbe
    0x21a3d52: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d56: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21a3d5b: mov    rdi,rax
    0x21a3d5e: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21a3d63: test   rax,rax
    0x21a3d66: je     21a3dbe
    0x21a3d68: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d6c: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21a3d71: mov    rdi,rax
    0x21a3d74: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21a3d79: mov    rdi,rax
    0x21a3d7c: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21a3d81: cmp    eax,DWORD PTR [r12]
    0x21a3d85: jne    21a3dbe
    0x21a3d87: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d8b: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x21a3d90: test   eax,eax
    0x21a3d92: js     21a3e1c
    0x21a3d98: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x21a3d9d: mov    r15,rax
    0x21a3da0: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3da4: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x21a3da9: mov    rdi,r15
    0x21a3dac: mov    esi,eax
    0x21a3dae: call   1f14790 <GameCore::Barbarian::Manager::GetRampageTarget(int) const@plt>
    0x21a3db3: cmp    eax,0xffffffff
    0x21a3db6: jne    21a3eb2
    0x21a3dbc: jmp    21a3e1c
    0x21a3dbe: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3dc2: call   1fb4090 <GameCore::Unit::Instance::GetParkCharges() const@plt>
    0x21a3dc7: test   eax,eax
    0x21a3dc9: jle    21a3e03
    0x21a3dcb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21a3dd0: mov    r15,rax
    0x21a3dd3: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3dd7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21a3ddc: mov    rdi,r15
    0x21a3ddf: mov    esi,eax
    0x21a3de1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21a3de6: mov    rdi,rax
    0x21a3de9: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21a3dee: mov    rdi,rax
    0x21a3df1: call   1e179e0 <GameCore::AI::CultureAi::GetBestParkSpot() const@plt>
    0x21a3df6: test   eax,eax
    0x21a3df8: jns    21a3ea0
    0x21a3dfe: jmp    21a3eb2
    0x21a3e03: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e07: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21a3e0c: mov    rdi,rax
    0x21a3e0f: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x21a3e14: test   al,al
    0x21a3e16: je     21a3eb2
    0x21a3e1c: mov    rsi,r13
    0x21a3e1f: lea    r13,[r13-0x8]
    0x21a3e23: mov    rdi,r14
    0x21a3e26: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x21a3e2b: jmp    21a3eb2
    0x21a3e30: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e34: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x21a3e39: mov    rdi,rax
    0x21a3e3c: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x21a3e41: test   al,al
    0x21a3e43: je     21a3e52
    0x21a3e45: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e49: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a3e4e: test   al,al
    0x21a3e50: je     21a3eb2
    0x21a3e52: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e56: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x21a3e5b: cmp    eax,0x2
    0x21a3e5e: jl     21a3ea0
    0x21a3e60: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e64: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a3e69: test   al,al
    0x21a3e6b: jne    21a3ea0
    0x21a3e6d: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e71: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a3e76: mov    rdi,rax
    0x21a3e79: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21a3e7e: test   al,al
    0x21a3e80: je     21a3ea0
    0x21a3e82: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e86: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x21a3e8b: test   eax,eax
    0x21a3e8d: jle    21a3d44
    0x21a3e93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a3ea0: lea    rbx,[r13-0x8]
    0x21a3ea4: mov    rdi,r14
    0x21a3ea7: mov    rsi,r13
    0x21a3eaa: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x21a3eaf: mov    r13,rbx
    0x21a3eb2: add    r13,0x8
    0x21a3eb6: mov    rdi,r14
    0x21a3eb9: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a3ebe: cmp    r13,rax
    0x21a3ec1: jne    21a3e30
    0x21a3ec7: mov    rdi,r14
    0x21a3eca: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a3ecf: test   eax,eax
    0x21a3ed1: setne  al
    0x21a3ed4: pop    rbx
    0x21a3ed5: pop    r12
    0x21a3ed7: pop    r13
    0x21a3ed9: pop    r14
    0x21a3edb: pop    r15
    0x21a3edd: ret
    */
    xp2::unimplemented(0x21a3d10);
}

} // namespace xp2::GameCore::AI
