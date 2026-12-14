#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

class CivicAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    CivicAnalyzer();
    // XP2 declaration 0x202b4c0
    // DWARF: void Initialize(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(std::vector<GameCore::AI::CivicAnalysis> & analyzers);
    // XP2 declaration 0x202b4d0
    void Execute(const uint32_t nThreadID) override;
    // XP2 declaration 0x2036270
    void ResetTurn();
    ~CivicAnalyzer() override;
    // XP2 declaration 0x203bd60
    bool IsUpdated() const;
private:
    std::vector<GameCore::AI::CivicAnalysis> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
