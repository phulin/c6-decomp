#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

#include <string>

namespace GameEffects::Effects {

class GrantFreeUnitByDomain : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit GrantFreeUnitByDomain(Simulation::Modifiers::AttachmentBindings&);
    ~GrantFreeUnitByDomain() override;
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
    bool SupportsRemove() const override;
private:
    std::string m_Domain;  // 0x8
};

} // namespace GameEffects::Effects
