#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <memory>

namespace GameCore::Rules::Players::Shared {

// XP2 pending 0x26ae6b0
void Instance::Construct() {
    /* XP2 assembly
    0x26ae6b0: ret
    */
    ::xp2::unimplemented(0x26ae6b0);
}

// Linux XP2 RVA 0x26ae740
const char* Instance::GetAgendaName(const char* szAgendaModifierID) {
    if (!szAgendaModifierID || !Context::Globals::GetContext()) return nullptr;
    auto* db = Context::Globals::GetGameplayDatabase();
    if (!db) return nullptr;
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    Query traitQuery(db->Query("SELECT TraitType FROM TraitModifiers WHERE ModifierID = ?", -1));
    if (!traitQuery) return nullptr;
    traitQuery->Bind(1, szAgendaModifierID, false);
    while (traitQuery->Step()) {
        const char* trait = traitQuery->GetText(0);
        if (!trait) continue;
        Query agendaQuery(db->Query("SELECT AgendaType FROM AgendaTraits WHERE TraitType = ?", -1));
        if (!agendaQuery) continue;
        agendaQuery->Bind(1, trait, false);
        while (agendaQuery->Step()) {
            const char* agendaType = agendaQuery->GetText(0);
            if (!agendaType || !Context::Globals::GetDefinitions()) continue;
            if (const auto* agenda = Definitions::GetAgendaDefinitions().Find(Utilities::MakeHash(agendaType)))
                return agenda->GetName();
        }
    }
    return nullptr;
}

} // namespace GameCore::Rules::Players::Shared
