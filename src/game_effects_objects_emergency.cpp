#include "c6/game_effects_objects_emergency.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23eaba0
EmergencyObject::EmergencyObject(Objects& objects, const congress::EmergencyStore& store,
                    map::CityManager cities, congress::EmergencyStore::Key key)
    : ModifierObject(0), objects(objects), store(store), cities(cities), key(key) {}

// Linux XP2 RVA 0x23eac80
ObjectTypeId EmergencyObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x45187211a832001bULL, 0x45d5b4a0d8bd9389ULL});
}

// Linux XP2 RVA 0x23eb1e0
bool EmergencyObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const EmergencyObject*>(&other);
    return rhs && key == rhs->key;
}

// Linux XP2 RVA 0x23eb110
bool EmergencyObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eb280
Game* EmergencyObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb2a0
const Game* EmergencyObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb260
congress::EmergencyStore::Key EmergencyObject::GetEmergency() const { return key; }

// Linux XP2 RVA 0x23eb2c0
Player* EmergencyObject::EditPlayer() {
    return EditGame()->GetPlayerManager().EditValidPlayer(std::get<0>(key));
}

// Linux XP2 RVA 0x23eb2f0
const Player* EmergencyObject::GetPlayer() const {
    const auto& manager = GetGame()->GetPlayerManager();
    const auto target = std::get<0>(key);
    if (static_cast<Hash>(target) > Game::scratch_id || manager.GetPlayerToIndex()[target] == -1) return nullptr;
    return manager.GetPlayer(target);
}

// Linux XP2 RVA 0x23eb320
Id EmergencyObject::GetPlayerId() const { return std::get<0>(key); }

// Linux XP2 RVA 0x23eb340
City* EmergencyObject::EditCity() {
    const auto* event = store.GetEmergency(key);
    if (!event || event->GetData(0).empty()) return nullptr;
    return cities.EditCityAt(event->GetData(0).front());
}

// Linux XP2 RVA 0x23eb3c0
City* EmergencyObject::GetCity() const {
    const auto* event = store.GetEmergency(key);
    if (!event || event->GetData(0).empty()) return nullptr;
    return const_cast<City*>(cities.GetCityAt(event->GetData(0).front()));
}

// Linux XP2 RVA 0x23eb440
Component EmergencyObject::GetCityComponentId() const {
    const auto* city = GetCity();
    return city ? city->GetComponentID() : Component{};
}

// Linux XP2 RVA 0x23eae80
ObjectInterface* EmergencyObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IEmergencyInterface::GetInterfaceTypeId()) return static_cast<EmergencyInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId()) return static_cast<CityInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Emergency
// XP2 pending 0x23eac60
GameEffects::Objects::Emergency::~Emergency() {
    throw "TODO: reconstruct 0x23eac60";
}
// XP2 pending 0x23eafa0
std::__1::string GameEffects::Objects::Emergency::ToString() const {
    throw "TODO: reconstruct 0x23eafa0";
}
// XP2 pending 0x23eaca0
std::__1::string GameEffects::Objects::Emergency::GetTypeName() const {
    throw "TODO: reconstruct 0x23eaca0";
}
// XP2 pending 0x23eace0
std::__1::string GameEffects::Objects::Emergency::GetName() const {
    throw "TODO: reconstruct 0x23eace0";
}
// XP2 pending 0x23eb120
bool GameEffects::Objects::Emergency::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23eb120";
}
#endif // XP2 scaffold
