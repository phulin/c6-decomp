#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Improvements
namespace GameCore::Cache::Player {
class Improvements {
private:
    struct Values;
    using ImprovementLocationArray = Types::Vector<int, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x27dc9d0
    Improvements(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dc9e0
    ~Improvements();
    // XP2 declaration 0x27dc9f0
    void Initialize(const GameCore::Player::Improvements * pkPlayerImprovements);
    // XP2 declaration 0x27dca10
    void Uninitialize();
    // XP2 declaration 0x27dca00
    void Update(const GameCore::Player::Improvements * pkPlayerImprovements, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27dca60
    void Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry & kEventData);
    // XP2 declaration 0x27dca20
    static void Fill(const GameCore::Player::Improvements * pkPlayerImprovements, GameCore::Cache::Player::Improvements::Values & kValues);
    // XP2 declaration 0x27dca70
    void GetImprovementPlots(GameCore::Cache::Player::Improvements::ImprovementLocationArray & kImprovements) const;
protected:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // offset 0x0
    GameCore::Cache::Player::Improvements::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Improvements::Values
namespace GameCore::Cache::Player {
struct Improvements::Values {
public:
    // XP2 declaration 0x27dcac0
    Values();
    // XP2 declaration 0x27dcad0
    ~Values();
    // XP2 declaration 0x27dcae0
    GameCore::Cache::Player::Improvements::Values & operator=(const GameCore::Cache::Player::Improvements::Values &);
    // XP2 declaration 0x27dd4f0
    Values(GameCore::Cache::Player::Improvements::Values &&);
    // XP2 declaration 0x27ddae0
    Values(const GameCore::Cache::Player::Improvements::Values &);
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiImprovements;  // offset 0x0
};
}
#endif // XP2 scaffold
