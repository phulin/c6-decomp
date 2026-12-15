#pragma once

#include "GameCore/Messages/BaseMessage.hpp"

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

#include <string>
#include <vector>

namespace Simulation::CivicsCommands {

using Messages::Hash;
using Messages::Id;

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
    const Policies::Context& context;
    Policies::PlayerPolicies& state;
    Policies::Observer signal{};
    Simulation::Civics::Observer report{};
    // Bound to this player. Begin and end reporting block 0xd559f80d.
    std::function<void(Hash, bool begin)> block{};
};

struct World {
    GameCore::Phase::Processor& turns;
    TurnEffects& effects;
    std::array<Player*, 64> players{};
    Player& Get(Id) const;
};

void WriteCommand(std::ostream&, Command);
void ReadCommand(std::istream&, Command&);

}

namespace GameCore::Messages {

struct CivicsCommand : BaseMessage {
    enum CivicsCommandType {
        ENACT_POLICY, CHANGE_GOVERNMENT, CLEAR_POLICY_SLOT, MULTI_POLICY_CHANGE
    };

    static constexpr Simulation::CivicsCommands::Hash type = 0xe57882af;
    Simulation::CivicsCommands::Id player = -1;
    Simulation::CivicsCommands::Command command = Simulation::CivicsCommands::Command(-1);
    Simulation::CivicsCommands::Id first = -1, second = -1;
    std::vector<Simulation::CivicsCommands::Id> clear;
    std::vector<Simulation::CivicsCommands::SlotValuePair> assign;

    CivicsCommand();
    CivicsCommand(Simulation::CivicsCommands::Id player, Simulation::CivicsCommands::Command, Simulation::CivicsCommands::Id first, Simulation::CivicsCommands::Id second);
    CivicsCommand(Simulation::CivicsCommands::Id player, Simulation::CivicsCommands::Command, const std::vector<Simulation::CivicsCommands::Id>&, const std::vector<Simulation::CivicsCommands::SlotValuePair>&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(const Simulation::CivicsCommands::World&) const;

public:
    ~CivicsCommand() override;
    // XP2 declaration 0x2d21f50
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation::CivicsCommands {

// Requests consult the cached active flag. All gameplay queries and dispatch
// consult the live player. The broadcast callback must consume or copy the message.
struct Cache {
    const World& world;
    GameCore::Cache::Player::Instance turn;
    std::function<void(const GameCore::Messages::CivicsCommand&)> broadcast;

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

void Bind(Messages::Manager&, const World&);

} // namespace Simulation::CivicsCommands
