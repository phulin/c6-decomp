#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/unit.hpp"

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
