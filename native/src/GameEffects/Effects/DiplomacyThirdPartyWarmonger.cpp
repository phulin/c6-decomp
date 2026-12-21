#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyThirdPartyWarmonger.hpp"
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

// Linux XP2 RVA 0x23dc6b0
bool GameEffects::Effects::DiplomacyThirdPartyWarmonger::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc460
const char * DiplomacyThirdPartyWarmonger::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_WARMONGER"; }

// Linux XP2 RVA 0x23dc470
void DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2438ad0
const char * DiplomacyThirdPartyWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_THIRD_PARTY_WARMONGER";
}

// Linux XP2 RVA 0x23dc480
bool DiplomacyThirdPartyWarmonger::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_LowerLimit = args.GetNumericValue("LowerLimit", -40).AsInt();
    m_PercentOfGrievanceDelta = args.GetNumericValue("PercentOfGrievancesDelta", 30).AsInt();
    return true;
}

} // namespace GameEffects::Effects
