#pragma once

#include "Simulation/Diplomacy/AiStateInformation.hpp"
#include "Simulation/Diplomacy/Fields.hpp"
#include "XP2/Types.hpp"

#include <vector>

namespace Simulation::Diplomacy { struct ActionValue; }

namespace GameCore::Diplomacy::Action {

struct Instance {
    Simulation::Diplomacy::Id type, subtype = UINT32_MAX;
    Simulation::Diplomacy::Int from, to;
    Simulation::Diplomacy::Id flags = 0;
    Simulation::Diplomacy::Int ai_state = -1;
    Simulation::Diplomacy::Id reason = UINT32_MAX, ai_auxiliary = UINT32_MAX;

    // XP2 declaration 0x290e1b0
    // XP2 declaration 0x290e1c0
    virtual ~Instance();
    [[nodiscard]] virtual Simulation::Diplomacy::ActionValue Snapshot() const = 0;
    Instance();
    explicit Instance(Simulation::Diplomacy::Id type);
    Instance(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Id subtype);
    Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Id sub = UINT32_MAX, Simulation::Diplomacy::Id options = 0);
    void Process() const;
    bool TestProcess(std::vector<Simulation::Diplomacy::Id>*) const;
    Simulation::Diplomacy::Id GetType() const;
    Simulation::Diplomacy::Id GetSubType() const;
    Simulation::Diplomacy::Int GetFromPlayer() const;
    Simulation::Diplomacy::Int GetToPlayer() const;
    Simulation::Diplomacy::Id GetFlags() const;
    Simulation::Diplomacy::AiStateInformation GetAiState() const;
    void SetAiState(const Simulation::Diplomacy::AiStateInformation&);
    void SetSubType(Simulation::Diplomacy::Id);
    void SetFromPlayer(Simulation::Diplomacy::Int);
    void SetToPlayer(Simulation::Diplomacy::Int);
    void SetFlags(Simulation::Diplomacy::Id);
    bool operator==(const Instance&) const = default;

    virtual void ToVariants(::Data::TypedVariantMap&) const;
    virtual void FromVariants(const ::Data::TypedVariantMap&);
    void ToVariants(Simulation::Diplomacy::ActionFields&) const;
    void FromVariants(const Simulation::Diplomacy::ActionFields&);
};

} // namespace GameCore::Diplomacy::Action
