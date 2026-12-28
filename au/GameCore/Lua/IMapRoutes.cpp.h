#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#endif
#if AU < 2
#include "CoreComponent.inl"
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Map/Route/Portal/Instance.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 3
#include "auto/GameCore/Map/Route/Portal/AreaInstance.inl"
#include "auto/GameCore/Map/Route/Portal/Instance.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IMapRoutes.inl"
#include "auto/GameCore/Map/Route/Manager.inl"
#endif
