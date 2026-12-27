#if AU < 2
#include "GameCore/Utilities/Queue.inl"
#include "Platform/StaticHeapAllocator.inl"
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
#include "auto/GameCore/Unit/Operations/Node.inl"
#include "auto/GameCore/Unit/Operations/Operation.inl"
#include "auto/GameCore/Unit/Operations/PreOperationState.inl"
#endif
