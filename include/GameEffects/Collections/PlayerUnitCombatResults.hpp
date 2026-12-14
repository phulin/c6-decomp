#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameCore/Combat/Results.hpp"

namespace GameEffects::Collections {

class PlayerUnitCombatResults final : public GameEffects::Collections::SimpleCollection {
public:
    explicit PlayerUnitCombatResults(Simulation::Modifiers::Events::PlotEvents&);
    PlayerUnitCombatResults(const PlayerUnitCombatResults&) = delete;
    PlayerUnitCombatResults& operator=(const PlayerUnitCombatResults&) = delete;
    ~PlayerUnitCombatResults() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool IsStreamingCollection() const override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCombatOccurred(const GameCore::Combat::Results&);
    Simulation::Modifiers::Events::PlotEvents& data_;
    Simulation::Modifiers::Id m_OwningPlayer{};
    Simulation::Requirements::Unsubscribe m_OnCombatOccurredEventHandle{};
};

} // namespace GameEffects::Collections
