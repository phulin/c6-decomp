#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/RandomAccess.inl"
#include "fastdelegate/FastDelegate1.inl"
#endif
#if AU < 1
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "Types/StaticArray.inl"
#include "Types/StaticArrayIterators.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Random.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
