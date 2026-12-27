#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameEffects/Effects/DiplomacyAgendaTurtler.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaTurtler.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dbff0
const char * DiplomacyAgendaTurtler::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_TURTLER"; }

// Linux XP2 RVA 0x23dc000
void DiplomacyAgendaTurtler::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dc160
bool DiplomacyAgendaTurtler::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438a40
const char * DiplomacyAgendaTurtler::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TURTLER";
}

// Linux XP2 RVA 0x23dc010
bool DiplomacyAgendaTurtler::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 4).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -6).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dc0e0
bool DiplomacyAgendaTurtler::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->IsMajor() && GetOwner()->GetCities().GetCount()) {
        if (object->GetCities().GetNumOriginalCapitalsCaptured() > 0) {
            value = m_BottomRankingDiploMod;
        } else {
            value = m_TopRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaTurtler.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>> autoregDiplomacyAgendaTurtler;
}
