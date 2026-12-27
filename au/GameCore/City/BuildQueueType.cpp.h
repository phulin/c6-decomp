#if AU < 2
#include "GameCore/City/Operations/Build.inl"
#include "GameCore/City/Operations/BuildParameters.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/SharedParameters/Instance.inl"
#include "GameCore/SharedParameters/Modifiers.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Utilities/Queue.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/GameCore/City/BuildQueueNode.inl"
#include "auto/GameCore/City/BuildQueueType.inl"
#include "auto/GameCore/City/Operations/BaseHandler.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#endif
