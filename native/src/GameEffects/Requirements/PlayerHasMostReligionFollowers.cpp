#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2384100
void PlayerHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23844d0
void PlayerHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x23843d0
// Linux XP2 RVA 0x2384440
PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23840f0
const char* PlayerHasMostReligionFollowers::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS";
}

// Linux XP2 RVA 0x2384320
bool PlayerHasMostReligionFollowers::OnInitialize(const RequirementParameters& parameters) {
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24036b0
        [this](const int&) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x2384460
RequirementState PlayerHasMostReligionFollowers::Test() {
    PlayerInstancePtrVec tied;
    int count;
    if (CheckFollowerCount(count, tied)) {
        if (tied.size() == 0)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
