#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/collections.hpp"

namespace GameCore::Definition {

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacency_YieldChange">> {
public:
    // XP2 declaration 0x22463d0
    DefinitionCollection();
    // XP2 declaration 0x224a070
    ~DefinitionCollection();
    // XP2 declaration 0x2281f20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::iterator"> begin();
    // XP2 declaration 0x2281f30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacency_YieldChange>::iterator"> end();
    // XP2 declaration 0x228fa40
    const GameCore::Definition::Adjacency_YieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229da40
    void clear();
    // XP2 declaration 0x22a6800
    void reserve(uint32_t count);
    // XP2 declaration 0x22a6820
    uint32_t size() const;
    // XP2 declaration 0x22a6830
    void push_back(GameCore::Definition::Adjacency_YieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Adjacency_YieldChange *, std::__1::allocator<GameCore::Definition::Adjacency_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">> {
public:
    // XP2 declaration 0x22463e0
    DefinitionCollection();
    // XP2 declaration 0x224a050
    ~DefinitionCollection();
    // XP2 declaration 0x2282220
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::iterator"> begin();
    // XP2 declaration 0x2282230
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Adjacent_AppealYieldChange>::iterator"> end();
    // XP2 declaration 0x228d210
    const GameCore::Definition::Adjacent_AppealYieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229dab0
    void clear();
    // XP2 declaration 0x22a6b00
    void reserve(uint32_t count);
    // XP2 declaration 0x22a6b20
    uint32_t size() const;
    // XP2 declaration 0x22a6b30
    void push_back(GameCore::Definition::Adjacent_AppealYieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Adjacent_AppealYieldChange *, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">> {
public:
    // XP2 declaration 0x2246400
    DefinitionCollection();
    // XP2 declaration 0x224a010
    ~DefinitionCollection();
    // XP2 declaration 0x2282cf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::iterator"> begin();
    // XP2 declaration 0x2282d00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaPreferredLeader>::iterator"> end();
    // XP2 declaration 0x2299410
    const GameCore::Definition::AgendaPreferredLeader * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229db90
    void clear();
    // XP2 declaration 0x22a7610
    void reserve(uint32_t count);
    // XP2 declaration 0x22a7630
    uint32_t size() const;
    // XP2 declaration 0x22a7640
    void push_back(GameCore::Definition::AgendaPreferredLeader * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AgendaPreferredLeader *, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::AgendaTrait">> {
public:
    // XP2 declaration 0x2246420
    DefinitionCollection();
    // XP2 declaration 0x2249fd0
    ~DefinitionCollection();
    // XP2 declaration 0x229dc70
    void clear();
    // XP2 declaration 0x22a8140
    void reserve(uint32_t count);
    // XP2 declaration 0x22a8160
    uint32_t size() const;
    // XP2 declaration 0x22a8170
    void push_back(GameCore::Definition::AgendaTrait * value);
    // XP2 declaration 0x231aa20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::iterator"> begin();
    // XP2 declaration 0x231aa30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AgendaTrait>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AgendaTrait *, std::__1::allocator<GameCore::Definition::AgendaTrait *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::AiBuildSpecialization">> {
public:
    // XP2 declaration 0x210abd0
    uint32_t GetCount() const;
    // XP2 declaration 0x210abe0
    uint32_t size() const;
    // XP2 declaration 0x210ad00
    const GameCore::Definition::AiBuildSpecialization * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2246430
    DefinitionCollection();
    // XP2 declaration 0x2249fb0
    ~DefinitionCollection();
    // XP2 declaration 0x2282e40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::iterator"> begin();
    // XP2 declaration 0x2282e50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization>::iterator"> end();
    // XP2 declaration 0x229dce0
    void clear();
    // XP2 declaration 0x22a8440
    void reserve(uint32_t count);
    // XP2 declaration 0x22a8460
    void push_back(GameCore::Definition::AiBuildSpecialization * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AiBuildSpecialization *, std::__1::allocator<GameCore::Definition::AiBuildSpecialization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::AiList">> {
public:
    // XP2 declaration 0x21dd5e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::const_iterator"> begin() const;
    // XP2 declaration 0x21dd5f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::const_iterator"> end() const;
    // XP2 declaration 0x2246450
    DefinitionCollection();
    // XP2 declaration 0x2249f70
    ~DefinitionCollection();
    // XP2 declaration 0x2282ec0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::iterator"> begin();
    // XP2 declaration 0x2282ed0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::iterator"> end();
    // XP2 declaration 0x229ddc0
    void clear();
    // XP2 declaration 0x22a8f50
    void reserve(uint32_t count);
    // XP2 declaration 0x22a8f70
    uint32_t size() const;
    // XP2 declaration 0x22a8f80
    void push_back(GameCore::Definition::AiList * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AiList *, std::__1::allocator<GameCore::Definition::AiList *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::AllianceEffect">> {
public:
    // XP2 declaration 0x2246490
    DefinitionCollection();
    // XP2 declaration 0x2249ef0
    ~DefinitionCollection();
    // XP2 declaration 0x229df80
    void clear();
    // XP2 declaration 0x22aaa80
    void reserve(uint32_t count);
    // XP2 declaration 0x22aaaa0
    uint32_t size() const;
    // XP2 declaration 0x22aaab0
    void push_back(GameCore::Definition::AllianceEffect * value);
    // XP2 declaration 0x231ac00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::iterator"> begin();
    // XP2 declaration 0x231ac10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AllianceEffect>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AllianceEffect *, std::__1::allocator<GameCore::Definition::AllianceEffect *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">> {
public:
    // XP2 declaration 0x22464b0
    DefinitionCollection();
    // XP2 declaration 0x2249eb0
    ~DefinitionCollection();
    // XP2 declaration 0x228d900
    const GameCore::Definition::AppealHousingChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e060
    void clear();
    // XP2 declaration 0x22ab590
    void reserve(uint32_t count);
    // XP2 declaration 0x22ab5b0
    uint32_t size() const;
    // XP2 declaration 0x22ab5c0
    void push_back(GameCore::Definition::AppealHousingChange * value);
    // XP2 declaration 0x231ac90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::iterator"> begin();
    // XP2 declaration 0x231aca0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::AppealHousingChange>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AppealHousingChange *, std::__1::allocator<GameCore::Definition::AppealHousingChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribeForce">> {
public:
    // XP2 declaration 0x2246520
    DefinitionCollection();
    // XP2 declaration 0x2249dd0
    ~DefinitionCollection();
    // XP2 declaration 0x229e370
    void clear();
    // XP2 declaration 0x22ada20
    void reserve(uint32_t count);
    // XP2 declaration 0x22ada40
    uint32_t size() const;
    // XP2 declaration 0x22ada50
    void push_back(GameCore::Definition::BarbarianTribeForce * value);
    // XP2 declaration 0x231adf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::iterator"> begin();
    // XP2 declaration 0x231ae00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribeForce>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribeForce *, std::__1::allocator<GameCore::Definition::BarbarianTribeForce *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_ExtraUnit">> {
public:
    // XP2 declaration 0x22464e0
    DefinitionCollection();
    // XP2 declaration 0x2249e50
    ~DefinitionCollection();
    // XP2 declaration 0x229e1b0
    void clear();
    // XP2 declaration 0x22ac8f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ac910
    uint32_t size() const;
    // XP2 declaration 0x22ac920
    void push_back(GameCore::Definition::BarbarianTribe_ExtraUnit * value);
    // XP2 declaration 0x231ad40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::iterator"> begin();
    // XP2 declaration 0x231ad50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::iterator"> end();
    // XP2 declaration 0x2829890
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::const_iterator"> begin() const;
    // XP2 declaration 0x28298a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_ExtraUnit>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe_ExtraUnit *, std::__1::allocator<GameCore::Definition::BarbarianTribe_ExtraUnit *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_MapCondition">> {
public:
    // XP2 declaration 0x22464f0
    DefinitionCollection();
    // XP2 declaration 0x2249e30
    ~DefinitionCollection();
    // XP2 declaration 0x2283c00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::iterator"> begin();
    // XP2 declaration 0x2283c10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::iterator"> end();
    // XP2 declaration 0x229e220
    void clear();
    // XP2 declaration 0x22acbf0
    void reserve(uint32_t count);
    // XP2 declaration 0x22acc10
    uint32_t size() const;
    // XP2 declaration 0x22acc20
    void push_back(GameCore::Definition::BarbarianTribe_MapCondition * value);
    // XP2 declaration 0x263cff0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::const_iterator"> begin() const;
    // XP2 declaration 0x263d000
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_MapCondition>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe_MapCondition *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapCondition *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BarbarianTribe_UnitCondition">> {
public:
    // XP2 declaration 0x2246510
    DefinitionCollection();
    // XP2 declaration 0x2249df0
    ~DefinitionCollection();
    // XP2 declaration 0x229e300
    void clear();
    // XP2 declaration 0x22ad720
    void reserve(uint32_t count);
    // XP2 declaration 0x22ad740
    uint32_t size() const;
    // XP2 declaration 0x22ad750
    void push_back(GameCore::Definition::BarbarianTribe_UnitCondition * value);
    // XP2 declaration 0x231adc0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::iterator"> begin();
    // XP2 declaration 0x231add0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::iterator"> end();
    // XP2 declaration 0x263d510
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::const_iterator"> begin() const;
    // XP2 declaration 0x263d520
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BarbarianTribe_UnitCondition>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe_UnitCondition *, std::__1::allocator<GameCore::Definition::BarbarianTribe_UnitCondition *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BehaviorTree">> {
public:
    // XP2 declaration 0x2246540
    DefinitionCollection();
    // XP2 declaration 0x2249d90
    ~DefinitionCollection();
    // XP2 declaration 0x2283d10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::iterator"> begin();
    // XP2 declaration 0x2283d20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::iterator"> end();
    // XP2 declaration 0x229e450
    void clear();
    // XP2 declaration 0x22ae550
    void reserve(uint32_t count);
    // XP2 declaration 0x22ae570
    uint32_t size() const;
    // XP2 declaration 0x22ae580
    void push_back(GameCore::Definition::BehaviorTree * value);
    // XP2 declaration 0x2323720
    const GameCore::Definition::BehaviorTree * AtRow(int32_t rowid) const;
    // XP2 declaration 0x26e2270
    uint32_t GetCount() const;
    // XP2 declaration 0x26e2280
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::const_iterator"> begin() const;
    // XP2 declaration 0x26e2290
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BehaviorTree *, std::__1::allocator<GameCore::Definition::BehaviorTree *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">> {
public:
    // XP2 declaration 0x2246570
    DefinitionCollection();
    // XP2 declaration 0x2249d30
    ~DefinitionCollection();
    // XP2 declaration 0x2284120
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::iterator"> begin();
    // XP2 declaration 0x2284130
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BonusMinorStartingUnit>::iterator"> end();
    // XP2 declaration 0x2290c70
    const GameCore::Definition::BonusMinorStartingUnit * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e5a0
    void clear();
    // XP2 declaration 0x22af890
    void reserve(uint32_t count);
    // XP2 declaration 0x22af8b0
    uint32_t size() const;
    // XP2 declaration 0x22af8c0
    void push_back(GameCore::Definition::BonusMinorStartingUnit * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BonusMinorStartingUnit *, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Boost">> {
public:
    // XP2 declaration 0x2246580
    DefinitionCollection();
    // XP2 declaration 0x2249d10
    ~DefinitionCollection();
    // XP2 declaration 0x2284240
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::iterator"> begin();
    // XP2 declaration 0x2284250
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::iterator"> end();
    // XP2 declaration 0x2287d60
    const GameCore::Definition::Boost * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e610
    void clear();
    // XP2 declaration 0x22afb90
    void reserve(uint32_t count);
    // XP2 declaration 0x22afbc0
    void push_back(GameCore::Definition::Boost * value);
    // XP2 declaration 0x2849980
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::const_iterator"> begin() const;
    // XP2 declaration 0x2849990
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Boost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Boost *, std::__1::allocator<GameCore::Definition::Boost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BoostHandler">> {
public:
    // XP2 declaration 0x2113650
    const GameCore::Definition::BoostHandler * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2246590
    DefinitionCollection();
    // XP2 declaration 0x2249cf0
    ~DefinitionCollection();
    // XP2 declaration 0x2284570
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::iterator"> begin();
    // XP2 declaration 0x2284580
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BoostHandler>::iterator"> end();
    // XP2 declaration 0x229e680
    void clear();
    // XP2 declaration 0x22afe90
    void reserve(uint32_t count);
    // XP2 declaration 0x22afeb0
    uint32_t size() const;
    // XP2 declaration 0x22afec0
    void push_back(GameCore::Definition::BoostHandler * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BoostHandler *, std::__1::allocator<GameCore::Definition::BoostHandler *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingPrereq">> {
public:
    // XP2 declaration 0x2246680
    DefinitionCollection();
    // XP2 declaration 0x2249b10
    ~DefinitionCollection();
    // XP2 declaration 0x2287480
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::iterator"> begin();
    // XP2 declaration 0x2287490
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingPrereq>::iterator"> end();
    // XP2 declaration 0x229ed10
    void clear();
    // XP2 declaration 0x22b4540
    void reserve(uint32_t count);
    // XP2 declaration 0x22b4560
    uint32_t size() const;
    // XP2 declaration 0x22b4570
    void push_back(GameCore::Definition::BuildingPrereq * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BuildingPrereq *, std::__1::allocator<GameCore::Definition::BuildingPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::BuildingReplace">> {
public:
    // XP2 declaration 0x2246690
    DefinitionCollection();
    // XP2 declaration 0x2249af0
    ~DefinitionCollection();
    // XP2 declaration 0x22858b0
    const GameCore::Definition::BuildingReplace * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2287510
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::iterator"> begin();
    // XP2 declaration 0x2287520
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::iterator"> end();
    // XP2 declaration 0x229ed80
    void clear();
    // XP2 declaration 0x22b4840
    void reserve(uint32_t count);
    // XP2 declaration 0x22b4860
    uint32_t size() const;
    // XP2 declaration 0x22b4870
    void push_back(GameCore::Definition::BuildingReplace * value);
    // XP2 declaration 0x29393e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::const_iterator"> begin() const;
    // XP2 declaration 0x29393f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::BuildingReplace>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BuildingReplace *, std::__1::allocator<GameCore::Definition::BuildingReplace *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_BuildChargeProduction">> {
public:
    // XP2 declaration 0x22465c0
    DefinitionCollection();
    // XP2 declaration 0x2249c90
    ~DefinitionCollection();
    // XP2 declaration 0x229e7d0
    void clear();
    // XP2 declaration 0x22b11c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b11e0
    uint32_t size() const;
    // XP2 declaration 0x22b11f0
    void push_back(GameCore::Definition::Building_BuildChargeProduction * value);
    // XP2 declaration 0x231afd0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::iterator"> begin();
    // XP2 declaration 0x231afe0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::iterator"> end();
    // XP2 declaration 0x2d7ef00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::const_iterator"> begin() const;
    // XP2 declaration 0x2d7ef10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_BuildChargeProduction>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_BuildChargeProduction *, std::__1::allocator<GameCore::Definition::Building_BuildChargeProduction *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">> {
public:
    // XP2 declaration 0x22465d0
    DefinitionCollection();
    // XP2 declaration 0x2249c70
    ~DefinitionCollection();
    // XP2 declaration 0x2284670
    const GameCore::Definition::Building_CitizenYieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2287590
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::iterator"> begin();
    // XP2 declaration 0x22875a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_CitizenYieldChange>::iterator"> end();
    // XP2 declaration 0x229e840
    void clear();
    // XP2 declaration 0x22b14c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b14e0
    uint32_t size() const;
    // XP2 declaration 0x22b14f0
    void push_back(GameCore::Definition::Building_CitizenYieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_CitizenYieldChange *, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">> {
public:
    // XP2 declaration 0x22465e0
    DefinitionCollection();
    // XP2 declaration 0x2249c50
    ~DefinitionCollection();
    // XP2 declaration 0x2284d40
    const GameCore::Definition::Building_GreatPersonPoint * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22875e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::iterator"> begin();
    // XP2 declaration 0x22875f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::iterator"> end();
    // XP2 declaration 0x229e8b0
    void clear();
    // XP2 declaration 0x22b17c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b17e0
    uint32_t size() const;
    // XP2 declaration 0x22b17f0
    void push_back(GameCore::Definition::Building_GreatPersonPoint * value);
    // XP2 declaration 0x2b14680
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator"> begin() const;
    // XP2 declaration 0x2b14690
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_GreatPersonPoint *, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">> {
public:
    // XP2 declaration 0x22465f0
    DefinitionCollection();
    // XP2 declaration 0x2249c30
    ~DefinitionCollection();
    // XP2 declaration 0x22850c0
    const GameCore::Definition::Building_GreatWork * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22876c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::iterator"> begin();
    // XP2 declaration 0x22876d0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_GreatWork>::iterator"> end();
    // XP2 declaration 0x229e920
    void clear();
    // XP2 declaration 0x22b1ac0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b1ae0
    uint32_t size() const;
    // XP2 declaration 0x22b1af0
    void push_back(GameCore::Definition::Building_GreatWork * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_GreatWork *, std::__1::allocator<GameCore::Definition::Building_GreatWork *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_ResourceCost">> {
public:
    // XP2 declaration 0x2246600
    DefinitionCollection();
    // XP2 declaration 0x2249c10
    ~DefinitionCollection();
    // XP2 declaration 0x2287a60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::iterator"> begin();
    // XP2 declaration 0x2287a70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::iterator"> end();
    // XP2 declaration 0x229e990
    void clear();
    // XP2 declaration 0x22b1dc0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b1de0
    uint32_t size() const;
    // XP2 declaration 0x22b1df0
    void push_back(GameCore::Definition::Building_ResourceCost * value);
    // XP2 declaration 0x2705cb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::const_iterator"> begin() const;
    // XP2 declaration 0x2705cc0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_ResourceCost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_ResourceCost *, std::__1::allocator<GameCore::Definition::Building_ResourceCost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">> {
public:
    // XP2 declaration 0x2246630
    DefinitionCollection();
    // XP2 declaration 0x2249bb0
    ~DefinitionCollection();
    // XP2 declaration 0x22869a0
    const GameCore::Definition::Building_YieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2287be0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::iterator"> begin();
    // XP2 declaration 0x2287bf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChange>::iterator"> end();
    // XP2 declaration 0x229eae0
    void clear();
    // XP2 declaration 0x22b3110
    void reserve(uint32_t count);
    // XP2 declaration 0x22b3130
    uint32_t size() const;
    // XP2 declaration 0x22b3140
    void push_back(GameCore::Definition::Building_YieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_YieldChange *, std::__1::allocator<GameCore::Definition::Building_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPower">> {
public:
    // XP2 declaration 0x2246640
    DefinitionCollection();
    // XP2 declaration 0x2249b90
    ~DefinitionCollection();
    // XP2 declaration 0x2287c30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::iterator"> begin();
    // XP2 declaration 0x2287c40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::iterator"> end();
    // XP2 declaration 0x229eb50
    void clear();
    // XP2 declaration 0x22b3410
    void reserve(uint32_t count);
    // XP2 declaration 0x22b3430
    uint32_t size() const;
    // XP2 declaration 0x22b3440
    void push_back(GameCore::Definition::Building_YieldChangeBonusWithPower * value);
    // XP2 declaration 0x289c2f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::const_iterator"> begin() const;
    // XP2 declaration 0x289c300
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldChangeBonusWithPower>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_YieldChangeBonusWithPower *, std::__1::allocator<GameCore::Definition::Building_YieldChangeBonusWithPower *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">> {
public:
    // XP2 declaration 0x2246650
    DefinitionCollection();
    // XP2 declaration 0x2249b70
    ~DefinitionCollection();
    // XP2 declaration 0x2286d20
    const GameCore::Definition::Building_YieldDistrictCopy * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2287c90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::iterator"> begin();
    // XP2 declaration 0x2287ca0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldDistrictCopy>::iterator"> end();
    // XP2 declaration 0x229ebc0
    void clear();
    // XP2 declaration 0x22b3710
    void reserve(uint32_t count);
    // XP2 declaration 0x22b3730
    uint32_t size() const;
    // XP2 declaration 0x22b3740
    void push_back(GameCore::Definition::Building_YieldDistrictCopy * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_YieldDistrictCopy *, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">> {
public:
    // XP2 declaration 0x2246660
    DefinitionCollection();
    // XP2 declaration 0x2249b50
    ~DefinitionCollection();
    // XP2 declaration 0x22870a0
    const GameCore::Definition::Building_YieldPerEra * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229ec30
    void clear();
    // XP2 declaration 0x22b3a10
    void reserve(uint32_t count);
    // XP2 declaration 0x22b3a30
    uint32_t size() const;
    // XP2 declaration 0x22b3a40
    void push_back(GameCore::Definition::Building_YieldPerEra * value);
    // XP2 declaration 0x231b0f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::iterator"> begin();
    // XP2 declaration 0x231b100
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::iterator"> end();
    // XP2 declaration 0x289c380
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::const_iterator"> begin() const;
    // XP2 declaration 0x289c390
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Building_YieldPerEra>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_YieldPerEra *, std::__1::allocator<GameCore::Definition::Building_YieldPerEra *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CityName">> {
public:
    // XP2 declaration 0x22466c0
    DefinitionCollection();
    // XP2 declaration 0x2249a90
    ~DefinitionCollection();
    // XP2 declaration 0x2289a90
    const GameCore::Definition::CityName * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229eed0
    void clear();
    // XP2 declaration 0x22b5b90
    void reserve(uint32_t count);
    // XP2 declaration 0x22b5bb0
    uint32_t size() const;
    // XP2 declaration 0x22b5bc0
    void push_back(GameCore::Definition::CityName * value);
    // XP2 declaration 0x231b240
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::iterator"> begin();
    // XP2 declaration 0x231b250
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CityName>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CityName *, std::__1::allocator<GameCore::Definition::CityName *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CivicPrereq">> {
public:
    // XP2 declaration 0x22466f0
    DefinitionCollection();
    // XP2 declaration 0x2249a30
    ~DefinitionCollection();
    // XP2 declaration 0x2288ed0
    const GameCore::Definition::CivicPrereq * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2289600
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::iterator"> begin();
    // XP2 declaration 0x2289610
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicPrereq>::iterator"> end();
    // XP2 declaration 0x229f020
    void clear();
    // XP2 declaration 0x22b6ed0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b6ef0
    uint32_t size() const;
    // XP2 declaration 0x22b6f00
    void push_back(GameCore::Definition::CivicPrereq * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CivicPrereq *, std::__1::allocator<GameCore::Definition::CivicPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CivicRandomCost">> {
public:
    // XP2 declaration 0x2246700
    DefinitionCollection();
    // XP2 declaration 0x2249a10
    ~DefinitionCollection();
    // XP2 declaration 0x2289680
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::iterator"> begin();
    // XP2 declaration 0x2289690
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::iterator"> end();
    // XP2 declaration 0x229f090
    void clear();
    // XP2 declaration 0x22b71d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b71f0
    uint32_t size() const;
    // XP2 declaration 0x22b7200
    void push_back(GameCore::Definition::CivicRandomCost * value);
    // XP2 declaration 0x297aca0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::const_iterator"> begin() const;
    // XP2 declaration 0x297acb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivicRandomCost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CivicRandomCost *, std::__1::allocator<GameCore::Definition::CivicRandomCost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">> {
public:
    // XP2 declaration 0x2246720
    DefinitionCollection();
    // XP2 declaration 0x22499d0
    ~DefinitionCollection();
    // XP2 declaration 0x2289710
    const GameCore::Definition::CivilizationCitizenName * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f170
    void clear();
    // XP2 declaration 0x22b7cf0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b7d10
    uint32_t size() const;
    // XP2 declaration 0x22b7d20
    void push_back(GameCore::Definition::CivilizationCitizenName * value);
    // XP2 declaration 0x231b370
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::iterator"> begin();
    // XP2 declaration 0x231b380
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationCitizenName>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CivilizationCitizenName *, std::__1::allocator<GameCore::Definition::CivilizationCitizenName *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationLeader">> {
public:
    // XP2 declaration 0x2246730
    DefinitionCollection();
    // XP2 declaration 0x22499b0
    ~DefinitionCollection();
    // XP2 declaration 0x229f1e0
    void clear();
    // XP2 declaration 0x22b7ff0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b8010
    uint32_t size() const;
    // XP2 declaration 0x22b8020
    void push_back(GameCore::Definition::CivilizationLeader * value);
    // XP2 declaration 0x231b3a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::iterator"> begin();
    // XP2 declaration 0x231b3b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationLeader>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CivilizationLeader *, std::__1::allocator<GameCore::Definition::CivilizationLeader *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CivilizationTrait">> {
public:
    // XP2 declaration 0x2246750
    DefinitionCollection();
    // XP2 declaration 0x2249970
    ~DefinitionCollection();
    // XP2 declaration 0x229f2c0
    void clear();
    // XP2 declaration 0x22b8b10
    void reserve(uint32_t count);
    // XP2 declaration 0x22b8b30
    uint32_t size() const;
    // XP2 declaration 0x22b8b40
    void push_back(GameCore::Definition::CivilizationTrait * value);
    // XP2 declaration 0x231b410
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::iterator"> begin();
    // XP2 declaration 0x231b420
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::iterator"> end();
    // XP2 declaration 0x263d590
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::const_iterator"> begin() const;
    // XP2 declaration 0x263d5a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CivilizationTrait>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CivilizationTrait *, std::__1::allocator<GameCore::Definition::CivilizationTrait *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">> {
public:
    // XP2 declaration 0x2246770
    DefinitionCollection();
    // XP2 declaration 0x2249930
    ~DefinitionCollection();
    // XP2 declaration 0x228b390
    const GameCore::Definition::CommemorationModifiers * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f3a0
    void clear();
    // XP2 declaration 0x22b9640
    void reserve(uint32_t count);
    // XP2 declaration 0x22b9660
    uint32_t size() const;
    // XP2 declaration 0x22b9670
    void push_back(GameCore::Definition::CommemorationModifiers * value);
    // XP2 declaration 0x231b4a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::iterator"> begin();
    // XP2 declaration 0x231b4b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CommemorationModifiers>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CommemorationModifiers *, std::__1::allocator<GameCore::Definition::CommemorationModifiers *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">> {
public:
    // XP2 declaration 0x2246790
    DefinitionCollection();
    // XP2 declaration 0x22498f0
    ~DefinitionCollection();
    // XP2 declaration 0x228b710
    const GameCore::Definition::ComplimentModifiers * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f480
    void clear();
    // XP2 declaration 0x22ba160
    void reserve(uint32_t count);
    // XP2 declaration 0x22ba180
    uint32_t size() const;
    // XP2 declaration 0x22ba190
    void push_back(GameCore::Definition::ComplimentModifiers * value);
    // XP2 declaration 0x231b510
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::iterator"> begin();
    // XP2 declaration 0x231b520
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ComplimentModifiers>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ComplimentModifiers *, std::__1::allocator<GameCore::Definition::ComplimentModifiers *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CongressAiChange">> {
public:
    // XP2 declaration 0x22467a0
    DefinitionCollection();
    // XP2 declaration 0x22498d0
    ~DefinitionCollection();
    // XP2 declaration 0x228baf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::iterator"> begin();
    // XP2 declaration 0x228bb00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CongressAiChange>::iterator"> end();
    // XP2 declaration 0x228cdf0
    const GameCore::Definition::CongressAiChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f4f0
    void clear();
    // XP2 declaration 0x22ba460
    void reserve(uint32_t count);
    // XP2 declaration 0x22ba480
    uint32_t size() const;
    // XP2 declaration 0x22ba490
    void push_back(GameCore::Definition::CongressAiChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CongressAiChange *, std::__1::allocator<GameCore::Definition::CongressAiChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::CorporationName">> {
public:
    // XP2 declaration 0x22467c0
    DefinitionCollection();
    // XP2 declaration 0x2249890
    ~DefinitionCollection();
    // XP2 declaration 0x229f5d0
    void clear();
    // XP2 declaration 0x22baf90
    void reserve(uint32_t count);
    // XP2 declaration 0x22bafb0
    uint32_t size() const;
    // XP2 declaration 0x22bafc0
    void push_back(GameCore::Definition::CorporationName * value);
    // XP2 declaration 0x231b5b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::iterator"> begin();
    // XP2 declaration 0x231b5c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CorporationName *, std::__1::allocator<GameCore::Definition::CorporationName *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">> {
public:
    // XP2 declaration 0x2246850
    DefinitionCollection();
    // XP2 declaration 0x2249770
    ~DefinitionCollection();
    // XP2 declaration 0x228aff0
    const GameCore::Definition::DiplomaticStartState * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228c100
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::iterator"> begin();
    // XP2 declaration 0x228c110
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStartState>::iterator"> end();
    // XP2 declaration 0x229f9c0
    void clear();
    // XP2 declaration 0x22bf3c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bf3e0
    uint32_t size() const;
    // XP2 declaration 0x22bf3f0
    void push_back(GameCore::Definition::DiplomaticStartState * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticStartState *, std::__1::allocator<GameCore::Definition::DiplomaticStartState *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">> {
public:
    // XP2 declaration 0x2246870
    DefinitionCollection();
    // XP2 declaration 0x2249730
    ~DefinitionCollection();
    // XP2 declaration 0x228c220
    const GameCore::Definition::DiplomaticStateAction * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228c950
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::iterator"> begin();
    // XP2 declaration 0x228c960
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateAction>::iterator"> end();
    // XP2 declaration 0x229faa0
    void clear();
    // XP2 declaration 0x22bfed0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bfef0
    uint32_t size() const;
    // XP2 declaration 0x22bff00
    void push_back(GameCore::Definition::DiplomaticStateAction * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticStateAction *, std::__1::allocator<GameCore::Definition::DiplomaticStateAction *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">> {
public:
    // XP2 declaration 0x2096a70
    const GameCore::Definition::DiplomaticStateTransition * At(uint32_t index) const;
    // XP2 declaration 0x2246880
    DefinitionCollection();
    // XP2 declaration 0x2249710
    ~DefinitionCollection();
    // XP2 declaration 0x228c5a0
    const GameCore::Definition::DiplomaticStateTransition * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228c9d0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::iterator"> begin();
    // XP2 declaration 0x228c9e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::iterator"> end();
    // XP2 declaration 0x229fb10
    void clear();
    // XP2 declaration 0x22c01d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c01f0
    void push_back(GameCore::Definition::DiplomaticStateTransition * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticStateTransition *, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransition">> {
public:
    // XP2 declaration 0x20971f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::const_iterator"> begin() const;
    // XP2 declaration 0x2097200
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::const_iterator"> end() const;
    // XP2 declaration 0x22468a0
    DefinitionCollection();
    // XP2 declaration 0x22496d0
    ~DefinitionCollection();
    // XP2 declaration 0x228cab0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::iterator"> begin();
    // XP2 declaration 0x228cac0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::iterator"> end();
    // XP2 declaration 0x229fbf0
    void clear();
    // XP2 declaration 0x22c0ce0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c0d00
    uint32_t size() const;
    // XP2 declaration 0x22c0d10
    void push_back(GameCore::Definition::DiplomaticTriggeredTransition * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticTriggeredTransition *, std::__1::allocator<GameCore::Definition::DiplomaticTriggeredTransition *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredState">> {
public:
    // XP2 declaration 0x22468b0
    DefinitionCollection();
    // XP2 declaration 0x22496b0
    ~DefinitionCollection();
    // XP2 declaration 0x228cbf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::iterator"> begin();
    // XP2 declaration 0x228cc00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggers_RequiredState>::iterator"> end();
    // XP2 declaration 0x229fc60
    void clear();
    // XP2 declaration 0x22c0fe0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c1000
    uint32_t size() const;
    // XP2 declaration 0x22c1010
    void push_back(GameCore::Definition::DiplomaticTriggers_RequiredState * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticTriggers_RequiredState *, std::__1::allocator<GameCore::Definition::DiplomaticTriggers_RequiredState *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::District_Adjacency">> {
public:
    // XP2 declaration 0x2246900
    DefinitionCollection();
    // XP2 declaration 0x2249610
    ~DefinitionCollection();
    // XP2 declaration 0x228d580
    const GameCore::Definition::District_Adjacency * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228fa20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::iterator"> begin();
    // XP2 declaration 0x228fa30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_Adjacency>::iterator"> end();
    // XP2 declaration 0x229fe90
    void clear();
    // XP2 declaration 0x22c3340
    void reserve(uint32_t count);
    // XP2 declaration 0x22c3360
    uint32_t size() const;
    // XP2 declaration 0x22c3370
    void push_back(GameCore::Definition::District_Adjacency * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_Adjacency *, std::__1::allocator<GameCore::Definition::District_Adjacency *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::District_BuildChargeProduction">> {
public:
    // XP2 declaration 0x2246910
    DefinitionCollection();
    // XP2 declaration 0x22495f0
    ~DefinitionCollection();
    // XP2 declaration 0x229ff00
    void clear();
    // XP2 declaration 0x22c3640
    void reserve(uint32_t count);
    // XP2 declaration 0x22c3660
    uint32_t size() const;
    // XP2 declaration 0x22c3670
    void push_back(GameCore::Definition::District_BuildChargeProduction * value);
    // XP2 declaration 0x231ba70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::iterator"> begin();
    // XP2 declaration 0x231ba80
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::iterator"> end();
    // XP2 declaration 0x2d93700
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::const_iterator"> begin() const;
    // XP2 declaration 0x2d93710
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_BuildChargeProduction>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_BuildChargeProduction *, std::__1::allocator<GameCore::Definition::District_BuildChargeProduction *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">> {
public:
    // XP2 declaration 0x2246920
    DefinitionCollection();
    // XP2 declaration 0x22495d0
    ~DefinitionCollection();
    // XP2 declaration 0x228dcb0
    const GameCore::Definition::District_CitizenGreatPersonPoint * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228fac0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::iterator"> begin();
    // XP2 declaration 0x228fad0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::iterator"> end();
    // XP2 declaration 0x229ff70
    void clear();
    // XP2 declaration 0x22c3940
    void reserve(uint32_t count);
    // XP2 declaration 0x22c3960
    uint32_t size() const;
    // XP2 declaration 0x22c3970
    void push_back(GameCore::Definition::District_CitizenGreatPersonPoint * value);
    // XP2 declaration 0x2b14630
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::const_iterator"> begin() const;
    // XP2 declaration 0x2b14640
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_CitizenGreatPersonPoint *, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">> {
public:
    // XP2 declaration 0x2246930
    DefinitionCollection();
    // XP2 declaration 0x22495b0
    ~DefinitionCollection();
    // XP2 declaration 0x228e030
    const GameCore::Definition::District_CitizenYieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228fb40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::iterator"> begin();
    // XP2 declaration 0x228fb50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_CitizenYieldChange>::iterator"> end();
    // XP2 declaration 0x229ffe0
    void clear();
    // XP2 declaration 0x22c3c40
    void reserve(uint32_t count);
    // XP2 declaration 0x22c3c60
    uint32_t size() const;
    // XP2 declaration 0x22c3c70
    void push_back(GameCore::Definition::District_CitizenYieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_CitizenYieldChange *, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">> {
public:
    // XP2 declaration 0x2246940
    DefinitionCollection();
    // XP2 declaration 0x2249590
    ~DefinitionCollection();
    // XP2 declaration 0x228e730
    const GameCore::Definition::District_GreatPersonPoint * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228fbc0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::iterator"> begin();
    // XP2 declaration 0x228fbd0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::iterator"> end();
    // XP2 declaration 0x22a0050
    void clear();
    // XP2 declaration 0x22c3f40
    void reserve(uint32_t count);
    // XP2 declaration 0x22c3f60
    uint32_t size() const;
    // XP2 declaration 0x22c3f70
    void push_back(GameCore::Definition::District_GreatPersonPoint * value);
    // XP2 declaration 0x2b145e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator"> begin() const;
    // XP2 declaration 0x2b145f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_GreatPersonPoint *, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">> {
public:
    // XP2 declaration 0x2246950
    DefinitionCollection();
    // XP2 declaration 0x2249570
    ~DefinitionCollection();
    // XP2 declaration 0x228f5c0
    const GameCore::Definition::District_TradeRouteYield * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228fc40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::iterator"> begin();
    // XP2 declaration 0x228fc50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::iterator"> end();
    // XP2 declaration 0x22a00c0
    void clear();
    // XP2 declaration 0x22c4240
    void reserve(uint32_t count);
    // XP2 declaration 0x22c4260
    uint32_t size() const;
    // XP2 declaration 0x22c4270
    void push_back(GameCore::Definition::District_TradeRouteYield * value);
    // XP2 declaration 0x2c0d6a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::const_iterator"> begin() const;
    // XP2 declaration 0x2c0d6b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::District_TradeRouteYield>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_TradeRouteYield *, std::__1::allocator<GameCore::Definition::District_TradeRouteYield *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">> {
public:
    // XP2 declaration 0x22469a0
    DefinitionCollection();
    // XP2 declaration 0x22494d0
    ~DefinitionCollection();
    // XP2 declaration 0x228fce0
    const GameCore::Definition::EmergencyBuff * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2290c00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::iterator"> begin();
    // XP2 declaration 0x2290c10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyBuff>::iterator"> end();
    // XP2 declaration 0x22a02f0
    void clear();
    // XP2 declaration 0x22c65d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c65f0
    uint32_t size() const;
    // XP2 declaration 0x22c6600
    void push_back(GameCore::Definition::EmergencyBuff * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyBuff *, std::__1::allocator<GameCore::Definition::EmergencyBuff *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::EmergencyReward">> {
public:
    // XP2 declaration 0x22469c0
    DefinitionCollection();
    // XP2 declaration 0x2249490
    ~DefinitionCollection();
    // XP2 declaration 0x2290180
    const GameCore::Definition::EmergencyReward * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a03d0
    void clear();
    // XP2 declaration 0x22c7100
    void reserve(uint32_t count);
    // XP2 declaration 0x22c7120
    uint32_t size() const;
    // XP2 declaration 0x22c7130
    void push_back(GameCore::Definition::EmergencyReward * value);
    // XP2 declaration 0x231bc90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::iterator"> begin();
    // XP2 declaration 0x231bca0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::EmergencyReward>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyReward *, std::__1::allocator<GameCore::Definition::EmergencyReward *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedAdjacency">> {
public:
    // XP2 declaration 0x2246a20
    DefinitionCollection();
    // XP2 declaration 0x22493d0
    ~DefinitionCollection();
    // XP2 declaration 0x2292800
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::iterator"> begin();
    // XP2 declaration 0x2292810
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::iterator"> end();
    // XP2 declaration 0x22a0670
    void clear();
    // XP2 declaration 0x22c9cd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c9cf0
    uint32_t size() const;
    // XP2 declaration 0x22c9d00
    void push_back(GameCore::Definition::ExcludedAdjacency * value);
    // XP2 declaration 0x2a41470
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::const_iterator"> begin() const;
    // XP2 declaration 0x2a41480
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedAdjacency>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ExcludedAdjacency *, std::__1::allocator<GameCore::Definition::ExcludedAdjacency *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">> {
public:
    // XP2 declaration 0x2246a30
    DefinitionCollection();
    // XP2 declaration 0x22493b0
    ~DefinitionCollection();
    // XP2 declaration 0x228e3b0
    const GameCore::Definition::ExcludedDistrict * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2292860
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::iterator"> begin();
    // XP2 declaration 0x2292870
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>::iterator"> end();
    // XP2 declaration 0x22a06e0
    void clear();
    // XP2 declaration 0x22c9fd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c9ff0
    uint32_t size() const;
    // XP2 declaration 0x22ca000
    void push_back(GameCore::Definition::ExcludedDistrict * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ExcludedDistrict *, std::__1::allocator<GameCore::Definition::ExcludedDistrict *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">> {
public:
    // XP2 declaration 0x2246a40
    DefinitionCollection();
    // XP2 declaration 0x2249390
    ~DefinitionCollection();
    // XP2 declaration 0x22928b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::iterator"> begin();
    // XP2 declaration 0x22928c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedGreatPersonClass>::iterator"> end();
    // XP2 declaration 0x2295ba0
    const GameCore::Definition::ExcludedGreatPersonClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0750
    void clear();
    // XP2 declaration 0x22ca2d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ca2f0
    uint32_t size() const;
    // XP2 declaration 0x22ca300
    void push_back(GameCore::Definition::ExcludedGreatPersonClass * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ExcludedGreatPersonClass *, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ExclusiveAgenda">> {
public:
    // XP2 declaration 0x2246a50
    DefinitionCollection();
    // XP2 declaration 0x2249370
    ~DefinitionCollection();
    // XP2 declaration 0x2292910
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::iterator"> begin();
    // XP2 declaration 0x2292920
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ExclusiveAgenda>::iterator"> end();
    // XP2 declaration 0x22a07c0
    void clear();
    // XP2 declaration 0x22ca5d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ca5f0
    uint32_t size() const;
    // XP2 declaration 0x22ca600
    void push_back(GameCore::Definition::ExclusiveAgenda * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ExclusiveAgenda *, std::__1::allocator<GameCore::Definition::ExclusiveAgenda *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::FavoredReligion">> {
public:
    // XP2 declaration 0x2246a60
    DefinitionCollection();
    // XP2 declaration 0x2249350
    ~DefinitionCollection();
    // XP2 declaration 0x22a0830
    void clear();
    // XP2 declaration 0x22ca8d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ca8f0
    uint32_t size() const;
    // XP2 declaration 0x22ca900
    void push_back(GameCore::Definition::FavoredReligion * value);
    // XP2 declaration 0x231bed0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::iterator"> begin();
    // XP2 declaration 0x231bee0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::FavoredReligion>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::FavoredReligion *, std::__1::allocator<GameCore::Definition::FavoredReligion *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">> {
public:
    // XP2 declaration 0x2246a80
    DefinitionCollection();
    // XP2 declaration 0x2249310
    ~DefinitionCollection();
    // XP2 declaration 0x2292a50
    const GameCore::Definition::Feature_AdjacentYield * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2293940
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::iterator"> begin();
    // XP2 declaration 0x2293950
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_AdjacentYield>::iterator"> end();
    // XP2 declaration 0x22a0910
    void clear();
    // XP2 declaration 0x22cb3e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cb400
    uint32_t size() const;
    // XP2 declaration 0x22cb410
    void push_back(GameCore::Definition::Feature_AdjacentYield * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_AdjacentYield *, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_Remove">> {
public:
    // XP2 declaration 0x2246aa0
    DefinitionCollection();
    // XP2 declaration 0x22492d0
    ~DefinitionCollection();
    // XP2 declaration 0x2292dd0
    const GameCore::Definition::Feature_Remove * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2293990
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::iterator"> begin();
    // XP2 declaration 0x22939a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_Remove>::iterator"> end();
    // XP2 declaration 0x22a09f0
    void clear();
    // XP2 declaration 0x22cbf10
    void reserve(uint32_t count);
    // XP2 declaration 0x22cbf30
    uint32_t size() const;
    // XP2 declaration 0x22cbf40
    void push_back(GameCore::Definition::Feature_Remove * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_Remove *, std::__1::allocator<GameCore::Definition::Feature_Remove *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">> {
public:
    // XP2 declaration 0x2246ad0
    DefinitionCollection();
    // XP2 declaration 0x2249270
    ~DefinitionCollection();
    // XP2 declaration 0x22935c0
    const GameCore::Definition::Feature_YieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2293a10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::iterator"> begin();
    // XP2 declaration 0x2293a20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::iterator"> end();
    // XP2 declaration 0x22a0b40
    void clear();
    // XP2 declaration 0x22cd260
    void reserve(uint32_t count);
    // XP2 declaration 0x22cd280
    uint32_t size() const;
    // XP2 declaration 0x22cd290
    void push_back(GameCore::Definition::Feature_YieldChange * value);
    // XP2 declaration 0x2bf6a20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::const_iterator"> begin() const;
    // XP2 declaration 0x2bf6a30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_YieldChange *, std::__1::allocator<GameCore::Definition::Feature_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">> {
public:
    // XP2 declaration 0x2246b00
    DefinitionCollection();
    // XP2 declaration 0x2249210
    ~DefinitionCollection();
    // XP2 declaration 0x22941b0
    const GameCore::Definition::GameSpeed_Duration * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0c90
    void clear();
    // XP2 declaration 0x22ce5b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ce5d0
    uint32_t size() const;
    // XP2 declaration 0x22ce5e0
    void push_back(GameCore::Definition::GameSpeed_Duration * value);
    // XP2 declaration 0x231c120
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::iterator"> begin();
    // XP2 declaration 0x231c130
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Duration>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GameSpeed_Duration *, std::__1::allocator<GameCore::Definition::GameSpeed_Duration *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">> {
public:
    // XP2 declaration 0x2246b20
    DefinitionCollection();
    // XP2 declaration 0x22491d0
    ~DefinitionCollection();
    // XP2 declaration 0x2293e10
    const GameCore::Definition::GameSpeed_Turn * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2294530
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::iterator"> begin();
    // XP2 declaration 0x2294540
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GameSpeed_Turn>::iterator"> end();
    // XP2 declaration 0x22a0d70
    void clear();
    // XP2 declaration 0x22cf0e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cf100
    uint32_t size() const;
    // XP2 declaration 0x22cf110
    void push_back(GameCore::Definition::GameSpeed_Turn * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GameSpeed_Turn *, std::__1::allocator<GameCore::Definition::GameSpeed_Turn *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">> {
public:
    // XP2 declaration 0x2246b80
    DefinitionCollection();
    // XP2 declaration 0x2249110
    ~DefinitionCollection();
    // XP2 declaration 0x22949d0
    const GameCore::Definition::Government_SlotCount * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2294e30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::iterator"> begin();
    // XP2 declaration 0x2294e40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Government_SlotCount>::iterator"> end();
    // XP2 declaration 0x22a1010
    void clear();
    // XP2 declaration 0x22d1cb0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d1cd0
    uint32_t size() const;
    // XP2 declaration 0x22d1ce0
    void push_back(GameCore::Definition::Government_SlotCount * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Government_SlotCount *, std::__1::allocator<GameCore::Definition::Government_SlotCount *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorModifiers">> {
public:
    // XP2 declaration 0x2246c00
    DefinitionCollection();
    // XP2 declaration 0x2249010
    ~DefinitionCollection();
    // XP2 declaration 0x22a1390
    void clear();
    // XP2 declaration 0x22d58a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d58c0
    uint32_t size() const;
    // XP2 declaration 0x22d58d0
    void push_back(GameCore::Definition::GovernorModifiers * value);
    // XP2 declaration 0x231c5a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::iterator"> begin();
    // XP2 declaration 0x231c5b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorModifiers>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorModifiers *, std::__1::allocator<GameCore::Definition::GovernorModifiers *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionModifier">> {
public:
    // XP2 declaration 0x2246c30
    DefinitionCollection();
    // XP2 declaration 0x2248fb0
    ~DefinitionCollection();
    // XP2 declaration 0x2295a60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::iterator"> begin();
    // XP2 declaration 0x2295a70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::iterator"> end();
    // XP2 declaration 0x22a14e0
    void clear();
    // XP2 declaration 0x22d6be0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d6c10
    void push_back(GameCore::Definition::GovernorPromotionModifier * value);
    // XP2 declaration 0x242fa60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::const_iterator"> begin() const;
    // XP2 declaration 0x242fa70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionModifier>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotionModifier *, std::__1::allocator<GameCore::Definition::GovernorPromotionModifier *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionPrereq">> {
public:
    // XP2 declaration 0x2246c40
    DefinitionCollection();
    // XP2 declaration 0x2248f90
    ~DefinitionCollection();
    // XP2 declaration 0x22a1550
    void clear();
    // XP2 declaration 0x22d6ee0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d6f00
    uint32_t size() const;
    // XP2 declaration 0x22d6f10
    void push_back(GameCore::Definition::GovernorPromotionPrereq * value);
    // XP2 declaration 0x231c660
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::iterator"> begin();
    // XP2 declaration 0x231c670
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionPrereq>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotionPrereq *, std::__1::allocator<GameCore::Definition::GovernorPromotionPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorPromotionSet">> {
public:
    // XP2 declaration 0x2246c50
    DefinitionCollection();
    // XP2 declaration 0x2248f70
    ~DefinitionCollection();
    // XP2 declaration 0x22a15c0
    void clear();
    // XP2 declaration 0x22d71e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d7200
    uint32_t size() const;
    // XP2 declaration 0x22d7210
    void push_back(GameCore::Definition::GovernorPromotionSet * value);
    // XP2 declaration 0x231c690
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::iterator"> begin();
    // XP2 declaration 0x231c6a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorPromotionSet>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotionSet *, std::__1::allocator<GameCore::Definition::GovernorPromotionSet *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GovernorReplace">> {
public:
    // XP2 declaration 0x2246c60
    DefinitionCollection();
    // XP2 declaration 0x2248f50
    ~DefinitionCollection();
    // XP2 declaration 0x2295ac0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::iterator"> begin();
    // XP2 declaration 0x2295ad0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::iterator"> end();
    // XP2 declaration 0x22a1630
    void clear();
    // XP2 declaration 0x22d74e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d7510
    void push_back(GameCore::Definition::GovernorReplace * value);
    // XP2 declaration 0x2b0d590
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::const_iterator"> begin() const;
    // XP2 declaration 0x2b0d5a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorReplace *, std::__1::allocator<GameCore::Definition::GovernorReplace *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWorkModifier">> {
public:
    // XP2 declaration 0x2246ce0
    DefinitionCollection();
    // XP2 declaration 0x2248e50
    ~DefinitionCollection();
    // XP2 declaration 0x22a19b0
    void clear();
    // XP2 declaration 0x22da6a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22da6c0
    uint32_t size() const;
    // XP2 declaration 0x22da6d0
    void push_back(GameCore::Definition::GreatWorkModifier * value);
    // XP2 declaration 0x231c860
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::iterator"> begin();
    // XP2 declaration 0x231c870
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWorkModifier>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWorkModifier *, std::__1::allocator<GameCore::Definition::GreatWorkModifier *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_ValidSubType">> {
public:
    // XP2 declaration 0x205add0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::const_iterator"> begin() const;
    // XP2 declaration 0x205ade0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::const_iterator"> end() const;
    // XP2 declaration 0x2246cc0
    DefinitionCollection();
    // XP2 declaration 0x2248e90
    ~DefinitionCollection();
    // XP2 declaration 0x2296910
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::iterator"> begin();
    // XP2 declaration 0x2296920
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_ValidSubType>::iterator"> end();
    // XP2 declaration 0x22a18d0
    void clear();
    // XP2 declaration 0x22da0a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22da0c0
    uint32_t size() const;
    // XP2 declaration 0x22da0d0
    void push_back(GameCore::Definition::GreatWork_ValidSubType * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork_ValidSubType *, std::__1::allocator<GameCore::Definition::GreatWork_ValidSubType *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">> {
public:
    // XP2 declaration 0x2246cd0
    DefinitionCollection();
    // XP2 declaration 0x2248e70
    ~DefinitionCollection();
    // XP2 declaration 0x2296510
    const GameCore::Definition::GreatWork_YieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2296a00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::iterator"> begin();
    // XP2 declaration 0x2296a10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::GreatWork_YieldChange>::iterator"> end();
    // XP2 declaration 0x22a1940
    void clear();
    // XP2 declaration 0x22da3a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22da3c0
    uint32_t size() const;
    // XP2 declaration 0x22da3d0
    void push_back(GameCore::Definition::GreatWork_YieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork_YieldChange *, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassProgression">> {
public:
    // XP2 declaration 0x2246d40
    DefinitionCollection();
    // XP2 declaration 0x2248d90
    ~DefinitionCollection();
    // XP2 declaration 0x2296ae0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::iterator"> begin();
    // XP2 declaration 0x2296af0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::iterator"> end();
    // XP2 declaration 0x22a1c50
    void clear();
    // XP2 declaration 0x22dd270
    void reserve(uint32_t count);
    // XP2 declaration 0x22dd290
    uint32_t size() const;
    // XP2 declaration 0x22dd2a0
    void push_back(GameCore::Definition::HeroClassProgression * value);
    // XP2 declaration 0x265ae60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::const_iterator"> begin() const;
    // XP2 declaration 0x265ae70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassProgression>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::HeroClassProgression *, std::__1::allocator<GameCore::Definition::HeroClassProgression *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::HeroClassUnitCommand">> {
public:
    // XP2 declaration 0x2246d50
    DefinitionCollection();
    // XP2 declaration 0x2248d70
    ~DefinitionCollection();
    // XP2 declaration 0x2296b90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::iterator"> begin();
    // XP2 declaration 0x2296ba0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::iterator"> end();
    // XP2 declaration 0x22a1cc0
    void clear();
    // XP2 declaration 0x22dd570
    void reserve(uint32_t count);
    // XP2 declaration 0x22dd590
    uint32_t size() const;
    // XP2 declaration 0x22dd5a0
    void push_back(GameCore::Definition::HeroClassUnitCommand * value);
    // XP2 declaration 0x265b310
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::const_iterator"> begin() const;
    // XP2 declaration 0x265b320
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::HeroClassUnitCommand *, std::__1::allocator<GameCore::Definition::HeroClassUnitCommand *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">> {
public:
    // XP2 declaration 0x2246d70
    DefinitionCollection();
    // XP2 declaration 0x2248d30
    ~DefinitionCollection();
    // XP2 declaration 0x2296ca0
    const GameCore::Definition::Improvement_Adjacency * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22989f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::iterator"> begin();
    // XP2 declaration 0x2298a00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency>::iterator"> end();
    // XP2 declaration 0x22a1da0
    void clear();
    // XP2 declaration 0x22de080
    void reserve(uint32_t count);
    // XP2 declaration 0x22de0a0
    uint32_t size() const;
    // XP2 declaration 0x22de0b0
    void push_back(GameCore::Definition::Improvement_Adjacency * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_Adjacency *, std::__1::allocator<GameCore::Definition::Improvement_Adjacency *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">> {
public:
    // XP2 declaration 0x2246d80
    DefinitionCollection();
    // XP2 declaration 0x2248d10
    ~DefinitionCollection();
    // XP2 declaration 0x2297020
    const GameCore::Definition::Improvement_BonusYieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298a40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::iterator"> begin();
    // XP2 declaration 0x2298a50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange>::iterator"> end();
    // XP2 declaration 0x22a1e10
    void clear();
    // XP2 declaration 0x22de380
    void reserve(uint32_t count);
    // XP2 declaration 0x22de3a0
    uint32_t size() const;
    // XP2 declaration 0x22de3b0
    void push_back(GameCore::Definition::Improvement_BonusYieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_BonusYieldChange *, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">> {
public:
    // XP2 declaration 0x2246d90
    DefinitionCollection();
    // XP2 declaration 0x2248cf0
    ~DefinitionCollection();
    // XP2 declaration 0x22973a0
    const GameCore::Definition::Improvement_InvalidAdjacentFeature * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298b20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::iterator"> begin();
    // XP2 declaration 0x2298b30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::iterator"> end();
    // XP2 declaration 0x22a1e80
    void clear();
    // XP2 declaration 0x22de680
    void reserve(uint32_t count);
    // XP2 declaration 0x22de6a0
    uint32_t size() const;
    // XP2 declaration 0x22de6b0
    void push_back(GameCore::Definition::Improvement_InvalidAdjacentFeature * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_InvalidAdjacentFeature *, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">> {
public:
    // XP2 declaration 0x2246dc0
    DefinitionCollection();
    // XP2 declaration 0x2248c90
    ~DefinitionCollection();
    // XP2 declaration 0x22977e0
    const GameCore::Definition::Improvement_ValidAdjacentResource * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298c50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::iterator"> begin();
    // XP2 declaration 0x2298c60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::iterator"> end();
    // XP2 declaration 0x22a1fd0
    void clear();
    // XP2 declaration 0x22df9e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22dfa00
    uint32_t size() const;
    // XP2 declaration 0x22dfa10
    void push_back(GameCore::Definition::Improvement_ValidAdjacentResource * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentResource *, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">> {
public:
    // XP2 declaration 0x2246dd0
    DefinitionCollection();
    // XP2 declaration 0x2248c70
    ~DefinitionCollection();
    // XP2 declaration 0x2297b60
    const GameCore::Definition::Improvement_ValidAdjacentTerrain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298cd0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::iterator"> begin();
    // XP2 declaration 0x2298ce0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::iterator"> end();
    // XP2 declaration 0x22a2040
    void clear();
    // XP2 declaration 0x22dfce0
    void reserve(uint32_t count);
    // XP2 declaration 0x22dfd00
    uint32_t size() const;
    // XP2 declaration 0x22dfd10
    void push_back(GameCore::Definition::Improvement_ValidAdjacentTerrain * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentTerrain *, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">> {
public:
    // XP2 declaration 0x2246de0
    DefinitionCollection();
    // XP2 declaration 0x2248c50
    ~DefinitionCollection();
    // XP2 declaration 0x2297ee0
    const GameCore::Definition::Improvement_ValidBuildUnit * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298d50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::iterator"> begin();
    // XP2 declaration 0x2298d60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit>::iterator"> end();
    // XP2 declaration 0x22a20b0
    void clear();
    // XP2 declaration 0x22dffe0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e0000
    uint32_t size() const;
    // XP2 declaration 0x22e0010
    void push_back(GameCore::Definition::Improvement_ValidBuildUnit * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_ValidBuildUnit *, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidFeature">> {
public:
    // XP2 declaration 0x2246df0
    DefinitionCollection();
    // XP2 declaration 0x2248c30
    ~DefinitionCollection();
    // XP2 declaration 0x2298da0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::iterator"> begin();
    // XP2 declaration 0x2298db0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::iterator"> end();
    // XP2 declaration 0x22a2120
    void clear();
    // XP2 declaration 0x22e02e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e0300
    uint32_t size() const;
    // XP2 declaration 0x22e0310
    void push_back(GameCore::Definition::Improvement_ValidFeature * value);
    // XP2 declaration 0x2a3e4b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::const_iterator"> begin() const;
    // XP2 declaration 0x2a3e4c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidFeature>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_ValidFeature *, std::__1::allocator<GameCore::Definition::Improvement_ValidFeature *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">> {
public:
    // XP2 declaration 0x2246e00
    DefinitionCollection();
    // XP2 declaration 0x2248c10
    ~DefinitionCollection();
    // XP2 declaration 0x2298290
    const GameCore::Definition::Improvement_ValidResource * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298e60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::iterator"> begin();
    // XP2 declaration 0x2298e70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource>::iterator"> end();
    // XP2 declaration 0x22a2190
    void clear();
    // XP2 declaration 0x22e05e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e0600
    uint32_t size() const;
    // XP2 declaration 0x22e0610
    void push_back(GameCore::Definition::Improvement_ValidResource * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_ValidResource *, std::__1::allocator<GameCore::Definition::Improvement_ValidResource *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">> {
public:
    // XP2 declaration 0x2246e10
    DefinitionCollection();
    // XP2 declaration 0x2248bf0
    ~DefinitionCollection();
    // XP2 declaration 0x2298ee0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::iterator"> begin();
    // XP2 declaration 0x2298ef0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::iterator"> end();
    // XP2 declaration 0x22a2200
    void clear();
    // XP2 declaration 0x22e08e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e0900
    uint32_t size() const;
    // XP2 declaration 0x22e0910
    void push_back(GameCore::Definition::Improvement_ValidTerrain * value);
    // XP2 declaration 0x2322860
    const GameCore::Definition::Improvement_ValidTerrain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2a3e130
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator"> begin() const;
    // XP2 declaration 0x2a3e140
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_ValidTerrain *, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">> {
public:
    // XP2 declaration 0x2246e30
    DefinitionCollection();
    // XP2 declaration 0x2248bb0
    ~DefinitionCollection();
    // XP2 declaration 0x2298640
    const GameCore::Definition::Improvement_YieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298fd0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::iterator"> begin();
    // XP2 declaration 0x2298fe0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange>::iterator"> end();
    // XP2 declaration 0x22a22e0
    void clear();
    // XP2 declaration 0x22e1410
    void reserve(uint32_t count);
    // XP2 declaration 0x22e1430
    uint32_t size() const;
    // XP2 declaration 0x22e1440
    void push_back(GameCore::Definition::Improvement_YieldChange * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_YieldChange *, std::__1::allocator<GameCore::Definition::Improvement_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Kind">> {
public:
    // XP2 declaration 0x2246e50
    DefinitionCollection();
    // XP2 declaration 0x2248b70
    ~DefinitionCollection();
    // XP2 declaration 0x22a23c0
    void clear();
    // XP2 declaration 0x22e1f40
    void reserve(uint32_t count);
    // XP2 declaration 0x22e1f60
    uint32_t size() const;
    // XP2 declaration 0x22e1f70
    void push_back(GameCore::Definition::Kind * value);
    // XP2 declaration 0x231cc60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::iterator"> begin();
    // XP2 declaration 0x231cc70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Kind>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Kind *, std::__1::allocator<GameCore::Definition::Kind *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::LeaderTrait">> {
public:
    // XP2 declaration 0x2246e80
    DefinitionCollection();
    // XP2 declaration 0x2248b10
    ~DefinitionCollection();
    // XP2 declaration 0x22a2510
    void clear();
    // XP2 declaration 0x22e3290
    void reserve(uint32_t count);
    // XP2 declaration 0x22e32b0
    uint32_t size() const;
    // XP2 declaration 0x22e32c0
    void push_back(GameCore::Definition::LeaderTrait * value);
    // XP2 declaration 0x231cd30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::iterator"> begin();
    // XP2 declaration 0x231cd40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::LeaderTrait>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::LeaderTrait *, std::__1::allocator<GameCore::Definition::LeaderTrait *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">> {
public:
    // XP2 declaration 0x2246ea0
    DefinitionCollection();
    // XP2 declaration 0x2248ad0
    ~DefinitionCollection();
    // XP2 declaration 0x2291300
    const GameCore::Definition::MajorStartingUnit * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22997e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::iterator"> begin();
    // XP2 declaration 0x22997f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit>::iterator"> end();
    // XP2 declaration 0x22a25f0
    void clear();
    // XP2 declaration 0x22e3dc0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e3de0
    uint32_t size() const;
    // XP2 declaration 0x22e3df0
    void push_back(GameCore::Definition::MajorStartingUnit * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MajorStartingUnit *, std::__1::allocator<GameCore::Definition::MajorStartingUnit *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">> {
public:
    // XP2 declaration 0x2246ec0
    DefinitionCollection();
    // XP2 declaration 0x2248a90
    ~DefinitionCollection();
    // XP2 declaration 0x22998c0
    const GameCore::Definition::Map_GreatPersonClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2299c40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::iterator"> begin();
    // XP2 declaration 0x2299c50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass>::iterator"> end();
    // XP2 declaration 0x22a26d0
    void clear();
    // XP2 declaration 0x22e48f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e4910
    uint32_t size() const;
    // XP2 declaration 0x22e4920
    void push_back(GameCore::Definition::Map_GreatPersonClass * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Map_GreatPersonClass *, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::MomentIllustration">> {
public:
    // XP2 declaration 0x2246f20
    DefinitionCollection();
    // XP2 declaration 0x22489d0
    ~DefinitionCollection();
    // XP2 declaration 0x22a2970
    void clear();
    // XP2 declaration 0x22e74c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e74e0
    uint32_t size() const;
    // XP2 declaration 0x22e74f0
    void push_back(GameCore::Definition::MomentIllustration * value);
    // XP2 declaration 0x231cfe0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::iterator"> begin();
    // XP2 declaration 0x231cff0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MomentIllustration>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MomentIllustration *, std::__1::allocator<GameCore::Definition::MomentIllustration *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">> {
public:
    // XP2 declaration 0x2246f50
    DefinitionCollection();
    // XP2 declaration 0x2248970
    ~DefinitionCollection();
    // XP2 declaration 0x2285440
    const GameCore::Definition::MutuallyExclusiveBuilding * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2299e00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::iterator"> begin();
    // XP2 declaration 0x2299e10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>::iterator"> end();
    // XP2 declaration 0x22a2ac0
    void clear();
    // XP2 declaration 0x22e8820
    void reserve(uint32_t count);
    // XP2 declaration 0x22e8840
    uint32_t size() const;
    // XP2 declaration 0x22e8850
    void push_back(GameCore::Definition::MutuallyExclusiveBuilding * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MutuallyExclusiveBuilding *, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">> {
public:
    // XP2 declaration 0x2246f60
    DefinitionCollection();
    // XP2 declaration 0x2248950
    ~DefinitionCollection();
    // XP2 declaration 0x228eab0
    const GameCore::Definition::MutuallyExclusiveDistrict * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2299e80
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::iterator"> begin();
    // XP2 declaration 0x2299e90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>::iterator"> end();
    // XP2 declaration 0x22a2b30
    void clear();
    // XP2 declaration 0x22e8b20
    void reserve(uint32_t count);
    // XP2 declaration 0x22e8b40
    uint32_t size() const;
    // XP2 declaration 0x22e8b50
    void push_back(GameCore::Definition::MutuallyExclusiveDistrict * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MutuallyExclusiveDistrict *, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedDesertCivilization">> {
public:
    // XP2 declaration 0x2246f80
    DefinitionCollection();
    // XP2 declaration 0x2248910
    ~DefinitionCollection();
    // XP2 declaration 0x2299f60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::iterator"> begin();
    // XP2 declaration 0x2299f70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::iterator"> end();
    // XP2 declaration 0x22a2c10
    void clear();
    // XP2 declaration 0x22e9650
    void reserve(uint32_t count);
    // XP2 declaration 0x22e9670
    uint32_t size() const;
    // XP2 declaration 0x22e9680
    void push_back(GameCore::Definition::NamedDesertCivilization * value);
    // XP2 declaration 0x2df2a50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2a60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedDesertCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedDesertCivilization *, std::__1::allocator<GameCore::Definition::NamedDesertCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedLakeCivilization">> {
public:
    // XP2 declaration 0x2246fa0
    DefinitionCollection();
    // XP2 declaration 0x22488d0
    ~DefinitionCollection();
    // XP2 declaration 0x229a070
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::iterator"> begin();
    // XP2 declaration 0x229a080
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::iterator"> end();
    // XP2 declaration 0x22a2cf0
    void clear();
    // XP2 declaration 0x22ea180
    void reserve(uint32_t count);
    // XP2 declaration 0x22ea1a0
    uint32_t size() const;
    // XP2 declaration 0x22ea1b0
    void push_back(GameCore::Definition::NamedLakeCivilization * value);
    // XP2 declaration 0x2df2cb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2cc0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedLakeCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedLakeCivilization *, std::__1::allocator<GameCore::Definition::NamedLakeCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedMountainCivilization">> {
public:
    // XP2 declaration 0x2246fc0
    DefinitionCollection();
    // XP2 declaration 0x2248890
    ~DefinitionCollection();
    // XP2 declaration 0x229a180
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::iterator"> begin();
    // XP2 declaration 0x229a190
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::iterator"> end();
    // XP2 declaration 0x22a2dd0
    void clear();
    // XP2 declaration 0x22eacb0
    void reserve(uint32_t count);
    // XP2 declaration 0x22eacd0
    uint32_t size() const;
    // XP2 declaration 0x22eace0
    void push_back(GameCore::Definition::NamedMountainCivilization * value);
    // XP2 declaration 0x2df2b80
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2b90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedMountainCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedMountainCivilization *, std::__1::allocator<GameCore::Definition::NamedMountainCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedOceanCivilization">> {
public:
    // XP2 declaration 0x2246fe0
    DefinitionCollection();
    // XP2 declaration 0x2248850
    ~DefinitionCollection();
    // XP2 declaration 0x229a290
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::iterator"> begin();
    // XP2 declaration 0x229a2a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::iterator"> end();
    // XP2 declaration 0x22a2eb0
    void clear();
    // XP2 declaration 0x22eb7e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22eb800
    uint32_t size() const;
    // XP2 declaration 0x22eb810
    void push_back(GameCore::Definition::NamedOceanCivilization * value);
    // XP2 declaration 0x2df2df0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2e00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedOceanCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedOceanCivilization *, std::__1::allocator<GameCore::Definition::NamedOceanCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedRiverCivilization">> {
public:
    // XP2 declaration 0x2247000
    DefinitionCollection();
    // XP2 declaration 0x2248810
    ~DefinitionCollection();
    // XP2 declaration 0x229a3a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::iterator"> begin();
    // XP2 declaration 0x229a3b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::iterator"> end();
    // XP2 declaration 0x22a2f90
    void clear();
    // XP2 declaration 0x22ec310
    void reserve(uint32_t count);
    // XP2 declaration 0x22ec330
    uint32_t size() const;
    // XP2 declaration 0x22ec340
    void push_back(GameCore::Definition::NamedRiverCivilization * value);
    // XP2 declaration 0x2dea220
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2dea230
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedRiverCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedRiverCivilization *, std::__1::allocator<GameCore::Definition::NamedRiverCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedSeaCivilization">> {
public:
    // XP2 declaration 0x2247020
    DefinitionCollection();
    // XP2 declaration 0x22487d0
    ~DefinitionCollection();
    // XP2 declaration 0x229a4b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::iterator"> begin();
    // XP2 declaration 0x229a4c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::iterator"> end();
    // XP2 declaration 0x22a3070
    void clear();
    // XP2 declaration 0x22ece40
    void reserve(uint32_t count);
    // XP2 declaration 0x22ece60
    uint32_t size() const;
    // XP2 declaration 0x22ece70
    void push_back(GameCore::Definition::NamedSeaCivilization * value);
    // XP2 declaration 0x2df2f30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2f40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedSeaCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedSeaCivilization *, std::__1::allocator<GameCore::Definition::NamedSeaCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::NamedVolcanoCivilization">> {
public:
    // XP2 declaration 0x2247040
    DefinitionCollection();
    // XP2 declaration 0x2248790
    ~DefinitionCollection();
    // XP2 declaration 0x229a5c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::iterator"> begin();
    // XP2 declaration 0x229a5d0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::iterator"> end();
    // XP2 declaration 0x22a3150
    void clear();
    // XP2 declaration 0x22ed970
    void reserve(uint32_t count);
    // XP2 declaration 0x22ed990
    uint32_t size() const;
    // XP2 declaration 0x22ed9a0
    void push_back(GameCore::Definition::NamedVolcanoCivilization * value);
    // XP2 declaration 0x2dd9630
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2dd9640
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::NamedVolcanoCivilization>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedVolcanoCivilization *, std::__1::allocator<GameCore::Definition::NamedVolcanoCivilization *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ObsoletePolicy">> {
public:
    // XP2 declaration 0x2247070
    DefinitionCollection();
    // XP2 declaration 0x2248730
    ~DefinitionCollection();
    // XP2 declaration 0x229a670
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::iterator"> begin();
    // XP2 declaration 0x229a680
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::iterator"> end();
    // XP2 declaration 0x22a32a0
    void clear();
    // XP2 declaration 0x22eecd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22eecf0
    uint32_t size() const;
    // XP2 declaration 0x22eed00
    void push_back(GameCore::Definition::ObsoletePolicy * value);
    // XP2 declaration 0x2a80fa0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::const_iterator"> begin() const;
    // XP2 declaration 0x2a80fb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ObsoletePolicy *, std::__1::allocator<GameCore::Definition::ObsoletePolicy *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::PolicyModifier">> {
public:
    // XP2 declaration 0x22470c0
    DefinitionCollection();
    // XP2 declaration 0x2248690
    ~DefinitionCollection();
    // XP2 declaration 0x229a750
    const GameCore::Definition::PolicyModifier * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a34d0
    void clear();
    // XP2 declaration 0x22f0b20
    void reserve(uint32_t count);
    // XP2 declaration 0x22f0b40
    uint32_t size() const;
    // XP2 declaration 0x22f0b50
    void push_back(GameCore::Definition::PolicyModifier * value);
    // XP2 declaration 0x231d500
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::iterator"> begin();
    // XP2 declaration 0x231d510
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::PolicyModifier *, std::__1::allocator<GameCore::Definition::PolicyModifier *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Policy_GovernmentExclusive_XP2">> {
public:
    // XP2 declaration 0x22470a0
    DefinitionCollection();
    // XP2 declaration 0x22486d0
    ~DefinitionCollection();
    // XP2 declaration 0x22a33f0
    void clear();
    // XP2 declaration 0x22f0000
    void reserve(uint32_t count);
    // XP2 declaration 0x22f0020
    uint32_t size() const;
    // XP2 declaration 0x22f0030
    void push_back(GameCore::Definition::Policy_GovernmentExclusive_XP2 * value);
    // XP2 declaration 0x231d490
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::iterator"> begin();
    // XP2 declaration 0x231d4a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::iterator"> end();
    // XP2 declaration 0x2a80ef0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x2a80f00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Policy_GovernmentExclusive_XP2>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Policy_GovernmentExclusive_XP2 *, std::__1::allocator<GameCore::Definition::Policy_GovernmentExclusive_XP2 *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::PrevailingWind">> {
public:
    // XP2 declaration 0x22470d0
    DefinitionCollection();
    // XP2 declaration 0x2248670
    ~DefinitionCollection();
    // XP2 declaration 0x22a3540
    void clear();
    // XP2 declaration 0x22f0e20
    void reserve(uint32_t count);
    // XP2 declaration 0x22f0e40
    uint32_t size() const;
    // XP2 declaration 0x22f0e50
    void push_back(GameCore::Definition::PrevailingWind * value);
    // XP2 declaration 0x231d530
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::iterator"> begin();
    // XP2 declaration 0x231d540
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::iterator"> end();
    // XP2 declaration 0x29747e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::const_iterator"> begin() const;
    // XP2 declaration 0x29747f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::PrevailingWind>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::PrevailingWind *, std::__1::allocator<GameCore::Definition::PrevailingWind *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">> {
public:
    // XP2 declaration 0x2247160
    DefinitionCollection();
    // XP2 declaration 0x2248550
    ~DefinitionCollection();
    // XP2 declaration 0x229ac10
    const GameCore::Definition::ProjectPrereq * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229b7e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator"> begin();
    // XP2 declaration 0x229b7f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator"> end();
    // XP2 declaration 0x22a3930
    void clear();
    // XP2 declaration 0x22f3da0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f3dc0
    uint32_t size() const;
    // XP2 declaration 0x22f3dd0
    void push_back(GameCore::Definition::ProjectPrereq * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ProjectPrereq *, std::__1::allocator<GameCore::Definition::ProjectPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">> {
public:
    // XP2 declaration 0x22470f0
    DefinitionCollection();
    // XP2 declaration 0x2248630
    ~DefinitionCollection();
    // XP2 declaration 0x229b860
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::iterator"> begin();
    // XP2 declaration 0x229b870
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::iterator"> end();
    // XP2 declaration 0x229ba30
    const GameCore::Definition::Project_BuildingCost * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a3620
    void clear();
    // XP2 declaration 0x22f1930
    void reserve(uint32_t count);
    // XP2 declaration 0x22f1950
    uint32_t size() const;
    // XP2 declaration 0x22f1960
    void push_back(GameCore::Definition::Project_BuildingCost * value);
    // XP2 declaration 0x285fd70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::const_iterator"> begin() const;
    // XP2 declaration 0x285fd80
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_BuildingCost *, std::__1::allocator<GameCore::Definition::Project_BuildingCost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">> {
public:
    // XP2 declaration 0x2247100
    DefinitionCollection();
    // XP2 declaration 0x2248610
    ~DefinitionCollection();
    // XP2 declaration 0x229af90
    const GameCore::Definition::Project_GreatPersonPoint * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229b8f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator"> begin();
    // XP2 declaration 0x229b900
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator"> end();
    // XP2 declaration 0x22a3690
    void clear();
    // XP2 declaration 0x22f1c30
    void reserve(uint32_t count);
    // XP2 declaration 0x22f1c50
    uint32_t size() const;
    // XP2 declaration 0x22f1c60
    void push_back(GameCore::Definition::Project_GreatPersonPoint * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_GreatPersonPoint *, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Project_ResourceCost">> {
public:
    // XP2 declaration 0x2247120
    DefinitionCollection();
    // XP2 declaration 0x22485d0
    ~DefinitionCollection();
    // XP2 declaration 0x229b970
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator"> begin();
    // XP2 declaration 0x229b980
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator"> end();
    // XP2 declaration 0x22a3770
    void clear();
    // XP2 declaration 0x22f2760
    void reserve(uint32_t count);
    // XP2 declaration 0x22f2780
    uint32_t size() const;
    // XP2 declaration 0x22f2790
    void push_back(GameCore::Definition::Project_ResourceCost * value);
    // XP2 declaration 0x285f670
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator"> begin() const;
    // XP2 declaration 0x285f680
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_ResourceCost *, std::__1::allocator<GameCore::Definition::Project_ResourceCost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">> {
public:
    // XP2 declaration 0x2247150
    DefinitionCollection();
    // XP2 declaration 0x2248570
    ~DefinitionCollection();
    // XP2 declaration 0x229b460
    const GameCore::Definition::Project_YieldConversion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229be30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator"> begin();
    // XP2 declaration 0x229be40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator"> end();
    // XP2 declaration 0x22a38c0
    void clear();
    // XP2 declaration 0x22f3aa0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f3ac0
    uint32_t size() const;
    // XP2 declaration 0x22f3ad0
    void push_back(GameCore::Definition::Project_YieldConversion * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_YieldConversion *, std::__1::allocator<GameCore::Definition::Project_YieldConversion *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaCivicTag">> {
public:
    // XP2 declaration 0x22471d0
    DefinitionCollection();
    // XP2 declaration 0x2248470
    ~DefinitionCollection();
    // XP2 declaration 0x22a3c40
    void clear();
    // XP2 declaration 0x22f71a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f71c0
    uint32_t size() const;
    // XP2 declaration 0x22f71d0
    void push_back(GameCore::Definition::RandomAgendaCivicTag * value);
    // XP2 declaration 0x231d900
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator"> begin();
    // XP2 declaration 0x231d910
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgendaCivicTag *, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomAgendaEraTag">> {
public:
    // XP2 declaration 0x22471e0
    DefinitionCollection();
    // XP2 declaration 0x2248450
    ~DefinitionCollection();
    // XP2 declaration 0x22a3cb0
    void clear();
    // XP2 declaration 0x22f74a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f74c0
    uint32_t size() const;
    // XP2 declaration 0x22f74d0
    void push_back(GameCore::Definition::RandomAgendaEraTag * value);
    // XP2 declaration 0x231d930
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator"> begin();
    // XP2 declaration 0x231d940
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgendaEraTag *, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">> {
public:
    // XP2 declaration 0x2247220
    DefinitionCollection();
    // XP2 declaration 0x22483d0
    ~DefinitionCollection();
    // XP2 declaration 0x229c800
    const GameCore::Definition::RandomEvent_Damage * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229d9b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator"> begin();
    // XP2 declaration 0x229d9c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator"> end();
    // XP2 declaration 0x22a3e70
    void clear();
    // XP2 declaration 0x22f9030
    void reserve(uint32_t count);
    // XP2 declaration 0x22f9050
    uint32_t size() const;
    // XP2 declaration 0x22f9060
    void push_back(GameCore::Definition::RandomEvent_Damage * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_Damage *, std::__1::allocator<GameCore::Definition::RandomEvent_Damage *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_DamagedUnit">> {
public:
    // XP2 declaration 0x2247230
    DefinitionCollection();
    // XP2 declaration 0x22483b0
    ~DefinitionCollection();
    // XP2 declaration 0x22a3ee0
    void clear();
    // XP2 declaration 0x22f9330
    void reserve(uint32_t count);
    // XP2 declaration 0x22f9350
    uint32_t size() const;
    // XP2 declaration 0x22f9360
    void push_back(GameCore::Definition::RandomEvent_DamagedUnit * value);
    // XP2 declaration 0x231da30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator"> begin();
    // XP2 declaration 0x231da40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator"> end();
    // XP2 declaration 0x2a13930
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator"> begin() const;
    // XP2 declaration 0x2a13940
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_DamagedUnit *, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Feature">> {
public:
    // XP2 declaration 0x2247240
    DefinitionCollection();
    // XP2 declaration 0x2248390
    ~DefinitionCollection();
    // XP2 declaration 0x22a3f50
    void clear();
    // XP2 declaration 0x22f9630
    void reserve(uint32_t count);
    // XP2 declaration 0x22f9650
    uint32_t size() const;
    // XP2 declaration 0x22f9660
    void push_back(GameCore::Definition::RandomEvent_Feature * value);
    // XP2 declaration 0x231da60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator"> begin();
    // XP2 declaration 0x231da70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator"> end();
    // XP2 declaration 0x29749b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator"> begin() const;
    // XP2 declaration 0x29749c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_Feature *, std::__1::allocator<GameCore::Definition::RandomEvent_Feature *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">> {
public:
    // XP2 declaration 0x2247250
    DefinitionCollection();
    // XP2 declaration 0x2248370
    ~DefinitionCollection();
    // XP2 declaration 0x229cb80
    const GameCore::Definition::RandomEvent_Frequency * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a3fc0
    void clear();
    // XP2 declaration 0x22f9930
    void reserve(uint32_t count);
    // XP2 declaration 0x22f9950
    uint32_t size() const;
    // XP2 declaration 0x22f9960
    void push_back(GameCore::Definition::RandomEvent_Frequency * value);
    // XP2 declaration 0x231da90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator"> begin();
    // XP2 declaration 0x231daa0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_Frequency *, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_ImprovementPlacement">> {
public:
    // XP2 declaration 0x2247260
    DefinitionCollection();
    // XP2 declaration 0x2248350
    ~DefinitionCollection();
    // XP2 declaration 0x22a4030
    void clear();
    // XP2 declaration 0x22f9c30
    void reserve(uint32_t count);
    // XP2 declaration 0x22f9c50
    uint32_t size() const;
    // XP2 declaration 0x22f9c60
    void push_back(GameCore::Definition::RandomEvent_ImprovementPlacement * value);
    // XP2 declaration 0x231dac0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator"> begin();
    // XP2 declaration 0x231dad0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator"> end();
    // XP2 declaration 0x2974e20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator"> begin() const;
    // XP2 declaration 0x2974e30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_ImprovementPlacement *, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Notification">> {
public:
    // XP2 declaration 0x2247270
    DefinitionCollection();
    // XP2 declaration 0x2248330
    ~DefinitionCollection();
    // XP2 declaration 0x22a40a0
    void clear();
    // XP2 declaration 0x22f9f30
    void reserve(uint32_t count);
    // XP2 declaration 0x22f9f50
    uint32_t size() const;
    // XP2 declaration 0x22f9f60
    void push_back(GameCore::Definition::RandomEvent_Notification * value);
    // XP2 declaration 0x231daf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator"> begin();
    // XP2 declaration 0x231db00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator"> end();
    // XP2 declaration 0x2974c60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator"> begin() const;
    // XP2 declaration 0x2974c70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_Notification *, std::__1::allocator<GameCore::Definition::RandomEvent_Notification *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedBuilding">> {
public:
    // XP2 declaration 0x2247280
    DefinitionCollection();
    // XP2 declaration 0x2248310
    ~DefinitionCollection();
    // XP2 declaration 0x22a4110
    void clear();
    // XP2 declaration 0x22fa230
    void reserve(uint32_t count);
    // XP2 declaration 0x22fa250
    uint32_t size() const;
    // XP2 declaration 0x22fa260
    void push_back(GameCore::Definition::RandomEvent_PillagedBuilding * value);
    // XP2 declaration 0x231db20
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator"> begin();
    // XP2 declaration 0x231db30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator"> end();
    // XP2 declaration 0x2a138f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator"> begin() const;
    // XP2 declaration 0x2a13900
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_PillagedBuilding *, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedDistrict">> {
public:
    // XP2 declaration 0x2247290
    DefinitionCollection();
    // XP2 declaration 0x22482f0
    ~DefinitionCollection();
    // XP2 declaration 0x22a4180
    void clear();
    // XP2 declaration 0x22fa530
    void reserve(uint32_t count);
    // XP2 declaration 0x22fa550
    uint32_t size() const;
    // XP2 declaration 0x22fa560
    void push_back(GameCore::Definition::RandomEvent_PillagedDistrict * value);
    // XP2 declaration 0x231db50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator"> begin();
    // XP2 declaration 0x231db60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator"> end();
    // XP2 declaration 0x2a138b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator"> begin() const;
    // XP2 declaration 0x2a138c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_PillagedDistrict *, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">> {
public:
    // XP2 declaration 0x22472a0
    DefinitionCollection();
    // XP2 declaration 0x22482d0
    ~DefinitionCollection();
    // XP2 declaration 0x229cf30
    const GameCore::Definition::RandomEvent_PillagedImprovement * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a41f0
    void clear();
    // XP2 declaration 0x22fa830
    void reserve(uint32_t count);
    // XP2 declaration 0x22fa850
    uint32_t size() const;
    // XP2 declaration 0x22fa860
    void push_back(GameCore::Definition::RandomEvent_PillagedImprovement * value);
    // XP2 declaration 0x231db80
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator"> begin();
    // XP2 declaration 0x231db90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement *, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">> {
public:
    // XP2 declaration 0x22472b0
    DefinitionCollection();
    // XP2 declaration 0x22482b0
    ~DefinitionCollection();
    // XP2 declaration 0x229d2b0
    const GameCore::Definition::RandomEvent_Terrain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a4260
    void clear();
    // XP2 declaration 0x22fab30
    void reserve(uint32_t count);
    // XP2 declaration 0x22fab50
    uint32_t size() const;
    // XP2 declaration 0x22fab60
    void push_back(GameCore::Definition::RandomEvent_Terrain * value);
    // XP2 declaration 0x231dbb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator"> begin();
    // XP2 declaration 0x231dbc0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_Terrain *, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">> {
public:
    // XP2 declaration 0x22472c0
    DefinitionCollection();
    // XP2 declaration 0x2248290
    ~DefinitionCollection();
    // XP2 declaration 0x229d630
    const GameCore::Definition::RandomEvent_Yield * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a42d0
    void clear();
    // XP2 declaration 0x22fae30
    void reserve(uint32_t count);
    // XP2 declaration 0x22fae50
    uint32_t size() const;
    // XP2 declaration 0x22fae60
    void push_back(GameCore::Definition::RandomEvent_Yield * value);
    // XP2 declaration 0x231dbe0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator"> begin();
    // XP2 declaration 0x231dbf0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent_Yield *, std::__1::allocator<GameCore::Definition::RandomEvent_Yield *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">> {
public:
    // XP2 declaration 0x2247300
    DefinitionCollection();
    // XP2 declaration 0x2248210
    ~DefinitionCollection();
    // XP2 declaration 0x22a4490
    void clear();
    // XP2 declaration 0x22fc980
    void reserve(uint32_t count);
    // XP2 declaration 0x22fc9a0
    uint32_t size() const;
    // XP2 declaration 0x22fc9b0
    void push_back(GameCore::Definition::ResolutionEffect * value);
    // XP2 declaration 0x231dd30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator"> begin();
    // XP2 declaration 0x231dd40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator"> end();
    // XP2 declaration 0x231f500
    const GameCore::Definition::ResolutionEffect * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ResolutionEffect *, std::__1::allocator<GameCore::Definition::ResolutionEffect *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Distribution">> {
public:
    // XP2 declaration 0x2247340
    DefinitionCollection();
    // XP2 declaration 0x2248190
    ~DefinitionCollection();
    // XP2 declaration 0x22a4650
    void clear();
    // XP2 declaration 0x22fe4e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22fe500
    uint32_t size() const;
    // XP2 declaration 0x22fe510
    void push_back(GameCore::Definition::Resource_Distribution * value);
    // XP2 declaration 0x231de70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator"> begin();
    // XP2 declaration 0x231de80
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_Distribution *, std::__1::allocator<GameCore::Definition::Resource_Distribution *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">> {
public:
    // XP2 declaration 0x2247350
    DefinitionCollection();
    // XP2 declaration 0x2248170
    ~DefinitionCollection();
    // XP2 declaration 0x22a46c0
    void clear();
    // XP2 declaration 0x22fe7e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22fe800
    uint32_t size() const;
    // XP2 declaration 0x22fe810
    void push_back(GameCore::Definition::Resource_Harvest * value);
    // XP2 declaration 0x231dea0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator"> begin();
    // XP2 declaration 0x231deb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator"> end();
    // XP2 declaration 0x231f880
    const GameCore::Definition::Resource_Harvest * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_Harvest *, std::__1::allocator<GameCore::Definition::Resource_Harvest *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaLuxury">> {
public:
    // XP2 declaration 0x2247360
    DefinitionCollection();
    // XP2 declaration 0x2248150
    ~DefinitionCollection();
    // XP2 declaration 0x22a4730
    void clear();
    // XP2 declaration 0x22feae0
    void reserve(uint32_t count);
    // XP2 declaration 0x22feb00
    uint32_t size() const;
    // XP2 declaration 0x22feb10
    void push_back(GameCore::Definition::Resource_SeaLuxury * value);
    // XP2 declaration 0x231ded0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator"> begin();
    // XP2 declaration 0x231dee0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_SeaLuxury *, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_SeaStrategic">> {
public:
    // XP2 declaration 0x2247370
    DefinitionCollection();
    // XP2 declaration 0x2248130
    ~DefinitionCollection();
    // XP2 declaration 0x22a47a0
    void clear();
    // XP2 declaration 0x22fede0
    void reserve(uint32_t count);
    // XP2 declaration 0x22fee00
    uint32_t size() const;
    // XP2 declaration 0x22fee10
    void push_back(GameCore::Definition::Resource_SeaStrategic * value);
    // XP2 declaration 0x231df00
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator"> begin();
    // XP2 declaration 0x231df10
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_SeaStrategic *, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">> {
public:
    // XP2 declaration 0x2247380
    DefinitionCollection();
    // XP2 declaration 0x2248110
    ~DefinitionCollection();
    // XP2 declaration 0x22a4810
    void clear();
    // XP2 declaration 0x22ff0e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ff100
    uint32_t size() const;
    // XP2 declaration 0x22ff110
    void push_back(GameCore::Definition::Resource_TradeRouteYield * value);
    // XP2 declaration 0x231df30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator"> begin();
    // XP2 declaration 0x231df40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator"> end();
    // XP2 declaration 0x231fd50
    const GameCore::Definition::Resource_TradeRouteYield * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_TradeRouteYield *, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_ValidFeature">> {
public:
    // XP2 declaration 0x2247390
    DefinitionCollection();
    // XP2 declaration 0x22480f0
    ~DefinitionCollection();
    // XP2 declaration 0x22a4880
    void clear();
    // XP2 declaration 0x22ff3e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ff400
    uint32_t size() const;
    // XP2 declaration 0x22ff410
    void push_back(GameCore::Definition::Resource_ValidFeature * value);
    // XP2 declaration 0x231df60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator"> begin();
    // XP2 declaration 0x231df70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator"> end();
    // XP2 declaration 0x2d0cc40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator"> begin() const;
    // XP2 declaration 0x2d0cc50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_ValidFeature *, std::__1::allocator<GameCore::Definition::Resource_ValidFeature *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">> {
public:
    // XP2 declaration 0x22473a0
    DefinitionCollection();
    // XP2 declaration 0x22480d0
    ~DefinitionCollection();
    // XP2 declaration 0x22a48f0
    void clear();
    // XP2 declaration 0x22ff6e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ff700
    uint32_t size() const;
    // XP2 declaration 0x22ff710
    void push_back(GameCore::Definition::Resource_YieldChange * value);
    // XP2 declaration 0x231df90
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator"> begin();
    // XP2 declaration 0x231dfa0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator"> end();
    // XP2 declaration 0x2320100
    const GameCore::Definition::Resource_YieldChange * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_YieldChange *, std::__1::allocator<GameCore::Definition::Resource_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ResourceCost">> {
public:
    // XP2 declaration 0x22473e0
    DefinitionCollection();
    // XP2 declaration 0x2248050
    ~DefinitionCollection();
    // XP2 declaration 0x22a4ab0
    void clear();
    // XP2 declaration 0x2301270
    void reserve(uint32_t count);
    // XP2 declaration 0x2301290
    uint32_t size() const;
    // XP2 declaration 0x23012a0
    void push_back(GameCore::Definition::Route_ResourceCost * value);
    // XP2 declaration 0x231e0e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator"> begin();
    // XP2 declaration 0x231e0f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator"> end();
    // XP2 declaration 0x2dc5d50
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator"> begin() const;
    // XP2 declaration 0x2dc5d60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Route_ResourceCost *, std::__1::allocator<GameCore::Definition::Route_ResourceCost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">> {
public:
    // XP2 declaration 0x22473f0
    DefinitionCollection();
    // XP2 declaration 0x2248030
    ~DefinitionCollection();
    // XP2 declaration 0x22a4b20
    void clear();
    // XP2 declaration 0x2301570
    void reserve(uint32_t count);
    // XP2 declaration 0x2301590
    uint32_t size() const;
    // XP2 declaration 0x23015a0
    void push_back(GameCore::Definition::Route_ValidBuildUnit * value);
    // XP2 declaration 0x231e110
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator"> begin();
    // XP2 declaration 0x231e120
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator"> end();
    // XP2 declaration 0x2320630
    const GameCore::Definition::Route_ValidBuildUnit * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2d99290
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator"> begin() const;
    // XP2 declaration 0x2d992a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Route_ValidBuildUnit *, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::ScenarioSpecificCommand">> {
public:
    // XP2 declaration 0x2247420
    DefinitionCollection();
    // XP2 declaration 0x2247fd0
    ~DefinitionCollection();
    // XP2 declaration 0x22a4c70
    void clear();
    // XP2 declaration 0x23028c0
    void reserve(uint32_t count);
    // XP2 declaration 0x23028e0
    uint32_t size() const;
    // XP2 declaration 0x23028f0
    void push_back(GameCore::Definition::ScenarioSpecificCommand * value);
    // XP2 declaration 0x231e200
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator"> begin();
    // XP2 declaration 0x231e210
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ScenarioSpecificCommand *, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">> {
public:
    // XP2 declaration 0x2247480
    DefinitionCollection();
    // XP2 declaration 0x2247f10
    ~DefinitionCollection();
    // XP2 declaration 0x228a190
    const GameCore::Definition::StartBiasFeature * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a4f10
    void clear();
    // XP2 declaration 0x2305490
    void reserve(uint32_t count);
    // XP2 declaration 0x23054b0
    uint32_t size() const;
    // XP2 declaration 0x23054c0
    void push_back(GameCore::Definition::StartBiasFeature * value);
    // XP2 declaration 0x231e430
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator"> begin();
    // XP2 declaration 0x231e440
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartBiasFeature *, std::__1::allocator<GameCore::Definition::StartBiasFeature *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasResource">> {
public:
    // XP2 declaration 0x2247490
    DefinitionCollection();
    // XP2 declaration 0x2247ef0
    ~DefinitionCollection();
    // XP2 declaration 0x228a510
    const GameCore::Definition::StartBiasResource * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a4f80
    void clear();
    // XP2 declaration 0x2305790
    void reserve(uint32_t count);
    // XP2 declaration 0x23057b0
    uint32_t size() const;
    // XP2 declaration 0x23057c0
    void push_back(GameCore::Definition::StartBiasResource * value);
    // XP2 declaration 0x231e460
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator"> begin();
    // XP2 declaration 0x231e470
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartBiasResource *, std::__1::allocator<GameCore::Definition::StartBiasResource *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">> {
public:
    // XP2 declaration 0x22474b0
    DefinitionCollection();
    // XP2 declaration 0x2247eb0
    ~DefinitionCollection();
    // XP2 declaration 0x228ac10
    const GameCore::Definition::StartBiasTerrain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a5060
    void clear();
    // XP2 declaration 0x23062c0
    void reserve(uint32_t count);
    // XP2 declaration 0x23062e0
    uint32_t size() const;
    // XP2 declaration 0x23062f0
    void push_back(GameCore::Definition::StartBiasTerrain * value);
    // XP2 declaration 0x231e4f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator"> begin();
    // XP2 declaration 0x231e500
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartBiasTerrain *, std::__1::allocator<GameCore::Definition::StartBiasTerrain *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">> {
public:
    // XP2 declaration 0x22474e0
    DefinitionCollection();
    // XP2 declaration 0x2247e50
    ~DefinitionCollection();
    // XP2 declaration 0x22916b0
    const GameCore::Definition::StartingBoostedCivic * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a51b0
    void clear();
    // XP2 declaration 0x2307620
    void reserve(uint32_t count);
    // XP2 declaration 0x2307640
    uint32_t size() const;
    // XP2 declaration 0x2307650
    void push_back(GameCore::Definition::StartingBoostedCivic * value);
    // XP2 declaration 0x231e600
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator"> begin();
    // XP2 declaration 0x231e610
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartingBoostedCivic *, std::__1::allocator<GameCore::Definition::StartingBoostedCivic *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">> {
public:
    // XP2 declaration 0x22474f0
    DefinitionCollection();
    // XP2 declaration 0x2247e30
    ~DefinitionCollection();
    // XP2 declaration 0x2292160
    const GameCore::Definition::StartingBoostedTechnology * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a5220
    void clear();
    // XP2 declaration 0x2307920
    void reserve(uint32_t count);
    // XP2 declaration 0x2307940
    uint32_t size() const;
    // XP2 declaration 0x2307950
    void push_back(GameCore::Definition::StartingBoostedTechnology * value);
    // XP2 declaration 0x231e630
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator"> begin();
    // XP2 declaration 0x231e640
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartingBoostedTechnology *, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartingBuilding">> {
public:
    // XP2 declaration 0x2247500
    DefinitionCollection();
    // XP2 declaration 0x2247e10
    ~DefinitionCollection();
    // XP2 declaration 0x2285f80
    const GameCore::Definition::StartingBuilding * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a5290
    void clear();
    // XP2 declaration 0x2307c20
    void reserve(uint32_t count);
    // XP2 declaration 0x2307c40
    uint32_t size() const;
    // XP2 declaration 0x2307c50
    void push_back(GameCore::Definition::StartingBuilding * value);
    // XP2 declaration 0x231e660
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator"> begin();
    // XP2 declaration 0x231e670
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartingBuilding *, std::__1::allocator<GameCore::Definition::StartingBuilding *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartingCivic">> {
public:
    // XP2 declaration 0x2247510
    DefinitionCollection();
    // XP2 declaration 0x2247df0
    ~DefinitionCollection();
    // XP2 declaration 0x2289250
    const GameCore::Definition::StartingCivic * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a5300
    void clear();
    // XP2 declaration 0x2307f20
    void reserve(uint32_t count);
    // XP2 declaration 0x2307f40
    uint32_t size() const;
    // XP2 declaration 0x2307f50
    void push_back(GameCore::Definition::StartingCivic * value);
    // XP2 declaration 0x231e690
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator"> begin();
    // XP2 declaration 0x231e6a0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartingCivic *, std::__1::allocator<GameCore::Definition::StartingCivic *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StartingGovernment">> {
public:
    // XP2 declaration 0x2247520
    DefinitionCollection();
    // XP2 declaration 0x2247dd0
    ~DefinitionCollection();
    // XP2 declaration 0x2291de0
    const GameCore::Definition::StartingGovernment * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a5370
    void clear();
    // XP2 declaration 0x2308220
    void reserve(uint32_t count);
    // XP2 declaration 0x2308240
    uint32_t size() const;
    // XP2 declaration 0x2308250
    void push_back(GameCore::Definition::StartingGovernment * value);
    // XP2 declaration 0x231e6c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator"> begin();
    // XP2 declaration 0x231e6d0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartingGovernment *, std::__1::allocator<GameCore::Definition::StartingGovernment *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::StrategyCondition">> {
public:
    // XP2 declaration 0x2247560
    DefinitionCollection();
    // XP2 declaration 0x2247d50
    ~DefinitionCollection();
    // XP2 declaration 0x22a5530
    void clear();
    // XP2 declaration 0x2309330
    void reserve(uint32_t count);
    // XP2 declaration 0x2309350
    uint32_t size() const;
    // XP2 declaration 0x2309360
    void push_back(GameCore::Definition::StrategyCondition * value);
    // XP2 declaration 0x231e7b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator"> begin();
    // XP2 declaration 0x231e7c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator"> end();
    // XP2 declaration 0x2321340
    const GameCore::Definition::StrategyCondition * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StrategyCondition *, std::__1::allocator<GameCore::Definition::StrategyCondition *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">> {
public:
    // XP2 declaration 0x2247540
    DefinitionCollection();
    // XP2 declaration 0x2247d90
    ~DefinitionCollection();
    // XP2 declaration 0x22a5450
    void clear();
    // XP2 declaration 0x2308d30
    void reserve(uint32_t count);
    // XP2 declaration 0x2308d50
    uint32_t size() const;
    // XP2 declaration 0x2308d60
    void push_back(GameCore::Definition::Strategy_Priority * value);
    // XP2 declaration 0x231e750
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator"> begin();
    // XP2 declaration 0x231e760
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator"> end();
    // XP2 declaration 0x23216c0
    const GameCore::Definition::Strategy_Priority * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Strategy_Priority *, std::__1::allocator<GameCore::Definition::Strategy_Priority *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">> {
public:
    // XP2 declaration 0x2247550
    DefinitionCollection();
    // XP2 declaration 0x2247d70
    ~DefinitionCollection();
    // XP2 declaration 0x22a54c0
    void clear();
    // XP2 declaration 0x2309030
    void reserve(uint32_t count);
    // XP2 declaration 0x2309050
    uint32_t size() const;
    // XP2 declaration 0x2309060
    void push_back(GameCore::Definition::Strategy_YieldPriority * value);
    // XP2 declaration 0x231e780
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator"> begin();
    // XP2 declaration 0x231e790
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator"> end();
    // XP2 declaration 0x2321ad0
    const GameCore::Definition::Strategy_YieldPriority * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Strategy_YieldPriority *, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">> {
public:
    // XP2 declaration 0x22475a0
    DefinitionCollection();
    // XP2 declaration 0x2247cd0
    ~DefinitionCollection();
    // XP2 declaration 0x22a56f0
    void clear();
    // XP2 declaration 0x230ae80
    void reserve(uint32_t count);
    // XP2 declaration 0x230aea0
    uint32_t size() const;
    // XP2 declaration 0x230aeb0
    void push_back(GameCore::Definition::TechnologyPrereq * value);
    // XP2 declaration 0x231e900
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator"> begin();
    // XP2 declaration 0x231e910
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator"> end();
    // XP2 declaration 0x23223b0
    const GameCore::Definition::TechnologyPrereq * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TechnologyPrereq *, std::__1::allocator<GameCore::Definition::TechnologyPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::TechnologyRandomCost">> {
public:
    // XP2 declaration 0x22475b0
    DefinitionCollection();
    // XP2 declaration 0x2247cb0
    ~DefinitionCollection();
    // XP2 declaration 0x22a5760
    void clear();
    // XP2 declaration 0x230b180
    void reserve(uint32_t count);
    // XP2 declaration 0x230b1a0
    uint32_t size() const;
    // XP2 declaration 0x230b1b0
    void push_back(GameCore::Definition::TechnologyRandomCost * value);
    // XP2 declaration 0x231e930
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator"> begin();
    // XP2 declaration 0x231e940
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator"> end();
    // XP2 declaration 0x2a2e530
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator"> begin() const;
    // XP2 declaration 0x2a2e540
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TechnologyRandomCost *, std::__1::allocator<GameCore::Definition::TechnologyRandomCost *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">> {
public:
    // XP2 declaration 0x22475d0
    DefinitionCollection();
    // XP2 declaration 0x2247c70
    ~DefinitionCollection();
    // XP2 declaration 0x22a5840
    void clear();
    // XP2 declaration 0x230bc90
    void reserve(uint32_t count);
    // XP2 declaration 0x230bcb0
    uint32_t size() const;
    // XP2 declaration 0x230bcc0
    void push_back(GameCore::Definition::Terrain_YieldChange * value);
    // XP2 declaration 0x231e9b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator"> begin();
    // XP2 declaration 0x231e9c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator"> end();
    // XP2 declaration 0x23258b0
    const GameCore::Definition::Terrain_YieldChange * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2bf69b0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator"> begin() const;
    // XP2 declaration 0x2bf69c0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Terrain_YieldChange *, std::__1::allocator<GameCore::Definition::Terrain_YieldChange *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::TraitModifier">> {
public:
    // XP2 declaration 0x2247600
    DefinitionCollection();
    // XP2 declaration 0x2247c10
    ~DefinitionCollection();
    // XP2 declaration 0x22a5990
    void clear();
    // XP2 declaration 0x230cff0
    void reserve(uint32_t count);
    // XP2 declaration 0x230d010
    uint32_t size() const;
    // XP2 declaration 0x230d020
    void push_back(GameCore::Definition::TraitModifier * value);
    // XP2 declaration 0x231eaa0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator"> begin();
    // XP2 declaration 0x231eab0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator"> end();
    // XP2 declaration 0x2323310
    const GameCore::Definition::TraitModifier * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TraitModifier *, std::__1::allocator<GameCore::Definition::TraitModifier *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::TurnPhase">> {
public:
    // XP2 declaration 0x2247620
    DefinitionCollection();
    // XP2 declaration 0x2247bd0
    ~DefinitionCollection();
    // XP2 declaration 0x22a5a70
    void clear();
    // XP2 declaration 0x230db20
    void reserve(uint32_t count);
    // XP2 declaration 0x230db40
    uint32_t size() const;
    // XP2 declaration 0x230db50
    void push_back(GameCore::Definition::TurnPhase * value);
    // XP2 declaration 0x231eb30
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator"> begin();
    // XP2 declaration 0x231eb40
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator"> end();
    // XP2 declaration 0x2a55cd0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator"> begin() const;
    // XP2 declaration 0x2a55ce0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TurnPhase *, std::__1::allocator<GameCore::Definition::TurnPhase *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">> {
public:
    // XP2 declaration 0x22476d0
    DefinitionCollection();
    // XP2 declaration 0x2247a70
    ~DefinitionCollection();
    // XP2 declaration 0x22a5f40
    void clear();
    // XP2 declaration 0x2312560
    void reserve(uint32_t count);
    // XP2 declaration 0x2312580
    uint32_t size() const;
    // XP2 declaration 0x2312590
    void push_back(GameCore::Definition::UnitAbilityModifier * value);
    // XP2 declaration 0x231eea0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator"> begin();
    // XP2 declaration 0x231eeb0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator"> end();
    // XP2 declaration 0x23249b0
    const GameCore::Definition::UnitAbilityModifier * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitAbilityModifier *, std::__1::allocator<GameCore::Definition::UnitAbilityModifier *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">> {
public:
    // XP2 declaration 0x21c0f60
    uint32_t GetCount() const;
    // XP2 declaration 0x21c1520
    uint32_t size() const;
    // XP2 declaration 0x22476e0
    DefinitionCollection();
    // XP2 declaration 0x2247a50
    ~DefinitionCollection();
    // XP2 declaration 0x22a5fb0
    void clear();
    // XP2 declaration 0x2312860
    void reserve(uint32_t count);
    // XP2 declaration 0x2312880
    void push_back(GameCore::Definition::UnitAiInfo * value);
    // XP2 declaration 0x231eed0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator"> begin();
    // XP2 declaration 0x231eee0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator"> end();
    // XP2 declaration 0x2323870
    const GameCore::Definition::UnitAiInfo * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2702bc0
    const GameCore::Definition::UnitAiInfo * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitAiInfo *, std::__1::allocator<GameCore::Definition::UnitAiInfo *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::UnitCapture">> {
public:
    // XP2 declaration 0x2247700
    DefinitionCollection();
    // XP2 declaration 0x2247a10
    ~DefinitionCollection();
    // XP2 declaration 0x22a6090
    void clear();
    // XP2 declaration 0x2313370
    void reserve(uint32_t count);
    // XP2 declaration 0x2313390
    uint32_t size() const;
    // XP2 declaration 0x23133a0
    void push_back(GameCore::Definition::UnitCapture * value);
    // XP2 declaration 0x231ef60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator"> begin();
    // XP2 declaration 0x231ef70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator"> end();
    // XP2 declaration 0x2323fa0
    const GameCore::Definition::UnitCapture * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitCapture *, std::__1::allocator<GameCore::Definition::UnitCapture *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">> {
public:
    // XP2 declaration 0x2247760
    DefinitionCollection();
    // XP2 declaration 0x2247950
    ~DefinitionCollection();
    // XP2 declaration 0x22a6330
    void clear();
    // XP2 declaration 0x2315f20
    void reserve(uint32_t count);
    // XP2 declaration 0x2315f40
    uint32_t size() const;
    // XP2 declaration 0x2315f50
    void push_back(GameCore::Definition::UnitPromotionPrereq * value);
    // XP2 declaration 0x231f150
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator"> begin();
    // XP2 declaration 0x231f160
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator"> end();
    // XP2 declaration 0x2324f00
    const GameCore::Definition::UnitPromotionPrereq * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitPromotionPrereq *, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::UnitRetreat_XP1">> {
public:
    // XP2 declaration 0x2247780
    DefinitionCollection();
    // XP2 declaration 0x2247910
    ~DefinitionCollection();
    // XP2 declaration 0x22a6410
    void clear();
    // XP2 declaration 0x2316a50
    void reserve(uint32_t count);
    // XP2 declaration 0x2316a70
    uint32_t size() const;
    // XP2 declaration 0x2316a80
    void push_back(GameCore::Definition::UnitRetreat_XP1 * value);
    // XP2 declaration 0x231f1e0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator"> begin();
    // XP2 declaration 0x231f1f0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator"> end();
    // XP2 declaration 0x28e0580
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator"> begin() const;
    // XP2 declaration 0x28e0590
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitRetreat_XP1 *, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1 *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">> {
public:
    // XP2 declaration 0x2247790
    DefinitionCollection();
    // XP2 declaration 0x22478f0
    ~DefinitionCollection();
    // XP2 declaration 0x22a6480
    void clear();
    // XP2 declaration 0x2316d50
    void reserve(uint32_t count);
    // XP2 declaration 0x2316d70
    uint32_t size() const;
    // XP2 declaration 0x2316d80
    void push_back(GameCore::Definition::UnitUpgrade * value);
    // XP2 declaration 0x231f210
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator"> begin();
    // XP2 declaration 0x231f220
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator"> end();
    // XP2 declaration 0x2323bf0
    const GameCore::Definition::UnitUpgrade * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitUpgrade *, std::__1::allocator<GameCore::Definition::UnitUpgrade *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_BuildingPrereq">> {
public:
    // XP2 declaration 0x2247670
    DefinitionCollection();
    // XP2 declaration 0x2247b30
    ~DefinitionCollection();
    // XP2 declaration 0x22a5ca0
    void clear();
    // XP2 declaration 0x230fec0
    void reserve(uint32_t count);
    // XP2 declaration 0x230fee0
    uint32_t size() const;
    // XP2 declaration 0x230fef0
    void push_back(GameCore::Definition::Unit_BuildingPrereq * value);
    // XP2 declaration 0x231ecd0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator"> begin();
    // XP2 declaration 0x231ece0
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator"> end();
    // XP2 declaration 0x2869250
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator"> begin() const;
    // XP2 declaration 0x2869260
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_BuildingPrereq *, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq *> >"> m_Definitions;  // 0x0
};

template<> class DefinitionCollection<xp2::Type<"GameCore::Definition::Unit_RebellionTag">> {
public:
    // XP2 declaration 0x2247690
    DefinitionCollection();
    // XP2 declaration 0x2247af0
    ~DefinitionCollection();
    // XP2 declaration 0x22a5d80
    void clear();
    // XP2 declaration 0x23109e0
    void reserve(uint32_t count);
    // XP2 declaration 0x2310a00
    uint32_t size() const;
    // XP2 declaration 0x2310a10
    void push_back(GameCore::Definition::Unit_RebellionTag * value);
    // XP2 declaration 0x231ed60
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator"> begin();
    // XP2 declaration 0x231ed70
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator"> end();
    // XP2 declaration 0x2879330
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator"> begin() const;
    // XP2 declaration 0x2879340
    // DWARF: GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_RebellionTag *, std::__1::allocator<GameCore::Definition::Unit_RebellionTag *> >"> m_Definitions;  // 0x0
};

} // namespace GameCore::Definition
