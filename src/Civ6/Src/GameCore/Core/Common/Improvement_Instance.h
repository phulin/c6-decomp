#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

namespace GameCore::Map::Improvement {

using IDType = GameCore::Player::ComponentID;

} // namespace GameCore::Map::Improvement

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

namespace Data { class TypedVariantManager; }

namespace GameCore::Map::Improvement {

class Manager {
public:
    // XP2 declaration 0x2a3e8e0
    static void Initialize();
    // XP2 declaration 0x2a3e900
    static ::Data::TypedVariantManager * GetPropertyValueManager();
};

} // namespace GameCore::Map::Improvement

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Map::Improvement {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2421440
inline bool Instance::IsValid() const { return m_pkOwner != nullptr; }

} // namespace GameCore::Map::Improvement
