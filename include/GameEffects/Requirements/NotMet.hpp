#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class NotMet : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    bool OnInitialize(const c6::requirements::Parameters&) override;
public:
    ~NotMet() override;
    NotMet();
};

} // namespace GameEffects::Requirements
