#pragma once

#include "c6/player_operations/player_operations.hpp"

#include <iosfwd>
#include <string_view>

namespace c6 { struct CachedTurn; }

namespace c6::player_operations {

void WriteOperation(std::ostream&, Operation);
Operation ReadOperation(std::istream&);
void WriteMode(std::ostream&, Id);
Id ReadMode(std::istream&);
void WriteRequest(std::ostream&, const Request&);
void ReadRequest(std::istream&, Request&);

struct Message {
    static constexpr Hash type = 0xc45de12f;
    std::string_view name;
    Id owner = -1;
    Request request{};

    Message();
    Message(Id, const Request&);
    void Init(Id, const Request&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<Message> CreateMessage();
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(const Manager&) const;

};

struct Cache {
    std::span<const CachedTurn* const> players;
    std::function<void(const Message&)> broadcast;
    [[nodiscard]] const CachedTurn* GetPlayer(Id) const;

};

// The player argument is the bound manager's player, including at validation.
// Submission consults the cache separately from the live manager's gate.
[[nodiscard]] bool CanStartPlayerOperation(const Manager&, Operation, const Parameters&,
                                           bool visible_only, Parameters* results = nullptr);
void RequestPlayerOperation(const Cache&, const Manager&, Operation, const Parameters&);

} // namespace c6::player_operations
