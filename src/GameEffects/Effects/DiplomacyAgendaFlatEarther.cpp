#include "GameEffects/Effects/DiplomacyAgendaFlatEarther.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da5c0
const char* DiplomacyAgendaFlatEarther::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_FLAT_EARTHER"; }

// Linux XP2 RVA 0x23da5d0
void DiplomacyAgendaFlatEarther::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23da5e0
bool DiplomacyAgendaFlatEarther::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 8 * 256));
    m_DiploModForCircumnavigation = GameCore::FixedPoint::AsInt(args.GetNumericValue("DiploModForCircumnavigation", -2 * 256));
    m_DiploModPerSpaceport = GameCore::FixedPoint::AsInt(args.GetNumericValue("DiploModPerSpaceport", -1 * 256));
    m_DiploModPerSpaceProject = GameCore::FixedPoint::AsInt(args.GetNumericValue("DiploModPerSpaceProject", -1 * 256));
    return true;
}

// Linux XP2 RVA 0x23da750
bool DiplomacyAgendaFlatEarther::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        unsigned points = object->HasCircumnavigatedWorld() ? m_DiploModForCircumnavigation : 0;
        const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
        if (const auto* spaceport = districts.Find(GameCore::Utilities::MakeHash("DISTRICT_SPACEPORT"))) {
            const auto& sites = *object->GetDistricts()->sites;
            points += unsigned(m_DiploModPerSpaceport) * sites.GetNumDistrictsOfType(
                object->GetID(), spaceport->GetCollectionIndex(), false, false);
            unsigned projects = 0;
            for (const auto& row : GameCore::Definitions::GetProjectDefinitions()) {
                if (row->IsSpaceRace())
                    projects += object->GetStats()->projects.GetNumProjectsAdvanced(row->GetCollectionIndex());
            }
            points += projects * m_DiploModPerSpaceProject;
            if (!points) points = m_TopRankingDiploMod;
        }
        value = int(points);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23da8b0
bool DiplomacyAgendaFlatEarther::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438920
const char * DiplomacyAgendaFlatEarther::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_FLAT_EARTHER";
}

} // namespace GameEffects::Effects
