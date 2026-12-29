#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAttacksPerTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAttacksPerTurn.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2a80
const char * AdjustCityAttacksPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_ATTACKS_PER_TURN"; }

// Linux XP2 RVA 0x23a2a90
void AdjustCityAttacksPerTurn::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2aa0
bool AdjustCityAttacksPerTurn::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>> autoregAdjustCityAttacksPerTurn;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2b20
bool AdjustCityAttacksPerTurn::Apply(GameEffects::CityReference object) {
    object->ChangeAttacksPerTurn(m_Amount);
    object->EditDistrict().ChangeRemainingAttackCount(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2b60
bool AdjustCityAttacksPerTurn::Remove(GameEffects::CityReference object) {
    object->ChangeAttacksPerTurn(-m_Amount);
    object->EditDistrict().ChangeRemainingAttackCount(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
