#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class IInstance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Component_Types.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Component {

class IInstance : public CoreComponent<GameCore::Map::IInstance> {
public:
    // XP2 declaration 0x2a42660
    IInstance(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a42680
    // XP2 declaration 0x2a42690
    virtual ~IInstance();
    // XP2 declaration 0x2a426a0
    virtual void DoTurn();
    // XP2 declaration 0x2a426b0
    virtual void Update();
    // XP2 declaration 0x2a426c0
    virtual bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426d0
    virtual bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426e0
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2a426f0
    virtual bool Write(::Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Component
