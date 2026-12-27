#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Feature { class IVolcano; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Map/Feature/NamedVolcanoTypesVector.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "uint.hpp"

namespace GameCore::Map::Feature {

class IManager {
public:
    virtual bool IsVolcano(int) const = 0;
    virtual uint GetNumVolcanoes() const = 0;
    virtual uint GetNumNaturalWonderVolcanoes() const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint) const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int) const = 0;
    virtual GameCore::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int) const = 0;
    virtual Localization::String GetVolcanoName(int) const = 0;
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes) const = 0;
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes) const = 0;
    virtual const GameCore::Map::Feature::IVolcano * GetVolcanoAt(int) const = 0;
    virtual int GetPercentVolcanoesActive() const = 0;
    virtual int GetNumActiveVolcanoes() const = 0;
    virtual int GetTotalVolcanoes() const = 0;
    virtual int GetNumNormalVolcanoes(bool) const = 0;
    virtual int GetNumEruptions() const = 0;
    virtual bool CanSufferEruption(int) const = 0;
    virtual bool IsActive(int) const = 0;
    virtual bool IsErupting(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual bool IsAffectedByEruption(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual GameCore::FixedPoint GetVolcanicPeriod(int, int) const = 0;
};

} // namespace GameCore::Map::Feature
