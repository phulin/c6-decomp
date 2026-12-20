#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AddDiploCombatModifier.hpp"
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

// Linux XP2 RVA 0x23a0e40
bool GameEffects::Effects::AddDiploCombatModifier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0b40
const char * AddDiploCombatModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a0b50
void AddDiploCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a0e00
bool AddDiploCombatModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDiplomaticCombatModifier(m_eSource, m_iTurnsActive, m_iCombatBonus, m_bReligiousOnly);
    return true;
}

// Linux XP2 RVA 0x23a0e30
bool AddDiploCombatModifier::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects
