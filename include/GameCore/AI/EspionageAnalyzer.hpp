#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "Platform/Job.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class EspionageAnalyzer : public Platform::Job {
public:
    EspionageAnalyzer();
    // XP2 declaration 0x20b0170
    // DWARF: void Initialize(Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId);
    void Initialize(::Types::Vector<EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0>> & analyzers, GameCore::PlayerTypes playerId);
    // XP2 declaration 0x20b0180
    void Execute(const uint32_t nThreadID) override;
    ~EspionageAnalyzer() override;
private:
    ::Types::Vector<EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0>> * m_analyzers;  // 0x28
    GameCore::PlayerTypes m_playerId;  // 0x30
    bool m_isUpdated;  // 0x34
};

} // namespace GameCore::AI
