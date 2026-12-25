#pragma once

#include <map>
#include <memory>

#include "Decision.hpp"

namespace Policies {

// Aims for a science victory. Scores every answer and takes the best, or the
// random one if nothing beats it.
class Science final : public Policy {
public:
    Answer Choose(const Decision& decision) override;

    // What it remembers between decisions.
    struct Memory {
        struct Trail {
            std::vector<std::string> places;
            std::size_t next = 0;
        };
        int founded = 0, settlers_ordered = 0;
        std::string capital;
        // By unit: visits to each of its last 32 places, and where it came from.
        std::map<double, std::map<std::string, int>> visits;
        std::map<double, Trail> trails;
        std::map<double, std::string> last, unit_types, governors;
        std::map<std::string, std::map<std::string, int>> orders;
        std::map<double, double> city_menu_turns;
    };

private:
    void Remember(const Decision& decision, const Option& chosen);

    Memory m_memory;
};

} // namespace Policies
