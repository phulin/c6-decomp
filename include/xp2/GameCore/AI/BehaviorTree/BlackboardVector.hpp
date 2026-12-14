#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

template<> class BlackboardVector<xp2::Type<"FixedPointT<8>">> {
public:
    // XP2 declaration 0x26c4cd0
    BlackboardVector();
    // XP2 declaration 0x26c4db0
    ~BlackboardVector();
    // XP2 declaration 0x26c4ef0
    void reserve(size_t num);
    // XP2 declaration 0x26c5040
    void clear();
    // XP2 declaration 0x26c58a0
    // DWARF: FixedPointT<8> & emplace();
    xp2::Type<"FixedPointT<8>"> & emplace();
    // XP2 declaration 0x26cdfd0
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"FixedPointT<8>">> & writeTo);
    // XP2 declaration 0x26cf8a0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"FixedPointT<8>">> & readFrom);
    // XP2 declaration 0x26e2ac0
    // DWARF: int emplace(const FixedPointT<8> & val);
    int emplace(const xp2::Type<"FixedPointT<8>"> & val);
    // XP2 declaration 0x26e2b40
    // DWARF: const FixedPointT<8> & operator[](int index) const;
    const xp2::Type<"FixedPointT<8>"> & operator[](int index) const;
    // XP2 declaration 0x26e3f20
    // DWARF: FixedPointT<8> & operator[](int index);
    xp2::Type<"FixedPointT<8>"> & operator[](int index);
    // XP2 declaration 0x26e7510
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > &);
    BlackboardVector<xp2::Type<"FixedPointT<8>">> & operator=(const BlackboardVector<xp2::Type<"FixedPointT<8>">> &);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<FixedPointT<8> >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x26c4c50
    BlackboardVector();
    // XP2 declaration 0x26c4df0
    ~BlackboardVector();
    // XP2 declaration 0x26c4eb0
    void reserve(size_t num);
    // XP2 declaration 0x26c4fc0
    void clear();
    // XP2 declaration 0x26c55c0
    GameCore::PlotCoord & emplace();
    // XP2 declaration 0x26cdad0
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"GameCore::PlotCoord">> & writeTo);
    // XP2 declaration 0x26cef80
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"GameCore::PlotCoord">> & readFrom);
    // XP2 declaration 0x26d50f0
    size_t size() const;
    // XP2 declaration 0x26d5100
    GameCore::PlotCoord & at(int index);
    // XP2 declaration 0x26e2740
    int emplace(const GameCore::PlotCoord & val);
    // XP2 declaration 0x26e27c0
    const GameCore::PlotCoord & operator[](int index) const;
    // XP2 declaration 0x26e3f60
    GameCore::PlotCoord & operator[](int index);
    // XP2 declaration 0x26e7450
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> &);
    BlackboardVector<xp2::Type<"GameCore::PlotCoord">> & operator=(const BlackboardVector<xp2::Type<"GameCore::PlotCoord">> &);
    // XP2 declaration 0x26f0650
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<GameCore::PlotCoord>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x26c4c70
    BlackboardVector();
    // XP2 declaration 0x26c4de0
    ~BlackboardVector();
    // XP2 declaration 0x26c4ec0
    void reserve(size_t num);
    // XP2 declaration 0x26c4fe0
    void clear();
    // XP2 declaration 0x26c5630
    // DWARF: String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & emplace();
    xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & emplace();
    // XP2 declaration 0x26cdc10
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & writeTo);
    // XP2 declaration 0x26cf140
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & readFrom);
    // XP2 declaration 0x26e2820
    // DWARF: int emplace(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & val);
    int emplace(const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & val);
    // XP2 declaration 0x26e28a0
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & operator[](int index) const;
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & operator[](int index) const;
    // XP2 declaration 0x26e3f80
    // DWARF: String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & operator[](int index);
    xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & operator[](int index);
    // XP2 declaration 0x26e7480
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > &);
    BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & operator=(const BlackboardVector<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> &);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4bf0
    BlackboardVector();
    // XP2 declaration 0x26c4e20
    ~BlackboardVector();
    // XP2 declaration 0x26c4e80
    void reserve(size_t num);
    // XP2 declaration 0x26c4f60
    void clear();
    // XP2 declaration 0x26c5480
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26cd710
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26ce930
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26d7e50
    size_t size() const;
    // XP2 declaration 0x26d7e60
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e24a0
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2520
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e3ee0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e73c0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f07f0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4d10
    BlackboardVector();
    // XP2 declaration 0x26c4d90
    ~BlackboardVector();
    // XP2 declaration 0x26c4f10
    void reserve(size_t num);
    // XP2 declaration 0x26c5080
    void clear();
    // XP2 declaration 0x26c5ab0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26ce250
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cfd30
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26dcc30
    size_t size() const;
    // XP2 declaration 0x26dcc40
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e2c80
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2d00
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e3fe0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e7570
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f09e0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4cf0
    BlackboardVector();
    // XP2 declaration 0x26c4da0
    ~BlackboardVector();
    // XP2 declaration 0x26c4f00
    void reserve(size_t num);
    // XP2 declaration 0x26c5060
    void clear();
    // XP2 declaration 0x26c59a0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26ce110
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cfa60
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26d5120
    size_t size() const;
    // XP2 declaration 0x26d5130
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e2ba0
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2c20
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e3fc0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e7540
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f08b0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4c90
    BlackboardVector();
    // XP2 declaration 0x26c4dd0
    ~BlackboardVector();
    // XP2 declaration 0x26c4ed0
    void reserve(size_t num);
    // XP2 declaration 0x26c5000
    void clear();
    // XP2 declaration 0x26c56f0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26cdd50
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cf300
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26dcb60
    size_t size() const;
    // XP2 declaration 0x26dcb70
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e2900
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2980
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e3fa0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e74b0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f0850
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4bd0
    BlackboardVector();
    // XP2 declaration 0x26c4e30
    ~BlackboardVector();
    // XP2 declaration 0x26c4e70
    void reserve(size_t num);
    // XP2 declaration 0x26c4f40
    void clear();
    // XP2 declaration 0x26c5370
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26cd5d0
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26ce660
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26dcc00
    size_t size() const;
    // XP2 declaration 0x26dcc10
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e23c0
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2440
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e3ec0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e7390
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f0980
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4bb0
    BlackboardVector();
    // XP2 declaration 0x26c4e40
    ~BlackboardVector();
    // XP2 declaration 0x26c4e60
    void reserve(size_t num);
    // XP2 declaration 0x26c4f20
    void clear();
    // XP2 declaration 0x26c5260
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26cd490
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26ce390
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26d7df0
    size_t size() const;
    // XP2 declaration 0x26d7e00
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e22e0
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2360
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e3ea0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e7360
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f0790
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26c4cb0
    BlackboardVector();
    // XP2 declaration 0x26c4dc0
    ~BlackboardVector();
    // XP2 declaration 0x26c4ee0
    void reserve(size_t num);
    // XP2 declaration 0x26c5020
    void clear();
    // XP2 declaration 0x26c5800
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & emplace();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & emplace();
    // XP2 declaration 0x26cde90
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & writeTo);
    // XP2 declaration 0x26cf5d0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & readFrom);
    // XP2 declaration 0x26d3310
    size_t size() const;
    // XP2 declaration 0x26d3320
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26e29e0
    // DWARF: int emplace(const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & val);
    int emplace(const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & val);
    // XP2 declaration 0x26e2a60
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & operator[](int index) const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index) const;
    // XP2 declaration 0x26e4000
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & operator[](int index);
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & operator[](int index);
    // XP2 declaration 0x26e74e0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > &);
    BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> & operator=(const BlackboardVector<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> &);
    // XP2 declaration 0x26f04a0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x26c4c30
    BlackboardVector();
    // XP2 declaration 0x26c4e00
    ~BlackboardVector();
    // XP2 declaration 0x26c4ea0
    void reserve(size_t num);
    // XP2 declaration 0x26c4fa0
    void clear();
    // XP2 declaration 0x26c5570
    bool & emplace();
    // XP2 declaration 0x26cd990
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<bool> & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"bool">> & writeTo);
    // XP2 declaration 0x26cedc0
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<bool> & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"bool">> & readFrom);
    // XP2 declaration 0x26d7e20
    size_t size() const;
    // XP2 declaration 0x26d7e30
    bool & at(int index);
    // XP2 declaration 0x26e2660
    int emplace(const bool & val);
    // XP2 declaration 0x26e26e0
    const bool & operator[](int index) const;
    // XP2 declaration 0x26e3f40
    bool & operator[](int index);
    // XP2 declaration 0x26e7420
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<bool> & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<bool> &);
    BlackboardVector<xp2::Type<"bool">> & operator=(const BlackboardVector<xp2::Type<"bool">> &);
    // XP2 declaration 0x26f01a0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<bool>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const FixedPointT<8>">> {
public:
    // XP2 declaration 0x26da280
    size_t size() const;
    // XP2 declaration 0x26da290
    // DWARF: const FixedPointT<8> & at(int index);
    const xp2::Type<"FixedPointT<8>"> & at(int index);
    // XP2 declaration 0x26f0720
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const FixedPointT<8> >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x26b2330
    size_t size() const;
    // XP2 declaration 0x26b2340
    const GameCore::PlotCoord & at(int index);
    // XP2 declaration 0x26f0350
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const GameCore::PlotCoord>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x26d45f0
    size_t size() const;
    // XP2 declaration 0x26d4600
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & at(int index);
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & at(int index);
    // XP2 declaration 0x26f06b0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d17f0
    size_t size() const;
    // XP2 declaration 0x26d1800
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f0270
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1970
    size_t size() const;
    // XP2 declaration 0x26d1980
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f0430
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26ddbd0
    size_t size() const;
    // XP2 declaration 0x26ddbe0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f0570
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1870
    size_t size() const;
    // XP2 declaration 0x26d1880
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f02e0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d18f0
    size_t size() const;
    // XP2 declaration 0x26d1900
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f03c0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1770
    size_t size() const;
    // XP2 declaration 0x26d1780
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f0200
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d4570
    size_t size() const;
    // XP2 declaration 0x26d4580
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > & at(int index);
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> & at(int index);
    // XP2 declaration 0x26f0a40
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const bool">> {
public:
    // XP2 declaration 0x26b37c0
    size_t size() const;
    // XP2 declaration 0x26b37d0
    const bool & at(int index);
    // XP2 declaration 0x26f0130
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const bool>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const int">> {
public:
    // XP2 declaration 0x26b35f0
    size_t size() const;
    // XP2 declaration 0x26b3600
    const int & at(int index);
    // XP2 declaration 0x26f0500
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const int>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"const unsigned int">> {
public:
    // XP2 declaration 0x26ddc50
    size_t size() const;
    // XP2 declaration 0x26ddc60
    const unsigned int & at(int index);
    // XP2 declaration 0x26f05e0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<const unsigned int>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"int">> {
public:
    // XP2 declaration 0x26c4c10
    BlackboardVector();
    // XP2 declaration 0x26c4e10
    ~BlackboardVector();
    // XP2 declaration 0x26c4e90
    void reserve(size_t num);
    // XP2 declaration 0x26c4f80
    void clear();
    // XP2 declaration 0x26c5520
    int & emplace();
    // XP2 declaration 0x26cd850
    // DWARF: static void Deserialize(Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BlackboardVector<int> & writeTo);
    static void Deserialize(Serialization::IStream & loadFrom, BlackboardVector<xp2::Type<"int">> & writeTo);
    // XP2 declaration 0x26cec00
    // DWARF: static void Serialize(Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BlackboardVector<int> & readFrom);
    static void Serialize(Serialization::OStream & saveTo, const BlackboardVector<xp2::Type<"int">> & readFrom);
    // XP2 declaration 0x26d50c0
    size_t size() const;
    // XP2 declaration 0x26d50d0
    int & at(int index);
    // XP2 declaration 0x26e2580
    int emplace(const int & val);
    // XP2 declaration 0x26e2600
    const int & operator[](int index) const;
    // XP2 declaration 0x26e3f00
    int & operator[](int index);
    // XP2 declaration 0x26e73f0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<int> & operator=(const GameCore::AI::BehaviorTree::BlackboardVector<int> &);
    BlackboardVector<xp2::Type<"int">> & operator=(const BlackboardVector<xp2::Type<"int">> &);
    // XP2 declaration 0x26f00d0
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<int>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

template<> class BlackboardVector<xp2::Type<"unsigned int">> {
public:
    // XP2 declaration 0x26dcb90
    size_t size() const;
    // XP2 declaration 0x26dcba0
    unsigned int & at(int index);
    // XP2 declaration 0x26f0910
    void free(unsigned int num);
private:
    xp2::Type<"const int"> FREE_BUT_NO_FOLLOWUP_INDEX;
    xp2::Type<"const int"> AVAILABLE_INDEX;
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BlackboardData<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int m_firstUnusedIndex;  // 0x18
};

} // namespace xp2::GameCore::AI::BehaviorTree
