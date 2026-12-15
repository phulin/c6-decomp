#include "GameCore/AI/CityTradeInfo.hpp"


#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Yield.hpp"
#include <stdexcept>

namespace GameCore::Definition {
struct RepositoryTest {
    static void AddYield(Repository& repo) {
        auto row = std::make_unique<Yield>();
        const auto index = repo.m_YieldDefinitions.GetCount();
        static constexpr const char* names[]{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"};
        row->SetCollectionIndex(index);
        row->SetYieldType(names[index]);
        row->SetDefaultValue(index == 0 ? 0.5f : 1.0f);
        repo.m_YieldDefinitions.push_back(std::move(row));
    }
};
} // namespace GameCore::Definition

namespace GameCore::AI {
struct CityTradeInfoTest {
    static void Check(const CityTradeInfo& info, unsigned count) {
        for (const auto* city : {&info.m_kFromCity, &info.m_kToCity}) {
            if (city->GetOwner() != GameCore::PlayerTypes(-1) || city->GetID() != UINT32_MAX || city->GetType() != 2)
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
        info.m_kFromCity.Set(GameCore::PlayerTypes(1), 7);
        info.m_kToCity.Set(GameCore::PlayerTypes(2), 8);
        info.m_kTradeYieldValuesForOriginCity[0] = 4;
        info.m_kTradeYieldValuesForDestinationCity[1] = -5;
        info.m_eBestYieldForOriginCity = YieldTypes{0};
        info.m_eBestYieldForDestinationCity = YieldTypes{1};
        info.m_xTotalValue = 12;
        Definition::RepositoryTest::AddYield(repo);
        CityTradeInfo copy;
        if (&(copy = info) != &copy || copy.m_kFromCity.GetID() != 7 || copy.m_kToCity.GetID() != 8 ||
            copy.m_kTradeYieldValuesForOriginCity.size() != 2 || copy.m_kTradeYieldValuesForDestinationCity.size() != 2 ||
            copy.m_eBestYieldForOriginCity != YieldTypes{0} || copy.m_eBestYieldForDestinationCity != YieldTypes{1} ||
            copy.m_xTotalValue.raw != 12 * 256)
            throw std::runtime_error("trade summary copy");
        copy.m_kTradeYieldValuesForOriginCity[0] = 0;
        copy.m_kTradeYieldValuesForDestinationCity[1] = 0;
        CityTradeInfo moved;
        if (&(moved = std::move(info)) != &moved || moved.m_xTotalValue.raw != 12 * 256 ||
            moved.m_kFromCity.GetID() != 7 || moved.m_kToCity.GetID() != 8 ||
            moved.m_kTradeYieldValuesForOriginCity[0].raw != 4 * 256 ||
            moved.m_kTradeYieldValuesForDestinationCity[1].raw != -5 * 256)
            throw std::runtime_error("trade summary move");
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
