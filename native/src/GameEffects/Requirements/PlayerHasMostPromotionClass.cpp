#include "GameEffects/Requirements/PlayerHasMostPromotionClass.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23837e0
void PlayerHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2384090
void PlayerHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2383df0
// Linux XP2 RVA 0x2383ec0
PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23837d0
const char* PlayerHasMostPromotionClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS";
}

// Linux XP2 RVA 0x2383ee0
RequirementState PlayerHasMostPromotionClass::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return RequirementState::NotMet;
    const auto& object = GetSubject();
    const auto* subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) subject = object->QueryInterface<IPlayerInterface>();
    if (!subject || !context->GetGame()) return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    const auto id = player->GetID();
    int count;
    PlayerInstancePtrVec tied;
    if (!CheckUnitCount(count, tied)) return RequirementState::NotMet;
    if (tied.size() == 0) return RequirementState::Met;
    const int score = player->GetScore();
    for (auto it = tied.begin(); it != tied.end();) {
        const int other = (*it)->GetScore();
        if (other > score) return RequirementState::NotMet;
        if (other < score) it = tied.erase(it);
        else ++it;
    }
    if (tied.size() == 0) return RequirementState::Met;
    for (auto it = tied.begin(); it != tied.end(); ++it) {
        if ((*it)->GetID() < id) return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements
