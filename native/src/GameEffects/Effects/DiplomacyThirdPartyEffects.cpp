#include "GameEffects/Effects/DiplomacyThirdPartyEffects.hpp"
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

// Linux XP2 RVA 0x2369400
bool GameEffects::Effects::DiplomacyThirdPartyEffects::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2368260
const char * DiplomacyThirdPartyEffects::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_EFFECTS"; }

// Linux XP2 RVA 0x2368270
void DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23693f0
bool DiplomacyThirdPartyEffects::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2368280
bool DiplomacyThirdPartyEffects::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_eEfectType = ConvertTPETNameToEnum(args.GetStringValue("EffectType", "NONE").c_str());
    m_iMaxEffectMagnitude = args.GetNumericValue("MaxEffectMagnitude", 10).AsInt();
    m_iEffectAmountPerIncident = args.GetNumericValue("AmountPerIncident", 5).AsInt();
    m_iTurnsForIncidentToFadeOut = args.GetNumericValue("TurnsForIncidentToFadeOut", 30).AsInt();
    return true;
}

} // namespace GameEffects::Effects
