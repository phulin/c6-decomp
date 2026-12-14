#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

#include <string>
#include <vector>

namespace c6::civics_commands {

using messages::Hash;
using messages::Id;

enum class Command : Id {
    enact_policy = 0, change_government = 1, clear_policy_slot = 2, multi_policy_change = 3
};

struct SlotValuePair {
    Hash policy;
    Id slot;
    SlotValuePair(Hash, Id);
    bool operator==(const SlotValuePair&) const = default;

};

struct Player {
    const policies::Context& context;
    policies::PlayerPolicies& state;
    policies::Observer signal{};
    civics::Observer report{};
    // Bound to this player. Begin and end reporting block 0xd559f80d.
    std::function<void(Hash, bool begin)> block{};
};

struct World {
    Processor& turns;
    TurnEffects& effects;
    std::array<Player*, 64> players{};
    Player& Get(Id) const;
};

void WriteCommand(std::ostream&, Command);
void ReadCommand(std::istream&, Command&);

struct Message {
    static constexpr Hash type = 0xe57882af;
    Id player = -1;
    Command command = Command(-1);
    Id first = -1, second = -1;
    std::vector<Id> clear;
    std::vector<SlotValuePair> assign;

    Message();
    Message(Id player, Command, Id first, Id second);
    Message(Id player, Command, const std::vector<Id>&, const std::vector<SlotValuePair>&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<Message> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(const World&) const;

public:
    // XP2 declaration 0x203baa0
    // XP2 declaration 0x2d220f0
    void Destruct();
    // XP2 declaration 0x2d21f50
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

// Requests consult the cached active flag. All gameplay queries and dispatch
// consult the live player. The broadcast callback must consume or copy the message.
struct Cache {
    const World& world;
    CachedTurn turn;
    std::function<void(const Message&)> broadcast;

    bool RequestEnactPolicy(Hash, Id slot) const;
    bool RequestPolicyChanges(const std::vector<Id>&, const std::vector<SlotValuePair>&) const;
    bool RequestClearSlot(Id slot) const;
    bool RequestChangeGovernment(Hash) const;

    bool IsPolicyObsolete(Hash) const;
    bool CanSlotPolicy(Hash, Id slot) const;
    Id GetAnarchyTurns(Id government) const;
    Id GetAnarchyEndTurn() const;
    bool CanChangeGovernment(Hash) const;
    bool CanChangeGovernmentAtAll() const;
    bool CanProgress(Id civic) const;
    bool CivicCompletedThisTurn() const;
    Id GetCivicCompletedThisTurn() const;
    bool CivicUnlocksGovernment(Id civic) const;
    bool PolicyChangeMade() const;
    bool GovernmentChangeMade() const;
    Id GetCostToUnlockPolicies() const;
    bool GovernmentChangeConsidered() const;
    void SetGovernmentChangeConsidered(bool);
};

void Bind(messages::Manager&, const World&);

} // namespace c6::civics_commands
