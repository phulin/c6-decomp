#include "GameCore/Rules/Cities/Functions.hpp"

#include "DefinitionContext.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"

#include <stdexcept>

void TestWonderNotifications() {
    using namespace Simulation;
    using Record = GameCore::Reporting::Notification::Instance;
    struct Sink final : NotificationEffects {
        std::vector<Record> added;
        void Added(int, const Record& record) override { added.push_back(record); }
        void Activated(int, const Record&, bool) override {}
        void Dismissed(int, const Record&) override {}
        void LocalBlockingChanged(int, int) override {}
    } sink;
    Test::DefinitionContext host;
    host.game.allocation = host.game.lists.ever_alive = {0, 1};
    GameCore::Map::Player::Visibility::Manager visibility(host.game);
    visibility.Initialize(3, 3, false, false);
    GameCore::Player::Instance to, builder;
    to.id = 0;
    builder.id = 1;
    GameCore::Definition::Building wonder;
    wonder.SetName("LOC_WONDER");
    GameCore::Reporting::Notification::Manager manager;
    const PlayerDecisions player{.player = 0, .human = true};
    NotificationUpdate update{.configured_human = true};
    const AutoDecision rows[]{{DecisionType(0x7cacc6ff), 1, false}};
    const Reporting::Recipient target{manager, player, update, sink, rows};
    const PlotCoord site{1, 1};
    for (int mode : {0, 1, 2}) {
        manager.Initialize(nullptr);
        if (mode == 0) {
            GameCore::Rules::Cities::SendWonderCompletedByUnmetPlayerNotification(target, to, wonder);
        } else {
            if (mode == 2) visibility.ChangeVisibilityCount(0, 4, 1);
            GameCore::Rules::Cities::SendWonderCompletedByMetPlayerNotification(
                target, to, builder, host.config, visibility, wonder, site);
        }
        if (sink.added.size() != 1) throw std::runtime_error("wonder delivery");
        const auto& record = sink.added.front();
        if (record.message != "LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE" ||
            record.summary != (mode ? "LOC_NOTIFICATION_WONDER_COMPLETED_SUMMARY" :
                                      "LOC_NOTIFICATION_WONDER_COMPLETED_UNMET_PLAYER_SUMMARY") ||
            record.summary_arguments.size() != (mode ? 2u : 1u) ||
            std::get<SavedText>(record.summary_arguments.back().value).key != "LOC_WONDER" ||
            (mode && std::get<SavedText>(record.summary_arguments.front().value).key !=
                host.config.GetPlayerConfiguration(1).GetPlayerName(host.config)) ||
            record.location != (mode == 2 ? site : PlotCoord::Default()))
            throw std::runtime_error("wonder summary or visibility");
        sink.added.clear();
        manager.Uninitialize();
    }
}
