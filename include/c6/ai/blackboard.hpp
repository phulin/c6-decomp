#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Blackboard
namespace GameCore::AI::BehaviorTree {
class Blackboard {
public:
    // XP2 declaration 0x26e71f0
    GameCore::AI::BehaviorTree::Blackboard & operator=(const GameCore::AI::BehaviorTree::Blackboard &);
    // XP2 declaration 0x26c4460
    Blackboard();
    // XP2 declaration 0x26c46a0
    ~Blackboard();
    // XP2 declaration 0x26c4740
    void Initialize();
    // XP2 declaration 0x26c4810
    void Clear();
    // XP2 declaration 0x26c48c0
    void CleanJobs();
    // XP2 declaration 0x26c4920
    int AddJobs(Platform::Job * jobs);
    // XP2 declaration 0x26c4990
    Platform::Job * GetJobs(int jobNumber);
    // XP2 declaration 0x26c4270
    AutoVariableString toString() const;
private:
    struct JobHolder;
    // XP2 declaration 0x26c3a00
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26c38f0
    void Write(Serialization::OStream & stream) const;
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > m_unitsData;  // offset 0x0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > m_techsData;  // offset 0x20
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > m_buildingData;  // offset 0x40
    GameCore::AI::BehaviorTree::BlackboardVector<int> m_intData;  // offset 0x60
    GameCore::AI::BehaviorTree::BlackboardVector<bool> m_boolData;  // offset 0x80
    GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> m_plotData;  // offset 0xa0
    GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > m_stringData;  // offset 0xc0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > m_improvementsData;  // offset 0xe0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > m_idData;  // offset 0x100
    GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > m_fixedPointData;  // offset 0x120
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > m_districtsData;  // offset 0x140
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > m_civicsData;  // offset 0x160
    void * m_indexer[12];  // offset 0x180
    int m_jobIndex;  // offset 0x1e0
    Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1, 0> > m_jobs;  // offset 0x1e8
    GameCore::AI::BehaviorTree::StringTable m_dataStringTable;  // offset 0x200
public:
    // XP2 declaration 0x26e22c0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e23a0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2480
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2560
    GameCore::AI::BehaviorTree::BlackboardVector<int> * GetList<int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2640
    GameCore::AI::BehaviorTree::BlackboardVector<bool> * GetList<bool>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2720
    GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2800
    GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * GetList<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e28e0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e29c0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2aa0
    GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * GetList<FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2b80
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e2c60
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef550
    GameCore::AI::BehaviorTree::BlackboardVector<const bool> * GetList<const bool>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef560
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef570
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef580
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef590
    GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> * GetList<const GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef5a0
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef5b0
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef5c0
    GameCore::AI::BehaviorTree::BlackboardVector<const int> * GetList<const int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef5d0
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef5e0
    GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> * GetList<const unsigned int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef5f0
    GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > * GetList<const String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef600
    GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > * GetList<const FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef610
    GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> * GetList<unsigned int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26ef620
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e22d0
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e23b0
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2490
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2570
    const GameCore::AI::BehaviorTree::BlackboardVector<int> * GetList<int>(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2650
    const GameCore::AI::BehaviorTree::BlackboardVector<bool> * GetList<bool>(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2730
    const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2810
    const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * GetList<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e28f0
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e29d0
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2ab0
    const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * GetList<FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2b90
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2c70
    const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2da0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::UNIT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    // XP2 declaration 0x26e2ea0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::TECH_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    // XP2 declaration 0x26e2fa0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BUILDING_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    // XP2 declaration 0x26e30a0
    uint Get<int, GameCore::AI::BehaviorTree::INT_DATA>(const String::Basic & tag, const int * defaultValue);
    // XP2 declaration 0x26e3170
    uint Get<FixedPointT<8>, GameCore::AI::BehaviorTree::FIXED_POINT_DATA>(const String::Basic & tag, const FixedPointT<8> * defaultValue);
    // XP2 declaration 0x26e3250
    uint Get<bool, GameCore::AI::BehaviorTree::BOOL_DATA>(const String::Basic & tag, const bool * defaultValue);
    // XP2 declaration 0x26e3320
    uint Get<GameCore::PlotCoord, GameCore::AI::BehaviorTree::MAP_POINT_DATA>(const String::Basic & tag, const GameCore::PlotCoord * defaultValue);
    // XP2 declaration 0x26e33f0
    uint Get<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::STRING_DATA>(const String::Basic & tag, const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * defaultValue);
    // XP2 declaration 0x26e34f0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::IMPROVEMENT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    // XP2 declaration 0x26e35f0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::DISTRICT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    // XP2 declaration 0x26e36f0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::CIVICS_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    // XP2 declaration 0x26e37f0
    uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::ID_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Blackboard::JobHolder
namespace GameCore::AI::BehaviorTree {
struct Blackboard::JobHolder {
public:
    int Turn;  // offset 0x0
    int JobNumber;  // offset 0x4
    Platform::Job * Jobs;  // offset 0x8
    // XP2 declaration 0x26c5190
    JobHolder();
    // XP2 declaration 0x26c48b0
    ~JobHolder();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DataEntry
namespace GameCore::AI::BehaviorTree {
struct DataEntry {
public:
    static const int UNINITIALIZED_INDEX = -1;
    uint LabelHash;  // offset 0x0
    int Indices[12];  // offset 0x4
    // XP2 declaration 0x26c6bd0
    DataEntry();
    // No separate body
    DataEntry(const String::Basic &);
    // XP2 declaration 0x26c4b00
    DataEntry(uint stringHash);
    // XP2 declaration 0x26c3790
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26c3700
    void Write(Serialization::OStream & stream) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::StringTable
namespace GameCore::AI::BehaviorTree {
class StringTable {
public:
    // XP2 declaration 0x26c4e50
    ~StringTable();
    // XP2 declaration 0x26e75f0
    GameCore::AI::BehaviorTree::StringTable & operator=(const GameCore::AI::BehaviorTree::StringTable &);
    // XP2 declaration 0x26c42b0
    StringTable();
    // XP2 declaration 0x26c42c0
    bool GetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int & index);
    // XP2 declaration 0x26c43b0
    void SetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int index);
    // XP2 declaration 0x26c43a0
    void Clear();
private:
    static String::Basic s_error;
    // XP2 declaration 0x26c38a0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26c3840
    void Write(Serialization::OStream & stream) const;
    using DataList = Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1, 0> >;
    GameCore::AI::BehaviorTree::StringTable::DataList m_indexTable;  // offset 0x0
};
}
#endif // XP2 scaffold
