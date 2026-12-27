#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaFlatEarther.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetProjectDefinitions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaFlatEarther.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da5c0
const char * DiplomacyAgendaFlatEarther::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_FLAT_EARTHER"; }

// Linux XP2 RVA 0x23da5d0
void DiplomacyAgendaFlatEarther::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23da750
bool DiplomacyAgendaFlatEarther::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const bool bHasCircumnavigated = object->HasCircumnavigatedWorld();
        diploAdjustment = bHasCircumnavigated ? m_DiploModForCircumnavigation : 0;

        const auto * pkSpaceport = GameCore::Definitions::GetDistrictDefinitions().Find(
            GameCore::Utilities::MakeHash("DISTRICT_SPACEPORT"));
        if (pkSpaceport) {
            const auto & kDistricts = object->GetDistricts();
            const int iNumSpaceports = kDistricts.GetNumDistrictsOfType(
                static_cast<GameCore::DistrictTypes>(pkSpaceport->GetCollectionIndex()), false, false);
            diploAdjustment += iNumSpaceports * m_DiploModPerSpaceport;

            int iSpaceRaceProjects = 0;
            for (const auto & project : GameCore::Definitions::GetProjectDefinitions()) {
                if (project->IsSpaceRace()) {
                    iSpaceRaceProjects += object->GetStats().GetNumProjectsAdvanced(
                        static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex()));
                }
            }
            diploAdjustment += iSpaceRaceProjects * m_DiploModPerSpaceProject;
            if (!diploAdjustment) diploAdjustment = m_TopRankingDiploMod;
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23da8b0
bool DiplomacyAgendaFlatEarther::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438920
const char * DiplomacyAgendaFlatEarther::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_FLAT_EARTHER";
}

// Linux XP2 RVA 0x23da5e0
bool DiplomacyAgendaFlatEarther::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_DiploModForCircumnavigation = args.GetNumericValue("DiploModForCircumnavigation", -2).AsInt();
    m_DiploModPerSpaceport = args.GetNumericValue("DiploModPerSpaceport", -1).AsInt();
    m_DiploModPerSpaceProject = args.GetNumericValue("DiploModPerSpaceProject", -1).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaFlatEarther.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>> autoregDiplomacyAgendaFlatEarther;
}
