#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityYieldChange.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "au/GameEffects/Effects/AdjustCityYieldChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2348db0
const char * AdjustCityYieldChange::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_CHANGE"; }

// Linux XP2 RVA 0x2348dc0
void AdjustCityYieldChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2348dd0
bool AdjustCityYieldChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> yieldIndices;
    const auto yieldEnd = args.GetDefinitionIndices(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), yieldIndices);

    m_Yields.clear();
    m_Yields.reserve(32);
    for (auto it = yieldIndices.begin(); it != yieldEnd; ++it)
        m_Yields.push_back(GameCore::YieldTypes(*it));

    std::array<FixedPointT<8>, 32> amounts;
    const auto amountEnd = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(32);
    for (auto it = amounts.begin(); it != amountEnd; ++it)
        m_Amounts.push_back(it->AsInt());

    return true;
}

// Linux XP2 RVA 0x2348f30
bool AdjustCityYieldChange::Apply(GameEffects::CityReference object) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i < m_Amounts.size())
            object->ChangeYieldChange(m_Yields[i], m_Amounts[i]);
    }
    return true;
}

// Linux XP2 RVA 0x2348fc0
bool AdjustCityYieldChange::Remove(GameEffects::CityReference object) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i < m_Amounts.size())
            object->ChangeYieldChange(m_Yields[i], static_cast<int>(0u - m_Amounts[i]));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>> autoregAdjustCityYieldChange;
}
