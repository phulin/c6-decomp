#include "GameCore/AI/CityTradeInfo.hpp"

// XP2 test 0x2003a70 CityTradeInfo::operator=
// XP2 test 0x21b1330 CityTradeInfo::operator=

#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Yield.hpp"
#include <stdexcept>

namespace GameCore::Definition {
struct RepositoryTest {
    static void AddYield(Repository& repo) {
        repo.m_YieldDefinitions.push_back(std::make_unique<Yield>());
    }
};
} // namespace GameCore::Definition

namespace GameCore::AI {
struct CityTradeInfoTest {
    static void Check(const CityTradeInfo& info, unsigned count) {
        for (const auto* city : {&info.m_kFromCity, &info.m_kToCity}) {
            if (city->GetOwner() != -1 || city->GetID() != UINT32_MAX || city->type != 2)
                throw std::runtime_error("trade city identity");
        }
        for (const auto* values : {&info.m_kTradeYieldValuesForOriginCity, &info.m_kTradeYieldValuesForDestinationCity}) {
            if (values->size() != count) throw std::runtime_error("trade yield count");
            for (const auto& value : *values)
                if (value.GetRaw() != 0) throw std::runtime_error("trade yield value");
        }
        if (info.m_eBestYieldForOriginCity != YieldTypes{-1} || info.m_eBestYieldForDestinationCity != YieldTypes{-1}
            || info.m_xTotalValue.GetRaw() != 0)
            throw std::runtime_error("trade yield summary");
    }

    static void Seed(CityTradeInfo& info) { info.m_xTotalValue = 17; }

    static void Reset(CityTradeInfo& info, Definition::Repository& repo) {
        Check(info, 0);
        Definition::RepositoryTest::AddYield(repo);
        Definition::RepositoryTest::AddYield(repo);
        info.Clear();
        Check(info, 2);
        info.m_kFromCity.Set(1, 7);
        info.m_kToCity.Set(2, 8);
        info.m_kTradeYieldValuesForOriginCity[0] = 4;
        info.m_kTradeYieldValuesForDestinationCity[1] = -5;
        info.m_eBestYieldForOriginCity = YieldTypes{0};
        info.m_eBestYieldForDestinationCity = YieldTypes{1};
        info.m_xTotalValue = 12;
        Definition::RepositoryTest::AddYield(repo);
        info.Clear();
        Check(info, 3);
        info.Clear();
        Check(info, 3);
    }
};
} // namespace GameCore::AI

namespace Simulation::Test {
void SeedTradeValue(GameCore::AI::CityTradeInfo& info) {
    GameCore::AI::CityTradeInfoTest::Seed(info);
}

void CheckClearedTradeValue(const GameCore::AI::CityTradeInfo& info) {
    GameCore::AI::CityTradeInfoTest::Check(info, 3);
}

void CheckCityTradeInfo(GameCore::AI::CityTradeInfo& info, GameCore::Definition::Repository& repo) {
    GameCore::AI::CityTradeInfoTest::Reset(info, repo);
    GameCore::AI::CityTradeInfo fresh;
    GameCore::AI::CityTradeInfoTest::Check(fresh, 3);
}
} // namespace Simulation::Test
