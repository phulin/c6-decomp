#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitHeal.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358060
const char * AdjustUnitHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEAL"; }

// Linux XP2 RVA 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358080
bool AdjustUnitHeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>> autoregAdjustUnitHeal;

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::Apply(GameEffects::UnitReference object) {
    if (object->GetDamage() > 0) {
        int damage = object->GetDamage() - m_Amount;
        if (damage < 0) damage = 0;
        object->SetDamage(damage);
    }
    return false;
}

// Linux XP2 RVA 0x2358140
bool AdjustUnitHeal::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2358150
bool GameEffects::Effects::AdjustUnitHeal::SupportsRemove() const {
    return false;
}
