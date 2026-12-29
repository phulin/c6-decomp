#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data {

enum class VariantValueType : short { dvt_None = 0, dvt_Bool = 1, dvt_Int32 = 2, dvt_UInt32 = 3, dvt_Float = 4, dvt_char8 = 5, dvt_char16 = 6, dvt_GUID = 7, dvt_VariantMap = 8, dvt_VariantVector = 9, dvt_TypedVariantMap = 10, dvt_TypedVariantVector = 11, dvt_Coord2DInt16 = 12, dvt_Coord2DInt32 = 13, dvt_Coord2DFloat = 14, dvt_Coord3DInt16 = 15, dvt_Coord3DInt32 = 16, dvt_Coord3DFloat = 17, dvt_PairInt16 = 18, dvt_PairInt32 = 19, dvt_Int64 = 20, dvt_UInt64 = 21, dvt_TypedVariantVectorMap = 22, dvt_DDSImage = 23, dvt_ZLibDDSImage = 24, dvt_MaxBaseTypes = 25, dvt_UserType = 1024, };

} // namespace Data
