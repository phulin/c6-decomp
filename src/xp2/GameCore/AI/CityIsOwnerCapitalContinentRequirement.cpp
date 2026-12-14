#include "xp2/GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef070
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityIsOwnerCapitalContinentRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef070: xor    eax,eax
    0x20ef072: ret
    */
    xp2::unimplemented(0x20ef070);
}

// XP2 pending 0x20ef080
bool CityIsOwnerCapitalContinentRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef080: push   rbp
    0x20ef081: push   r14
    0x20ef083: push   rbx
    0x20ef084: mov    rbx,rsi
    0x20ef087: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ef08b: test   rdi,rdi
    0x20ef08e: je     20ef0e7
    0x20ef090: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20ef095: mov    ebp,eax
    0x20ef097: cmp    ebp,0xffffffff
    0x20ef09a: je     20ef0e7
    0x20ef09c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20ef0a1: mov    rdi,rax
    0x20ef0a4: mov    esi,ebp
    0x20ef0a6: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20ef0ab: mov    r14,rax
    0x20ef0ae: mov    rdi,r14
    0x20ef0b1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20ef0b6: mov    rdi,rax
    0x20ef0b9: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x20ef0be: mov    bpl,0x1
    0x20ef0c1: test   rax,rax
    0x20ef0c4: je     20ef0e9
    0x20ef0c6: mov    rdi,r14
    0x20ef0c9: call   1e61db0 <GameCore::Player::Instance::GetCapitalContinent() const@plt>
    0x20ef0ce: mov    r14d,eax
    0x20ef0d1: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ef0d5: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x20ef0da: mov    rdi,rax
    0x20ef0dd: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x20ef0e2: cmp    r14d,eax
    0x20ef0e5: je     20ef0e9
    0x20ef0e7: xor    ebp,ebp
    0x20ef0e9: mov    eax,ebp
    0x20ef0eb: pop    rbx
    0x20ef0ec: pop    r14
    0x20ef0ee: pop    rbp
    0x20ef0ef: ret
    */
    xp2::unimplemented(0x20ef080);
}

} // namespace xp2::GameCore::AI
