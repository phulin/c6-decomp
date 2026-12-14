#pragma once

#include "c6/modifiers/events/plot_events.hpp"

namespace GameEffects::Requirements {

class CombatOtherPlayerIsHuman : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit CombatOtherPlayerIsHuman(c6::modifiers::events::PlotEvents&);
    ~CombatOtherPlayerIsHuman() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::modifiers::events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
