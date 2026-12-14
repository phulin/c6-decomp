#include "xp2/GameCore/Unit/Operations/RemoveImprovement.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da9d20
void RemoveImprovement::Register() {
    /* XP2 assembly
    0x2da9d20: push   r14
    0x2da9d22: push   rbx
    0x2da9d23: push   rax
    0x2da9d24: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2da9d29: mov    rbx,rax
    0x2da9d2c: mov    rax,QWORD PTR [rbx]
    0x2da9d2f: mov    r14,QWORD PTR [rax+0xb8]
    0x2da9d36: call   1f79da0 <GameCore::Unit::Operations::RemoveImprovement::Create()@plt>
    0x2da9d3b: mov    rdi,rbx
    0x2da9d3e: mov    rsi,rax
    0x2da9d41: mov    rax,r14
    0x2da9d44: add    rsp,0x8
    0x2da9d48: pop    rbx
    0x2da9d49: pop    r14
    0x2da9d4b: jmp    rax
    */
    xp2::unimplemented(0x2da9d20);
}

// XP2 pending 0x2da9d50
GameCore::Unit::Operations::RemoveImprovement * RemoveImprovement::Create() {
    /* XP2 assembly
    0x2da9d50: push   rbx
    0x2da9d51: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da9d56: lea    rdx,[rip+0x1ed3be]        # 2f9711b <typeinfo name for GameCore::Unit::Operations::RemoveHeresy+0x2b>
    0x2da9d5d: mov    edi,0x10
    0x2da9d62: mov    ecx,0x1e
    0x2da9d67: mov    r8d,0x33
    0x2da9d6d: xor    r9d,r9d
    0x2da9d70: mov    esi,eax
    0x2da9d72: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da9d77: mov    rbx,rax
    0x2da9d7a: mov    rdi,rbx
    0x2da9d7d: call   1e3ec40 <GameCore::Unit::Operations::RemoveImprovement::RemoveImprovement()@plt>
    0x2da9d82: mov    rax,rbx
    0x2da9d85: pop    rbx
    0x2da9d86: ret
    */
    xp2::unimplemented(0x2da9d50);
}

// XP2 pending 0x2da9dc0
RemoveImprovement::RemoveImprovement() {
    /* XP2 assembly
    0x2da9dc0: push   rbx
    0x2da9dc1: mov    rbx,rdi
    0x2da9dc4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2da9dc9: mov    rax,QWORD PTR [rip+0xd5c800]        # 3b065d0 <vtable for GameCore::Unit::Operations::RemoveImprovement+0x6060>
    0x2da9dd0: add    rax,0x10
    0x2da9dd4: mov    QWORD PTR [rbx],rax
    0x2da9dd7: call   1f2c190 <GameCore::Unit::Operations::RemoveImprovement::GetOperationHash()@plt>
    0x2da9ddc: mov    DWORD PTR [rbx+0xc],eax
    0x2da9ddf: pop    rbx
    0x2da9de0: ret
    */
    xp2::unimplemented(0x2da9dc0);
}

// XP2 pending 0x2da9df0
bool RemoveImprovement::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2da9df0: push   rbp
    0x2da9df1: push   r15
    0x2da9df3: push   r14
    0x2da9df5: push   rbx
    0x2da9df6: push   rax
    0x2da9df7: mov    r14,rcx
    0x2da9dfa: mov    rbx,rsi
    0x2da9dfd: xor    ebp,ebp
    0x2da9dff: test   rbx,rbx
    0x2da9e02: je     2da9f37
    0x2da9e08: test   r14,r14
    0x2da9e0b: je     2da9f37
    0x2da9e11: mov    rdi,rbx
    0x2da9e14: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2da9e19: test   eax,eax
    0x2da9e1b: jle    2da9f35
    0x2da9e21: mov    rdi,rbx
    0x2da9e24: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2da9e29: test   al,al
    0x2da9e2b: je     2da9f35
    0x2da9e31: mov    rdi,rbx
    0x2da9e34: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2da9e39: test   al,al
    0x2da9e3b: jne    2da9f35
    0x2da9e41: mov    rdi,r14
    0x2da9e44: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2da9e49: cmp    eax,0xffffffff
    0x2da9e4c: je     2da9f35
    0x2da9e52: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2da9e57: mov    rbp,rax
    0x2da9e5a: mov    rdi,r14
    0x2da9e5d: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2da9e62: mov    rdi,rbp
    0x2da9e65: mov    esi,eax
    0x2da9e67: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2da9e6c: mov    rdi,rax
    0x2da9e6f: call   1fa2ad0 <GameCore::Definition::Improvement::IsRemovable() const@plt>
    0x2da9e74: test   al,al
    0x2da9e76: je     2da9f35
    0x2da9e7c: call   1f8ec00 <GameCore::Game::Fallout::Manager::GetInstance()@plt>
    0x2da9e81: mov    rbp,rax
    0x2da9e84: mov    rdi,r14
    0x2da9e87: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2da9e8c: mov    rdi,rbp
    0x2da9e8f: mov    esi,eax
    0x2da9e91: call   1f49cf0 <GameCore::Game::Fallout::Manager::HasFallout(int) const@plt>
    0x2da9e96: test   al,al
    0x2da9e98: je     2da9ec4
    0x2da9e9a: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x2da9e9f: mov    r15,rax
    0x2da9ea2: mov    rdi,r14
    0x2da9ea5: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2da9eaa: mov    ebp,eax
    0x2da9eac: mov    rdi,r14
    0x2da9eaf: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2da9eb4: mov    rdi,r15
    0x2da9eb7: mov    esi,ebp
    0x2da9eb9: mov    edx,eax
    0x2da9ebb: call   1f40440 <GameCore::Rules::Players::Instance::IsAllowedToWorkFallout(GameCore::PlayerTypes, int)@plt>
    0x2da9ec0: test   al,al
    0x2da9ec2: je     2da9f35
    0x2da9ec4: mov    rdi,r14
    0x2da9ec7: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2da9ecc: mov    r15d,eax
    0x2da9ecf: mov    rdi,rbx
    0x2da9ed2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da9ed7: mov    bpl,0x1
    0x2da9eda: cmp    r15d,eax
    0x2da9edd: je     2da9f37
    0x2da9edf: mov    rdi,r14
    0x2da9ee2: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2da9ee7: mov    r15d,eax
    0x2da9eea: mov    rdi,rbx
    0x2da9eed: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da9ef2: cmp    r15d,eax
    0x2da9ef5: je     2da9f37
    0x2da9ef7: mov    rdi,r14
    0x2da9efa: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2da9eff: cmp    eax,0xffffffff
    0x2da9f02: je     2da9f35
    0x2da9f04: mov    rdi,r14
    0x2da9f07: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2da9f0c: mov    edi,eax
    0x2da9f0e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2da9f13: mov    rdi,rax
    0x2da9f16: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2da9f1b: mov    rdi,rax
    0x2da9f1e: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2da9f23: mov    ebp,eax
    0x2da9f25: mov    rdi,rbx
    0x2da9f28: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da9f2d: cmp    ebp,eax
    0x2da9f2f: sete   bpl
    0x2da9f33: jmp    2da9f37
    0x2da9f35: xor    ebp,ebp
    0x2da9f37: mov    eax,ebp
    0x2da9f39: add    rsp,0x8
    0x2da9f3d: pop    rbx
    0x2da9f3e: pop    r14
    0x2da9f40: pop    r15
    0x2da9f42: pop    rbp
    0x2da9f43: ret
    */
    xp2::unimplemented(0x2da9df0);
}

// XP2 pending 0x2daa0a0
RemoveImprovement::~RemoveImprovement() {
    /* XP2 assembly
    0x2daa0a0: push   rbx
    0x2daa0a1: mov    rbx,rdi
    0x2daa0a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daa0a9: mov    rdi,rbx
    0x2daa0ac: pop    rbx
    0x2daa0ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daa0a0);
}

} // namespace xp2::GameCore::Unit::Operations
