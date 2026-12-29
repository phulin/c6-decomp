#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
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
