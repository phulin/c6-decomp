#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/PlayerHasMostReligionFollowers.cpp.h"
#include <utility>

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
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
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

// Linux XP2 RVA 0x23841e0
bool PlayerHasMostReligionFollowers::CheckFollowerCount(
    int& subjectCount, PlayerInstancePtrVec& tiedPlayers) const {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return false;
    const auto& object = GetSubject();
    const auto* subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) return false;
    const auto* game = context->GetGame();
    if (!game) return false;

    const auto* player = subject->GetPlayer();
    const auto id = player->GetID();
    subjectCount = player->GetStats().GetNumFollowers(true, false);

    const auto& players = game->GetPlayerManager().GetAliveMajors();
    auto it = players.begin();
    const auto end = players.end();
    for (; it != end; ++it) {
        if ((*it)->GetID() == id) continue;
        const int otherCount = (*it)->GetStats().GetNumFollowers(true, false);
        if (otherCount > subjectCount) return false;
        if (otherCount == subjectCount) tiedPlayers.push_back(std::move(*it));
    }
    return true;
}


// Linux XP2 RVA 0x2384110
void PlayerHasMostReligionFollowers::PushTextArguments(LocalizedString& str) const {
    PlayerInstancePtrVec tied;
    int count;
    auto state = SubRequirementState::InProgress;
    if (CheckFollowerCount(count, tied)) state = tied.size() == 0 ? SubRequirementState::Completed : SubRequirementState::Tied;
    const char* icon = SubRequirementStateIcon(state);
    str.PushArgument(count);
    str.NameArgument(str.GetArgumentCount(), "NumFollowers");
    str.PushArgument(icon);
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostReligionFollowers>> autoregPlayerHasMostReligionFollowers;
}
