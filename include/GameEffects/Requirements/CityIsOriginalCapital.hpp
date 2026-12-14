#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements { struct Scenario; }

namespace GameEffects::Requirements {

class CityIsOriginalCapital : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    c6::requirements::Scenario& data_;
    bool OnInitialize(const c6::requirements::Parameters&) override;
public:
    ~CityIsOriginalCapital() override;
    explicit CityIsOriginalCapital(c6::requirements::Scenario&);
};

} // namespace GameEffects::Requirements
