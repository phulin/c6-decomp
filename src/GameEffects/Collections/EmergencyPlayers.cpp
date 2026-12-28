#include "GameEffects/Collections/EmergencyPlayers.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/EmergencyPlayers.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239cc60
void EmergencyPlayers::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239cc50
const char* EmergencyPlayers::GetTypeName() { return "COLLECTION_EMERGENCY_PLAYERS"; }

// Linux XP2 RVA 0x239cbc0
// Linux XP2 RVA 0x239cc30
EmergencyPlayers::~EmergencyPlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239cc70
bool EmergencyPlayers::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return true;
    auto* emergency = manager.EditEmergency(owner->GetEmergency());
    if (emergency) {
        items.reserve(emergency->GetNumMembers() + 1);
        if (emergency->GetTarget() != GameCore::PlayerTypes::NO_PLAYER) {
            auto* player = players.EditValidPlayer(emergency->GetTarget());
            if (player) items.emplace_back(MakeObject(player));
        }
        for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
            auto* player = players.EditValidPlayer(*it);
            if (player) items.emplace_back(MakeObject(player));
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x239ce00
bool EmergencyPlayers::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x240cb10
    auto changed = [this](GameCore::Player::Instance* player) {
        OnPlayerRemovedFromOrAddedToGame(player);
    };
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239cf10
void EmergencyPlayers::OnPlayerRemovedFromOrAddedToGame(GameCore::Player::Instance* player) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) {
        SimpleCollection::Invalidate();
        return;
    }
    const auto* emergency = manager.GetEmergency(owner->GetEmergency());
    if (emergency && emergency->ContainsPlayerID(player->GetID())) SimpleCollection::Invalidate();
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/EmergencyPlayers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>> autoregEmergencyPlayers;
}
