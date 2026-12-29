#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCityFreePower.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

    cityInterface->EditCity()->EditPower().ChangeFreePower(
        GameCore::FixedPoint(static_cast<int>(
            0u - static_cast<unsigned int>(m_Amount))),
        m_SourceType, location);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>> autoregAdjustCityFreePower;
}
