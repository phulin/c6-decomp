#pragma once

#include "c6/player_operations.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerOperation
public:
    // XP2 declaration 0x203b5f0
    // XP2 declaration 0x2d26f10
    virtual ~Message();  // virtual slot 0
protected:
    // XP2 declaration 0x2d26de0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

struct Cache {
    std::span<const CachedTurn* const> players;
    std::function<void(const Message&)> broadcast;
    [[nodiscard]] const CachedTurn* GetPlayer(Id) const;

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Manager
public:
    // XP2 declaration 0x2763c20
    ~Cache();
    // XP2 declaration 0x27e36e0
    Cache();
    // XP2 declaration 0x27e39b0
    void Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects);
    // XP2 declaration 0x27e3ce0
    void Uninitialize();
    // XP2 declaration 0x27d3390
    bool IsInitialized() const;
    // XP2 declaration 0x27e3e30
    void Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e4100
    void Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e4120
    void Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e3cd0
    void InitializeLists();
    // XP2 declaration 0x2715d10
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e41e0
    bool IsAlive(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4220
    bool IsBarbarian(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4260
    bool IsMajor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e42a0
    bool IsMinor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722890
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x27228a0
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x27228b0
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27228e0
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2715c90
    const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e44f0
    GameCore::Cache::Player::Instance * EditValidPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x278a430
    const GameCore::Cache::Player::List & GetAlive() const;
    // XP2 declaration 0x2717a60
    const GameCore::Cache::Player::IDList & GetAliveIDs() const;
    // XP2 declaration 0x278a3d0
    const GameCore::Cache::Player::List & GetWasEverAlive() const;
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
    // XP2 declaration 0x27a6570
    int GetAliveMajorsCount() const;
    // XP2 declaration 0x27a6590
    int GetAliveMinorsCount() const;
    // XP2 declaration 0x27a65a0
    int GetAliveBarbariansCount() const;
    // XP2 declaration 0x27a6580
    int GetWasEverAliveMajorsCount() const;
    // XP2 declaration 0x27a6560
    int GetWasEverAliveCount() const;
    // XP2 declaration 0x27f5e50
    const int * GetPlayerToIndex() const;
    // XP2 declaration 0x279b5c0
    const GameCore::PlayerTypes * GetPlayerToID() const;
    // XP2 declaration 0x27e42e0
    static GameCore::Cache::Player::Manager & GetInstance();
protected:
    // XP2 declaration 0x27e3910
    void ClearLists();
    // XP2 declaration 0x27e3f00
    void UpdateLists();
    // XP2 declaration 0x27e3b10
    GameCore::Cache::Player::Instance * AllocateInstance(GameCore::PlayerTypes eID);
    // XP2 declaration 0x27e3d80
    void DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Cache::Player::Instance * pkInstance);
#endif // XP2 scaffold
};

// The player argument is the bound manager's player, including at validation.
// Submission consults the cache separately from the live manager's gate.
[[nodiscard]] bool CanStartPlayerOperation(const Manager&, Operation, const Parameters&,
                                           bool visible_only, Parameters* results = nullptr);
void RequestPlayerOperation(const Cache&, const Manager&, Operation, const Parameters&);

} // namespace c6::player_operations
