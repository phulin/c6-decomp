#pragma once

#include "XP2/Types.hpp"

#include "FixedPointT.hpp"
#include "Platform/Job.hpp"
#include "Types/DynamicBitField.hpp"
#include <memory>
#include <vector>

namespace GameCore::AI {

class UnitEfficiencyManager : private Platform::Job {
    using UnitAiTypeTracker = ::Types::DynamicBitField<int>;
public:
    UnitEfficiencyManager();
    ~UnitEfficiencyManager() override;
    void Uninitialize();
    void Initialize();
    void Execute(uint32_t nThreadID) override;
private:
    void CalculateEfficiencies();
public:
    bool hasEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const;
    GameCore::FixedPoint GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const;
    bool HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const;
private:
    static const int AI_UNIT_EFFICIENCIES = 2110226293;
    unsigned int m_numUnitTypes;  // 0x28
    unsigned int aiInfoCount{}; // Check dimensions if a host replaces the catalog.
    std::unique_ptr<GameCore::FixedPoint[]> m_efficiencies;  // 0x30
    std::unique_ptr<UnitAiTypeTracker[]> m_aiTypes;  // 0x38
    std::unique_ptr<int32_t[]> m_aiTypesMem;  // 0x40
    // Simulator guard for failed previews. A computed anti-air matchup can be zero.
    std::vector<bool> available;
};

} // namespace GameCore::AI
