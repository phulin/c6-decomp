#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaShortLifeGlory.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaShortLifeGlory.cpp.h"

#include <algorithm>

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

// Linux XP2 RVA 0x23ac550
bool DiplomacyAgendaShortLifeGlory::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const GameCore::Player::Diplomacy & kOtherDiplomacy = object->GetDiplomacy();
        const bool bAtWarWithMajor = kOtherDiplomacy.IsAtWarWithAnyMajorCiv();
        if (bAtWarWithMajor) {
            diploAdjustment = m_iMajorWarBonus;
            const int iWarsDeclared = kOtherDiplomacy.GetNumWarsDeclared();
            diploAdjustment += std::min(iWarsDeclared, m_iMaxWarDeclaredBonus);
        } else {
            diploAdjustment = m_iNotAtWarPenalty;
            const int iTurnEnteredWar =
                std::max(kOtherDiplomacy.GetTurnLastWarInitiated(), kOtherDiplomacy.GetTurnLastWarReceived());
            const int iTurnsSinceEnteredWar =
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - iTurnEnteredWar;
            if (m_iSinceWarPenaltyTurns > 0)
                diploAdjustment -= iTurnsSinceEnteredWar / m_iSinceWarPenaltyTurns;
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23ac620
bool DiplomacyAgendaShortLifeGlory::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23ac390
bool DiplomacyAgendaShortLifeGlory::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iMajorWarBonus = args.GetNumericValue("MajorWarBonus", 5).AsInt();
    m_iEachWarDeclaredBonus = args.GetNumericValue("EachWarDeclaredBonus", 1).AsInt();
    m_iMaxWarDeclaredBonus = args.GetNumericValue("MaxWarDeclaredBonus", 5).AsInt();
    m_iNotAtWarPenalty = args.GetNumericValue("NotAtWarPenalty", -3).AsInt();
    m_iSinceWarPenaltyTurns = args.GetNumericValue("SinceWarPenaltyTurns", 20).AsInt();
    return true;
}


// Linux XP2 RVA 0x23ac640
void DiplomacyAgendaShortLifeGlory::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_iMajorWarBonus << m_iEachWarDeclaredBonus << m_iMaxWarDeclaredBonus << m_iNotAtWarPenalty << m_iSinceWarPenaltyTurns;
    str.NameArgument(str.GetArgumentCount() - 4, "MajorWarBonus");
    str.NameArgument(str.GetArgumentCount() - 3, "EachWarDeclaredBonus");
    str.NameArgument(str.GetArgumentCount() - 2, "MaxWarDeclaredBonus");
    str.NameArgument(str.GetArgumentCount() - 1, "NotAtWarPenalty");
    str.NameArgument(str.GetArgumentCount(), "SinceWarPenaltyTurns");
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaShortLifeGlory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>> autoregDiplomacyAgendaShortLifeGlory;
}
