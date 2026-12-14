#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Component {

// Native base: public CoreComponent<GameCore::Map::IInstance>
class IInstance {
protected:
    IInstance() = default;
public:
    // XP2 declaration 0x2a42660
    IInstance(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a42680
    // XP2 declaration 0x2a42690
    virtual ~IInstance();
    // XP2 declaration 0x2a426c0
    virtual bool RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426d0
    virtual bool InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a426e0
    virtual bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2a426f0
    virtual bool Write(Serialization::OStream & saveTo) const;
};

} // namespace xp2::GameCore::Map::Component
