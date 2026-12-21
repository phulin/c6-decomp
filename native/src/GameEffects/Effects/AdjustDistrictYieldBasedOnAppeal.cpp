#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictYieldBasedOnAppeal.hpp"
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
#include "FixedPointT.inl"
#include "String/BasicT.inl"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4c20
const char * AdjustDistrictYieldBasedOnAppeal::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL"; }

// Linux XP2 RVA 0x23a4c30
void AdjustDistrictYieldBasedOnAppeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4c40
bool AdjustDistrictYieldBasedOnAppeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_iRequiredAppeal = args.GetNumericValue("RequiredAppeal", 0).AsInt();
    m_iTilesRequired = args.GetNumericValue("TilesRequired", 1).AsInt();
    m_iYieldChange = args.GetNumericValue("YieldChange", 0).AsInt();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Description = GameCore::LocalizationString(args.GetStringValue("Description", "").c_str());
    return true;
}

} // namespace GameEffects::Effects
