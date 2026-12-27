#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class IFeatureDefinition1; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IDefinitions2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c70
    static ::Types::GUID GetInterfaceId();
    virtual uint GetTypeHash(GameCore::UnitAbilityTypes) = 0;
    virtual uint GetTypeIndex(GameCore::UnitAbilityTypes) = 0;
    virtual const char * GetTypeName(GameCore::UnitAbilityTypes) = 0;
    virtual const char * GetTypeDisplayName(GameCore::UnitAbilityTypes) = 0;
    virtual uint GetTypeCount_UnitAbilityTypes() = 0;
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes) = 0;
};

} // namespace GameCore::Interfaces
