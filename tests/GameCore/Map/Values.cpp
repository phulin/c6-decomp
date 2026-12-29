#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include <cassert>

int main() {
    using namespace GameCore;
    using namespace GameCore::Map;
    assert(CoordRange(-8, 8, true) == 8);
    assert(CoordRange(-9, 8, true) == 7);
    assert(CoordRange(16, 8, true) == 0);
    assert(CoordRange(9, 8, false) == 9);
    assert(WrapCoordDifference(-4, 8, true) == -4);
    assert(WrapCoordDifference(4, 8, true) == 4);
    assert(WrapCoordDifference(-5, 8, true) == 3);
    assert(WrapCoordDifference(5, 8, true) == -3);
    assert(WrapCoordDifference(5, 8, false) == 5);
    assert(Hexspace::PlotXToX(4, -3) == 6);
    assert(Hexspace::PlotXToX(4, 3) == 3);
    for (int y = -10; y <= 10; ++y)
        assert(Hexspace::XToPlotX(Hexspace::PlotXToX(4, y), y) == 4);
    assert(Hexspace::Distance(-4, 3) == 4);
    assert(Hexspace::Distance(-4, -3) == 7);
    using Dir = Hexspace::Direction;
    for (int i = 0; i < 6; ++i) {
        assert(Dir::TurnAround(i) == DirectionTypes{(i + 3) % 6});
        assert(Dir::TurnLeft(i) == DirectionTypes{(i + 5) % 6});
        assert(Dir::TurnRight(i) == DirectionTypes{(i + 1) % 6});
        assert(Dir::X()[i] == -Dir::X(Dir::TurnAround(i)));
        assert(Dir::Y()[i] == -Dir::Y(Dir::TurnAround(i)));
    }
    assert(Dir::TurnLeft(-1) == DirectionTypes::NO_DIRECTION);
    assert(Dir::TurnRight(6) == DirectionTypes::NO_DIRECTION);
    assert(Dir::TurnAround(6) == DirectionTypes::NO_DIRECTION);

    Route::Portal::Instance portal;
    assert(!portal.AddSourceAt(-1));
    assert(portal.AddSourceAt(-2));
    assert(!portal.AddSourceAt(-2));
    assert(portal.HasSourceAt(-2));
    assert(portal.RemoveSourceAt(-2));
    assert(!portal.RemoveSourceAt(-2));
    assert(portal.AddSourceAt(12));
    portal.AddExitAt(-2);
    portal.AddExitAt(9);
    portal.AddExitAt(9);
    portal.AddExitAt(15);
    assert(portal.GetExitCount() == 2);
    portal.Initialize(27);
    assert(portal.GetEntrancePlotIndex() == 27);
    assert(portal.GetSourcePlots().empty());
    assert(portal.HasExitAt(9));
    portal.RemoveExitAt(9);
    assert(portal.GetExitCount() == 1 && portal.GetExitPlotIndex(0) == 15);

    Continent::Instance continent;
    continent.Initialize(3, false);
    assert(continent.GetContinentType() == ContinentTypes{-1});
    continent.SetContinentType(ContinentTypes{2});
    assert(continent.GetContinentType() == ContinentTypes{2});
    Area::Boundaries edges;
    assert(edges.m_iSouthEdge == -1);
    edges.m_iSouthEdge = 12;
    continent.SetBoundaries(edges);
    edges.m_iSouthEdge = 5;
    assert(continent.GetBoundaries().m_iSouthEdge == 12);

    using Options = Terrain::Builder::FeatureCheckOptions;
    Options options;
    assert(options.eCheckMultiTiled && !options.eIgnoreExistingFeature);
    options.eCheckMultiTiled = false;
    options.eIgnoreExistingFeature = true;
    Options single(options.eCheckMultiTiled);
    assert(!single.eCheckMultiTiled && !single.eIgnoreExistingFeature);
    Options both(options.eCheckMultiTiled, options.eIgnoreExistingFeature);
    assert(!both.eCheckMultiTiled && both.eIgnoreExistingFeature);
    Terrain::Builder::FeatureParam feature(FeatureTypes{2});
    assert(feature.eFeature == FeatureTypes{2} && feature.eDirection == DirectionTypes::NO_DIRECTION);

    Route::Connections routes;
    assert(routes.GetHighBits() == 0 && routes.GetLowBits() == 0);
    for (int from = 0; from < 6; ++from) {
        for (int to = 0; to < 6; ++to) {
            if (from == to) continue;
            routes.SetConnection(DirectionTypes{from}, DirectionTypes{to});
        }
    }
    assert(routes.GetLowBits() == 0xffffffffu);
    assert(routes.GetHighBits() == 0x0fffffffu);
    routes.SetBits(0x12345678abcdef90ull);
    assert(routes.GetLowBits() == 0xabcdef90u && routes.GetHighBits() == 0x12345678u);
    Route::Connections edge(0x8000000000000000ull);
    edge.SetConnection(DirectionTypes{4}, DirectionTypes{1});
    assert(edge.GetHighBits() == 0x80000c00u && edge.GetLowBits() == 0);

    assert(StartPosInfo() == StartPosInfo::None());
    assert(StartPosInfo::RandomMajor().m_eType == StartPosType::RANDOM_MAJOR);
    assert(!(StartPosInfo::RandomMinor() == StartPosInfo::RandomMajor()));
    assert(!(StartPosInfo(PlayerTypes{3}) == StartPosInfo(PlayerTypes{4})));

    Territory::Boundaries bounds;
    assert(bounds.m_iNorthEdge == -1 && bounds.m_iSouthEdge == -1);
    assert(bounds.m_iEastEdge == -1 && bounds.m_iWestEdge == -1);

    Map::Plot::Reflection::CityAttributes1 attributes{};
    attributes.m_ePlayer = -1;
    assert(!attributes.IsValid());
    attributes.m_ePlayer = 0;
    assert(attributes.IsValid());
}
