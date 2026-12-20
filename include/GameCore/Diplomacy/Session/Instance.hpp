#pragma once

#include "Simulation/Diplomacy/StatementOwner.hpp"

#include <list>

namespace GameCore::Diplomacy::Session {

struct Instance {
    Simulation::Diplomacy::Int from, to;
    Simulation::Diplomacy::Id id = Simulation::Diplomacy::MakeID(from, to);
    std::list<Simulation::Diplomacy::StatementOwner> pending{}, queued{}, history{};

    Instance();
    Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient);
    Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id sid);
    Simulation::Diplomacy::Id GetID() const;
    Simulation::Diplomacy::Int GetFromPlayer() const;
    Simulation::Diplomacy::Int GetToPlayer() const;
    void SetID(Simulation::Diplomacy::Id);
    void SetFromPlayer(Simulation::Diplomacy::Int);
    void SetToPlayer(Simulation::Diplomacy::Int);
    const GameCore::Diplomacy::Statement::Instance* GetResponseStatement(Simulation::Diplomacy::Int player) const;
    Simulation::Diplomacy::Id GetStatementCount(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    Simulation::Diplomacy::Id GetPendingStatementCount(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    Simulation::Diplomacy::Id GetQueuedStatementCount(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    bool HasQueuedStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    bool AddStatement(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::Fields* fields, GameCore::Diplomacy::Manager&);
    bool AddResponse(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id reply, const Simulation::Diplomacy::Fields* fields, GameCore::Diplomacy::Manager&);
    bool AddCommand(Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields* fields, GameCore::Diplomacy::Manager&);
    bool Close(Simulation::Diplomacy::Int actor, GameCore::Diplomacy::Manager&);
    void Process(Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields&);
    bool Add(Simulation::Diplomacy::StatementOwner statement, GameCore::Diplomacy::Manager& manager);
    [[nodiscard]] bool HasPendingStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    [[nodiscard]] Simulation::Diplomacy::StatementOwner RemoveNextPendingStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int direction);
    void RemoveMatchingPendingStatement(const GameCore::Diplomacy::Statement::Instance& statement);
    void Validate(const GameCore::Diplomacy::Manager& manager);
    [[nodiscard]] bool HasQueuedStatements() const;
    void AddToQueue(Simulation::Diplomacy::StatementOwner statement);
    void Process(Simulation::Diplomacy::StatementOwner statement, GameCore::Diplomacy::Manager& manager);
    bool ProcessQueue(GameCore::Diplomacy::Manager& manager);

public:
    // XP2 declaration 0x2916d70
    ~Instance();
};

} // namespace GameCore::Diplomacy::Session
