#include "Serialization/Hash.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Techs.hpp"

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
