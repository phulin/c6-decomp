#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerBuffUnitProductionYield.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerBuffUnitProductionYield.cpp.h"

// Linux XP2 RVA 0x23d3000
bool GameEffects::Effects::AdjustPlayerBuffUnitProductionYield::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2e10
const char * AdjustPlayerBuffUnitProductionYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD"; }

// Linux XP2 RVA 0x23d2e20
void AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlayerBuffUnitProductionYield");
    info.Description("Game Effect for reducing the cost when producing units with the specified production yield type (Production, Gold, or Faith)");
    info.Argument("YieldType")
        .Description("A text value indicating the YieldType to be banned from player use.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .DefaultValue("NO_YIELD");
    info.Argument("Amount")
        .Description("An integer value indicating the cost discount for the specified yield type.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23d2ec0
bool AdjustPlayerBuffUnitProductionYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eProductionYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerBuffUnitProductionYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>> autoregAdjustPlayerBuffUnitProductionYield;
}
