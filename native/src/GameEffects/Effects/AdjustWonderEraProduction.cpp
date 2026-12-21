#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustWonderEraProduction.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c700
const char * AdjustWonderEraProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235c710
void AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235c720
bool AdjustWonderEraProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_bIsWonder = args.GetBooleanValue("IsWonder", false);
    m_StartEra = static_cast<int>(
        args.GetDefinitionIndex("StartEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_EndEra = static_cast<int>(
        args.GetDefinitionIndex("EndEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects
