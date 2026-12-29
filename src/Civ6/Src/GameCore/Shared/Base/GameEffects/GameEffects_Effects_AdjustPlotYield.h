#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustPlotYield final : public GameEffects::Effects::BaseEffect {
    std::vector<int, std::allocator<int> > m_Amounts;
    std::vector<GameCore::YieldTypes, std::allocator<GameCore::YieldTypes> > m_Yields;
public:
    // XP2 declaration 0x24a7110
    AdjustPlotYield() = default;
    AdjustPlotYield(const GameEffects::Effects::AdjustPlotYield &);
    AdjustPlotYield(GameEffects::Effects::AdjustPlotYield &&);
    GameEffects::Effects::AdjustPlotYield & operator=(const GameEffects::Effects::AdjustPlotYield &);
    GameEffects::Effects::AdjustPlotYield & operator=(GameEffects::Effects::AdjustPlotYield &&);
    // XP2 declaration 0x24327a0
    // XP2 declaration 0x24327d0
    virtual ~AdjustPlotYield() = default;
    // XP2 declaration 0x2352ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2352ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352f80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353110
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2353270
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
