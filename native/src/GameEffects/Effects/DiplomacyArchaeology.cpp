#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyArchaeology.hpp"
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

// Linux XP2 RVA 0x2365e30
bool GameEffects::Effects::DiplomacyArchaeology::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365be0
const char * DiplomacyArchaeology::GetTypeName() { return "EFFECT_DIPLOMACY_ARCHAEOLOGY"; }

// Linux XP2 RVA 0x2365bf0
void DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434040
const char * DiplomacyArchaeology::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHAEOLOGY";
}

// Linux XP2 RVA 0x2365e20
bool DiplomacyArchaeology::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2365c00
bool DiplomacyArchaeology::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -5).AsInt();
    return true;
}

} // namespace GameEffects::Effects
