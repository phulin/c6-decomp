#include "GameCore/Interfaces/IPlot1.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Interfaces/IFeatureLayout1.hpp"
#include "GameCore/Interfaces/IMapFeature1.hpp"
#include "GameCore/Interfaces/IMapImprovement1.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Plot/Reflection/Constants1.hpp"
#include "GameCore/Map/Plot/Reflection/TerrainVis1.hpp"
#include "GameCore/Map/Plot/Reflection/Variants1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Interfaces/IPlot1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c92990
::Types::GUID IPlot1::GetInterfaceId() {
    return {0x06d84d33, 0x1fec, 0x4d90,
            {0x8f, 0x51, 0xde, 0xca, 0xbc, 0x4b, 0x67, 0xf8}};
}

} // namespace GameCore::Interfaces
