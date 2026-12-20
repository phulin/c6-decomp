#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "Simulation/ActiveRule.hpp"
#include "Simulation/NotificationRequest.hpp"

#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"

#include <algorithm>
#include <initializer_list>
#include <string_view>

namespace GameCore::Rules::Cities {

namespace {

constexpr Simulation::Reporting::Type wonder_completed{
    static_cast<Simulation::DecisionType>(0x7cacc6ff)};
constexpr char wonder_message[] = "LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE";

// The string-only Send adapters discard arguments. Populate the record before
// delivery so duplicate checks and synchronous listeners see the complete text.
void send_wonder(const Simulation::Reporting::Recipient& recipient, int player,
                 const char* summary, std::initializer_list<std::string_view> args,
                 const GameCore::PlotCoord* location = nullptr) {
    auto& manager = recipient.manager;
    if (!manager.AcceptsNotifications(recipient.update)) return;
    auto to = recipient.player;
    to.player = player;
    const auto row = std::ranges::find(recipient.definitions, wonder_completed.kind, &Simulation::AutoDecision::kind);
    const Simulation::AutoDecision missing{wonder_completed.kind, 0, false};
    const auto& definition = row == recipient.definitions.end() ? missing : *row;
    const Simulation::NotificationRequest request{.automatic = false, .map = recipient.map};
    auto record = recipient.update.create ? recipient.update.create(definition, to)
                                          : manager.Create(definition, to, recipient.update, request);
    if (!record) return;
    if (location) record->SetLocation(*location);
    record->SetMessage(wonder_message);
    record->SetSummary(summary);
    for (const auto arg : args)
        record->summary_arguments.push_back({Simulation::SavedText{std::string(arg), {}}, {}});
    const bool known = std::ranges::find(recipient.definitions, static_cast<Simulation::DecisionType>(record->type),
                                         &Simulation::AutoDecision::kind) != recipient.definitions.end();
    manager.Send(std::move(record), known, to, recipient.update, recipient.effects);
}

} // namespace

// Linux XP2 RVA 0x2bd4050
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  const Simulation::DistrictConstruction::World& sites) {
    return Simulation::Components::CreateRule<Instance>(slot, [&] { return std::make_unique<Instance>(sites); });
}

// Linux XP2 RVA 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(const Simulation::Reporting::Recipient& recipient,
                                                const GameCore::Player::Instance& kToPlayer,
                                                const GameCore::Player::Instance& kWonderPlayer,
                                                const GameCore::Configuration::Game::Instance& config,
                                                const GameCore::Map::Player::Visibility::Manager& visibility,
                                                const GameCore::Definition::Building& kWonderDefinition,
                                                const GameCore::PlotCoord& kWonderLocation) {
    static constexpr char summary[] = "LOC_NOTIFICATION_WONDER_COMPLETED_SUMMARY";
    const auto playerName = config.GetPlayerConfiguration(
        static_cast<Simulation::Initialization::Hash>(kWonderPlayer.GetID())).GetPlayerName(config);
    const bool visible = kToPlayer.GetVisibility(visibility).IsVisible(kWonderLocation);
    send_wonder(recipient, kToPlayer.GetID(), summary, {playerName, kWonderDefinition.GetName()},
                visible ? &kWonderLocation : nullptr);
}

// Linux XP2 RVA 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(const Simulation::Reporting::Recipient& recipient,
                                                  const GameCore::Player::Instance& kToPlayer,
                                                  const GameCore::Definition::Building& kWonderDefinition) {
    send_wonder(recipient, kToPlayer.GetID(), "LOC_NOTIFICATION_WONDER_COMPLETED_UNMET_PLAYER_SUMMARY",
                {kWonderDefinition.GetName()});
}

} // namespace GameCore::Rules::Cities
