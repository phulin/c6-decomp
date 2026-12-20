#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "Serialization/GameStream.hpp"

#include <array>
#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x206d990
bool DiplomaticActionHandler::IsInitialized() const {
    return m_owner != PlayerTypes{-1} && m_opponent != PlayerTypes{-1};
}

// Linux XP2 RVA 0x206de30
GameCore::PlayerTypes DiplomaticActionHandler::GetOpponent() const { return m_opponent; }

// Linux XP2 RVA 0x206f960
void DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions action) {
    m_desirability[unsigned(action)] = 0;
    m_cost[unsigned(action)] = 0;
}

// Linux XP2 RVA 0x20840e0
void DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    m_evaluators = &Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticActionEvaluators();
    m_owner = owner;
    m_opponent = opponent;
    const auto count = Definitions::GetDiplomaticActionDefinitions().GetCount();
    if (!m_isInitialized) {
        m_desirability.assign(count, FixedPoint{0});
        m_cost.assign(count, FixedPoint{1000});
    }
    m_desirabilityEvaluators.resize(count);
    for (unsigned i = 0; i < count; ++i)
        m_desirabilityEvaluators[i].Initialize(this, static_cast<DiplomaticActions>(i));
    m_isInitialized = true;
}

// XP2 pending 0x2084330
AutoVariableString DiplomaticActionHandler::toString() const {
    /* XP2 assembly
    0x2084330: push   rbp
    0x2084331: push   r15
    0x2084333: push   r14
    0x2084335: push   r12
    0x2084337: push   rbx
    0x2084338: sub    rsp,0x10
    0x208433c: mov    rbx,rsi
    0x208433f: mov    r14,rdi
    0x2084342: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2084347: mov    esi,0x80
    0x208434c: mov    rdi,r14
    0x208434f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2084354: mov    r15d,DWORD PTR [rbx+0x10]
    0x2084358: mov    r12d,DWORD PTR [rbx+0x14]
    0x208435c: movzx  ebp,BYTE PTR [rbx]
    0x208435f: lea    rdi,[rbx+0x18]
    0x2084363: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2084368: cvtss2sd xmm0,xmm0
    0x208436c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x2084372: lea    rdi,[rbx+0x1c]
    0x2084376: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208437b: cvtss2sd xmm0,xmm0
    0x208437f: movsd  QWORD PTR [rsp],xmm0
    0x2084384: lea    rdi,[rbx+0x20]
    0x2084388: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208438d: cvtss2sd xmm2,xmm0
    0x2084391: lea    rsi,[rip+0xd81fd3]        # 2e0636b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0x7b>
    0x2084398: mov    al,0x3
    0x208439a: mov    rdi,r14
    0x208439d: mov    edx,r15d
    0x20843a0: mov    ecx,r12d
    0x20843a3: mov    r8d,ebp
    0x20843a6: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x20843ac: movsd  xmm1,QWORD PTR [rsp]
    0x20843b1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20843b6: lea    rsi,[rbx+0x48]
    0x20843ba: mov    rdi,r14
    0x20843bd: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843c2: lea    rsi,[rip+0xd81ffa]        # 2e063c3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xd3>
    0x20843c9: mov    rdi,r14
    0x20843cc: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20843d1: add    rbx,0x68
    0x20843d5: mov    rdi,r14
    0x20843d8: mov    rsi,rbx
    0x20843db: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843e0: mov    rax,r14
    0x20843e3: add    rsp,0x10
    0x20843e7: pop    rbx
    0x20843e8: pop    r12
    0x20843ea: pop    r14
    0x20843ec: pop    r15
    0x20843ee: pop    rbp
    0x20843ef: ret
    0x20843f0: mov    rbx,rax
    0x20843f3: mov    rdi,r14
    0x20843f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20843fb: mov    rdi,rbx
    0x20843fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2084330);
}

// Linux XP2 RVA 0x2085820
DiplomaticActionHandler::DiplomaticActionHandler() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = PlayerTypes{-1};
}

// Linux XP2 RVA 0x20858b0
DiplomaticActionHandler::~DiplomaticActionHandler() = default;

// Linux XP2 RVA 0x20858e0
DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs)
    : m_isInitialized(false),
      m_evaluators(nullptr),
      m_owner(PlayerTypes{-1}),
      m_opponent(PlayerTypes{-1}),
      m_allianceValue(0),
      m_warValue(0),
      m_warValuePenalties(0) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2085990
GameCore::AI::DiplomaticActionHandler & DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    std::swap(m_isInitialized, rhs.m_isInitialized);
    std::swap(m_evaluators, rhs.m_evaluators);
    std::swap(m_owner, rhs.m_owner);
    std::swap(m_opponent, rhs.m_opponent);
    std::swap(m_allianceValue, rhs.m_allianceValue);
    std::swap(m_warValue, rhs.m_warValue);
    std::swap(m_warValuePenalties, rhs.m_warValuePenalties);
    eastl::swap(m_desirabilityEvaluators, rhs.m_desirabilityEvaluators);
    eastl::swap(m_desirability, rhs.m_desirability);
    eastl::swap(m_cost, rhs.m_cost);
    return *this;
}

// Linux XP2 RVA 0x2085ab0
void DiplomaticActionHandler::Uninitialize() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = PlayerTypes{-1};
    m_desirabilityEvaluators.clear();
}

// Linux XP2 RVA 0x2085ad0
void DiplomaticActionHandler::Execute(const uint32_t nThreadID) {
    if (!IsInitialized()) return;
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_owner));
    const auto discount = [&] {
        return owner.grand_strategic_ai ? owner.GetGrandStrategicAI().GetPlayerDiscount()
                                        : GlobalAi::Get().GetDefaultAiDiscount();
    };
    m_allianceValue = ValueManager::AllianceValue(discount(), 0, owner, m_opponent);
    m_warValue = ValueManager::WarValue(discount(), 0, owner, m_opponent);
    m_warValuePenalties = ValueManager::WarCost(discount(), 0, owner, m_opponent);
    for (auto& evaluator : m_desirabilityEvaluators) evaluator.Evaluate();
}

static auto otherWarActions(const Simulation::AiIndices& indices) {
    return std::array{
        indices.diplomacy.DIPLOACTION_DECLARE_COLONIAL_WAR, indices.diplomacy.DIPLOACTION_DECLARE_FORMAL_WAR,
        indices.diplomacy.DIPLOACTION_DECLARE_HOLY_WAR, indices.diplomacy.DIPLOACTION_DECLARE_LIBERATION_WAR,
        indices.diplomacy.DIPLOACTION_DECLARE_PROTECTORATE_WAR, indices.diplomacy.DIPLOACTION_DECLARE_RECONQUEST_WAR,
        indices.diplomacy.DIPLOACTION_DECLARE_TERRITORIAL_WAR, indices.diplomacy.DIPLOACTION_DECLARE_WAR_MINOR_CIV,
        indices.diplomacy.DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, indices.diplomacy.DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION,
        indices.diplomacy.DIPLOACTION_DECLARE_IDEOLOGICAL_WAR};
}

// Linux XP2 RVA 0x2085cc0
void DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    if (unsigned(action) >= m_desirability.size()) return;
    m_desirability[unsigned(action)] += value;
    const auto& indices = GlobalAi::Get().indices;
    if (action == indices.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR)
        for (const auto related : otherWarActions(indices)) ChangeDesirability(related, value);
}

// Linux XP2 RVA 0x2085ec0
void DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    if (unsigned(action) >= m_cost.size()) return;
    m_cost[unsigned(action)] += value;
    const auto& indices = GlobalAi::Get().indices;
    if (action == indices.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR)
        for (const auto related : otherWarActions(indices)) ChangeCost(related, value);
}

// Linux XP2 RVA 0x20860c0
GameCore::FixedPoint DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return {};
    if (!m_evaluators->MustReevaluate(action) && action != DiplomaticActions{-1})
        return m_desirability[unsigned(action)];
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_owner));
    const auto& opponent = game.players.at(int(m_opponent));
    int extra = -1;
    unsigned second = ~0u;
    return m_evaluators->EvaluateDeal(action, owner, opponent, dealInfo ? *dealInfo : extra,
                                      secondParam ? *secondParam : second, direction);
}

// Linux XP2 RVA 0x20861a0
GameCore::FixedPoint DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return {};
    if (!m_evaluators->MustReevaluate(action) && action != DiplomaticActions{-1})
        return m_cost[unsigned(action)];
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_owner));
    const auto& opponent = game.players.at(int(m_opponent));
    int extra = -1;
    unsigned second = ~0u;
    return m_evaluators->EvaluateDeal(action, owner, opponent, dealInfo ? *dealInfo : extra,
                                      secondParam ? *secondParam : second, direction);
}

// Linux XP2 RVA 0x2086280
bool DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    if (!IsInitialized()) return false;
    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    if (owner.GetDiplomaticAI().GetPartnerActionClosed(m_opponent, action)) return false;
    return m_evaluators->IsReady(action, owner, opponent, isPrepped);
}

// Linux XP2 RVA 0x20862f0
void DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    if (!IsInitialized()) return;
    auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    m_evaluators->PrepareForAction(action, owner, opponent);
}

// Linux XP2 RVA 0x2086330
void DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    if (!IsInitialized()) return;
    auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    m_evaluators->TakeAction(action, owner, opponent);
}

// Linux XP2 RVA 0x208e8f0
GameCore::FixedPoint DiplomaticActionHandler::GetWarValue() const {
    return m_warValue;
}

// Linux XP2 RVA 0x208e910
GameCore::FixedPoint DiplomaticActionHandler::GetWarCost() const {
    return m_warValuePenalties;
}

// Linux XP2 RVA 0x208eb90
GameCore::FixedPoint DiplomaticActionHandler::GetAllianceValue() const {
    return m_allianceValue;
}

// Linux XP2 RVA 0x2085aa0
void DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    m_parent = parent;
    m_action = action;
}

// Linux XP2 RVA 0x2085c00
void DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_parent->m_owner));
    const auto& opponent = game.players.at(int(m_parent->m_opponent));
    const auto& ai = owner.GetDiplomaticAI();
    m_parent->m_cost[unsigned(m_action)] = m_parent->m_evaluators->Cost(m_action, owner, opponent, &ai);
    m_parent->m_desirability[unsigned(m_action)] =
        m_parent->m_evaluators->Desirability(m_action, owner, opponent, &ai);
}

// Linux XP2 RVA 0x2086370
DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    m_parent = nullptr;
    m_action = DiplomaticActions{-1};
}

} // namespace GameCore::AI
