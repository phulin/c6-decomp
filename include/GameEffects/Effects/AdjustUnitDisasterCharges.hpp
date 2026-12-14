#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustUnitDisasterCharges : public GameEffects::Effects::UnitEffect {
public:
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
    virtual ~AdjustUnitDisasterCharges();
    explicit AdjustUnitDisasterCharges(Simulation::Modifiers::AttachmentBindings&);
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
private:
    int m_Amount;  // 0x8
    Simulation::Modifiers::Object m_Owner;  // 0x10
};

} // namespace GameEffects::Effects
