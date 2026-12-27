#if AU < 2
#include "CoreComponentContainer.inl"
#include "GameCore/Map/IInstanceIsPlot.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/PlotDistance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/IInstancePlotXY.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Interfaces/ICore.inl"
#include "auto/GameCore/Map/IInstance.inl"
#endif
