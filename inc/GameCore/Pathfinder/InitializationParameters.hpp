#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class Instance; }

#include "GameCore/Pathfinder/ABeginDelegate.hpp"
#include "GameCore/Pathfinder/ACostDelegate.hpp"
#include "GameCore/Pathfinder/AEndDelegate.hpp"
#include "GameCore/Pathfinder/AGetExtraChildDelegate.hpp"
#include "GameCore/Pathfinder/AHeuristicDelegate.hpp"
#include "GameCore/Pathfinder/ANotifyChildDelegate.hpp"
#include "GameCore/Pathfinder/ANotifyListDelegate.hpp"
#include "GameCore/Pathfinder/ANumExtraChildrenDelegate.hpp"
#include "GameCore/Pathfinder/APointDelegate.hpp"
#include "GameCore/Pathfinder/AValidDelegate.hpp"
#include "fastdelegate/FastDelegate2.hpp"
#include "fastdelegate/FastDelegate4.hpp"
#include "fastdelegate/FastDelegate5.hpp"

namespace GameCore::Pathfinder {

class InitializationParameters {
public:
    int iColumns;
    int iRows;
    bool bWrapX;
    bool bWrapY;
    GameCore::Pathfinder::APointDelegate IsPathDestDelegate;
    GameCore::Pathfinder::APointDelegate DestValidDelegate;
    GameCore::Pathfinder::AHeuristicDelegate HeuristicDelegate;
    GameCore::Pathfinder::ACostDelegate CostDelegate;
    GameCore::Pathfinder::AValidDelegate ValidDelegate;
    GameCore::Pathfinder::ANotifyChildDelegate NotifyChildDelegate;
    GameCore::Pathfinder::ANotifyListDelegate NotifyListDelegate;
    GameCore::Pathfinder::ANumExtraChildrenDelegate NumExtraChildrenDelegate;
    GameCore::Pathfinder::AGetExtraChildDelegate GetExtraChildDelegate;
    GameCore::Pathfinder::ABeginDelegate InitializeDelegate;
    GameCore::Pathfinder::AEndDelegate UninitializeDelegate;
    const void * pData;
    // XP2 declaration 0x2a501b0
    InitializationParameters();
    // XP2 declaration 0x2a50260
    InitializationParameters(const GameCore::Map::Instance * pkMap);
};

} // namespace GameCore::Pathfinder
