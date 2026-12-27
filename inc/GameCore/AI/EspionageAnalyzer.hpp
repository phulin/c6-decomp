#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class EspionageCityAnalysis; }

#include "GameCore/PlayerTypes.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class EspionageAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    GameCore::PlayerTypes m_playerId;
    bool m_isUpdated;
public:
    // XP2 declaration 0x20b0140
    EspionageAnalyzer();
    // XP2 declaration 0x20b0170
    void Initialize(::Types::Vector<GameCore::AI::EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId);
    // XP2 declaration 0x20b0180
    virtual void Execute(const uint32 nThreadID);
    void ResetTurn();
    bool IsUpdated() const;
    virtual ~EspionageAnalyzer();
    EspionageAnalyzer(const EspionageAnalyzer&) = default;
    EspionageAnalyzer(EspionageAnalyzer&&) = default;
    EspionageAnalyzer& operator=(const EspionageAnalyzer&) = default;
    EspionageAnalyzer& operator=(EspionageAnalyzer&&) = default;
};

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b4700
[[gnu::used]] inline EspionageAnalyzer::~EspionageAnalyzer() = default;

} // namespace GameCore::AI
