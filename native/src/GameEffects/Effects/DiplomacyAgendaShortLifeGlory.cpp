#include "GameEffects/Effects/DiplomacyAgendaShortLifeGlory.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ac630
bool GameEffects::Effects::DiplomacyAgendaShortLifeGlory::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ac340
const char * DiplomacyAgendaShortLifeGlory::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_SHORT_LIFE_GLORY"; }

// Linux XP2 RVA 0x23ac350
void DiplomacyAgendaShortLifeGlory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ac360
const char * DiplomacyAgendaShortLifeGlory::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value > 0 ? "LOC_DIPLO_MODIFIER_SHORT_LIFE_GLORY_AT_WAR"
                      : "LOC_DIPLO_MODIFIER_SHORT_LIFE_GLORY_NOT_AT_WAR";
}

// Linux XP2 RVA 0x23ac620
bool DiplomacyAgendaShortLifeGlory::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

} // namespace GameEffects::Effects
