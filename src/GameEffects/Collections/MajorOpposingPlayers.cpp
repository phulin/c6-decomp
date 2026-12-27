#include "GameEffects/Collections/MajorOpposingPlayers.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/MajorOpposingPlayers.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233fd10
const char* MajorOpposingPlayers::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_PLAYERS"; }

// Linux XP2 RVA 0x233fd20
void MajorOpposingPlayers::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A collection of all major players EXCEPT those in the owner's team.");
    info.ContextInterface<GameEffects::ITeamInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x233fc50
// Linux XP2 RVA 0x233fcf0
MajorOpposingPlayers::~MajorOpposingPlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233fd50
bool MajorOpposingPlayers::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    items.reserve(players.size());
    for (const auto* player : players) {
        const auto team = player->GetTeam();
        if (player->IsAlive() && team != m_eTeam)
            items.emplace_back(MakeObject(player));
    }
    return true;
}

// Linux XP2 RVA 0x233fe40
bool MajorOpposingPlayers::OnInitialize(const CollectionParameters& parameters) {
    const auto owner = GetOwner();
    if (!owner) return false;
    auto* team = owner->QueryInterface<ITeamInterface>();
    if (!team) return false;
    m_eTeam = team->GetTeam();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fad10
        [this](const GameCore::Player::Instance* player) {
            if (player->IsMajor() && player->GetTeam() != m_eTeam)
                SimpleCollection::RemoveItem(MakeObject(player));
        });
    // Linux XP2 RVA 0x23fae50
    auto added = [this](const GameCore::Player::Instance* player) {
        if (player->IsMajor() && player->GetTeam() != m_eTeam)
            SimpleCollection::AddItem(MakeObject(player));
    };
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(added);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(added);
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/MajorOpposingPlayers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>> autoregMajorOpposingPlayers;
}
