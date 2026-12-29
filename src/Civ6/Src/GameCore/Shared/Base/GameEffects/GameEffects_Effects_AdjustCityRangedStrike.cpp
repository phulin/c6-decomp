#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityRangedStrike.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityRangedStrike.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23478a0
const char * AdjustCityRangedStrike::GetTypeName() { return "EFFECT_ADJUST_CITY_RANGED_STRIKE"; }

// Linux XP2 RVA 0x23478b0
void AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23478c0
bool AdjustCityRangedStrike::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2347940
bool AdjustCityRangedStrike::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeRangedStrikeStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347960
bool AdjustCityRangedStrike::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeRangedStrikeStrengthModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>> autoregAdjustCityRangedStrike;
}
