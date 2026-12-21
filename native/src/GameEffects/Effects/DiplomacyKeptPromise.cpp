#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyKeptPromise.hpp"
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

// Linux XP2 RVA 0x23674d0
bool GameEffects::Effects::DiplomacyKeptPromise::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2367350
const char * DiplomacyKeptPromise::GetTypeName() { return "EFFECT_DIPLOMACY_KEPT_PROMISE"; }

// Linux XP2 RVA 0x2367360
void DiplomacyKeptPromise::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434180
const char * DiplomacyKeptPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PROMISE";
}

// Linux XP2 RVA 0x23674c0
bool DiplomacyKeptPromise::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2367370
bool DiplomacyKeptPromise::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerKeptPromise = args.GetNumericValue("ModifierPerKeptPromise", 4).AsInt();
    return true;
}

} // namespace GameEffects::Effects
