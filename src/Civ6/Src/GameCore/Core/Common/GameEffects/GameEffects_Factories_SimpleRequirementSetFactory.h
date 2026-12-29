#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementSetParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Factories {

template<class RequirementSet>
class RequirementSetFactory : public GameEffects::IRequirementSetFactory {
public:
    // XP2 declaration 0x244cd90
    // XP2 declaration 0x244d560
    RequirementSetFactory() = default;
    RequirementSetFactory(const RequirementSetFactory &);
    RequirementSetFactory(RequirementSetFactory &&);
    RequirementSetFactory & operator=(const RequirementSetFactory &);
    RequirementSetFactory & operator=(RequirementSetFactory &&);
    // XP2 declaration 0x244d030
    // XP2 declaration 0x244d650
    virtual ~RequirementSetFactory();
    // XP2 declaration 0x244d050
    // XP2 declaration 0x244d670
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x244d060
    // XP2 declaration 0x244d680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x244d070
    // XP2 declaration 0x244d690
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters & parameters);
    // XP2 declaration 0x244d120
    // XP2 declaration 0x244d740
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference & definition) const;
};

} // namespace GameEffects::Factories
