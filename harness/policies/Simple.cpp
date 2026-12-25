#include "Simple.hpp"

#include <initializer_list>

namespace Policies {
namespace {

std::string Capitals(std::string text) {
    for (char& letter : text)
        if (letter >= 'a' && letter <= 'z') letter = static_cast<char>(letter - 'a' + 'A');
    return text;
}

// Finds the first option with the earliest of these names.
std::optional<std::size_t> Find(const Decision& decision, std::initializer_list<const char*> names) {
    for (const char* name : names)
        for (std::size_t i = 0; i < decision.options.size(); ++i)
            if (Capitals(decision.options[i].name) == name) return i;
    return std::nullopt;
}

} // namespace

std::string PlainName(const Option& option) {
    std::string name = Capitals(option.name);
    for (const char* prefix : {"UNITOPERATION_", "UNITCOMMAND_"})
        if (name.rfind(prefix, 0) == 0) name.erase(0, std::char_traits<char>::length(prefix));
    return name == "MAKE_TRADE_ROUTE" ? "ESTABLISH_TRADE_ROUTE" : name;
}

Answer Random::Choose(const Decision& decision) { return {decision.random, ""}; }

Answer Settle::Choose(const Decision& decision) {
    if (decision.kind == "unit")
        for (std::size_t i = 0; i < decision.options.size(); ++i)
            if (decision.options[i].name == "found_city") return {i, ""};
    return {decision.random, ""};
}

Answer Peaceful::Choose(const Decision& decision) {
    if (const auto found = Find(decision, {"PASS", "KEEP_PRODUCTION", "KEEP_GREAT_WORKS", "POSITIVE", "ACKNOWLEDGE"}))
        return {*found, ""};
    std::optional<std::size_t> found;
    if (decision.kind == "unit") {
        found = Find(decision, {"FOUND_CITY", "FORTIFY", "SKIP"});
    } else if (decision.kind == "production" || decision.kind == "production_control") {
        found = Find(decision, {"BUILDING_MONUMENT", "BUILDING_GRANARY", "BUILDING_WATER_MILL", "UNIT_ARCHER", "UNIT_SLINGER",
                                "UNIT_WARRIOR", "UNIT_SPEARMAN", "UNIT_CROSSBOWMAN", "PROJECT_RESEARCH_GRANTS"});
    } else if (decision.kind == "congress") {
        // Cast the fewest votes, and keep others from a diplomatic victory.
        const auto& options = decision.options;
        for (std::size_t i = 0; i < options.size(); ++i)
            if (options[i].name == "votes" && (!found || *options[i].value < *options[*found].value)) found = i;
        for (std::size_t i = 0; i < options.size() && !found; ++i)
            if (options[i].resolution_name == "WC_RES_DIPLOVICTORY" && options[i].target_hash == decision.owner && options[i].value == 2)
                found = i;
    }
    return {found.value_or(decision.random), ""};
}

} // namespace Policies
