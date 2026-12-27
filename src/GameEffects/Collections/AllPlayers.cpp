#include "GameEffects/Collections/AllPlayers.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllPlayers.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e800
void AllPlayers::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233e7f0
const char* AllPlayers::GetTypeName() { return "COLLECTION_ALL_PLAYERS"; }

// Linux XP2 RVA 0x233e730
// Linux XP2 RVA 0x233e7d0
AllPlayers::~AllPlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233e810
bool AllPlayers::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    items.reserve(players.size());
    for (const auto* player : players) {
        if (!player->IsAlive()) continue;
        items.emplace_back(MakeObject(player));
    }
    return true;
}

// Linux XP2 RVA 0x233e9e0
bool AllPlayers::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fa150
        [this](const GameCore::Player::Instance* player) {
            SimpleCollection::RemoveItem(MakeObject(player));
        });
    // Linux XP2 RVA 0x23fa270
    auto added = [this](const GameCore::Player::Instance* player) {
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
#include "GameEffects/Collections/AllPlayers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>> autoregAllPlayers;
}
