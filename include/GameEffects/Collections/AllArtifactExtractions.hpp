#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Collections {

class AllArtifactExtractions : public GameEffects::Collections::SimpleCollection {
public:
    explicit AllArtifactExtractions(Simulation::Modifiers::Events::PlotEvents&);
    ~AllArtifactExtractions() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
private:
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    Simulation::Modifiers::Events::PlotEvents& data_;
    Simulation::Requirements::Unsubscribe m_OnExtraction{};
};

} // namespace GameEffects::Collections
