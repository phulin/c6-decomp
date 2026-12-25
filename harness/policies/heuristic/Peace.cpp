#include "Strategy.hpp"

namespace Policies::Heuristic {

std::optional<Command> OrderPeace(const View& view, int continuing_campaign, const Accept& accept) {
    std::vector<Command> orders;
    for (const auto& [id, peer] : view.Known().peers) {
        if (!peer.alive || !peer.at_war || peer.kind == PeerKind::OTHER || id == continuing_campaign || peer.must_fight) continue;
        for (const auto& order : view.PeaceOrders(id)) orders.push_back(order);
    }
    // Answer an offer before making one.
    for (const bool answers : {true, false})
        for (const auto& order : orders)
            if ((order.target != NONE) == answers && accept(order)) return order;
    return std::nullopt;
}

} // namespace Policies::Heuristic
