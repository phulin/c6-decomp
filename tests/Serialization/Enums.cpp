#include "Serialization/Enums.hpp"
#include "AutoVariableEnums.hpp"

#include <sstream>
#include <stdexcept>

namespace {

template<class Enum>
void binary() {
    using Serialization::operator<<;
    using Serialization::operator>>;
    static_assert(sizeof(Enum) == 4);
    const auto hash = static_cast<Enum>(0x89abcdefu);
    const auto sentinel = static_cast<Enum>(UINT32_MAX);
    const std::string bytes("\xef\xcd\xab\x89\xff\xff\xff\xff", 8);

    std::ostringstream out;
    if (&(out << hash << sentinel) != &out || out.str() != bytes)
        throw std::logic_error("enum word encoding");
    std::istringstream in(bytes + "!");
    Enum first{}, second{};
    if (&(in >> first >> second) != &in || first != hash || second != sentinel || in.peek() != '!')
        throw std::logic_error("enum word decoding");

    std::istringstream short_input(bytes.substr(0, 3));
    try {
        short_input >> second;
        throw std::logic_error("accepted short enum");
    } catch (const std::runtime_error&) {
        if (second != sentinel) throw std::logic_error("changed enum on short read");
    }
}

template<class Enum>
void decimal() {
    static_assert(sizeof(Enum) == 4);
    AutoVariableString out("archive=");
    const auto size = out.size();
    if (&(out << static_cast<Enum>(0x80000000u)) != &out || out.capacity() < size + 32)
        throw std::logic_error("enum append destination or reserve");
    out << static_cast<Enum>(UINT32_MAX) << Enum{} << static_cast<Enum>(2147483647);
    if (out != "archive=-2147483648-102147483647")
        throw std::logic_error("signed enum text");
}

} // namespace

void CheckPrimitiveStreams();

int main() {
    CheckPrimitiveStreams();
    decimal<GameCore::PromiseTypes>();
    decimal<GameCore::GossipTypes>();
    binary<GameCore::IdentityConversionOutcome>();
    binary<GameCore::MomentTypes>();
    binary<GameCore::MomentDataTypes>();
    binary<GameCore::GovernmentSlotTypes>();
    binary<GameCore::DiplomaticVisibilityTypes>();
    binary<GameCore::DiplomaticSourceTypes>();
    binary<GameCore::Notifications::Types>();
    binary<GameCore::Notifications::Severity::Types>();
    binary<GameCore::DomainTypes>();
    binary<GameCore::PlunderTypes>();
    binary<GameCore::UnitAITypes>();
    binary<GameCore::DirectionTypes>();
    binary<GameCore::CityTransferTypes>();
    binary<GameCore::HiddenVisibilityTypes>();
    binary<GameCore::GreatWorkSlotTypes>();
    binary<GameCore::GreatWorkObjectTypes>();
    binary<GameCore::GreatWorkListIndex>();
    binary<GameCore::OrderTypes>();
    binary<GameCore::GossipTypes>();
    binary<GameCore::PromiseTypes>();
    binary<GameCore::DiplomaticYieldSources>();
    binary<GameCore::FreePowerSourceTypes>();
    binary<GameCore::RelicSource>();
    decimal<GameCore::UnitTypes>();
    decimal<GameCore::PlayerTypes>();
    decimal<GameCore::UnitAITypes>();
    decimal<GameCore::MilitaryFormationTypes>();
    decimal<GameCore::DirectionTypes>();
    decimal<GameCore::UnitActivityTypes>();
    decimal<GameCore::DomainTypes>();
    decimal<GameCore::UnitAutomateTypes>();
    decimal<GameCore::EndTurnBlockingTypes>();
    decimal<GameCore::EraTypes>();
    decimal<GameCore::GreatPersonClassTypes>();
    decimal<GameCore::GreatPersonIndividualTypes>();
    decimal<GameCore::GovernmentTypes>();
    decimal<GameCore::GovernmentSlotTypes>();
    decimal<GameCore::CivicTypes>();
    decimal<GameCore::AgendaTypes>();
    decimal<GameCore::BeliefTypes>();
    decimal<GameCore::BeliefYieldTypes>();
    decimal<GameCore::DiplomaticVisibilityTypes>();
    decimal<GameCore::DiplomaticVisibilitySources>();
    decimal<GameCore::ReligionTypes>();
    decimal<GameCore::TechTypes>();
    decimal<GameCore::MapSizeTypes>();
    decimal<GameCore::ContinentTypes>();
    decimal<GameCore::ImprovementTypes>();
    decimal<GameCore::DistrictTypes>();
    decimal<GameCore::BuildingTypes>();
    decimal<GameCore::GreatWorkListIndex>();
    decimal<GameCore::GreatWorkTypes>();
    decimal<GameCore::HandicapTypes>();
    decimal<GameCore::ResourceTypes>();
    decimal<GameCore::GovernorTypes>();
    decimal<GameCore::CityTransferTypes>();
    decimal<GameCore::CommemorationTypes>();
    decimal<GameCore::LoyaltyLevels>();
    decimal<GameCore::SecretSocietyTypes>();
    decimal<GameCore::RandomEventTypes>();
    decimal<GameCore::TerrainClassTypes>();
    decimal<GameCore::ProjectTypes>();
    decimal<GameCore::DeforestationTypes>();
    decimal<GameCore::DeforestationEffectTypes>();
    decimal<GameCore::YieldTypes>();
    decimal<GameCore::UnitPromotionClassTypes>();
    decimal<GameCore::FreePowerSourceTypes>();
    decimal<GameCore::UnitAbilityTypes>();
}
