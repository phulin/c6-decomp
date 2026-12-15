#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AdjustDistrictProperty();
    ~AdjustDistrictProperty() override;
    using GameEffects::Effects::DistrictEffect::Apply;
    using GameEffects::Effects::DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference district) override;
    bool Remove(DistrictReference district) override;
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
