#include "FixedPointT.inl"
#include "GameEffects/Effects/GovernorAdjustCityTokensGrantedModifier.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adc80
const char * GovernorAdjustCityTokensGrantedModifier::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER"; }

// Linux XP2 RVA 0x23adc90
void GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23adca0
bool GovernorAdjustCityTokensGrantedModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iPercentageModifier = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects
