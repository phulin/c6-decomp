#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDistrictYieldBasedOnAppeal.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>> autoregAdjustDistrictYieldBasedOnAppeal;
}
