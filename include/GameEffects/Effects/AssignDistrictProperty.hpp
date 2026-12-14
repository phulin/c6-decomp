#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AssignDistrictProperty();
    ~AssignDistrictProperty() override;
    using GameEffects::Effects::DistrictEffect::Apply;
    using GameEffects::Effects::DistrictEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(Simulation::DistrictWork&) override;
    bool Remove(Simulation::DistrictWork&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
