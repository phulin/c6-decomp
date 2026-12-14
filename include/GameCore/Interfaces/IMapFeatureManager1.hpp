#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapFeatureManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    using NamedVolcanoTypesVector = eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>;

    static ::Types::GUID GetInterfaceId();
    IMapFeatureManager1();

    virtual bool IsVolcano(int iPlotIndex) const = 0;
    virtual unsigned int GetNumVolcanoes() const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(unsigned int uiIndex) const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const = 0;
    virtual NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const = 0;
    virtual Localization::String GetVolcanoName(int iPlotIndex) const = 0;
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const = 0;
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const = 0;
    virtual int GetPercentVolcanoesActive() const = 0;
    virtual int GetNumActiveVolcanoes() const = 0;
    virtual int GetTotalVolcanoes() const = 0;
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const = 0;
    virtual int GetNumEruptions() const = 0;
    virtual bool CanSufferEruption(int iPlotIndex) const = 0;
    virtual bool IsActive(int iPlotIndex) const = 0;
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const = 0;
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const = 0;
    virtual GameCore::FixedPoint GetVolcanicPeriod(int iPlotIndex, int minSeverity) const = 0;
};

} // namespace GameCore::Interfaces
