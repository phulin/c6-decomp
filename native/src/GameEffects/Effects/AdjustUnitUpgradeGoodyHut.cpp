#include "GameEffects/Effects/AdjustUnitUpgradeGoodyHut.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x235bf20
bool GameEffects::Effects::AdjustUnitUpgradeGoodyHut::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235be20
const char * AdjustUnitUpgradeGoodyHut::GetTypeName() { return "EFFECT_ADJUST_UNIT_UPGRADE_GOODY_HUT"; }

// Linux XP2 RVA 0x235be30
void AdjustUnitUpgradeGoodyHut::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
