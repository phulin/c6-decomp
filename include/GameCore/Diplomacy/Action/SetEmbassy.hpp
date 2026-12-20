#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace GameCore::Diplomacy::Action {

struct SetEmbassy : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xe7bac8f1;
    bool m_bState = false;

    explicit SetEmbassy(Types::Type);
    ~SetEmbassy() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);

    // XP2 declaration 0x290f3d0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290f400
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

} // namespace GameCore::Diplomacy::Action
