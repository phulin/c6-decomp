#if AU < 2
#include "CoreComponent.inl"
#include "CoreComponentContainer.inl"
#include "GameCore/Map/IInstance.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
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
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
