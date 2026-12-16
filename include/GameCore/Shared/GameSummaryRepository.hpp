#pragma once

#include "Serialization/GameSummaryStream.hpp"

#include "Localization/String.hpp"
#include "FixedPointT.hpp"

#include "XP2/Types.hpp"

#include <string>
#include <tuple>
#include <vector>

namespace GameCore::Shared {

class GameSummaryRepository {
public:
    enum class CollectionType : unsigned int {
        NO_COLLECTION = 0, DATA_TOTAL = 1, DATA_DELTA = 2
    };
    using DataSet = std::vector<std::tuple<unsigned int, unsigned int, FixedPointT<8>>>;
    enum class MomentType : unsigned int {
        None = 0x00000000U,
        CityFounded = 0xc1494d39U,
        CityCaptured = 0x9f8ebbe3U,
        CityDestroyed = 0xbef4d991U,
        UnitKilled = 0x93bf60d4U,
        WonderConstructed = 0x94563666U,
        NaturalWonderDiscovered = 0xc9206025U,
        ReligionFounded = 0x1c606622U,
        PantheonFounded = 0xd66515b9U,
    };
    class Moment;
    class PlotState;
    GameSummaryRepository();
    virtual ~GameSummaryRepository();
    unsigned int AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    unsigned int AddDataSet(std::string name, std::string locName, std::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3b920
    // DWARF: bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName);
    bool UpdateDataSetDisplayInfo(unsigned int index, std::string locName);
    bool UpdateDataSetDisplayInfo(unsigned int index, std::string locName, std::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3bb20
    // DWARF: bool UpdateDataSetDisplayInfo(uint index, std::__1::string locName, std::__1::string locDescription);
    bool UpdateDataSetDisplayInfo(unsigned int index, std::string locName, std::string locDescription);
    // XP2 declaration 0x2d3bc20
    bool DeleteDataSet(unsigned int index);
    unsigned int GetDataSetCount() const;
    // XP2 declaration 0x2d3bea0
    bool ResetDataSet(unsigned int index);
    bool ClearDataSets();
    const char * GetDataSetName(unsigned int index) const;
    // XP2 declaration 0x2d3bf70
    const char * GetDataSetDisplayName(unsigned int index) const;
    // XP2 declaration 0x2d3bfc0
    const char * GetDataSetDisplayDescription(unsigned int index) const;
    // XP2 declaration 0x2d3c010
    bool GetDataSetVisible(unsigned int index) const;
    GameCore::Shared::GameSummaryRepository::DataSet GetDataSetValues(unsigned int index) const;
    bool HasDataSetValues(unsigned int index) const;
    // XP2 declaration 0x2d3c0f0
    // DWARF: GameCore::Shared::GameSummaryRepository::DataSet CoalesceDataSet(uint index, uint initialTurn, uint finalTurn) const;
    GameCore::Shared::GameSummaryRepository::DataSet CoalesceDataSet(unsigned int index, unsigned int initialTurn, unsigned int finalTurn) const;
    bool GetDataSetValue(unsigned int index, unsigned int player, unsigned int turn, GameCore::FixedPoint & value) const;
    bool SetDataSetValue(unsigned int index, unsigned int player, unsigned int turn, GameCore::FixedPoint value);
    // XP2 declaration 0x2d3c5e0
    bool AddValueToDataSet(unsigned int index, unsigned int player, unsigned int turn, GameCore::FixedPoint value);
    GameCore::FixedPoint SumTurnDataForPlayer(unsigned int index, unsigned int player, unsigned int turn) const;
    // XP2 declaration 0x2d3c740
    // DWARF: bool AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment);
    bool AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment);
    // XP2 declaration 0x2d3c770
    bool ClearMoments();
    unsigned int GetMomentCount() const;
    // XP2 declaration 0x2d3c7f0
    // DWARF: bool GetMoment(uint index, GameCore::Shared::GameSummaryRepository::Moment & message) const;
    bool GetMoment(unsigned int index, GameCore::Shared::GameSummaryRepository::Moment & message) const;
    // XP2 declaration 0x2d3c830
    // DWARF: bool GetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const;
    bool GetPlotState(unsigned int turn, unsigned int plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const;
    // XP2 declaration 0x2d3c8b0
    // DWARF: bool SetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state);
    bool SetPlotState(unsigned int turn, unsigned int plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state);
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const GameSummaryRepository&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, GameSummaryRepository&);
    static const unsigned int InvalidDataSet = 4294967295U;
    static const unsigned short NoPlayer = 65535;
    static const unsigned int NoPlot = 4294967295U;
    static const unsigned int NoType = 0U;
    using DisplayInfo = std::tuple<std::string, std::string, bool, CollectionType>;
    std::vector<std::tuple<std::string, DisplayInfo, DataSet>> m_DataSets;  // 0x8
    std::vector<GameCore::Shared::GameSummaryRepository::Moment> m_Moments;  // 0x20
    std::vector<std::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState>> m_PlotStates;  // 0x38
};

class GameSummaryRepository::Moment {
public:
    ~Moment();
    Moment();
    // XP2 declaration 0x2d3b420
    bool operator==(const GameSummaryRepository::Moment & rhs) const;
    // XP2 declaration 0x2d3b490
    // DWARF: bool operator<(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const;
    bool operator<(const GameSummaryRepository::Moment & rhs) const;
    // XP2 declaration 0x2d3d130
    GameSummaryRepository::Moment & operator=(const GameSummaryRepository::Moment &);
    Moment(const GameSummaryRepository::Moment &);
    Moment(GameSummaryRepository::Moment &&);
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const GameSummaryRepository&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, GameSummaryRepository&);
    unsigned int Turn;  // 0x0
    MomentType Type;  // 0x4
    Localization::String Text;  // 0x8
    unsigned short Player1;  // 0x88
    unsigned short Player2;  // 0x8a
    unsigned int PlotIndex;  // 0x8c
    int Data1;  // 0x90
    int Data2;  // 0x94
};

class GameSummaryRepository::PlotState {
public:
    PlotState();
    // XP2 declaration 0x2d3b520
    bool operator==(const GameSummaryRepository::PlotState & rhs) const;
    // XP2 declaration 0x2d3b570
    // DWARF: bool operator<(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const;
    bool operator<(const GameSummaryRepository::PlotState & rhs) const;
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const GameSummaryRepository&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, GameSummaryRepository&);
    unsigned int TerrainType;  // 0x0
    unsigned int FeatureType;  // 0x4
    unsigned int ResourceType;  // 0x8
    unsigned int ConstructionType;  // 0xc
    unsigned short OwnerId;  // 0x10
    bool Pillaged;  // 0x12
};

} // namespace GameCore::Shared
