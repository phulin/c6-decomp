#include "GameCore/Definition/Project.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/CultureStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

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
#include <type_traits>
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

namespace GameCore::Definition {

struct RepositoryTest {
    GameCore::AI::ValueManager trade{};
    static constexpr std::uint32_t key = 0x86f5f49eu;

    template<class Enum, class Row>
    void typed(DefinitionCollectionWithTypeIndex<Row>& rows, void (Row::*setType)(const char*)) {
        static_assert(sizeof(Enum) == 4);
        auto add = [&](const char* value) {
            auto row = std::make_unique<Row>();
            ((*row).*setType)(value);
            row->SetCollectionIndex(rows.GetCount());
            rows.push_back(std::move(row));
        };
        add("POLICY_B");
        add("POLICY_A");
        const auto one = static_cast<Enum>(1);
        const auto known = static_cast<Enum>(key);
        const auto missing = static_cast<Enum>(-1);
        std::stringstream bytes;
        Serialization::OStream out{bytes, trade, {}};
        Serialization::IStream in{bytes, trade, {}};
        check(&(out << one << known << static_cast<Enum>(2) << missing) == &out &&
              bytes.str() == std::string("\x9e\xf4\xf5\x86\x9e\xf4\xf5\x86"
                                         "\xff\xff\xff\xff\xff\xff\xff\xff", 16),
              "typed index, existing high hash, count boundary and sentinel");
        Enum value{};
        check(&(in >> value) == &in && value == one && bytes.tellg() == 4, "typed round trip");
        rows.clear();
        add("POLICY_A");
        add("POLICY_B");
        in >> value;
        check(value == static_cast<Enum>(0), "typed read follows reordered definitions");
        Enum other{};
        in >> value >> other;
        check(value == missing && other == missing && bytes.tellg() == 16, "typed missing rows");
        bytes.write("\x01\0\0\0\x78\x56\x34", 7);
        in >> value;
        check(value == one, "typed small input key");
        try {
            in >> value;
            throw std::logic_error("accepted truncated typed field");
        } catch (const std::runtime_error&) {
            check(bytes.fail() && value == one, "short read preserves destination");
        }
        std::ostream failed(nullptr);
        Serialization::OStream blocked{failed, trade, {}};
        try {
            blocked << one;
            throw std::logic_error("accepted failed typed write");
        } catch (const std::runtime_error&) {
            check(failed.fail(), "typed output failure");
        }
    }

    void promotion_classes(UnitPromotionClassCollection& rows) {
        using Class = UnitPromotionClassTypes;
        static_assert(std::is_same_v<std::underlying_type_t<Class>, unsigned int>);
        static_assert(static_cast<std::uint32_t>(Class::NO_PROMOTION_CLASS) == UINT32_MAX);
        rows.clear();
        for (auto name : {"PROMOTION_CLASS_RECON", "PROMOTION_CLASS_RANGED"}) {
            auto row = std::make_unique<UnitPromotionClass>();
            row->SetPromotionClassType(name);
            row->SetCollectionIndex(rows.GetCount());
            rows.push_back(std::move(row));
        }
        std::stringstream bytes;
        Serialization::OStream out{bytes, trade, {}};
        Serialization::IStream in{bytes, trade, {}};
        out << Class::PROMOTION_CLASS_RANGED << Class::NO_PROMOTION_CLASS << Class{1};
        check(bytes.str() == std::string("\x9f\x1a\xe1\x99\xff\xff\xff\xff\x9f\x1a\xe1\x99", 12),
              "ranged promotion hash, sentinel and resolved index");
        Class ranged{}, invalid{}, index{};
        in >> ranged >> invalid >> index;
        check(ranged == Class{1} && invalid == Class::NO_PROMOTION_CLASS && index == ranged,
              "high-bit promotion class resolves independently of invalid class");
    }

    void policy_slot() {
        Simulation::Policies::Rules rules;
        rules.policies.resize(2);
        rules.policies[0].hash = 0x1ffca524u;
        rules.policies[1].hash = key;
        // The repository now has the reverse order of the culture catalog.
        std::stringstream bytes;
        Serialization::OStream out{bytes, trade, {}};
        Serialization::IStream in{bytes, trade, {}};
        Simulation::Research::Stream::WriteSlot(bytes, rules, {3, 1});
        PolicyTypes policy{};
        int slot{};
        in >> policy;
        Simulation::MessageStream::Read(bytes, slot);
        check(policy == static_cast<PolicyTypes>(0) && slot == 3, "read policy from culture slot");
        out << static_cast<PolicyTypes>(1);
        Simulation::MessageStream::Write(bytes, 4);
        Simulation::Policies::Slot restored;
        Simulation::Research::Stream::ReadSlot(bytes, rules, restored);
        check(restored == Simulation::Policies::Slot{4, 0} && bytes.tellg() == 16,
              "culture slot resolves typed policy hash");
    }

    void streams() {
        Simulation::Test::DefinitionContext fixture;
        fixture.context.m_pkDefinitions = std::make_unique<Repository>();
        auto& repo = *fixture.context.m_pkDefinitions;
        typed<GameCore::CommemorationTypes>(repo.m_CommemorationTypeDefinitions,
            &CommemorationType::SetCommemorationType);
        typed<GameCore::LoyaltyLevels>(repo.m_LoyaltyLevelDefinitions,
            &LoyaltyLevel::SetLoyaltyLevelType);
        typed<GameCore::SecretSocietyTypes>(repo.m_SecretSocietyDefinitions,
            &SecretSociety::SetSecretSocietyType);
        typed<GameCore::CoastalLowlandTypes>(repo.m_CoastalLowlandDefinitions,
            &CoastalLowland::SetCoastalLowlandType);
        typed<GameCore::NamedDesertTypes>(repo.m_NamedDesertDefinitions,
            &NamedDesert::SetNamedDesertType);
        typed<GameCore::NamedMountainTypes>(repo.m_NamedMountainDefinitions,
            &NamedMountain::SetNamedMountainType);
        typed<GameCore::NamedRiverTypes>(repo.m_NamedRiverDefinitions,
            &NamedRiver::SetNamedRiverType);
        typed<GameCore::NamedVolcanoTypes>(repo.m_NamedVolcanoDefinitions,
            &NamedVolcano::SetNamedVolcanoType);
        typed<GameCore::RandomEventTypes>(repo.m_RandomEventDefinitions,
            &RandomEvent::SetRandomEventType);
        typed<GameCore::DiscussionTypes>(repo.m_DiscussionDefinitions,
            &Discussion::SetDiscussionType);
        typed<GameCore::RockBandResultTypes>(repo.m_Unit_RockbandResult_XP2Definitions,
            &Unit_RockbandResult_XP2::SetResultType);
        typed<GameCore::DeforestationTypes>(repo.m_DeforestationLevelDefinitions,
            &DeforestationLevel::SetDeforestationType);
        typed<GameCore::DeforestationEffectTypes>(repo.m_DeforestationEffectDefinitions,
            &DeforestationEffect::SetDeforestationEffectType);
        typed<GameCore::MinorCivBonusTypes>(repo.m_MinorCivBonusDefinitions,
            &MinorCivBonus::SetMinorCivBonusType);
        typed<GameCore::BuildingTypes>(repo.m_BuildingDefinitions, &Building::SetBuildingType);
        typed<GameCore::UnitTypes>(repo.m_UnitDefinitions, &Unit::SetUnitType);
        typed<GameCore::DistrictTypes>(repo.m_DistrictDefinitions, &District::SetDistrictType);
        typed<GameCore::ProjectTypes>(repo.m_ProjectDefinitions, &Project::SetProjectType);
        typed<GameCore::AgendaTypes>(repo.m_AgendaDefinitions,
            &Agenda::SetAgendaType);
        typed<GameCore::GovernmentTypes>(repo.m_GovernmentDefinitions,
            &Government::SetGovernmentType);
        typed<GameCore::PolicyTypes>(repo.m_PolicyDefinitions,
            &Policy::SetPolicyType);
        typed<GameCore::UnitAbilityTypes>(repo.m_UnitAbilityDefinitions,
            &UnitAbility::SetUnitAbilityType);
        typed<GameCore::GreatWorkTypes>(repo.m_GreatWorkDefinitions,
            &GreatWork::SetGreatWorkType);
        typed<GameCore::QuestTypes>(repo.m_QuestDefinitions,
            &Quest::SetQuestType);
        typed<GameCore::WMDTypes>(repo.m_WMDDefinitions,
            &WMD::SetWeaponType);
        typed<GameCore::AI::DiplomaticActions>(repo.m_DiplomaticActionDefinitions,
            &DiplomaticAction::SetDiplomaticActionType);
        typed<GameCore::HappinessTypes>(repo.m_HappinessDefinitions,
            &Happiness::SetHappinessType);
        typed<GameCore::UnitOperationTypes>(repo.m_UnitOperationDefinitions,
            &UnitOperation::SetOperationType);
        typed<GameCore::DiplomaticVisibilitySources>(repo.m_DiplomaticVisibilitySourceDefinitions,
            &DiplomaticVisibilitySource::SetVisibilitySourceType);
        typed<GameCore::CivilizationTypes>(repo.m_CivilizationDefinitions,
            &Civilization::SetCivilizationType);
        typed<GameCore::UnitPromotionClassTypes>(repo.m_UnitPromotionClassDefinitions,
            &UnitPromotionClass::SetPromotionClassType);
        promotion_classes(repo.m_UnitPromotionClassDefinitions);
        policy_slot();
    }
};

} // namespace GameCore::Definition

int main() {
    GameCore::Definition::RepositoryTest{}.streams();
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
