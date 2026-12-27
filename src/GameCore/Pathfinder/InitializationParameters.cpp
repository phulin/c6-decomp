#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/FastDelegate4.inl"
#include "fastdelegate/FastDelegate5.inl"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "au/GameCore/Pathfinder/InitializationParameters.cpp.h"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a501b0
InitializationParameters::InitializationParameters()
    : iColumns(0),
      iRows(0),
      bWrapX(false),
      bWrapY(false),
      IsPathDestDelegate(nullptr),
      DestValidDelegate(nullptr),
      HeuristicDelegate(nullptr),
      CostDelegate(nullptr),
      ValidDelegate(nullptr),
      NotifyChildDelegate(nullptr),
      NotifyListDelegate(nullptr),
      NumExtraChildrenDelegate(nullptr),
      GetExtraChildDelegate(nullptr),
      InitializeDelegate(nullptr),
      UninitializeDelegate(nullptr),
      pData(nullptr) {}

// Linux XP2 RVA 0x2a50260
InitializationParameters::InitializationParameters(
        const GameCore::Map::Instance * pkMap)
    : iColumns(0),
      iRows(0),
      bWrapX(false),
      bWrapY(false),
      IsPathDestDelegate(nullptr),
      DestValidDelegate(nullptr),
      HeuristicDelegate(nullptr),
      CostDelegate(nullptr),
      ValidDelegate(nullptr),
      NotifyChildDelegate(nullptr),
      NotifyListDelegate(nullptr),
      NumExtraChildrenDelegate(nullptr),
      GetExtraChildDelegate(nullptr),
      InitializeDelegate(nullptr),
      UninitializeDelegate(nullptr),
      pData(nullptr) {
    iColumns = pkMap->GetGridWidth();
    iRows = pkMap->GetGridHeight();
    bWrapX = pkMap->IsWrapX();
    bWrapY = pkMap->IsWrapY();
}

} // namespace GameCore::Pathfinder
