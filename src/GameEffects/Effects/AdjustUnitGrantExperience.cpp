#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitGrantExperience.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitGrantExperience.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>> autoregAdjustUnitGrantExperience;
}
