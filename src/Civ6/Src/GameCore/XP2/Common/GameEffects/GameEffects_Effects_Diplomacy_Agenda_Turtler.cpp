#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Turtler.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
    if (object->IsMajor() && GetOwner()->GetCities().GetCount() > 0) {
        if (object->GetCities().GetNumOriginalCapitalsCaptured() > 0) {
            value = m_BottomRankingDiploMod;
        } else {
            value = m_TopRankingDiploMod;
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
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>> autoregDiplomacyAgendaTurtler;
}
