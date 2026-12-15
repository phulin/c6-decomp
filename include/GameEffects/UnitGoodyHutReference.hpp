#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class UnitGoodyHutReference {
public:
    UnitReference Unit;
    GameCore::GoodyHutTypes eGoodyHut;

    UnitGoodyHutReference();
    UnitGoodyHutReference(UnitReference unit, GameCore::GoodyHutTypes goody);
    bool operator==(const UnitGoodyHutReference& other) const;
    bool operator<(const UnitGoodyHutReference& other) const;
    static UnitGoodyHutReference Create(GameCore::Unit::Instance* unit, GameCore::GoodyHutTypes goody);
};

} // namespace GameEffects
