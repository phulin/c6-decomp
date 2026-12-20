#include "GameEffects/Collections/AllCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x24588e0
AllCapturedCities::AllCapturedCities(Simulation::Modifiers::Collections::Roster& roster)
    : RosterCollection(roster) {}

// Linux XP2 RVA 0x233e560
// Linux XP2 RVA 0x233e5c0
AllCapturedCities::~AllCapturedCities() {
    Disconnect();
}

// Linux XP2 RVA 0x233e5e0
const char* AllCapturedCities::GetTypeName() { return "COLLECTION_ALL_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x233e5f0
void AllCapturedCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x233e600
bool AllCapturedCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x233e610
bool AllCapturedCities::GetItems(Simulation::Modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x233e620
bool AllCapturedCities::OnInitialize() {
    if (!data_.team_objects) return false;
    auto& signals = data_.team_objects->world.grants.game.GetSignals();
    Disconnect();
    handles_[0] = signals.city_conquered.Subscribe(
        [this](auto previous, const auto* city) { OnCityConquered(previous, city); });
    return true;
}

// Linux XP2 RVA 0x233e6e0
void AllCapturedCities::OnCityConquered(Simulation::Modifiers::Id, const GameCore::City::Instance* city) {
    AddItem(data_.team_objects->MakeObject(city));
}

} // namespace GameEffects::Collections
