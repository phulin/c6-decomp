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

// Linux XP2 RVA 0x2085820
DiplomaticActionHandler::DiplomaticActionHandler() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = PlayerTypes{-1};
}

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
