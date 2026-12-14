#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class EspionageAnalyzer {
public:
    // XP2 declaration 0x20b0140
    EspionageAnalyzer();
    // XP2 declaration 0x20b0170
    // DWARF: void Initialize(Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers, GameCore::PlayerTypes playerId);
    // XP2 declaration 0x20b0180
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x20b4700
    virtual ~EspionageAnalyzer();
private:
    xp2::Type<"Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_analyzers;  // 0x28
    GameCore::PlayerTypes m_playerId;  // 0x30
    bool m_isUpdated;  // 0x34
};

} // namespace xp2::GameCore::AI
