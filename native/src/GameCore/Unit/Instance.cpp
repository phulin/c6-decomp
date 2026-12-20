#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Validation.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x2c28e00
int GameCore::Unit::Instance::GetNoDefensiveBonusCount() const {
    return 0;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x213ccb0
bool Instance::IsGreatPerson() const {
    return GetGreatPerson().IsGreatPerson();
}

// Linux XP2 RVA 0x265af30
bool Instance::IsHero() const {
    return GetHero().IsHero();
}

// Linux XP2 RVA 0x2c27640
void Instance::ChangeTerritoryHealing(GameCore::TerritoryTypes territory, int delta) {
    switch (territory) {
    case TerritoryTypes::ALL_TERRITORIES: return EditHealthModifiers().ChangeUniversalHealing(delta);
    case TerritoryTypes::FRIENDLY_TERRITORY: return EditHealthModifiers().ChangeFriendlyTerritoryHeal(delta);
    case TerritoryTypes::NEUTRAL_TERRITORY: return EditHealthModifiers().ChangeNeutralTerritoryHeal(delta);
    case TerritoryTypes::ENEMY_TERRITORY: return EditHealthModifiers().ChangeEnemyTerritoryHeal(delta);
    default: return;
    }
}

// Linux XP2 RVA 0x2c29400
bool Instance::RemoveAbilityCount(GameCore::UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, -1);
}

// Linux XP2 RVA 0x2c295a0
bool Instance::AddAbilityCount(GameCore::UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, 1);
}

} // namespace GameCore::Unit
