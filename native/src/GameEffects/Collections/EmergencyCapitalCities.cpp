#include "GameEffects/Collections/EmergencyCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239b930
void EmergencyCapitalCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239bc20
void EmergencyCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x239bc30
void EmergencyCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

// Linux XP2 RVA 0x239b920
const char* EmergencyCapitalCities::GetTypeName() { return "COLLECTION_EMERGENCY_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x239b890
// Linux XP2 RVA 0x239b900
EmergencyCapitalCities::~EmergencyCapitalCities() {
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
    m_PlayerRemovedFromGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b940
bool EmergencyCapitalCities::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return true;
    auto* emergency = manager.EditEmergency(owner->GetEmergency());
    if (!emergency) return true;
    auto append = [&](const GameCore::Player::Instance* player) {
        if (!player) return;
        if (const auto* city = player->GetCities().GetCapitalCity()) items.push_back(MakeObject(city));
    };
    if (emergency->GetTarget() != GameCore::PlayerTypes::NO_PLAYER)
        append(players.EditValidPlayer(emergency->GetTarget()));
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        append(players.EditValidPlayer(*it));
    return true;
}

// Linux XP2 RVA 0x239bae0
bool EmergencyCapitalCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_PlayerCapitalCityChangedEventHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x240c4b0
        [this](const GameCore::City::Instance*) {
            OnPlayerCapitalCityChanged();
        });
    m_PlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x240c590
        [this](GameCore::Player::Instance*) {
            OnPlayerRemovedFromGame();
        });
    return true;
}

} // namespace GameEffects::Collections
