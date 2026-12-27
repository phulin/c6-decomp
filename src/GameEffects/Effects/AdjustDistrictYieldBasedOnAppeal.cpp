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
#include "au/GameEffects/Effects/AdjustDistrictYieldBasedOnAppeal.cpp.h"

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

// Linux XP2 RVA 0x23a4e70
bool AdjustDistrictYieldBasedOnAppeal::Apply(GameCore::City::Instance * city) {
    if (m_District == GameCore::DistrictTypes(-1) || m_iRequiredAppeal < 0)
        return true;

    city->AddDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1), false,
        m_iRequiredAppeal, false, m_Yield, m_iTilesRequired, m_iYieldChange, m_Description);
    return true;
}

// Linux XP2 RVA 0x23a4f20
bool AdjustDistrictYieldBasedOnAppeal::Remove(GameCore::City::Instance * city) {
    if (m_District == GameCore::DistrictTypes(-1) || m_iRequiredAppeal < 0)
        return true;

    city->RemoveDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1), false,
        m_iRequiredAppeal, false, m_Yield);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictYieldBasedOnAppeal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>> autoregAdjustDistrictYieldBasedOnAppeal;
}
