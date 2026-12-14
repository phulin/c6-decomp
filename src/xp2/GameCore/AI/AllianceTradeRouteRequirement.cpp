#include "xp2/GameCore/AI/AllianceTradeRouteRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f1d10
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> AllianceTradeRouteRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1d10: xor    eax,eax
    0x20f1d12: ret
    */
    xp2::unimplemented(0x20f1d10);
}

// XP2 pending 0x20f1d20
bool AllianceTradeRouteRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1d20: push   r15
    0x20f1d22: push   r14
    0x20f1d24: push   r13
    0x20f1d26: push   r12
    0x20f1d28: push   rbx
    0x20f1d29: sub    rsp,0x10
    0x20f1d2d: mov    r12,rsi
    0x20f1d30: mov    rdi,QWORD PTR [r12+0x80]
    0x20f1d38: test   rdi,rdi
    0x20f1d3b: je     20f1def
    0x20f1d41: cmp    DWORD PTR [r12+0x40],0xffffffff
    0x20f1d47: je     20f1def
    0x20f1d4d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20f1d52: mov    rbx,rax
    0x20f1d55: mov    rdi,rbx
    0x20f1d58: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20f1d5d: mov    QWORD PTR [rsp+0x8],rax
    0x20f1d62: mov    rdi,rbx
    0x20f1d65: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20f1d6a: mov    QWORD PTR [rsp],rax
    0x20f1d6e: lea    rdi,[rsp+0x8]
    0x20f1d73: mov    rsi,rsp
    0x20f1d76: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20f1d7b: test   al,al
    0x20f1d7d: je     20f1def
    0x20f1d7f: lea    r14,[rsp+0x8]
    0x20f1d84: mov    r15,rsp
    0x20f1d87: mov    rdi,r14
    0x20f1d8a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20f1d8f: mov    rdi,rax
    0x20f1d92: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20f1d97: mov    rdi,rax
    0x20f1d9a: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x20f1d9f: mov    r13,rax
    0x20f1da2: mov    rdi,r13
    0x20f1da5: call   1e65920 <GameCore::AI::Trade::City::begin() const@plt>
    0x20f1daa: mov    rbx,rax
    0x20f1dad: mov    rdi,r13
    0x20f1db0: call   1e0db40 <GameCore::AI::Trade::City::end() const@plt>
    0x20f1db5: mov    r13,rax
    0x20f1db8: cmp    rbx,r13
    0x20f1dbb: je     20f1dd8
    0x20f1dbd: nop    DWORD PTR [rax]
    0x20f1dc0: mov    rdi,rbx
    0x20f1dc3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20f1dc8: cmp    eax,DWORD PTR [r12+0x40]
    0x20f1dcd: je     20f1dff
    0x20f1dcf: add    rbx,0x10
    0x20f1dd3: cmp    r13,rbx
    0x20f1dd6: jne    20f1dc0
    0x20f1dd8: mov    rdi,r14
    0x20f1ddb: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20f1de0: mov    rdi,r14
    0x20f1de3: mov    rsi,r15
    0x20f1de6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20f1deb: test   al,al
    0x20f1ded: jne    20f1d87
    0x20f1def: xor    eax,eax
    0x20f1df1: add    rsp,0x10
    0x20f1df5: pop    rbx
    0x20f1df6: pop    r12
    0x20f1df8: pop    r13
    0x20f1dfa: pop    r14
    0x20f1dfc: pop    r15
    0x20f1dfe: ret
    0x20f1dff: mov    al,0x1
    0x20f1e01: jmp    20f1df1
    */
    xp2::unimplemented(0x20f1d20);
}

} // namespace xp2::GameCore::AI
