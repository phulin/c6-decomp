#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAllYieldsChange.h"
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
#include "au/GameEffects/Effects/AdjustCityAllYieldsChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a25a0
const char * AdjustCityAllYieldsChange::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE"; }

// Linux XP2 RVA 0x23a25b0
void AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a25c0
bool AdjustCityAllYieldsChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2640
bool AdjustCityAllYieldsChange::Apply(GameEffects::CityReference object) {
    const auto & yields = GameCore::Definitions::GetYieldDefinitions();
    auto yield = yields.begin();
    const auto end = yields.end();
    for (; yield != end; ++yield) {
        const auto index = (*yield)->GetCollectionIndex();
        if (index != UINT32_MAX) {
            object->ChangeYieldChange(GameCore::YieldTypes(index), m_Amount);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a26c0
bool AdjustCityAllYieldsChange::Remove(GameEffects::CityReference object) {
    const auto & yields = GameCore::Definitions::GetYieldDefinitions();
    auto yield = yields.begin();
    const auto end = yields.end();
    for (; yield != end; ++yield) {
        const auto index = (*yield)->GetCollectionIndex();
        if (index != UINT32_MAX) {
            object->ChangeYieldChange(GameCore::YieldTypes(index), static_cast<int>(0u - m_Amount));
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>> autoregAdjustCityAllYieldsChange;
}
