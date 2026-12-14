#include "GameCore/AI/DiplomaticActionEvaluators.hpp"

#include "GameCore/AI/DeclareFriendEvaluator.hpp"
#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/AI/DefaultDiplomaticActionEvaluator.hpp"
#include "GameCore/AI/DefensivePactEvaluator.hpp"
#include "GameCore/AI/DemandTributeEvaluator.hpp"
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/AI/DiplomaticEmbassyEvaluator.hpp"
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"
#include "GameCore/AI/JointWarEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"
#include "GameCore/AI/MakeAllianceEvaluator.hpp"
#include "GameCore/AI/MinorCivWarEvaluator.hpp"
#include "GameCore/AI/OpenBordersEvaluator.hpp"
#include "GameCore/AI/ProposeAllianceEvaluator.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/AI/RequestAssistanceEvaluator.hpp"
#include "GameCore/AI/ResearchAgreementEvaluator.hpp"
#include "GameCore/AI/SurpriseWarEvaluator.hpp"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2084d70
DiplomaticActionEvaluators::DiplomaticActionEvaluators() : m_isInitialized(false) {}

// Linux XP2 RVA 0x2084e50
DiplomaticActionEvaluators::~DiplomaticActionEvaluators() = default;

// Linux XP2 RVA 0x208c880 0x208c9a0 0x208cac0 0x208cbe0 0x208cd00 0x208ce20 0x208cf40 0x208d060 0x208d180 0x208d4e0 0x208d600 0x208d720 0x208d840 0x208d960 0x208dbb0 0x208dcd0 0x208ddf0 0x208df10 0x208e030 0x208e150
template<class Evaluator>
void DiplomaticActionEvaluators::Associate(DiplomaticActions action, bool reevaluateForDeals) {
    const int i = static_cast<int>(action);
    if (i < 0 || i > static_cast<int>(m_desirabilities.size())) return;
    m_costs[i] = &Evaluator::Cost;
    m_desirabilities[i] = &Evaluator::Desirability;
    m_isReadies[i] = &Evaluator::IsReady;
    m_prepareActions[i] = &Evaluator::PrepareAction;
    m_takeActions[i] = &Evaluator::TakeAction;
    m_dealEvaluatorActions[i] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[i] = reevaluateForDeals;
}

template<class Evaluator, class Type>
void DiplomaticActionEvaluators::BindTypedAction(DiplomaticActions action, Type type, bool reevaluateForDeals) {
    const int i = static_cast<int>(action);
    m_costs[i] = [type](const Player::Instance& a, const Player::Instance& b, const Diplomatic* c) {
        return Evaluator::Cost(a, b, c, type);
    };
    m_desirabilities[i] = [type](const Player::Instance& a, const Player::Instance& b, const Diplomatic* c) {
        return Evaluator::Desirability(a, b, c, type);
    };
    m_isReadies[i] = [type](const Player::Instance& a, const Player::Instance& b, bool prep) {
        return Evaluator::IsReady(a, b, prep, type);
    };
    m_prepareActions[i] = &Evaluator::PrepareAction;
    m_takeActions[i] = [type](Player::Instance& a, const Player::Instance& b) {
        Evaluator::TakeAction(a, b, type);
    };
    m_dealEvaluatorActions[i] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[i] = reevaluateForDeals;
}

// Linux XP2 RVA 0x208d2a0 0x208d3c0
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithWarType(DiplomaticActions action, WarTypes type, bool reevaluateForDeals) {
    const int i = static_cast<int>(action);
    if (i < 0 || i > static_cast<int>(m_desirabilities.size())) return;
    BindTypedAction<Evaluator>(action, type, reevaluateForDeals);
}

// Linux XP2 RVA 0x208da80
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithAllianceType(DiplomaticActions action, AllianceTypes type, bool reevaluateForDeals) {
    const int i = static_cast<int>(action);
    if (i < 0 || i > static_cast<int>(m_desirabilities.size()) || type == AllianceTypes{-1}) return;
    BindTypedAction<Evaluator>(action, type, reevaluateForDeals);
}

// Linux XP2 RVA 0x2084ea0
void DiplomaticActionEvaluators::Initialize() {
    m_isInitialized = true;
    const auto count = Definitions::GetDiplomaticActionDefinitions().GetCount();
    m_costs.resize(count);
    m_desirabilities.resize(count);
    m_isReadies.resize(count);
    m_prepareActions.resize(count);
    m_takeActions.resize(count);
    m_dealEvaluatorActions.resize(count);
    m_reevaluateForDeals.assign(count, false);
    if (m_costs.size() != count || m_reevaluateForDeals.size() != count) return;

    // Linux XP2 RVA 0x2085370
    const auto alliance = [](DiplomaticActions action) {
        if (action != DiplomaticActions{-1}) {
            if (const auto* row = Definitions::GetDiplomaticActionDefinitions().At(static_cast<unsigned>(action)))
                if (const auto* extension = Definitions::GetDiplomaticAction_XP1Definitions().Find(row->GetTypeHash()))
                    if (const auto* type = extension->GetAllianceReference())
                        return static_cast<AllianceTypes>(type->GetCollectionIndex());
        }
        return AllianceTypes{-1};
    };
    const auto& id = GlobalAi::Get().indices;
    Associate<DiplomaticEmbassyEvaluator>(id.DIPLOACTION_RESIDENT_EMBASSY, false);
    Associate<DemandTributeEvaluator>(id.DIPLOACTION_DEMAND_TRIBUTE, false);
    Associate<OpenBordersEvaluator>(id.DIPLOACTION_OPEN_BORDERS, false);
    Associate<DefensivePactEvaluator>(id.DIPLOACTION_DEFENSIVE_PACT, false);
    Associate<JointWarEvaluator>(id.DIPLOACTION_JOINT_WAR, true);
    Associate<ThirdPartyWarEvaluator>(id.DIPLOACTION_THIRD_PARTY_WAR, true);
    Associate<ResearchAgreementEvaluator>(id.DIPLOACTION_RESEARCH_AGREEMENT, true);
    Associate<RequestAssistanceEvaluator>(id.DIPLOACTION_REQUEST_ASSISTANCE, false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_DENOUNCE, false);
    AssociateWithWarType<SurpriseWarEvaluator>(id.DIPLOACTION_DECLARE_SURPRISE_WAR, WarTypes{1133958949}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_FORMAL_WAR, WarTypes{1941490022}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_HOLY_WAR, WarTypes{166064814}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_LIBERATION_WAR, WarTypes{-566258}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_RECONQUEST_WAR, WarTypes{1970445516}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_PROTECTORATE_WAR, WarTypes{290135188}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_COLONIAL_WAR, WarTypes{567508968}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_TERRITORIAL_WAR, WarTypes{1167699519}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, WarTypes{-682098451}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, WarTypes{954940652}, false);
    AssociateWithWarType<DeclareWarEvaluator>(id.DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, WarTypes{-1420171028}, false);
    Associate<ProposePeaceEvaluator>(id.DIPLOACTION_MAKE_PEACE, false);
    Associate<DiplomaticDelegationEvaluator>(id.DIPLOACTION_DIPLOMATIC_DELEGATION, false);
    Associate<MakeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE, false);
    Associate<DeclareFriendEvaluator>(id.DIPLOACTION_DECLARE_FRIENDSHIP, false);
    Associate<ProposeDealEvaluator>(id.DIPLOACTION_PROPOSE_TRADE, false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE_RESEARCH, alliance(id.DIPLOACTION_ALLIANCE_RESEARCH), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE_MILITARY, alliance(id.DIPLOACTION_ALLIANCE_MILITARY), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE_ECONOMIC, alliance(id.DIPLOACTION_ALLIANCE_ECONOMIC), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE_CULTURAL, alliance(id.DIPLOACTION_ALLIANCE_CULTURAL), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE_RELIGIOUS, alliance(id.DIPLOACTION_ALLIANCE_RELIGIOUS), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(id.DIPLOACTION_ALLIANCE_TEAMUP, alliance(id.DIPLOACTION_ALLIANCE_TEAMUP), false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_VIEW_TRADE, false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_VIEW_DEMAND, false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_USE_NUCLEAR_WEAPON, false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_LIBERATE_CITY, false);
    Associate<KeepPromiseDontSpyEvaluator>(id.DIPLOACTION_KEEP_PROMISE_DONT_SPY, false);
    Associate<KeepPromiseDontConvertEvaluator>(id.DIPLOACTION_KEEP_PROMISE_DONT_CONVERT, false);
    Associate<KeepPromiseDontDigArtifactsEvaluator>(id.DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS, false);
    Associate<KeepPromiseDontSettleTooNearEvaluator>(id.DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR, false);
    Associate<GrantInfluenceEvaluator>(id.DIPLOACTION_GRANT_INFLUENCE_TOKEN, false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_GIFT_UNIT, false);
    Associate<DefaultDiplomaticActionEvaluator>(id.DIPLOACTION_MILITARY_REQUEST, false);
    Associate<MinorCivWarEvaluator>(id.DIPLOACTION_DECLARE_WAR_MINOR_CIV, false);
}

// Linux XP2 RVA 0x20853e0
void DiplomaticActionEvaluators::Uninitialize() {
    m_isInitialized = false;
    // XP2 retains the cost callbacks until destruction.
    m_desirabilities.clear();
    m_isReadies.clear();
    m_prepareActions.clear();
    m_takeActions.clear();
    m_dealEvaluatorActions.clear();
    m_reevaluateForDeals.clear();
}

// Linux XP2 RVA 0x2085430
GameCore::FixedPoint DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    const auto evaluate = m_costs[i];
    if (!evaluate) return FixedPoint{0};
    auto value = evaluate(a, b, c);
    const auto preference = c->GetActionDesirability(action);
    if (preference == DiplomaticPreference::NEUTRAL) return value;
    const bool favored = preference == DiplomaticPreference::FAVORED;
    if (favored != (value < FixedPoint{0})) return FixedPoint{0};
    value *= FixedPoint{2};
    return value;
}

// Linux XP2 RVA 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    const auto evaluate = m_desirabilities[i];
    if (!evaluate) return FixedPoint{0};
    auto value = evaluate(a, b, c);
    const auto preference = c->GetActionDesirability(action);
    if (preference == DiplomaticPreference::NEUTRAL) return value;
    const bool favored = preference == DiplomaticPreference::FAVORED;
    if (favored != (FixedPoint{0} < value)) return FixedPoint{0};
    value *= FixedPoint{2};
    return value;
}

// Linux XP2 RVA 0x2085750
GameCore::FixedPoint DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, unsigned int & secondExtra, GameCore::AI::DealDirection direction) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    const auto evaluate = m_dealEvaluatorActions[i];
    if (!evaluate) return FixedPoint{0};
    return m_dealEvaluatorActions[i](a, b, extra, secondExtra, direction);
}

// Linux XP2 RVA 0x208e620
bool DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    const int i = static_cast<int>(action);
    return i != -1 && i < static_cast<int>(m_reevaluateForDeals.size()) && m_reevaluateForDeals[i];
}

// XP2 pending 0x208e670
bool DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    /* XP2 assembly
    0x208e670: push   rbp
    0x208e671: push   r14
    0x208e673: push   rbx
    0x208e674: sub    rsp,0x30
    0x208e678: mov    ebp,r8d
    0x208e67b: mov    r14,rcx
    0x208e67e: mov    rbx,rdx
    0x208e681: cmp    esi,0xffffffff
    0x208e684: je     208e6b8
    0x208e686: add    rdi,0x48
    0x208e68a: call   1fac1b0 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208e68f: mov    rdi,rsp
    0x208e692: mov    rsi,rax
    0x208e695: call   1e2be50 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::function(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)> const&)@plt>
    0x208e69a: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e6a0: je     208e6bc
    0x208e6a2: movzx  ecx,bpl
    0x208e6a6: mov    rdi,rsp
    0x208e6a9: mov    rsi,rbx
    0x208e6ac: mov    rdx,r14
    0x208e6af: call   1eedfa0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool) const@plt>
    0x208e6b4: mov    ebx,eax
    0x208e6b6: jmp    208e6be
    0x208e6b8: xor    ebx,ebx
    0x208e6ba: jmp    208e6c6
    0x208e6bc: xor    ebx,ebx
    0x208e6be: mov    rdi,rsp
    0x208e6c1: call   1eebe90 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::~function()@plt>
    0x208e6c6: mov    eax,ebx
    0x208e6c8: add    rsp,0x30
    0x208e6cc: pop    rbx
    0x208e6cd: pop    r14
    0x208e6cf: pop    rbp
    0x208e6d0: ret
    0x208e6d1: mov    rbx,rax
    0x208e6d4: mov    rdi,rsp
    0x208e6d7: call   1eebe90 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::~function()@plt>
    0x208e6dc: mov    rdi,rbx
    0x208e6df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208e670);
}

// XP2 pending 0x208e6f0
void DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    /* XP2 assembly
    0x208e6f0: push   r14
    0x208e6f2: push   rbx
    0x208e6f3: sub    rsp,0x38
    0x208e6f7: mov    r14,rcx
    0x208e6fa: mov    rbx,rdx
    0x208e6fd: cmp    esi,0xffffffff
    0x208e700: je     208e734
    0x208e702: add    rdi,0x68
    0x208e706: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e70b: mov    rdi,rsp
    0x208e70e: mov    rsi,rax
    0x208e711: call   1f0a160 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)> const&)@plt>
    0x208e716: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e71c: je     208e72c
    0x208e71e: mov    rdi,rsp
    0x208e721: mov    rsi,rbx
    0x208e724: mov    rdx,r14
    0x208e727: call   1e3b3b0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    0x208e72c: mov    rdi,rsp
    0x208e72f: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e734: add    rsp,0x38
    0x208e738: pop    rbx
    0x208e739: pop    r14
    0x208e73b: ret
    0x208e73c: mov    rbx,rax
    0x208e73f: mov    rdi,rsp
    0x208e742: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e747: mov    rdi,rbx
    0x208e74a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208e6f0);
}

// XP2 pending 0x208e750
void DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    /* XP2 assembly
    0x208e750: push   r14
    0x208e752: push   rbx
    0x208e753: sub    rsp,0x38
    0x208e757: mov    r14,rcx
    0x208e75a: mov    rbx,rdx
    0x208e75d: cmp    esi,0xffffffff
    0x208e760: je     208e797
    0x208e762: add    rdi,0x88
    0x208e769: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e76e: mov    rdi,rsp
    0x208e771: mov    rsi,rax
    0x208e774: call   1f0a160 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)> const&)@plt>
    0x208e779: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e77f: je     208e78f
    0x208e781: mov    rdi,rsp
    0x208e784: mov    rsi,rbx
    0x208e787: mov    rdx,r14
    0x208e78a: call   1e3b3b0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    0x208e78f: mov    rdi,rsp
    0x208e792: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e797: add    rsp,0x38
    0x208e79b: pop    rbx
    0x208e79c: pop    r14
    0x208e79e: ret
    0x208e79f: mov    rbx,rax
    0x208e7a2: mov    rdi,rsp
    0x208e7a5: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e7aa: mov    rdi,rbx
    0x208e7ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208e750);
}

} // namespace GameCore::AI
