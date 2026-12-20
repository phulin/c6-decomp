#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x202afb0
PolicyAnalysis::PolicyAnalysis()
    : m_policy{-1}, m_slotType{-1}, m_darkAgePolicy(false), m_goldenAgePolicy(false),
      m_minEraChronology(-1), m_maxEraChronology(-1), m_player(nullptr), m_value(-1) {}

// Linux XP2 RVA 0x203bbf0
GameCore::PolicyTypes PolicyAnalysis::Policy() const { return m_policy; }

// Linux XP2 RVA 0x203bd40
GameCore::GovernmentSlotTypes PolicyAnalysis::SlotType() const { return m_slotType; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2028880
void PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    m_policy = policy;
    m_slotType = GovernmentSlotTypes{-1};
    const Definition::Policy_XP1* extension = nullptr;
    if (policy != PolicyTypes{-1}) {
        const auto* row = Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy));
        m_slotType = GovernmentSlotTypes{static_cast<int>(row->GetSlotReference()->GetCollectionIndex())};
        extension = Definitions::GetPolicy_XP1Definitions().Find(row->GetTypeHash());
    }
    m_darkAgePolicy = extension && extension->IsRequiresDarkAge();
    m_goldenAgePolicy = extension && extension->IsRequiresGoldenAge();
    m_minEraChronology = extension ? extension->GetMinimumGameEraReference()->GetChronologyIndex() : -1;
    m_maxEraChronology = extension ? extension->GetMaximumGameEraReference()->GetChronologyIndex() : -1;
    m_player = player;
}

} // namespace GameCore::AI
