#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/InstancePlayers.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/PlayerHasMostWMDCityHits.cpp.h"
#include <utility>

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

// Linux XP2 RVA 0x2384820
bool PlayerHasMostWMDCityHits::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_minHitsRequired = arguments.GetNumericValue("MinHitsRequired", FixedPointT<8>(0));

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2403790
        [this](const int&) {
            OnGameTurnStarted();
        });
    m_OnWMDDirectCityHitsChangedEventHandle = signals.OnWMDCityHitsChanged.Subscribe(
        // Linux XP2 RVA 0x2403870
        [this](const GameCore::Player::Instance* player, int) {
            OnWMDDirectCityHitsChanged(player);
        });
    return true;
}

// Linux XP2 RVA 0x23846e0
bool PlayerHasMostWMDCityHits::CheckWMDHitCount(
    int& subjectHits, PlayerInstancePtrVec& tiedPlayers) const {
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
    subjectHits = player->GetStats().GetWMDCityHits();
    if (subjectHits < m_minHitsRequired.AsInt()) return false;

    const auto& players = game->GetPlayerManager().GetAliveMajors();
    auto it = players.begin();
    const auto end = players.end();
    for (; it != end; ++it) {
        if ((*it)->GetID() == id) continue;
        const int otherHits = (*it)->GetStats().GetWMDCityHits();
        if (otherHits > subjectHits) return false;
        if (otherHits == subjectHits) tiedPlayers.push_back(std::move(*it));
    }
    return true;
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


// Linux XP2 RVA 0x2384500
void PlayerHasMostWMDCityHits::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto* view = subject->QueryInterface<IPlayerInterface>();
    if (!view) view = subject->QueryInterface<IPlayerInterface>();
    if (!view) return;
    const auto* game = context->GetGame();
    if (!game) return;
    const auto* player = view->GetPlayer();
    player->GetID();
    str.PushArgument(player->GetStats().GetWMDCityHits());
    str.NameArgument(str.GetArgumentCount(), "NukedCityCenters");
    int hits;
    PlayerInstancePtrVec tied;
    const bool hasMost = CheckWMDHitCount(hits, tied);
    auto state = SubRequirementState::InProgress;
    if (hasMost) state = tied.size() == 0 ? SubRequirementState::Completed : SubRequirementState::Tied;
    str.PushArgument(SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), "NukeCountStatusIcon");
    bool nukeWar = false;
    for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
        if (player->GetStats().GetWMDCityHits() > 0) {
            nukeWar = true;
            break;
        }
    }
    str.PushArgument(SubRequirementStateIcon(nukeWar ? SubRequirementState::Completed : SubRequirementState::InProgress));
    str.NameArgument(str.GetArgumentCount(), "NukeWarStatusIcon");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostWMDCityHits>> autoregPlayerHasMostWMDCityHits;
}
