#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace GameCore::Diplomacy::Action {

struct SetAllied : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xcae88246;
    bool m_bState = false;

    explicit SetAllied(Types::Type);
    ~SetAllied() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);

    // XP2 declaration 0x290e920
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290e950
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

} // namespace GameCore::Diplomacy::Action
