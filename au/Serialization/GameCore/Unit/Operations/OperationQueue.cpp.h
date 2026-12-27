#if AU < 2
#include "CoreComponent.inl"
#include "GameCore/Unit/Operations/BaseHandler.inl"
#include "GameCore/Utilities/Queue.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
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
#include "auto/GameCore/Unit/Operations/BaseHandler.inl"
#include "auto/GameCore/Unit/Operations/Node.inl"
#include "auto/GameCore/Unit/Operations/Operation.inl"
#include "auto/GameCore/Unit/Operations/PreOperationState.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
