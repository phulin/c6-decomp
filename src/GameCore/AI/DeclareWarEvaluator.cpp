#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"

namespace GameCore::AI {

bool ms_bForceDeclarWarWithHuman = false;

// Linux XP2 RVA 0x2086900
GameCore::FixedPoint DeclareWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    namespace war = Simulation::Diplomacy::War;
    namespace eval = Simulation::WarEvaluation;
    if (ms_bForceDeclarWarWithHuman && !owner.game->IsHuman(owner.GetID()) &&
        other.game->IsHuman(other.GetID())) return 20;

    const auto& indices = GlobalAi::Get().indices;
    DiplomaticActions action{-1};
    switch (static_cast<unsigned>(warType)) {
    case war::formal: action = indices.diplomacy.DIPLOACTION_DECLARE_FORMAL_WAR; break;
    case war::holy: action = indices.diplomacy.DIPLOACTION_DECLARE_HOLY_WAR; break;
    case war::liberation: action = indices.diplomacy.DIPLOACTION_DECLARE_LIBERATION_WAR; break;
    case war::reconquest: action = indices.diplomacy.DIPLOACTION_DECLARE_RECONQUEST_WAR; break;
    case war::protectorate: action = indices.diplomacy.DIPLOACTION_DECLARE_PROTECTORATE_WAR; break;
    case war::colonial: action = indices.diplomacy.DIPLOACTION_DECLARE_COLONIAL_WAR; break;
    case war::territorial: action = indices.diplomacy.DIPLOACTION_DECLARE_TERRITORIAL_WAR; break;
    case war::golden: action = indices.diplomacy.DIPLOACTION_DECLARE_GOLDEN_AGE_WAR; break;
    case war::retribution: action = indices.diplomacy.DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION; break;
    case war::ideological: action = indices.diplomacy.DIPLOACTION_DECLARE_IDEOLOGICAL_WAR; break;
    }
    const auto preference = eval::Preference(*diplo, other, action);
    if (preference == DiplomaticPreference::DISFAVORED) return eval::invalid;
    const auto& handler = diplo->GetDiploActionEvaluators()[other.GetID()];
    auto value = handler.GetWarValue();
    const auto cost = handler.GetWarCost();
    if (preference == DiplomaticPreference::FAVORED) {
        value += std::max(cost, FixedPoint{0});
    } else {
        value += cost;
        const PlayerTypes opponent{other.GetID()};
        if (!diplo->IsMajorThreat(opponent))
            value += ValueManager::WarmongerCost(warType, eval::Discount(owner), 0, owner, opponent);
    }
    return value;
}

// XP2 pending 0x2086ba0
bool DeclareWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086ba0: push   rbp
    0x2086ba1: push   r15
    0x2086ba3: push   r14
    0x2086ba5: push   r12
    0x2086ba7: push   rbx
    0x2086ba8: sub    rsp,0x10
    0x2086bac: mov    r12d,ecx
    0x2086baf: mov    r15d,edx
    0x2086bb2: mov    r14,rsi
    0x2086bb5: mov    rbx,rdi
    0x2086bb8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086bbd: mov    rbp,rax
    0x2086bc0: mov    rdi,r14
    0x2086bc3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086bc8: mov    QWORD PTR [rsp],0x0
    0x2086bd0: xor    ecx,ecx
    0x2086bd2: xor    r8d,r8d
    0x2086bd5: mov    r9d,0xffffffff
    0x2086bdb: mov    rdi,rbp
    0x2086bde: mov    esi,eax
    0x2086be0: mov    edx,r12d
    0x2086be3: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2086be8: test   al,al
    0x2086bea: je     2086c27
    0x2086bec: test   r15b,r15b
    0x2086bef: je     2086c27
    0x2086bf1: mov    rdi,rbx
    0x2086bf4: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x2086bf9: mov    rbx,rax
    0x2086bfc: mov    rdi,r14
    0x2086bff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086c04: mov    edx,0x1
    0x2086c09: xor    ecx,ecx
    0x2086c0b: mov    r8d,0xffffffff
    0x2086c11: mov    rdi,rbx
    0x2086c14: mov    esi,eax
    0x2086c16: add    rsp,0x10
    0x2086c1a: pop    rbx
    0x2086c1b: pop    r12
    0x2086c1d: pop    r14
    0x2086c1f: pop    r15
    0x2086c21: pop    rbp
    0x2086c22: jmp    1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x2086c27: add    rsp,0x10
    0x2086c2b: pop    rbx
    0x2086c2c: pop    r12
    0x2086c2e: pop    r14
    0x2086c30: pop    r15
    0x2086c32: pop    rbp
    0x2086c33: ret
    */
    xp2::unimplemented(0x2086ba0);
}

// XP2 pending 0x2086c40
void DeclareWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2086c40: push   rbp
    0x2086c41: push   r15
    0x2086c43: push   r14
    0x2086c45: push   r13
    0x2086c47: push   r12
    0x2086c49: push   rbx
    0x2086c4a: push   rax
    0x2086c4b: mov    QWORD PTR [rsp],rsi
    0x2086c4f: mov    r12,rdi
    0x2086c52: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2086c57: mov    rdi,rax
    0x2086c5a: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2086c5f: mov    r15d,eax
    0x2086c62: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2086c67: mov    rdi,rax
    0x2086c6a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2086c6f: mov    rbx,rax
    0x2086c72: mov    rdi,rbx
    0x2086c75: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2086c7a: mov    rbp,rax
    0x2086c7d: mov    rdi,rbx
    0x2086c80: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2086c85: mov    r13,rax
    0x2086c88: xor    r14d,r14d
    0x2086c8b: cmp    rbp,r13
    0x2086c8e: je     2086cd8
    0x2086c90: mov    ebx,DWORD PTR [rbp+0x0]
    0x2086c93: mov    rdi,r12
    0x2086c96: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086c9b: cmp    ebx,eax
    0x2086c9d: je     2086ccf
    0x2086c9f: mov    rdi,r12
    0x2086ca2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086ca7: mov    rdi,rax
    0x2086caa: mov    esi,ebx
    0x2086cac: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2086cb1: test   al,al
    0x2086cb3: jne    2086ccb
    0x2086cb5: mov    rdi,r12
    0x2086cb8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2086cbd: mov    rdi,rax
    0x2086cc0: mov    esi,ebx
    0x2086cc2: call   1e6c090 <GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes) const@plt>
    0x2086cc7: test   al,al
    0x2086cc9: je     2086ccf
    0x2086ccb: add    r14d,0x1
    0x2086ccf: add    rbp,0x4
    0x2086cd3: cmp    r13,rbp
    0x2086cd6: jne    2086c90
    0x2086cd8: sar    r15d,1
    0x2086cdb: cmp    r14d,r15d
    0x2086cde: jg     2086d24
    0x2086ce0: mov    rdi,r12
    0x2086ce3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086ce8: mov    rbx,rax
    0x2086ceb: mov    rdi,QWORD PTR [rsp]
    0x2086cef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086cf4: mov    rdi,rbx
    0x2086cf7: mov    esi,eax
    0x2086cf9: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x2086cfe: test   al,al
    0x2086d00: jne    2086d24
    0x2086d02: mov    rdi,r12
    0x2086d05: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086d0a: mov    rbx,rax
    0x2086d0d: mov    rdi,QWORD PTR [rsp]
    0x2086d11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d16: mov    rdi,rbx
    0x2086d19: mov    esi,eax
    0x2086d1b: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2086d20: test   al,al
    0x2086d22: je     2086d33
    0x2086d24: add    rsp,0x8
    0x2086d28: pop    rbx
    0x2086d29: pop    r12
    0x2086d2b: pop    r13
    0x2086d2d: pop    r14
    0x2086d2f: pop    r15
    0x2086d31: pop    rbp
    0x2086d32: ret
    0x2086d33: mov    rdi,r12
    0x2086d36: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2086d3b: mov    rbx,rax
    0x2086d3e: mov    rdi,QWORD PTR [rsp]
    0x2086d42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d47: mov    edx,0x1
    0x2086d4c: mov    rdi,rbx
    0x2086d4f: mov    esi,eax
    0x2086d51: add    rsp,0x8
    0x2086d55: pop    rbx
    0x2086d56: pop    r12
    0x2086d58: pop    r13
    0x2086d5a: pop    r14
    0x2086d5c: pop    r15
    0x2086d5e: pop    rbp
    0x2086d5f: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x2086c40);
}

// XP2 pending 0x2086d70
void DeclareWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    /* XP2 assembly
    0x2086d70: push   rbp
    0x2086d71: push   r14
    0x2086d73: push   rbx
    0x2086d74: mov    r14d,edx
    0x2086d77: mov    rbx,rsi
    0x2086d7a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d7f: mov    ebp,eax
    0x2086d81: mov    rdi,rbx
    0x2086d84: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086d89: xor    ecx,ecx
    0x2086d8b: mov    edi,ebp
    0x2086d8d: mov    esi,eax
    0x2086d8f: mov    edx,r14d
    0x2086d92: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x2086d97: mov    rdi,rax
    0x2086d9a: pop    rbx
    0x2086d9b: pop    r14
    0x2086d9d: pop    rbp
    0x2086d9e: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    xp2::unimplemented(0x2086d70);
}

// XP2 pending 0x2092a30
GameCore::FixedPoint DeclareWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092a30: push   rbx
    0x2092a31: mov    rbx,rdi
    0x2092a34: xor    esi,esi
    0x2092a36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092a3b: mov    rax,rbx
    0x2092a3e: pop    rbx
    0x2092a3f: ret
    */
    xp2::unimplemented(0x2092a30);
}

// Linux XP2 RVA 0x2092b70
GameCore::FixedPoint DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}

} // namespace GameCore::AI

namespace Simulation::WarEvaluation {

const GameCore::Game::DiplomaticRelations* Relations(const Instance& owner) {
    auto& game = *owner.game;
    if (const auto* state = game.player_lifecycle.diplomacy) return &state->contacts.relations;
    if (game.components) {
        if (const auto* relations = GameCore::Game::DiplomaticRelations::Get(*game.components)) return relations;
    }
    const auto* envoys = game.GetSignals().envoys;
    return envoys ? &envoys->relations : nullptr;
}

bool AtWar(const Instance& owner, int other, const GameCore::Game::DiplomaticRelations* relations) {
    if (!owner.game->turn_state(other).IsAlive()) return false;
    if (relations) return relations->valid(other) && relations->IsAtWar(owner.GetID(), other);
    const auto* diplomacy = owner.GetDiplomacy();
    return diplomacy && diplomacy->at_war.at(other);
}

const Influence::EnvoyOrders* Envoys(const Instance& player) {
    const auto* orders = player.game->GetSignals().envoys;
    return orders && orders->players.contains(player.GetID()) ? orders : nullptr;
}

DiplomaticPreference Preference(const Diplomatic& diplo, const Instance& other, DiplomaticActions action) {
    const auto preference = diplo.GetActionDesirability(action);
    return preference == DiplomaticPreference::NEUTRAL
        ? diplo.GetPartnerActionPreference(GameCore::PlayerTypes{other.GetID()}, action) : preference;
}

FixedPoint Discount(const Instance& owner) {
    return owner.grand_strategic_ai ? owner.GetGrandStrategicAI().GetPlayerDiscount()
                                   : GlobalAi::Get().GetDefaultAiDiscount();
}

FixedPoint InfluenceWorth(const Instance& owner, const Instance& other, int tokens, int startTurn) {
    const auto discount = Discount(owner);
    const auto& ai = GlobalAi::Get();
    const bool hasHorizon = ai.m_valueHorizons.size() > static_cast<unsigned>(ValueHorizon::STANDARD);
    const int endTurn = hasHorizon ? ai.GetHorizon(ValueHorizon::STANDARD) : 0;
    const auto* mods = other.m_pkDiplomaticAi ? &other.GetDiplomaticAI().GetInfluenceModifiers() : nullptr;
    if (!hasHorizon && mods && !mods->empty())
        throw std::logic_error("influence modifier valuation requires the standard AI horizon");
    return ValueManager::InfluenceValue(tokens, discount, startTurn, endTurn, owner, other, mods);
}

FixedPoint Difference(FixedPoint a, FixedPoint b) {
    return FixedPoint::FromRaw(static_cast<int>(static_cast<unsigned>(a.raw) - b.raw));
}

} // namespace Simulation::WarEvaluation
