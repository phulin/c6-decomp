#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Effects/AdjustUnitInitiationYieldPopulation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitInitiationYieldPopulation.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d80f0
const char * AdjustUnitInitiationYieldPopulation::GetTypeName() { return "EFFECT_ADJUST_UNIT_INITIATION_YIELD_POPULATION"; }

// Linux XP2 RVA 0x23d8100
void AdjustUnitInitiationYieldPopulation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8110
bool AdjustUnitInitiationYieldPopulation::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d81d0
bool AdjustUnitInitiationYieldPopulation::Apply(GameEffects::UnitReference object) {
    object->EditReligion().ChangeInitiationYieldPopulation(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d81f0
bool AdjustUnitInitiationYieldPopulation::Remove(GameEffects::UnitReference object) {
    object->EditReligion().ChangeInitiationYieldPopulation(m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitInitiationYieldPopulation.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>> autoregAdjustUnitInitiationYieldPopulation;
}
