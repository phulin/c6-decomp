#include "GameCore/IndexSerializer/Functions.hpp"

#include "DefinitionContext.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Definition/Repository.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace GameCore::Definition {
struct RepositoryTest {
    static std::uint32_t AddYield(Repository& repo, const char* name) {
        auto row = std::make_unique<Yield>();
        const auto idx = repo.m_YieldDefinitions.GetCount();
        row->SetDatabaseRowId(static_cast<std::int32_t>(idx + 1));
        row->SetCollectionIndex(idx);
        row->SetYieldType(name);
        const auto h = row->GetTypeHash();
        repo.m_YieldDefinitions.push_back(std::move(row));
        return h;
    }
};
} // namespace GameCore::Definition

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

} // namespace

void test_yield_index_serializer() {
    auto* prevContext = GameCore::Context::Globals::GetContext();
    Simulation::Test::DefinitionContext fixture;
    struct RestoreContext {
        GameCore::Context::Instance* prev;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = prev; }
    } restore{prevContext};

    fixture.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& repo = *fixture.context.m_pkDefinitions;
    const auto hFood = GameCore::Definition::RepositoryTest::AddYield(repo, "YIELD_FOOD");
    const auto hProd = GameCore::Definition::RepositoryTest::AddYield(repo, "YIELD_PRODUCTION");
    const auto hGold = GameCore::Definition::RepositoryTest::AddYield(repo, "YIELD_GOLD");
    const auto hSci = GameCore::Definition::RepositoryTest::AddYield(repo, "YIELD_SCIENCE");
    const auto hCult = GameCore::Definition::RepositoryTest::AddYield(repo, "YIELD_CULTURE");
    const auto hFaith = GameCore::Definition::RepositoryTest::AddYield(repo, "YIELD_FAITH");
    (void)hProd;
    (void)hGold;
    (void)hSci;
    (void)hCult;

    GameCore::AI::ValueManager values;
    // Version > 0: hash-indexed array for both int and FixedPointT<8>.
    fixture.context.indices.InitializePostLoad();
    {
        std::stringstream ss;
        Simulation::MessageStream::Write(ss, std::uint32_t{3});
        Simulation::MessageStream::Write(ss, hFaith);
        Serialization::Write(ss, FixedPointT<8>::FromRaw(300));
        Simulation::MessageStream::Write(ss, 0xdeadbeefu); // unknown yield hash skipped
        Serialization::Write(ss, FixedPointT<8>::FromRaw(999));
        Simulation::MessageStream::Write(ss, hFood);
        Serialization::Write(ss, FixedPointT<8>::FromRaw(-128));

        Serialization::IStream in{ss, values, {}};
        GameCore::YieldIndexList<FixedPointT<8>> list;
        list[0] = FixedPointT<8>::FromRaw(777);
        GameCore::IndexSerializer::YieldTypes_ReadArray(in, list, true);
        check(list.get().size() == 6 && list[0].GetRaw() == -128 && list[1].GetRaw() == 0 &&
              list[5].GetRaw() == 300, "versioned Q8 yield array reads by hash and resets");
    }

    {
        std::stringstream ss;
        Simulation::MessageStream::Write(ss, std::uint32_t{2});
        Simulation::MessageStream::Write(ss, hGold);
        Simulation::MessageStream::Write(ss, 42);
        Simulation::MessageStream::Write(ss, hCult);
        Simulation::MessageStream::Write(ss, -9);

        Serialization::IStream in{ss, values, {}};
        GameCore::YieldIndexList<int> list;
        GameCore::IndexSerializer::YieldTypes_ReadArray(in, list, false);
        check(list.get().size() == 6 && list[2] == 42 && list[4] == -9 && list[0] == 0,
              "versioned int yield array reads by hash");
    }

    // Version <= 0: legacy positional 6-yield format (with needsize=true and needsize=false).
    fixture.context.indices.SetNoVersion();
    {
        std::stringstream ss;
        Simulation::MessageStream::Write(ss, std::uint32_t{6}); // skipped size when needsize=true
        for (int r : {10, 20, 30, 40, 50, 60}) {
            Serialization::Write(ss, FixedPointT<8>::FromRaw(r));
        }
        ss.put('!');
        Serialization::IStream in{ss, values, {}};
        GameCore::YieldIndexList<FixedPointT<8>> list;
        GameCore::IndexSerializer::YieldTypes_ReadArray(in, list, true);
        check(list[0].GetRaw() == 10 && list[1].GetRaw() == 20 && list[2].GetRaw() == 30 &&
              list[3].GetRaw() == 40 && list[4].GetRaw() == 50 && list[5].GetRaw() == 60 &&
              ss.get() == '!', "legacy Q8 positional read with needsize=true");
    }

    {
        std::stringstream ss;
        for (int v : {1, 2, 3, 4, 5, 6}) {
            Simulation::MessageStream::Write(ss, v);
        }
        ss.put('?');
        Serialization::IStream in{ss, values, {}};
        GameCore::YieldIndexList<int> list;
        GameCore::IndexSerializer::YieldTypes_ReadArray(in, list, false);
        check(list[0] == 1 && list[1] == 2 && list[2] == 3 &&
              list[3] == 4 && list[4] == 5 && list[5] == 6 &&
              ss.get() == '?', "legacy int positional read with needsize=false");
    }
}
