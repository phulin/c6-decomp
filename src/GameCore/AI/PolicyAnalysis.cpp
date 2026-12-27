#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x202afb0
PolicyAnalysis::PolicyAnalysis()
    : m_policy(static_cast<decltype(m_policy)>(-1)), m_darkAgePolicy(false), m_goldenAgePolicy(false),
      m_minEraChronology(-1), m_maxEraChronology(-1), m_player(nullptr), m_value(-1) {}

// Linux XP2 RVA 0x203bbf0
GameCore::PolicyTypes PolicyAnalysis::Policy() const { return m_policy; }

// Linux XP2 RVA 0x203bd40
GameCore::GovernmentSlotTypes PolicyAnalysis::SlotType() const { return m_slotType; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2028880
void PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    const Definition::Policy_XP1* extension = nullptr;
    if (policy != static_cast<PolicyTypes>(-1)) {
        const auto* row = Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy));
        m_policy = policy;
        m_slotType = static_cast<GovernmentSlotTypes>(static_cast<int>(row->GetSlotReference()->GetCollectionIndex()));
        if (row) extension = Definitions::GetPolicy_XP1Definitions().Find(row->GetTypeHash());
    } else {
        m_policy = policy;
        m_slotType = static_cast<GovernmentSlotTypes>(-1);
    }
    m_darkAgePolicy = extension && extension->IsRequiresDarkAge();
    m_goldenAgePolicy = extension && extension->IsRequiresGoldenAge();
    m_minEraChronology = extension ? extension->GetMinimumGameEraReference()->GetChronologyIndex() : -1;
    m_maxEraChronology = extension ? extension->GetMaximumGameEraReference()->GetChronologyIndex() : -1;
    m_player = player;
}

// Linux XP2 RVA 0x20379e0
GameCore::FixedPoint PolicyAnalysis::Value() const {
    return m_value;
}

// Linux XP2 RVA 0x202b010
void PolicyAnalysis::Execute(const uint32) {
    if (!m_player || m_policy == static_cast<GameCore::PolicyTypes>(-1)) return;

    m_value = -1;
    const auto * const & policyForPrereq =
        GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(m_policy));
    const GameCore::CivicTypes prereqCivic = policyForPrereq->GetPrereqCivicReference()
        ? static_cast<GameCore::CivicTypes>(static_cast<int>(
              GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(m_policy))
                  ->GetPrereqCivicReference()->GetCollectionIndex()))
        : static_cast<GameCore::CivicTypes>(-1);

    if (!m_darkAgePolicy) {
        if (prereqCivic == static_cast<GameCore::CivicTypes>(-1)) return;
        if (!m_player->GetCulture().HasCivic(prereqCivic)
            && m_player->GetCultureAI().CivicValue(prereqCivic) <= GameCore::FixedPoint{0}) {
            return;
        }
    }

    const auto * const & policyDef = GameCore::Definitions::GetPolicyDefinitions()
        .At(static_cast<unsigned>(m_policy));
    (void)policyDef;
    const GameCore::FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int eraChronology = GameCore::Definitions::GetEraDefinitions()
        .At(static_cast<unsigned>(m_player->GetEras().GetGameEra()))->GetChronologyIndex();
    if (m_darkAgePolicy && !m_player->GetEras().HasDarkAge()) return;
    if (m_goldenAgePolicy && !m_player->GetEras().HasGoldenAge()) return;
    if (m_minEraChronology >= 0 && eraChronology < m_minEraChronology) return;
    if (m_maxEraChronology >= 0 && eraChronology > m_maxEraChronology) return;

    m_value = GameCore::AI::ValueManager::Value(
        m_policy, discountRate, 0,
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::SHORT),
        *m_player,
        &m_player->GetCultureAI().GetPolicyAnalyzers()[static_cast<long long>(m_policy)]);
}

// Linux XP2 RVA 0x202a5f0
AutoVariableString PolicyAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Policy %d, %3.1f value", m_policy, m_value.AsFloat());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a5a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PolicyAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
