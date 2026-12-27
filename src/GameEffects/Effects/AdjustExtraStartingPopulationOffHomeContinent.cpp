#include "FixedPointT.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustExtraStartingPopulationOffHomeContinent.hpp"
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
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustExtraStartingPopulationOffHomeContinent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5040
const char * AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() { return "EFFECT_ADJUST_EXTRA_STARTING_POPULATION_OFF_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23a5050
void AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5060
bool AdjustExtraStartingPopulationOffHomeContinent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a50e0
bool AdjustExtraStartingPopulationOffHomeContinent::Apply(GameEffects::PlayerReference object) {
    object->EditCities().ChangeExtraStartingPopulationOffHomeContinent(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5100
bool AdjustExtraStartingPopulationOffHomeContinent::Remove(GameEffects::PlayerReference object) {
    object->EditCities().ChangeExtraStartingPopulationOffHomeContinent(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustExtraStartingPopulationOffHomeContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>> autoregAdjustExtraStartingPopulationOffHomeContinent;
}
