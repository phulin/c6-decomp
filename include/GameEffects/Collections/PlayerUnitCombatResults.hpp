#pragma once

#include "c6/modifiers/events/plot_events.hpp"
#include "c6/ranged_operations/combat_results.hpp"

namespace GameEffects::Collections {

class PlayerUnitCombatResults final : public GameEffects::Collections::SimpleCollection {
public:
    explicit PlayerUnitCombatResults(c6::modifiers::events::PlotEvents&);
    PlayerUnitCombatResults(const PlayerUnitCombatResults&) = delete;
    PlayerUnitCombatResults& operator=(const PlayerUnitCombatResults&) = delete;
    ~PlayerUnitCombatResults() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool IsStreamingCollection() const override;
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCombatOccurred(const c6::ranged_operations::Results&);
    c6::modifiers::events::PlotEvents& data_;
    c6::modifiers::Id m_OwningPlayer{};
    c6::requirements::Unsubscribe m_OnCombatOccurredEventHandle{};
};

} // namespace GameEffects::Collections
