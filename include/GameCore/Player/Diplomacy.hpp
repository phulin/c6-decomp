#pragma once

#include "FAutoArchive.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Simulation/Diplomacy/PlayerRecords.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <EASTL/vector.h>
#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <span>
#include <utility>
#include <vector>

namespace Simulation::CityRangeAttack { struct Manager; }
namespace GameCore::City { struct Religion; }
namespace GameCore::Game { struct Religion; }
namespace Simulation::CityTransfer { struct World; }
namespace GameCore::AI { struct Diplomatic; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Game::Gossip { struct Manager; }
namespace Simulation::Contact { struct Manager; struct VisibilitySource; }
namespace GameCore::Diplomacy { struct Manager; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation { struct WorkerCityID; }
namespace Simulation::Deals { struct Treaties; }

namespace Simulation::Diplomacy {

struct DiplomacyState;
struct Fields;
struct ProposalEffects;
struct WarContext;
struct DiplomaticActions;
struct WarFailure;

} // namespace Simulation::Diplomacy

namespace GameCore::Player {

struct Diplomacy {
    Diplomacy(Simulation::ArchiveSync* sync = nullptr);
    FAutoArchiveClassContainer<Diplomacy> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoVariable<std::array<int, 64>, Diplomacy> m_diplomaticVisibility{"m_diplomaticVisibility", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_visibilitySource{"m_visibilitySource", m_syncArchive};
    FAutoVariable<std::map<int, std::map<Simulation::Diplomacy::Id, Simulation::Diplomacy::Id>>, Diplomacy> m_GossipReportMap{"m_GossipReportMap", m_syncArchive};
    FAutoVariable<std::vector<Simulation::Diplomacy::VisibilityAddition>, Diplomacy> m_aDynamicBonuses{"m_aDynamicBonuses", m_syncArchive};
    FAutoVariable<std::array<bool, 64>, Diplomacy> m_bHadFriendlyMeeting{"m_bHadFriendlyMeeting", m_syncArchive};
    FAutoVariable<std::array<bool, 64>, Diplomacy> m_bHasDelegation{"m_bHasDelegation", m_syncArchive};
    FAutoVariable<std::array<bool, 64>, Diplomacy> m_bHasEmbassy{"m_bHasEmbassy", m_syncArchive};
    FAutoVariable<bool, Diplomacy> m_bCanEnforceBorders{"m_bCanEnforceBorders", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iOpenBordersFromCount{"m_iOpenBordersFromCount", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iOpenBordersEndedTurn{"m_iOpenBordersEndedTurn", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iDenounced{"m_iDenounced", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iCitiesRazed{"m_iCitiesRazed", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iCitiesLiberated{"m_iCitiesLiberated", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iTilesCultureBombed{"m_iTilesCultureBombed", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iNukesUsedAgainstYou{"m_iNukesUsedAgainstYou", m_syncArchive};
    FAutoVariable<std::array<bool, 64>, Diplomacy> m_bConvertedCity{"m_bConvertedCity", m_syncArchive};
    FAutoVariable<std::array<bool, 64>, Diplomacy> m_bOccupiesOriginalCity{"m_bOccupiesOriginalCity", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iOfferedDeal{"m_iOfferedDeal", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iWarWeariness{"m_iWarWeariness", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iWarmongerModifier{"m_iWarmongerModifier", m_syncArchive};
    FAutoVariable<std::array<int, 64>, Diplomacy> m_iEraPlayerMet{"m_iEraPlayerMet", m_syncArchive};
    FAutoVariable<std::vector<int>, Diplomacy> m_aYieldPerDelegation{"m_aYieldPerDelegation", m_syncArchive};
    FAutoVariable<std::vector<int>, Diplomacy> m_aYieldPerEmbassy{"m_aYieldPerEmbassy", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iEnemyWarWearinessMultiplier{"m_iEnemyWarWearinessMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iDomesticWarWearinessMultiplier{"m_iDomesticWarWearinessMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iOverallWarWearinessMultiplier{"m_iOverallWarWearinessMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iJointWarExperienceRange{"m_iJointWarExperienceRange", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iJointWarPlunderMultiplier{"m_iJointWarPlunderMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iAlliedWarWarmongerDiscount{"m_iAlliedWarWarmongerDiscount", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iMaxWarmongerPercent{"m_iMaxWarmongerPercent", m_syncArchive, INT32_MAX};
    FAutoVariable<int, Diplomacy> m_iAlliancePointsForModifier{"m_iAlliancePointsForModifier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iAlliancePointsForTradeModifier{"m_iAlliancePointsForTradeModifier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iAlliancePointsForCommonEnemyModifier{"m_iAlliancePointsForCommonEnemyModifier", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Diplomacy> m_xWarmongerScalingMultiplier{"m_xWarmongerScalingMultiplier", m_syncArchive, FixedPointT<8>(1)};
    FAutoVariable<bool, Diplomacy> m_bNoOccupationPenalties{"m_bNoOccupationPenalties", m_syncArchive};
    FAutoVariable<bool, Diplomacy> m_bAllAlliancesProvideSharedVis{"m_bAllAlliancesProvideSharedVis", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iGrievanceGenerationModifier{"m_iGrievanceGenerationModifier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iGrievanceDecayModifier{"m_iGrievanceDecayModifier", m_syncArchive};
    FAutoVariable<bool, Diplomacy> m_bGrievanceDecayDisabled{"m_bGrievanceDecayDisabled", m_syncArchive};
    FAutoVariable<DiplomacyBlackboard, Diplomacy> m_blackboard{"m_blackboard", m_syncArchive};
    FAutoVariable<::Types::Vector<CityWarWeariness, ::Types::LinearAlloc::Default<1, 0>>, Diplomacy> m_aWarWearinessAllocations{"m_aWarWearinessAllocations", m_syncArchive};
    FAutoVariable<std::array<std::array<bool, 9>, 64>, Diplomacy> m_aCasusBelliAvailable{"m_aCasusBelliAvailable", m_syncArchive};
    FAutoVariable<std::vector<Simulation::Diplomacy::DiplomaticYieldModifier>, Diplomacy> m_aDiplomaticYieldModifiers{"m_aDiplomaticYieldModifiers", m_syncArchive};
    FAutoVariable<std::vector<Simulation::Diplomacy::DiplomaticMovementModifier>, Diplomacy> m_aDiplomaticMovementModifiers{"m_aDiplomaticMovementModifiers", m_syncArchive};
    FAutoVariable<std::vector<Simulation::Diplomacy::DiplomaticCombatModifier>, Diplomacy> m_aDiplomaticCombatModifiers{"m_aDiplomaticCombatModifiers", m_syncArchive};
    FAutoVariable<std::vector<Simulation::Diplomacy::DiploActionPrereqOverride>, Diplomacy> m_aDiploActionOverrides{"m_aDiploActionOverrides", m_syncArchive};
    FAutoVariable<eastl::vector<BannedDiploActionsSpecificCivilizations>, Diplomacy> m_aBannedDiploActionsSpecificCivilizations{"m_aBannedDiploActionsSpecificCivilizations", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastWarInitiated{"m_iTurnLastWarInitiated", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastWarReceived{"m_iTurnLastWarReceived", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastCityLiberated{"m_iTurnLastCityLiberated", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastSurpriseWarInitiated{"m_iTurnLastSurpriseWarInitiated", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastLiberationWarInitiated{"m_iTurnLastLiberationWarInitiated", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastProtectorateWarInitiated{"m_iTurnLastProtectorateWarInitiated", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastTerritorialWarInitiated{"m_iTurnLastTerritorialWarInitiated", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iTurnLastCityCaptured{"m_iTurnLastCityCaptured", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iNumWarsDeclared{"m_iNumWarsDeclared", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iNumSurpriseWarsDeclared{"m_iNumSurpriseWarsDeclared", m_syncArchive};
    FAutoVariable<std::vector<int>, Diplomacy> m_iAlliancePointsPerPlayer{"m_iAlliancePointsPerPlayer", m_syncArchive, std::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Diplomacy> m_aiBannedDiploActions{"m_aiBannedDiploActions", m_syncArchive};
    FAutoVariable<std::array<std::vector<bool>, 64>, Diplomacy> m_bAvailableCongressDiscussions{"m_bAvailableCongressDiscussions", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceScienceMultiplier{"m_AllianceScienceMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceTourismMultiplier{"m_AllianceTourismMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceCultureMultiplier{"m_AllianceCultureMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceFaithPerCitizen{"m_AllianceFaithPerCitizen", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceReligiousPressureMultiplier{"m_AllianceReligiousPressureMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceEnvoysMultiplier{"m_AllianceEnvoysMultiplier", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_AllianceResearchTurns{"m_AllianceResearchTurns", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iFavorPerDelegation{"m_iFavorPerDelegation", m_syncArchive};
    FAutoVariable<int, Diplomacy> m_iFavorPerEmbassy{"m_iFavorPerEmbassy", m_syncArchive};
    std::array<std::shared_ptr<Message::ISignal>, 16> endpoints{};
    Message::Handle m_playerMetHandle;
    Message::Handle m_playerDestroyedHandle;
    Message::Handle m_startTradeRouteHandle;
    Message::Handle m_endTradeRoutedHandle;
    Message::Handle m_techResearchedHandle;
    Message::Handle m_civicCulturevatedHandle;
    Message::Handle m_playerTurnStartedHandle;
    Message::Handle m_cityBuiltHandle;
    Message::Handle m_nukeUsedHandle;
    Message::Handle m_cityOccupiedHandle;
    Message::Handle m_lastCityOccupiedHandle;
    Message::Handle m_cityLiberatedHandle;
    Message::Handle m_cityRazedHandle;
    Message::Handle m_cityCededHandle;
    Message::Handle m_cityReturnedHandle;
    Message::Handle m_playerConnectedHandle;
    FAutoVariable<std::vector<Simulation::Diplomacy::Message>, Diplomacy> m_heldMessages{"m_heldMessages", m_syncArchive};
    FAutoVariable<std::map<int, std::map<Simulation::Diplomacy::Id, PromiseData>>, Diplomacy> m_PromisesMadeMap{"m_PromisesMadeMap", m_syncArchive};
    FAutoVariable<std::map<int, std::map<Simulation::Diplomacy::Id, PromiseData>>, Diplomacy> m_LastPromisesMadeMap{"m_LastPromisesMadeMap", m_syncArchive};
    FAutoVariable<std::map<int, std::map<Simulation::Diplomacy::Id, std::vector<IncursionData>>>, Diplomacy> m_IncursionsMadeMap{"m_IncursionsMadeMap", m_syncArchive};
    FAutoVariable<std::vector<bool>, Diplomacy> m_abUnitsBlockedEntry{"m_abUnitsBlockedEntry", m_syncArchive};

    std::array<int, 64>& visibility = m_diplomaticVisibility.m_value;
    std::array<int, 64>& visibility_source = m_visibilitySource.m_value;
    std::map<int, std::map<Simulation::Diplomacy::Id, Simulation::Diplomacy::Id>>& gossip = m_GossipReportMap.m_value;
    std::vector<Simulation::Diplomacy::VisibilityAddition>& additions = m_aDynamicBonuses.m_value;
    std::array<bool, 64>& friendly_meeting = m_bHadFriendlyMeeting.m_value;
    std::array<bool, 64>& delegation = m_bHasDelegation.m_value;
    std::array<bool, 64>& embassy = m_bHasEmbassy.m_value;
    bool& enforce_borders = m_bCanEnforceBorders.m_value;
    std::array<int, 64>& open_borders_from = m_iOpenBordersFromCount.m_value;
    std::array<int, 64>& borders_closed_turn = m_iOpenBordersEndedTurn.m_value;
    std::array<int, 64>& denounced_turn = m_iDenounced.m_value;
    std::array<int, 64>& tiles_culture_bombed = m_iTilesCultureBombed.m_value;
    std::array<int, 64>& nukes_used_against = m_iNukesUsedAgainstYou.m_value;
    std::array<int, 64>& last_deal_turn = m_iOfferedDeal.m_value;
    std::array<int, 64>& weariness = m_iWarWeariness.m_value;
    std::array<int, 64>& warmonger_modifiers = m_iWarmongerModifier.m_value;
    std::array<int, 64>& met_era = m_iEraPlayerMet.m_value;
    std::vector<int>& per_delegation = m_aYieldPerDelegation.m_value;
    std::vector<int>& per_embassy = m_aYieldPerEmbassy.m_value;
    int& enemy_weariness = m_iEnemyWarWearinessMultiplier.m_value;
    int& domestic_weariness = m_iDomesticWarWearinessMultiplier.m_value;
    int& overall_weariness = m_iOverallWarWearinessMultiplier.m_value;
    int& joint_experience_range = m_iJointWarExperienceRange.m_value;
    int& joint_plunder_multiplier = m_iJointWarPlunderMultiplier.m_value;
    int& allied_war_discount = m_iAlliedWarWarmongerDiscount.m_value;
    int& max_warmonger_percent = m_iMaxWarmongerPercent.m_value;
    int& alliance_modifier = m_iAlliancePointsForModifier.m_value;
    int& trade_modifier = m_iAlliancePointsForTradeModifier.m_value;
    int& common_enemy_modifier = m_iAlliancePointsForCommonEnemyModifier.m_value;
    int& warmonger_scaling_q8 = m_xWarmongerScalingMultiplier.m_value.raw;
    bool& shared_visibility = m_bAllAlliancesProvideSharedVis.m_value;
    int& grievance_generation_modifier = m_iGrievanceGenerationModifier.m_value;
    int& grievance_decay_modifier = m_iGrievanceDecayModifier.m_value;
    bool& grievance_decay_disabled = m_bGrievanceDecayDisabled.m_value;
    DiplomacyBlackboard& blackboard = m_blackboard.m_value;
    std::array<std::array<bool, 9>, 64>& available_casus_belli = m_aCasusBelliAvailable.m_value;
    std::vector<Simulation::Diplomacy::DiplomaticYieldModifier>& yield_modifiers = m_aDiplomaticYieldModifiers.m_value;
    std::vector<Simulation::Diplomacy::DiplomaticMovementModifier>& movement_modifiers = m_aDiplomaticMovementModifiers.m_value;
    std::vector<Simulation::Diplomacy::DiplomaticCombatModifier>& combat_modifiers = m_aDiplomaticCombatModifiers.m_value;
    std::vector<Simulation::Diplomacy::DiploActionPrereqOverride>& action_overrides = m_aDiploActionOverrides.m_value;
    int& wars_declared = m_iNumWarsDeclared.m_value;
    int& surprise_wars = m_iNumSurpriseWarsDeclared.m_value;
    std::vector<int>& alliance_points = m_iAlliancePointsPerPlayer.m_value;
    std::array<std::vector<bool>, 64>& discussions = m_bAvailableCongressDiscussions.m_value;
    int& alliance_science = m_AllianceScienceMultiplier.m_value;
    int& alliance_culture = m_AllianceCultureMultiplier.m_value;
    int& alliance_faith = m_AllianceFaithPerCitizen.m_value;
    int& alliance_pressure = m_AllianceReligiousPressureMultiplier.m_value;
    int& alliance_envoys = m_AllianceEnvoysMultiplier.m_value;
    int& alliance_research_turns = m_AllianceResearchTurns.m_value;
    int& favor_per_delegation = m_iFavorPerDelegation.m_value;
    int& favor_per_embassy = m_iFavorPerEmbassy.m_value;
    std::vector<Simulation::Diplomacy::Message>& messages = m_heldMessages.m_value;
    std::map<int, std::map<Simulation::Diplomacy::Id, PromiseData>>& promises = m_PromisesMadeMap.m_value;
    std::map<int, std::map<Simulation::Diplomacy::Id, PromiseData>>& last_promises = m_LastPromisesMadeMap.m_value;
    std::map<int, std::map<Simulation::Diplomacy::Id, std::vector<IncursionData>>>& incursions = m_IncursionsMadeMap.m_value;
    std::vector<bool>& blocked_entry = m_abUnitsBlockedEntry.m_value;

    Simulation::Diplomacy::Int player = -1;
    GameCore::Diplomacy::Manager* manager = nullptr;
    std::vector<Simulation::Diplomacy::Int> alive_majors{};
    std::array<bool, 64> met{}, at_war{}, allied{};
    // Denounce time already adjusted for game speed with key 0xafc894aa.
    Simulation::Diplomacy::Int denounce_limit = 0, decay_war = 0, decay_peace = 0;
    Simulation::Diplomacy::Int favor = 0;
    std::vector<std::pair<Simulation::Diplomacy::Id, Simulation::Diplomacy::Int>> promise_costs{};
    std::function<void()> update_blackboard{}, apply_weariness{};
    std::function<void(Simulation::Diplomacy::Int)> denouncement_expired{};
    std::function<void(Simulation::Diplomacy::Message)> sent{};

    [[nodiscard]] bool IsPromiseMade(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int* turn = nullptr,
                                     bool* broken = nullptr, bool* refused = nullptr) const;
    [[nodiscard]] bool GetLastPromiseMade(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int* turn = nullptr, bool* broken = nullptr) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetIncursionsSince(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn,
                                          std::vector<IncursionData>* out = nullptr) const;
    void AddIncursionData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn);
    void ClearPromiseData(Simulation::Diplomacy::Int other);
    void ClearPromiseData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type);
    void ClearLastPromiseData(Simulation::Diplomacy::Int other);
    void ClearIncursionData(Simulation::Diplomacy::Int other);
    void ClearIncursionData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type);
    void UpdateIncursionData(Simulation::Diplomacy::Int turn);
    void BreakPromise(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ProposalEffects&);
    void UpdatePromise(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ProposalEffects&);
    void OnPromiseBroken(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn, Simulation::Diplomacy::WarContext&);
    void OnPromiseBehaviorRepeated(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::WarContext&);
    void OnPromiseKept(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::WarContext&);
    void ProcessPromises(Simulation::Diplomacy::Int turn, Simulation::Diplomacy::WarContext&);
    void OnPlayerTurnStart(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int turn, Simulation::Diplomacy::WarContext&);

    void AddDiploActionPrereqOverride(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int civic, Simulation::Diplomacy::Int tech);
    [[nodiscard]] bool GetDiploActionPrereqOverride(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int& civic, Simulation::Diplomacy::Int& tech) const;
    [[nodiscard]] bool IsDiplomaticActionValid(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int target, bool, bool skip_denouncement,
        bool skip_state, Simulation::Diplomacy::Fields* reasons, bool notifications, const Simulation::Diplomacy::DiplomaticActions&) const;
    void UpdateAvailableCasusBelli(const Simulation::Diplomacy::WarContext&);

    [[nodiscard]] const DiplomacyBlackboard& GetBlackboard() const;
    DiplomacyBlackboard& GetBlackboard();
    DiplomacyBlackboard& EditBlackboard();
    void RecordLastPromiseData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn);
    void AddPromiseData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int turn, bool refused, const Simulation::Diplomacy::ProposalEffects&);
    void SetHasDenounced(Simulation::Diplomacy::Int other, bool enabled, const Simulation::Diplomacy::ProposalEffects&);

    void ChangeFavorPerDelegation(Simulation::Diplomacy::Int amount);
    void ChangeFavorPerEmbassy(Simulation::Diplomacy::Int amount);
    [[nodiscard]] Simulation::Diplomacy::Int GetFavorPerDelegation() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetFavorPerEmbassy() const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateFavorPerDelegation(const GameCore::Game::DiplomaticRelations&, std::span<const Simulation::Diplomacy::Int> living) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateFavorPerEmbassy(const GameCore::Game::DiplomaticRelations&, std::span<const Simulation::Diplomacy::Int> living) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalcFavorPerTurnFromAlliances(const GameCore::Game::DiplomaticRelations&, std::span<const Simulation::Diplomacy::Int> living,
                                                  const Congress&, Simulation::Diplomacy::Int rate) const;

    [[nodiscard]] bool HasMet(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetMetTurn(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNumMinorsMet(const Simulation::Contact::Manager&) const;
    void SetHasMet(Simulation::Diplomacy::Int other, const Simulation::Contact::Manager&);
    void OnPlayersMet(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second, const Simulation::Contact::Manager&);
    [[nodiscard]] bool HasAllied(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] bool HadFriendlyMeeting(Simulation::Diplomacy::Int other) const;
    void SetHadFriendlyMeeting(Simulation::Diplomacy::Int other, bool value);
    [[nodiscard]] bool HasDelegationAt(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] bool HasEmbassyAt(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetVisibilityOn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetVisibilitySource(Simulation::Diplomacy::Int other) const;
    void SetVisibilityOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int level, const GameCore::Game::DiplomaticRelations&);
    void SetVisibilitySource(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int source);
    void AddDynamicVisibility(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int origin);
    void RemoveDynamicVisibility(Simulation::Diplomacy::Int source);
    [[nodiscard]] std::vector<Simulation::Diplomacy::VisibilityAddition> GetDynamicVisibility(Simulation::Diplomacy::Int source) const;
    [[nodiscard]] bool IsVisibilitySourceActive(Simulation::Diplomacy::Int other, const Simulation::Contact::VisibilitySource&,
                                                const Simulation::Contact::Manager&) const;
    void RecheckVisibilityOn(Simulation::Diplomacy::Int other, const Simulation::Contact::Manager&);
    void RecheckVisibilityOnAll(const Simulation::Contact::Manager&);
    void RecordVisibilityLevels(GameCore::Game::Gossip::Manager&) const;

    void ChangeAlliedWarWarmongerDiscount(Simulation::Diplomacy::Int delta);
    void ChangeJointWarExperienceRange(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetJointWarExperienceRange() const;
    void ChangeJointWarPlunderMultiplier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetJointWarPlunderMultiplier() const;
    void ChangeEnemyWarWearinessMultiplier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetEnemyWarWearinessMultiplier() const;
    void ChangeDomesticWarWearinessMultiplier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetDomesticWarWearinessMultiplier() const;
    void ChangeOverallWarWearinessMultiplier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetOverallWarWearinessMultiplier() const;
    void ChangeAlliancePointsForCommonEnemyModifier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetAlliancePointsForCommonEnemyModifier() const;
    void ChangeAlliancePointsModifier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetAlliancePointsModifier() const;
    void ChangeAlliancePointsForTradeModifier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetAlliancePointsForTradeModifier() const;
    void ChangeGrievanceDecayModifier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetGrievanceDecayModifier() const;
    void ChangeGrievanceGenerationModifier(Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetGrievanceGenerationModifier() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNumTilesCultureBombed(Simulation::Diplomacy::Int other) const;
    void ChangeNumTilesCultureBombed(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta);
    void SetMaxWarmongerPercent(Simulation::Diplomacy::Int value);
    [[nodiscard]] Simulation::Diplomacy::Int GetMaxWarmongerPercent() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetWarmongerModifierWith(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game) const;
    void SetAlliancesProvideSharedVis(bool value);
    [[nodiscard]] bool IsAlliancesProvideSharedVis() const;
    void SetGrievanceDecayDisabled(bool value);
    [[nodiscard]] bool IsGrievanceDecayDisabled() const;

    [[nodiscard]] bool HasDeclaredFriendship(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetDeclaredFriendshipTurn(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game) const;
    [[nodiscard]] bool HasPermanentAlliance(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game) const;
    void SetPermanentAlliance(Simulation::Diplomacy::Int other, GameCore::Game::DiplomaticRelations& game, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceType(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceTurnsUntilEnd(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game, Simulation::Diplomacy::Int turn) const;
    void SetHasDefensivePact(Simulation::Diplomacy::Int other, bool value, GameCore::Game::DiplomaticRelations& game, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int GetResearchAgreementTech(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& game) const;
    void CheckForEarlyResearchAgreementTrigger(Simulation::Diplomacy::Int tech, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetLastTurnOfferedDeal(Simulation::Diplomacy::Int other) const;
    void SetLastTurnOfferedDeal(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int turn);
    void StartTradeRouteFrom(Simulation::WorkerCityID origin, Simulation::WorkerCityID destination, const Simulation::Contact::Manager&);
    void EndTradeRouteFrom(Simulation::Diplomacy::Int origin, Simulation::Diplomacy::Int destination, const Simulation::Contact::Manager&);
    void SetResearchAgreementTech(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int tech, GameCore::Game::DiplomaticRelations& game, Simulation::Diplomacy::Int turn);
    void SetFightingJointWar(Simulation::Diplomacy::Int target, Simulation::Diplomacy::Int partner, GameCore::Game::DiplomaticRelations& game, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int NumMajorCivWars(const GameCore::Game::DiplomaticRelations& game) const;

    void ApplyGrievancesFromPlayer(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn,
                                   const char* reason, const char* detail = nullptr, bool flag = false);
    void ForgiveGrievancesFromPlayer(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn,
                                     const char* reason, const char* detail = nullptr, bool flag = false);
    void SetAllianceCultureMultiplier(Simulation::Diplomacy::Int value);
    void SetAllianceEnvoysIncrease(Simulation::Diplomacy::Int value);
    void SetAllianceReligiousPressureIncrease(Simulation::Diplomacy::Int value);
    void SetAllianceResearchTurns(Simulation::Diplomacy::Int value);
    void SetAllianceScienceMultiplier(Simulation::Diplomacy::Int value);
    void SetAllianceFaithFromCitizens(Simulation::Diplomacy::Int value);
    // Alliance yields and multipliers are signed Q8.
    [[nodiscard]] Simulation::Diplomacy::Int GetScienceMultiplierFromAlliances(const Simulation::Deals::Treaties&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetCultureFromAlliances(const Simulation::Deals::Treaties&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetFaithBonusFromAlliances(const Simulation::Deals::Treaties&, const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetReligiousPressureIncreaseFromAlliances(const GameCore::City::Religion&,
        const Simulation::Deals::Treaties&, const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAlliancePointsWithPlayer(Simulation::Diplomacy::Int other) const;
    void ChangeAlliancePointsWithPlayer(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta);
    [[nodiscard]] Simulation::Diplomacy::Int GetGrievancesFromPlayer(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceLevelWithPlayer(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceResearchTurns() const;
    void RenewAlliance(Simulation::Diplomacy::Int other, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn);
    void SetHasDeclaredFriendship(Simulation::Diplomacy::Int other, bool value, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn);
    void SetHasOpenBordersFrom(Simulation::Diplomacy::Int other, bool open, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn);
    void IndividualSetHasAllied(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int type, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn);
    void SetHasAllied(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int type, GameCore::Game::DiplomaticRelations&, Simulation::Diplomacy::Int turn);
    [[nodiscard]] bool IsAtWarWithHumans(std::span<const Simulation::Diplomacy::Int> alive, const GameCore::Diplomacy::Manager& game) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAtWarChangeTurn(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    void ResetOccupiedCities(Simulation::Diplomacy::Int other, Simulation::CityTransfer::World&) const;
    [[nodiscard]] bool AreTeamsFriendly(Simulation::Diplomacy::Int other, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] bool HasBeenDenouncedBy(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] bool HasDefensivePact(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] bool IsWarOnAlliedCityState(Simulation::Diplomacy::Int other, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] Simulation::Diplomacy::Int ComputeDOWWarmongerPoints(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] Simulation::Diplomacy::Int AdjustAnyWarmongerByFriendship(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int other, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] bool IsDiplomaticActionValidIgnoringNotifications(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int target, bool, bool second,
        bool third, Simulation::Diplomacy::Fields* reasons, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] bool IsJointWarTypeAllowed(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int target, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] bool IsThirdPartyWarTypeAllowed(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int target, const Simulation::Diplomacy::WarContext&) const;
    [[nodiscard]] std::vector<Simulation::Diplomacy::Int> GetJointWarPlunderPartners(Simulation::Diplomacy::Int enemy, Simulation::Diplomacy::Int& plunder,
        const Simulation::CityRangeAttack::Manager&) const;
    [[nodiscard]] bool CanDeclareWarOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id war, bool skip_denouncement, bool skip_cause,
                                       Simulation::Diplomacy::Int delay, const Simulation::Diplomacy::WarContext&, Simulation::Diplomacy::WarFailure* = nullptr) const;
    void DeclareWarOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id war, bool force, bool skip_denouncement, bool joint, Simulation::Diplomacy::WarContext&);
    void IndividualDeclareWarOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id war, bool force, bool joint, Simulation::Diplomacy::WarContext&);
    void SetHasDelegationAt(Simulation::Diplomacy::Int other, bool value, const Simulation::Diplomacy::WarContext&);
    void SetHasEmbassyAt(Simulation::Diplomacy::Int other, bool value, const Simulation::Diplomacy::WarContext&);
    [[nodiscard]] bool HasDenounced(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetDenouncedTurn(Simulation::Diplomacy::Int other) const;
    void ResetDenouncement(Simulation::Diplomacy::Int other);
    [[nodiscard]] Simulation::Diplomacy::Int GetWarWearinessFrom(Simulation::Diplomacy::Int other) const;
    void ChangeWarWearinessFrom(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta);
    void DoWarWearinessDecay();
    [[nodiscard]] bool HasFavorFor(Simulation::Diplomacy::Id reason) const;
    void SendKudoTo(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id reason, bool alternate);
    void SendWarningTo(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id reason, bool alternate);
    Simulation::Diplomacy::DiplomacyState* state = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::size_t SubscriptionCount() const;
    void Unsubscribe();
    // DiplomaticSource indices differ from the archive member order.
    struct SourceTurns {
        std::array<int*, 8> turns;
        int& operator[](std::size_t source);
        int operator[](std::size_t source) const;
        void fill(int value);
    } source_turn{{&m_iTurnLastCityLiberated.m_value, &m_iTurnLastWarInitiated.m_value,
                   &m_iTurnLastWarReceived.m_value, &m_iTurnLastSurpriseWarInitiated.m_value,
                   &m_iTurnLastLiberationWarInitiated.m_value, &m_iTurnLastTerritorialWarInitiated.m_value,
                   &m_iTurnLastCityCaptured.m_value, &m_iTurnLastProtectorateWarInitiated.m_value}};
    void OnNukeUsed(Simulation::Diplomacy::Int actor, Simulation::PlotCoord target, Simulation::Diplomacy::Int type);
    [[nodiscard]] Simulation::Diplomacy::Int NukesUsedAgainstMe(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetTurnLastWarInitiated() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetTurnLastWarReceived() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetTurnLastSurpriseWarInitiated() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNumWarsDeclared() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNumSurpriseWarsDeclared() const;
    [[nodiscard]] Simulation::Diplomacy::Int current_turn() const;
    void Reset(const Simulation::Diplomacy::PlayerDiploInitParameters&);
    void Initialize(Simulation::Diplomacy::Int owner, Simulation::Diplomacy::DiplomacyState&, const Simulation::Diplomacy::PlayerDiploInitParameters&);
    void Uninitialize();
    void OnPlayerDestroyed(Simulation::Diplomacy::Int other);
    void OnPlayerConnected(Simulation::Diplomacy::Int actor);
    void TechResearched(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int tech);
    void CivicCulturevated(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int civic);
    void OnCityBuilt(const GameCore::City::Instance&, bool);
    void OnCityOccupied(Simulation::Diplomacy::Int previous, const GameCore::City::Instance&);
    void OnLastCityOccupied(Simulation::Diplomacy::Int previous, const GameCore::City::Instance&);
    void OnCityLiberated(Simulation::Diplomacy::Int liberator, const GameCore::City::Instance&);
    void OnCityCeded(Simulation::Diplomacy::Int previous, const GameCore::City::Instance&);
    void OnCityRazed(Simulation::Diplomacy::Int previous, const GameCore::City::Instance&);
    void OnCityReturned(Simulation::Diplomacy::Int previous, const GameCore::City::Instance&);
    void OnWarDeclared(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int target, Simulation::Diplomacy::Id type, bool joint);
    [[nodiscard]] Simulation::Diplomacy::Int ComputeCityWarmongerPoints(const GameCore::City::Instance&, Simulation::Diplomacy::Int previous, Simulation::Diplomacy::Id war, bool raze) const;
    [[nodiscard]] Simulation::Diplomacy::Int AdjustCityWarmongerBySize(Simulation::Diplomacy::Int amount, const GameCore::City::Instance&) const;
    void SetWarmongerScalingMultiplier(Simulation::Diplomacy::Int value_q8);
    [[nodiscard]] Simulation::Diplomacy::Int GetMetEra(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNumPlayersMet(const Simulation::Contact::Manager&) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNumMajorsMet(const Simulation::Contact::Manager&) const;
    [[nodiscard]] Simulation::Diplomacy::Id GetNumGossipReports(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type) const;
    void IncrementGossipReports(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type);
    bool ExpelFromTerritory(Simulation::Diplomacy::Int territory, Simulation::Diplomacy::Int reason, Simulation::PlotCoord* result = nullptr);
    bool ExpelFromTile(Simulation::Diplomacy::Int reason, Simulation::PlotCoord tile, Simulation::PlotCoord* result = nullptr);
    void SetCanEnforceBorders(bool value);
    [[nodiscard]] bool IsEnforcingBorders(Simulation::Diplomacy::Int other) const;
    void SetBlockedEntry(Simulation::Diplomacy::Int unit, bool blocked);
    [[nodiscard]] Simulation::Diplomacy::Int GetCurrentDiplomaticYieldModifier(Simulation::Diplomacy::Int yield, Simulation::Diplomacy::Int turn) const;
    void AddDiplomaticYieldModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int yield, Simulation::Diplomacy::Int amount, bool stack);
    void RemoveDiplomaticYieldModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int yield, Simulation::Diplomacy::Int amount, bool stack);
    [[nodiscard]] Simulation::Diplomacy::Int GetCurrentDiplomaticMovementModifier(Simulation::Diplomacy::Int turn) const;
    void AddDiplomaticMovementModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int amount);
    [[nodiscard]] Simulation::Diplomacy::Int GetCurrentDiplomaticCombatModifier(bool religious, Simulation::Diplomacy::Int turn) const;
    void AddDiplomaticCombatModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int amount, bool religious);
    [[nodiscard]] Simulation::Diplomacy::Int GetYieldPerDelegation(Simulation::Diplomacy::Int yield) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateYieldPerDelegation(Simulation::Diplomacy::Int yield) const;
    void ChangeYieldPerDelegation(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int yield);
    [[nodiscard]] Simulation::Diplomacy::Int GetYieldPerEmbassy(Simulation::Diplomacy::Int yield) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateYieldPerEmbassy(Simulation::Diplomacy::Int yield) const;
    void ChangeYieldPerEmbassy(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int yield);

    void DoTurn(Simulation::Diplomacy::Int turn);

public:
    // XP2 declaration 0x2aa0a90
    ~Diplomacy();
    void NeverMakePeaceWith(Simulation::Diplomacy::Int recipient, GameCore::AI::Diplomatic& ai);
    GameCore::AI::DiplomaticStates GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const;
};

} // namespace GameCore::Player
