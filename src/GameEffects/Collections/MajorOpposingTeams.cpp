#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "ASL/StdLib/Sort.inl"
#include "au/GameEffects/Collections/MajorOpposingTeams.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340120
const char* MajorOpposingTeams::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_TEAMS"; }

// Linux XP2 RVA 0x2340130
void MajorOpposingTeams::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A collection of all teams containing major players EXCEPT the owner team.");
    info.ContextInterface<GameEffects::ITeamInterface>();
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

// Linux XP2 RVA 0x2340060
// Linux XP2 RVA 0x2340100
MajorOpposingTeams::~MajorOpposingTeams() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2340160
bool MajorOpposingTeams::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    items.reserve(players.size());
    for (const auto* player : players) {
        const auto team = player->GetTeam();
        if (player->IsAlive()) {
            if (team != m_eTeam) items.emplace_back(MakeObject(team));
        }
    }
    ASL::StdLib::Sort::sort(items.begin(), items.end());
    items.erase(std::unique(items.begin(), items.end()), items.end());
    return true;
}

// Linux XP2 RVA 0x2340280
bool MajorOpposingTeams::OnInitialize(const CollectionParameters& parameters) {
    const auto owner = GetOwner();
    if (!owner) return false;
    auto* team = owner->QueryInterface<ITeamInterface>();
    if (!team) return false;
    m_eTeam = team->GetTeam();
    // Linux XP2 RVA 0x23fb060
    auto changed = [this](const GameCore::Player::Instance* player) {
        OnPlayerRemovedFromOrAddedToGame(player);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2340480
void MajorOpposingTeams::OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance* player) {
    if (player->IsMajor() && player->GetTeam() != m_eTeam) Invalidate();
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/MajorOpposingTeams.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>> autoregMajorOpposingTeams;
}
