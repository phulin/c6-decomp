#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Combat/Melee.hpp"
#include <stdexcept>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a14a0
const char* AddUpgradeMilitaryFormationOnCityConquest::GetTypeName() { return "EFFECT_ADD_PLAYER_UPGRADE_MILITARY_FORMATION_ON_CITY_CONQUEST"; }

// Linux XP2 RVA 0x23a14b0
void AddUpgradeMilitaryFormationOnCityConquest::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2573150
AddUpgradeMilitaryFormationOnCityConquest::AddUpgradeMilitaryFormationOnCityConquest(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x24357d0
AddUpgradeMilitaryFormationOnCityConquest::~AddUpgradeMilitaryFormationOnCityConquest() = default;

// Linux XP2 RVA 0x23a14c0
bool AddUpgradeMilitaryFormationOnCityConquest::Initialize(const Simulation::Modifiers::Definition&) {
    return true;
}

// Linux XP2 RVA 0x23a14d0
bool AddUpgradeMilitaryFormationOnCityConquest::Apply(const Player& object) {
    if (!data_.conquest) throw std::logic_error("unbound conquest formations");
    data_.conquest->formations[object.GetID()].ChangeUpgradeMilitaryFormationOnCityConquestCount(1);
    return true;
}

// Linux XP2 RVA 0x23a14f0
bool AddUpgradeMilitaryFormationOnCityConquest::Remove(const Player& object) {
    if (!data_.conquest) throw std::logic_error("unbound conquest formations");
    data_.conquest->formations[object.GetID()].ChangeUpgradeMilitaryFormationOnCityConquestCount(-1);
    return true;
}

} // namespace GameEffects::Effects
