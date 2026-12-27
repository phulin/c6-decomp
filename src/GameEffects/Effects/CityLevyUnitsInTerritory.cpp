#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/CityLevyUnitsInTerritory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/CityLevyUnitsInTerritory.cpp.h"

// Linux XP2 RVA 0x235f290
bool GameEffects::Effects::CityLevyUnitsInTerritory::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235efa0
bool CityLevyUnitsInTerritory::Apply(GameEffects::CityReference object) {
    eastl::vector<GameCore::Player::ComponentID> units;
    const int numPlots = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(object, i);
        if (plot == nullptr) continue;

        const GameCore::City::Instance * workingCity =
            GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr || workingCity->GetID() != object->GetID()) continue;

        const auto & plotUnits = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                plot->GetLocation(), 0u);
        for (const auto & unit : plotUnits) units.push_back(unit);
    }

    for (GameCore::Player::ComponentID id : units) {
        GameCore::Unit::Instance * oldUnit = GameCore::Unit::CManager::EditUnit(id);
        if (oldUnit == nullptr || oldUnit->GetType() != m_eUnitType) continue;

        GameCore::Unit::Instance * newUnit = nullptr;
        GameCore::Unit::Manager::Edit().ChangeOwner(oldUnit, object->GetOwner(), true, false, &newUnit);
        if (newUnit == nullptr) continue;

        newUnit->EditDynamicProperties().SetVariant(0xa61b2d8cu,
            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn());
        newUnit->EditDynamicProperties().SetVariant(0x22d3a66au, m_iTurnDuration);
        GameCore::Reporting::Event::Send(
            0xbba42db5u, newUnit->GetComponentID(), 0);
        GameCore::Reporting::Event::Send(
            0xf2f69b23u, int(object->GetOwner()));
    }
    return true;
}

// Linux XP2 RVA 0x235eec0
const char * CityLevyUnitsInTerritory::GetTypeName() { return "EFFECT_CITY_LEVY_UNITS_IN_TERRITORY"; }

// Linux XP2 RVA 0x235eed0
void CityLevyUnitsInTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235eee0
bool CityLevyUnitsInTerritory::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    m_iTurnDuration = args.GetNumericValue("Duration", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235f280
bool CityLevyUnitsInTerritory::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/CityLevyUnitsInTerritory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>> autoregCityLevyUnitsInTerritory;
}
