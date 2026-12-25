#pragma once

#include "Decision.hpp"

namespace Policies {

// Always takes the random answer.
class Random final : public Policy {
public:
    Answer Choose(const Decision& decision) override;
};

// Founds a city whenever it can. Otherwise random.
class Settle final : public Policy {
public:
    Answer Choose(const Decision& decision) override;
};

// A quiet opponent that settles, defends itself and passes on everything optional.
class Peaceful final : public Policy {
public:
    Answer Choose(const Decision& decision) override;
};

} // namespace Policies
