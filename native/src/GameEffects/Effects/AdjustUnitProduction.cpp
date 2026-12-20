#include "GameEffects/Effects/AdjustUnitProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x235a390
void GameEffects::Effects::AdjustUnitProduction::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x235a3a0
void GameEffects::Effects::AdjustUnitProduction::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x24334f0
void GameEffects::Effects::AdjustUnitProduction::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2433500
void GameEffects::Effects::AdjustUnitProduction::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2433510
bool GameEffects::Effects::AdjustUnitProduction::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a210
const char * AdjustUnitProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_PRODUCTION"; }

// Linux XP2 RVA 0x235a220
void AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a810
void AdjustUnitProduction::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {}

// Linux XP2 RVA 0x235a820
bool AdjustUnitProduction::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x235a830
bool AdjustUnitProduction::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects
