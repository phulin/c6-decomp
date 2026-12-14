#include "GameEffects/Collections/PlayerCapturedCities.hpp"

#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/external_types.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x256c2d0
PlayerCapturedCities::PlayerCapturedCities(c6::modifiers::collections::Roster& roster)
    : RosterCollection(roster) {}

// Linux XP2 RVA 0x239e6d0
// Linux XP2 RVA 0x239e770
PlayerCapturedCities::~PlayerCapturedCities() {
    Disconnect();
}

// Linux XP2 RVA 0x239e790
const char* PlayerCapturedCities::GetTypeName() { return "COLLECTION_PLAYER_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x239e7a0
void PlayerCapturedCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x239e7b0
bool PlayerCapturedCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239e7c0
bool PlayerCapturedCities::GetItems(c6::modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x239e7d0
bool PlayerCapturedCities::OnInitialize() {
    if (!data_.team_objects) return false;
    if (const auto* owner = dynamic_cast<const c6::modifiers::events::PlayerInterface*>(GetOwner().get()))
        player_ = owner->GetPlayerId();
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.city_conquered.Subscribe(
        [this](auto previous, const auto* city) { OnCityConquered(previous, city); });
    auto occupied = [this](auto previous, const auto* city) { OnCityOccupied(previous, city); };
    handles_[1] = signals.city_occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    return true;
}

// Linux XP2 RVA 0x239e9f0
void PlayerCapturedCities::OnCityConquered(c6::modifiers::Id previous, const c6::found_city::Record* city) {
    auto& game = data_.team_objects->world.grants.game;
    if (city->GetOwner() != player_ || game.IsFreeCities(previous)) return;
    AddItem(data_.team_objects->MakeObject(city));
}

// Linux XP2 RVA 0x239ea70
void PlayerCapturedCities::OnCityOccupied(c6::modifiers::Id previous, const c6::found_city::Record* city) {
    auto& game = data_.team_objects->world.grants.game;
    if (city->GetOwner() != player_ || game.IsFreeCities(previous)) return;
    RemoveItem(data_.team_objects->MakeObject(city));
}

} // namespace GameEffects::Collections
