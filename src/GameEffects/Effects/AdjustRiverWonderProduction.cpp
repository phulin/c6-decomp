#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Effects/AdjustRiverWonderProduction.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustRiverWonderProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353fa0
const char * AdjustRiverWonderProduction::GetTypeName() { return "EFFECT_ADJUST_RIVER_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x2353fb0
void AdjustRiverWonderProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2353fc0
bool AdjustRiverWonderProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2354040
bool AdjustRiverWonderProduction::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeRiverWonderProductionModifier(m_amount);
    return true;
}

// Linux XP2 RVA 0x2354060
bool AdjustRiverWonderProduction::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeRiverWonderProductionModifier(static_cast<int>(0u - m_amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustRiverWonderProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>> autoregAdjustRiverWonderProduction;
}
