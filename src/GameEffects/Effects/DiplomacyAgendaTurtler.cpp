#include "GameEffects/Effects/DiplomacyAgendaTurtler.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dbff0
const char* DiplomacyAgendaTurtler::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_TURTLER"; }

// Linux XP2 RVA 0x23dc000
void DiplomacyAgendaTurtler::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dc010
bool DiplomacyAgendaTurtler::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 4 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -6 * 256));
    return true;
}

// Linux XP2 RVA 0x23dc0e0
bool DiplomacyAgendaTurtler::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID())) {
        const auto* cities = GetOwner()->GetCities();
        if (cities && cities->Size()) {
            const auto* subject = object->GetCities();
            value = subject && subject->GetNumOriginalCapitalsCaptured() > 0
                ? m_BottomRankingDiploMod : m_TopRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc160
bool DiplomacyAgendaTurtler::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438a40
const char * DiplomacyAgendaTurtler::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TURTLER";
}

} // namespace GameEffects::Effects
