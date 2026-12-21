#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBuildingYieldModifiersForDistrict.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2230
const char * AdjustBuildingYieldModifiersForDistrict::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT"; }

// Linux XP2 RVA 0x23a2240
void AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2250
bool AdjustBuildingYieldModifiersForDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_District = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType",
        GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return int(m_District) != -1 && int(m_Yield) != -1;
}

} // namespace GameEffects::Effects
