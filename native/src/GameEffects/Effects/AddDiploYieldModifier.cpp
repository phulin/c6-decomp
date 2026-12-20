#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AddDiploYieldModifier.hpp"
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

// Linux XP2 RVA 0x23a1490
bool GameEffects::Effects::AddDiploYieldModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1130
const char * AddDiploYieldModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a1140
void AddDiploYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1430
bool AddDiploYieldModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDiplomaticYieldModifier(m_eSource, m_iTurnsActive, m_eYield, m_iYieldModifier, m_bStackWithOtherDiploYieldModifiers);
    return true;
}

// Linux XP2 RVA 0x23a1460
bool AddDiploYieldModifier::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().RemoveDiplomaticYieldModifier(m_eSource, m_iTurnsActive, m_eYield, m_iYieldModifier, m_bStackWithOtherDiploYieldModifiers);
    return true;
}

} // namespace GameEffects::Effects
