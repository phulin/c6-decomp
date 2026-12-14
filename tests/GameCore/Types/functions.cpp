#include "GameCore/Types/functions.hpp"

#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/unit.hpp"

#include <stdexcept>

namespace {
using namespace GameCore;
using namespace GameCore::Types;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

template<class Enum>
concept AcceptsUnits = requires(const Catalog<UnitTypes>& rows, Enum key) {
    GetHash(rows, key);
    GetTypeIndexT(rows, key);
};
static_assert(AcceptsUnits<UnitTypes> && !AcceptsUnits<BuildingTypes>);
static_assert(std::same_as<Catalog<HandicapTypes>, Definition::DefinitionCollectionWithTypeIndex<Definition::Difficulty>>);
static_assert(std::same_as<Catalog<AI::MoveType>, Definition::DefinitionCollectionWithTypeIndex<Definition::AllowedMove>>);

void units() {
    Catalog<UnitTypes> rows;
    constexpr auto zero = UnitTypes(0);
    constexpr auto invalid = UnitTypes(-1);
    constexpr auto low = UnitTypes(2047);
    constexpr auto threshold = UnitTypes(2048);
    constexpr auto high = UnitTypes(0x80000000u);
    check(GetTypeHashT(rows, zero) == UINT32_MAX && GetTypeIndexT(rows, zero) == invalid,
          "no primary indices in an empty catalog");
    check(GetTypeHashT(rows, threshold) == 2048 && GetTypeIndexT(rows, threshold) == invalid,
          "an absent hash survives only the hash query");
    check(!*GetTypeNameT(rows, high) && !*GetTypeDisplayNameT(rows, high), "empty text on a miss");

    auto add = [&](unsigned hash, unsigned index, const char* name, const char* display) {
        auto row = std::make_unique<Definition::Unit>();
        row->m_UnitTypeHash = hash;
        row->m_CollectionIndex = index;
        row->m_UnitType = name;
        row->m_Name = display;
        rows.push_back(std::move(row));
    };
    add(2048, 17, "UNIT_SCOUT", "LOC_UNIT_SCOUT_NAME");
    add(2047, 12, "UNIT_WARRIOR", "LOC_UNIT_WARRIOR_NAME");
    add(0x80000000u, 8, "UNIT_ARCHER", "LOC_UNIT_ARCHER_NAME");
    check(GetTypeHashT(rows, zero) == 2048 && GetTypeIndexT(rows, zero) == zero,
          "the primary index survives even when the row stores a different index");
    check(GetTypeNameT(rows, zero) == rows.At(0)->GetTypeName() &&
          GetTypeDisplayNameT(rows, zero) == rows.At(0)->GetName(), "return borrowed strings");
    check(rows.Find(2047u) && GetTypeIndexT(rows, low) == invalid && GetTypeHashT(rows, low) == UINT32_MAX &&
          !*GetTypeNameT(rows, low) && !*GetTypeDisplayNameT(rows, low), "reject a small out-of-range key");
    check(GetHash(rows, zero) == 2048 && GetIndex(rows, threshold) == UnitTypes(17) &&
          GetName(rows, threshold) == rows.At(0)->GetTypeName(), "enum overloads");
    check(GetHashT<UnitTypes>(rows, 0) == 2048 && GetIndexT<UnitTypes>(rows, 0x80000000u) == UnitTypes(8) &&
          GetNameT<UnitTypes>(rows, 0x80000000u) == rows.At(2)->GetTypeName(), "HashID forwarding");
    check(GetTypeHashT(rows, high) == 0x80000000u && GetTypeDisplayNameT(rows, high) == rows.At(2)->GetName(),
          "unsigned key and display field");
    add(2048, 32, "UNIT_SETTLER", "LOC_UNIT_SETTLER_NAME");
    check(GetTypeIndexT(rows, threshold) == UnitTypes(32) &&
          GetTypeNameT(rows, threshold) == rows.At(3)->GetTypeName(), "first by secondary index for duplicate hashes");
    add(UINT32_MAX, 71, "UNIT_BUILDER", "LOC_UNIT_BUILDER_NAME");
    check(GetTypeIndexT(rows, invalid) == UnitTypes(71), "IsHash includes the invalid ID bit pattern");

    rows.m_Definitions.resize(2049);
    check(GetTypeIndexT(rows, threshold) == threshold && GetTypeHashT(rows, threshold) == UINT32_MAX &&
          !*GetTypeNameT(rows, threshold) && !*GetTypeDisplayNameT(rows, threshold),
          "a null primary slot above 2047 prevents hash fallback");
    check(rows.GetCount() == 2049 && rows.m_DefinitionsByHash.size() == 5, "lookups leave both indexes intact");
}

void descriptions() {
    Catalog<ContinentTypes> rows;
    auto row = std::make_unique<Definition::Continent>();
    row->m_ContinentTypeHash = 2048;
    rows.push_back(std::move(row));
    check(GetTypeDisplayDescriptionT(rows, ContinentTypes(0)) == nullptr &&
          GetTypeDisplayDescriptionT(rows, ContinentTypes(2048)) == nullptr, "preserve a null row field");
    rows.m_Definitions[0]->m_Description = "LOC_CONTINENT_AFRICA_DESCRIPTION";
    check(GetTypeDisplayDescriptionT(rows, ContinentTypes(0)) == rows.At(0)->GetDescription() &&
          GetTypeDisplayDescriptionT(rows, ContinentTypes(2048)) == rows.At(0)->GetDescription(),
          "description lookup by primary index and hash");
    check(!*GetTypeDisplayDescriptionT(rows, ContinentTypes(1)) &&
          !*GetTypeDisplayDescriptionT(rows, ContinentTypes(2049)), "missing description row returns empty string");
}
} // namespace

int main() {
    units();
    descriptions();
}
