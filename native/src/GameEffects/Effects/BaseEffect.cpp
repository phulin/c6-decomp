#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2327ce0
void GameEffects::Effects::BaseEffect::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2327cf0
void GameEffects::Effects::BaseEffect::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2327d00
void GameEffects::Effects::BaseEffect::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2327d10
void GameEffects::Effects::BaseEffect::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2327d30
bool GameEffects::Effects::BaseEffect::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2327cd0
bool BaseEffect::Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x2327d20
bool BaseEffect::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

// Linux XP2 RVA 0x2327d40
void BaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {}

// Linux XP2 RVA 0x2327d50
bool BaseEffect::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x2327d60
bool BaseEffect::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

// Linux XP2 RVA 0x243bc60
BaseEffect::BaseEffect() = default;

// Linux XP2 RVA 0x2431c70
// Linux XP2 RVA 0x2430a30
BaseEffect::~BaseEffect() = default;

} // namespace GameEffects::Effects
