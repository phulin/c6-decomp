#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

#include <string>

namespace GameEffects::Effects {

class GrantFreeUnitByDomain : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit GrantFreeUnitByDomain(c6::modifiers::AttachmentBindings&);
    ~GrantFreeUnitByDomain() override;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
    bool SupportsRemove() const override;
private:
    std::string m_Domain;  // 0x8
};

} // namespace GameEffects::Effects
