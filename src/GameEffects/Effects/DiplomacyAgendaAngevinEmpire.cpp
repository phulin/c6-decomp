#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaAngevinEmpire.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaAngevinEmpire.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>> autoregDiplomacyAgendaAngevinEmpire;
}
