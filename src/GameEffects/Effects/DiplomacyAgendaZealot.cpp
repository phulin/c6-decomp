#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/DiplomacyAgendaZealot.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaZealot.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365a30
const char * DiplomacyAgendaZealot::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ZEALOT"; }

// Linux XP2 RVA 0x2365a40
void DiplomacyAgendaZealot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2365bd0
bool DiplomacyAgendaZealot::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2434010
const char * DiplomacyAgendaZealot::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ZEALOT";
}

// Linux XP2 RVA 0x2365a50
bool DiplomacyAgendaZealot::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 6).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -6).AsInt();
    return true;
}

// Linux XP2 RVA 0x2365b20
bool DiplomacyAgendaZealot::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->IsMajor() && GetOwner()->GetCities().GetCount()) {
        const auto founded = GetOwner()->GetReligion().GetReligionTypeCreated();
        if (int(founded) > 0) {
            const auto majority = object->GetReligion().GetReligionInMajorityOfCities();
            value = founded == majority ? m_TopRankingDiploMod : m_BottomRankingDiploMod;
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
#include "GameEffects/Effects/DiplomacyAgendaZealot.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>> autoregDiplomacyAgendaZealot;
}
