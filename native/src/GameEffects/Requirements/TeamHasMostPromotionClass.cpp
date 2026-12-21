#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2393b80
void TeamHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2394600
void TeamHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x23941c0
// Linux XP2 RVA 0x2394290
TeamHasMostPromotionClass::~TeamHasMostPromotionClass() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2393b70
const char* TeamHasMostPromotionClass::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS";
}

// Linux XP2 RVA 0x23942b0
RequirementState TeamHasMostPromotionClass::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return RequirementState::NotMet;
    const auto& subject = GetSubject();
    const auto* team = subject->QueryInterface<ITeamInterface>();
    if (!team) team = subject->QueryInterface<ITeamInterface>();
    if (!team || !context->GetGame()) return RequirementState::NotMet;

    int count;
    Victory::TeamListPtrVec tied;
    if (!CheckUnitCount(count, tied)) return RequirementState::NotMet;
    if (tied.size() == 0) return RequirementState::Met;
    const auto* members = team->GetTeamPlayers();
    const int score = static_cast<int>(CountTeamScore(members));
    for (auto it = tied.begin(); it != tied.end();) {
        const int other = static_cast<int>(CountTeamScore(*it));
        if (other > score) return RequirementState::NotMet;
        if (other < score) it = tied.erase(it);
        else ++it;
    }
    if (tied.size() == 0) return RequirementState::Met;
    const auto lowest = FindLowestPlayerID(members);
    for (auto it = tied.begin(); it != tied.end(); ++it)
        if (FindLowestPlayerID(*it) < lowest) return RequirementState::NotMet;
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements
