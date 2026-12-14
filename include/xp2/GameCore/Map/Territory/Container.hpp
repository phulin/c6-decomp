#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Component/IInstance.hpp"

namespace xp2::GameCore::Map::Territory {

class Container : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x2d1e1d0
    static const GameCore::Map::Territory::Container & Get();
    // XP2 declaration 0x2d1e290
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1e300
    static GameCore::Map::Territory::Container * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e3e0
    // XP2 declaration 0x2d1e410
    virtual ~Container();
    // XP2 declaration 0x2d1e9d0
    virtual bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2d1ea10
    virtual bool Write(Serialization::OStream & saveTo) const;
private:
    unsigned int ms_uiComponentIndex;
    GameCore::Map::Territory::TerritoryArray m_kTerritories;  // 0x18
    GameCore::Map::Territory::TerritoryPlotArray m_kPlotTerritories;  // 0x60
};

} // namespace xp2::GameCore::Map::Territory
