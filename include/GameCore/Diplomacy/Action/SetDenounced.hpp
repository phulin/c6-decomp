#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace Simulation::Diplomacy { struct ProposalEffects; }
namespace GameCore::Diplomacy { struct Manager; }

namespace GameCore::Diplomacy::Action {

struct SetDenounced : Instance {
    bool m_bState = false;
    ~SetDenounced() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    explicit SetDenounced(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static bool IsValid(const Simulation::Diplomacy::ActionValue&, const Simulation::Diplomacy::ProposalEffects&);
    static void Process(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x290f010
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290f040
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

} // namespace GameCore::Diplomacy::Action
