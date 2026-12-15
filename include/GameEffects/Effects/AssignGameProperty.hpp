#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignGameProperty : public GameEffects::Effects::GameEffect {
public:
    AssignGameProperty();
    ~AssignGameProperty() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GameEffect::Apply;
    using GameEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GameReference) override;
    bool Remove(GameReference) override;

private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
