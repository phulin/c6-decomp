#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityYieldModifier.h"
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
#include "au/GameEffects/Effects/AdjustCityYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23491d0
const char * AdjustCityYieldModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23491e0
void AdjustCityYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23491f0
bool AdjustCityYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> yieldIndices;
    auto yieldIndicesEnd = args.GetDefinitionIndices(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), yieldIndices);

    m_Yields.clear();
    m_Yields.reserve(32);
    for (auto index = yieldIndices.begin(); index != yieldIndicesEnd; ++index) {
        m_Yields.push_back(GameCore::YieldTypes(*index));
    }

    std::array<FixedPointT<8>, 32> amounts;
    auto amountsEnd = args.GetNumericValues("Amount", amounts);

    m_Amounts.clear();
    m_Amounts.reserve(32);
    for (auto amount = amounts.begin(); amount != amountsEnd; ++amount) {
        m_Amounts.push_back(amount->AsInt());
    }

    return true;
}

// Linux XP2 RVA 0x2349350
bool AdjustCityYieldModifier::Apply(GameEffects::CityReference object) {
    for (std::size_t index = 0; index < m_Yields.size(); ++index) {
        if (index < m_Amounts.size()) {
            object->ChangeYieldModifier(m_Yields[index], m_Amounts[index]);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23493e0
bool AdjustCityYieldModifier::Remove(GameEffects::CityReference object) {
    for (std::size_t index = 0; index < m_Yields.size(); ++index) {
        if (index < m_Amounts.size()) {
            object->ChangeYieldModifier(m_Yields[index], static_cast<int>(0u - m_Amounts[index]));
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>> autoregAdjustCityYieldModifier;
}
