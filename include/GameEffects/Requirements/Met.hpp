#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class Met : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
public:
    ~Met() override;
    Met();
};

} // namespace GameEffects::Requirements
