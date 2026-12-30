#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include <cassert>
#include <cstring>

int Platform::strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

int main() {
    using namespace GameCore::GameSummary;

    Repository repository;
    const auto empty = repository.PoolString("");
    assert(empty.empty() && empty.matches(nullptr) && empty.matches(""));
    const auto cityType = repository.PoolString("City");
    assert(!cityType.matches(nullptr) && !cityType.matches("") && cityType.matches("City"));
    assert(!empty.matches("City"));
    assert(repository.GetDataSet(-1) == nullptr && repository.GetDataPoint(0) == nullptr);

    repository.AddRulesetType("C", "Building", "Castle", "CastleIcon");
    repository.AddRulesetType("A", "Building", "Arena", nullptr);
    repository.AddRulesetType("B", "Unit", "Builder", "BuilderIcon");
    const auto& types = repository.GetRulesetTypes();
    assert(types.size() == 3);
    assert(types[0].Type.matches("A") && types[0].Icon.empty());
    assert(types[1].Type.matches("B") && types[1].Icon.matches("BuilderIcon"));
    assert(types[2].Type.matches("C"));

    repository.AddRulesetType("B", "Building", "Barracks", nullptr);
    assert(types.size() == 3);
    assert(types[1].Type.matches("B") && types[1].Kind.matches("Building"));
    assert(types[1].Name.matches("Barracks") && types[1].Icon.empty());

    const auto owner = GameCore::PlayerTypes(3);
    const GameCore::Player::ComponentID city(owner, 4, GameCore::Player::ComponentID::CITY);
    const auto first = repository.CreateObject("City", owner, "Old", city, 7, nullptr, nullptr);
    const auto second = repository.CreateObject("City", owner, "New", city, 8, nullptr, nullptr);
    assert(repository.FindObjectId("City", owner, "Renamed", city, 7, nullptr) == first);
    assert(repository.FindFirstObjectId("City", owner, city, 8, nullptr) == second);
    assert(repository.FindFirstObjectId("City", owner, city, nullptr) == first);
    assert(repository.FindFirstObjectId("City", owner, city, 9, nullptr) == Object::InvalidId);

    repository.SetDataPoint("Score", first, "Culture", 5);
    repository.SetDataPoint("Score", first, "Science", 10);
    repository.SetDataPoint("Score", first, "Culture", 8);
    assert(repository.GetDataPoints().size() == 2);
    assert(repository.FindDataPoint("Score", first).Get().second->ValueNumeric.Get() == 8);
    assert(repository.FindDataPoint("Score", first, "Science").Get().first == 1);
    assert(!repository.FindDataPoint("Score", second).IsValid());

    int total = 0;
    assert(repository.AdjustDataSetValue("Yields", first, "Food", 5, 12, total));
    assert(total == 12);
    assert(repository.AdjustDataSetValue("Yields", first, "Food", 5, -5, total));
    assert(total == 7 && repository.GetDataSets().size() == 1);
    assert(!repository.FindDataSet("Yields", first, "Gold").IsValid());

    DataSet data;
    int value = 0;
    assert(!data.GetValue(0, value));
    for (int i = 600; i >= 0; --i) data.SetValue(2 * i, i);
    assert(!data.GetValue(1023, value));
    assert(data.AdjustValue(1023, 11) == 11);
    assert(data.AdjustValue(1023, -4) == 7);
    data.SetValue(1024, 42);
    assert(data.Values.size() == 602);
    assert(data.GetValue(1022, value) && value == 511);
    assert(data.GetValue(1023, value) && value == 7);
    assert(data.GetValue(1024, value) && value == 42);
    assert(data.GetValue(1200, value) && value == 600);
    assert(!data.GetValue(1201, value));
}
