#pragma once

#include "GameEffects/Modifiers/DynamicModifier.hpp"

namespace c6::found_city { struct World; }

namespace GameEffects::Collections {

class AllPlotYields final : public SimpleCollection {
public:
    explicit AllPlotYields(c6::found_city::World&);
    ~AllPlotYields() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;

private:
    bool OnInitialize() override;
    c6::found_city::World& world_;
    GameEffects::PlotYields* m_PlotYields = nullptr;
    c6::modifiers::Unsubscribe m_OnPlotYieldsCollectionItemAddedEventHandle{};
};

} // namespace GameEffects::Collections
