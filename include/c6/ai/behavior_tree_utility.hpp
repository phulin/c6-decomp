#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<GameCore::BuildingTypes> {
public:
    /* template argument T = GameCore::BuildingTypes */
    GameCore::BuildingTypes Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26cb1a0
    BehaviorTreePriority();
    // XP2 declaration 0x26d7580
    BehaviorTreePriority(GameCore::BuildingTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // No separate body
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes> &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<GameCore::CivicTypes> {
public:
    /* template argument T = GameCore::CivicTypes */
    GameCore::CivicTypes Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26cd3a0
    BehaviorTreePriority();
    // XP2 declaration 0x26d1520
    BehaviorTreePriority(GameCore::CivicTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // XP2 declaration 0x26d2d90
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes> & other) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<GameCore::DistrictTypes> {
public:
    /* template argument T = GameCore::DistrictTypes */
    GameCore::DistrictTypes Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26ccc60
    BehaviorTreePriority();
    // XP2 declaration 0x26d4fd0
    BehaviorTreePriority(GameCore::DistrictTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // No separate body
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes> &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<GameCore::ImprovementTypes> {
public:
    /* template argument T = GameCore::ImprovementTypes */
    GameCore::ImprovementTypes Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26cbc20
    BehaviorTreePriority();
    // XP2 declaration 0x26d44f0
    BehaviorTreePriority(GameCore::ImprovementTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // No separate body
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes> &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<GameCore::TechTypes> {
public:
    /* template argument T = GameCore::TechTypes */
    GameCore::TechTypes Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26caa60
    BehaviorTreePriority();
    // XP2 declaration 0x26d14c0
    BehaviorTreePriority(GameCore::TechTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // XP2 declaration 0x26d2220
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes> & other) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<GameCore::UnitTypes> {
public:
    /* template argument T = GameCore::UnitTypes */
    GameCore::UnitTypes Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26ca320
    BehaviorTreePriority();
    // XP2 declaration 0x26d7250
    BehaviorTreePriority(GameCore::UnitTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // No separate body
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes> &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>
namespace GameCore::AI::BehaviorTree {
struct BehaviorTreePriority<unsigned int> {
public:
    /* template argument T = unsigned int */
    unsigned int Item;  // offset 0x0
    int NumTurns;  // offset 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // offset 0x8
    // XP2 declaration 0x26cc360
    BehaviorTreePriority();
    // XP2 declaration 0x26d1750
    BehaviorTreePriority(unsigned int item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // No separate body
    bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int> &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<FixedPointT<8> > {
private:
    /* template argument T = FixedPointT<8> */
public:
    // XP2 declaration 0x26c9100
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cc500
    BlackboardData();
    // XP2 declaration 0x26c60d0
    ~BlackboardData();
    // No separate body
    void Uninitialize(int);
    // XP2 declaration 0x26cc4a0
    int NextUnused() const;
    // XP2 declaration 0x26cc480
    FixedPointT<8> & Data();
    // XP2 declaration 0x26e3e30
    const FixedPointT<8> & Data() const;
    // No separate body
    operator FixedPointT() const;
    // XP2 declaration 0x26cc4b0
    void Reset();
    // XP2 declaration 0x26cfa10
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > & readFrom);
    // XP2 declaration 0x26ce0d0
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > & writeTo);
private:
    FixedPointT<8> m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<GameCore::PlotCoord> {
private:
    /* template argument T = GameCore::PlotCoord */
public:
    // XP2 declaration 0x26c8540
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cb4d0
    BlackboardData();
    // XP2 declaration 0x26c6430
    ~BlackboardData();
    // XP2 declaration 0x26f06a0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cb470
    int NextUnused() const;
    // XP2 declaration 0x26cb440
    GameCore::PlotCoord & Data();
    // XP2 declaration 0x26e3d80
    const GameCore::PlotCoord & Data() const;
    // No separate body
    operator PlotCoord() const;
    // XP2 declaration 0x26cb480
    void Reset();
    // XP2 declaration 0x26cf0f0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> & readFrom);
    // XP2 declaration 0x26cdbd0
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> & writeTo);
private:
    GameCore::PlotCoord m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    // XP2 declaration 0x26c86d0
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cb5b0
    BlackboardData();
    // XP2 declaration 0x26c6390
    ~BlackboardData();
    // No separate body
    void Uninitialize(int);
    // XP2 declaration 0x26cb550
    int NextUnused() const;
    // XP2 declaration 0x26cb520
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data();
    // XP2 declaration 0x26e3db0
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data() const;
    // No separate body
    operator BasicT() const;
    // XP2 declaration 0x26cb560
    void Reset();
    // XP2 declaration 0x26cf2b0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > & readFrom);
    // XP2 declaration 0x26cdd10
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > & writeTo);
private:
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c7e30
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cb270
    BlackboardData();
    // XP2 declaration 0x26c6610
    ~BlackboardData();
    // XP2 declaration 0x26f0840
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cb210
    int NextUnused() const;
    // XP2 declaration 0x26cb1e0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3d10
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26cb220
    void Reset();
    // XP2 declaration 0x26ceaa0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cd810
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c96e0
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cd470
    BlackboardData();
    // XP2 declaration 0x26c5eb0
    ~BlackboardData();
    // XP2 declaration 0x26f0a30
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cd410
    int NextUnused() const;
    // XP2 declaration 0x26cd3e0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3e90
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26cd420
    void Reset();
    // XP2 declaration 0x26cfea0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26ce350
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c9290
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26ccd30
    BlackboardData();
    // XP2 declaration 0x26c5fc0
    ~BlackboardData();
    // XP2 declaration 0x26f0900
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cccd0
    int NextUnused() const;
    // XP2 declaration 0x26ccca0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3e60
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26ccce0
    void Reset();
    // XP2 declaration 0x26cfbd0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26ce210
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c8860
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cbcf0
    BlackboardData();
    // XP2 declaration 0x26c6280
    ~BlackboardData();
    // XP2 declaration 0x26f08a0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cbc90
    int NextUnused() const;
    // XP2 declaration 0x26cbc60
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3de0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26cbca0
    void Reset();
    // XP2 declaration 0x26cf470
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cde50
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c79e0
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cab30
    BlackboardData();
    // XP2 declaration 0x26c6720
    ~BlackboardData();
    // XP2 declaration 0x26f09d0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26caad0
    int NextUnused() const;
    // XP2 declaration 0x26caaa0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3ce0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26caae0
    void Reset();
    // XP2 declaration 0x26ce7d0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cd6d0
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c7590
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26ca3f0
    BlackboardData();
    // XP2 declaration 0x26c6830
    ~BlackboardData();
    // XP2 declaration 0x26f07e0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26ca390
    int NextUnused() const;
    // XP2 declaration 0x26ca360
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3cb0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26ca3a0
    void Reset();
    // XP2 declaration 0x26ce500
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cd590
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c8cb0
    BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cc430
    BlackboardData();
    // XP2 declaration 0x26c6170
    ~BlackboardData();
    // XP2 declaration 0x26f04f0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cc3d0
    int NextUnused() const;
    // XP2 declaration 0x26cc3a0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data();
    // XP2 declaration 0x26e3e10
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // XP2 declaration 0x26cc3e0
    void Reset();
    // XP2 declaration 0x26cf740
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cdf90
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<bool>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<bool> {
private:
    /* template argument T = bool */
public:
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cb400
    BlackboardData();
    // XP2 declaration 0x26c64d0
    ~BlackboardData();
    // XP2 declaration 0x26f01f0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cb3a0
    int NextUnused() const;
    // XP2 declaration 0x26cb380
    bool & Data();
    // XP2 declaration 0x26e3d50
    const bool & Data() const;
    // No separate body
    operator bool() const;
    // XP2 declaration 0x26cb3b0
    void Reset();
    // XP2 declaration 0x26cef30
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<bool> & readFrom);
    // XP2 declaration 0x26cda90
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<bool> & writeTo);
private:
    bool m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const FixedPointT<8> > {
private:
    /* template argument T = const FixedPointT<8> */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0780
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0770
    int NextUnused() const;
    // XP2 declaration 0x26da2d0
    const FixedPointT<8> & Data();
    // No separate body
    const FixedPointT<8> & Data() const;
    // No separate body
    operator FixedPointT() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> > &);
private:
    const FixedPointT<8> m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const GameCore::PlotCoord> {
private:
    /* template argument T = const GameCore::PlotCoord */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f03b0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f03a0
    int NextUnused() const;
    // XP2 declaration 0x26b2390
    const GameCore::PlotCoord & Data();
    // No separate body
    const GameCore::PlotCoord & Data() const;
    // No separate body
    operator PlotCoord() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord> &);
private:
    const GameCore::PlotCoord m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0710
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0700
    int NextUnused() const;
    // XP2 declaration 0x26d4650
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data();
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data() const;
    // No separate body
    operator BasicT() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> > &);
private:
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f02d0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f02c0
    int NextUnused() const;
    // XP2 declaration 0x26d1850
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0490
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0480
    int NextUnused() const;
    // XP2 declaration 0x26d19d0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f05d0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f05c0
    int NextUnused() const;
    // XP2 declaration 0x26ddc30
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0340
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0330
    int NextUnused() const;
    // XP2 declaration 0x26d18d0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0420
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0410
    int NextUnused() const;
    // XP2 declaration 0x26d1950
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0260
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0250
    int NextUnused() const;
    // XP2 declaration 0x26d17d0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0aa0
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0a90
    int NextUnused() const;
    // XP2 declaration 0x26d45d0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    // No separate body
    operator Vector() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const bool>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const bool> {
private:
    /* template argument T = const bool */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0190
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0180
    int NextUnused() const;
    // XP2 declaration 0x26b3810
    const bool & Data();
    // No separate body
    const bool & Data() const;
    // No separate body
    operator const bool() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const bool> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const bool> &);
private:
    const bool m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const int>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const int> {
private:
    /* template argument T = const int */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0560
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0550
    int NextUnused() const;
    // XP2 declaration 0x26b3640
    const int & Data();
    // No separate body
    const int & Data() const;
    // No separate body
    operator const int() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const int> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const int> &);
private:
    const int m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<const unsigned int> {
private:
    /* template argument T = const unsigned int */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0640
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0630
    int NextUnused() const;
    // XP2 declaration 0x26ddca0
    const unsigned int & Data();
    // No separate body
    const unsigned int & Data() const;
    // No separate body
    operator const unsigned int() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<const unsigned int> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<const unsigned int> &);
private:
    const unsigned int m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<int>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<int> {
private:
    /* template argument T = int */
public:
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26cb340
    BlackboardData();
    // XP2 declaration 0x26c6570
    ~BlackboardData();
    // XP2 declaration 0x26f0120
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26cb2e0
    int NextUnused() const;
    // XP2 declaration 0x26cb2c0
    int & Data();
    // XP2 declaration 0x26e3d30
    const int & Data() const;
    // No separate body
    operator int() const;
    // XP2 declaration 0x26cb2f0
    void Reset();
    // XP2 declaration 0x26ced70
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<int> & readFrom);
    // XP2 declaration 0x26cd950
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<int> & writeTo);
private:
    int m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardData<unsigned int>
namespace GameCore::AI::BehaviorTree {
class BlackboardData<unsigned int> {
private:
    /* template argument T = unsigned int */
public:
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardData();
    // No separate body
    ~BlackboardData();
    // XP2 declaration 0x26f0970
    void Uninitialize(int nextUnused);
    // XP2 declaration 0x26f0960
    int NextUnused() const;
    // XP2 declaration 0x26dcbe0
    unsigned int & Data();
    // No separate body
    const unsigned int & Data() const;
    // No separate body
    operator unsigned int() const;
    // No separate body
    void Reset();
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardData<unsigned int> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardData<unsigned int> &);
private:
    unsigned int m_data;  // offset 0x0
    int m_nextUnusedIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<FixedPointT<8> > {
private:
    /* template argument T = FixedPointT<8> */
public:
    // XP2 declaration 0x26c4db0
    ~BlackboardVector();
    // XP2 declaration 0x26e7510
    GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4cd0
    BlackboardVector();
    // XP2 declaration 0x26e3f20
    FixedPointT<8> & operator[](int index);
    // XP2 declaration 0x26e2b40
    const FixedPointT<8> & operator[](int index) const;
    // No separate body
    FixedPointT<8> & at(int);
    // No separate body
    const FixedPointT<8> & at(int) const;
    // No separate body
    size_t size() const;
    // XP2 declaration 0x26c4ef0
    void reserve(size_t num);
    // XP2 declaration 0x26c5040
    void clear();
    // XP2 declaration 0x26c58a0
    FixedPointT<8> & emplace();
    // XP2 declaration 0x26e2ac0
    int emplace(const FixedPointT<8> & val);
    // No separate body
    void free(uint);
    // XP2 declaration 0x26cf8a0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & readFrom);
    // XP2 declaration 0x26cdfd0
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<GameCore::PlotCoord> {
private:
    /* template argument T = GameCore::PlotCoord */
public:
    // XP2 declaration 0x26c4df0
    ~BlackboardVector();
    // XP2 declaration 0x26e7450
    GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4c50
    BlackboardVector();
    // XP2 declaration 0x26e3f60
    GameCore::PlotCoord & operator[](int index);
    // XP2 declaration 0x26e27c0
    const GameCore::PlotCoord & operator[](int index) const;
    // XP2 declaration 0x26d5100
    GameCore::PlotCoord & at(int index);
    // No separate body
    const GameCore::PlotCoord & at(int) const;
    // XP2 declaration 0x26d50f0
    size_t size() const;
    // XP2 declaration 0x26c4eb0
    void reserve(size_t num);
    // XP2 declaration 0x26c4fc0
    void clear();
    // XP2 declaration 0x26c55c0
    GameCore::PlotCoord & emplace();
    // XP2 declaration 0x26e2740
    int emplace(const GameCore::PlotCoord & val);
    // XP2 declaration 0x26f0650
    void free(uint num);
    // XP2 declaration 0x26cef80
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & readFrom);
    // XP2 declaration 0x26cdad0
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    // XP2 declaration 0x26c4de0
    ~BlackboardVector();
    // XP2 declaration 0x26e7480
    GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4c70
    BlackboardVector();
    // XP2 declaration 0x26e3f80
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & operator[](int index);
    // XP2 declaration 0x26e28a0
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & operator[](int index) const;
    // No separate body
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & at(int);
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & at(int) const;
    // No separate body
    size_t size() const;
    // XP2 declaration 0x26c4ec0
    void reserve(size_t num);
    // XP2 declaration 0x26c4fe0
    void clear();
    // XP2 declaration 0x26c5630
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & emplace();
    // XP2 declaration 0x26e2820
    int emplace(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & val);
    // No separate body
    void free(uint);
    // XP2 declaration 0x26cf140
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & readFrom);
    // XP2 declaration 0x26cdc10
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4e20
    ~BlackboardVector();
    // XP2 declaration 0x26e73c0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4bf0
    BlackboardVector();
    // XP2 declaration 0x26e3ee0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2520
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26d7e60
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d7e50
    size_t size() const;
    // XP2 declaration 0x26c4e80
    void reserve(size_t num);
    // XP2 declaration 0x26c4f60
    void clear();
    // XP2 declaration 0x26c5480
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e24a0
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f07f0
    void free(uint num);
    // XP2 declaration 0x26ce930
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cd710
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4d90
    ~BlackboardVector();
    // XP2 declaration 0x26e7570
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4d10
    BlackboardVector();
    // XP2 declaration 0x26e3fe0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2d00
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26dcc40
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26dcc30
    size_t size() const;
    // XP2 declaration 0x26c4f10
    void reserve(size_t num);
    // XP2 declaration 0x26c5080
    void clear();
    // XP2 declaration 0x26c5ab0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e2c80
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f09e0
    void free(uint num);
    // XP2 declaration 0x26cfd30
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26ce250
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4da0
    ~BlackboardVector();
    // XP2 declaration 0x26e7540
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4cf0
    BlackboardVector();
    // XP2 declaration 0x26e3fc0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2c20
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26d5130
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d5120
    size_t size() const;
    // XP2 declaration 0x26c4f00
    void reserve(size_t num);
    // XP2 declaration 0x26c5060
    void clear();
    // XP2 declaration 0x26c59a0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e2ba0
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f08b0
    void free(uint num);
    // XP2 declaration 0x26cfa60
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26ce110
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4dd0
    ~BlackboardVector();
    // XP2 declaration 0x26e74b0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4c90
    BlackboardVector();
    // XP2 declaration 0x26e3fa0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2980
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26dcb70
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26dcb60
    size_t size() const;
    // XP2 declaration 0x26c4ed0
    void reserve(size_t num);
    // XP2 declaration 0x26c5000
    void clear();
    // XP2 declaration 0x26c56f0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e2900
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f0850
    void free(uint num);
    // XP2 declaration 0x26cf300
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cdd50
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4e30
    ~BlackboardVector();
    // XP2 declaration 0x26e7390
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4bd0
    BlackboardVector();
    // XP2 declaration 0x26e3ec0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2440
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26dcc10
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26dcc00
    size_t size() const;
    // XP2 declaration 0x26c4e70
    void reserve(size_t num);
    // XP2 declaration 0x26c4f40
    void clear();
    // XP2 declaration 0x26c5370
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e23c0
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f0980
    void free(uint num);
    // XP2 declaration 0x26ce660
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cd5d0
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4e40
    ~BlackboardVector();
    // XP2 declaration 0x26e7360
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4bb0
    BlackboardVector();
    // XP2 declaration 0x26e3ea0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2360
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26d7e00
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d7df0
    size_t size() const;
    // XP2 declaration 0x26c4e60
    void reserve(size_t num);
    // XP2 declaration 0x26c4f20
    void clear();
    // XP2 declaration 0x26c5260
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e22e0
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f0790
    void free(uint num);
    // XP2 declaration 0x26ce390
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cd490
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26c4dc0
    ~BlackboardVector();
    // XP2 declaration 0x26e74e0
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4cb0
    BlackboardVector();
    // XP2 declaration 0x26e4000
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    // XP2 declaration 0x26e2a60
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    // XP2 declaration 0x26d3320
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d3310
    size_t size() const;
    // XP2 declaration 0x26c4ee0
    void reserve(size_t num);
    // XP2 declaration 0x26c5020
    void clear();
    // XP2 declaration 0x26c5800
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // XP2 declaration 0x26e29e0
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & val);
    // XP2 declaration 0x26f04a0
    void free(uint num);
    // XP2 declaration 0x26cf5d0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    // XP2 declaration 0x26cde90
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<bool>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<bool> {
private:
    /* template argument T = bool */
public:
    // XP2 declaration 0x26c4e00
    ~BlackboardVector();
    // XP2 declaration 0x26e7420
    GameCore::AI::BehaviorTree::BlackboardVector<bool> & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<bool> &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4c30
    BlackboardVector();
    // XP2 declaration 0x26e3f40
    bool & operator[](int index);
    // XP2 declaration 0x26e26e0
    const bool & operator[](int index) const;
    // XP2 declaration 0x26d7e30
    bool & at(int index);
    // No separate body
    const bool & at(int) const;
    // XP2 declaration 0x26d7e20
    size_t size() const;
    // XP2 declaration 0x26c4ea0
    void reserve(size_t num);
    // XP2 declaration 0x26c4fa0
    void clear();
    // XP2 declaration 0x26c5570
    bool & emplace();
    // XP2 declaration 0x26e2660
    int emplace(const bool & val);
    // XP2 declaration 0x26f01a0
    void free(uint num);
    // XP2 declaration 0x26cedc0
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<bool> & readFrom);
    // XP2 declaration 0x26cd990
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<bool> & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const FixedPointT<8> > {
private:
    /* template argument T = const FixedPointT<8> */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const FixedPointT<8> & operator[](int);
    // No separate body
    const FixedPointT<8> & operator[](int) const;
    // XP2 declaration 0x26da290
    const FixedPointT<8> & at(int index);
    // No separate body
    const FixedPointT<8> & at(int) const;
    // XP2 declaration 0x26da280
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const FixedPointT<8> & emplace();
    // No separate body
    int emplace(const FixedPointT<8> &);
    // XP2 declaration 0x26f0720
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const GameCore::PlotCoord> {
private:
    /* template argument T = const GameCore::PlotCoord */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const GameCore::PlotCoord & operator[](int);
    // No separate body
    const GameCore::PlotCoord & operator[](int) const;
    // XP2 declaration 0x26b2340
    const GameCore::PlotCoord & at(int index);
    // No separate body
    const GameCore::PlotCoord & at(int) const;
    // XP2 declaration 0x26b2330
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const GameCore::PlotCoord & emplace();
    // No separate body
    int emplace(const GameCore::PlotCoord &);
    // XP2 declaration 0x26f0350
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & operator[](int);
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & operator[](int) const;
    // XP2 declaration 0x26d4600
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & at(int index);
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & at(int) const;
    // XP2 declaration 0x26d45f0
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & emplace();
    // No separate body
    int emplace(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);
    // XP2 declaration 0x26f06b0
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26d1800
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d17f0
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f0270
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26d1980
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d1970
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f0430
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26ddbe0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26ddbd0
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f0570
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26d1880
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d1870
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f02e0
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26d1900
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d18f0
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f03c0
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26d1780
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d1770
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f0200
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & operator[](int);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & operator[](int) const;
    // XP2 declaration 0x26d4580
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & at(int) const;
    // XP2 declaration 0x26d4570
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & emplace();
    // No separate body
    int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > &);
    // XP2 declaration 0x26f0a40
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const bool>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const bool> {
private:
    /* template argument T = const bool */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const bool & operator[](int);
    // No separate body
    const bool & operator[](int) const;
    // XP2 declaration 0x26b37d0
    const bool & at(int index);
    // No separate body
    const bool & at(int) const;
    // XP2 declaration 0x26b37c0
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const bool & emplace();
    // No separate body
    int emplace(const bool &);
    // XP2 declaration 0x26f0130
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const bool> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const bool> &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const bool>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const int>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const int> {
private:
    /* template argument T = const int */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const int & operator[](int);
    // No separate body
    const int & operator[](int) const;
    // XP2 declaration 0x26b3600
    const int & at(int index);
    // No separate body
    const int & at(int) const;
    // XP2 declaration 0x26b35f0
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const int & emplace();
    // No separate body
    int emplace(const int &);
    // XP2 declaration 0x26f0500
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const int> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const int> &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const int>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<const unsigned int> {
private:
    /* template argument T = const unsigned int */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    const unsigned int & operator[](int);
    // No separate body
    const unsigned int & operator[](int) const;
    // XP2 declaration 0x26ddc60
    const unsigned int & at(int index);
    // No separate body
    const unsigned int & at(int) const;
    // XP2 declaration 0x26ddc50
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    const unsigned int & emplace();
    // No separate body
    int emplace(const unsigned int &);
    // XP2 declaration 0x26f05e0
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<int>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<int> {
private:
    /* template argument T = int */
public:
    // XP2 declaration 0x26c4e10
    ~BlackboardVector();
    // XP2 declaration 0x26e73f0
    GameCore::AI::BehaviorTree::BlackboardVector<int> & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<int> &);
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // XP2 declaration 0x26c4c10
    BlackboardVector();
    // XP2 declaration 0x26e3f00
    int & operator[](int index);
    // XP2 declaration 0x26e2600
    const int & operator[](int index) const;
    // XP2 declaration 0x26d50d0
    int & at(int index);
    // No separate body
    const int & at(int) const;
    // XP2 declaration 0x26d50c0
    size_t size() const;
    // XP2 declaration 0x26c4e90
    void reserve(size_t num);
    // XP2 declaration 0x26c4f80
    void clear();
    // XP2 declaration 0x26c5520
    int & emplace();
    // XP2 declaration 0x26e2580
    int emplace(const int & val);
    // XP2 declaration 0x26f00d0
    void free(uint num);
    // XP2 declaration 0x26cec00
    static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<int> & readFrom);
    // XP2 declaration 0x26cd850
    static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<int> & writeTo);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>
namespace GameCore::AI::BehaviorTree {
class BlackboardVector<unsigned int> {
private:
    /* template argument T = unsigned int */
public:
    static const int FREE_BUT_NO_FOLLOWUP_INDEX = -2;
    static const int AVAILABLE_INDEX = -1;
    // No separate body
    BlackboardVector();
    // No separate body
    unsigned int & operator[](int);
    // No separate body
    const unsigned int & operator[](int) const;
    // XP2 declaration 0x26dcba0
    unsigned int & at(int index);
    // No separate body
    const unsigned int & at(int) const;
    // XP2 declaration 0x26dcb90
    size_t size() const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void clear();
    // No separate body
    unsigned int & emplace();
    // No separate body
    int emplace(const unsigned int &);
    // XP2 declaration 0x26f0910
    void free(uint num);
    // No separate body
    static void Serialize(Serialization::OStream &, const GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> &);
    // No separate body
    static void Deserialize(Serialization::IStream &, GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> &);
private:
    Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int m_firstUnusedIndex;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<FixedPointT<8> >
namespace GameCore::AI::BehaviorTree {
class SharedData<FixedPointT<8> > {
private:
    /* template argument T = FixedPointT<8> */
public:
    // No separate body
    FixedPointT<8> * Get();
    // No separate body
    const FixedPointT<8> * Get() const;
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    void Reinit(GameCore::AI::BehaviorTree::Blackboard &);
    // No separate body
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<FixedPointT<8> > Zero();
private:
    // XP2 declaration 0x26e2b70
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>
namespace GameCore::AI::BehaviorTree {
class SharedData<GameCore::PlotCoord> {
private:
    /* template argument T = GameCore::PlotCoord */
public:
    // XP2 declaration 0x26d4f00
    GameCore::PlotCoord * Get();
    // XP2 declaration 0x26d5080
    const GameCore::PlotCoord * Get() const;
    // XP2 declaration 0x26ef310
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efbc0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee5d0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eece0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee370
    static GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> Zero();
private:
    // XP2 declaration 0x26e27f0
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::BehaviorTree {
class SharedData<String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    // No separate body
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * Get();
    // No separate body
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * Get() const;
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    void Reinit(GameCore::AI::BehaviorTree::Blackboard &);
    // No separate body
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<String::BasicT<String::BasicStringAlloc, ASCII> > Zero();
private:
    // XP2 declaration 0x26e28d0
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d7340
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26dcae0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef400
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efda0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee650
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed60
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee3f0
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e2550
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26dca80
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26f0000
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef4f0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26effb0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee6f0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eee00
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e2d30
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d4f40
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26d5020
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef460
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efe40
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee690
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeda0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee3c0
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e2c50
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26dc9c0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26dcb20
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef430
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efdf0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee670
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed80
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e29b0
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26dca40
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26eff70
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef4c0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26eff20
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee6d0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eede0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e2470
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d7180
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26d72e0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef3d0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efd50
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee630
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed40
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e2390
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d16c0
    Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26db290
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef250
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efa00
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee550
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec60
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // XP2 declaration 0x26e2a90
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<bool>
namespace GameCore::AI::BehaviorTree {
class SharedData<bool> {
private:
    /* template argument T = bool */
public:
    // XP2 declaration 0x26d71c0
    bool * Get();
    // XP2 declaration 0x26ef720
    const bool * Get() const;
    // XP2 declaration 0x26ef0d0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef6d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee470
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb80
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<bool> Zero();
private:
    // XP2 declaration 0x26e2710
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<bool> * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<bool> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> >
namespace GameCore::AI::BehaviorTree {
class SharedData<const FixedPointT<8> > {
private:
    /* template argument T = const FixedPointT<8> */
public:
    // XP2 declaration 0x26da230
    const FixedPointT<8> * Get();
    // XP2 declaration 0x26efcb0
    const FixedPointT<8> * Get() const;
    // XP2 declaration 0x26ef370
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efc60
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee610
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed20
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>
namespace GameCore::AI::BehaviorTree {
class SharedData<const GameCore::PlotCoord> {
private:
    /* template argument T = const GameCore::PlotCoord */
public:
    // XP2 declaration 0x26b2270
    const GameCore::PlotCoord * Get();
    // XP2 declaration 0x26b22b0
    const GameCore::PlotCoord * Get() const;
    // XP2 declaration 0x26ef190
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef890
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee4f0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec00
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee2b0
    static GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore::AI::BehaviorTree {
class SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    // XP2 declaration 0x26d4450
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * Get();
    // XP2 declaration 0x26d7680
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * Get() const;
    // XP2 declaration 0x26ef340
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efc10
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee5f0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed00
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee120
    static GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d12b0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26d4fe0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef130
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef7f0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee4b0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eebc0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d1370
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26ef9c0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef220
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef970
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee530
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec40
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26dda40
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26efaf0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef2b0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efaa0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee590
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeca0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d12f0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26deb80
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef160
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef840
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee4d0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eebe0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d1330
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26ef930
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef1c0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef8e0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee510
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec20
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d1270
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26ef7b0
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef100
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef760
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee490
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeba0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >
namespace GameCore::AI::BehaviorTree {
class SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > {
private:
    /* template argument T = const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > */
public:
    // XP2 declaration 0x26d4410
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get();
    // XP2 declaration 0x26f0090
    const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    // XP2 declaration 0x26ef520
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26f0040
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee710
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eee20
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const bool>
namespace GameCore::AI::BehaviorTree {
class SharedData<const bool> {
private:
    /* template argument T = const bool */
public:
    // XP2 declaration 0x26b3420
    const bool * Get();
    // XP2 declaration 0x26b35a0
    const bool * Get() const;
    // XP2 declaration 0x26ef1f0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef680
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee450
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb60
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26eded0
    static GameCore::AI::BehaviorTree::SharedData<const bool> Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const bool> *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const bool> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const int>
namespace GameCore::AI::BehaviorTree {
class SharedData<const int> {
private:
    /* template argument T = const int */
public:
    // XP2 declaration 0x26b33e0
    const int * Get();
    // XP2 declaration 0x26b3190
    const int * Get() const;
    // XP2 declaration 0x26ef280
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efa50
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee570
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec80
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee150
    static GameCore::AI::BehaviorTree::SharedData<const int> Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const int> *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const int> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<const unsigned int>
namespace GameCore::AI::BehaviorTree {
class SharedData<const unsigned int> {
private:
    /* template argument T = const unsigned int */
public:
    // XP2 declaration 0x26dda80
    const unsigned int * Get();
    // XP2 declaration 0x26efb80
    const unsigned int * Get() const;
    // XP2 declaration 0x26ef2e0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efb30
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee5b0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eecc0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<const unsigned int> Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<int>
namespace GameCore::AI::BehaviorTree {
class SharedData<int> {
private:
    /* template argument T = int */
public:
    // XP2 declaration 0x26d4ea0
    int * Get();
    // XP2 declaration 0x26d75e0
    const int * Get() const;
    // XP2 declaration 0x26ef0a0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef630
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee430
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb40
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // XP2 declaration 0x26ee420
    static GameCore::AI::BehaviorTree::SharedData<int> Zero();
private:
    // XP2 declaration 0x26e2630
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<int> * vec, int dataType, uint index);
    GameCore::AI::BehaviorTree::BlackboardVector<int> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<unsigned int>
namespace GameCore::AI::BehaviorTree {
class SharedData<unsigned int> {
private:
    /* template argument T = unsigned int */
public:
    // XP2 declaration 0x26dca00
    unsigned int * Get();
    // XP2 declaration 0x26efee0
    const unsigned int * Get() const;
    // XP2 declaration 0x26ef490
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efe90
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ee6b0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eedc0
    void Release();
    // No separate body
    int DataType() const;
    // No separate body
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<unsigned int> Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SharedData<void *>
namespace GameCore::AI::BehaviorTree {
class SharedData<void *> {
private:
    /* template argument T = void * */
public:
    // No separate body
    void ** Get();
    // No separate body
    void *const * Get() const;
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    void Reinit(GameCore::AI::BehaviorTree::Blackboard &);
    // No separate body
    void Release();
    // XP2 declaration 0x26eeb20
    int DataType() const;
    // XP2 declaration 0x26eeb30
    uint Index() const;
    // No separate body
    static GameCore::AI::BehaviorTree::SharedData<void *> Zero();
private:
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<void *> *, int, uint);
    GameCore::AI::BehaviorTree::BlackboardVector<void *> * m_storage;  // offset 0x0
    int m_dataType;  // offset 0x8
    uint m_index;  // offset 0xc
};
}
#endif // XP2 scaffold
