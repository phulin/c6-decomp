#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AssignDistrictProperty();
    ~AssignDistrictProperty() override;
    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::DistrictWork&) override;
    bool Remove(c6::DistrictWork&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
