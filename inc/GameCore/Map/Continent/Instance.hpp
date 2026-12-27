#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Map/Area/Boundaries.hpp"

namespace GameCore::Map::Continent { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Continent::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Continent::Instance &);
}

namespace GameCore::Map::Continent {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Continent::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Continent::Instance &);
protected:
    int m_iID;
    GameCore::ContinentTypes m_eContinentType;
    int m_iNumPlots;
    unsigned int m_uiFertility;
    GameCore::Map::Area::Boundaries m_Boundaries;
public:
    // XP2 declaration 0x2d01810
    Instance();
    // XP2 declaration 0x2d01830
    ~Instance() = default;
    // XP2 declaration 0x2d01840
    void Initialize(int iID, bool bWater);
    void SetID(int);
    int GetID() const;
    // XP2 declaration 0x2d01860
    GameCore::ContinentTypes GetContinentType() const;
    // XP2 declaration 0x2d01870
    void SetContinentType(const GameCore::ContinentTypes eContinent);
    int GetPlotCount() const;
    // XP2 declaration 0x2d01880
    void ChangePlotCount(int iChange);
    unsigned int GetFertility() const;
    // XP2 declaration 0x2d12ff0
    void ChangeFertility(unsigned int uiDelta);
    // XP2 declaration 0x2cc4af0
    const GameCore::Map::Area::Boundaries & GetBoundaries() const;
    // XP2 declaration 0x2d01890
    void SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries);
};

} // namespace GameCore::Map::Continent
