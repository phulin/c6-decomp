#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitDisasterCharges.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitDisasterCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7a40
const char * AdjustUnitDisasterCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_DISASTER_CHARGES"; }

// Linux XP2 RVA 0x23d7a50
void AdjustUnitDisasterCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7960
bool AdjustUnitDisasterCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>> autoregAdjustUnitDisasterCharges;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7a60
bool AdjustUnitDisasterCharges::Apply(GameEffects::UnitReference object) {
    if (object->GetDisasterCharges() <= 0) return true;
    object->ChangeDisasterCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d7a90
bool AdjustUnitDisasterCharges::Remove(GameEffects::UnitReference object) {
    if (object->GetDisasterCharges() <= 0) return true;
    object->ChangeDisasterCharges(-m_Amount);
    if (object->GetDisasterCharges() == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

} // namespace GameEffects::Effects
