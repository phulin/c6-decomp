#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23844e0
const char * PlayerHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x23844f0
void PlayerHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2384c60
void PlayerHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2384c70
void PlayerHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *) {
    Invalidate();
}

// Linux XP2 RVA 0x23849e0
// Linux XP2 RVA 0x2384a60
PlayerHasMostWMDCityHits::~PlayerHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2384a80
RequirementState PlayerHasMostWMDCityHits::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return RequirementState::NotMet;
    const auto& object = GetSubject();
    const auto* subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) subject = object->QueryInterface<IPlayerInterface>();
    if (!subject || !context->GetGame()) return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    const auto id = player->GetID();
    int count = 0;
    PlayerInstancePtrVec tied;
    if (!CheckWMDHitCount(count, tied)) return RequirementState::NotMet;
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
