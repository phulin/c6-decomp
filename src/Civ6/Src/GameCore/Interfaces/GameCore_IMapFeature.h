#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Interfaces { class IFeatureLayout1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IMapFeature1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
    // XP2 declaration 0x2c8af30
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FeatureTypes GetType() const = 0;
    virtual GameCore::DirectionTypes GetDirection() const = 0;
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const = 0;
    virtual const GameCore::Interfaces::IMapFeature1::PropertyMap & GetProperties() const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8af30
inline ::Types::GUID IMapFeature1::GetInterfaceId() {
    static const ::Types::GUID id = {0x97eb4f27, 0xa07f, 0x4eac, {0xaf, 0xed, 0x29, 0x23, 0x82, 0xb7, 0x61, 0xa1}};
    return id;
}

} // namespace GameCore::Interfaces
