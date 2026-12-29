#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map { class FeatureLayout; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Feature {

class Instance {
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
protected:
    GameCore::Map::Plot::Instance * m_pkOwner;
public:
    Instance();
    // XP2 declaration 0x2bcae60
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    // XP2 declaration 0x2c8af80
    bool IsValid() const;
    // XP2 declaration 0x293b370
    GameCore::FeatureTypes GetType() const;
    // XP2 declaration 0x293b380
    const GameCore::Map::FeatureLayout * GetLayout() const;
    // XP2 declaration 0x293b390
    GameCore::DirectionTypes GetDirection() const;
    // XP2 declaration 0x293b3e0
    void SetDirection(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x293b3c0
    const GameCore::Map::Feature::Instance::PropertyMap & GetProperties() const;
    // XP2 declaration 0x293b420
    GameCore::Map::Feature::Instance::PropertyMap & EditProperties();
};

} // namespace GameCore::Map::Feature

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Map {
inline Feature::Instance::Instance(GameCore::Map::Plot::Instance * pkOwner) : m_pkOwner(pkOwner) {}
}
namespace GameCore::Map {
inline bool Feature::Instance::IsValid() const {
    return m_pkOwner != nullptr;
}
}
