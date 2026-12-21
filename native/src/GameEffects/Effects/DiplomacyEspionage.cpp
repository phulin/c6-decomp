#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyEspionage.hpp"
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

// Linux XP2 RVA 0x2366e50
bool GameEffects::Effects::DiplomacyEspionage::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2366bf0
const char * DiplomacyEspionage::GetTypeName() { return "EFFECT_DIPLOMACY_ESPIONAGE"; }

// Linux XP2 RVA 0x2366c00
void DiplomacyEspionage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x24340f0
const char * DiplomacyEspionage::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ESPIONAGE";
}

// Linux XP2 RVA 0x2366e40
bool DiplomacyEspionage::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2366c10
bool DiplomacyEspionage::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -5).AsInt();
    return true;
}

} // namespace GameEffects::Effects
