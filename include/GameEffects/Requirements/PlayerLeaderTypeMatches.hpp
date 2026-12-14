#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements { struct Scenario; }

namespace GameEffects::Requirements {

class PlayerLeaderTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit PlayerLeaderTypeMatches(c6::requirements::Scenario&);
    ~PlayerLeaderTypeMatches() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
private:
    c6::requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
