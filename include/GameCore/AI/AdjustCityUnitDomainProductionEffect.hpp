#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityUnitDomainProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct CityUnitsDomainData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityUnitDomainProductionEffect::CityUnitsDomainData : public GameEffectAnalysis::AnalysisData {
    CityUnitsDomainData();
    ~CityUnitsDomainData() override;
    int m_amount;  // 0x8
    GameCore::DomainTypes m_domain;  // 0xc
};

} // namespace GameCore::AI
