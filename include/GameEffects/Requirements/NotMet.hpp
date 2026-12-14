#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class NotMet : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
public:
    ~NotMet() override;
    NotMet();
};

} // namespace GameEffects::Requirements
