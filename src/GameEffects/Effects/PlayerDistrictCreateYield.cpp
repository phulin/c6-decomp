#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerDistrictCreateYield.hpp"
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
#include "au/GameEffects/Effects/PlayerDistrictCreateYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370b40
const char * PlayerDistrictCreateYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD"; }

// Linux XP2 RVA 0x2370b50
void PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .IsRequired();
    info.Argument("YieldType")
        .IsRequired();
    info.Argument("DistrictType");
    info.Argument("YieldBasedOnAppeal");
    info.Argument("MustReplaceImprovement");
    info.Argument("ImprovementType");
}

// Linux XP2 RVA 0x2370bc0
bool PlayerDistrictCreateYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_YieldBasedOnAppeal = args.GetBooleanValue("YieldBasedOnAppeal", false);
    m_MustReplaceImprovement = args.GetBooleanValue("MustReplaceImprovement", false);
    if (m_Amount != 0) {
        if (int(m_Yield) != -1) return true;
    }
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerDistrictCreateYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>> autoregPlayerDistrictCreateYield;
}
