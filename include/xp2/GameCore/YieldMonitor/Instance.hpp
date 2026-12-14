#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::YieldMonitor {

class Instance {
public:
    // XP2 declaration 0x2c66bc0
    Instance();
    // XP2 declaration 0x2c66bd0
    ~Instance();
private:
    xp2::Type<"std::__1::vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, std::__1::allocator<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > >"> m_PlotYields;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::YieldMonitor::Instance::TradeYields, std::__1::allocator<GameCore::YieldMonitor::Instance::TradeYields> >"> m_TradeYields;  // 0x18
};

} // namespace xp2::GameCore::YieldMonitor
