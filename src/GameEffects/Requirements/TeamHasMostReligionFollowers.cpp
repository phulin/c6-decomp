#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/TeamHasMostReligionFollowers.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2394670
void TeamHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2394750
bool TeamHasMostReligionFollowers::CheckFollowerCount(
    int& subjectCount, Victory::TeamListPtrVec& tiedTeams) const {
    return Victory::CheckTeamPointsSumLead(
        GetContext(), GetSubject(), subjectCount, tiedTeams,
        // Linux XP2 RVA 0x2409260
        [](const GameCore::Player::Instance* player) {
            return static_cast<unsigned>(player->GetStats().GetNumFollowers(true, false));
        });
}

// Linux XP2 RVA 0x2394b90
void TeamHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2394880
// Linux XP2 RVA 0x23948f0
TeamHasMostReligionFollowers::~TeamHasMostReligionFollowers() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2394660
const char* TeamHasMostReligionFollowers::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS";
}

// Linux XP2 RVA 0x23947d0
bool TeamHasMostReligionFollowers::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24091a0
        [this](const int&) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x2394910
RequirementState TeamHasMostReligionFollowers::Test() {
    Victory::TeamListPtrVec tied;
    int count;
    if (CheckFollowerCount(count, tied)) {
        if (tied.size() == 0) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}


// Linux XP2 RVA 0x2394680
void TeamHasMostReligionFollowers::PushTextArguments(LocalizedString& str) const {
    Victory::TeamListPtrVec tied;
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
#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostReligionFollowers>> autoregTeamHasMostReligionFollowers;
}
