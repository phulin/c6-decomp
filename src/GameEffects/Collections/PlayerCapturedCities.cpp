#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x256c2d0
PlayerCapturedCities::PlayerCapturedCities(Simulation::Modifiers::Collections::Roster& roster)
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
bool PlayerCapturedCities::GetItems(Simulation::Modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x239e7d0
bool PlayerCapturedCities::OnInitialize() {
    if (!data_.team_objects) return false;
    if (const auto* owner = dynamic_cast<const Simulation::Modifiers::Events::PlayerInterface*>(GetOwner().get()))
        player_ = int(owner->GetPlayerId());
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
void PlayerCapturedCities::OnCityConquered(Simulation::Modifiers::Id previous, const GameCore::City::Instance* city) {
    auto& game = data_.team_objects->world.grants.game;
    if (city->GetOwner() != player_ || game.IsFreeCities(previous)) return;
    AddItem(data_.team_objects->MakeObject(city));
}

// Linux XP2 RVA 0x239ea70
void PlayerCapturedCities::OnCityOccupied(Simulation::Modifiers::Id previous, const GameCore::City::Instance* city) {
    auto& game = data_.team_objects->world.grants.game;
    if (city->GetOwner() != player_ || game.IsFreeCities(previous)) return;
    RemoveItem(data_.team_objects->MakeObject(city));
}

} // namespace GameEffects::Collections
