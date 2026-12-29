#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Zealot.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
    if (object->IsMajor() && GetOwner()->GetCities().GetCount() > 0) {
        const auto founded = GetOwner()->GetReligion().GetReligionTypeCreated();
        if (int(founded) > 0) {
            const auto majority = object->GetReligion().GetReligionInMajorityOfCities();
            value = founded == majority ? m_TopRankingDiploMod : m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>> autoregDiplomacyAgendaZealot;
}
