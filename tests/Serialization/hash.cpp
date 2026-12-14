#include "Serialization/hash.hpp"

#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/ai_operation_type.hpp"
#include "GameCore/Definition/ai_scout_use.hpp"
#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/barbarian_tribe_name.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/civilization.hpp"
#include "GameCore/Definition/coastal_lowland.hpp"
#include "GameCore/Definition/commemoration_type.hpp"
#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/deforestation_effect.hpp"
#include "GameCore/Definition/deforestation_level.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"
#include "GameCore/Definition/diplomatic_state.hpp"
#include "GameCore/Definition/diplomatic_visibility_source.hpp"
#include "GameCore/Definition/discussion.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"
#include "GameCore/Definition/goody_hut.hpp"
#include "GameCore/Definition/government_bonus_name.hpp"
#include "GameCore/Definition/government_slot.hpp"
#include "GameCore/Definition/government_tier.hpp"
#include "GameCore/Definition/governor_promotion.hpp"
#include "GameCore/Definition/great_person_class.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definition/great_work.hpp"
#include "GameCore/Definition/great_work_object_type.hpp"
#include "GameCore/Definition/happiness.hpp"
#include "GameCore/Definition/improvement.hpp"
#include "GameCore/Definition/loyalty_level.hpp"
#include "GameCore/Definition/map.hpp"
#include "GameCore/Definition/minor_civ_bonus.hpp"
#include "GameCore/Definition/named_desert.hpp"
#include "GameCore/Definition/named_mountain.hpp"
#include "GameCore/Definition/named_river.hpp"
#include "GameCore/Definition/named_volcano.hpp"
#include "GameCore/Definition/policy.hpp"
#include "GameCore/Definition/pseudo_yield.hpp"
#include "GameCore/Definition/quest.hpp"
#include "GameCore/Definition/random_event.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Definition/target_type.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definition/unit_ability.hpp"
#include "GameCore/Definition/unit_promotion_class.hpp"
#include "GameCore/Definition/unit_rockband_result_xp2.hpp"
#include "GameCore/Definition/yield.hpp"
#include "c6/builder/builder_operations.hpp"
#include "c6/civics/civics.hpp"
#include "c6/congress/congress.hpp"
#include "c6/governors/governors.hpp"
#include "c6/influence/influence.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/research/research.hpp"

#include <sstream>
#include <stdexcept>

namespace {
using namespace GameCore::Definition;
using namespace Serialization;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Row>
void catalog() {
    DefinitionCollectionWithTypeIndex<Row> rows;
    check(HashToIndex(0, rows) == -1 && IndexToHash(0, rows) == UINT32_MAX, "empty catalog");
    rows.push_back(std::make_unique<Row>());
    const auto* first = rows.At(0);
    std::stringstream stream;
    WriteIndexToHash(stream, 0, rows);
    check(stream.str().size() == 4, "one hash");
    check(ReadHashToIndex(stream, rows) == static_cast<std::int32_t>(first->GetCollectionIndex()),
          "read stored index");
    stream.seekg(0);
    check(ReadHashToIndexVersioned(stream, rows, 2, 2, -1) == HashToIndex(first->GetTypeHash(), rows),
          "versioned read");
}

void wire_format() {
    DefinitionCollectionWithTypeIndex<Resource> rows;
    constexpr auto key = 0xf1234567u;
    for (auto hash : {key, 0u, key}) {
        auto row = std::make_unique<Resource>();
        row->hash = hash;
        row->collection_index = 41 + rows.GetCount();
        rows.push_back(std::move(row));
    }
    check(HashToIndex(0, rows) == 41, "small key uses primary position before hash lookup");
    check(HashToIndex(key, rows) == 43, "duplicate hash uses first equal row in secondary order");
    check(IndexToHash(1, rows) == 0 && IndexToHash(key, rows) == key, "zero hash and known hash");
    check(IndexToHash(3, rows) == UINT32_MAX && HashToIndex(3, rows) == -1, "count boundary");

    std::stringstream stream;
    WriteIndexToHash(stream, 0, rows);
    WriteIndexToHash(stream, key, rows);
    WriteIndexToHash(stream, key + 1, rows);
    WriteIndexToHash(stream, 1, rows);
    check(stream.str() == std::string("\x67\x45\x23\xf1\x67\x45\x23\xf1"
                                      "\xff\xff\xff\xff\0\0\0\0", 16), "little-endian hashes");
    check(ReadHashToIndexVersioned(stream, rows, -1, 0, 77) == 77 && stream.tellg() == 0,
          "signed version below threshold returns fallback without consuming");
    check(ReadHashToIndexVersioned(stream, rows, 2, 2, -1) == 43 && stream.tellg() == 4,
          "threshold consumes one field");
    check(ReadHashToIndex(stream, rows) == 43, "existing hash preserved");
    check(ReadHashToIndexVersioned(stream, rows, 3, 2, 77) == -1, "unknown key ignores fallback");
    check(ReadHashToIndex(stream, rows) == 41 && stream.tellg() == 16, "zero key and final position");

    std::istringstream short_field("abc");
    try {
        (void)ReadHashToIndex(short_field, rows);
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::runtime_error("accepted a truncated hash");
}
} // namespace

int main() {
    wire_format();
    catalog<Agenda>();
    catalog<AiOperationType>();
    catalog<AiScoutUse>();
    catalog<Alliance>();
    catalog<AllowedMove>();
    catalog<BarbarianTribeName>();
    catalog<Belief>();
    catalog<Building>();
    catalog<Civic>();
    catalog<Civilization>();
    catalog<CoastalLowland>();
    catalog<CommemorationType>();
    catalog<Continent>();
    catalog<DeforestationEffect>();
    catalog<DeforestationLevel>();
    catalog<Difficulty>();
    catalog<DiplomaticAction>();
    catalog<DiplomaticState>();
    catalog<DiplomaticVisibilitySource>();
    catalog<Discussion>();
    catalog<District>();
    catalog<EmergencyAlliance>();
    catalog<Feature>();
    catalog<GoodyHut>();
    catalog<Government>();
    catalog<GovernmentBonusName>();
    catalog<GovernmentSlot>();
    catalog<GovernmentTier>();
    catalog<Governor>();
    catalog<GovernorPromotion>();
    catalog<GreatPersonClass>();
    catalog<GreatPersonIndividual>();
    catalog<GreatWork>();
    catalog<GreatWorkObjectType>();
    catalog<Happiness>();
    catalog<Improvement>();
    catalog<LoyaltyLevel>();
    catalog<Map>();
    catalog<MinorCivBonus>();
    catalog<NamedDesert>();
    catalog<NamedMountain>();
    catalog<NamedRiver>();
    catalog<NamedVolcano>();
    catalog<NodeDefinition>();
    catalog<Policy>();
    catalog<Project>();
    catalog<PseudoYield>();
    catalog<Quest>();
    catalog<RandomEvent>();
    catalog<Religion>();
    catalog<Resolution>();
    catalog<Resource>();
    catalog<Route>();
    catalog<SecretSociety>();
    catalog<Strategy>();
    catalog<TargetType>();
    catalog<Technology>();
    catalog<Terrain>();
    catalog<Unit>();
    catalog<UnitAbility>();
    catalog<UnitAiType>();
    catalog<UnitPromotionClass>();
    catalog<Unit_RockbandResult_XP2>();
    catalog<WMD>();
    catalog<Yield>();
}
