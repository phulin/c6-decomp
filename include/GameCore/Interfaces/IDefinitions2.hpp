#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IDefinitions2 : public GameCore::Interfaces::ICvUnknown {
public:
    IDefinitions2();
    // XP2 declaration 0x2c80c70
    static ::Types::GUID GetInterfaceId();

    virtual unsigned int GetTypeHash(GameCore::UnitAbilityTypes) = 0;
    virtual unsigned int GetTypeIndex(GameCore::UnitAbilityTypes) = 0;
    virtual const char * GetTypeName(GameCore::UnitAbilityTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::UnitAbilityTypes) = 0;
    virtual unsigned int GetTypeCount_UnitAbilityTypes() = 0;
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes) = 0;
};

} // namespace GameCore::Interfaces
