#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class Blackboard {
public:
    class JobHolder;
private:
    // XP2 declaration 0x26c38f0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26c3a00
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x26c4270
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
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
    // XP2 declaration 0x26e22c0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e22d0
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e23a0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e23b0
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e2480
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e2490
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e2560
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<int> * GetList<int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<int>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"int">);
    // XP2 declaration 0x26e2570
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<int> * GetList<int>(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<int>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"int">) const;
    // XP2 declaration 0x26e2640
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<bool> * GetList<bool>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<bool>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"bool">);
    // XP2 declaration 0x26e2650
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<bool> * GetList<bool>(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<bool>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"bool">) const;
    // XP2 declaration 0x26e2720
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"GameCore::PlotCoord">);
    // XP2 declaration 0x26e2730
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> * GetList<GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"GameCore::PlotCoord">) const;
    // XP2 declaration 0x26e2800
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * GetList<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">);
    // XP2 declaration 0x26e2810
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> > * GetList<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const;
    // XP2 declaration 0x26e28e0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e28f0
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e29c0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e29d0
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e2aa0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * GetList<FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x26e2ab0
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > * GetList<FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"FixedPointT<8>">) const;
    // XP2 declaration 0x26e2b80
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e2b90
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e2c60
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26e2c70
    // DWARF: const GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    const xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">) const;
    // XP2 declaration 0x26e2da0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::UNIT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::UNIT_LIST">);
    // XP2 declaration 0x26e2ea0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::TECH_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::TECH_LIST">);
    // XP2 declaration 0x26e2fa0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BUILDING_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BUILDING_LIST">);
    // XP2 declaration 0x26e30a0
    // DWARF: uint Get<int, GameCore::AI::BehaviorTree::INT_DATA>(const String::Basic & tag, const int * defaultValue);
    unsigned int Get(const String::Basic & tag, const int * defaultValue, xp2::Specialization<"int, GameCore::AI::BehaviorTree::INT_DATA">);
    // XP2 declaration 0x26e3170
    // DWARF: uint Get<FixedPointT<8>, GameCore::AI::BehaviorTree::FIXED_POINT_DATA>(const String::Basic & tag, const FixedPointT<8> * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"FixedPointT<8>"> * defaultValue, xp2::Specialization<"FixedPointT<8>, GameCore::AI::BehaviorTree::FIXED_POINT_DATA">);
    // XP2 declaration 0x26e3250
    // DWARF: uint Get<bool, GameCore::AI::BehaviorTree::BOOL_DATA>(const String::Basic & tag, const bool * defaultValue);
    unsigned int Get(const String::Basic & tag, const bool * defaultValue, xp2::Specialization<"bool, GameCore::AI::BehaviorTree::BOOL_DATA">);
    // XP2 declaration 0x26e3320
    // DWARF: uint Get<GameCore::PlotCoord, GameCore::AI::BehaviorTree::MAP_POINT_DATA>(const String::Basic & tag, const GameCore::PlotCoord * defaultValue);
    unsigned int Get(const String::Basic & tag, const GameCore::PlotCoord * defaultValue, xp2::Specialization<"GameCore::PlotCoord, GameCore::AI::BehaviorTree::MAP_POINT_DATA">);
    // XP2 declaration 0x26e33f0
    // DWARF: uint Get<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::STRING_DATA>(const String::Basic & tag, const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> * defaultValue, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::STRING_DATA">);
    // XP2 declaration 0x26e34f0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::IMPROVEMENT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::IMPROVEMENT_LIST">);
    // XP2 declaration 0x26e35f0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::DISTRICT_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::DISTRICT_LIST">);
    // XP2 declaration 0x26e36f0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::CIVICS_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::CIVICS_LIST">);
    // XP2 declaration 0x26e37f0
    // DWARF: uint Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::ID_LIST>(const String::Basic & tag, const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > * defaultValue);
    unsigned int Get(const String::Basic & tag, const xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >"> * defaultValue, xp2::Specialization<"Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::ID_LIST">);
    // XP2 declaration 0x26e71f0
    GameCore::AI::BehaviorTree::Blackboard & operator=(const GameCore::AI::BehaviorTree::Blackboard &);
    // XP2 declaration 0x26ef550
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const bool> * GetList<const bool>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const bool>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const bool">);
    // XP2 declaration 0x26ef560
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26ef570
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26ef580
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26ef590
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord> * GetList<const GameCore::PlotCoord>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const GameCore::PlotCoord>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const GameCore::PlotCoord">);
    // XP2 declaration 0x26ef5a0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26ef5b0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26ef5c0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const int> * GetList<const int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const int>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const int">);
    // XP2 declaration 0x26ef5d0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> >">);
    // XP2 declaration 0x26ef5e0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int> * GetList<const unsigned int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const unsigned int>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const unsigned int">);
    // XP2 declaration 0x26ef5f0
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> > * GetList<const String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const String::BasicT<String::BasicStringAlloc, ASCII> >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const String::BasicT<String::BasicStringAlloc, ASCII>">);
    // XP2 declaration 0x26ef600
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> > * GetList<const FixedPointT<8> >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const FixedPointT<8> >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const FixedPointT<8>">);
    // XP2 declaration 0x26ef610
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<unsigned int> * GetList<unsigned int>(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<unsigned int>"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x26ef620
    // DWARF: GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > * GetList<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(GameCore::AI::BehaviorTree::DataTypes TYPE);
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE, xp2::Specialization<"const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> >">);
private:
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >"> m_unitsData;  // 0x0
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >"> m_techsData;  // 0x20
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >"> m_buildingData;  // 0x40
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<int>"> m_intData;  // 0x60
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<bool>"> m_boolData;  // 0x80
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord>"> m_plotData;  // 0xa0
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_stringData;  // 0xc0
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >"> m_improvementsData;  // 0xe0
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >"> m_idData;  // 0x100
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> >"> m_fixedPointData;  // 0x120
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >"> m_districtsData;  // 0x140
    xp2::Type<"GameCore::AI::BehaviorTree::BlackboardVector<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >"> m_civicsData;  // 0x160
    xp2::Type<"void *[12]"> m_indexer;  // 0x180
    int m_jobIndex;  // 0x1e0
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, Types::LinearAlloc::Default<1, 0> >"> m_jobs;  // 0x1e8
    xp2::Type<"GameCore::AI::BehaviorTree::StringTable"> m_dataStringTable;  // 0x200
};

class Blackboard::JobHolder {
public:
    // XP2 declaration 0x26c48b0
    ~JobHolder();
    // XP2 declaration 0x26c5190
    JobHolder();
private:
    int Turn;  // 0x0
    int JobNumber;  // 0x4
    Platform::Job * Jobs;  // 0x8
};

} // namespace xp2::GameCore::AI::BehaviorTree
