#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantUnitInEachDistrict.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantUnitInEachDistrict.cpp.h"

// Linux XP2 RVA 0x236e380
bool GameEffects::Effects::GrantUnitInEachDistrict::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236dfa0
const char * GrantUnitInEachDistrict::GetTypeName() { return "EFFECT_GRANT_UNIT_IN_EACH_DISTRICT"; }

// Linux XP2 RVA 0x236dfb0
void GrantUnitInEachDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("IgnoreDefensible")
        .ArgumentType("bool")
        .DefaultValue("True");
    info.Argument("UnitType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("UniqueOverride")
        .Description("Whether or not to override with unique units")
        .ArgumentType("bool")
        .DefaultValue("False");
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e060
bool GrantUnitInEachDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bIgnoreCenter = args.GetBooleanValue("IgnoreDefensible", true);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    m_UniqueOverride = args.GetBooleanValue("UniqueOverride", false);
    return true;
}

// Linux XP2 RVA 0x236e130
bool GrantUnitInEachDistrict::Apply(GameEffects::UnitReference object) {
    GameCore::UnitTypes unitType = m_UnitType;
    GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    if (object->GetOwner() != GameCore::PlayerTypes::NO_PLAYER && m_UniqueOverride) {
        unitType = player.GetUnits().GetBuildUnit(m_UnitType);
    }

    GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(m_UnitType));
    const GameCore::Map::Plot::Instance * plot = object->GetPlot();
    if (plot == nullptr) return true;

    const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
    if (!owningCity.IsValid()) return true;

    const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(owningCity);
    if (city == nullptr) return true;

    const GameCore::City::Districts & districts = city->GetDistricts();
    const auto districtIterator = districts.begin();
    const auto districtEnd = districts.end();
    for (auto iterator = districtIterator; iterator != districtEnd; ++iterator) {
        const GameCore::District::Instance * district = city->GetDistricts().GetDistrictByID(*iterator);
        const GameCore::PlayerTypes cityOwner = city->GetOwner();
        const GameCore::PlayerTypes unitOwner = object->GetOwner();
        if (district == nullptr) continue;
        if (!district->IsComplete()) continue;
        if (district->IsDefensible() && m_bIgnoreCenter) continue;
        if (district->HasGarrisonedUnit() || cityOwner == unitOwner) continue;

        const GameCore::PlotCoord location = district->GetPlot()->GetLocation();
        if (!location.IsValid()) continue;
        if (district->GetPlot()->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes(-1)) continue;

        GameCore::Unit::Instance * created = GameCore::Unit::Manager::Edit().InitUnit(&player, unitType, location);
        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(created, nullptr);
        player.EditStats().UnitConstructed(created);
    }
    return true;
}

// Linux XP2 RVA 0x236e370
bool GrantUnitInEachDistrict::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitInEachDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>> autoregGrantUnitInEachDistrict;
}
