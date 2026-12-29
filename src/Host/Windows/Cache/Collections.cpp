#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"

template<class T, unsigned N, unsigned B>
uint ReflectedIDContainer<T, N, B>::Size() const { return m_uiCount; }

template<class T, unsigned N, unsigned B>
const T* ReflectedIDContainer<T, N, B>::BeginIndex(int* index) const {
    *index = 0;
    return NextIndex(index);
}

template<class T, unsigned N, unsigned B>
const T* ReflectedIDContainer<T, N, B>::NextIndex(int* index) const {
    while (*index <= GetLastIndex()) {
        auto* value = GetAtIndex((*index)++);
        if (value) return value;
    }
    return nullptr;
}

template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::EndIndex(int* index) {
    *index = GetLastIndex();
    return PrevIndex(index);
}

template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::PrevIndex(int* index) {
    return const_cast<T*>(static_cast<const RecycledIDContainer&>(*this).PrevIndex(index));
}

using Territory = GameCore::Map::Territory::Instance;
template Territory* RecycledIDContainer<Territory, 8, 16>::EndIndex(int*);
template Territory* RecycledIDContainer<Territory, 8, 16>::PrevIndex(int*);

using CacheCity = GameCore::Cache::City::Instance;
template uint ReflectedIDContainer<CacheCity, 8, 16>::Size() const;
template const CacheCity* ReflectedIDContainer<CacheCity, 8, 16>::BeginIndex(int*) const;
template const CacheCity* ReflectedIDContainer<CacheCity, 8, 16>::NextIndex(int*) const;

using CacheDistrict = GameCore::Cache::District::Instance;
template uint ReflectedIDContainer<CacheDistrict, 8, 16>::Size() const;
template const CacheDistrict* ReflectedIDContainer<CacheDistrict, 8, 16>::BeginIndex(int*) const;
template const CacheDistrict* ReflectedIDContainer<CacheDistrict, 8, 16>::NextIndex(int*) const;

using CacheUnit = GameCore::Cache::Unit::Instance;
template uint ReflectedIDContainer<CacheUnit, 8, 16>::Size() const;
template const CacheUnit* ReflectedIDContainer<CacheUnit, 8, 16>::BeginIndex(int*) const;
template const CacheUnit* ReflectedIDContainer<CacheUnit, 8, 16>::NextIndex(int*) const;
