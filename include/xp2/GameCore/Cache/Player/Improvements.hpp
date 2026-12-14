#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Improvements {
public:
    class Values;
    // XP2 declaration 0x27dc9d0
    Improvements(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dc9e0
    ~Improvements();
    // XP2 declaration 0x27dc9f0
    void Initialize(const GameCore::Player::Improvements * pkPlayerImprovements);
    // XP2 declaration 0x27dca00
    void Update(const GameCore::Player::Improvements * pkPlayerImprovements, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27dca10
    void Uninitialize();
    // XP2 declaration 0x27dca20
    // DWARF: static void Fill(const GameCore::Player::Improvements * pkPlayerImprovements, GameCore::Cache::Player::Improvements::Values & kValues);
    static void Fill(const GameCore::Player::Improvements * pkPlayerImprovements, xp2::Type<"GameCore::Cache::Player::Improvements::Values"> & kValues);
    // XP2 declaration 0x27dca60
    void Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry & kEventData);
    // XP2 declaration 0x27dca70
    // DWARF: void GetImprovementPlots(GameCore::Cache::Player::Improvements::ImprovementLocationArray & kImprovements) const;
    void GetImprovementPlots(xp2::Type<"GameCore::Cache::Player::Improvements::ImprovementLocationArray"> & kImprovements) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Improvements::Values"> m_kValues;  // 0x8
};

class Improvements::Values {
public:
    // XP2 declaration 0x27dcac0
    Values();
    // XP2 declaration 0x27dcad0
    ~Values();
    // XP2 declaration 0x27dcae0
    Improvements::Values & operator=(const Improvements::Values &);
    // XP2 declaration 0x27dd4f0
    Values(Improvements::Values &&);
    // XP2 declaration 0x27ddae0
    Values(const Improvements::Values &);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiImprovements;  // 0x0
};

} // namespace xp2::GameCore::Cache::Player
