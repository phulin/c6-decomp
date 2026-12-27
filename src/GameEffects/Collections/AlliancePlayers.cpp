#include "GameEffects/Collections/AlliancePlayers.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AlliancePlayers.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399f50
void AlliancePlayers::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2399f40
const char* AlliancePlayers::GetTypeName() { return "COLLECTION_ALLIANCE_PLAYERS"; }

// Linux XP2 RVA 0x2399eb0
// Linux XP2 RVA 0x2399f20
AlliancePlayers::~AlliancePlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2399f60
bool AlliancePlayers::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return true;
    const auto alliance = owner->GetAlliance();
    auto* first = players.EditValidPlayer(std::get<0>(alliance));
    auto* second = players.EditValidPlayer(std::get<1>(alliance));
    items.reserve(2);
    if (first && first->IsAlive()) items.emplace_back(MakeObject(first));
    if (second && second->IsAlive()) items.emplace_back(MakeObject(second));
    return true;
}

// Linux XP2 RVA 0x239a0a0
bool AlliancePlayers::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x240b4c0
    auto changed = [this](GameCore::Player::Instance* player) {
        OnPlayerRemovedFromOrAddedToGame(player);
    };
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239a1b0
void AlliancePlayers::OnPlayerRemovedFromOrAddedToGame(GameCore::Player::Instance* player) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) {
        Invalidate();
        return;
    }
    const auto alliance = owner->GetAlliance();
    if (player->GetID() == std::get<0>(alliance) || player->GetID() == std::get<1>(alliance))
        Invalidate();
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AlliancePlayers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>> autoregAlliancePlayers;
}
