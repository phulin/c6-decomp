#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirementSetFactory.hpp"

namespace xp2::GameEffects::Factories {

template<> class RequirementSetFactory<xp2::Type<"GameEffects::RequirementSets::TestAll">> : public GameEffects::IRequirementSetFactory {
public:
    // XP2 declaration 0x244cd90
    RequirementSetFactory();
    // XP2 declaration 0x244d030
    virtual ~RequirementSetFactory();
    // XP2 declaration 0x244d050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x244d060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x244d070
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters & parameters);
    // XP2 declaration 0x244d120
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const;
};

template<> class RequirementSetFactory<xp2::Type<"GameEffects::RequirementSets::TestAny">> : public GameEffects::IRequirementSetFactory {
public:
    // XP2 declaration 0x244d560
    RequirementSetFactory();
    // XP2 declaration 0x244d650
    virtual ~RequirementSetFactory();
    // XP2 declaration 0x244d670
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x244d680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x244d690
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters & parameters);
    // XP2 declaration 0x244d740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const;
};

} // namespace xp2::GameEffects::Factories
