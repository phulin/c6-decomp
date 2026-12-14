#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Collections {

class AllUnitDeaths : public GameEffects::Collections::SimpleCollection {
public:
    explicit AllUnitDeaths(Simulation::Modifiers::Events::PlotEvents&);
    ~AllUnitDeaths() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
private:
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    Simulation::Modifiers::Events::PlotEvents& data_;
    Simulation::Requirements::Unsubscribe m_OnCombat{};
};

} // namespace GameEffects::Collections
