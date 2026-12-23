#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;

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
    if (!m_isInitialized) {
        m_desirability.assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), FixedPoint{0});
        m_cost.assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), FixedPoint{1000});
    }
    m_desirabilityEvaluators.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    for (unsigned i = 0; i < Definitions::GetDiplomaticActionDefinitions().GetCount(); ++i)
        m_desirabilityEvaluators[i].Initialize(this, static_cast<DiplomaticActions>(i));
    m_isInitialized = true;
}

// Linux XP2 RVA 0x2085820
DiplomaticActionHandler::DiplomaticActionHandler()
    : m_isInitialized(false),
      m_evaluators(nullptr),
      m_owner(PlayerTypes{-1}),
      m_opponent(PlayerTypes{-1}),
      m_allianceValue(0),
      m_warValue(0),
      m_warValuePenalties(0) {}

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

// Linux XP2 RVA 0x2085aa0
void DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    m_parent = parent;
    m_action = action;
}

// Linux XP2 RVA 0x2085ab0
void DiplomaticActionHandler::Uninitialize() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = PlayerTypes{-1};
    m_desirabilityEvaluators.clear();
}

// Linux XP2 RVA 0x2085cc0
void DiplomaticActionHandler::ChangeDesirability(DiplomaticActions action, FixedPoint value) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirability.size());
    if (index >= 0 && size > index)
        m_desirability[static_cast<unsigned>(index)] += value;

    if (action != INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) return;
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_HOLY_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, value);
}

// Linux XP2 RVA 0x2085ec0
void DiplomaticActionHandler::ChangeCost(DiplomaticActions action, FixedPoint value) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_cost.size());
    if (index >= 0 && size > index)
        m_cost[static_cast<unsigned>(index)] += value;

    if (action != INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) return;
    ChangeCost(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_HOLY_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, value);
}

// Linux XP2 RVA 0x2085ad0
void DiplomaticActionHandler::Execute(const uint32 nThreadID) {
    if (m_owner == PlayerTypes{-1} || m_opponent == PlayerTypes{-1}) return;

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    m_allianceValue = ValueManager::AllianceValue(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    m_warValue = ValueManager::WarValue(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    m_warValuePenalties = ValueManager::WarCost(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    for (auto& evaluator : m_desirabilityEvaluators) evaluator.Evaluate();
}

// Linux XP2 RVA 0x20860c0
GameCore::FixedPoint DiplomaticActionHandler::Desirability(
    GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam,
    GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return GameCore::FixedPoint{0};
    if (!m_evaluators->MustReevaluate(action) && action != DiplomaticActions{-1})
        return m_desirability[unsigned(action)];

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    int dummyVal = -1;
    if (!dealInfo) dealInfo = &dummyVal;
    uint otherDummy = ~uint{0};
    if (!secondParam) secondParam = &otherDummy;
    return m_evaluators->EvaluateDeal(action, owner, opponent, *dealInfo, *secondParam, direction);
}

// Linux XP2 RVA 0x20861a0
GameCore::FixedPoint DiplomaticActionHandler::Cost(
    GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam,
    GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return GameCore::FixedPoint{0};
    if (!m_evaluators->MustReevaluate(action) && action != DiplomaticActions{-1})
        return m_cost[unsigned(action)];

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    int dummyVal = -1;
    if (!dealInfo) dealInfo = &dummyVal;
    uint otherDummy = ~uint{0};
    if (!secondParam) secondParam = &otherDummy;
    return m_evaluators->EvaluateDeal(action, owner, opponent, *dealInfo, *secondParam, direction);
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

// Linux XP2 RVA 0x2086370
DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    m_parent = nullptr;
    m_action = DiplomaticActions{-1};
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

// Linux XP2 RVA 0x2085c00
void DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    const auto& owner = Context::Globals::GetPlayer(m_parent->m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_parent->m_opponent);
    const auto& ownerDiplomacy = owner.GetDiplomaticAI();
    m_parent->m_cost[unsigned(m_action)] =
        m_parent->m_evaluators->Cost(m_action, owner, opponent, &ownerDiplomacy);
    m_parent->m_desirability[unsigned(m_action)] =
        m_parent->m_evaluators->Desirability(m_action, owner, opponent, &ownerDiplomacy);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20858b0
DiplomaticActionHandler::~DiplomaticActionHandler() = default;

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

} // namespace GameCore::AI
