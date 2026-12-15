#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x21a34e0
TacticalAiRecruiter::TacticalAiRecruiter() = default;

// Linux XP2 RVA 0x21a3d10
bool TacticalAiRecruiter::ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) {
    constexpr int explore = 2;
    const bool definitions = Context::Globals::GetContext() && Context::Globals::GetDefinitions();
    std::erase_if(availableUnits, [&](const Unit::Instance* unit) {
        if (unit->GetGreatPerson().IsGreatPerson() && !unit->operations.IsDelayedDeath()) return false;
        if (unit->ai_type < explore || unit->operations.IsDelayedDeath() ||
            !unit->GetLocation().IsValid() || unit->GetActionCharges() > 0) return true;

        const auto* row = definitions ? Definitions::GetUnitDefinitions().At(unit->GetType()) : nullptr;
        if (unit->ai_type == explore) {
            if (!row) throw std::logic_error("explorer recruitment needs a resolved unit definition");
            const auto* yield = row->GetPseudoYieldReference();
            if (yield && int(yield->GetCollectionIndex()) ==
                         Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_EXPLORER")) {
                const int tribe = unit->GetBarbarianTribeIndex();
                if (tribe < 0) return true;
                if (!grants || !grants->barbarians)
                    throw std::logic_error("tribal explorer recruitment needs the barbarian manager");
                return grants->barbarians->GetRampageTarget(tribe) == -1;
            }
        }
        if (Simulation::FormationCommands::GetParkCharges(*unit) > 0) {
            const auto* owner = grants ? grants->game.GetPlayerManager().GetPlayer(unit->GetOwner()) : nullptr;
            if (!owner || !owner->culture_ai)
                throw std::logic_error("park recruitment needs the owner's culture AI");
            return owner->GetCultureAI().GetBestParkSpot() >= 0;
        }
        if (row) return row->m_Spy;
        const auto* type = grants ? unit->GetDefinition(*grants) : nullptr;
        if (!type) throw std::logic_error("tactical recruitment needs a unit definition");
        return Simulation::TeleportOperations::IsSpy(*type);
    });
    return !availableUnits.empty();
}

} // namespace GameCore::AI
