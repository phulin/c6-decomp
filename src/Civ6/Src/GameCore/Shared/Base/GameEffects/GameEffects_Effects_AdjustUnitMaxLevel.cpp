#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMaxLevel.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitMaxLevel.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359600
const char * AdjustUnitMaxLevel::GetTypeName() { return "EFFECT_ADJUST_CITY_UNIT_MAX_LEVEL"; }

// Linux XP2 RVA 0x2359610
void AdjustUnitMaxLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359620
bool AdjustUnitMaxLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Amount = arguments.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23596a0
bool AdjustUnitMaxLevel::Apply(GameEffects::CityReference object) {
    object->ChangeMaxUnitLevel(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23596c0
bool AdjustUnitMaxLevel::Remove(GameEffects::CityReference object) {
    object->ChangeMaxUnitLevel(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>> autoregAdjustUnitMaxLevel;
}
