#include "Serialization/Hash.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Serialization/TradeGraphStream.hpp"

namespace Serialization {
namespace {

// XP2 resolves the active repository after loading the index or reading
// the complete hash. The stream's trade tables do not select these rows.
template<class Enum, class Getter>
OStream& WriteDefinition(OStream& out, Enum value, Getter definitions) {
    WriteIndexToHash(out.bytes, static_cast<std::uint32_t>(value), definitions());
    return out;
}

template<class Enum, class Getter>
IStream& ReadDefinition(IStream& in, Enum& value, Getter definitions) {
    std::uint32_t hash;
    Simulation::MessageStream::Read(in.bytes, hash);
    value = static_cast<Enum>(HashToIndex(hash, definitions()));
    return in;
}

} // namespace

// Linux XP2 RVA 0x2bf6c40
OStream& operator<<(OStream& out, const GameCore::EmergencyTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetEmergencyAllianceDefinitions);
}

// Linux XP2 RVA 0x2bf6c70
IStream& operator>>(IStream& in, GameCore::EmergencyTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetEmergencyAllianceDefinitions);
}

// Linux XP2 RVA 0x2bf6e40
OStream& operator<<(OStream& out, const GameCore::CommemorationTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetCommemorationTypeDefinitions);
}

// Linux XP2 RVA 0x2bf6e70
IStream& operator>>(IStream& in, GameCore::CommemorationTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetCommemorationTypeDefinitions);
}

// Linux XP2 RVA 0x2bf6eb0
OStream& operator<<(OStream& out, const GameCore::LoyaltyLevels& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetLoyaltyLevelDefinitions);
}

// Linux XP2 RVA 0x2bf6ee0
IStream& operator>>(IStream& in, GameCore::LoyaltyLevels& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetLoyaltyLevelDefinitions);
}

// Linux XP2 RVA 0x2bf6f20
OStream& operator<<(OStream& out, const GameCore::SecretSocietyTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetSecretSocietyDefinitions);
}

// Linux XP2 RVA 0x2bf6f50
IStream& operator>>(IStream& in, GameCore::SecretSocietyTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetSecretSocietyDefinitions);
}

// Linux XP2 RVA 0x2bf7300
OStream& operator<<(OStream& out, const GameCore::CoastalLowlandTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetCoastalLowlandDefinitions);
}

// Linux XP2 RVA 0x2bf7330
IStream& operator>>(IStream& in, GameCore::CoastalLowlandTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetCoastalLowlandDefinitions);
}

// Linux XP2 RVA 0x2bf7370
OStream& operator<<(OStream& out, const GameCore::NamedDesertTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetNamedDesertDefinitions);
}

// Linux XP2 RVA 0x2bf73a0
IStream& operator>>(IStream& in, GameCore::NamedDesertTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetNamedDesertDefinitions);
}

// Linux XP2 RVA 0x2bf73e0
OStream& operator<<(OStream& out, const GameCore::NamedMountainTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetNamedMountainDefinitions);
}

// Linux XP2 RVA 0x2bf7410
IStream& operator>>(IStream& in, GameCore::NamedMountainTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetNamedMountainDefinitions);
}

// Linux XP2 RVA 0x2bf7450
OStream& operator<<(OStream& out, const GameCore::NamedRiverTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetNamedRiverDefinitions);
}

// Linux XP2 RVA 0x2bf7480
IStream& operator>>(IStream& in, GameCore::NamedRiverTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetNamedRiverDefinitions);
}

// Linux XP2 RVA 0x2bf74c0
OStream& operator<<(OStream& out, const GameCore::NamedVolcanoTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetNamedVolcanoDefinitions);
}

// Linux XP2 RVA 0x2bf74f0
IStream& operator>>(IStream& in, GameCore::NamedVolcanoTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetNamedVolcanoDefinitions);
}

// Linux XP2 RVA 0x2bf7530
OStream& operator<<(OStream& out, const GameCore::RandomEventTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetRandomEventDefinitions);
}

// Linux XP2 RVA 0x2bf7560
IStream& operator>>(IStream& in, GameCore::RandomEventTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetRandomEventDefinitions);
}

// Linux XP2 RVA 0x2bf7610
OStream& operator<<(OStream& out, const GameCore::DiscussionTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetDiscussionDefinitions);
}

// Linux XP2 RVA 0x2bf7640
IStream& operator>>(IStream& in, GameCore::DiscussionTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetDiscussionDefinitions);
}

// Linux XP2 RVA 0x2bf7680
OStream& operator<<(OStream& out, const GameCore::RockBandResultTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions);
}

// Linux XP2 RVA 0x2bf76b0
IStream& operator>>(IStream& in, GameCore::RockBandResultTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions);
}

// Linux XP2 RVA 0x2bf76f0
OStream& operator<<(OStream& out, const GameCore::DeforestationTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetDeforestationLevelDefinitions);
}

// Linux XP2 RVA 0x2bf7720
IStream& operator>>(IStream& in, GameCore::DeforestationTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetDeforestationLevelDefinitions);
}

// Linux XP2 RVA 0x2bf7760
OStream& operator<<(OStream& out, const GameCore::DeforestationEffectTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetDeforestationEffectDefinitions);
}

// Linux XP2 RVA 0x2bf7790
IStream& operator>>(IStream& in, GameCore::DeforestationEffectTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetDeforestationEffectDefinitions);
}

// Linux XP2 RVA 0x2bf77d0
OStream& operator<<(OStream& out, const GameCore::MinorCivBonusTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetMinorCivBonusDefinitions);
}

// Linux XP2 RVA 0x2bf7800
IStream& operator>>(IStream& in, GameCore::MinorCivBonusTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetMinorCivBonusDefinitions);
}

// Linux XP2 RVA 0x2d4ed30
OStream& operator<<(OStream& out, const GameCore::BuildingTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetBuildingDefinitions);
}

// Linux XP2 RVA 0x2d4ed60
IStream& operator>>(IStream& in, GameCore::BuildingTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetBuildingDefinitions);
}

// Linux XP2 RVA 0x2d4ec50
OStream& operator<<(OStream& out, const GameCore::UnitTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetUnitDefinitions);
}

// Linux XP2 RVA 0x2d4ec80
IStream& operator>>(IStream& in, GameCore::UnitTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetUnitDefinitions);
}

// Linux XP2 RVA 0x2d4ebe0
OStream& operator<<(OStream& out, const GameCore::DistrictTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetDistrictDefinitions);
}

// Linux XP2 RVA 0x2d4ec10
IStream& operator>>(IStream& in, GameCore::DistrictTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetDistrictDefinitions);
}

// Linux XP2 RVA 0x2d4f500
OStream& operator<<(OStream& out, const GameCore::ProjectTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetProjectDefinitions);
}

// Linux XP2 RVA 0x2d4f530
IStream& operator>>(IStream& in, GameCore::ProjectTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetProjectDefinitions);
}

// Linux XP2 RVA 0x2d4eb00
OStream& operator<<(OStream& out, const GameCore::AgendaTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetAgendaDefinitions);
}

// Linux XP2 RVA 0x2d4eb30
IStream& operator>>(IStream& in, GameCore::AgendaTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetAgendaDefinitions);
}

// Linux XP2 RVA 0x2d4f190
OStream& operator<<(OStream& out, const GameCore::GovernmentTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetGovernmentDefinitions);
}

// Linux XP2 RVA 0x2d4f1c0
IStream& operator>>(IStream& in, GameCore::GovernmentTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetGovernmentDefinitions);
}

// Linux XP2 RVA 0x2d4f200
OStream& operator<<(OStream& out, const GameCore::PolicyTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetPolicyDefinitions);
}

// Linux XP2 RVA 0x2d4f230
IStream& operator>>(IStream& in, GameCore::PolicyTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetPolicyDefinitions);
}

// Linux XP2 RVA 0x2d4f2d0
OStream& operator<<(OStream& out, const GameCore::UnitAbilityTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetUnitAbilityDefinitions);
}

// Linux XP2 RVA 0x2d4f300
IStream& operator>>(IStream& in, GameCore::UnitAbilityTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetUnitAbilityDefinitions);
}

// Linux XP2 RVA 0x2d4f420
OStream& operator<<(OStream& out, const GameCore::GreatWorkTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetGreatWorkDefinitions);
}

// Linux XP2 RVA 0x2d4f450
IStream& operator>>(IStream& in, GameCore::GreatWorkTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetGreatWorkDefinitions);
}

// Linux XP2 RVA 0x2d4f490
OStream& operator<<(OStream& out, const GameCore::QuestTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetQuestDefinitions);
}

// Linux XP2 RVA 0x2d4f4c0
IStream& operator>>(IStream& in, GameCore::QuestTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetQuestDefinitions);
}

// Linux XP2 RVA 0x2d4f650
OStream& operator<<(OStream& out, const GameCore::WMDTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetWMDDefinitions);
}

// Linux XP2 RVA 0x2d4f680
IStream& operator>>(IStream& in, GameCore::WMDTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetWMDDefinitions);
}

// Linux XP2 RVA 0x2d4f6c0
OStream& operator<<(OStream& out, const GameCore::AI::DiplomaticActions& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetDiplomaticActionDefinitions);
}

// Linux XP2 RVA 0x2d4f6f0
IStream& operator>>(IStream& in, GameCore::AI::DiplomaticActions& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetDiplomaticActionDefinitions);
}

// Linux XP2 RVA 0x2d4f810
OStream& operator<<(OStream& out, const GameCore::HappinessTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetHappinessDefinitions);
}

// Linux XP2 RVA 0x2d4f840
IStream& operator>>(IStream& in, GameCore::HappinessTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetHappinessDefinitions);
}

// Linux XP2 RVA 0x2d4f880
OStream& operator<<(OStream& out, const GameCore::UnitOperationTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetUnitOperationDefinitions);
}

// Linux XP2 RVA 0x2d4f8b0
IStream& operator>>(IStream& in, GameCore::UnitOperationTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetUnitOperationDefinitions);
}

// Linux XP2 RVA 0x2d4f8f0
OStream& operator<<(OStream& out, const GameCore::DiplomaticVisibilitySources& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions);
}

// Linux XP2 RVA 0x2d4f920
IStream& operator>>(IStream& in, GameCore::DiplomaticVisibilitySources& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions);
}

// Linux XP2 RVA 0x2d4f960
OStream& operator<<(OStream& out, const GameCore::CivilizationTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetCivilizationDefinitions);
}

// Linux XP2 RVA 0x2d4f990
IStream& operator>>(IStream& in, GameCore::CivilizationTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetCivilizationDefinitions);
}

// Linux XP2 RVA 0x2d502f0
OStream& operator<<(OStream& out, const GameCore::UnitPromotionClassTypes& value) {
    return WriteDefinition(out, value, GameCore::Definitions::GetUnitPromotionClassDefinitions);
}

// Linux XP2 RVA 0x2d50320
IStream& operator>>(IStream& in, GameCore::UnitPromotionClassTypes& value) {
    return ReadDefinition(in, value, GameCore::Definitions::GetUnitPromotionClassDefinitions);
}

} // namespace Serialization
