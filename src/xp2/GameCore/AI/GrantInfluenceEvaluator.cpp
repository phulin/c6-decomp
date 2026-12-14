#include "xp2/GameCore/AI/GrantInfluenceEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208bbc0
GameCore::FixedPoint GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208bbc0: push   rbp
    0x208bbc1: push   r15
    0x208bbc3: push   r14
    0x208bbc5: push   r13
    0x208bbc7: push   r12
    0x208bbc9: push   rbx
    0x208bbca: sub    rsp,0x28
    0x208bbce: mov    r13,rdx
    0x208bbd1: mov    r15,rsi
    0x208bbd4: mov    r14,rdi
    0x208bbd7: mov    rdi,r13
    0x208bbda: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x208bbdf: test   al,al
    0x208bbe1: je     208bcee
    0x208bbe7: mov    rdi,r13
    0x208bbea: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x208bbef: test   al,al
    0x208bbf1: je     208bcee
    0x208bbf7: mov    rdi,r15
    0x208bbfa: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bbff: mov    rbp,rax
    0x208bc02: mov    rdi,rbp
    0x208bc05: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208bc0a: mov    ebx,eax
    0x208bc0c: mov    rdi,rbp
    0x208bc0f: call   1fb94e0 <GameCore::Player::Influence::GetTokensPerThreshold() const@plt>
    0x208bc14: mov    r12d,eax
    0x208bc17: add    r12d,ebx
    0x208bc1a: mov    rdi,r15
    0x208bc1d: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208bc22: lea    rbp,[rsp+0x20]
    0x208bc27: mov    rdi,rbp
    0x208bc2a: mov    rsi,rax
    0x208bc2d: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208bc32: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208bc37: mov    rdi,rax
    0x208bc3a: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x208bc3f: mov    esi,0x1
    0x208bc44: mov    rdi,rax
    0x208bc47: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x208bc4c: mov    ebx,eax
    0x208bc4e: mov    rdi,r13
    0x208bc51: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208bc56: mov    rdi,rax
    0x208bc59: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x208bc5e: mov    rdi,rsp
    0x208bc61: xor    esi,esi
    0x208bc63: xor    ecx,ecx
    0x208bc65: mov    rdx,rbp
    0x208bc68: mov    r8d,ebx
    0x208bc6b: mov    r9,r15
    0x208bc6e: push   rax
    0x208bc6f: push   r13
    0x208bc71: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x208bc76: add    rsp,0x10
    0x208bc7a: mov    rdi,r13
    0x208bc7d: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bc82: mov    rdi,rax
    0x208bc85: call   1fac0a0 <GameCore::Player::Influence::HasSuzerain() const@plt>
    0x208bc8a: test   al,al
    0x208bc8c: je     208bcfd
    0x208bc8e: mov    rdi,r13
    0x208bc91: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bc96: mov    rdi,rax
    0x208bc99: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x208bc9e: mov    ebx,eax
    0x208bca0: mov    rdi,r15
    0x208bca3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bca8: cmp    ebx,eax
    0x208bcaa: je     208bd1a
    0x208bcac: mov    rdi,r13
    0x208bcaf: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bcb4: mov    rdi,rax
    0x208bcb7: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208bcbc: mov    ebx,eax
    0x208bcbe: mov    rdi,r13
    0x208bcc1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bcc6: mov    rbp,rax
    0x208bcc9: mov    rdi,r15
    0x208bccc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bcd1: mov    rdi,rbp
    0x208bcd4: mov    esi,eax
    0x208bcd6: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x208bcdb: sub    ebx,eax
    0x208bcdd: cmp    ebx,r12d
    0x208bce0: jge    208bd1a
    0x208bce2: lea    rbx,[rsp+0x10]
    0x208bce7: mov    esi,0x4b
    0x208bcec: jmp    208bd07
    0x208bcee: xor    esi,esi
    0x208bcf0: mov    rdi,r14
    0x208bcf3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208bcf8: jmp    208be0d
    0x208bcfd: lea    rbx,[rsp+0x10]
    0x208bd02: mov    esi,0x32
    0x208bd07: mov    rdi,rbx
    0x208bd0a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208bd0f: mov    rdi,rsp
    0x208bd12: mov    rsi,rbx
    0x208bd15: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208bd1a: mov    rdi,r15
    0x208bd1d: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bd22: mov    rdi,rax
    0x208bd25: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x208bd2a: test   eax,eax
    0x208bd2c: jle    208bd95
    0x208bd2e: mov    rdi,r15
    0x208bd31: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x208bd36: mov    rdi,rax
    0x208bd39: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x208bd3e: cmp    eax,0xffffffff
    0x208bd41: je     208bd95
    0x208bd43: mov    rdi,r13
    0x208bd46: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x208bd4b: mov    rdi,rax
    0x208bd4e: call   1f5f950 <GameCore::Player::Cities::GetOriginalCapitalCity() const@plt>
    0x208bd53: test   rax,rax
    0x208bd56: je     208bd95
    0x208bd58: mov    rdi,rax
    0x208bd5b: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x208bd60: mov    rdi,rax
    0x208bd63: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x208bd68: mov    ebx,eax
    0x208bd6a: mov    rdi,r15
    0x208bd6d: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x208bd72: mov    rdi,rax
    0x208bd75: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x208bd7a: cmp    ebx,eax
    0x208bd7c: jne    208bd95
    0x208bd7e: mov    rdi,r15
    0x208bd81: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bd86: mov    rdi,rax
    0x208bd89: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x208bd8e: add    eax,0x1
    0x208bd91: imul   r12d,eax
    0x208bd95: mov    ebp,r12d
    0x208bd98: mov    rdi,r15
    0x208bd9b: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208bda0: lea    rdi,[rsp+0x8]
    0x208bda5: mov    rsi,rax
    0x208bda8: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208bdad: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208bdb2: mov    rdi,rax
    0x208bdb5: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x208bdba: mov    esi,0x1
    0x208bdbf: mov    rdi,rax
    0x208bdc2: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x208bdc7: mov    ebx,eax
    0x208bdc9: mov    rdi,r13
    0x208bdcc: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208bdd1: mov    rdi,rax
    0x208bdd4: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x208bdd9: lea    r12,[rsp+0x18]
    0x208bdde: mov    ecx,0x0
    0x208bde3: mov    rdi,r12
    0x208bde6: mov    esi,ebp
    0x208bde8: lea    rdx,[rsp+0x8]
    0x208bded: mov    r8d,ebx
    0x208bdf0: mov    r9,r15
    0x208bdf3: push   rax
    0x208bdf4: push   r13
    0x208bdf6: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x208bdfb: add    rsp,0x10
    0x208bdff: mov    rdx,rsp
    0x208be02: mov    rdi,r14
    0x208be05: mov    rsi,r12
    0x208be08: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x208be0d: mov    rax,r14
    0x208be10: add    rsp,0x28
    0x208be14: pop    rbx
    0x208be15: pop    r12
    0x208be17: pop    r13
    0x208be19: pop    r14
    0x208be1b: pop    r15
    0x208be1d: pop    rbp
    0x208be1e: ret
    */
    xp2::unimplemented(0x208bbc0);
}

// XP2 pending 0x208be20
bool GrantInfluenceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208be20: push   r14
    0x208be22: push   rbx
    0x208be23: push   rax
    0x208be24: mov    r14,rsi
    0x208be27: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208be2c: mov    rbx,rax
    0x208be2f: mov    rdi,rbx
    0x208be32: call   1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x208be37: test   al,al
    0x208be39: je     208be60
    0x208be3b: mov    rdi,rbx
    0x208be3e: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208be43: test   eax,eax
    0x208be45: jle    208be60
    0x208be47: mov    rdi,r14
    0x208be4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208be4f: mov    rdi,rbx
    0x208be52: mov    esi,eax
    0x208be54: add    rsp,0x8
    0x208be58: pop    rbx
    0x208be59: pop    r14
    0x208be5b: jmp    1e52220 <GameCore::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes) const@plt>
    0x208be60: xor    eax,eax
    0x208be62: add    rsp,0x8
    0x208be66: pop    rbx
    0x208be67: pop    r14
    0x208be69: ret
    */
    xp2::unimplemented(0x208be20);
}

// XP2 pending 0x208be70
void GrantInfluenceEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208be70: ret
    */
    xp2::unimplemented(0x208be70);
}

// XP2 pending 0x208be80
void GrantInfluenceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208be80: push   rbp
    0x208be81: push   r15
    0x208be83: push   r14
    0x208be85: push   r12
    0x208be87: push   rbx
    0x208be88: mov    r14,rsi
    0x208be8b: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x208be90: mov    r12,rax
    0x208be93: mov    rdi,r12
    0x208be96: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208be9b: mov    r15d,eax
    0x208be9e: mov    rdi,r14
    0x208bea1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bea6: mov    rdi,rax
    0x208bea9: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208beae: mov    ebp,eax
    0x208beb0: add    ebp,0x1
    0x208beb3: cmp    ebp,r15d
    0x208beb6: cmovg  ebp,r15d
    0x208beba: test   ebp,ebp
    0x208bebc: jle    208bed9
    0x208bebe: xor    ebx,ebx
    0x208bec0: mov    rdi,r14
    0x208bec3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bec8: mov    rdi,r12
    0x208becb: mov    esi,eax
    0x208becd: call   1efccd0 <GameCore::Player::Influence::GiveTokenToPlayer(GameCore::PlayerTypes)@plt>
    0x208bed2: add    ebx,0x1
    0x208bed5: cmp    ebx,ebp
    0x208bed7: jl     208bec0
    0x208bed9: pop    rbx
    0x208beda: pop    r12
    0x208bedc: pop    r14
    0x208bede: pop    r15
    0x208bee0: pop    rbp
    0x208bee1: ret
    */
    xp2::unimplemented(0x208be80);
}

// XP2 pending 0x20935c0
GameCore::FixedPoint GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20935c0: push   rbx
    0x20935c1: mov    rbx,rdi
    0x20935c4: xor    esi,esi
    0x20935c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935cb: mov    rax,rbx
    0x20935ce: pop    rbx
    0x20935cf: ret
    */
    xp2::unimplemented(0x20935c0);
}

// XP2 pending 0x20935d0
GameCore::FixedPoint GrantInfluenceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935d0: push   rbx
    0x20935d1: mov    rbx,rdi
    0x20935d4: xor    esi,esi
    0x20935d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935db: mov    rax,rbx
    0x20935de: pop    rbx
    0x20935df: ret
    */
    xp2::unimplemented(0x20935d0);
}

} // namespace xp2::GameCore::AI
