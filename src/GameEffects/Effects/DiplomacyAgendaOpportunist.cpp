#include "GameEffects/Effects/DiplomacyAgendaOpportunist.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23639a0
const char* DiplomacyAgendaOpportunist::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_OPPORTUNIST"; }

// Linux XP2 RVA 0x23639b0
void DiplomacyAgendaOpportunist::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("RecentSurpriseWarBonus")
        .ArgumentType("int")
        .DefaultValue("15");
    info.Argument("SurpriseWarDegradeTurns")
        .ArgumentType("int")
        .DefaultValue("3");
    info.Argument("EachSurpriseWarBonus")
        .ArgumentType("int")
        .DefaultValue("1");
    info.Argument("NeverSurpriseWarPenalty")
        .ArgumentType("int")
        .DefaultValue("-6");
}

// Linux XP2 RVA 0x2363a70
const char * DiplomacyAgendaOpportunist::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value > 0 ? "LOC_DIPLO_MODIFIER_BACKSTABBER_USED_SURPRISE_WAR"
                      : "LOC_DIPLO_MODIFIER_BACKSTABBER_NOT_AT_WAR";
}

// Linux XP2 RVA 0x2363aa0
bool DiplomacyAgendaOpportunist::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iRecentSurpriseWarBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("RecentSurpriseWarBonus", 15 * 256));
    m_iSurpriseWarDegradeTurns = GameCore::FixedPoint::AsInt(args.GetNumericValue("SurpriseWarDegradeTurns", 3 * 256));
    m_iEachSurpriseWarBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("EachSurpriseWarBonus", 1 * 256));
    m_iNeverSurpriseWarPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("NeverSurpriseWarPenalty", -6 * 256));
    return true;
}

// Linux XP2 RVA 0x2363c10
bool DiplomacyAgendaOpportunist::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID())) {
        const auto* diplomacy = object->EditDiplomacy();
        const int wars = diplomacy->GetNumSurpriseWarsDeclared();
        const int elapsed = static_cast<int>(unsigned(Context().turn) - diplomacy->GetTurnLastSurpriseWarInitiated());
        if (wars <= 0) value = m_iNeverSurpriseWarPenalty;
        else {
            int recent = 0;
            if (m_iSurpriseWarDegradeTurns > 0)
                recent = std::max(0, static_cast<int>(unsigned(m_iRecentSurpriseWarBonus) -
                    elapsed / m_iSurpriseWarDegradeTurns));
            value = static_cast<int>(unsigned(wars) * m_iEachSurpriseWarBonus + recent);
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2363cc0
bool DiplomacyAgendaOpportunist::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2363cd0
bool DiplomacyAgendaOpportunist::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects
