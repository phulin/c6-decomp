#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICore.hpp"

namespace xp2::GameCore::Map {

// Native base: public CoreComponentContainer<GameCore::Map::Component::IInstance>
class IInstance : public GameCore::Interfaces::ICore {
public:
    class ComponentEntry;
    // XP2 declaration 0x2a443f0
    virtual ~IInstance();
private:
    GameCore::Game::IInstance * m_pkParent;  // 0x20
    GameCore::Map::Reflection::Constants1 m_kConstants;  // 0x28
    xp2::Type<"GameCore::Map::IInstance::ComponentRegistry"> m_kComponentRegistry;  // 0x48
};

class IInstance::ComponentEntry {
public:
    // XP2 declaration 0x2a45bd0
    ComponentEntry();
    // XP2 declaration 0x2a45bf0
    ~ComponentEntry();
    // XP2 declaration 0x2a46620
    ComponentEntry(IInstance::ComponentEntry &&);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Map::CreateComponentFunc m_kCreator;  // 0x10
};

} // namespace xp2::GameCore::Map
