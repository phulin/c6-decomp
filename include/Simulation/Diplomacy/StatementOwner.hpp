#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

#include <memory>

namespace Simulation::Diplomacy {

// Session copies need independent payloads, including when a FirstMeeting
// carries a Greeting key. Copy the actual object without repeating key lookup.
class StatementOwner {
    using Statement = GameCore::Diplomacy::Statement::Instance;
    std::unique_ptr<Statement> value;
public:
    StatementOwner() = default;
    StatementOwner(std::unique_ptr<Statement>);
    StatementOwner(const Statement&);
    StatementOwner(const StatementOwner&);
    StatementOwner(StatementOwner&&) noexcept = default;
    StatementOwner& operator=(const StatementOwner&);
    StatementOwner& operator=(StatementOwner&&) noexcept = default;
    explicit operator bool() const;
    Statement& operator*();
    const Statement& operator*() const;
    Statement* operator->();
    const Statement* operator->() const;
};

} // namespace Simulation::Diplomacy
