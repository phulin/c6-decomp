#if AU < 2
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Serialization/OStream.inl"
#endif
#if AU < 3
#include "auto/GameCore/Interfaces/ICore.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Rules/Governments/Instance.inl"
#include "auto/GameCore/Rules/Governments/Shared/Instance.inl"
#endif
