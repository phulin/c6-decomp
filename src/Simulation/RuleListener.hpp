#pragma once

#include <functional>
#include <utility>

namespace Simulation::Components {

template<class Rule, class Result, class... Args>
struct RuleListener {
    Rule* receiver;
    Result (*invoke)(Rule&, Args...);

    Result operator()(Args... args) const {
        return invoke(*receiver, std::forward<Args>(args)...);
    }
};

template<class Rule, class Result, class... Args, class Callback>
void Connect(std::function<Result(Args...)>& hook, Rule& rule, Callback callback) {
    hook = RuleListener<Rule, Result, Args...>{&rule, callback};
}

// Hosts can rebind individual hooks independently while a rule is live.
template<class Rule, class Result, class... Args>
void Disconnect(std::function<Result(Args...)>& hook, Rule& rule) {
    auto* listener = hook.template target<RuleListener<Rule, Result, Args...>>();
    if (listener && listener->receiver == &rule) hook = {};
}

} // namespace Simulation::Components
