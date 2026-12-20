#pragma once

#include "GameCore/Messages/BaseMessage.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Player/Operations/Manager.hpp"

#include <array>
#include <iosfwd>
#include <string_view>

namespace GameCore::Cache::Player { struct Instance; }

namespace Simulation::PlayerOperations {

void WriteOperation(std::ostream&, Operation);
Operation ReadOperation(std::istream&);
void WriteMode(std::ostream&, Id);
Id ReadMode(std::istream&);
void WriteRequest(std::ostream&, const GameCore::Player::Operations::Request&);
void ReadRequest(std::istream&, GameCore::Player::Operations::Request&);

}

namespace GameCore::Messages {

struct PlayerOperation : BaseMessage {
    static constexpr Simulation::PlayerOperations::Hash type = 0xc45de12f;
    Simulation::PlayerOperations::Id owner = -1;
    GameCore::Player::Operations::Request request{};

    PlayerOperation();
    ~PlayerOperation() override;
    PlayerOperation(Simulation::PlayerOperations::Id, const GameCore::Player::Operations::Request&);
    void Init(Simulation::PlayerOperations::Id, const GameCore::Player::Operations::Request&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    [[nodiscard]] bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(const Simulation::PlayerOperations::Manager&) const;

public:
    // XP2 declaration 0x2d26de0
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace GameCore::Cache::Player {

struct Manager {
    std::span<const Instance* const> players;
    std::function<void(const GameCore::Messages::PlayerOperation&)> broadcast;
    [[nodiscard]] const Instance* GetPlayer(Simulation::PlayerOperations::Id) const;

public:
    // XP2 declaration 0x2715c90
    const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2715d10
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2717a60
    const GameCore::Cache::Player::IDList & GetAliveIDs() const;
    // XP2 declaration 0x2722890
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x27228a0
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x27228b0
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27228e0
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2763c20
    ~Manager();
    // XP2 declaration 0x278a3d0
    const GameCore::Cache::Player::List & GetWasEverAlive() const;
    // XP2 declaration 0x278a430
    const GameCore::Cache::Player::List & GetAlive() const;
    // XP2 declaration 0x279b5c0
    const GameCore::PlayerTypes * GetPlayerToID() const;
    // XP2 declaration 0x27a3090
    const GameCore::Cache::Player::IDList & GetWasEverAliveIDs() const;
    // XP2 declaration 0x27a6480
    const GameCore::Cache::Player::List & GetAliveMajors() const;
    // XP2 declaration 0x27a6490
    const GameCore::Cache::Player::IDList & GetAliveMajorIDs() const;
    // XP2 declaration 0x27a64a0
    const GameCore::Cache::Player::List & GetWasEverAliveMajors() const;
    // XP2 declaration 0x27a64b0
    const GameCore::Cache::Player::IDList & GetWasEverAliveMajorIDs() const;
    // XP2 declaration 0x27a64c0
    const GameCore::Cache::Player::List & GetAliveMinors() const;
    // XP2 declaration 0x27a64d0
    const GameCore::Cache::Player::IDList & GetAliveMinorIDs() const;
    // XP2 declaration 0x27a64e0
    const GameCore::Cache::Player::List & GetAliveBarbarians() const;
    // XP2 declaration 0x27a64f0
    const GameCore::Cache::Player::IDList & GetAliveBarbarianIDs() const;
    // XP2 declaration 0x27a6560
    int GetWasEverAliveCount() const;
    // XP2 declaration 0x27a6570
    int GetAliveMajorsCount() const;
    // XP2 declaration 0x27a6580
    int GetWasEverAliveMajorsCount() const;
    // XP2 declaration 0x27a6590
    int GetAliveMinorsCount() const;
    // XP2 declaration 0x27a65a0
    int GetAliveBarbariansCount() const;
    // XP2 declaration 0x27d3390
    bool IsInitialized() const;
    // XP2 declaration 0x27e36e0
    Manager(std::span<const Instance* const> slots = {},
            std::function<void(const GameCore::Messages::PlayerOperation&)> send = {},
            std::span<const int> playerToIndex = {});
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    // XP2 declaration 0x27e3910
    void ClearLists();
    // XP2 declaration 0x27e39b0
    void Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects);
    // XP2 declaration 0x27e3b10
    GameCore::Cache::Player::Instance * AllocateInstance(GameCore::PlayerTypes eID);
    // XP2 declaration 0x27e3cd0
    void InitializeLists();
    // XP2 declaration 0x27e3ce0
    void Uninitialize();
    // XP2 declaration 0x27e3d80
    void DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Cache::Player::Instance * pkInstance);
    // XP2 declaration 0x27e3e30
    void Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e3f00
    void UpdateLists();
    // XP2 declaration 0x27e4100
    void Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e4120
    void Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e41e0
    bool IsAlive(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4220
    bool IsBarbarian(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4260
    bool IsMajor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e42a0
    bool IsMinor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e42e0
    static GameCore::Cache::Player::Manager & GetInstance();
    // XP2 declaration 0x27e44f0
    GameCore::Cache::Player::Instance * EditValidPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f5e50
    const int * GetPlayerToIndex() const;
private:
    std::array<int, 65> to_index;
    bool initialized = false;
    Manager* previous = nullptr;
};

} // namespace GameCore::Cache::Player

namespace Simulation::PlayerOperations {

// The player argument is the bound manager's player, including at validation.
// Submission consults the cache separately from the live manager's gate.
[[nodiscard]] bool CanStartPlayerOperation(const Manager&, Operation, const Parameters&,
                                           bool visible_only, Parameters* results = nullptr);
void RequestPlayerOperation(const GameCore::Cache::Player::Manager&, const Manager&, Operation, const Parameters&);

} // namespace Simulation::PlayerOperations
