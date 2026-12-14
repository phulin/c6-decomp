#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/Unit.hpp"

namespace GameEffects::Requirements {

class UnitHasPromotion : public Simulation::Requirements::UnitConstant {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit UnitHasPromotion(Simulation::Requirements::UnitConditions&);
    ~UnitHasPromotion() override;
private:
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
};

} // namespace GameEffects::Requirements
