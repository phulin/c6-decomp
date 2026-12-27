#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Map/Improvement/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Map::Improvement {

class Instance {
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
protected:
    GameCore::Map::Plot::Instance * m_pkOwner;
public:
    Instance();
    // XP2 declaration 0x2bcae70
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    // XP2 declaration 0x2421440
    bool IsValid() const;
    // XP2 declaration 0x2a3e750
    GameCore::ImprovementTypes GetType() const;
    // XP2 declaration 0x2a3e760
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2a3e770
    GameCore::Map::Improvement::IDType GetID() const;
    // XP2 declaration 0x2a3e7a0
    bool HasDirection(GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2a3e7f0
    uint GetDirections() const;
    // XP2 declaration 0x2a3e820
    void SetDirection(GameCore::DirectionTypes eDirection, bool bExclusive);
    // XP2 declaration 0x2a3e790
    bool IsPillaged() const;
    // XP2 declaration 0x2a3e7d0
    const GameCore::Map::Improvement::Instance::PropertyMap & GetProperties() const;
    // XP2 declaration 0x2a3e8c0
    GameCore::Map::Improvement::Instance::PropertyMap & EditProperties();
};

} // namespace GameCore::Map::Improvement
