#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "au/Serialization/MapContainerInstances.cpp.h"

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Map::Feature::ExtraYield&);
IStream& operator>>(IStream&, GameCore::Map::Feature::ExtraYield&);
IStream& operator>>(IStream&, GameCore::Map::Feature::FeatureYields&);
OStream& operator<<(OStream&, const GameCore::Map::Area::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Area::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Continent::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Continent::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Feature::Eruption&);
IStream& operator>>(IStream&, GameCore::Map::Feature::Eruption&);
OStream& operator<<(OStream&, const GameCore::Map::FeatureLayout&);
IStream& operator>>(IStream&, GameCore::Map::FeatureLayout&);
OStream& operator<<(OStream&, const GameCore::Map::Landmass::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Landmass::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Chokepoint&);
IStream& operator>>(IStream&, GameCore::Map::Region::Chokepoint&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Region::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::River::Flood&);
IStream& operator>>(IStream&, GameCore::Map::River::Flood&);
OStream& operator<<(OStream&, const GameCore::Map::Territory::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Territory::Instance&);
} // namespace Serialization

// Linux XP2 RVA 0x2ced2c0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Area::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2a49600
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Continent::Instance>(Serialization::OStream&, eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator> const&);
// Linux XP2 RVA 0x2dd8780
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Feature::Eruption>(Serialization::OStream&, eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator> const&);
// Linux XP2 RVA 0x2a43300
template Serialization::OStream& Serialization::operator<< <GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u> const&);
// Linux XP2 RVA 0x2cef6c0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Landmass::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2d09d50
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Region::Chokepoint, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8u, 16u> const&);
// Linux XP2 RVA 0x2d09bd0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Region::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2de97f0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::River::Flood>(Serialization::OStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator> const&);
// Linux XP2 RVA 0x2d1fcf0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2ced440
template Serialization::IStream& Serialization::operator>><GameCore::Map::Area::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2a49680
template Serialization::IStream& Serialization::operator>><GameCore::Map::Continent::Instance>(Serialization::IStream&, eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>&);
// Linux XP2 RVA 0x2dd87e0
template Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::Eruption>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>&);
// Linux XP2 RVA 0x2a43480
template Serialization::IStream& Serialization::operator>><GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>&);
// Linux XP2 RVA 0x2cef840
template Serialization::IStream& Serialization::operator>><GameCore::Map::Landmass::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2d0a060
template Serialization::IStream& Serialization::operator>><GameCore::Map::Region::Chokepoint, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8u, 16u>&);
// Linux XP2 RVA 0x2d09ed0
template Serialization::IStream& Serialization::operator>><GameCore::Map::Region::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2de98b0
template Serialization::IStream& Serialization::operator>><GameCore::Map::River::Flood>(Serialization::IStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator>&);
// Linux XP2 RVA 0x2d1fb50
template Serialization::IStream& Serialization::operator>><GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2dd8ee0
template Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::FeatureYields>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>&);
// Linux XP2 RVA 0x2dd8740
template Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::ExtraYield>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>&);
// Linux XP2 RVA 0x2d02f50
template Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> > const&);
// Linux XP2 RVA 0x2d03010
template Serialization::IStream& Serialization::operator>><GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >&);
// Linux XP2 RVA 0x2d02fb0
template Serialization::OStream& Serialization::operator<< <unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >(Serialization::OStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> > const&);
// Linux XP2 RVA 0x2d03020
template Serialization::IStream& Serialization::operator>><unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >&);
