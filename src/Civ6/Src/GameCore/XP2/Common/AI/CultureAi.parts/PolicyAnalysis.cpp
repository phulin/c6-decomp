#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/PolicyAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2028880
void PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    const Definition::Policy_XP1* extension = nullptr;
    if (policy != static_cast<PolicyTypes>(-1)) {
        m_policy = policy;
        m_slotType = static_cast<GovernmentSlotTypes>(static_cast<int>(Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy))->GetSlotReference()->GetCollectionIndex()));
        if (Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy))) extension = Definitions::GetPolicy_XP1Definitions().Find(Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy))->GetTypeHash());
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
        &m_player->GetCultureAI().GetPolicyAnalyzers()[static_cast<std::int64_t>(m_policy)]);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a5a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PolicyAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
