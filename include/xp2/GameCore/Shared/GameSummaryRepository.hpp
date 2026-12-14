#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Shared {

class GameSummaryRepository {
public:
    class Moment;
    class PlotState;
    // XP2 declaration 0x2a25a20
    GameSummaryRepository();
    // XP2 declaration 0x2a25ef0
    // XP2 declaration 0x2a25f30
    virtual ~GameSummaryRepository();
    // XP2 declaration 0x2d3b5c0
    // DWARF: uint AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    unsigned int AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, xp2::Type<"GameCore::Shared::GameSummaryRepository::CollectionType"> dataCollectionType);
    // XP2 declaration 0x2d3b780
    // DWARF: uint AddDataSet(std::__1::string name, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    unsigned int AddDataSet(xp2::Type<"std::__1::string"> name, xp2::Type<"std::__1::string"> locName, xp2::Type<"std::__1::string"> locDescription, bool visible, xp2::Type<"GameCore::Shared::GameSummaryRepository::CollectionType"> dataCollectionType);
    // XP2 declaration 0x2d3b920
    // DWARF: bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName);
    bool UpdateDataSetDisplayInfo(unsigned int index, xp2::Type<"std::__1::string"> locName);
    // XP2 declaration 0x2d3ba40
    // DWARF: bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    bool UpdateDataSetDisplayInfo(unsigned int index, xp2::Type<"std::__1::string"> locName, xp2::Type<"std::__1::string"> locDescription, bool visible, xp2::Type<"GameCore::Shared::GameSummaryRepository::CollectionType"> dataCollectionType);
    // XP2 declaration 0x2d3bb20
    // DWARF: bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription);
    bool UpdateDataSetDisplayInfo(unsigned int index, xp2::Type<"std::__1::string"> locName, xp2::Type<"std::__1::string"> locDescription);
    // XP2 declaration 0x2d3bc20
    bool DeleteDataSet(unsigned int index);
    // XP2 declaration 0x2d3be80
    unsigned int GetDataSetCount() const;
    // XP2 declaration 0x2d3bea0
    bool ResetDataSet(unsigned int index);
    // XP2 declaration 0x2d3bf00
    bool ClearDataSets();
    // XP2 declaration 0x2d3bf30
    const char * GetDataSetName(unsigned int index) const;
    // XP2 declaration 0x2d3bf70
    const char * GetDataSetDisplayName(unsigned int index) const;
    // XP2 declaration 0x2d3bfc0
    const char * GetDataSetDisplayDescription(unsigned int index) const;
    // XP2 declaration 0x2d3c010
    bool GetDataSetVisible(unsigned int index) const;
    // XP2 declaration 0x2d3c050
    // DWARF: GameCore::Shared::GameSummaryRepository::DataSet GetDataSetValues(uint index) const;
    xp2::Type<"GameCore::Shared::GameSummaryRepository::DataSet"> GetDataSetValues(unsigned int index) const;
    // XP2 declaration 0x2d3c0b0
    bool HasDataSetValues(unsigned int index) const;
    // XP2 declaration 0x2d3c0f0
    // DWARF: GameCore::Shared::GameSummaryRepository::DataSet CoalesceDataSet(uint index, uint initialTurn, uint finalTurn) const;
    xp2::Type<"GameCore::Shared::GameSummaryRepository::DataSet"> CoalesceDataSet(unsigned int index, unsigned int initialTurn, unsigned int finalTurn) const;
    // XP2 declaration 0x2d3c490
    bool GetDataSetValue(unsigned int index, unsigned int player, unsigned int turn, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2d3c550
    bool SetDataSetValue(unsigned int index, unsigned int player, unsigned int turn, GameCore::FixedPoint value);
    // XP2 declaration 0x2d3c5e0
    bool AddValueToDataSet(unsigned int index, unsigned int player, unsigned int turn, GameCore::FixedPoint value);
    // XP2 declaration 0x2d3c6a0
    GameCore::FixedPoint SumTurnDataForPlayer(unsigned int index, unsigned int player, unsigned int turn) const;
    // XP2 declaration 0x2d3c740
    // DWARF: bool AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment);
    bool AddMoment(xp2::Type<"GameCore::Shared::GameSummaryRepository::Moment"> kMoment);
    // XP2 declaration 0x2d3c770
    bool ClearMoments();
    // XP2 declaration 0x2d3c7d0
    unsigned int GetMomentCount() const;
    // XP2 declaration 0x2d3c7f0
    // DWARF: bool GetMoment(uint index, GameCore::Shared::GameSummaryRepository::Moment & message) const;
    bool GetMoment(unsigned int index, xp2::Type<"GameCore::Shared::GameSummaryRepository::Moment"> & message) const;
    // XP2 declaration 0x2d3c830
    // DWARF: bool GetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const;
    bool GetPlotState(unsigned int turn, unsigned int plotIndex, xp2::Type<"GameCore::Shared::GameSummaryRepository::PlotState"> & state) const;
    // XP2 declaration 0x2d3c8b0
    // DWARF: bool SetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state);
    bool SetPlotState(unsigned int turn, unsigned int plotIndex, xp2::Type<"GameCore::Shared::GameSummaryRepository::PlotState"> state);
private:
    xp2::Type<"const unsigned int"> InvalidDataSet;
    xp2::Type<"const unsigned short"> NoPlayer;
    xp2::Type<"const unsigned int"> NoPlot;
    xp2::Type<"const uint"> NoType;
    xp2::Type<"std::__1::vector<std::__1::tuple<std::__1::basic_string<char>, std::__1::tuple<std::__1::basic_string<char>, std::__1::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> > > > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char>, std::__1::tuple<std::__1::basic_string<char>, std::__1::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> > > > > > >"> m_DataSets;  // 0x8
    xp2::Type<"std::__1::vector<GameCore::Shared::GameSummaryRepository::Moment, std::__1::allocator<GameCore::Shared::GameSummaryRepository::Moment> >"> m_Moments;  // 0x20
    xp2::Type<"std::__1::vector<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState> > >"> m_PlotStates;  // 0x38
};

class GameSummaryRepository::Moment {
public:
    // XP2 declaration 0x2a26050
    ~Moment();
    // XP2 declaration 0x2d3b3f0
    Moment();
    // XP2 declaration 0x2d3b420
    bool operator==(const GameSummaryRepository::Moment & rhs) const;
    // XP2 declaration 0x2d3b490
    // DWARF: bool operator<(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const;
    bool operator<(const GameSummaryRepository::Moment & rhs) const;
    // XP2 declaration 0x2d3d130
    GameSummaryRepository::Moment & operator=(const GameSummaryRepository::Moment &);
    // XP2 declaration 0x2d3da40
    Moment(const GameSummaryRepository::Moment &);
    // XP2 declaration 0x2d3db60
    Moment(GameSummaryRepository::Moment &&);
private:
    unsigned int Turn;  // 0x0
    xp2::Type<"GameCore::Shared::GameSummaryRepository::MomentType"> Type;  // 0x4
    xp2::Type<"Localization::String"> Text;  // 0x8
    unsigned short Player1;  // 0x88
    unsigned short Player2;  // 0x8a
    unsigned int PlotIndex;  // 0x8c
    int Data1;  // 0x90
    int Data2;  // 0x94
};

class GameSummaryRepository::PlotState {
public:
    // XP2 declaration 0x2d3b500
    PlotState();
    // XP2 declaration 0x2d3b520
    bool operator==(const GameSummaryRepository::PlotState & rhs) const;
    // XP2 declaration 0x2d3b570
    // DWARF: bool operator<(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const;
    bool operator<(const GameSummaryRepository::PlotState & rhs) const;
private:
    unsigned int TerrainType;  // 0x0
    unsigned int FeatureType;  // 0x4
    unsigned int ResourceType;  // 0x8
    unsigned int ConstructionType;  // 0xc
    unsigned short OwnerId;  // 0x10
    bool Pillaged;  // 0x12
};

} // namespace xp2::GameCore::Shared
