#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotPropertyMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238ecb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238ecc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x238ef40
    // XP2 declaration 0x238efc0
    virtual ~PlotPropertyMatches();
private:
    // XP2 declaration 0x238efe0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238f050
    void OnPlotPropertyChanged(GameCore::PlotCoord location, unsigned int uiKey, int eChangeType);
    bool m_bFixedPlot;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_UnitMovedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_PlotPropertyChangedEventHandle;  // 0xa0
    xp2::Type<"Data::VariantKey"> m_propertyKey;  // 0xb0
    int m_propertyMinimum;  // 0xb4
};

} // namespace xp2::GameEffects::Requirements
