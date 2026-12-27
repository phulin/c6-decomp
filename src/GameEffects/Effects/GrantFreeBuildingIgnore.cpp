#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantFreeBuildingIgnore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantFreeBuildingIgnore.cpp.h"

// Linux XP2 RVA 0x236a410
bool GameEffects::Effects::GrantFreeBuildingIgnore::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a2d0
const char * GrantFreeBuildingIgnore::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY_IGNORE"; }

// Linux XP2 RVA 0x236a2e0
void GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a2f0
bool GrantFreeBuildingIgnore::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236a360
bool GrantFreeBuildingIgnore::Apply(GameEffects::CityReference object) {
    const GameCore::PlotCoord location(object->GetLocation());
    const GameCore::City::BuildQueue & buildQueue = object->GetBuildQueue();
    if (buildQueue.CanConstruct(m_Building, false, location, nullptr, true, true, true, true, false)) {
        const GameCore::PlotCoord defaultLocation;
        object->EditBuildQueue().CreateBuilding(m_Building, defaultLocation, 100, true, true);
    }
    return false;
}

// Linux XP2 RVA 0x236a400
bool GrantFreeBuildingIgnore::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeBuildingIgnore.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>> autoregGrantFreeBuildingIgnore;
}
