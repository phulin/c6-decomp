#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameCore/Combat/Results.hpp"

namespace GameEffects::Collections {

class CombatResults : public GameEffects::Collections::SimpleCollection {
public:
    explicit CombatResults(Simulation::Modifiers::Events::PlotEvents&);
    ~CombatResults() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool IsStreamingCollection() const override;
    void OnCombatOccurred(const GameCore::Combat::Results&);
private:
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    Simulation::Modifiers::Events::PlotEvents& data_;
    Simulation::Requirements::Unsubscribe m_OnCombatOccurredEventHandle{};
};

} // namespace GameEffects::Collections
