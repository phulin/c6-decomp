#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace c6::requirements { struct Scenario; }

namespace GameEffects::Requirements {

class PlayerLeaderTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit PlayerLeaderTagMatches(c6::requirements::Scenario&);
    ~PlayerLeaderTagMatches() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
private:
    c6::requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
