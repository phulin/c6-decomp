#include "GameEffects/Effects/AdjustAdditionalPillaging.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cccc0
const char * AdjustAdditionalPillaging::GetTypeName() { return "EFFECT_ADJUST_ADDITIONAL_PILLAGING"; }

// Linux XP2 RVA 0x23cccd0
void AdjustAdditionalPillaging::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cce50
bool AdjustAdditionalPillaging::Apply(GameEffects::PlayerReference object) {
    object->AddAdditionalPillaging(m_PlunderType, m_ImprovementType, m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cce70
bool AdjustAdditionalPillaging::Remove(GameEffects::PlayerReference object) {
    object->RemoveAdditionalPillaging(m_PlunderType, m_ImprovementType, m_DistrictType, m_Amount);
    return true;
}

} // namespace GameEffects::Effects
