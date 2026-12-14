#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignCityProperty : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AssignCityProperty();
    ~AssignCityProperty() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record&) override;
    bool Remove(c6::found_city::Record&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
