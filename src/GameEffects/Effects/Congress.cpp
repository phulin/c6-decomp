#include "Simulation/CityTransfer/Roster.hpp"
#include "GameEffects/Effects/Congress.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Congress/Utilities.hpp"

namespace {

// Culture's policy state is split out in the simulator. Resolve the active
// turn or the same grant roster that supplies the subject's Culture.
Simulation::Policies::PlayerPolicies* policies_for(GameCore::Player::Instance& player) {
    const auto* culture = player.GetCulture();
    if (auto* active = player.active_upkeep(); active && active->culture_turn.policies)
        return active->culture_turn.policies;
    if (player.roster)
        return culture == &player.roster->grants.culture ? &player.roster->grants.policies : nullptr;
    if (!player.game || !player.game->grants) return nullptr;
    auto& players = player.game->grants->players;
    const auto it = players.find(player.GetID());
    return it != players.end() && culture == &it->second.culture ? &it->second.policies : nullptr;
}

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd6c0
bool PlayerSendOutGoldToEmergenciesOfType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_xAmount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_eEmergency = GameCore::EmergencyTypes(args.GetDefinitionHash(
        "EmergencyType", GameCore::Definitions::GetEmergencyAllianceDefinitions(), UINT64_MAX));
    return true;
}

// Linux XP2 RVA 0x23dd780
bool PlayerSendOutGoldToEmergenciesOfType::Apply(PlayerReference player) {
    const auto* manager = GameCore::Emergency::Manager::Get(*player->game->components);
    std::vector<const GameCore::Emergency::Instance*> current;
    manager->Session().emergencies.GetCurrentEmergencies(current, manager->Session().current_turn);
    for (const auto* e : current) {
        if (e->GetTarget() == -1 || !e->ContainsPlayerID(player->GetID()) || e->GetTarget() == player->GetID())
            continue;
        if (e->GetType() != GameCore::Definitions::GetEmergencyAllianceDefinitions().FindIndex(unsigned(m_eEmergency)))
            continue;
        player->game->GetPlayer(e->GetTarget())->EditTreasury()->ChangeGoldBalance(m_xAmount.raw);
    }
    return true;
}

// Linux XP2 RVA 0x23dd8f0
bool PlayerSendOutGoldToEmergenciesOfType::Remove(PlayerReference) {
    return true;
}

// Linux XP2 RVA 0x23cc800
bool AddFavor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23cc8d0
bool AddFavor::Apply(PlayerReference player) {
    auto& manager = *player->game->components->ActiveManager();
    int amount = m_iAmount;
    if (m_Owner && m_Owner->TryQueryInterface<IEmergencyInterface>()) {
        const auto* congress = GameCore::Player::Congress::Get(manager, player->GetID());
        const int percent = Simulation::Congress::add(100, congress->GetEmergencyMemberFavorModifier());
        amount = Simulation::Congress::mul(amount, percent) / 100;
    }
    GameCore::Player::Congress::Edit(manager, player->GetID())->ChangeDiplomaticFavor(amount, -1);
    return true;
}

// Linux XP2 RVA 0x23cc970
bool AddFavor::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x23cc980
bool AddFavor::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d3030
bool AdjustPlayerBuildingFavor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(args.GetDefinitionIndex(
        "BuildingType", GameCore::Definitions::GetBuildingDefinitions(), UINT32_MAX));
    m_iFavor = GameCore::FixedPoint::AsInt(args.GetNumericValue("Favor", 0));
    return true;
}

// Linux XP2 RVA 0x23d30f0
bool AdjustPlayerBuildingFavor::Apply(PlayerReference player) {
    const int current = player->GetCulture()->GetFavorPerTurnFromBuilding(int(m_eBuilding));
    player->EditCulture()->SetFavorPerTurnFromBuilding(m_eBuilding, Simulation::Congress::add(current, m_iFavor));
    return true;
}

// Linux XP2 RVA 0x23d3130
bool AdjustPlayerBuildingFavor::Remove(PlayerReference player) {
    const int current = player->GetCulture()->GetFavorPerTurnFromBuilding(int(m_eBuilding));
    player->EditCulture()->SetFavorPerTurnFromBuilding(m_eBuilding, Simulation::Congress::sub(current, m_iFavor));
    return true;
}

// Linux XP2 RVA 0x23d3170
bool AdjustPlayerBuildingFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d3ff0
bool AdjustPlayerPolicyFavor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ePolicy = GameCore::PolicyTypes(args.GetDefinitionIndex(
        "PolicyType", GameCore::Definitions::GetPolicyDefinitions(), UINT32_MAX));
    m_iFavor = GameCore::FixedPoint::AsInt(args.GetNumericValue("Favor", 0));
    return true;
}

// Linux XP2 RVA 0x23d40b0
bool AdjustPlayerPolicyFavor::Apply(PlayerReference player) {
    auto* policies = policies_for(*player);
    if (!policies) return false;
    const int current = policies->GetFavorPerTurnFromPolicy(int(m_ePolicy));
    policies->SetFavorPerTurnFromPolicy(m_ePolicy, Simulation::Congress::add(current, m_iFavor));
    return true;
}

// Linux XP2 RVA 0x23d40f0
bool AdjustPlayerPolicyFavor::Remove(PlayerReference player) {
    auto* policies = policies_for(*player);
    if (!policies) return false;
    const int current = policies->GetFavorPerTurnFromPolicy(int(m_ePolicy));
    policies->SetFavorPerTurnFromPolicy(m_ePolicy, Simulation::Congress::sub(current, m_iFavor));
    return true;
}

// Linux XP2 RVA 0x23d4130
bool AdjustPlayerPolicyFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5530
bool AdjustPlayerTourismFavor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iTourism = GameCore::FixedPoint::AsInt(args.GetNumericValue("Tourism", 0));
    m_iFavor = GameCore::FixedPoint::AsInt(args.GetNumericValue("Favor", 0));
    return true;
}

// Linux XP2 RVA 0x23d5600
bool AdjustPlayerTourismFavor::Apply(PlayerReference player) {
    player->EditCulture()->AddTourismIntoFavor(m_iTourism, m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23d5620
bool AdjustPlayerTourismFavor::Remove(PlayerReference player) {
    player->EditCulture()->RemoveTourismIntoFavor(m_iTourism, m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23d5640
bool AdjustPlayerTourismFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d0910
bool AdjustGovernmentSlotTypeGrantFavor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_GovernmentSlotType = GameCore::GovernmentSlotTypes(args.GetDefinitionIndex(
        "GovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d09d0
bool AdjustGovernmentSlotTypeGrantFavor::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeFavorFromGovernmentSlots(m_Amount, int(m_GovernmentSlotType));
    return true;
}

// Linux XP2 RVA 0x23d0a00
bool AdjustGovernmentSlotTypeGrantFavor::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeFavorFromGovernmentSlots(Simulation::Congress::sub(0, m_Amount), int(m_GovernmentSlotType));
    return true;
}

// Linux XP2 RVA 0x23d3430
bool AdjustPlayerEmergencyFavorModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_AffectsMember = args.GetBooleanValue("Member", false);
    m_AffectsTarget = args.GetBooleanValue("Target", false);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d3510
bool AdjustPlayerEmergencyFavorModifier::Apply(PlayerReference player) {
    if (m_AffectsMember)
        GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID())
            ->ChangeEmergencyMemberFavorModifier(m_iAmount);
    if (m_AffectsTarget)
        GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID())
            ->ChangeEmergencyTargetFavorModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d3570
bool AdjustPlayerEmergencyFavorModifier::Remove(PlayerReference player) {
    // Both branches repeat the original amount on removal.
    if (m_AffectsMember)
        GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID())
            ->ChangeEmergencyMemberFavorModifier(m_iAmount);
    if (m_AffectsTarget)
        GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID())
            ->ChangeEmergencyTargetFavorModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d35d0
bool AdjustPlayerEmergencyFavorModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d3840
bool AdjustPlayerFavorRefundForSuccessfulResolution::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eResolution = GameCore::ResolutionTypes(args.GetDefinitionIndex(
        "ResolutionType", GameCore::Definitions::GetResolutionDefinitions(), UINT32_MAX));
    m_iWhichEffect = GameCore::FixedPoint::AsInt(args.GetNumericValue("WhichEffect", 0));
    // The scan falls through to Percent even for an absent resolution or option.
    if (const auto* row = GameCore::Definitions::GetResolutionDefinitions().Find(unsigned(m_eResolution))) {
        for (const auto& effect : row->GetEffects())
            if (effect.option == m_iWhichEffect) break;
    }
    m_iPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("Percent", 0));
    return true;
}

// Linux XP2 RVA 0x23d39c0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeResolutionEffectRefundPercent(int(m_eResolution), m_iWhichEffect, m_iPercent);
    return true;
}

// Linux XP2 RVA 0x23d39f0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeResolutionEffectRefundPercent(int(m_eResolution), m_iWhichEffect, Simulation::Congress::sub(0, m_iPercent));
    return true;
}

// Linux XP2 RVA 0x23d3a20
bool AdjustPlayerFavorRefundForSuccessfulResolution::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2371690
bool TooltippedTrackedValue::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Divisor = GameCore::FixedPoint::AsInt(args.GetNumericValue("Divisor", 256));
    m_Priority = GameCore::FixedPoint::AsInt(args.GetNumericValue("Priority", 0));
    m_String = args.GetStringValue("Tooltip", "");
    m_StringHash = GameCore::Utilities::MakeHash(m_String.c_str());
    return true;
}

// Linux XP2 RVA 0x2371940
GameCore::FixedPoint TooltippedTrackedValue::GetChangeAmount() {
    if (!m_Divisor) m_Divisor = 1;
    return GameCore::FixedPoint(m_Amount / m_Divisor);
}

// Linux XP2 RVA 0x2371890
void TooltippedTrackedValue::UpdateTrackedValue(TrackedValue& value, GameCore::FixedPoint change) {
    if (change == GameCore::FixedPoint(0)) return;
    auto total = value.DeleteSteps(m_StringHash, false);
    total += change;
    value.AddStep(total, m_StringHash, m_Priority, m_String.c_str(), total.AsFloat());
}

// Linux XP2 RVA 0x23d3390
bool AdjustPlayerDiplomaticVP::Initialize(const EffectParameters& parameters) {
    TooltippedTrackedValue::Initialize(parameters);
    ArgumentProcessor args(parameters);
    m_bVictoryResolution = args.GetBooleanValue("VictoryResolution", false);
    return true;
}

// Linux XP2 RVA 0x23d32f0
bool AdjustPlayerDiplomaticVP::Apply(PlayerReference player) {
    auto& points = player->EditStats()->ChangeDiplomaticVictoryPoints();
    UpdateTrackedValue(points, GetChangeAmount());
    player->EditStats()->SendDiploVPSignal(GetChangeAmount().AsInt(), m_bVictoryResolution);
    return true;
}

// Linux XP2 RVA 0x23d3380
bool AdjustPlayerDiplomaticVP::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x23d3730
bool AdjustPlayerExtraFavorPerTurn::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d37b0
bool AdjustPlayerExtraFavorPerTurn::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeExtraFavorPerTurn(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d37e0
bool AdjustPlayerExtraFavorPerTurn::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeExtraFavorPerTurn(Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d3810
bool AdjustPlayerExtraFavorPerTurn::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5300
bool AdjustPlayerSuzerainFavorMultiplier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d5380
bool AdjustPlayerSuzerainFavorMultiplier::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSuzerainFavorMultiplier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d53b0
bool AdjustPlayerSuzerainFavorMultiplier::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSuzerainFavorMultiplier(Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d53e0
bool AdjustPlayerSuzerainFavorMultiplier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d25c0
bool AdjustPlayerAllianceFavorMultiplier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d2640
bool AdjustPlayerAllianceFavorMultiplier::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeAllianceFavorMultiplier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2670
bool AdjustPlayerAllianceFavorMultiplier::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeAllianceFavorMultiplier(Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d26a0
bool AdjustPlayerAllianceFavorMultiplier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d2d20
bool AdjustPlayerBidCostModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d2da0
bool AdjustPlayerBidCostModifier::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeBidCostModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2dd0
bool AdjustPlayerBidCostModifier::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeBidCostModifier(Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d2e00
bool AdjustPlayerBidCostModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d51b0
bool AdjustPlayerSuzerainFavorByBonusType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eMinorCivType = GameCore::MinorCivBonusTypes(args.GetDefinitionIndex(
        "MinorCivBonusType", GameCore::Definitions::GetMinorCivBonusDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d5270
bool AdjustPlayerSuzerainFavorByBonusType::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSuzerainFavorByBonusType(int(m_eMinorCivType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d52a0
bool AdjustPlayerSuzerainFavorByBonusType::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSuzerainFavorByBonusType(int(m_eMinorCivType), Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d52d0
bool AdjustPlayerSuzerainFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d4db0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eMinorCivType = GameCore::MinorCivBonusTypes(args.GetDefinitionIndex(
        "MinorCivBonusType", GameCore::Definitions::GetMinorCivBonusDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d4e70
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSendInfluenceTokenFavorByBonusType(m_eMinorCivType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d4ea0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSendInfluenceTokenFavorByBonusType(m_eMinorCivType, Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d4ed0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d4f00
bool AdjustPlayerSendTradeRouteFavorByBonusType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eMinorCivType = GameCore::MinorCivBonusTypes(args.GetDefinitionIndex(
        "MinorCivBonusType", GameCore::Definitions::GetMinorCivBonusDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d4fc0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSendTradeRouteFavorByBonusType(m_eMinorCivType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d4ff0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSendTradeRouteFavorByBonusType(m_eMinorCivType, Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d5020
bool AdjustPlayerSendTradeRouteFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5670
bool AdjustPlayerTradeRouteByBonusTypeModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eMinorCivType = GameCore::MinorCivBonusTypes(args.GetDefinitionIndex(
        "MinorCivBonusType", GameCore::Definitions::GetMinorCivBonusDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d5730
bool AdjustPlayerTradeRouteByBonusTypeModifier::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSendTradeRouteByBonusTypeModifier(int(m_eMinorCivType), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d5760
bool AdjustPlayerTradeRouteByBonusTypeModifier::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangeSendTradeRouteByBonusTypeModifier(int(m_eMinorCivType), Simulation::Congress::sub(0, m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d5790
bool AdjustPlayerTradeRouteByBonusTypeModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23cc7e0
const char* AddFavor::GetTypeName() { return "EFFECT_ADD_PLAYER_FAVOR"; }

// Linux XP2 RVA 0x23cc7f0
void AddFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d08f0
const char* AdjustGovernmentSlotTypeGrantFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE_GRANT_FAVOR"; }

// Linux XP2 RVA 0x23d0900
void AdjustGovernmentSlotTypeGrantFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d25a0
const char* AdjustPlayerAllianceFavorMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIANCE_FAVOR_MULTIPLIER"; }

// Linux XP2 RVA 0x23d25b0
void AdjustPlayerAllianceFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2d00
const char* AdjustPlayerBidCostModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BID_COST_MODIFIER"; }

// Linux XP2 RVA 0x23d2d10
void AdjustPlayerBidCostModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3010
const char* AdjustPlayerBuildingFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BUILDING_FAVOR"; }

// Linux XP2 RVA 0x23d3020
void AdjustPlayerBuildingFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d32d0
const char* AdjustPlayerDiplomaticVP::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS"; }

// Linux XP2 RVA 0x23d32e0
void AdjustPlayerDiplomaticVP::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3410
const char* AdjustPlayerEmergencyFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMERGENCY_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3420
void AdjustPlayerEmergencyFavorModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3710
const char* AdjustPlayerExtraFavorPerTurn::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN"; }

// Linux XP2 RVA 0x23d3720
void AdjustPlayerExtraFavorPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3820
const char* AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAVOR_REFUND_FOR_SUCCESSFUL_RESOLUTION"; }

// Linux XP2 RVA 0x23d3830
void AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3fd0
const char* AdjustPlayerPolicyFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POLICY_FAVOR"; }

// Linux XP2 RVA 0x23d3fe0
void AdjustPlayerPolicyFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d4d90
const char* AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SEND_INFLUENCE_TOKEN_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d4da0
void AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d4ee0
const char* AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SEND_TRADE_ROUTE_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d4ef0
void AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5190
const char* AdjustPlayerSuzerainFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d51a0
void AdjustPlayerSuzerainFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d52e0
const char* AdjustPlayerSuzerainFavorMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER"; }

// Linux XP2 RVA 0x23d52f0
void AdjustPlayerSuzerainFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5510
const char* AdjustPlayerTourismFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM_FAVOR"; }

// Linux XP2 RVA 0x23d5520
void AdjustPlayerTourismFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5650
const char* AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_BY_CITY_STATE_BONUS_TYPE_MODIFIER"; }

// Linux XP2 RVA 0x23d5660
void AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dd6a0
const char* PlayerSendOutGoldToEmergenciesOfType::GetTypeName() { return "EFFECT_PLAYER_SEND_GOLD_TO_EMERGENCIES_OF_TYPE"; }

// Linux XP2 RVA 0x23dd6b0
void PlayerSendOutGoldToEmergenciesOfType::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
