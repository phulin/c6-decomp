#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effect_AdjustCityHitPoints.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityHitPoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23437e0
const char * AdjustCityHitPoints::GetTypeName() { return "EFFECT_ADJUST_CITY_HIT_POINTS"; }

// Linux XP2 RVA 0x23437f0
void AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343800
bool AdjustCityHitPoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2343880
bool AdjustCityHitPoints::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeHitPointsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23438a0
bool AdjustCityHitPoints::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeHitPointsModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>> autoregAdjustCityHitPoints;
}
