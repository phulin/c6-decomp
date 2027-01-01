#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostReligionFollowers.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2394660
const char* TeamHasMostReligionFollowers::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS";
}

// Linux XP2 RVA 0x2394670
void TeamHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2394680
void TeamHasMostReligionFollowers::PushTextArguments(LocalizedString& str) const {
    Victory::TeamListPtrVec tied;
    int count;
    auto state = SubRequirementState::InProgress;
    if (CheckFollowerCount(count, tied)) state = tied.size() > 0 ? SubRequirementState::Tied : SubRequirementState::Completed;
    const char* icon = SubRequirementStateIcon(state);
    str.PushArgument(count);
    str.NameArgument(str.GetArgumentCount(), "NumFollowers");
    str.PushArgument(icon);
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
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

// Linux XP2 RVA 0x2394880
// Linux XP2 RVA 0x23948f0
TeamHasMostReligionFollowers::~TeamHasMostReligionFollowers() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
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

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostReligionFollowers>> autoregTeamHasMostReligionFollowers;

} // namespace
