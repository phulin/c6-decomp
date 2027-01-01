#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostReligionFollowers.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include <utility>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23840f0
const char* PlayerHasMostReligionFollowers::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS";
}

// Linux XP2 RVA 0x2384100
void PlayerHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2384110
void PlayerHasMostReligionFollowers::PushTextArguments(LocalizedString& str) const {
    PlayerInstancePtrVec tied;
    int count;
    auto state = SubRequirementState::InProgress;
    if (CheckFollowerCount(count, tied)) state = tied.size() > 0 ? SubRequirementState::Tied : SubRequirementState::Completed;
    const char* icon = SubRequirementStateIcon(state);
    str.PushArgument(count);
    str.NameArgument(str.GetArgumentCount(), "NumFollowers");
    str.PushArgument(icon);
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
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

// Linux XP2 RVA 0x23843d0
// Linux XP2 RVA 0x2384440
PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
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
    if (context) {
        const auto& object = GetSubject();
        const auto* subject = object->QueryInterface<IPlayerInterface>();
        if (!subject) subject = object->QueryInterface<IPlayerInterface>();
        if (subject) {
            if (const auto* game = context->GetGame()) {
                const auto* player = subject->GetPlayer();
                const auto id = player->GetID();
                subjectCount = player->GetStats().GetNumFollowers(true, false);

                const auto& players = game->GetPlayerManager().GetAliveMajors();
                auto it = players.begin();
                const auto end = players.end();
                for (; it != end; ++it) {
                    if ((*it)->GetID() != id) {
                        const int otherCount = (*it)->GetStats().GetNumFollowers(true, false);
                        if (otherCount > subjectCount) return false;
                        if (otherCount == subjectCount) tiedPlayers.push_back(*it);
                    }
                }
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x23844d0
void PlayerHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostReligionFollowers>> autoregPlayerHasMostReligionFollowers;

} // namespace
