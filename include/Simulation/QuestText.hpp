#pragma once

#include "Localization/String.hpp"
#include "String/Basic.hpp"

#include <functional>
#include <optional>

namespace Simulation::Quests {

// XP2 hands the completed argument list to the host's toUTF8. Without a
// renderer keep the structured message available and return the source key.
struct QuestText {
    std::function<std::string(const Localization::String&)> render;
    std::optional<Localization::String> message;

    void Clear(String::Basic& output);
    void Assign(String::Basic& output, Localization::String label);
};

extern thread_local QuestText questText;

} // namespace Simulation::Quests
