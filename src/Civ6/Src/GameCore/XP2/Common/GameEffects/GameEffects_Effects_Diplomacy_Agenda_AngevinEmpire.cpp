#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Agenda_AngevinEmpire.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaAngevinEmpire.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9e10
const char * DiplomacyAgendaAngevinEmpire::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ANGEVIN_EMPIRE"; }

// Linux XP2 RVA 0x23d9e20
void DiplomacyAgendaAngevinEmpire::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23da260
bool DiplomacyAgendaAngevinEmpire::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24388c0
const char * DiplomacyAgendaAngevinEmpire::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ANGEVIN_EMPIRE";
}

// Linux XP2 RVA 0x23d9e30
bool DiplomacyAgendaAngevinEmpire::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_HighPopulationThreshold = args.GetNumericValue("HighPopulationThreshold", 110).AsInt() * 0.01f;
    m_LowPopulationThreshold = args.GetNumericValue("LowPopulationThreshold", 70).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d9fc0
bool DiplomacyAgendaAngevinEmpire::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor() && GetOwner()->GetCities().GetCount()) {
        const int iRange = GameCore::Context::Globals::GetParameters()->DIPLOMACY_ADJACENT_EMPIRE_RANGE();
        const int iNumCitiesNearUs =
            GameCore::Context::Globals::GetParameters()->DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED();
        const int iOurAveragePop =
            GetOwner()->GetStats().GetPopulation() / GetOwner()->GetCities().GetCount();

        int iNumCitiesNearOpponent = 0;
        int iTotalNearbyPopulation = 0;
        for (const GameCore::City::Instance & kEnemyCity : object->GetCities()) {
            int iNumNearbyCitiesFound = 0;
            for (const GameCore::City::Instance & kCity : GetOwner()->GetCities()) {
                const int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                    kCity.GetLocation(), kEnemyCity.GetLocation());
                if (iDistance <= iRange) ++iNumNearbyCitiesFound;
            }
            if (iNumNearbyCitiesFound >= iNumCitiesNearUs) {
                ++iNumCitiesNearOpponent;
                iTotalNearbyPopulation += kEnemyCity.GetPopulation();
            }
        }

        if (iNumCitiesNearOpponent > 0) {
            const int iTheirNearbyAveragePop = iTotalNearbyPopulation / iNumCitiesNearOpponent;
            const float fRatio = float(iTheirNearbyAveragePop) / float(iOurAveragePop);
            if (fRatio > m_HighPopulationThreshold) diploAdjustment = m_TopRankingDiploMod;
            else if (fRatio < m_LowPopulationThreshold) diploAdjustment = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>> autoregDiplomacyAgendaAngevinEmpire;
}
