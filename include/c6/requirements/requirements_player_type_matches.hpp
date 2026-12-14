#pragma once

#include "c6/requirements/player.hpp"

namespace c6::requirements {

class PlayerTypeMatches : public ConstRequirement {
public:
    explicit PlayerTypeMatches(PlayerQueries queries) : queries_(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
private:
    PlayerQueries queries_;
};

} // namespace c6::requirements
