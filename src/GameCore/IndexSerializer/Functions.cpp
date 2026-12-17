#include "GameCore/IndexSerializer/Functions.hpp"

namespace GameCore::IndexSerializer {

template void YieldTypes_ReadArray<int>(::Serialization::IStream& readFrom, YieldIndexList<int>& writeTo, bool needsize);
template void YieldTypes_ReadArray<FixedPointT<8>>(::Serialization::IStream& readFrom, YieldIndexList<FixedPointT<8>>& writeTo, bool needsize);

} // namespace GameCore::IndexSerializer
