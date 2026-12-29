#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Rules/Players/Shared/Instance.cpp.h"

namespace GameCore::Rules::Players::Shared {

// Linux XP2 RVA 0x26ae6c0
bool Instance::AreOnSameTeam(PlayerTypes first, PlayerTypes second) {
    const auto& players = Player::Manager::Get();
    const auto* a = players.GetValidPlayer(first);
    const auto* b = players.GetValidPlayer(second);
    if (a && b) {
        if (first == second) return true;
        const auto teamA = a->GetTeam();
        const auto teamB = b->GetTeam();
        if (teamA != TeamTypes::NO_TEAM && teamB != TeamTypes::NO_TEAM && teamA == teamB)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x26ae740
const char* Instance::GetAgendaName(const char* szAgendaModifierID) {
    if (szAgendaModifierID) {
        auto* db = Context::Globals::GetGameplayDatabase();
        Database::QueryPtr traitQuery(
            db->Query("SELECT TraitType FROM TraitModifiers WHERE ModifierID = ?", -1));
        if (traitQuery) {
            traitQuery->BindText(1, szAgendaModifierID, -1);
            while (traitQuery->Step()) {
                const char* trait = traitQuery->GetText(0);
                if (!trait) continue;

                Database::QueryPtr agendaQuery(db->Query(
                    "SELECT AgendaType FROM AgendaTraits WHERE TraitType = ?", -1));
                if (agendaQuery) {
                    agendaQuery->BindText(1, trait, -1);
                    while (agendaQuery->Step()) {
                        const char* agendaType = agendaQuery->GetText(0);
                        if (!agendaType) continue;
                        const auto& agendas = Definitions::GetAgendaDefinitions();
                        const auto* agenda = agendas.Find(Utilities::MakeHash(agendaType));
                        if (agenda) return agenda->GetName();
                    }
                    agendaQuery->Reset();
                }
            }
            traitQuery->Reset();
        }
    }
    return nullptr;
}

} // namespace GameCore::Rules::Players::Shared

namespace GameCore::Rules::Players::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Players::Shared
