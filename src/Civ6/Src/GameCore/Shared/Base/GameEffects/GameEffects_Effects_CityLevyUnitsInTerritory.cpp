#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityLevyUnitsInTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>> autoregCityLevyUnitsInTerritory;
}
