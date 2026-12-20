#include "GameEffects/Effects/AdjustCorpsArmyPrereq.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2349da0
bool GameEffects::Effects::AdjustCorpsArmyPrereq::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349bb0
const char * AdjustCorpsArmyPrereq::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_PREREQ"; }

// Linux XP2 RVA 0x2349bc0
void AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349d90
bool AdjustCorpsArmyPrereq::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects
