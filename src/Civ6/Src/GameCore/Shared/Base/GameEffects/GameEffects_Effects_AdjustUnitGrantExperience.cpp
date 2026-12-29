#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitGrantExperience.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitGrantExperience.cpp.h"

// Linux XP2 RVA 0x2357ce0
bool GameEffects::Effects::AdjustUnitGrantExperience::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357bb0
const char * AdjustUnitGrantExperience::GetTypeName() { return "EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE"; }

// Linux XP2 RVA 0x2357bc0
void AdjustUnitGrantExperience::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357bd0
bool AdjustUnitGrantExperience::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2357c50
bool AdjustUnitGrantExperience::Apply(GameEffects::UnitReference object) {
    if (object->GetExperience().CanEarnExperience(object)) {
        if (m_Amount >= 0) {
            object->EditExperience().ChangeExperience(m_Amount);
        } else {
            const int experienceForNextLevel = object->GetExperience().GetExperienceForNextLevel();
            const int experiencePoints = object->GetExperience().GetExperiencePoints();
            const int experienceNeeded = experienceForNextLevel - experiencePoints;
            object->EditExperience().ChangeExperience(experienceNeeded);
        }
    }
    return false;
}

// Linux XP2 RVA 0x2357cd0
bool AdjustUnitGrantExperience::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>> autoregAdjustUnitGrantExperience;
}
