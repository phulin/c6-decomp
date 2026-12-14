#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::IndexSerializer {

// XP2 declaration 0x2194880
void YieldTypes_ReadArray(xp2::Serialization::IStream & readFrom, xp2::Type<"GameCore::YieldIndexList<int>"> & writeTo, bool needsize, xp2::Specialization<"int">);
// XP2 declaration 0x289a040
void YieldTypes_ReadArray(xp2::Serialization::IStream & readFrom, xp2::Type<"GameCore::YieldIndexList<FixedPointT<8> >"> & writeTo, bool needsize, xp2::Specialization<"FixedPointT<8> ">);
} // namespace xp2::GameCore::IndexSerializer
