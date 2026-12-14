#pragma once

#include "FixedPointT.hpp"
#include "GameCore/YieldIndexList.hpp"

namespace GameCore::IndexSerializer {

template<class T>
void YieldTypes_ReadArray(::Serialization::IStream& readFrom, YieldIndexList<T>& writeTo, bool needsize);

// XP2 declaration 0x2194880
template<> void YieldTypes_ReadArray<int>(::Serialization::IStream& readFrom, YieldIndexList<int>& writeTo, bool needsize);
// XP2 declaration 0x289a040
template<> void YieldTypes_ReadArray<FixedPointT<8>>(::Serialization::IStream& readFrom, YieldIndexList<FixedPointT<8>>& writeTo, bool needsize);
} // namespace GameCore::IndexSerializer
