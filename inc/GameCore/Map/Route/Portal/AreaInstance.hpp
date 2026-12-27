#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Area { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "uint.hpp"

namespace GameCore::Map::Route::Portal {

class AreaInstance : public GameCore::Map::Route::Portal::Instance {
    using AreaArray = eastl::fixed_vector<const GameCore::Map::Area::Instance *, 3, true, eastl::allocator>;
protected:
    GameCore::Map::Route::Portal::AreaInstance::AreaArray m_kAreas;
public:
    // XP2 declaration 0x2bcf960
    virtual bool AddSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcfa30
    virtual bool RemoveSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcfa60
    bool LinksArea(const GameCore::Map::Area::Instance * pkArea) const;
    // XP2 declaration 0x2bcfad0
    bool LinksAnyArea(const GameCore::Map::Route::Portal::AreaInstance::AreaArray & kCompare) const;
    // XP2 declaration 0x2bd1100
    const GameCore::Map::Route::Portal::AreaInstance::AreaArray & GetAreas() const;
    // XP2 declaration 0x2bcfb60
    bool Read(::Serialization::IStream & loadFrom, uint uiVersion);
    // XP2 declaration 0x2bcfd00
    bool Write(::Serialization::OStream & saveTo) const;
protected:
    // XP2 declaration 0x2bcfab0
    void AddArea(const GameCore::Map::Area::Instance * pkArea);
    // XP2 declaration 0x2bcf980
    void AttachAreas();
};

} // namespace GameCore::Map::Route::Portal
