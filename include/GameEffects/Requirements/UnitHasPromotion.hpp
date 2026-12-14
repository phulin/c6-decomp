#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Requirements/Unit.hpp"

namespace GameEffects::Requirements {

class UnitHasPromotion : public c6::requirements::UnitConstant {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit UnitHasPromotion(c6::requirements::UnitConditions&);
    ~UnitHasPromotion() override;
private:
    bool OnInitialize(const c6::requirements::Parameters&) override;
};

} // namespace GameEffects::Requirements
