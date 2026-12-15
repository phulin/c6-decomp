#include "GameEffects/Collections/AllUnitDeaths.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f190
const char* AllUnitDeaths::GetTypeName() { return "COLLECTION_ALL_UNIT_DEATHS"; }

// Linux XP2 RVA 0x233f1a0
void AllUnitDeaths::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x245afe0
AllUnitDeaths::AllUnitDeaths(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x233f110
// Linux XP2 RVA 0x233f170
AllUnitDeaths::~AllUnitDeaths() {
    if (m_OnCombat) m_OnCombat();
}

// Linux XP2 RVA 0x233f1b0
bool AllUnitDeaths::GetItems(Simulation::Modifiers::Objects& items) {
    const auto* stats = data_.Stats();
    if (!stats) return false;
    for (std::int64_t id = 0; id <= stats->GetNumUnitsKilled(); ++id)
        items.push_back(Simulation::Modifiers::Events::MakeObject(data_.objects, nullptr, id));
    return true;
}

// Linux XP2 RVA 0x233f290
bool AllUnitDeaths::OnInitialize() {
    if (m_OnCombat) m_OnCombat();
    if (!data_.Stats()) return false;
    m_OnCombat = data_.Grants().game.GetSignals().combat_occurred.Subscribe(
        // Linux XP2 RVA 0x23fa730
        [this](const GameCore::Combat::Results& results) {
            using Simulation::RangedOperations::Slot;
            const auto delayed = [&](Slot slot) {
                const auto* unit = results.GetUnit(slot);
                return unit && unit->orders.operations.IsDelayedDeath();
            };
            if (delayed(Slot::attacker) || delayed(Slot::defender))
                AddItem(Simulation::Modifiers::Events::MakeObject(
                    data_.objects, &results, data_.Stats()->GetNumUnitsKilled()));
        });
    return true;
}

} // namespace GameEffects::Collections
