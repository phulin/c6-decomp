#include "GameCore/DiplomaticRelations/Reflection/Constants1.hpp"
#include "GameCore/Emergency/Reflection/Constants1.hpp"
#include "GameCore/Emergency/Reflection/DynamicData1.hpp"
#include "GameCore/Emergency/Reflection/Status1.hpp"
#include "GameCore/GameCulture/Reflection/CivicNode1.hpp"
#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"
#include "GameCore/GameHistoryManager/Reflection/Moment1.hpp"
#include "GameCore/GameNationalParks/Reflection/ParkData1.hpp"
#include "GameCore/GameReligion/Reflection/ReligionEntry1.hpp"
#include "GameCore/GameTechs/Reflection/TechNode1.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class T, class Field>
std::size_t field_offset(const T& obj, const Field& field) {
    return static_cast<std::size_t>(
        reinterpret_cast<const char*>(&field) - reinterpret_cast<const char*>(&obj));
}

void civic_node_lifetimes() {
    using GameCore::GameCulture::Reflection::CivicNode1;
    static_assert(sizeof(CivicNode1) == 0x8 + sizeof(eastl::vector<GameCore::CivicTypes>));

    CivicNode1 node;
    check(field_offset(node, node.m_eType) == 0x0 &&
          field_offset(node, node.m_xCost) == 0x4 &&
          field_offset(node, node.m_vPrereqs) == 0x8,
          "CivicNode1 layout matches DWARF");
    check(node.m_xCost == GameCore::FixedPoint{0} && node.m_vPrereqs.empty(),
          "default CivicNode1 zeroes cost and empties prereqs");

    node.m_eType = GameCore::CivicTypes{7};
    node.m_xCost = GameCore::FixedPoint{120};
    node.m_vPrereqs.push_back(GameCore::CivicTypes{2});
    node.m_vPrereqs.push_back(GameCore::CivicTypes{5});

    CivicNode1 copied(node);
    check(copied.m_eType == GameCore::CivicTypes{7} &&
          copied.m_xCost == GameCore::FixedPoint{120} &&
          copied.m_vPrereqs.size() == 2 &&
          copied.m_vPrereqs[0] == GameCore::CivicTypes{2} &&
          copied.m_vPrereqs[1] == GameCore::CivicTypes{5},
          "CivicNode1 copy constructor duplicates fields and prereqs");
    node.m_vPrereqs.clear();
    check(copied.m_vPrereqs.size() == 2, "CivicNode1 copy owns independent prereq vector");

    CivicNode1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_eType == GameCore::CivicTypes{7} &&
          copy_assigned.m_xCost == GameCore::FixedPoint{120} &&
          copy_assigned.m_vPrereqs.size() == 2,
          "CivicNode1 copy assignment duplicates fields and prereqs");

    CivicNode1 moved(std::move(copied));
    check(moved.m_eType == GameCore::CivicTypes{7} &&
          moved.m_xCost == GameCore::FixedPoint{120} &&
          moved.m_vPrereqs.size() == 2 && copied.m_vPrereqs.empty(),
          "CivicNode1 move constructor transfers prereq vector");

    CivicNode1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_eType == GameCore::CivicTypes{7} &&
          move_assigned.m_xCost == GameCore::FixedPoint{120} &&
          move_assigned.m_vPrereqs.size() == 2 && moved.m_vPrereqs.empty(),
          "CivicNode1 move assignment transfers prereq vector");
}

void timeline_entry_lifetimes() {
    using GameCore::GameGreatPeople::Reflection::TimelineEntry1;
    static_assert(sizeof(TimelineEntry1) == 0x40);

    TimelineEntry1 entry;
    check(field_offset(entry, entry.m_eIndividual) == 0x0 &&
          field_offset(entry, entry.m_eClass) == 0x4 &&
          field_offset(entry, entry.m_eEra) == 0x8 &&
          field_offset(entry, entry.m_iCost) == 0xc &&
          field_offset(entry, entry.m_eClaimant) == 0x10 &&
          field_offset(entry, entry.m_iTurnGranted) == 0x14 &&
          field_offset(entry, entry.m_sActionNameText) == 0x18 &&
          field_offset(entry, entry.m_sActionUsageText) == 0x20 &&
          field_offset(entry, entry.m_sActionEffectText) == 0x28 &&
          field_offset(entry, entry.m_sPassiveNameText) == 0x30 &&
          field_offset(entry, entry.m_sPassiveEffectText) == 0x38,
          "TimelineEntry1 layout matches DWARF");
    check(entry.m_sActionNameText.GetLength() == 0 &&
          entry.m_sActionUsageText.GetLength() == 0 &&
          entry.m_sActionEffectText.GetLength() == 0 &&
          entry.m_sPassiveNameText.GetLength() == 0 &&
          entry.m_sPassiveEffectText.GetLength() == 0,
          "default TimelineEntry1 constructs empty text strings");

    entry.m_eIndividual = GameCore::GreatPersonIndividualTypes{11};
    entry.m_eClass = GameCore::GreatPersonClassTypes{3};
    entry.m_eEra = GameCore::EraTypes{2};
    entry.m_iCost = 240;
    entry.m_eClaimant = GameCore::PlayerTypes{1};
    entry.m_iTurnGranted = 55;
    entry.m_sActionNameText = "ActionName";
    entry.m_sActionUsageText = "ActionUsage";
    entry.m_sActionEffectText = "ActionEffect";
    entry.m_sPassiveNameText = "PassiveName";
    entry.m_sPassiveEffectText = "PassiveEffect";

    TimelineEntry1 copied(entry);
    check(copied.m_eIndividual == GameCore::GreatPersonIndividualTypes{11} &&
          copied.m_eClass == GameCore::GreatPersonClassTypes{3} &&
          copied.m_eEra == GameCore::EraTypes{2} &&
          copied.m_iCost == 240 &&
          copied.m_eClaimant == GameCore::PlayerTypes{1} &&
          copied.m_iTurnGranted == 55 &&
          copied.m_sActionNameText == "ActionName" &&
          copied.m_sActionUsageText == "ActionUsage" &&
          copied.m_sActionEffectText == "ActionEffect" &&
          copied.m_sPassiveNameText == "PassiveName" &&
          copied.m_sPassiveEffectText == "PassiveEffect",
          "TimelineEntry1 copy constructor duplicates all fields");
    entry.m_sActionNameText.Empty();
    check(copied.m_sActionNameText == "ActionName",
          "TimelineEntry1 copy owns independent string storage");

    TimelineEntry1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_iCost == 240 &&
          copy_assigned.m_sPassiveEffectText == "PassiveEffect",
          "TimelineEntry1 copy assignment duplicates all fields");

    TimelineEntry1 moved(std::move(copied));
    check(moved.m_sActionNameText == "ActionName" &&
          moved.m_sPassiveEffectText == "PassiveEffect" &&
          copied.m_sActionNameText.GetLength() == 0 &&
          copied.m_sPassiveEffectText.GetLength() == 0,
          "TimelineEntry1 move constructor transfers string ownership");

    TimelineEntry1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_iTurnGranted == 55 &&
          move_assigned.m_sActionEffectText == "ActionEffect" &&
          moved.m_sActionEffectText.GetLength() == 0,
          "TimelineEntry1 move assignment transfers string ownership");
}

void moment_lifetimes() {
    using GameCore::GameHistoryManager::Reflection::Moment1;
    static_assert(sizeof(Moment1) == 0x28 + sizeof(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>>) + sizeof(String::Basic));

    Moment1 moment;
    check(field_offset(moment, moment.m_eTypeHash) == 0x0 &&
          field_offset(moment, moment.m_eActingPlayerID) == 0x4 &&
          field_offset(moment, moment.m_kActionPlot) == 0x8 &&
          field_offset(moment, moment.m_iTurn) == 0x10 &&
          field_offset(moment, moment.m_eGameEra) == 0x14 &&
          field_offset(moment, moment.m_iID) == 0x18 &&
          field_offset(moment, moment.m_iEraScore) == 0x1c &&
          field_offset(moment, moment.m_bHasEverBeenCommemorated) == 0x20 &&
          field_offset(moment, moment.m_vExtraData) == 0x28 &&
          field_offset(moment, moment.m_kInstanceDescription) == 0x28 + sizeof(moment.m_vExtraData),
          "Moment1 layout matches DWARF");
    check(moment.m_kActionPlot == GameCore::PlotCoord::Default() &&
          moment.m_vExtraData.empty() &&
          moment.m_kInstanceDescription.GetLength() == 0,
          "default Moment1 sets invalid plot coord, empty vector, and empty description");

    moment.m_eTypeHash = GameCore::MomentTypes{42};
    moment.m_eActingPlayerID = GameCore::PlayerTypes{2};
    moment.m_kActionPlot = GameCore::PlotCoord::FromXY(14, 9);
    moment.m_iTurn = 80;
    moment.m_eGameEra = GameCore::EraTypes{4};
    moment.m_iID = 99;
    moment.m_iEraScore = 3;
    moment.m_bHasEverBeenCommemorated = true;
    moment.m_vExtraData.push_back({GameCore::MomentDataTypes{1}, 17});
    moment.m_kInstanceDescription = "Founded a city";

    Moment1 copied(moment);
    check(copied.m_eTypeHash == GameCore::MomentTypes{42} &&
          copied.m_eActingPlayerID == GameCore::PlayerTypes{2} &&
          copied.m_kActionPlot == GameCore::PlotCoord{14, 9} &&
          copied.m_iTurn == 80 &&
          copied.m_eGameEra == GameCore::EraTypes{4} &&
          copied.m_iID == 99 &&
          copied.m_iEraScore == 3 &&
          copied.m_bHasEverBeenCommemorated &&
          copied.m_vExtraData.size() == 1 &&
          copied.m_vExtraData[0].second == 17 &&
          copied.m_kInstanceDescription == "Founded a city",
          "Moment1 copy constructor duplicates all fields");
    moment.m_vExtraData.clear();
    moment.m_kInstanceDescription.Empty();
    check(copied.m_vExtraData.size() == 1 &&
          copied.m_kInstanceDescription == "Founded a city",
          "Moment1 copy owns independent extra data and description");

    Moment1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_iID == 99 && copy_assigned.m_vExtraData.size() == 1 &&
          copy_assigned.m_kInstanceDescription == "Founded a city",
          "Moment1 copy assignment duplicates all fields");

    Moment1 moved(std::move(copied));
    check(moved.m_iID == 99 && moved.m_vExtraData.size() == 1 &&
          moved.m_kInstanceDescription == "Founded a city" &&
          copied.m_vExtraData.empty() && copied.m_kInstanceDescription.GetLength() == 0,
          "Moment1 move constructor transfers vector and string");

    Moment1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_iEraScore == 3 && move_assigned.m_vExtraData.size() == 1 &&
          move_assigned.m_kInstanceDescription == "Founded a city" &&
          moved.m_vExtraData.empty() && moved.m_kInstanceDescription.GetLength() == 0,
          "Moment1 move assignment transfers vector and string");
}

void tech_node_lifetimes() {
    using GameCore::GameTechs::Reflection::TechNode1;
    static_assert(sizeof(TechNode1) == 0x8 + sizeof(eastl::vector<GameCore::TechTypes>));

    TechNode1 node;
    check(field_offset(node, node.m_eType) == 0x0 &&
          field_offset(node, node.m_xCost) == 0x4 &&
          field_offset(node, node.m_vPrereqs) == 0x8,
          "TechNode1 layout matches DWARF");
    check(node.m_xCost == GameCore::FixedPoint{0} && node.m_vPrereqs.empty(),
          "default TechNode1 zeroes cost and empties prereqs");

    node.m_eType = GameCore::TechTypes{9};
    node.m_xCost = GameCore::FixedPoint{250};
    node.m_vPrereqs.push_back(GameCore::TechTypes{1});

    TechNode1 copied(node);
    check(copied.m_eType == GameCore::TechTypes{9} &&
          copied.m_xCost == GameCore::FixedPoint{250} &&
          copied.m_vPrereqs.size() == 1 &&
          copied.m_vPrereqs[0] == GameCore::TechTypes{1},
          "TechNode1 copy constructor duplicates fields and prereqs");
    node.m_vPrereqs.clear();
    check(copied.m_vPrereqs.size() == 1, "TechNode1 copy owns independent prereq vector");

    TechNode1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_eType == GameCore::TechTypes{9} &&
          copy_assigned.m_vPrereqs.size() == 1,
          "TechNode1 copy assignment duplicates fields and prereqs");

    TechNode1 moved(std::move(copied));
    check(moved.m_eType == GameCore::TechTypes{9} &&
          moved.m_vPrereqs.size() == 1 && copied.m_vPrereqs.empty(),
          "TechNode1 move constructor transfers prereq vector");

    TechNode1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_xCost == GameCore::FixedPoint{250} &&
          move_assigned.m_vPrereqs.size() == 1 && moved.m_vPrereqs.empty(),
          "TechNode1 move assignment transfers prereq vector");
}

void diplomatic_constants_lifetimes() {
    using GameCore::DiplomaticRelations::Reflection::Constants1;
    static_assert(sizeof(Constants1) == 0x18);

    Constants1 constants;
    check(field_offset(constants, constants.m_eAlliance) == 0x0 &&
          field_offset(constants, constants.m_iLevel) == 0x4 &&
          field_offset(constants, constants.m_sAllEffectsText) == 0x8 &&
          field_offset(constants, constants.m_sSingleEffectsText) == 0x10,
          "DiplomaticRelations Constants1 layout matches DWARF");
    check(constants.m_sAllEffectsText.GetLength() == 0 &&
          constants.m_sSingleEffectsText.GetLength() == 0,
          "default DiplomaticRelations Constants1 constructs empty strings");

    constants.m_eAlliance = GameCore::AllianceTypes{3};
    constants.m_iLevel = 2;
    constants.m_sAllEffectsText = "AllEffects";
    constants.m_sSingleEffectsText = "SingleEffects";

    Constants1 copied(constants);
    check(copied.m_eAlliance == GameCore::AllianceTypes{3} &&
          copied.m_iLevel == 2 &&
          copied.m_sAllEffectsText == "AllEffects" &&
          copied.m_sSingleEffectsText == "SingleEffects",
          "DiplomaticRelations Constants1 copy constructor duplicates all fields");
    constants.m_sAllEffectsText.Empty();
    check(copied.m_sAllEffectsText == "AllEffects",
          "DiplomaticRelations Constants1 copy owns independent string storage");

    Constants1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_iLevel == 2 &&
          copy_assigned.m_sSingleEffectsText == "SingleEffects",
          "DiplomaticRelations Constants1 copy assignment duplicates all fields");

    Constants1 moved(std::move(copied));
    check(moved.m_sAllEffectsText == "AllEffects" &&
          moved.m_sSingleEffectsText == "SingleEffects" &&
          copied.m_sAllEffectsText.GetLength() == 0 &&
          copied.m_sSingleEffectsText.GetLength() == 0,
          "DiplomaticRelations Constants1 move constructor transfers string storage");

    Constants1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_eAlliance == GameCore::AllianceTypes{3} &&
          move_assigned.m_sAllEffectsText == "AllEffects" &&
          moved.m_sAllEffectsText.GetLength() == 0,
          "DiplomaticRelations Constants1 move assignment transfers string storage");
}

void park_data_lifetimes() {
    using GameCore::GameNationalParks::Reflection::ParkData1;
    static_assert(sizeof(ParkData1) == 0x8 + sizeof(eastl::vector<int>) + sizeof(GameCore::NationalParkID) + sizeof(String::Basic));

    ParkData1 park;
    check(field_offset(park, park.m_eFounder) == 0x0 &&
          field_offset(park, park.m_iTurnFounded) == 0x4 &&
          field_offset(park, park.m_aPlotIndices) == 0x8 &&
          field_offset(park, park.m_kID) == 0x8 + sizeof(park.m_aPlotIndices) &&
          field_offset(park, park.m_szName) == 0x8 + sizeof(park.m_aPlotIndices) + sizeof(park.m_kID),
          "ParkData1 layout matches DWARF");
    check(park.m_aPlotIndices.empty() &&
          park.m_kID.GetType() == GameCore::Player::ComponentID::GAME_NATIONALPARKS &&
          park.m_kID.IsInvalid() &&
          park.m_szName.GetLength() == 0,
          "default ParkData1 sets NationalParkID type, empty plot vector, and empty name");

    park.m_eFounder = GameCore::PlayerTypes{4};
    park.m_iTurnFounded = 140;
    park.m_aPlotIndices = {101, 102, 103, 104};
    park.m_kID = GameCore::NationalParkID(GameCore::PlayerTypes{4}, 12);
    park.m_szName = "Yosemite";

    ParkData1 copied(park);
    check(copied.m_eFounder == GameCore::PlayerTypes{4} &&
          copied.m_iTurnFounded == 140 &&
          copied.m_aPlotIndices.size() == 4 &&
          copied.m_aPlotIndices[3] == 104 &&
          copied.m_kID == GameCore::NationalParkID(GameCore::PlayerTypes{4}, 12) &&
          copied.m_szName == "Yosemite",
          "ParkData1 copy constructor duplicates all fields");
    park.m_aPlotIndices.clear();
    park.m_szName.Empty();
    check(copied.m_aPlotIndices.size() == 4 && copied.m_szName == "Yosemite",
          "ParkData1 copy owns independent vector and name");

    ParkData1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_iTurnFounded == 140 &&
          copy_assigned.m_aPlotIndices.size() == 4 &&
          copy_assigned.m_szName == "Yosemite",
          "ParkData1 copy assignment duplicates all fields");

    ParkData1 moved(std::move(copied));
    check(moved.m_aPlotIndices.size() == 4 && moved.m_szName == "Yosemite" &&
          copied.m_aPlotIndices.empty() && copied.m_szName.GetLength() == 0,
          "ParkData1 move constructor transfers vector and name");

    ParkData1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_kID == GameCore::NationalParkID(GameCore::PlayerTypes{4}, 12) &&
          move_assigned.m_aPlotIndices.size() == 4 &&
          move_assigned.m_szName == "Yosemite" &&
          moved.m_aPlotIndices.empty() && moved.m_szName.GetLength() == 0,
          "ParkData1 move assignment transfers vector and name");
}

void religion_entry_lifetimes() {
    using GameCore::GameReligion::Reflection::ReligionEntry1;
    static_assert(sizeof(ReligionEntry1) == 0x18 + sizeof(GameCore::GameReligion::BeliefList));

    ReligionEntry1 entry;
    check(field_offset(entry, entry.m_eReligion) == 0x0 &&
          field_offset(entry, entry.m_eFounder) == 0x4 &&
          field_offset(entry, entry.m_iTurnFounded) == 0x8 &&
          field_offset(entry, entry.m_szCustomName) == 0x10 &&
          field_offset(entry, entry.m_Beliefs) == 0x18,
          "ReligionEntry1 layout matches DWARF");
    check(entry.m_szCustomName.GetLength() == 0 && entry.m_Beliefs.empty(),
          "default ReligionEntry1 constructs empty name and belief vector");

    entry.m_eReligion = GameCore::ReligionTypes{6};
    entry.m_eFounder = GameCore::PlayerTypes{3};
    entry.m_iTurnFounded = 64;
    entry.m_szCustomName = "CustomFaith";
    entry.m_Beliefs.push_back(GameCore::BeliefTypes{10});
    entry.m_Beliefs.push_back(GameCore::BeliefTypes{22});

    ReligionEntry1 copied(entry);
    check(copied.m_eReligion == GameCore::ReligionTypes{6} &&
          copied.m_eFounder == GameCore::PlayerTypes{3} &&
          copied.m_iTurnFounded == 64 &&
          copied.m_szCustomName == "CustomFaith" &&
          copied.m_Beliefs.size() == 2 &&
          copied.m_Beliefs[1] == GameCore::BeliefTypes{22},
          "ReligionEntry1 copy constructor duplicates all fields");
    entry.m_szCustomName.Empty();
    entry.m_Beliefs.clear();
    check(copied.m_szCustomName == "CustomFaith" && copied.m_Beliefs.size() == 2,
          "ReligionEntry1 copy owns independent name and beliefs");

    ReligionEntry1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_iTurnFounded == 64 &&
          copy_assigned.m_szCustomName == "CustomFaith" &&
          copy_assigned.m_Beliefs.size() == 2,
          "ReligionEntry1 copy assignment duplicates all fields");

    ReligionEntry1 moved(std::move(copied));
    check(moved.m_szCustomName == "CustomFaith" && moved.m_Beliefs.size() == 2 &&
          copied.m_szCustomName.GetLength() == 0 && copied.m_Beliefs.empty(),
          "ReligionEntry1 move constructor transfers name and beliefs");

    ReligionEntry1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_eReligion == GameCore::ReligionTypes{6} &&
          move_assigned.m_szCustomName == "CustomFaith" &&
          move_assigned.m_Beliefs.size() == 2 &&
          moved.m_szCustomName.GetLength() == 0 && moved.m_Beliefs.empty(),
          "ReligionEntry1 move assignment transfers name and beliefs");
}

void emergency_status_lifetimes() {
    using GameCore::Emergency::Reflection::Status1;
    static_assert(sizeof(Status1) == 0x50);

    Status1 status;
    check(field_offset(status, status.m_bGoalCompleted) == 0x0 &&
          field_offset(status, status.m_iPlayerScores) == 0x18 &&
          field_offset(status, status.m_iPlayerTiers) == 0x30 &&
          field_offset(status, status.m_bSuccess) == 0x48 &&
          field_offset(status, status.turnsleft) == 0x4c,
          "Emergency Status1 layout matches DWARF");
    check(status.m_bGoalCompleted.empty() &&
          status.m_iPlayerScores.empty() &&
          status.m_iPlayerTiers.empty(),
          "default Emergency Status1 constructs empty vectors");

    status.m_bGoalCompleted.push_back(true);
    status.m_bGoalCompleted.push_back(false);
    status.m_iPlayerScores.push_back(30);
    status.m_iPlayerTiers.push_back(2);
    status.m_bSuccess = true;
    status.turnsleft = 15;

    Status1 copied(status);
    check(copied.m_bGoalCompleted.size() == 2 &&
          copied.m_bGoalCompleted[0] && !copied.m_bGoalCompleted[1] &&
          copied.m_iPlayerScores.size() == 1 && copied.m_iPlayerScores[0] == 30 &&
          copied.m_iPlayerTiers.size() == 1 && copied.m_iPlayerTiers[0] == 2 &&
          copied.m_bSuccess && copied.turnsleft == 15,
          "Emergency Status1 copy constructor duplicates all fields");
    status.m_bGoalCompleted.clear();
    check(copied.m_bGoalCompleted.size() == 2,
          "Emergency Status1 copy owns independent vector storage");

    Status1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_bGoalCompleted.size() == 2 &&
          copy_assigned.m_iPlayerScores[0] == 30 &&
          copy_assigned.m_bSuccess && copy_assigned.turnsleft == 15,
          "Emergency Status1 copy assignment duplicates all fields");

    Status1 moved(std::move(copied));
    check(moved.m_bGoalCompleted.size() == 2 &&
          moved.m_iPlayerScores.size() == 1 &&
          moved.m_iPlayerTiers.size() == 1 &&
          copied.m_bGoalCompleted.empty() &&
          copied.m_iPlayerScores.empty() &&
          copied.m_iPlayerTiers.empty(),
          "Emergency Status1 move constructor transfers vector storage");

    Status1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_bGoalCompleted.size() == 2 &&
          move_assigned.turnsleft == 15 &&
          moved.m_bGoalCompleted.empty(),
          "Emergency Status1 move assignment transfers vector storage");
}

void emergency_dynamic_data_lifetimes() {
    using GameCore::Emergency::Reflection::DynamicData1;
    static_assert(sizeof(DynamicData1) == 0x68);

    DynamicData1 data;
    check(field_offset(data, data.m_eMembers) == 0x0 &&
          field_offset(data, data.m_sGoalNames) == 0x18 &&
          field_offset(data, data.m_sTargetGoalNames) == 0x30 &&
          field_offset(data, data.m_eCaresAbout) == 0x48 &&
          field_offset(data, data.m_bStarted) == 0x60,
          "Emergency DynamicData1 layout matches DWARF");
    check(data.m_eMembers.empty() &&
          data.m_sGoalNames.empty() &&
          data.m_sTargetGoalNames.empty() &&
          data.m_eCaresAbout.empty(),
          "default Emergency DynamicData1 constructs empty vectors");

    data.m_eMembers.push_back(GameCore::PlayerTypes{1});
    data.m_sGoalNames.push_back(String::Basic("CaptureCity"));
    data.m_sTargetGoalNames.push_back(String::Basic("DefendCity"));
    data.m_eCaresAbout.push_back(GameCore::PlayerTypes{2});
    data.m_bStarted = true;

    DynamicData1 copied(data);
    check(copied.m_eMembers.size() == 1 && copied.m_eMembers[0] == GameCore::PlayerTypes{1} &&
          copied.m_sGoalNames.size() == 1 && copied.m_sGoalNames[0] == "CaptureCity" &&
          copied.m_sTargetGoalNames.size() == 1 && copied.m_sTargetGoalNames[0] == "DefendCity" &&
          copied.m_eCaresAbout.size() == 1 && copied.m_eCaresAbout[0] == GameCore::PlayerTypes{2} &&
          copied.m_bStarted,
          "Emergency DynamicData1 copy constructor duplicates all fields");
    data.m_sGoalNames.clear();
    check(copied.m_sGoalNames.size() == 1 && copied.m_sGoalNames[0] == "CaptureCity",
          "Emergency DynamicData1 copy owns independent string vector storage");

    DynamicData1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_sGoalNames.size() == 1 &&
          copy_assigned.m_sTargetGoalNames[0] == "DefendCity" &&
          copy_assigned.m_bStarted,
          "Emergency DynamicData1 copy assignment duplicates all fields");

    DynamicData1 moved(std::move(copied));
    check(moved.m_eMembers.size() == 1 &&
          moved.m_sGoalNames.size() == 1 &&
          moved.m_sTargetGoalNames.size() == 1 &&
          moved.m_eCaresAbout.size() == 1 &&
          copied.m_eMembers.empty() &&
          copied.m_sGoalNames.empty() &&
          copied.m_sTargetGoalNames.empty() &&
          copied.m_eCaresAbout.empty(),
          "Emergency DynamicData1 move constructor transfers vector storage");

    DynamicData1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_sGoalNames.size() == 1 &&
          move_assigned.m_sGoalNames[0] == "CaptureCity" &&
          moved.m_sGoalNames.empty(),
          "Emergency DynamicData1 move assignment transfers vector storage");
}

void emergency_constants_lifetimes() {
    using GameCore::Emergency::Reflection::Constants1;
    static_assert(sizeof(Constants1) == 0x120);

    Constants1 constants;
    check(field_offset(constants, constants.m_eTarget) == 0x0 &&
          field_offset(constants, constants.m_eEmergency) == 0x4 &&
          field_offset(constants, constants.m_sMemberRewardText) == 0x8 &&
          field_offset(constants, constants.m_sMemberRewardTextFirst) == 0x20 &&
          field_offset(constants, constants.m_sMemberRewardTextTop) == 0x38 &&
          field_offset(constants, constants.m_sMemberRewardTextBottom) == 0x50 &&
          field_offset(constants, constants.m_sMemberRewardTextExtra) == 0x68 &&
          field_offset(constants, constants.m_sTargetRewardText) == 0x80 &&
          field_offset(constants, constants.m_sExtraRewards) == 0x98 &&
          field_offset(constants, constants.m_sBuffText) == 0xa0 &&
          field_offset(constants, constants.m_sExtraBuffs) == 0xb8 &&
          field_offset(constants, constants.m_sCrisisName) == 0xc0 &&
          field_offset(constants, constants.m_sFlavor) == 0xc8 &&
          field_offset(constants, constants.m_sTypeDescriptionTentative) == 0xd0 &&
          field_offset(constants, constants.m_sTypeDescription) == 0xd8 &&
          field_offset(constants, constants.m_sTypeDescriptionShort) == 0xe0 &&
          field_offset(constants, constants.m_sGoalDescription) == 0xe8 &&
          field_offset(constants, constants.m_sShortGoalDescription) == 0xf0 &&
          field_offset(constants, constants.m_sTargetShortGoalDescription) == 0xf8 &&
          field_offset(constants, constants.m_sCityName) == 0x100 &&
          field_offset(constants, constants.m_sScoreSourcesText) == 0x108,
          "Emergency Constants1 layout matches DWARF");
    check(constants.m_sMemberRewardText.empty() &&
          constants.m_sMemberRewardTextFirst.empty() &&
          constants.m_sMemberRewardTextTop.empty() &&
          constants.m_sMemberRewardTextBottom.empty() &&
          constants.m_sMemberRewardTextExtra.empty() &&
          constants.m_sTargetRewardText.empty() &&
          constants.m_sExtraRewards.GetLength() == 0 &&
          constants.m_sBuffText.empty() &&
          constants.m_sExtraBuffs.GetLength() == 0 &&
          constants.m_sCrisisName.GetLength() == 0 &&
          constants.m_sFlavor.GetLength() == 0 &&
          constants.m_sTypeDescriptionTentative.GetLength() == 0 &&
          constants.m_sTypeDescription.GetLength() == 0 &&
          constants.m_sTypeDescriptionShort.GetLength() == 0 &&
          constants.m_sGoalDescription.GetLength() == 0 &&
          constants.m_sShortGoalDescription.GetLength() == 0 &&
          constants.m_sTargetShortGoalDescription.GetLength() == 0 &&
          constants.m_sCityName.GetLength() == 0 &&
          constants.m_sScoreSourcesText.empty(),
          "default Emergency Constants1 constructs empty vectors and strings");

    constants.m_eTarget = GameCore::PlayerTypes{5};
    constants.m_eEmergency = GameCore::EmergencyTypes{2};
    constants.m_sMemberRewardText.push_back(String::Basic("Reward"));
    constants.m_sMemberRewardTextFirst.push_back(String::Basic("First"));
    constants.m_sMemberRewardTextTop.push_back(String::Basic("Top"));
    constants.m_sMemberRewardTextBottom.push_back(String::Basic("Bottom"));
    constants.m_sMemberRewardTextExtra.push_back(String::Basic("Extra"));
    constants.m_sTargetRewardText.push_back(String::Basic("TargetReward"));
    constants.m_sExtraRewards = "ExtraRewards";
    constants.m_sBuffText.push_back(String::Basic("Buff"));
    constants.m_sExtraBuffs = "ExtraBuffs";
    constants.m_sCrisisName = "MilitaryEmergency";
    constants.m_sFlavor = "Flavor";
    constants.m_sTypeDescriptionTentative = "Tentative";
    constants.m_sTypeDescription = "TypeDesc";
    constants.m_sTypeDescriptionShort = "ShortDesc";
    constants.m_sGoalDescription = "GoalDesc";
    constants.m_sShortGoalDescription = "ShortGoal";
    constants.m_sTargetShortGoalDescription = "TargetShortGoal";
    constants.m_sCityName = "Capital";
    constants.m_sScoreSourcesText.push_back(String::Basic("ScoreSource"));

    Constants1 copied(constants);
    check(copied.m_eTarget == GameCore::PlayerTypes{5} &&
          copied.m_eEmergency == GameCore::EmergencyTypes{2} &&
          copied.m_sMemberRewardText.size() == 1 && copied.m_sMemberRewardText[0] == "Reward" &&
          copied.m_sMemberRewardTextFirst[0] == "First" &&
          copied.m_sMemberRewardTextTop[0] == "Top" &&
          copied.m_sMemberRewardTextBottom[0] == "Bottom" &&
          copied.m_sMemberRewardTextExtra[0] == "Extra" &&
          copied.m_sTargetRewardText[0] == "TargetReward" &&
          copied.m_sExtraRewards == "ExtraRewards" &&
          copied.m_sBuffText[0] == "Buff" &&
          copied.m_sExtraBuffs == "ExtraBuffs" &&
          copied.m_sCrisisName == "MilitaryEmergency" &&
          copied.m_sFlavor == "Flavor" &&
          copied.m_sTypeDescriptionTentative == "Tentative" &&
          copied.m_sTypeDescription == "TypeDesc" &&
          copied.m_sTypeDescriptionShort == "ShortDesc" &&
          copied.m_sGoalDescription == "GoalDesc" &&
          copied.m_sShortGoalDescription == "ShortGoal" &&
          copied.m_sTargetShortGoalDescription == "TargetShortGoal" &&
          copied.m_sCityName == "Capital" &&
          copied.m_sScoreSourcesText.size() == 1 && copied.m_sScoreSourcesText[0] == "ScoreSource",
          "Emergency Constants1 copy constructor duplicates all fields");
    constants.m_sMemberRewardText.clear();
    constants.m_sCrisisName.Empty();
    check(copied.m_sMemberRewardText.size() == 1 &&
          copied.m_sCrisisName == "MilitaryEmergency",
          "Emergency Constants1 copy owns independent storage");

    Constants1 copy_assigned;
    copy_assigned = copied;
    check(copy_assigned.m_sCityName == "Capital" &&
          copy_assigned.m_sScoreSourcesText.size() == 1 &&
          copy_assigned.m_sScoreSourcesText[0] == "ScoreSource",
          "Emergency Constants1 copy assignment duplicates all fields");

    Constants1 moved(std::move(copied));
    check(moved.m_sCrisisName == "MilitaryEmergency" &&
          moved.m_sScoreSourcesText.size() == 1 &&
          copied.m_sCrisisName.GetLength() == 0 &&
          copied.m_sScoreSourcesText.empty(),
          "Emergency Constants1 move constructor transfers vectors and strings");

    Constants1 move_assigned;
    move_assigned = std::move(moved);
    check(move_assigned.m_eTarget == GameCore::PlayerTypes{5} &&
          move_assigned.m_sCityName == "Capital" &&
          move_assigned.m_sScoreSourcesText.size() == 1 &&
          moved.m_sCityName.GetLength() == 0 &&
          moved.m_sScoreSourcesText.empty(),
          "Emergency Constants1 move assignment transfers vectors and strings");
}

} // namespace

int main() {
    try {
        civic_node_lifetimes();
        timeline_entry_lifetimes();
        moment_lifetimes();
        tech_node_lifetimes();
        diplomatic_constants_lifetimes();
        park_data_lifetimes();
        religion_entry_lifetimes();
        emergency_status_lifetimes();
        emergency_dynamic_data_lifetimes();
        emergency_constants_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
