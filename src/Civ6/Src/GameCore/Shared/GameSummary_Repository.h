#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameSummary { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Shared { class GameSummaryRepository; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Shared::GameSummaryRepository &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Shared::GameSummaryRepository &);
}

namespace GameCore::Shared {

class GameSummaryRepository {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Shared::GameSummaryRepository &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Shared::GameSummaryRepository &);
    friend class GameCore::GameSummary::Instance;
    struct Moment;
    struct PlotState;
    enum class CollectionType : uint { NO_COLLECTION = 0, DATA_TOTAL = 1, DATA_DELTA = 2, };
    using DataSet = std::vector<std::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::allocator<std::tuple<unsigned int, unsigned int, FixedPointT<8> > > >;
    using DisplayInfo = std::tuple<std::basic_string<char>, std::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>;
    enum class MomentType : uint { None = 0, CityFounded = static_cast<uint>(-1052160711), CityCaptured = static_cast<uint>(-1618035741), CityDestroyed = static_cast<uint>(-1091249775), UnitKilled = static_cast<uint>(-1816174380), WonderConstructed = static_cast<uint>(-1806289306), NaturalWonderDiscovered = static_cast<uint>(-920625115), ReligionFounded = 476079650, PantheonFounded = static_cast<uint>(-698018375), };
public:
    static const unsigned int InvalidDataSet = 4294967295;
    static const unsigned short NoPlayer = 65535;
    static const unsigned int NoPlot = 4294967295;
    static const uint NoType = 0;
private:
    struct Moment {
        uint Turn;
        GameCore::Shared::GameSummaryRepository::MomentType Type;
        Localization::String Text;
        unsigned short Player1;
        unsigned short Player2;
        uint PlotIndex;
        int Data1;
        int Data2;
        // XP2 declaration 0x2d3b3f0
        Moment();
        // XP2 declaration 0x2d3b420
        bool operator==(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const;
        // XP2 declaration 0x2d3b490
        bool operator<(const GameCore::Shared::GameSummaryRepository::Moment & rhs) const;
    };
    struct PlotState {
        uint TerrainType;
        uint FeatureType;
        uint ResourceType;
        uint ConstructionType;
        unsigned short OwnerId;
        bool Pillaged;
        // XP2 declaration 0x2d3b500
        PlotState();
        // XP2 declaration 0x2d3b520
        bool operator==(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const;
        // XP2 declaration 0x2d3b570
        bool operator<(const GameCore::Shared::GameSummaryRepository::PlotState & rhs) const;
    };
    std::vector<std::tuple<std::basic_string<char>, std::tuple<std::basic_string<char>, std::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::vector<std::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::allocator<std::tuple<unsigned int, unsigned int, FixedPointT<8> > > > >, std::allocator<std::tuple<std::basic_string<char>, std::tuple<std::basic_string<char>, std::basic_string<char>, bool, GameCore::Shared::GameSummaryRepository::CollectionType>, std::vector<std::tuple<unsigned int, unsigned int, FixedPointT<8> >, std::allocator<std::tuple<unsigned int, unsigned int, FixedPointT<8> > > > > > > m_DataSets;
    std::vector<GameCore::Shared::GameSummaryRepository::Moment, std::allocator<GameCore::Shared::GameSummaryRepository::Moment> > m_Moments;
    std::vector<std::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState>, std::allocator<std::tuple<unsigned int, unsigned int, GameCore::Shared::GameSummaryRepository::PlotState> > > m_PlotStates;
public:
    // XP2 declaration 0x2a25a20
    GameSummaryRepository() = default;
    // XP2 declaration 0x2a25ef0
    // XP2 declaration 0x2a25f30
    virtual ~GameSummaryRepository() = default;
    // XP2 declaration 0x2d3b5c0
    uint AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3b780
    uint AddDataSet(std::string name, std::string locName, std::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
    // XP2 declaration 0x2d3b920
    bool UpdateDataSetDisplayInfo(uint index, std::string locName);
    // XP2 declaration 0x2d3bb20
    bool UpdateDataSetDisplayInfo(uint index, std::string locName, std::string locDescription);
    // XP2 declaration 0x2d3ba40
    bool UpdateDataSetDisplayInfo(uint index, std::string locName, std::string locDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType);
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
    // XP2 declaration 0x2d3c740
    bool AddMoment(GameCore::Shared::GameSummaryRepository::Moment kMoment);
    // XP2 declaration 0x2d3c770
    bool ClearMoments();
    // XP2 declaration 0x2d3c7d0
    uint GetMomentCount() const;
    // XP2 declaration 0x2d3c7f0
    bool GetMoment(uint index, GameCore::Shared::GameSummaryRepository::Moment & message) const;
    // XP2 declaration 0x2d3c830
    bool GetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState & state) const;
    // XP2 declaration 0x2d3c8b0
    bool SetPlotState(uint turn, uint plotIndex, GameCore::Shared::GameSummaryRepository::PlotState state);
};

inline uint GameSummaryRepository::GetMomentCount() const {
    return unsigned(m_Moments.size());
}
}
namespace GameCore::Shared {
inline uint GameSummaryRepository::AddDataSet(const char * szName, const char * szLocName, const char * szLocDescription, bool visible, GameCore::Shared::GameSummaryRepository::CollectionType dataCollectionType) {
    if (!szName || !*szName) return 0;
    std::string name(szName);
    std::string locName(szLocName);
    std::string locDescription(szLocDescription);
    return AddDataSet(name, locName, locDescription, visible, dataCollectionType);
}
}
