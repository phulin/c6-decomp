#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostWMDCityHits.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include <utility>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23844e0
const char * PlayerHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x23844f0
void PlayerHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2384500
void PlayerHasMostWMDCityHits::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (context) {
        const auto* view = subject->QueryInterface<IPlayerInterface>();
        if (!view) view = subject->QueryInterface<IPlayerInterface>();
        if (view) {
            const auto* game = context->GetGame();
            if (game) {
                const auto* player = view->GetPlayer();
                player->GetID();
                str.PushArgument(player->GetStats().GetWMDCityHits());
                str.NameArgument(str.GetArgumentCount(), "NukedCityCenters");
                int hits;
                PlayerInstancePtrVec tied;
                const bool hasMost = CheckWMDHitCount(hits, tied);
                auto state = SubRequirementState::InProgress;
                if (hasMost) state = tied.size() > 0 ? SubRequirementState::Tied : SubRequirementState::Completed;
                const char* nukeCountStatusStr = SubRequirementStateIcon(state);
                str.PushArgument(nukeCountStatusStr);
                str.NameArgument(str.GetArgumentCount(), "NukeCountStatusIcon");
                bool nukeWar = false;
                for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
                    if (player->GetStats().GetWMDCityHits() > 0) {
                        nukeWar = true;
                        break;
                    }
                }
                const auto nuclearWarStatus = nukeWar ? SubRequirementState::Completed : SubRequirementState::InProgress;
                const char* nuclearWarStr = SubRequirementStateIcon(nuclearWarStatus);
                str.PushArgument(nuclearWarStr);
                str.NameArgument(str.GetArgumentCount(), "NukeWarStatusIcon");
            }
        }
    }
}

// Linux XP2 RVA 0x2384820
bool PlayerHasMostWMDCityHits::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_minHitsRequired = arguments.GetNumericValue("MinHitsRequired", FixedPointT<8>(0));

    auto& onGameTurnStarted = parameters.GameEffects.GetSignals().OnGameTurnStarted;
    m_OnGameTurnIncrementedEventHandle = onGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2403790
        [this](const int&) {
            OnGameTurnStarted();
        });
    auto& onWMDCityHitsChanged = parameters.GameEffects.GetSignals().OnWMDCityHitsChanged;
    m_OnWMDDirectCityHitsChangedEventHandle = onWMDCityHitsChanged.Subscribe(
        // Linux XP2 RVA 0x2403870
        [this](const GameCore::Player::Instance* player, int) {
            OnWMDDirectCityHitsChanged(player);
        });
    return true;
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
    if (context) {
        const auto& object = GetSubject();
        const auto* subject = object->QueryInterface<IPlayerInterface>();
        if (!subject) subject = object->QueryInterface<IPlayerInterface>();
        if (subject) {
            if (context->GetGame()) {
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
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23846e0
bool PlayerHasMostWMDCityHits::CheckWMDHitCount(
    int& subjectHits, PlayerInstancePtrVec& tiedPlayers) const {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto& object = GetSubject();
        const auto* subject = object->QueryInterface<IPlayerInterface>();
        if (!subject) subject = object->QueryInterface<IPlayerInterface>();
        if (subject) {
            if (const auto* game = context->GetGame()) {
                const auto* player = subject->GetPlayer();
                const auto id = player->GetID();
                subjectHits = player->GetStats().GetWMDCityHits();
                if (subjectHits < m_minHitsRequired.AsInt()) return false;

                const auto& players = game->GetPlayerManager().GetAliveMajors();
                auto it = players.begin();
                const auto end = players.end();
                for (; it != end; ++it) {
                    if ((*it)->GetID() != id) {
                        const int otherHits = (*it)->GetStats().GetWMDCityHits();
                        if (otherHits > subjectHits) return false;
                        if (otherHits == subjectHits) tiedPlayers.push_back(*it);
                    }
                }
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2384c60
void PlayerHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2384c70
void PlayerHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *) {
    Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostWMDCityHits>> autoregPlayerHasMostWMDCityHits;

} // namespace
