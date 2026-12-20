#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2368150
bool GameEffects::Effects::DiplomacySimpleEffect::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2367d70
const char * DiplomacySimpleEffect::GetTypeName() { return "EFFECT_DIPLOMACY_SIMPLE_EFFECT"; }

// Linux XP2 RVA 0x2367d80
void DiplomacySimpleEffect::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2368030
bool DiplomacySimpleEffect::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters &) { return true; }

} // namespace GameEffects::Effects
