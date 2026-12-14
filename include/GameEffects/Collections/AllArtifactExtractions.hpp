#pragma once

#include "c6/modifiers/events/plot_events.hpp"

namespace GameEffects::Collections {

class AllArtifactExtractions : public GameEffects::Collections::SimpleCollection {
public:
    explicit AllArtifactExtractions(c6::modifiers::events::PlotEvents&);
    ~AllArtifactExtractions() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
private:
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;
    c6::modifiers::events::PlotEvents& data_;
    c6::requirements::Unsubscribe m_OnExtraction{};
};

} // namespace GameEffects::Collections
