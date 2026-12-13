#pragma once

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository
namespace GameCore::Shared {
class GameSummaryRepository {
private:
    enum class CollectionType : uint { NO_COLLECTION = 0, DATA_TOTAL = 1, DATA_DELTA = 2, };
    using DataSet = std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> > > >;
    using DisplayInfo = std::__1::tuple<std::__1::basic_string<char>, std::__1::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>;
public:
    static const unsigned int InvalidDataSet = 4294967295;
    static const unsigned short NoPlayer = 65535;
    static const unsigned int NoPlot = 4294967295;
    static const uint NoType = 0;
    // XP2 declaration 0x2a25a20
    GameSummaryRepository();
    // XP2 declaration 0x2a25ef0
    // XP2 declaration 0x2a25f30
    virtual ~GameSummaryRepository();  // virtual slot 0
    // XP2 declaration 0x2d3b5c0
    uint AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3b780
    uint AddDataSet(std::__1::string name, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3b920
    bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName);
    // XP2 declaration 0x2d3bb20
    bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription);
    // XP2 declaration 0x2d3ba40
    bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3bc20
    bool DeleteDataSet(uint index);
    // XP2 declaration 0x2d3be80
    uint GetDataSetCount() const;
    // XP2 declaration 0x2d3bea0
    bool ResetDataSet(uint index);
    // XP2 declaration 0x2d3bf00
    bool ClearDataSets();
    // XP2 declaration 0x2d3bf30
    const char * GetDataSetName(uint index) const;
    // XP2 declaration 0x2d3bf70
    const char * GetDataSetDisplayName(uint index) const;
    // XP2 declaration 0x2d3bfc0
    const char * GetDataSetDisplayDescription(uint index) const;
    // XP2 declaration 0x2d3c010
    bool GetDataSetVisible(uint index) const;
    // XP2 declaration 0x2d3c050
    GameCore::Shared::GameSummaryRepository::DataSet GetDataSetValues(uint index) const;
    // XP2 declaration 0x2d3c0b0
    bool HasDataSetValues(uint index) const;
    // XP2 declaration 0x2d3c0f0
    GameCore::Shared::GameSummaryRepository::DataSet CoalesceDataSet(uint index, uint initialTurn, uint finalTurn) const;
    // XP2 declaration 0x2d3c490
    bool GetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2d3c550
    bool SetDataSetValue(uint index, uint player, uint turn, GameCore::FixedPoint value);
    // XP2 declaration 0x2d3c5e0
    bool AddValueToDataSet(uint index, uint player, uint turn, GameCore::FixedPoint value);
    // XP2 declaration 0x2d3c6a0
    GameCore::FixedPoint SumTurnDataForPlayer(uint index, uint player, uint turn) const;
private:
    enum class MomentType : uint { None = 0, CityFounded = -1052160711, CityCaptured = -1618035741, CityDestroyed = -1091249775, UnitKilled = -1816174380, WonderConstructed = -1806289306, NaturalWonderDiscovered = -920625115, ReligionFounded = 476079650, PantheonFounded = -698018375, };
    struct Moment;
public:
    // XP2 declaration 0x2d3c740
    bool AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment);
    // XP2 declaration 0x2d3c770
    bool ClearMoments();
    // XP2 declaration 0x2d3c7d0
    uint GetMomentCount() const;
    // XP2 declaration 0x2d3c7f0
    bool GetMoment(uint index, GameCore::Shared::GameSummaryRepository::Moment & message) const;
private:
    struct PlotState;
public:
    // XP2 declaration 0x2d3c830
    bool GetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const;
    // XP2 declaration 0x2d3c8b0
    bool SetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state);
private:
    std::__1::vector<std::__1::tuple<std::__1::basic_string<char>, std::__1::tuple<std::__1::basic_string<char>, std::__1::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> > > > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char>, std::__1::tuple<std::__1::basic_string<char>, std::__1::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::__1::vector<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, FixedPointT<8> > > > > > > m_DataSets;  // offset 0x8
    std::__1::vector<GameCore::Shared::GameSummaryRepository::Moment, std::__1::allocator<GameCore::Shared::GameSummaryRepository::Moment> > m_Moments;  // offset 0x20
    std::__1::vector<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState> > > m_PlotStates;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository::Moment
namespace GameCore::Shared {
struct GameSummaryRepository::Moment {
public:
    // XP2 declaration 0x2a26050
    ~Moment();
    // XP2 declaration 0x2d3d130
    GameCore::Shared::GameSummaryRepository::Moment & operator=(const GameCore::Shared::GameSummaryRepository::Moment &);
    // XP2 declaration 0x2d3da40
    Moment(const GameCore::Shared::GameSummaryRepository::Moment &);
    // XP2 declaration 0x2d3db60
    Moment(GameCore::Shared::GameSummaryRepository::Moment &&);
    // XP2 declaration 0x2d3b3f0
    Moment();
    // XP2 declaration 0x2d3b420
    bool operator==(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const;
    // XP2 declaration 0x2d3b490
    bool operator<(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const;
    uint Turn;  // offset 0x0
    GameCore::Shared::GameSummaryRepository::MomentType Type;  // offset 0x4
    Localization::String Text;  // offset 0x8
    unsigned short Player1;  // offset 0x88
    unsigned short Player2;  // offset 0x8a
    uint PlotIndex;  // offset 0x8c
    int Data1;  // offset 0x90
    int Data2;  // offset 0x94
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Shared::GameSummaryRepository::PlotState
namespace GameCore::Shared {
struct GameSummaryRepository::PlotState {
public:
    // XP2 declaration 0x2d3b500
    PlotState();
    // XP2 declaration 0x2d3b520
    bool operator==(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const;
    // XP2 declaration 0x2d3b570
    bool operator<(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const;
    uint TerrainType;  // offset 0x0
    uint FeatureType;  // offset 0x4
    uint ResourceType;  // offset 0x8
    uint ConstructionType;  // offset 0xc
    unsigned short OwnerId;  // offset 0x10
    bool Pillaged;  // offset 0x12
};
}
#endif // XP2 scaffold
