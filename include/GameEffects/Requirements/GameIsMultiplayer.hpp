#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements { struct Scenario; }

namespace GameEffects::Requirements {

class GameIsMultiplayer : public GameEffects::Requirements::SimpleRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit GameIsMultiplayer(c6::requirements::Scenario&);
    ~GameIsMultiplayer() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario& data_;
};

} // namespace GameEffects::Requirements
