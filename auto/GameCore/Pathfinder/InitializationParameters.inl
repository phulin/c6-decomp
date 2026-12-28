#pragma once
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Map/Instance.hpp"
namespace GameCore::Pathfinder {
inline InitializationParameters::InitializationParameters(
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
}
