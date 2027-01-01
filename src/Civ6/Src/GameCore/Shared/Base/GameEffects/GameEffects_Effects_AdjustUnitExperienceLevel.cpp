#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitExperienceLevel.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357490
const char * AdjustUnitExperienceLevel::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXPERIENCE_LEVEL"; }

// Linux XP2 RVA 0x23574a0
void AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23574b0
bool AdjustUnitExperienceLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>> autoregAdjustUnitExperienceLevel;

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357530
bool AdjustUnitExperienceLevel::Apply(GameEffects::UnitReference object) {
    if (object) {
        const int level = object->GetExperience().GetLevel();
        object->EditExperience().SetLevel(level + m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2357580
bool AdjustUnitExperienceLevel::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2357590
bool GameEffects::Effects::AdjustUnitExperienceLevel::SupportsRemove() const {
    return false;
}
