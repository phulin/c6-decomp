#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

template<> class BlackboardData<xp2::Type<"FixedPointT<8>">> {
public:
    // XP2 declaration 0x26c60d0
    ~BlackboardData();
    // XP2 declaration 0x26c9100
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > &);
    BlackboardData(const BlackboardData<xp2::Type<"FixedPointT<8>">> &);
    // XP2 declaration 0x26cc480
    // DWARF: FixedPointT<8> & Data();
    xp2::Type<"FixedPointT<8>"> & Data();
    // XP2 declaration 0x26cc4a0
    int NextUnused() const;
    // XP2 declaration 0x26cc4b0
    void Reset();
    // XP2 declaration 0x26cc500
    BlackboardData();
    // XP2 declaration 0x26ce0d0
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"FixedPointT<8>">> & writeTo);
    // XP2 declaration 0x26cfa10
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"FixedPointT<8>">> & readFrom);
    // XP2 declaration 0x26e3e30
    // DWARF: const FixedPointT<8> & Data() const;
    const xp2::Type<"FixedPointT<8>"> & Data() const;
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"FixedPointT<8>"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x26c6430
    ~BlackboardData();
    // XP2 declaration 0x26c8540
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> &);
    BlackboardData(const BlackboardData<xp2::Type<"GameCore::PlotCoord">> &);
    // XP2 declaration 0x26cb440
    GameCore::PlotCoord & Data();
    // XP2 declaration 0x26cb470
    int NextUnused() const;
    // XP2 declaration 0x26cb480
    void Reset();
    // XP2 declaration 0x26cb4d0
    BlackboardData();
    // XP2 declaration 0x26cdbd0
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"GameCore::PlotCoord">> & writeTo);
    // XP2 declaration 0x26cf0f0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord> & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"GameCore::PlotCoord">> & readFrom);
    // XP2 declaration 0x26e3d80
    const GameCore::PlotCoord & Data() const;
    // XP2 declaration 0x26f06a0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    GameCore::PlotCoord m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x8
};

template<> class BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x26c6390
    ~BlackboardData();
    // XP2 declaration 0x26c86d0
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > &);
    BlackboardData(const BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> &);
    // XP2 declaration 0x26cb520
    // DWARF: String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data();
    xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & Data();
    // XP2 declaration 0x26cb550
    int NextUnused() const;
    // XP2 declaration 0x26cb560
    void Reset();
    // XP2 declaration 0x26cb5b0
    BlackboardData();
    // XP2 declaration 0x26cdd10
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & writeTo);
    // XP2 declaration 0x26cf2b0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & readFrom);
    // XP2 declaration 0x26e3db0
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data() const;
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & Data() const;
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x8
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c6610
    ~BlackboardData();
    // XP2 declaration 0x26c7e30
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26cb1e0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26cb210
    int NextUnused() const;
    // XP2 declaration 0x26cb220
    void Reset();
    // XP2 declaration 0x26cb270
    BlackboardData();
    // XP2 declaration 0x26cd810
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26ceaa0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3d10
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f0840
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c5eb0
    ~BlackboardData();
    // XP2 declaration 0x26c96e0
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26cd3e0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26cd410
    int NextUnused() const;
    // XP2 declaration 0x26cd420
    void Reset();
    // XP2 declaration 0x26cd470
    BlackboardData();
    // XP2 declaration 0x26ce350
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cfea0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3e90
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f0a30
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c5fc0
    ~BlackboardData();
    // XP2 declaration 0x26c9290
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26ccca0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26cccd0
    int NextUnused() const;
    // XP2 declaration 0x26ccce0
    void Reset();
    // XP2 declaration 0x26ccd30
    BlackboardData();
    // XP2 declaration 0x26ce210
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cfbd0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3e60
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f0900
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c6280
    ~BlackboardData();
    // XP2 declaration 0x26c8860
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26cbc60
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26cbc90
    int NextUnused() const;
    // XP2 declaration 0x26cbca0
    void Reset();
    // XP2 declaration 0x26cbcf0
    BlackboardData();
    // XP2 declaration 0x26cde50
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cf470
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3de0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f08a0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c6720
    ~BlackboardData();
    // XP2 declaration 0x26c79e0
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26caaa0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26caad0
    int NextUnused() const;
    // XP2 declaration 0x26caae0
    void Reset();
    // XP2 declaration 0x26cab30
    BlackboardData();
    // XP2 declaration 0x26cd6d0
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26ce7d0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3ce0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f09d0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c6830
    ~BlackboardData();
    // XP2 declaration 0x26c7590
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26ca360
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26ca390
    int NextUnused() const;
    // XP2 declaration 0x26ca3a0
    void Reset();
    // XP2 declaration 0x26ca3f0
    BlackboardData();
    // XP2 declaration 0x26cd590
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26ce500
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3cb0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f07e0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c6170
    ~BlackboardData();
    // XP2 declaration 0x26c8cb0
    // DWARF: BlackboardData(const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardData(const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26cc3a0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26cc3d0
    int NextUnused() const;
    // XP2 declaration 0x26cc3e0
    void Reset();
    // XP2 declaration 0x26cc430
    BlackboardData();
    // XP2 declaration 0x26cdf90
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cf740
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26e3e10
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & Data() const;
    // XP2 declaration 0x26f04f0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x26c64d0
    ~BlackboardData();
    // XP2 declaration 0x26cb380
    bool & Data();
    // XP2 declaration 0x26cb3a0
    int NextUnused() const;
    // XP2 declaration 0x26cb3b0
    void Reset();
    // XP2 declaration 0x26cb400
    BlackboardData();
    // XP2 declaration 0x26cda90
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<bool> & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"bool">> & writeTo);
    // XP2 declaration 0x26cef30
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<bool> & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"bool">> & readFrom);
    // XP2 declaration 0x26e3d50
    const bool & Data() const;
    // XP2 declaration 0x26f01f0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    bool m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"const FixedPointT<8>">> {
public:
    // XP2 declaration 0x26da2d0
    // DWARF: const FixedPointT<8> & Data();
    const xp2::Type<"FixedPointT<8>"> & Data();
    // XP2 declaration 0x26f0770
    int NextUnused() const;
    // XP2 declaration 0x26f0780
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const FixedPointT<8>"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"const GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x26b2390
    const GameCore::PlotCoord & Data();
    // XP2 declaration 0x26f03a0
    int NextUnused() const;
    // XP2 declaration 0x26f03b0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const GameCore::PlotCoord"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x8
};

template<> class BlackboardData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x26d4650
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Data();
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & Data();
    // XP2 declaration 0x26f0700
    int NextUnused() const;
    // XP2 declaration 0x26f0710
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x8
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1850
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f02c0
    int NextUnused() const;
    // XP2 declaration 0x26f02d0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d19d0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f0480
    int NextUnused() const;
    // XP2 declaration 0x26f0490
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26ddc30
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f05c0
    int NextUnused() const;
    // XP2 declaration 0x26f05d0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d18d0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f0330
    int NextUnused() const;
    // XP2 declaration 0x26f0340
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1950
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f0410
    int NextUnused() const;
    // XP2 declaration 0x26f0420
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d17d0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f0250
    int NextUnused() const;
    // XP2 declaration 0x26f0260
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d45d0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & Data();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & Data();
    // XP2 declaration 0x26f0a90
    int NextUnused() const;
    // XP2 declaration 0x26f0aa0
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x18
};

template<> class BlackboardData<xp2::Type<"const bool">> {
public:
    // XP2 declaration 0x26b3810
    const bool & Data();
    // XP2 declaration 0x26f0180
    int NextUnused() const;
    // XP2 declaration 0x26f0190
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const bool"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"const int">> {
public:
    // XP2 declaration 0x26b3640
    const int & Data();
    // XP2 declaration 0x26f0550
    int NextUnused() const;
    // XP2 declaration 0x26f0560
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const int"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"const unsigned int">> {
public:
    // XP2 declaration 0x26ddca0
    const unsigned int & Data();
    // XP2 declaration 0x26f0630
    int NextUnused() const;
    // XP2 declaration 0x26f0640
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"const unsigned int"> m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"int">> {
public:
    // XP2 declaration 0x26c6570
    ~BlackboardData();
    // XP2 declaration 0x26cb2c0
    int & Data();
    // XP2 declaration 0x26cb2e0
    int NextUnused() const;
    // XP2 declaration 0x26cb2f0
    void Reset();
    // XP2 declaration 0x26cb340
    BlackboardData();
    // XP2 declaration 0x26cd950
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardData<int> & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardData<xp2::Type<"int">> & writeTo);
    // XP2 declaration 0x26ced70
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardData<int> & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardData<xp2::Type<"int">> & readFrom);
    // XP2 declaration 0x26e3d30
    const int & Data() const;
    // XP2 declaration 0x26f0120
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    int m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

template<> class BlackboardData<xp2::Type<"unsigned int">> {
public:
    // XP2 declaration 0x26dcbe0
    unsigned int & Data();
    // XP2 declaration 0x26f0960
    int NextUnused() const;
    // XP2 declaration 0x26f0970
    void Uninitialize(int nextUnused);
private:
    xp2::Type<"const int"> AVAILABLE_INDEX;
    unsigned int m_data;  // 0x0
    int m_nextUnusedIndex;  // 0x4
};

} // namespace xp2::GameCore::AI::BehaviorTree
