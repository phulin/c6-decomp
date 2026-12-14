#pragma once

#include "GameEffects/Modifiers/DynamicModifier.hpp"

namespace GameCore::City { struct Placement; }

namespace GameEffects::Collections {

class AllPlotYields final : public SimpleCollection {
public:
    explicit AllPlotYields(GameCore::City::Placement&);
    ~AllPlotYields() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;

private:
    bool OnInitialize() override;
    GameCore::City::Placement& world_;
    GameEffects::PlotYields* m_PlotYields = nullptr;
    Simulation::Modifiers::Unsubscribe m_OnPlotYieldsCollectionItemAddedEventHandle{};
};

} // namespace GameEffects::Collections
