#include "GameEffects/Effects/AdjustCO2GenerationReduction.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCO2GenerationReduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce2f0
const char * AdjustCO2GenerationReduction::GetTypeName() { return "EFFECT_ADJUST_CO2_GENERATION_REDUCTION"; }

// Linux XP2 RVA 0x23ce300
void AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce310
bool AdjustCO2GenerationReduction::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    const auto usage = args.GetStringValue("ResourceUsageType", "");
    m_ResourceUsageType = GameCore::Definition::Utility::NameToResourceUsageType(
        static_cast<int>(GameCore::Utilities::MakeHash(usage.c_str())));
    return true;
}

// Linux XP2 RVA 0x23ce400
bool AdjustCO2GenerationReduction::Apply(GameEffects::PlayerReference object) {
    object->ChangeCO2GenerationReduction(m_ResourceUsageType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce420
bool AdjustCO2GenerationReduction::Remove(GameEffects::PlayerReference object) {
    object->ChangeCO2GenerationReduction(m_ResourceUsageType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCO2GenerationReduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>> autoregAdjustCO2GenerationReduction;
}
