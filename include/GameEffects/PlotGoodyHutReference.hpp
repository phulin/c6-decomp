#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class PlotGoodyHutReference {
public:
    PlotReference Plot;
    GameCore::GoodyHutTypes eGoodyHut;

    PlotGoodyHutReference();
    PlotGoodyHutReference(const GameCore::Map::Plot::Instance* plot, GameCore::GoodyHutTypes goody);
    bool operator==(const PlotGoodyHutReference& other) const;
    bool operator<(const PlotGoodyHutReference& other) const;
    static PlotGoodyHutReference Create(const GameCore::Map::Plot::Instance* plot, GameCore::GoodyHutTypes goody);
};

} // namespace GameEffects
