#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Opportunist.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaOpportunist.cpp.h"

// Linux XP2 RVA 0x2363cd0
bool GameEffects::Effects::DiplomacyAgendaOpportunist::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363c10
bool DiplomacyAgendaOpportunist::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        GameCore::Player::Diplomacy & kOtherDiplomacy = object->EditDiplomacy();
        const int iNumSurpriseWarsDeclared = kOtherDiplomacy.GetNumSurpriseWarsDeclared();
        const int iTurnsSinceSurpriseWarDeclared =
            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() -
            kOtherDiplomacy.GetTurnLastSurpriseWarInitiated();
        if (iNumSurpriseWarsDeclared > 0) {
            int iSurpriseWarBonus = 0;
            if (m_iSurpriseWarDegradeTurns > 0) {
                iSurpriseWarBonus = m_iRecentSurpriseWarBonus -
                    iTurnsSinceSurpriseWarDeclared / m_iSurpriseWarDegradeTurns;
                if (iSurpriseWarBonus < 0) iSurpriseWarBonus = 0;
            }
            diploAdjustment = iNumSurpriseWarsDeclared * m_iEachSurpriseWarBonus + iSurpriseWarBonus;
        } else {
            diploAdjustment = m_iNeverSurpriseWarPenalty;
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23639a0
const char * DiplomacyAgendaOpportunist::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_OPPORTUNIST"; }

// Linux XP2 RVA 0x23639b0
void DiplomacyAgendaOpportunist::GetTypeInfo(GameEffects::TypeInfo & info) {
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

// Linux XP2 RVA 0x2363cc0
bool DiplomacyAgendaOpportunist::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2363aa0
bool DiplomacyAgendaOpportunist::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iRecentSurpriseWarBonus = args.GetNumericValue("RecentSurpriseWarBonus", 15).AsInt();
    m_iSurpriseWarDegradeTurns = args.GetNumericValue("SurpriseWarDegradeTurns", 3).AsInt();
    m_iEachSurpriseWarBonus = args.GetNumericValue("EachSurpriseWarBonus", 1).AsInt();
    m_iNeverSurpriseWarPenalty = args.GetNumericValue("NeverSurpriseWarPenalty", -6).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>> autoregDiplomacyAgendaOpportunist;
}
