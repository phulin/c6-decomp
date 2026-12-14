#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameCore/Combat/Results.hpp"

namespace GameEffects::Collections {

class CombatResults : public GameEffects::Collections::SimpleCollection {
public:
    explicit CombatResults(c6::modifiers::events::PlotEvents&);
    ~CombatResults() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool IsStreamingCollection() const override;
    void OnCombatOccurred(const c6::ranged_operations::Results&);
private:
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;
    c6::modifiers::events::PlotEvents& data_;
    c6::requirements::Unsubscribe m_OnCombatOccurredEventHandle{};
};

} // namespace GameEffects::Collections
