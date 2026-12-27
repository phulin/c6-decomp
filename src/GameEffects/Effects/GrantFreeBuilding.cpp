#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantFreeBuilding.hpp"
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
#include "au/GameEffects/Effects/GrantFreeBuilding.cpp.h"

// Linux XP2 RVA 0x236a2c0
bool GameEffects::Effects::GrantFreeBuilding::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a150
const char * GrantFreeBuilding::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a160
void GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a170
bool GrantFreeBuilding::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_bIgnorePrereqs = args.GetBooleanValue("IgnorePrereqs", true);
    return true;
}

// Linux XP2 RVA 0x236a210
bool GrantFreeBuilding::Apply(GameEffects::CityReference object) {
    const GameCore::PlotCoord location(object->GetLocation());
    const GameCore::City::BuildQueue & buildQueue = object->GetBuildQueue();
    if (buildQueue.CanConstruct(m_Building, false, location, nullptr, m_bIgnorePrereqs,
                                m_bIgnorePrereqs, m_bIgnorePrereqs, true, false)) {
        const GameCore::PlotCoord defaultLocation;
        object->EditBuildQueue().CreateBuilding(m_Building, defaultLocation, 100, true, false);
    }
    return false;
}

// Linux XP2 RVA 0x236a2b0
bool GrantFreeBuilding::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>> autoregGrantFreeBuilding;
}
