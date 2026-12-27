#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AdjustCityFreePower.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityFreePower.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ceab0
const char * AdjustCityFreePower::GetTypeName() { return "EFFECT_ADJUST_CITY_FREE_POWER"; }

// Linux XP2 RVA 0x23ceac0
void AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cead0
bool AdjustCityFreePower::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    const auto source = args.GetStringValue("SourceType", "");
    m_SourceType = GameCore::Definition::Utility::NameToFreePowerSourceType(GameCore::Utilities::MakeHash(source.c_str()));
    return true;
}

// Linux XP2 RVA 0x23cebc0
bool AdjustCityFreePower::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * cityInterface = object->QueryInterface<GameEffects::ICityInterface>();
    if (!cityInterface || !cityInterface->GetCity()) return false;

    GameCore::PlotCoord location;
    location.SetInvalid();
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (plotInterface) location = plotInterface->GetPlotLocation();

    cityInterface->EditCity()->EditPower().ChangeFreePower(
        GameCore::FixedPoint(m_Amount), m_SourceType, location);
    return true;
}

// Linux XP2 RVA 0x23cec90
bool AdjustCityFreePower::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * cityInterface = object->QueryInterface<GameEffects::ICityInterface>();
    if (!cityInterface || !cityInterface->GetCity()) return false;

    GameCore::PlotCoord location;
    location.SetInvalid();
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (plotInterface) location = plotInterface->GetPlotLocation();

    auto & power = cityInterface->EditCity()->EditPower();
    power.ChangeFreePower(
        GameCore::FixedPoint(static_cast<int>(
            0u - static_cast<unsigned int>(m_Amount))),
        m_SourceType, location);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityFreePower.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>> autoregAdjustCityFreePower;
}
