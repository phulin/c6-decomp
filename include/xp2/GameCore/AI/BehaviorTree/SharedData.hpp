#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

template<> class SharedData<xp2::Type<"FixedPointT<8>">> {
    // XP2 declaration 0x26e2b70
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >"> * vec, int dataType, unsigned int index);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x26d4f00
    GameCore::PlotCoord * Get();
    // XP2 declaration 0x26d5080
    const GameCore::PlotCoord * Get() const;
private:
    // XP2 declaration 0x26e27f0
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee370
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>"> Zero();
    // XP2 declaration 0x26ee5d0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eece0
    void Release();
    // XP2 declaration 0x26ef310
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efbc0
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> {
    // XP2 declaration 0x26e28d0
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> * vec, int dataType, unsigned int index);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d7340
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26dcae0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    // XP2 declaration 0x26e2550
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee3f0
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> Zero();
    // XP2 declaration 0x26ee650
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed60
    void Release();
    // XP2 declaration 0x26ef400
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efda0
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26dca80
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
private:
    // XP2 declaration 0x26e2d30
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee6f0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eee00
    void Release();
    // XP2 declaration 0x26ef4f0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26effb0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26f0000
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d4f40
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26d5020
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    // XP2 declaration 0x26e2c50
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee3c0
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> Zero();
    // XP2 declaration 0x26ee690
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeda0
    void Release();
    // XP2 declaration 0x26ef460
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efe40
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26dc9c0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26dcb20
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    // XP2 declaration 0x26e29b0
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee670
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed80
    void Release();
    // XP2 declaration 0x26ef430
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efdf0
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26dca40
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
private:
    // XP2 declaration 0x26e2470
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee6d0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eede0
    void Release();
    // XP2 declaration 0x26ef4c0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26eff20
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26eff70
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d7180
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26d72e0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    // XP2 declaration 0x26e2390
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee630
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed40
    void Release();
    // XP2 declaration 0x26ef3d0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efd50
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d16c0
    // DWARF: Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get();
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26db290
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    // XP2 declaration 0x26e2a90
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee550
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec60
    void Release();
    // XP2 declaration 0x26ef250
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efa00
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x26d71c0
    bool * Get();
private:
    // XP2 declaration 0x26e2710
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<bool> * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<bool>"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee470
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb80
    void Release();
    // XP2 declaration 0x26ef0d0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef6d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ef720
    const bool * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<bool>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const FixedPointT<8>">> {
public:
    // XP2 declaration 0x26da230
    // DWARF: const FixedPointT<8> * Get();
    const xp2::Type<"FixedPointT<8>"> * Get();
    // XP2 declaration 0x26ee610
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed20
    void Release();
    // XP2 declaration 0x26ef370
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efc60
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26efcb0
    // DWARF: const FixedPointT<8> * Get() const;
    const xp2::Type<"FixedPointT<8>"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const GameCore::PlotCoord">> {
public:
    // XP2 declaration 0x26b2270
    const GameCore::PlotCoord * Get();
    // XP2 declaration 0x26b22b0
    const GameCore::PlotCoord * Get() const;
    // XP2 declaration 0x26ee2b0
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord>"> Zero();
    // XP2 declaration 0x26ee4f0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec00
    void Release();
    // XP2 declaration 0x26ef190
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef890
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x26d4450
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * Get();
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> * Get();
    // XP2 declaration 0x26d7680
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * Get() const;
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> * Get() const;
    // XP2 declaration 0x26ee120
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> >"> Zero();
    // XP2 declaration 0x26ee5f0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eed00
    void Release();
    // XP2 declaration 0x26ef340
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efc10
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d12b0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26d4fe0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
    // XP2 declaration 0x26ee4b0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eebc0
    void Release();
    // XP2 declaration 0x26ef130
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef7f0
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1370
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26ee530
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec40
    void Release();
    // XP2 declaration 0x26ef220
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef970
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ef9c0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26dda40
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26ee590
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeca0
    void Release();
    // XP2 declaration 0x26ef2b0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efaa0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26efaf0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d12f0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26deb80
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
    // XP2 declaration 0x26ee4d0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eebe0
    void Release();
    // XP2 declaration 0x26ef160
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef840
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1330
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26ee510
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec20
    void Release();
    // XP2 declaration 0x26ef1c0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef8e0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ef930
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d1270
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26ee490
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeba0
    void Release();
    // XP2 declaration 0x26ef100
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef760
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26ef7b0
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">> {
public:
    // XP2 declaration 0x26d4410
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get();
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * Get();
    // XP2 declaration 0x26ee710
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eee20
    void Release();
    // XP2 declaration 0x26ef520
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26f0040
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26f0090
    // DWARF: const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * Get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const bool">> {
public:
    // XP2 declaration 0x26b3420
    const bool * Get();
    // XP2 declaration 0x26b35a0
    const bool * Get() const;
    // XP2 declaration 0x26eded0
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<const bool> Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const bool>"> Zero();
    // XP2 declaration 0x26ee450
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb60
    void Release();
    // XP2 declaration 0x26ef1f0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef680
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const bool>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const int">> {
public:
    // XP2 declaration 0x26b3190
    const int * Get() const;
    // XP2 declaration 0x26b33e0
    const int * Get();
    // XP2 declaration 0x26ee150
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<const int> Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<const int>"> Zero();
    // XP2 declaration 0x26ee570
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eec80
    void Release();
    // XP2 declaration 0x26ef280
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efa50
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const int>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"const unsigned int">> {
public:
    // XP2 declaration 0x26dda80
    const unsigned int * Get();
    // XP2 declaration 0x26ee5b0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eecc0
    void Release();
    // XP2 declaration 0x26ef2e0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efb30
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26efb80
    const unsigned int * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"int">> {
public:
    // XP2 declaration 0x26d4ea0
    int * Get();
    // XP2 declaration 0x26d75e0
    const int * Get() const;
private:
    // XP2 declaration 0x26e2630
    // DWARF: void Initialize(GameCore::AI::BehaviorTree::BlackboardVector<int> * vec, int dataType, uint index);
    void Initialize(xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<int>"> * vec, int dataType, unsigned int index);
public:
    // XP2 declaration 0x26ee420
    // DWARF: static GameCore::AI::BehaviorTree::SharedData<int> Zero();
    static xp2::Type<"GameCore::AI::BehaviorTree::SharedData<int>"> Zero();
    // XP2 declaration 0x26ee430
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eeb40
    void Release();
    // XP2 declaration 0x26ef0a0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26ef630
    void Write(Serialization::OStream & stream) const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<int>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"unsigned int">> {
public:
    // XP2 declaration 0x26dca00
    unsigned int * Get();
    // XP2 declaration 0x26ee6b0
    void Reinit(GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26eedc0
    void Release();
    // XP2 declaration 0x26ef490
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26efe90
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26efee0
    const unsigned int * Get() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

template<> class SharedData<xp2::Type<"void *">> {
public:
    // XP2 declaration 0x26eeb20
    int DataType() const;
    // XP2 declaration 0x26eeb30
    unsigned int Index() const;
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<void *>"> * m_storage;  // 0x0
    int m_dataType;  // 0x8
    unsigned int m_index;  // 0xc
};

} // namespace xp2::GameCore::AI::BehaviorTree
