#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Data/VariantKey.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "uint.hpp"

namespace GameEffects::Requirements {

class PlotPropertyMatches final : public GameEffects::Requirements::SimpleRequirement {
    bool m_bFixedPlot;
    GameCore::Message::Handle m_UnitMovedEventHandle;
    GameCore::Message::Handle m_PlotPropertyChangedEventHandle;
    ::Data::VariantKey m_propertyKey;
    int m_propertyMinimum;
public:
    // XP2 declaration 0x238ef40
    // XP2 declaration 0x238efc0
    virtual ~PlotPropertyMatches();
    // XP2 declaration 0x238eca0
    static const char * GetTypeName();
    // XP2 declaration 0x238ecb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238ecc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238efe0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238f050
    void OnPlotPropertyChanged(GameCore::PlotCoord location, uint uiKey, int eChangeType);
};

} // namespace GameEffects::Requirements
