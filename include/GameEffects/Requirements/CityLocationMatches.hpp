#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements { struct Scenario; }

namespace GameEffects::Requirements {

class CityLocationMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit CityLocationMatches(c6::requirements::Scenario&);
    ~CityLocationMatches() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
private:
    c6::requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
