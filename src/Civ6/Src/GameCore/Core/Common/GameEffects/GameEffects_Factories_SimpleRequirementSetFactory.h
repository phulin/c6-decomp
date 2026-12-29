#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementSetParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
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

#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

#include <memory>

namespace GameEffects::Factories {

// Linux XP2 template RequirementSetFactory.RequirementSetFactory
// Defaulted at its first declaration for value initialization.

// Linux XP2 template RequirementSetFactory.Destroy
template<class RequirementSet>
RequirementSetFactory<RequirementSet>::~RequirementSetFactory() = default;

// Linux XP2 template RequirementSetFactory.GetTypeName
template<class RequirementSet>
const char* RequirementSetFactory<RequirementSet>::GetTypeName() const {
    return RequirementSet::GetTypeName();
}

// Linux XP2 template RequirementSetFactory.GetTypeInfo
template<class RequirementSet>
void RequirementSetFactory<RequirementSet>::GetTypeInfo(TypeInfo& info) const {
    RequirementSet::GetTypeInfo(info);
}

// Linux XP2 template RequirementSetFactory.Create
template<class RequirementSet>
RequirementSetReference RequirementSetFactory<RequirementSet>::Create(const RequirementSetParameters& parameters) {
    Memory::Allocator<RequirementSet> alloc;
    auto requirementSet = std::allocate_shared<RequirementSet>(alloc);
    if (!requirementSet || !requirementSet->Initialize(parameters)) return {};
    return requirementSet;
}

// Linux XP2 template RequirementSetFactory.ValidateDefinition
template<class RequirementSet>
ValidateDefinitionResult RequirementSetFactory<RequirementSet>::ValidateDefinition(
    const RequirementSetDefinitionReference& definition) const {
    if (definition) {
        const auto type = GameCore::Utilities::MakeHash(RequirementSet::GetTypeName());
        if (definition->GetTypeId() == type) return ValidateDefinitionResult::Valid;
    }
    return ValidateDefinitionResult::UnknownError;
}

} // namespace GameEffects::Factories
