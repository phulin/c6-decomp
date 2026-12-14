#include "GameCore/AI/TradeKnowledge.hpp"

// XP2 test 0x1fffcd0 TradeKnowledge::Uninitialize
// XP2 test 0x2000340 TradeKnowledge::DoTurnActivate
// XP2 test 0x2000350 TradeKnowledge::Reset
// XP2 test 0x2000360 TradeKnowledge::toString
// XP2 test 0x2004750 TradeKnowledge::GetBestTradeCity
// XP2 test 0x21b1070 TradeKnowledge::operator=

#include <stdexcept>

namespace Simulation::Test {
void SeedTradeValue(GameCore::AI::CityTradeInfo&);
void CheckClearedTradeValue(const GameCore::AI::CityTradeInfo&);
}

namespace GameCore::AI {
struct TradeKnowledgeTest {
    static void CheckTurn(TradeKnowledge& trade) {
        trade.Initialize(PlayerTypes{3});
        if (trade.m_owner != PlayerTypes{3}) throw std::runtime_error("trade initialization");
        Simulation::Test::SeedTradeValue(trade.m_bestTradeCity);
        trade.CalculateBestTradeRouteValue();
        Simulation::Test::CheckClearedTradeValue(trade.m_bestTradeCity);
        Simulation::Test::SeedTradeValue(trade.m_bestTradeCity);
        trade.IncrementTurn();
        Simulation::Test::CheckClearedTradeValue(trade.m_bestTradeCity);
    }
    static CityTradeInfo& BestCity(TradeKnowledge& trade) {
        if (trade.m_owner != PlayerTypes{-1}) throw std::runtime_error("trade knowledge owner");
        return trade.m_bestTradeCity;
    }
};
} // namespace GameCore::AI

namespace Simulation::Test {
void CheckCityTradeInfo(GameCore::AI::CityTradeInfo&, GameCore::Definition::Repository&);

void CheckTradeKnowledge(GameCore::Definition::Repository& repo) {
    GameCore::AI::TradeKnowledge trade;
    CheckCityTradeInfo(GameCore::AI::TradeKnowledgeTest::BestCity(trade), repo);
    GameCore::AI::TradeKnowledgeTest::CheckTurn(trade);
}
} // namespace Simulation::Test
