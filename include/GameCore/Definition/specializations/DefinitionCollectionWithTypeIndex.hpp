#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/collections.hpp"

namespace GameCore::Definition {

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Agenda">> {
public:
    // XP2 declaration 0x210b3b0
    const GameCore::Definition::Agenda * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21de220
    const GameCore::Definition::Agenda * Find(const char * t) const;
    // XP2 declaration 0x22463f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x224a030
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282280
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator"> begin();
    // XP2 declaration 0x2282290
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator"> end();
    // XP2 declaration 0x229db20
    void clear();
    // XP2 declaration 0x22a6e00
    void reserve(uint32_t count);
    // XP2 declaration 0x22a6e40
    void push_back(GameCore::Definition::Agenda * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Agenda *, std::__1::allocator<GameCore::Definition::Agenda *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Agenda *, std::__1::allocator<GameCore::Definition::Agenda *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::AgendaTag">> {
public:
    // XP2 declaration 0x2246410
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249ff0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282de0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator"> begin();
    // XP2 declaration 0x2282df0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator"> end();
    // XP2 declaration 0x229c250
    const GameCore::Definition::AgendaTag * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229dc00
    void clear();
    // XP2 declaration 0x22a7910
    void reserve(uint32_t count);
    // XP2 declaration 0x22a7950
    uint32_t size() const;
    // XP2 declaration 0x22a7960
    void push_back(GameCore::Definition::AgendaTag * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AgendaTag *, std::__1::allocator<GameCore::Definition::AgendaTag *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::AgendaTag *, std::__1::allocator<GameCore::Definition::AgendaTag *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::AiEvent">> {
public:
    // XP2 declaration 0x21120d0
    uint32_t GetCount() const;
    // XP2 declaration 0x21120e0
    uint32_t size() const;
    // XP2 declaration 0x2246440
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249f90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dd50
    void clear();
    // XP2 declaration 0x22a8730
    void reserve(uint32_t count);
    // XP2 declaration 0x22a8770
    void push_back(GameCore::Definition::AiEvent * value);
    // XP2 declaration 0x231aa60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator"> begin();
    // XP2 declaration 0x231aa70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator"> end();
    // XP2 declaration 0x2323690
    const GameCore::Definition::AiEvent * AtRow(int32_t rowid) const;
    // XP2 declaration 0x26e6150
    const GameCore::Definition::AiEvent * At(uint32_t index) const;
    // XP2 declaration 0x295c0c0
    const GameCore::Definition::AiEvent * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AiEvent *, std::__1::allocator<GameCore::Definition::AiEvent *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::AiEvent *, std::__1::allocator<GameCore::Definition::AiEvent *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::AiOperationType">> {
public:
    // XP2 declaration 0x2114350
    const GameCore::Definition::AiOperationType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2150510
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator"> begin() const;
    // XP2 declaration 0x2150520
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator"> end() const;
    // XP2 declaration 0x2246460
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249f50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229de30
    void clear();
    // XP2 declaration 0x22a9250
    void reserve(uint32_t count);
    // XP2 declaration 0x22a9290
    void push_back(GameCore::Definition::AiOperationType * value);
    // XP2 declaration 0x231aad0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator"> begin();
    // XP2 declaration 0x231aae0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AiOperationType *, std::__1::allocator<GameCore::Definition::AiOperationType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::AiOperationType *, std::__1::allocator<GameCore::Definition::AiOperationType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::AiScoutUse">> {
public:
    // XP2 declaration 0x210f960
    const GameCore::Definition::AiScoutUse * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2156c70
    const GameCore::Definition::AiScoutUse * At(uint32_t index) const;
    // XP2 declaration 0x2246470
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249f30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dea0
    void clear();
    // XP2 declaration 0x22a9a60
    void reserve(uint32_t count);
    // XP2 declaration 0x22a9aa0
    void push_back(GameCore::Definition::AiScoutUse * value);
    // XP2 declaration 0x231ab30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator"> begin();
    // XP2 declaration 0x231ab40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AiScoutUse *, std::__1::allocator<GameCore::Definition::AiScoutUse *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::AiScoutUse *, std::__1::allocator<GameCore::Definition::AiScoutUse *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Alliance">> {
public:
    // XP2 declaration 0x206de40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator"> begin() const;
    // XP2 declaration 0x206de50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator"> end() const;
    // XP2 declaration 0x21128c0
    const GameCore::Definition::Alliance * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2246480
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249f10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282fb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator"> begin();
    // XP2 declaration 0x2282fc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator"> end();
    // XP2 declaration 0x229df10
    void clear();
    // XP2 declaration 0x22aa270
    void reserve(uint32_t count);
    // XP2 declaration 0x22aa2b0
    void push_back(GameCore::Definition::Alliance * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Alliance *, std::__1::allocator<GameCore::Definition::Alliance *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Alliance *, std::__1::allocator<GameCore::Definition::Alliance *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::AllowedMove">> {
public:
    // XP2 declaration 0x2113c60
    uint32_t GetCount() const;
    // XP2 declaration 0x2113c70
    uint32_t size() const;
    // XP2 declaration 0x2113c90
    const GameCore::Definition::AllowedMove * AtRow(int32_t rowid) const;
    // XP2 declaration 0x215ab50
    const GameCore::Definition::AllowedMove * At(uint32_t index) const;
    // XP2 declaration 0x215ab80
    const GameCore::Definition::AllowedMove * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x22464a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249ed0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dff0
    void clear();
    // XP2 declaration 0x22aad80
    void reserve(uint32_t count);
    // XP2 declaration 0x22aadc0
    void push_back(GameCore::Definition::AllowedMove * value);
    // XP2 declaration 0x231ac30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator"> begin();
    // XP2 declaration 0x231ac40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::AllowedMove *, std::__1::allocator<GameCore::Definition::AllowedMove *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::AllowedMove *, std::__1::allocator<GameCore::Definition::AllowedMove *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BarbarianAttackForce">> {
public:
    // XP2 declaration 0x22464c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249e90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22832f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator"> begin();
    // XP2 declaration 0x2283300
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator"> end();
    // XP2 declaration 0x22833b0
    const GameCore::Definition::BarbarianAttackForce * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e0d0
    void clear();
    // XP2 declaration 0x22ab890
    void reserve(uint32_t count);
    // XP2 declaration 0x22ab8d0
    uint32_t size() const;
    // XP2 declaration 0x22ab8e0
    void push_back(GameCore::Definition::BarbarianAttackForce * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianAttackForce *, std::__1::allocator<GameCore::Definition::BarbarianAttackForce *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianAttackForce *, std::__1::allocator<GameCore::Definition::BarbarianAttackForce *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BarbarianTribe">> {
public:
    // XP2 declaration 0x22464d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249e70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2283380
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator"> begin();
    // XP2 declaration 0x2283390
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator"> end();
    // XP2 declaration 0x2283b80
    const GameCore::Definition::BarbarianTribe * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e140
    void clear();
    // XP2 declaration 0x22ac0c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ac100
    uint32_t size() const;
    // XP2 declaration 0x22ac110
    void push_back(GameCore::Definition::BarbarianTribe * value);
    // XP2 declaration 0x263cf40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator"> begin() const;
    // XP2 declaration 0x263cf50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe *, std::__1::allocator<GameCore::Definition::BarbarianTribe *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe *, std::__1::allocator<GameCore::Definition::BarbarianTribe *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BarbarianTribeName">> {
public:
    // XP2 declaration 0x2246530
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249db0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22837b0
    const GameCore::Definition::BarbarianTribeName * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2283b30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator"> begin();
    // XP2 declaration 0x2283b40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator"> end();
    // XP2 declaration 0x229e3e0
    void clear();
    // XP2 declaration 0x22add20
    void reserve(uint32_t count);
    // XP2 declaration 0x22add60
    uint32_t size() const;
    // XP2 declaration 0x22add70
    void push_back(GameCore::Definition::BarbarianTribeName * value);
    // XP2 declaration 0x2829e60
    uint32_t GetCount() const;
    // XP2 declaration 0x2829e70
    const GameCore::Definition::BarbarianTribeName * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribeName *, std::__1::allocator<GameCore::Definition::BarbarianTribeName *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribeName *, std::__1::allocator<GameCore::Definition::BarbarianTribeName *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BarbarianTribe_MapConditionSet">> {
public:
    // XP2 declaration 0x2246500
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249e10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2283c30
    const GameCore::Definition::BarbarianTribe_MapConditionSet * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2283cc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator"> begin();
    // XP2 declaration 0x2283cd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator"> end();
    // XP2 declaration 0x229e290
    void clear();
    // XP2 declaration 0x22acef0
    void reserve(uint32_t count);
    // XP2 declaration 0x22acf30
    uint32_t size() const;
    // XP2 declaration 0x22acf40
    void push_back(GameCore::Definition::BarbarianTribe_MapConditionSet * value);
    // XP2 declaration 0x263cfb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator"> begin() const;
    // XP2 declaration 0x263cfc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Belief">> {
public:
    // XP2 declaration 0x217a9c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator"> begin() const;
    // XP2 declaration 0x217a9d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator"> end() const;
    // XP2 declaration 0x2246550
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249d70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2284060
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator"> begin();
    // XP2 declaration 0x2284070
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator"> end();
    // XP2 declaration 0x229e4c0
    void clear();
    // XP2 declaration 0x22ae850
    void reserve(uint32_t count);
    // XP2 declaration 0x22ae890
    void push_back(GameCore::Definition::Belief * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Belief *, std::__1::allocator<GameCore::Definition::Belief *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Belief *, std::__1::allocator<GameCore::Definition::Belief *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BeliefClass">> {
public:
    // XP2 declaration 0x2246560
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249d50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2284090
    const GameCore::Definition::BeliefClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e530
    void clear();
    // XP2 declaration 0x22af060
    void reserve(uint32_t count);
    // XP2 declaration 0x22af0b0
    void push_back(GameCore::Definition::BeliefClass * value);
    // XP2 declaration 0x231aeb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator"> begin();
    // XP2 declaration 0x231aec0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator"> end();
    // XP2 declaration 0x2a17d50
    const GameCore::Definition::BeliefClass * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BeliefClass *, std::__1::allocator<GameCore::Definition::BeliefClass *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BeliefClass *, std::__1::allocator<GameCore::Definition::BeliefClass *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BoostName">> {
public:
    // XP2 declaration 0x2113630
    uint32_t GetCount() const;
    // XP2 declaration 0x2113640
    uint32_t size() const;
    // XP2 declaration 0x22465a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249cd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22842d0
    const GameCore::Definition::BoostName * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229e6f0
    void clear();
    // XP2 declaration 0x22b0190
    void reserve(uint32_t count);
    // XP2 declaration 0x22b01d0
    void push_back(GameCore::Definition::BoostName * value);
    // XP2 declaration 0x231af40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator"> begin();
    // XP2 declaration 0x231af50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BoostName *, std::__1::allocator<GameCore::Definition::BoostName *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BoostName *, std::__1::allocator<GameCore::Definition::BoostName *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Building">> {
public:
    // XP2 declaration 0x1fe2970
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::const_iterator"> begin() const;
    // XP2 declaration 0x1fe2980
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::const_iterator"> end() const;
    // XP2 declaration 0x2112720
    const GameCore::Definition::Building * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22465b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249cb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22845c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::iterator"> begin();
    // XP2 declaration 0x22845d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::iterator"> end();
    // XP2 declaration 0x229e760
    void clear();
    // XP2 declaration 0x22b09b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b09f0
    void push_back(GameCore::Definition::Building * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building *, std::__1::allocator<GameCore::Definition::Building *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Building *, std::__1::allocator<GameCore::Definition::Building *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::BuildingCondition">> {
public:
    // XP2 declaration 0x2246670
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249b30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2287420
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator"> begin();
    // XP2 declaration 0x2287430
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator"> end();
    // XP2 declaration 0x229eca0
    void clear();
    // XP2 declaration 0x22b3d10
    void reserve(uint32_t count);
    // XP2 declaration 0x22b3d50
    uint32_t size() const;
    // XP2 declaration 0x22b3d60
    void push_back(GameCore::Definition::BuildingCondition * value);
    // XP2 declaration 0x2a5d220
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator"> begin() const;
    // XP2 declaration 0x2a5d230
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::BuildingCondition *, std::__1::allocator<GameCore::Definition::BuildingCondition *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::BuildingCondition *, std::__1::allocator<GameCore::Definition::BuildingCondition *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Building_TourismBomb_XP2">> {
public:
    // XP2 declaration 0x2246610
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249bf0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2287af0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator"> begin();
    // XP2 declaration 0x2287b00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator"> end();
    // XP2 declaration 0x229ea00
    void clear();
    // XP2 declaration 0x22b20c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b2100
    uint32_t size() const;
    // XP2 declaration 0x22b2110
    void push_back(GameCore::Definition::Building_TourismBomb_XP2 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2 *, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2 *, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Building_XP2">> {
public:
    // XP2 declaration 0x20a1290
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x20a12a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator"> end() const;
    // XP2 declaration 0x2246620
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249bd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2287b50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator"> begin();
    // XP2 declaration 0x2287b60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator"> end();
    // XP2 declaration 0x229ea70
    void clear();
    // XP2 declaration 0x22b28f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b2930
    uint32_t size() const;
    // XP2 declaration 0x22b2940
    void push_back(GameCore::Definition::Building_XP2 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_XP2 *, std::__1::allocator<GameCore::Definition::Building_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Building_XP2 *, std::__1::allocator<GameCore::Definition::Building_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Calendar">> {
public:
    // XP2 declaration 0x22466a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249ad0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229edf0
    void clear();
    // XP2 declaration 0x22b4b40
    void reserve(uint32_t count);
    // XP2 declaration 0x22b4b80
    uint32_t size() const;
    // XP2 declaration 0x22b4b90
    void push_back(GameCore::Definition::Calendar * value);
    // XP2 declaration 0x231b180
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator"> begin();
    // XP2 declaration 0x231b190
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Calendar *, std::__1::allocator<GameCore::Definition::Calendar *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Calendar *, std::__1::allocator<GameCore::Definition::Calendar *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::CityEvent">> {
public:
    // XP2 declaration 0x210dfd0
    uint32_t GetCount() const;
    // XP2 declaration 0x210dfe0
    uint32_t size() const;
    // XP2 declaration 0x210e100
    const GameCore::Definition::CityEvent * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22466b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249ab0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ee60
    void clear();
    // XP2 declaration 0x22b5370
    void reserve(uint32_t count);
    // XP2 declaration 0x22b53b0
    void push_back(GameCore::Definition::CityEvent * value);
    // XP2 declaration 0x231b1e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator"> begin();
    // XP2 declaration 0x231b1f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CityEvent *, std::__1::allocator<GameCore::Definition::CityEvent *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::CityEvent *, std::__1::allocator<GameCore::Definition::CityEvent *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Civic">> {
public:
    // XP2 declaration 0x203b150
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::const_iterator"> begin() const;
    // XP2 declaration 0x203b160
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::const_iterator"> end() const;
    // XP2 declaration 0x22466d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249a70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2287d40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::iterator"> begin();
    // XP2 declaration 0x2287d50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::iterator"> end();
    // XP2 declaration 0x229ef40
    void clear();
    // XP2 declaration 0x22b5e90
    void reserve(uint32_t count);
    // XP2 declaration 0x22b5ed0
    void push_back(GameCore::Definition::Civic * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Civic *, std::__1::allocator<GameCore::Definition::Civic *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Civic *, std::__1::allocator<GameCore::Definition::Civic *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Civic_XP2">> {
public:
    // XP2 declaration 0x22466e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249a50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229efb0
    void clear();
    // XP2 declaration 0x22b66a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b66e0
    uint32_t size() const;
    // XP2 declaration 0x22b66f0
    void push_back(GameCore::Definition::Civic_XP2 * value);
    // XP2 declaration 0x231b2b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator"> begin();
    // XP2 declaration 0x231b2c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Civic_XP2 *, std::__1::allocator<GameCore::Definition::Civic_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Civic_XP2 *, std::__1::allocator<GameCore::Definition::Civic_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Civilization">> {
public:
    // XP2 declaration 0x2246710
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22499f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22896e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator"> begin();
    // XP2 declaration 0x22896f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator"> end();
    // XP2 declaration 0x2299070
    const GameCore::Definition::Civilization * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f100
    void clear();
    // XP2 declaration 0x22b74d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b7520
    void push_back(GameCore::Definition::Civilization * value);
    // XP2 declaration 0x25382f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator"> begin() const;
    // XP2 declaration 0x2538300
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator"> end() const;
    // XP2 declaration 0x29076c0
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x29076e0
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Civilization *, std::__1::allocator<GameCore::Definition::Civilization *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Civilization *, std::__1::allocator<GameCore::Definition::Civilization *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::CivilizationLevel">> {
public:
    // XP2 declaration 0x2246740
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249990
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228afc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator"> begin();
    // XP2 declaration 0x228afd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator"> end();
    // XP2 declaration 0x228c150
    const GameCore::Definition::CivilizationLevel * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f250
    void clear();
    // XP2 declaration 0x22b82f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b8330
    uint32_t size() const;
    // XP2 declaration 0x22b8340
    void push_back(GameCore::Definition::CivilizationLevel * value);
    // XP2 declaration 0x295ba20
    uint32_t GetCount() const;
    // XP2 declaration 0x295ba30
    const GameCore::Definition::CivilizationLevel * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CivilizationLevel *, std::__1::allocator<GameCore::Definition::CivilizationLevel *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::CivilizationLevel *, std::__1::allocator<GameCore::Definition::CivilizationLevel *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::CoastalLowland">> {
public:
    // XP2 declaration 0x2246760
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249950
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f330
    void clear();
    // XP2 declaration 0x22b8e10
    void reserve(uint32_t count);
    // XP2 declaration 0x22b8e60
    void push_back(GameCore::Definition::CoastalLowland * value);
    // XP2 declaration 0x231b440
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator"> begin();
    // XP2 declaration 0x231b450
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator"> end();
    // XP2 declaration 0x2974450
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator"> begin() const;
    // XP2 declaration 0x2974460
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CoastalLowland *, std::__1::allocator<GameCore::Definition::CoastalLowland *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::CoastalLowland *, std::__1::allocator<GameCore::Definition::CoastalLowland *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::CommemorationType">> {
public:
    // XP2 declaration 0x21042d0
    uint32_t GetCount() const;
    // XP2 declaration 0x21042e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::const_iterator"> begin() const;
    // XP2 declaration 0x21042f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::const_iterator"> end() const;
    // XP2 declaration 0x21127f0
    uint32_t size() const;
    // XP2 declaration 0x2112800
    const GameCore::Definition::CommemorationType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2246780
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249910
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228b370
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::iterator"> begin();
    // XP2 declaration 0x228b380
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::iterator"> end();
    // XP2 declaration 0x229f410
    void clear();
    // XP2 declaration 0x22b9940
    void reserve(uint32_t count);
    // XP2 declaration 0x22b9980
    void push_back(GameCore::Definition::CommemorationType * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::CommemorationType *, std::__1::allocator<GameCore::Definition::CommemorationType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::CommemorationType *, std::__1::allocator<GameCore::Definition::CommemorationType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Continent">> {
public:
    // XP2 declaration 0x22467b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22498b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f560
    void clear();
    // XP2 declaration 0x22ba760
    void reserve(uint32_t count);
    // XP2 declaration 0x22ba7b0
    void push_back(GameCore::Definition::Continent * value);
    // XP2 declaration 0x231b550
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator"> begin();
    // XP2 declaration 0x231b560
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator"> end();
    // XP2 declaration 0x2d19aa0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator"> begin() const;
    // XP2 declaration 0x2d19ab0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Continent *, std::__1::allocator<GameCore::Definition::Continent *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Continent *, std::__1::allocator<GameCore::Definition::Continent *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DealItem">> {
public:
    // XP2 declaration 0x22467d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249870
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f640
    void clear();
    // XP2 declaration 0x22bb290
    void reserve(uint32_t count);
    // XP2 declaration 0x22bb2d0
    uint32_t size() const;
    // XP2 declaration 0x22bb2e0
    void push_back(GameCore::Definition::DealItem * value);
    // XP2 declaration 0x231b5e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator"> begin();
    // XP2 declaration 0x231b5f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator"> end();
    // XP2 declaration 0x2c836c0
    uint32_t GetCount() const;
    // XP2 declaration 0x2c85310
    const GameCore::Definition::DealItem * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DealItem *, std::__1::allocator<GameCore::Definition::DealItem *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DealItem *, std::__1::allocator<GameCore::Definition::DealItem *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Defeat">> {
public:
    // XP2 declaration 0x22467e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249850
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f6b0
    void clear();
    // XP2 declaration 0x22bbac0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bbb10
    void push_back(GameCore::Definition::Defeat * value);
    // XP2 declaration 0x231b640
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator"> begin();
    // XP2 declaration 0x231b650
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator"> end();
    // XP2 declaration 0x2a349c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator"> begin() const;
    // XP2 declaration 0x2a349d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Defeat *, std::__1::allocator<GameCore::Definition::Defeat *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Defeat *, std::__1::allocator<GameCore::Definition::Defeat *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DeforestationEffect">> {
public:
    // XP2 declaration 0x22467f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249830
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f720
    void clear();
    // XP2 declaration 0x22bc2f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bc330
    uint32_t size() const;
    // XP2 declaration 0x22bc340
    void push_back(GameCore::Definition::DeforestationEffect * value);
    // XP2 declaration 0x231b6a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator"> begin();
    // XP2 declaration 0x231b6b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator"> end();
    // XP2 declaration 0x295e5a0
    uint32_t GetCount() const;
    // XP2 declaration 0x295e5b0
    const GameCore::Definition::DeforestationEffect * At(uint32_t index) const;
    // XP2 declaration 0x295e5d0
    const GameCore::Definition::DeforestationEffect * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29743b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator"> begin() const;
    // XP2 declaration 0x29743c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DeforestationEffect *, std::__1::allocator<GameCore::Definition::DeforestationEffect *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DeforestationEffect *, std::__1::allocator<GameCore::Definition::DeforestationEffect *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DeforestationLevel">> {
public:
    // XP2 declaration 0x2246800
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249810
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f790
    void clear();
    // XP2 declaration 0x22bcb20
    void reserve(uint32_t count);
    // XP2 declaration 0x22bcb60
    uint32_t size() const;
    // XP2 declaration 0x22bcb70
    void push_back(GameCore::Definition::DeforestationLevel * value);
    // XP2 declaration 0x231b700
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator"> begin();
    // XP2 declaration 0x231b710
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator"> end();
    // XP2 declaration 0x295e380
    uint32_t GetCount() const;
    // XP2 declaration 0x295e390
    const GameCore::Definition::DeforestationLevel * At(uint32_t index) const;
    // XP2 declaration 0x295e3b0
    const GameCore::Definition::DeforestationLevel * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29744e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator"> begin() const;
    // XP2 declaration 0x29744f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DeforestationLevel *, std::__1::allocator<GameCore::Definition::DeforestationLevel *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DeforestationLevel *, std::__1::allocator<GameCore::Definition::DeforestationLevel *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Difficulty">> {
public:
    // XP2 declaration 0x2246810
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22497f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282ef0
    const GameCore::Definition::Difficulty * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229f800
    void clear();
    // XP2 declaration 0x22bd350
    void reserve(uint32_t count);
    // XP2 declaration 0x22bd390
    void push_back(GameCore::Definition::Difficulty * value);
    // XP2 declaration 0x231b760
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator"> begin();
    // XP2 declaration 0x231b770
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator"> end();
    // XP2 declaration 0x251e520
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator"> begin() const;
    // XP2 declaration 0x251e530
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Difficulty *, std::__1::allocator<GameCore::Definition::Difficulty *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Difficulty *, std::__1::allocator<GameCore::Definition::Difficulty *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticAction">> {
public:
    // XP2 declaration 0x206f010
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator"> begin() const;
    // XP2 declaration 0x206f020
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator"> end() const;
    // XP2 declaration 0x2112e70
    const GameCore::Definition::DiplomaticAction * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2246820
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22497d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228bbe0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator"> begin();
    // XP2 declaration 0x228bbf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator"> end();
    // XP2 declaration 0x229f870
    void clear();
    // XP2 declaration 0x22bdb60
    void reserve(uint32_t count);
    // XP2 declaration 0x22bdba0
    void push_back(GameCore::Definition::DiplomaticAction * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticAction *, std::__1::allocator<GameCore::Definition::DiplomaticAction *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticAction *, std::__1::allocator<GameCore::Definition::DiplomaticAction *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticAction_XP1">> {
public:
    // XP2 declaration 0x2246830
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22497b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228c070
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator"> begin();
    // XP2 declaration 0x228c080
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator"> end();
    // XP2 declaration 0x229f8e0
    void clear();
    // XP2 declaration 0x22be370
    void reserve(uint32_t count);
    // XP2 declaration 0x22be3b0
    uint32_t size() const;
    // XP2 declaration 0x22be3c0
    void push_back(GameCore::Definition::DiplomaticAction_XP1 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticAction_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticAction_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticAction_XP2">> {
public:
    // XP2 declaration 0x2246840
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249790
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f950
    void clear();
    // XP2 declaration 0x22beb90
    void reserve(uint32_t count);
    // XP2 declaration 0x22bebd0
    uint32_t size() const;
    // XP2 declaration 0x22bebe0
    void push_back(GameCore::Definition::DiplomaticAction_XP2 * value);
    // XP2 declaration 0x231b840
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator"> begin();
    // XP2 declaration 0x231b850
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator"> end();
    // XP2 declaration 0x291cad0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x291cae0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticAction_XP2 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticAction_XP2 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticState">> {
public:
    // XP2 declaration 0x2097f40
    uint32_t GetCount() const;
    // XP2 declaration 0x2097f60
    const GameCore::Definition::DiplomaticState * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2097fd0
    uint32_t size() const;
    // XP2 declaration 0x2246860
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249750
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228bcf0
    const GameCore::Definition::DiplomaticState * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228c200
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator"> begin();
    // XP2 declaration 0x228c210
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator"> end();
    // XP2 declaration 0x229fa30
    void clear();
    // XP2 declaration 0x22bf6c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bf700
    void push_back(GameCore::Definition::DiplomaticState * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticState *, std::__1::allocator<GameCore::Definition::DiplomaticState *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticState *, std::__1::allocator<GameCore::Definition::DiplomaticState *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticTrigger">> {
public:
    // XP2 declaration 0x2097120
    uint32_t GetCount() const;
    // XP2 declaration 0x209a6f0
    uint32_t size() const;
    // XP2 declaration 0x2246890
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22496f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228ca50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator"> begin();
    // XP2 declaration 0x228ca60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator"> end();
    // XP2 declaration 0x228cb70
    const GameCore::Definition::DiplomaticTrigger * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229fb80
    void clear();
    // XP2 declaration 0x22c04c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c0500
    void push_back(GameCore::Definition::DiplomaticTrigger * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticTrigger *, std::__1::allocator<GameCore::Definition::DiplomaticTrigger *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticTrigger *, std::__1::allocator<GameCore::Definition::DiplomaticTrigger *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticVisibilitySource">> {
public:
    // XP2 declaration 0x21b6ef0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator"> begin() const;
    // XP2 declaration 0x21b6f00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator"> end() const;
    // XP2 declaration 0x22468c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249690
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228cc50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator"> begin();
    // XP2 declaration 0x228cc60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator"> end();
    // XP2 declaration 0x229fcd0
    void clear();
    // XP2 declaration 0x22c12e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c1330
    void push_back(GameCore::Definition::DiplomaticVisibilitySource * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DiplomaticVisibilitySource_XP1">> {
public:
    // XP2 declaration 0x22468d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249670
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228cd70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator"> begin();
    // XP2 declaration 0x228cd80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator"> end();
    // XP2 declaration 0x229fd40
    void clear();
    // XP2 declaration 0x22c1b00
    void reserve(uint32_t count);
    // XP2 declaration 0x22c1b40
    uint32_t size() const;
    // XP2 declaration 0x22c1b50
    void push_back(GameCore::Definition::DiplomaticVisibilitySource_XP1 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Discussion">> {
public:
    // XP2 declaration 0x210e460
    const GameCore::Definition::Discussion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22468e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249650
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228cdd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator"> begin();
    // XP2 declaration 0x228cde0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator"> end();
    // XP2 declaration 0x229fdb0
    void clear();
    // XP2 declaration 0x22c2320
    void reserve(uint32_t count);
    // XP2 declaration 0x22c2360
    void push_back(GameCore::Definition::Discussion * value);
    // XP2 declaration 0x2c4f980
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator"> begin() const;
    // XP2 declaration 0x2c4f990
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Discussion *, std::__1::allocator<GameCore::Definition::Discussion *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Discussion *, std::__1::allocator<GameCore::Definition::Discussion *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::District">> {
public:
    // XP2 declaration 0x1fe24d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::const_iterator"> begin() const;
    // XP2 declaration 0x1fe24e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::const_iterator"> end() const;
    // XP2 declaration 0x2112780
    const GameCore::Definition::District * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22468f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249630
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228d1f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::iterator"> begin();
    // XP2 declaration 0x228d200
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::iterator"> end();
    // XP2 declaration 0x229fe20
    void clear();
    // XP2 declaration 0x22c2b30
    void reserve(uint32_t count);
    // XP2 declaration 0x22c2b70
    void push_back(GameCore::Definition::District * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District *, std::__1::allocator<GameCore::Definition::District *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::District *, std::__1::allocator<GameCore::Definition::District *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::DistrictReplace">> {
public:
    // XP2 declaration 0x2246970
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249530
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228f1b0
    const GameCore::Definition::DistrictReplace * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228f9a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator"> begin();
    // XP2 declaration 0x228f9b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator"> end();
    // XP2 declaration 0x22a01a0
    void clear();
    // XP2 declaration 0x22c4d60
    void reserve(uint32_t count);
    // XP2 declaration 0x22c4da0
    uint32_t size() const;
    // XP2 declaration 0x22c4db0
    void push_back(GameCore::Definition::DistrictReplace * value);
    // XP2 declaration 0x2939420
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator"> begin() const;
    // XP2 declaration 0x2939430
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::DistrictReplace *, std::__1::allocator<GameCore::Definition::DistrictReplace *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::DistrictReplace *, std::__1::allocator<GameCore::Definition::DistrictReplace *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::District_XP2">> {
public:
    // XP2 declaration 0x2246960
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249550
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0130
    void clear();
    // XP2 declaration 0x22c4540
    void reserve(uint32_t count);
    // XP2 declaration 0x22c4580
    uint32_t size() const;
    // XP2 declaration 0x22c4590
    void push_back(GameCore::Definition::District_XP2 * value);
    // XP2 declaration 0x231bae0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator"> begin();
    // XP2 declaration 0x231baf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator"> end();
    // XP2 declaration 0x288c5e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x288c5f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::District_XP2 *, std::__1::allocator<GameCore::Definition::District_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::District_XP2 *, std::__1::allocator<GameCore::Definition::District_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::EmergencyAlliance">> {
public:
    // XP2 declaration 0x214f0b0
    const GameCore::Definition::EmergencyAlliance * Find(const char * t) const;
    // XP2 declaration 0x2246980
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249510
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228d160
    const GameCore::Definition::EmergencyAlliance * AtRow(int32_t rowid) const;
    // XP2 declaration 0x228fcc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::iterator"> begin();
    // XP2 declaration 0x228fcd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::iterator"> end();
    // XP2 declaration 0x22a0210
    void clear();
    // XP2 declaration 0x22c5590
    void reserve(uint32_t count);
    // XP2 declaration 0x22c55e0
    void push_back(GameCore::Definition::EmergencyAlliance * value);
    // XP2 declaration 0x2621220
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::const_iterator"> begin() const;
    // XP2 declaration 0x2621230
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyAlliance *, std::__1::allocator<GameCore::Definition::EmergencyAlliance *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyAlliance *, std::__1::allocator<GameCore::Definition::EmergencyAlliance *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::EmergencyAlliance_XP2">> {
public:
    // XP2 declaration 0x2246990
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22494f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2290500
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator"> begin();
    // XP2 declaration 0x2290510
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator"> end();
    // XP2 declaration 0x22a0280
    void clear();
    // XP2 declaration 0x22c5db0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c5df0
    uint32_t size() const;
    // XP2 declaration 0x22c5e00
    void push_back(GameCore::Definition::EmergencyAlliance_XP2 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2 *, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2 *, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::EmergencyGoalText">> {
public:
    // XP2 declaration 0x22469b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22494b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22900f0
    const GameCore::Definition::EmergencyGoalText * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0360
    void clear();
    // XP2 declaration 0x22c68d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c6910
    uint32_t size() const;
    // XP2 declaration 0x22c6920
    void push_back(GameCore::Definition::EmergencyGoalText * value);
    // XP2 declaration 0x231bc30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator"> begin();
    // XP2 declaration 0x231bc40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyGoalText *, std::__1::allocator<GameCore::Definition::EmergencyGoalText *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyGoalText *, std::__1::allocator<GameCore::Definition::EmergencyGoalText *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::EmergencyScoreSource">> {
public:
    // XP2 declaration 0x22469d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249470
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2290880
    const GameCore::Definition::EmergencyScoreSource * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0440
    void clear();
    // XP2 declaration 0x22c7400
    void reserve(uint32_t count);
    // XP2 declaration 0x22c7440
    uint32_t size() const;
    // XP2 declaration 0x22c7450
    void push_back(GameCore::Definition::EmergencyScoreSource * value);
    // XP2 declaration 0x231bcc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator"> begin();
    // XP2 declaration 0x231bcd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator"> end();
    // XP2 declaration 0x29388a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator"> begin() const;
    // XP2 declaration 0x29388b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyScoreSource *, std::__1::allocator<GameCore::Definition::EmergencyScoreSource *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyScoreSource *, std::__1::allocator<GameCore::Definition::EmergencyScoreSource *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::EmergencyText">> {
public:
    // XP2 declaration 0x22469e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249450
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2290060
    const GameCore::Definition::EmergencyText * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a04b0
    void clear();
    // XP2 declaration 0x22c7c30
    void reserve(uint32_t count);
    // XP2 declaration 0x22c7c70
    uint32_t size() const;
    // XP2 declaration 0x22c7c80
    void push_back(GameCore::Definition::EmergencyText * value);
    // XP2 declaration 0x231bd40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator"> begin();
    // XP2 declaration 0x231bd50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyText *, std::__1::allocator<GameCore::Definition::EmergencyText *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::EmergencyText *, std::__1::allocator<GameCore::Definition::EmergencyText *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Era">> {
public:
    // XP2 declaration 0x20dfcb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator"> begin() const;
    // XP2 declaration 0x20dfcc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator"> end() const;
    // XP2 declaration 0x22469f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249430
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2284180
    const GameCore::Definition::Era * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2290c50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator"> begin();
    // XP2 declaration 0x2290c60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator"> end();
    // XP2 declaration 0x22a0520
    void clear();
    // XP2 declaration 0x22c8460
    void reserve(uint32_t count);
    // XP2 declaration 0x22c84a0
    void push_back(GameCore::Definition::Era * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Era *, std::__1::allocator<GameCore::Definition::Era *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Era *, std::__1::allocator<GameCore::Definition::Era *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Era_XP1">> {
public:
    // XP2 declaration 0x2246a00
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249410
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0590
    void clear();
    // XP2 declaration 0x22c8c70
    void reserve(uint32_t count);
    // XP2 declaration 0x22c8cb0
    uint32_t size() const;
    // XP2 declaration 0x22c8cc0
    void push_back(GameCore::Definition::Era_XP1 * value);
    // XP2 declaration 0x231bdd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator"> begin();
    // XP2 declaration 0x231bde0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Era_XP1 *, std::__1::allocator<GameCore::Definition::Era_XP1 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Era_XP1 *, std::__1::allocator<GameCore::Definition::Era_XP1 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Era_XP2">> {
public:
    // XP2 declaration 0x2246a10
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22493f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0600
    void clear();
    // XP2 declaration 0x22c94a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c94e0
    uint32_t size() const;
    // XP2 declaration 0x22c94f0
    void push_back(GameCore::Definition::Era_XP2 * value);
    // XP2 declaration 0x231be30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator"> begin();
    // XP2 declaration 0x231be40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Era_XP2 *, std::__1::allocator<GameCore::Definition::Era_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Era_XP2 *, std::__1::allocator<GameCore::Definition::Era_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Feature">> {
public:
    // XP2 declaration 0x20e3290
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator"> begin() const;
    // XP2 declaration 0x20e32a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator"> end() const;
    // XP2 declaration 0x2246a70
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249330
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2281f80
    const GameCore::Definition::Feature * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22929a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator"> begin();
    // XP2 declaration 0x22929b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator"> end();
    // XP2 declaration 0x22a08a0
    void clear();
    // XP2 declaration 0x22cabd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cac10
    void push_back(GameCore::Definition::Feature * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature *, std::__1::allocator<GameCore::Definition::Feature *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature *, std::__1::allocator<GameCore::Definition::Feature *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Feature_Floodplain">> {
public:
    // XP2 declaration 0x2246a90
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22492f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0980
    void clear();
    // XP2 declaration 0x22cb6e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cb720
    uint32_t size() const;
    // XP2 declaration 0x22cb730
    void push_back(GameCore::Definition::Feature_Floodplain * value);
    // XP2 declaration 0x231bf40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator"> begin();
    // XP2 declaration 0x231bf50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_Floodplain *, std::__1::allocator<GameCore::Definition::Feature_Floodplain *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_Floodplain *, std::__1::allocator<GameCore::Definition::Feature_Floodplain *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Feature_UnitMovement">> {
public:
    // XP2 declaration 0x2246ab0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22492b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2293210
    const GameCore::Definition::Feature_UnitMovement * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0a60
    void clear();
    // XP2 declaration 0x22cc210
    void reserve(uint32_t count);
    // XP2 declaration 0x22cc250
    uint32_t size() const;
    // XP2 declaration 0x22cc260
    void push_back(GameCore::Definition::Feature_UnitMovement * value);
    // XP2 declaration 0x231bfb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator"> begin();
    // XP2 declaration 0x231bfc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_UnitMovement *, std::__1::allocator<GameCore::Definition::Feature_UnitMovement *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_UnitMovement *, std::__1::allocator<GameCore::Definition::Feature_UnitMovement *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Feature_XP2">> {
public:
    // XP2 declaration 0x2246ac0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249290
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0ad0
    void clear();
    // XP2 declaration 0x22cca40
    void reserve(uint32_t count);
    // XP2 declaration 0x22cca80
    uint32_t size() const;
    // XP2 declaration 0x22cca90
    void push_back(GameCore::Definition::Feature_XP2 * value);
    // XP2 declaration 0x231c010
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator"> begin();
    // XP2 declaration 0x231c020
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_XP2 *, std::__1::allocator<GameCore::Definition::Feature_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Feature_XP2 *, std::__1::allocator<GameCore::Definition::Feature_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Flavor">> {
public:
    // XP2 declaration 0x2246ae0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249250
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0bb0
    void clear();
    // XP2 declaration 0x22cd560
    void reserve(uint32_t count);
    // XP2 declaration 0x22cd5a0
    uint32_t size() const;
    // XP2 declaration 0x22cd5b0
    void push_back(GameCore::Definition::Flavor * value);
    // XP2 declaration 0x231c080
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator"> begin();
    // XP2 declaration 0x231c090
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Flavor *, std::__1::allocator<GameCore::Definition::Flavor *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Flavor *, std::__1::allocator<GameCore::Definition::Flavor *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GameSpeed">> {
public:
    // XP2 declaration 0x2246af0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249230
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2293a60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator"> begin();
    // XP2 declaration 0x2293a70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator"> end();
    // XP2 declaration 0x2294550
    const GameCore::Definition::GameSpeed * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0c20
    void clear();
    // XP2 declaration 0x22cdd90
    void reserve(uint32_t count);
    // XP2 declaration 0x22cdde0
    void push_back(GameCore::Definition::GameSpeed * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GameSpeed *, std::__1::allocator<GameCore::Definition::GameSpeed *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GameSpeed *, std::__1::allocator<GameCore::Definition::GameSpeed *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">> {
public:
    // XP2 declaration 0x2246b10
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22491f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2293a90
    const GameCore::Definition::GameSpeed_Scaling * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2294190
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator"> begin();
    // XP2 declaration 0x22941a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator"> end();
    // XP2 declaration 0x22a0d00
    void clear();
    // XP2 declaration 0x22ce8b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ce8f0
    uint32_t size() const;
    // XP2 declaration 0x22ce900
    void push_back(GameCore::Definition::GameSpeed_Scaling * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GameSpeed_Scaling *, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GameSpeed_Scaling *, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GoodyHut">> {
public:
    // XP2 declaration 0x2246b30
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22491b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22945d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator"> begin();
    // XP2 declaration 0x22945e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator"> end();
    // XP2 declaration 0x22a0de0
    void clear();
    // XP2 declaration 0x22cf3e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cf430
    void push_back(GameCore::Definition::GoodyHut * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GoodyHut *, std::__1::allocator<GameCore::Definition::GoodyHut *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GoodyHut *, std::__1::allocator<GameCore::Definition::GoodyHut *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GoodyHutSubType">> {
public:
    // XP2 declaration 0x2246b40
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249190
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2294630
    const GameCore::Definition::GoodyHutSubType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a0e50
    void clear();
    // XP2 declaration 0x22cfc10
    void reserve(uint32_t count);
    // XP2 declaration 0x22cfc50
    uint32_t size() const;
    // XP2 declaration 0x22cfc60
    void push_back(GameCore::Definition::GoodyHutSubType * value);
    // XP2 declaration 0x231c1e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator"> begin();
    // XP2 declaration 0x231c1f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GoodyHutSubType *, std::__1::allocator<GameCore::Definition::GoodyHutSubType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GoodyHutSubType *, std::__1::allocator<GameCore::Definition::GoodyHutSubType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GoodyHutSubType_XP2">> {
public:
    // XP2 declaration 0x2246b50
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249170
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0ec0
    void clear();
    // XP2 declaration 0x22d0440
    void reserve(uint32_t count);
    // XP2 declaration 0x22d0480
    uint32_t size() const;
    // XP2 declaration 0x22d0490
    void push_back(GameCore::Definition::GoodyHutSubType_XP2 * value);
    // XP2 declaration 0x231c240
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator"> begin();
    // XP2 declaration 0x231c250
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2 *, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2 *, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Gossip">> {
public:
    // XP2 declaration 0x2246b60
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249150
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0f30
    void clear();
    // XP2 declaration 0x22d0c70
    void reserve(uint32_t count);
    // XP2 declaration 0x22d0cb0
    uint32_t size() const;
    // XP2 declaration 0x22d0cc0
    void push_back(GameCore::Definition::Gossip * value);
    // XP2 declaration 0x231c2a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator"> begin();
    // XP2 declaration 0x231c2b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator"> end();
    // XP2 declaration 0x2756db0
    const GameCore::Definition::Gossip * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x295bdf0
    uint32_t GetCount() const;
    // XP2 declaration 0x295be00
    const GameCore::Definition::Gossip * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Gossip *, std::__1::allocator<GameCore::Definition::Gossip *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Gossip *, std::__1::allocator<GameCore::Definition::Gossip *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Government">> {
public:
    // XP2 declaration 0x203af90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator"> begin() const;
    // XP2 declaration 0x203afa0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator"> end() const;
    // XP2 declaration 0x2246b70
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249130
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2288450
    const GameCore::Definition::Government * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22949b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator"> begin();
    // XP2 declaration 0x22949c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator"> end();
    // XP2 declaration 0x22a0fa0
    void clear();
    // XP2 declaration 0x22d14a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d14e0
    void push_back(GameCore::Definition::Government * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Government *, std::__1::allocator<GameCore::Definition::Government *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Government *, std::__1::allocator<GameCore::Definition::Government *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GovernmentBonusName">> {
public:
    // XP2 declaration 0x2246ba0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22490d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a10f0
    void clear();
    // XP2 declaration 0x22d27d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d2820
    void push_back(GameCore::Definition::GovernmentBonusName * value);
    // XP2 declaration 0x231c3b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator"> begin();
    // XP2 declaration 0x231c3c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernmentBonusName *, std::__1::allocator<GameCore::Definition::GovernmentBonusName *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernmentBonusName *, std::__1::allocator<GameCore::Definition::GovernmentBonusName *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GovernmentSlot">> {
public:
    // XP2 declaration 0x203c790
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator"> begin() const;
    // XP2 declaration 0x203c7a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator"> end() const;
    // XP2 declaration 0x2246bb0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22490b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2294e80
    const GameCore::Definition::GovernmentSlot * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a1160
    void clear();
    // XP2 declaration 0x22d3000
    void reserve(uint32_t count);
    // XP2 declaration 0x22d3040
    void push_back(GameCore::Definition::GovernmentSlot * value);
    // XP2 declaration 0x231c410
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator"> begin();
    // XP2 declaration 0x231c420
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernmentSlot *, std::__1::allocator<GameCore::Definition::GovernmentSlot *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernmentSlot *, std::__1::allocator<GameCore::Definition::GovernmentSlot *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GovernmentTier">> {
public:
    // XP2 declaration 0x2246bc0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249090
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22843f0
    const GameCore::Definition::GovernmentTier * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2294de0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator"> begin();
    // XP2 declaration 0x2294df0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator"> end();
    // XP2 declaration 0x22a11d0
    void clear();
    // XP2 declaration 0x22d3810
    void reserve(uint32_t count);
    // XP2 declaration 0x22d3860
    void push_back(GameCore::Definition::GovernmentTier * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernmentTier *, std::__1::allocator<GameCore::Definition::GovernmentTier *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernmentTier *, std::__1::allocator<GameCore::Definition::GovernmentTier *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Government_XP2">> {
public:
    // XP2 declaration 0x2246b90
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22490f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1080
    void clear();
    // XP2 declaration 0x22d1fb0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d1ff0
    uint32_t size() const;
    // XP2 declaration 0x22d2000
    void push_back(GameCore::Definition::Government_XP2 * value);
    // XP2 declaration 0x231c350
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator"> begin();
    // XP2 declaration 0x231c360
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Government_XP2 *, std::__1::allocator<GameCore::Definition::Government_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Government_XP2 *, std::__1::allocator<GameCore::Definition::Government_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Governor">> {
public:
    // XP2 declaration 0x2104320
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::const_iterator"> begin() const;
    // XP2 declaration 0x2104330
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::const_iterator"> end() const;
    // XP2 declaration 0x2246bd0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249070
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2294f10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::iterator"> begin();
    // XP2 declaration 0x2294f20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::iterator"> end();
    // XP2 declaration 0x2295660
    const GameCore::Definition::Governor * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a1240
    void clear();
    // XP2 declaration 0x22d4040
    void reserve(uint32_t count);
    // XP2 declaration 0x22d4080
    void push_back(GameCore::Definition::Governor * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Governor *, std::__1::allocator<GameCore::Definition::Governor *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Governor *, std::__1::allocator<GameCore::Definition::Governor *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GovernorCannotAssign">> {
public:
    // XP2 declaration 0x21d5c10
    const GameCore::Definition::GovernorCannotAssign * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2246bf0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249030
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1320
    void clear();
    // XP2 declaration 0x22d5080
    void reserve(uint32_t count);
    // XP2 declaration 0x22d50c0
    uint32_t size() const;
    // XP2 declaration 0x22d50d0
    void push_back(GameCore::Definition::GovernorCannotAssign * value);
    // XP2 declaration 0x231c540
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator"> begin();
    // XP2 declaration 0x231c550
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator"> end();
    // XP2 declaration 0x242faa0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator"> begin() const;
    // XP2 declaration 0x242fab0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorCannotAssign *, std::__1::allocator<GameCore::Definition::GovernorCannotAssign *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorCannotAssign *, std::__1::allocator<GameCore::Definition::GovernorCannotAssign *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GovernorPromotion">> {
public:
    // XP2 declaration 0x2104360
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator"> begin() const;
    // XP2 declaration 0x2104370
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator"> end() const;
    // XP2 declaration 0x2246c10
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248ff0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2294f40
    const GameCore::Definition::GovernorPromotion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2295640
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator"> begin();
    // XP2 declaration 0x2295650
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator"> end();
    // XP2 declaration 0x22a1400
    void clear();
    // XP2 declaration 0x22d5ba0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d5be0
    void push_back(GameCore::Definition::GovernorPromotion * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotion *, std::__1::allocator<GameCore::Definition::GovernorPromotion *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotion *, std::__1::allocator<GameCore::Definition::GovernorPromotion *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GovernorPromotionCondition">> {
public:
    // XP2 declaration 0x2246c20
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248fd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2295a00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator"> begin();
    // XP2 declaration 0x2295a10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator"> end();
    // XP2 declaration 0x22a1470
    void clear();
    // XP2 declaration 0x22d63b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d63f0
    uint32_t size() const;
    // XP2 declaration 0x22d6400
    void push_back(GameCore::Definition::GovernorPromotionCondition * value);
    // XP2 declaration 0x2b0d920
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator"> begin() const;
    // XP2 declaration 0x2b0d930
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator"> end() const;
    // XP2 declaration 0x2dcebb0
    const GameCore::Definition::GovernorPromotionCondition * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotionCondition *, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GovernorPromotionCondition *, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Governor_XP2">> {
public:
    // XP2 declaration 0x2246be0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2249050
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a12b0
    void clear();
    // XP2 declaration 0x22d4850
    void reserve(uint32_t count);
    // XP2 declaration 0x22d4890
    uint32_t size() const;
    // XP2 declaration 0x22d48a0
    void push_back(GameCore::Definition::Governor_XP2 * value);
    // XP2 declaration 0x231c4e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator"> begin();
    // XP2 declaration 0x231c4f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Governor_XP2 *, std::__1::allocator<GameCore::Definition::Governor_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Governor_XP2 *, std::__1::allocator<GameCore::Definition::Governor_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatPersonClass">> {
public:
    // XP2 declaration 0x20a1060
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator"> begin() const;
    // XP2 declaration 0x20a1070
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator"> end() const;
    // XP2 declaration 0x2246c70
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248f30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2287630
    const GameCore::Definition::GreatPersonClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2295b50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator"> begin();
    // XP2 declaration 0x2295b60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator"> end();
    // XP2 declaration 0x22a16a0
    void clear();
    // XP2 declaration 0x22d77e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d7820
    void push_back(GameCore::Definition::GreatPersonClass * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatPersonClass *, std::__1::allocator<GameCore::Definition::GreatPersonClass *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatPersonClass *, std::__1::allocator<GameCore::Definition::GreatPersonClass *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatPersonIndividual">> {
public:
    // XP2 declaration 0x2246c80
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248f10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228cc80
    const GameCore::Definition::GreatPersonIndividual * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2295f70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::iterator"> begin();
    // XP2 declaration 0x2295f80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::iterator"> end();
    // XP2 declaration 0x22a1710
    void clear();
    // XP2 declaration 0x22d7ff0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d8030
    void push_back(GameCore::Definition::GreatPersonIndividual * value);
    // XP2 declaration 0x25c5b70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::const_iterator"> begin() const;
    // XP2 declaration 0x25c5b80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatPersonIndividual *, std::__1::allocator<GameCore::Definition::GreatPersonIndividual *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatPersonIndividual *, std::__1::allocator<GameCore::Definition::GreatPersonIndividual *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatWork">> {
public:
    // XP2 declaration 0x2246c90
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248ef0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22960b0
    const GameCore::Definition::GreatWork * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2296430
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::iterator"> begin();
    // XP2 declaration 0x2296440
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::iterator"> end();
    // XP2 declaration 0x22a1780
    void clear();
    // XP2 declaration 0x22d8810
    void reserve(uint32_t count);
    // XP2 declaration 0x22d8860
    void push_back(GameCore::Definition::GreatWork * value);
    // XP2 declaration 0x264cce0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::const_iterator"> begin() const;
    // XP2 declaration 0x264ccf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork *, std::__1::allocator<GameCore::Definition::GreatWork *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork *, std::__1::allocator<GameCore::Definition::GreatWork *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatWorkObjectType">> {
public:
    // XP2 declaration 0x203c0b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator"> begin() const;
    // XP2 declaration 0x203c0c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator"> end() const;
    // XP2 declaration 0x2246cf0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248e30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22876e0
    const GameCore::Definition::GreatWorkObjectType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2296890
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator"> begin();
    // XP2 declaration 0x22968a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator"> end();
    // XP2 declaration 0x22a1a20
    void clear();
    // XP2 declaration 0x22da9a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22da9e0
    void push_back(GameCore::Definition::GreatWorkObjectType * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWorkObjectType *, std::__1::allocator<GameCore::Definition::GreatWorkObjectType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWorkObjectType *, std::__1::allocator<GameCore::Definition::GreatWorkObjectType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatWorkSlotType">> {
public:
    // XP2 declaration 0x2246d00
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248e10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2296970
    const GameCore::Definition::GreatWorkSlotType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a1a90
    void clear();
    // XP2 declaration 0x22db1b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22db200
    void push_back(GameCore::Definition::GreatWorkSlotType * value);
    // XP2 declaration 0x231c8c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator"> begin();
    // XP2 declaration 0x231c8d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator"> end();
    // XP2 declaration 0x295cb90
    const GameCore::Definition::GreatWorkSlotType * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWorkSlotType *, std::__1::allocator<GameCore::Definition::GreatWorkSlotType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWorkSlotType *, std::__1::allocator<GameCore::Definition::GreatWorkSlotType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatWork_ImprovementType">> {
public:
    // XP2 declaration 0x2246ca0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248ed0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a17f0
    void clear();
    // XP2 declaration 0x22d9040
    void reserve(uint32_t count);
    // XP2 declaration 0x22d9080
    uint32_t size() const;
    // XP2 declaration 0x22d9090
    void push_back(GameCore::Definition::GreatWork_ImprovementType * value);
    // XP2 declaration 0x231c780
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator"> begin();
    // XP2 declaration 0x231c790
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator"> end();
    // XP2 declaration 0x264cd20
    const GameCore::Definition::GreatWork_ImprovementType * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork_ImprovementType *, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork_ImprovementType *, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::GreatWork_MODE">> {
public:
    // XP2 declaration 0x2246cb0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248eb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1860
    void clear();
    // XP2 declaration 0x22d9870
    void reserve(uint32_t count);
    // XP2 declaration 0x22d98b0
    uint32_t size() const;
    // XP2 declaration 0x22d98c0
    void push_back(GameCore::Definition::GreatWork_MODE * value);
    // XP2 declaration 0x231c7e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator"> begin();
    // XP2 declaration 0x231c7f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork_MODE *, std::__1::allocator<GameCore::Definition::GreatWork_MODE *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::GreatWork_MODE *, std::__1::allocator<GameCore::Definition::GreatWork_MODE *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Happiness">> {
public:
    // XP2 declaration 0x2246d10
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248df0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1b00
    void clear();
    // XP2 declaration 0x22db9e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22dba30
    void push_back(GameCore::Definition::Happiness * value);
    // XP2 declaration 0x231c920
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator"> begin();
    // XP2 declaration 0x231c930
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator"> end();
    // XP2 declaration 0x2473d70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator"> begin() const;
    // XP2 declaration 0x2473d80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Happiness *, std::__1::allocator<GameCore::Definition::Happiness *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Happiness *, std::__1::allocator<GameCore::Definition::Happiness *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Happiness_XP1">> {
public:
    // XP2 declaration 0x2246d20
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248dd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1b70
    void clear();
    // XP2 declaration 0x22dc210
    void reserve(uint32_t count);
    // XP2 declaration 0x22dc250
    uint32_t size() const;
    // XP2 declaration 0x22dc260
    void push_back(GameCore::Definition::Happiness_XP1 * value);
    // XP2 declaration 0x231c980
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator"> begin();
    // XP2 declaration 0x231c990
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Happiness_XP1 *, std::__1::allocator<GameCore::Definition::Happiness_XP1 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Happiness_XP1 *, std::__1::allocator<GameCore::Definition::Happiness_XP1 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::HeroClass">> {
public:
    // XP2 declaration 0x20e32c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator"> begin() const;
    // XP2 declaration 0x20e32d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator"> end() const;
    // XP2 declaration 0x2246d30
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248db0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2296a50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator"> begin();
    // XP2 declaration 0x2296a60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator"> end();
    // XP2 declaration 0x2296b10
    const GameCore::Definition::HeroClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a1be0
    void clear();
    // XP2 declaration 0x22dca40
    void reserve(uint32_t count);
    // XP2 declaration 0x22dca80
    uint32_t size() const;
    // XP2 declaration 0x22dca90
    void push_back(GameCore::Definition::HeroClass * value);
    // XP2 declaration 0x265a5c0
    uint32_t GetCount() const;
    // XP2 declaration 0x265a730
    const GameCore::Definition::HeroClass * At(uint32_t index) const;
    // XP2 declaration 0x265b730
    const GameCore::Definition::HeroClass * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::HeroClass *, std::__1::allocator<GameCore::Definition::HeroClass *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::HeroClass *, std::__1::allocator<GameCore::Definition::HeroClass *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Improvement">> {
public:
    // XP2 declaration 0x1fe2600
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator"> begin() const;
    // XP2 declaration 0x1fe2610
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator"> end() const;
    // XP2 declaration 0x2246d60
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248d50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282010
    const GameCore::Definition::Improvement * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2296c80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator"> begin();
    // XP2 declaration 0x2296c90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator"> end();
    // XP2 declaration 0x22a1d30
    void clear();
    // XP2 declaration 0x22dd870
    void reserve(uint32_t count);
    // XP2 declaration 0x22dd8b0
    void push_back(GameCore::Definition::Improvement * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement *, std::__1::allocator<GameCore::Definition::Improvement *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement *, std::__1::allocator<GameCore::Definition::Improvement *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Improvement_MODE">> {
public:
    // XP2 declaration 0x2246da0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248cd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1ef0
    void clear();
    // XP2 declaration 0x22de980
    void reserve(uint32_t count);
    // XP2 declaration 0x22de9c0
    uint32_t size() const;
    // XP2 declaration 0x22de9d0
    void push_back(GameCore::Definition::Improvement_MODE * value);
    // XP2 declaration 0x231ca90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator"> begin();
    // XP2 declaration 0x231caa0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_MODE *, std::__1::allocator<GameCore::Definition::Improvement_MODE *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_MODE *, std::__1::allocator<GameCore::Definition::Improvement_MODE *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Improvement_Tourism">> {
public:
    // XP2 declaration 0x2246db0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248cb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22887d0
    const GameCore::Definition::Improvement_Tourism * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2298ba0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator"> begin();
    // XP2 declaration 0x2298bb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator"> end();
    // XP2 declaration 0x22a1f60
    void clear();
    // XP2 declaration 0x22df1b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22df1f0
    uint32_t size() const;
    // XP2 declaration 0x22df200
    void push_back(GameCore::Definition::Improvement_Tourism * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_Tourism *, std::__1::allocator<GameCore::Definition::Improvement_Tourism *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_Tourism *, std::__1::allocator<GameCore::Definition::Improvement_Tourism *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Improvement_XP2">> {
public:
    // XP2 declaration 0x2246e20
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248bd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2270
    void clear();
    // XP2 declaration 0x22e0be0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e0c20
    uint32_t size() const;
    // XP2 declaration 0x22e0c30
    void push_back(GameCore::Definition::Improvement_XP2 * value);
    // XP2 declaration 0x231cb90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator"> begin();
    // XP2 declaration 0x231cba0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator"> end();
    // XP2 declaration 0x288c620
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x288c630
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_XP2 *, std::__1::allocator<GameCore::Definition::Improvement_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_XP2 *, std::__1::allocator<GameCore::Definition::Improvement_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Improvement_YieldsOutsideTerritory">> {
public:
    // XP2 declaration 0x2246e40
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248b90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2350
    void clear();
    // XP2 declaration 0x22e1710
    void reserve(uint32_t count);
    // XP2 declaration 0x22e1750
    uint32_t size() const;
    // XP2 declaration 0x22e1760
    void push_back(GameCore::Definition::Improvement_YieldsOutsideTerritory * value);
    // XP2 declaration 0x231cc00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator"> begin();
    // XP2 declaration 0x231cc10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator"> end();
    // XP2 declaration 0x289c420
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator"> begin() const;
    // XP2 declaration 0x289c430
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory *, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory *, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Leader">> {
public:
    // XP2 declaration 0x2104000
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator"> begin() const;
    // XP2 declaration 0x2104010
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator"> end() const;
    // XP2 declaration 0x2246e60
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248b50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282d20
    const GameCore::Definition::Leader * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2299050
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator"> begin();
    // XP2 declaration 0x2299060
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator"> end();
    // XP2 declaration 0x22a2430
    void clear();
    // XP2 declaration 0x22e2240
    void reserve(uint32_t count);
    // XP2 declaration 0x22e2280
    void push_back(GameCore::Definition::Leader * value);
    // XP2 declaration 0x2d70b60
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x2d70c30
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Leader *, std::__1::allocator<GameCore::Definition::Leader *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Leader *, std::__1::allocator<GameCore::Definition::Leader *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Leader_XP2">> {
public:
    // XP2 declaration 0x2246e70
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248b30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a24a0
    void clear();
    // XP2 declaration 0x22e2a60
    void reserve(uint32_t count);
    // XP2 declaration 0x22e2aa0
    uint32_t size() const;
    // XP2 declaration 0x22e2ab0
    void push_back(GameCore::Definition::Leader_XP2 * value);
    // XP2 declaration 0x231ccd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator"> begin();
    // XP2 declaration 0x231cce0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Leader_XP2 *, std::__1::allocator<GameCore::Definition::Leader_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Leader_XP2 *, std::__1::allocator<GameCore::Definition::Leader_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::LoyaltyLevel">> {
public:
    // XP2 declaration 0x2246e90
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248af0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2580
    void clear();
    // XP2 declaration 0x22e3590
    void reserve(uint32_t count);
    // XP2 declaration 0x22e35d0
    uint32_t size() const;
    // XP2 declaration 0x22e35e0
    void push_back(GameCore::Definition::LoyaltyLevel * value);
    // XP2 declaration 0x231cd60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator"> begin();
    // XP2 declaration 0x231cd70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator"> end();
    // XP2 declaration 0x2878f20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator"> begin() const;
    // XP2 declaration 0x2878f30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator"> end() const;
    // XP2 declaration 0x295d430
    uint32_t GetCount() const;
    // XP2 declaration 0x295d440
    const GameCore::Definition::LoyaltyLevel * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::LoyaltyLevel *, std::__1::allocator<GameCore::Definition::LoyaltyLevel *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::LoyaltyLevel *, std::__1::allocator<GameCore::Definition::LoyaltyLevel *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Map">> {
public:
    // XP2 declaration 0x2246eb0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248ab0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2299890
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::iterator"> begin();
    // XP2 declaration 0x22998a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::iterator"> end();
    // XP2 declaration 0x2299c90
    const GameCore::Definition::Map * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a2660
    void clear();
    // XP2 declaration 0x22e40c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e4110
    void push_back(GameCore::Definition::Map * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Map *, std::__1::allocator<GameCore::Definition::Map *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Map *, std::__1::allocator<GameCore::Definition::Map *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::MapTemperature">> {
public:
    // XP2 declaration 0x2246ee0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248a50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a27b0
    void clear();
    // XP2 declaration 0x22e5420
    void reserve(uint32_t count);
    // XP2 declaration 0x22e5460
    uint32_t size() const;
    // XP2 declaration 0x22e5470
    void push_back(GameCore::Definition::MapTemperature * value);
    // XP2 declaration 0x231ce80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator"> begin();
    // XP2 declaration 0x231ce90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator"> end();
    // XP2 declaration 0x2973e50
    const GameCore::Definition::MapTemperature * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MapTemperature *, std::__1::allocator<GameCore::Definition::MapTemperature *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::MapTemperature *, std::__1::allocator<GameCore::Definition::MapTemperature *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Map_XP2">> {
public:
    // XP2 declaration 0x2246ed0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248a70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2740
    void clear();
    // XP2 declaration 0x22e4bf0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e4c30
    uint32_t size() const;
    // XP2 declaration 0x22e4c40
    void push_back(GameCore::Definition::Map_XP2 * value);
    // XP2 declaration 0x231ce20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator"> begin();
    // XP2 declaration 0x231ce30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Map_XP2 *, std::__1::allocator<GameCore::Definition::Map_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Map_XP2 *, std::__1::allocator<GameCore::Definition::Map_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::MinorCivBonus">> {
public:
    // XP2 declaration 0x2246ef0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248a30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2820
    void clear();
    // XP2 declaration 0x22e5c50
    void reserve(uint32_t count);
    // XP2 declaration 0x22e5c90
    void push_back(GameCore::Definition::MinorCivBonus * value);
    // XP2 declaration 0x231cee0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator"> begin();
    // XP2 declaration 0x231cef0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator"> end();
    // XP2 declaration 0x2604720
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator"> begin() const;
    // XP2 declaration 0x2604730
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MinorCivBonus *, std::__1::allocator<GameCore::Definition::MinorCivBonus *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::MinorCivBonus *, std::__1::allocator<GameCore::Definition::MinorCivBonus *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Moment">> {
public:
    // XP2 declaration 0x2246f00
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248a10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2299d10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator"> begin();
    // XP2 declaration 0x2299d20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator"> end();
    // XP2 declaration 0x22a2890
    void clear();
    // XP2 declaration 0x22e6460
    void reserve(uint32_t count);
    // XP2 declaration 0x22e64a0
    uint32_t size() const;
    // XP2 declaration 0x22e64b0
    void push_back(GameCore::Definition::Moment * value);
    // XP2 declaration 0x295be60
    uint32_t GetCount() const;
    // XP2 declaration 0x295be70
    const GameCore::Definition::Moment * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Moment *, std::__1::allocator<GameCore::Definition::Moment *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Moment *, std::__1::allocator<GameCore::Definition::Moment *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::MomentDataType">> {
public:
    // XP2 declaration 0x2246f10
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22489f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2900
    void clear();
    // XP2 declaration 0x22e6c90
    void reserve(uint32_t count);
    // XP2 declaration 0x22e6cd0
    uint32_t size() const;
    // XP2 declaration 0x22e6ce0
    void push_back(GameCore::Definition::MomentDataType * value);
    // XP2 declaration 0x231cf80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator"> begin();
    // XP2 declaration 0x231cf90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MomentDataType *, std::__1::allocator<GameCore::Definition::MomentDataType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::MomentDataType *, std::__1::allocator<GameCore::Definition::MomentDataType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::MomentIllustrationType">> {
public:
    // XP2 declaration 0x2246f30
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22489b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a29e0
    void clear();
    // XP2 declaration 0x22e77c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e7800
    uint32_t size() const;
    // XP2 declaration 0x22e7810
    void push_back(GameCore::Definition::MomentIllustrationType * value);
    // XP2 declaration 0x231d010
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator"> begin();
    // XP2 declaration 0x231d020
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::MomentIllustrationType *, std::__1::allocator<GameCore::Definition::MomentIllustrationType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::MomentIllustrationType *, std::__1::allocator<GameCore::Definition::MomentIllustrationType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Month">> {
public:
    // XP2 declaration 0x2246f40
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248990
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2a50
    void clear();
    // XP2 declaration 0x22e7ff0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e8040
    void push_back(GameCore::Definition::Month * value);
    // XP2 declaration 0x231d070
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator"> begin();
    // XP2 declaration 0x231d080
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator"> end();
    // XP2 declaration 0x2965180
    const GameCore::Definition::Month * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Month *, std::__1::allocator<GameCore::Definition::Month *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Month *, std::__1::allocator<GameCore::Definition::Month *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedDesert">> {
public:
    // XP2 declaration 0x2246f70
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248930
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2299f00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator"> begin();
    // XP2 declaration 0x2299f10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator"> end();
    // XP2 declaration 0x2299f90
    const GameCore::Definition::NamedDesert * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a2ba0
    void clear();
    // XP2 declaration 0x22e8e20
    void reserve(uint32_t count);
    // XP2 declaration 0x22e8e60
    uint32_t size() const;
    // XP2 declaration 0x22e8e70
    void push_back(GameCore::Definition::NamedDesert * value);
    // XP2 declaration 0x295d850
    uint32_t GetCount() const;
    // XP2 declaration 0x295d860
    const GameCore::Definition::NamedDesert * At(uint32_t index) const;
    // XP2 declaration 0x2df2ae0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2af0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedDesert *, std::__1::allocator<GameCore::Definition::NamedDesert *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedDesert *, std::__1::allocator<GameCore::Definition::NamedDesert *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedLake">> {
public:
    // XP2 declaration 0x2246f90
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22488f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a010
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator"> begin();
    // XP2 declaration 0x229a020
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator"> end();
    // XP2 declaration 0x229a0a0
    const GameCore::Definition::NamedLake * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a2c80
    void clear();
    // XP2 declaration 0x22e9950
    void reserve(uint32_t count);
    // XP2 declaration 0x22e9990
    uint32_t size() const;
    // XP2 declaration 0x22e99a0
    void push_back(GameCore::Definition::NamedLake * value);
    // XP2 declaration 0x2df2d50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2d60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedLake *, std::__1::allocator<GameCore::Definition::NamedLake *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedLake *, std::__1::allocator<GameCore::Definition::NamedLake *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedMountain">> {
public:
    // XP2 declaration 0x2246fb0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22488b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a120
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator"> begin();
    // XP2 declaration 0x229a130
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator"> end();
    // XP2 declaration 0x229a1b0
    const GameCore::Definition::NamedMountain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a2d60
    void clear();
    // XP2 declaration 0x22ea480
    void reserve(uint32_t count);
    // XP2 declaration 0x22ea4c0
    uint32_t size() const;
    // XP2 declaration 0x22ea4d0
    void push_back(GameCore::Definition::NamedMountain * value);
    // XP2 declaration 0x295da70
    uint32_t GetCount() const;
    // XP2 declaration 0x295da80
    const GameCore::Definition::NamedMountain * At(uint32_t index) const;
    // XP2 declaration 0x2df2c10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2c20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedMountain *, std::__1::allocator<GameCore::Definition::NamedMountain *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedMountain *, std::__1::allocator<GameCore::Definition::NamedMountain *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedOcean">> {
public:
    // XP2 declaration 0x2246fd0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248870
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a230
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator"> begin();
    // XP2 declaration 0x229a240
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator"> end();
    // XP2 declaration 0x229a2c0
    const GameCore::Definition::NamedOcean * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a2e40
    void clear();
    // XP2 declaration 0x22eafb0
    void reserve(uint32_t count);
    // XP2 declaration 0x22eaff0
    uint32_t size() const;
    // XP2 declaration 0x22eb000
    void push_back(GameCore::Definition::NamedOcean * value);
    // XP2 declaration 0x2df2e90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2ea0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedOcean *, std::__1::allocator<GameCore::Definition::NamedOcean *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedOcean *, std::__1::allocator<GameCore::Definition::NamedOcean *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedRiver">> {
public:
    // XP2 declaration 0x2246ff0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248830
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a340
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator"> begin();
    // XP2 declaration 0x229a350
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator"> end();
    // XP2 declaration 0x229a3d0
    const GameCore::Definition::NamedRiver * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a2f20
    void clear();
    // XP2 declaration 0x22ebae0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ebb30
    void push_back(GameCore::Definition::NamedRiver * value);
    // XP2 declaration 0x2dea2d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator"> begin() const;
    // XP2 declaration 0x2dea2e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedRiver *, std::__1::allocator<GameCore::Definition::NamedRiver *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedRiver *, std::__1::allocator<GameCore::Definition::NamedRiver *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedSea">> {
public:
    // XP2 declaration 0x2247010
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22487f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a450
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator"> begin();
    // XP2 declaration 0x229a460
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator"> end();
    // XP2 declaration 0x229a4e0
    const GameCore::Definition::NamedSea * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a3000
    void clear();
    // XP2 declaration 0x22ec610
    void reserve(uint32_t count);
    // XP2 declaration 0x22ec650
    uint32_t size() const;
    // XP2 declaration 0x22ec660
    void push_back(GameCore::Definition::NamedSea * value);
    // XP2 declaration 0x2df2fd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator"> begin() const;
    // XP2 declaration 0x2df2fe0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedSea *, std::__1::allocator<GameCore::Definition::NamedSea *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedSea *, std::__1::allocator<GameCore::Definition::NamedSea *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NamedVolcano">> {
public:
    // XP2 declaration 0x2247030
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22487b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a560
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator"> begin();
    // XP2 declaration 0x229a570
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator"> end();
    // XP2 declaration 0x229a5f0
    const GameCore::Definition::NamedVolcano * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a30e0
    void clear();
    // XP2 declaration 0x22ed140
    void reserve(uint32_t count);
    // XP2 declaration 0x22ed190
    void push_back(GameCore::Definition::NamedVolcano * value);
    // XP2 declaration 0x2dd96c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator"> begin() const;
    // XP2 declaration 0x2dd96d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedVolcano *, std::__1::allocator<GameCore::Definition::NamedVolcano *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NamedVolcano *, std::__1::allocator<GameCore::Definition::NamedVolcano *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::NodeDefinition">> {
public:
    // XP2 declaration 0x2247050
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248770
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a31c0
    void clear();
    // XP2 declaration 0x22edc70
    void reserve(uint32_t count);
    // XP2 declaration 0x22edcb0
    uint32_t size() const;
    // XP2 declaration 0x22edcc0
    void push_back(GameCore::Definition::NodeDefinition * value);
    // XP2 declaration 0x231d320
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator"> begin();
    // XP2 declaration 0x231d330
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator"> end();
    // XP2 declaration 0x26b85e0
    const GameCore::Definition::NodeDefinition * At(uint32_t index) const;
    // XP2 declaration 0x26c19b0
    uint32_t GetCount() const;
    // XP2 declaration 0x26eee90
    const GameCore::Definition::NodeDefinition * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::NodeDefinition *, std::__1::allocator<GameCore::Definition::NodeDefinition *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::NodeDefinition *, std::__1::allocator<GameCore::Definition::NodeDefinition *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Notification">> {
public:
    // XP2 declaration 0x2247060
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248750
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3230
    void clear();
    // XP2 declaration 0x22ee4a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ee4e0
    uint32_t size() const;
    // XP2 declaration 0x22ee4f0
    void push_back(GameCore::Definition::Notification * value);
    // XP2 declaration 0x231d380
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator"> begin();
    // XP2 declaration 0x231d390
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator"> end();
    // XP2 declaration 0x2c82d50
    uint32_t GetCount() const;
    // XP2 declaration 0x2c85120
    const GameCore::Definition::Notification * At(uint32_t index) const;
    // XP2 declaration 0x2d2fab0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator"> begin() const;
    // XP2 declaration 0x2d2fac0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Notification *, std::__1::allocator<GameCore::Definition::Notification *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Notification *, std::__1::allocator<GameCore::Definition::Notification *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::PlotEvalCondition">> {
public:
    // XP2 declaration 0x2112f90
    uint32_t GetCount() const;
    // XP2 declaration 0x2112fa0
    uint32_t size() const;
    // XP2 declaration 0x2112fb0
    const GameCore::Definition::PlotEvalCondition * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2126ab0
    const GameCore::Definition::PlotEvalCondition * At(uint32_t index) const;
    // XP2 declaration 0x2247080
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248710
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3310
    void clear();
    // XP2 declaration 0x22eefd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ef010
    void push_back(GameCore::Definition::PlotEvalCondition * value);
    // XP2 declaration 0x231d3f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator"> begin();
    // XP2 declaration 0x231d400
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator"> end();
    // XP2 declaration 0x295c290
    const GameCore::Definition::PlotEvalCondition * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::PlotEvalCondition *, std::__1::allocator<GameCore::Definition::PlotEvalCondition *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::PlotEvalCondition *, std::__1::allocator<GameCore::Definition::PlotEvalCondition *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Policy">> {
public:
    // XP2 declaration 0x203b120
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator"> begin() const;
    // XP2 declaration 0x203b130
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator"> end() const;
    // XP2 declaration 0x210c780
    const GameCore::Definition::Policy * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247090
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22486f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229a730
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator"> begin();
    // XP2 declaration 0x229a740
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator"> end();
    // XP2 declaration 0x22a3380
    void clear();
    // XP2 declaration 0x22ef7f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ef830
    void push_back(GameCore::Definition::Policy * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Policy *, std::__1::allocator<GameCore::Definition::Policy *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Policy *, std::__1::allocator<GameCore::Definition::Policy *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Policy_XP1">> {
public:
    // XP2 declaration 0x22470b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22486b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ab60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator"> begin();
    // XP2 declaration 0x229ab70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator"> end();
    // XP2 declaration 0x22a3460
    void clear();
    // XP2 declaration 0x22f0300
    void reserve(uint32_t count);
    // XP2 declaration 0x22f0340
    uint32_t size() const;
    // XP2 declaration 0x22f0350
    void push_back(GameCore::Definition::Policy_XP1 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Policy_XP1 *, std::__1::allocator<GameCore::Definition::Policy_XP1 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Policy_XP1 *, std::__1::allocator<GameCore::Definition::Policy_XP1 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Project">> {
public:
    // XP2 declaration 0x1fe2750
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::const_iterator"> begin() const;
    // XP2 declaration 0x1fe2760
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::const_iterator"> end() const;
    // XP2 declaration 0x210e360
    const GameCore::Definition::Project * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22470e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248650
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229abf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::iterator"> begin();
    // XP2 declaration 0x229ac00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::iterator"> end();
    // XP2 declaration 0x22a35b0
    void clear();
    // XP2 declaration 0x22f1120
    void reserve(uint32_t count);
    // XP2 declaration 0x22f1160
    void push_back(GameCore::Definition::Project * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project *, std::__1::allocator<GameCore::Definition::Project *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Project *, std::__1::allocator<GameCore::Definition::Project *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Project_MODE">> {
public:
    // XP2 declaration 0x2247110
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22485f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3700
    void clear();
    // XP2 declaration 0x22f1f30
    void reserve(uint32_t count);
    // XP2 declaration 0x22f1f70
    uint32_t size() const;
    // XP2 declaration 0x22f1f80
    void push_back(GameCore::Definition::Project_MODE * value);
    // XP2 declaration 0x231d5b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator"> begin();
    // XP2 declaration 0x231d5c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_MODE *, std::__1::allocator<GameCore::Definition::Project_MODE *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_MODE *, std::__1::allocator<GameCore::Definition::Project_MODE *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Project_XP1">> {
public:
    // XP2 declaration 0x2247130
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22485b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a37e0
    void clear();
    // XP2 declaration 0x22f2a60
    void reserve(uint32_t count);
    // XP2 declaration 0x22f2aa0
    uint32_t size() const;
    // XP2 declaration 0x22f2ab0
    void push_back(GameCore::Definition::Project_XP1 * value);
    // XP2 declaration 0x231d620
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator"> begin();
    // XP2 declaration 0x231d630
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_XP1 *, std::__1::allocator<GameCore::Definition::Project_XP1 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_XP1 *, std::__1::allocator<GameCore::Definition::Project_XP1 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Project_XP2">> {
public:
    // XP2 declaration 0x2247140
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248590
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ba00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator"> begin();
    // XP2 declaration 0x229ba10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator"> end();
    // XP2 declaration 0x22a3850
    void clear();
    // XP2 declaration 0x22f3280
    void reserve(uint32_t count);
    // XP2 declaration 0x22f32c0
    uint32_t size() const;
    // XP2 declaration 0x22f32d0
    void push_back(GameCore::Definition::Project_XP2 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_XP2 *, std::__1::allocator<GameCore::Definition::Project_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Project_XP2 *, std::__1::allocator<GameCore::Definition::Project_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::ProposalBlocker">> {
public:
    // XP2 declaration 0x2247170
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248530
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a39a0
    void clear();
    // XP2 declaration 0x22f40a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f40e0
    uint32_t size() const;
    // XP2 declaration 0x22f40f0
    void push_back(GameCore::Definition::ProposalBlocker * value);
    // XP2 declaration 0x231d6e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator"> begin();
    // XP2 declaration 0x231d6f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ProposalBlocker *, std::__1::allocator<GameCore::Definition::ProposalBlocker *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::ProposalBlocker *, std::__1::allocator<GameCore::Definition::ProposalBlocker *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::ProposalType">> {
public:
    // XP2 declaration 0x2247180
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248510
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3a10
    void clear();
    // XP2 declaration 0x22f48d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f4910
    uint32_t size() const;
    // XP2 declaration 0x22f4920
    void push_back(GameCore::Definition::ProposalType * value);
    // XP2 declaration 0x231d740
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator"> begin();
    // XP2 declaration 0x231d750
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator"> end();
    // XP2 declaration 0x27ba840
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator"> begin() const;
    // XP2 declaration 0x27ba850
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ProposalType *, std::__1::allocator<GameCore::Definition::ProposalType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::ProposalType *, std::__1::allocator<GameCore::Definition::ProposalType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::PseudoYield">> {
public:
    // XP2 declaration 0x203c770
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator"> begin() const;
    // XP2 declaration 0x203c780
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator"> end() const;
    // XP2 declaration 0x210f040
    const GameCore::Definition::PseudoYield * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247190
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22484f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3a80
    void clear();
    // XP2 declaration 0x22f5100
    void reserve(uint32_t count);
    // XP2 declaration 0x22f5140
    void push_back(GameCore::Definition::PseudoYield * value);
    // XP2 declaration 0x231d7c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator"> begin();
    // XP2 declaration 0x231d7d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::PseudoYield *, std::__1::allocator<GameCore::Definition::PseudoYield *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::PseudoYield *, std::__1::allocator<GameCore::Definition::PseudoYield *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Quest">> {
public:
    // XP2 declaration 0x22471a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22484d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3af0
    void clear();
    // XP2 declaration 0x22f5910
    void reserve(uint32_t count);
    // XP2 declaration 0x22f5960
    void push_back(GameCore::Definition::Quest * value);
    // XP2 declaration 0x231d820
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::iterator"> begin();
    // XP2 declaration 0x231d830
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::iterator"> end();
    // XP2 declaration 0x295cd80
    const GameCore::Definition::Quest * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Quest *, std::__1::allocator<GameCore::Definition::Quest *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Quest *, std::__1::allocator<GameCore::Definition::Quest *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::RandomAgenda">> {
public:
    // XP2 declaration 0x22471b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22484b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22825c0
    const GameCore::Definition::RandomAgenda * AtRow(int32_t rowid) const;
    // XP2 declaration 0x229beb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator"> begin();
    // XP2 declaration 0x229bec0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator"> end();
    // XP2 declaration 0x22a3b60
    void clear();
    // XP2 declaration 0x22f6140
    void reserve(uint32_t count);
    // XP2 declaration 0x22f6190
    void push_back(GameCore::Definition::RandomAgenda * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgenda *, std::__1::allocator<GameCore::Definition::RandomAgenda *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgenda *, std::__1::allocator<GameCore::Definition::RandomAgenda *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::RandomAgendaForCivic">> {
public:
    // XP2 declaration 0x22471f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248430
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229c220
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator"> begin();
    // XP2 declaration 0x229c230
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator"> end();
    // XP2 declaration 0x22a3d20
    void clear();
    // XP2 declaration 0x22f77a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f77e0
    uint32_t size() const;
    // XP2 declaration 0x22f77f0
    void push_back(GameCore::Definition::RandomAgendaForCivic * value);
    // XP2 declaration 0x2b02740
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator"> begin() const;
    // XP2 declaration 0x2b02750
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgendaForCivic *, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgendaForCivic *, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::RandomAgendaInEra">> {
public:
    // XP2 declaration 0x2247200
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248410
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229c680
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator"> begin();
    // XP2 declaration 0x229c690
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator"> end();
    // XP2 declaration 0x22a3d90
    void clear();
    // XP2 declaration 0x22f7fd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f8010
    uint32_t size() const;
    // XP2 declaration 0x22f8020
    void push_back(GameCore::Definition::RandomAgendaInEra * value);
    // XP2 declaration 0x29fb9f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator"> begin() const;
    // XP2 declaration 0x29fba00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgendaInEra *, std::__1::allocator<GameCore::Definition::RandomAgendaInEra *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgendaInEra *, std::__1::allocator<GameCore::Definition::RandomAgendaInEra *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::RandomAgenda_XP2">> {
public:
    // XP2 declaration 0x22471c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248490
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229c740
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator"> begin();
    // XP2 declaration 0x229c750
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator"> end();
    // XP2 declaration 0x22a3bd0
    void clear();
    // XP2 declaration 0x22f6970
    void reserve(uint32_t count);
    // XP2 declaration 0x22f69b0
    uint32_t size() const;
    // XP2 declaration 0x22f69c0
    void push_back(GameCore::Definition::RandomAgenda_XP2 * value);
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgenda_XP2 *, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomAgenda_XP2 *, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::RandomEvent">> {
public:
    // XP2 declaration 0x2247210
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22483f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229c7d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator"> begin();
    // XP2 declaration 0x229c7e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator"> end();
    // XP2 declaration 0x229d9d0
    const GameCore::Definition::RandomEvent * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a3e00
    void clear();
    // XP2 declaration 0x22f8800
    void reserve(uint32_t count);
    // XP2 declaration 0x22f8850
    void push_back(GameCore::Definition::RandomEvent * value);
    // XP2 declaration 0x2602630
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator"> begin() const;
    // XP2 declaration 0x2602640
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent *, std::__1::allocator<GameCore::Definition::RandomEvent *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::RandomEvent *, std::__1::allocator<GameCore::Definition::RandomEvent *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::RealismSetting">> {
public:
    // XP2 declaration 0x22472d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248270
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4340
    void clear();
    // XP2 declaration 0x22fb130
    void reserve(uint32_t count);
    // XP2 declaration 0x22fb170
    uint32_t size() const;
    // XP2 declaration 0x22fb180
    void push_back(GameCore::Definition::RealismSetting * value);
    // XP2 declaration 0x231dc10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator"> begin();
    // XP2 declaration 0x231dc20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator"> end();
    // XP2 declaration 0x25f2b60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator"> begin() const;
    // XP2 declaration 0x25f2b70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator"> end() const;
    // XP2 declaration 0x295def0
    uint32_t GetCount() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::RealismSetting *, std::__1::allocator<GameCore::Definition::RealismSetting *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::RealismSetting *, std::__1::allocator<GameCore::Definition::RealismSetting *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Religion">> {
public:
    // XP2 declaration 0x217a4c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator"> begin() const;
    // XP2 declaration 0x217a4d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator"> end() const;
    // XP2 declaration 0x22472e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248250
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2289e10
    const GameCore::Definition::Religion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a43b0
    void clear();
    // XP2 declaration 0x22fb960
    void reserve(uint32_t count);
    // XP2 declaration 0x22fb9a0
    void push_back(GameCore::Definition::Religion * value);
    // XP2 declaration 0x231dc70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator"> begin();
    // XP2 declaration 0x231dc80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Religion *, std::__1::allocator<GameCore::Definition::Religion *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Religion *, std::__1::allocator<GameCore::Definition::Religion *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Resolution">> {
public:
    // XP2 declaration 0x203d630
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::const_iterator"> begin() const;
    // XP2 declaration 0x203d640
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::const_iterator"> end() const;
    // XP2 declaration 0x210e3d0
    const GameCore::Definition::Resolution * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22472f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248230
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4420
    void clear();
    // XP2 declaration 0x22fc170
    void reserve(uint32_t count);
    // XP2 declaration 0x22fc1b0
    void push_back(GameCore::Definition::Resolution * value);
    // XP2 declaration 0x231dcd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::iterator"> begin();
    // XP2 declaration 0x231dce0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resolution *, std::__1::allocator<GameCore::Definition::Resolution *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Resolution *, std::__1::allocator<GameCore::Definition::Resolution *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Resource">> {
public:
    // XP2 declaration 0x1ffc5e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::const_iterator"> begin() const;
    // XP2 declaration 0x1ffc5f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::const_iterator"> end() const;
    // XP2 declaration 0x2247310
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22481f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2283720
    const GameCore::Definition::Resource * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a4500
    void clear();
    // XP2 declaration 0x22fcc80
    void reserve(uint32_t count);
    // XP2 declaration 0x22fccc0
    void push_back(GameCore::Definition::Resource * value);
    // XP2 declaration 0x231dd60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::iterator"> begin();
    // XP2 declaration 0x231dd70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource *, std::__1::allocator<GameCore::Definition::Resource *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource *, std::__1::allocator<GameCore::Definition::Resource *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::ResourceCorporation">> {
public:
    // XP2 declaration 0x22473b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22480b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4960
    void clear();
    // XP2 declaration 0x22ff9e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ffa20
    uint32_t size() const;
    // XP2 declaration 0x22ffa30
    void push_back(GameCore::Definition::ResourceCorporation * value);
    // XP2 declaration 0x231dfc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator"> begin();
    // XP2 declaration 0x231dfd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator"> end();
    // XP2 declaration 0x2d987d0
    const GameCore::Definition::ResourceCorporation * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ResourceCorporation *, std::__1::allocator<GameCore::Definition::ResourceCorporation *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::ResourceCorporation *, std::__1::allocator<GameCore::Definition::ResourceCorporation *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::ResourceIndustry">> {
public:
    // XP2 declaration 0x22473c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248090
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a49d0
    void clear();
    // XP2 declaration 0x2300210
    void reserve(uint32_t count);
    // XP2 declaration 0x2300250
    uint32_t size() const;
    // XP2 declaration 0x2300260
    void push_back(GameCore::Definition::ResourceIndustry * value);
    // XP2 declaration 0x231e020
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator"> begin();
    // XP2 declaration 0x231e030
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ResourceIndustry *, std::__1::allocator<GameCore::Definition::ResourceIndustry *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::ResourceIndustry *, std::__1::allocator<GameCore::Definition::ResourceIndustry *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Resource_Condition">> {
public:
    // XP2 declaration 0x2247320
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22481d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4570
    void clear();
    // XP2 declaration 0x22fd490
    void reserve(uint32_t count);
    // XP2 declaration 0x22fd4d0
    uint32_t size() const;
    // XP2 declaration 0x22fd4e0
    void push_back(GameCore::Definition::Resource_Condition * value);
    // XP2 declaration 0x231ddb0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator"> begin();
    // XP2 declaration 0x231ddc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator"> end();
    // XP2 declaration 0x2b74820
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator"> begin() const;
    // XP2 declaration 0x2b74830
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_Condition *, std::__1::allocator<GameCore::Definition::Resource_Condition *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_Condition *, std::__1::allocator<GameCore::Definition::Resource_Condition *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Resource_Consumption">> {
public:
    // XP2 declaration 0x20ded20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator"> begin() const;
    // XP2 declaration 0x20ded30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator"> end() const;
    // XP2 declaration 0x2247330
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22481b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a45e0
    void clear();
    // XP2 declaration 0x22fdcc0
    void reserve(uint32_t count);
    // XP2 declaration 0x22fdd00
    uint32_t size() const;
    // XP2 declaration 0x22fdd10
    void push_back(GameCore::Definition::Resource_Consumption * value);
    // XP2 declaration 0x231de10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator"> begin();
    // XP2 declaration 0x231de20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_Consumption *, std::__1::allocator<GameCore::Definition::Resource_Consumption *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Resource_Consumption *, std::__1::allocator<GameCore::Definition::Resource_Consumption *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Route">> {
public:
    // XP2 declaration 0x22473d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248070
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4a40
    void clear();
    // XP2 declaration 0x2300a40
    void reserve(uint32_t count);
    // XP2 declaration 0x2300a90
    void push_back(GameCore::Definition::Route * value);
    // XP2 declaration 0x231e080
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator"> begin();
    // XP2 declaration 0x231e090
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator"> end();
    // XP2 declaration 0x23209f0
    const GameCore::Definition::Route * AtRow(int32_t rowid) const;
    // XP2 declaration 0x261fae0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator"> begin() const;
    // XP2 declaration 0x261faf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Route *, std::__1::allocator<GameCore::Definition::Route *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Route *, std::__1::allocator<GameCore::Definition::Route *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Route_XP2">> {
public:
    // XP2 declaration 0x2189e30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x2189e40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator"> end() const;
    // XP2 declaration 0x2247400
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2248010
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4b90
    void clear();
    // XP2 declaration 0x2301870
    void reserve(uint32_t count);
    // XP2 declaration 0x23018b0
    uint32_t size() const;
    // XP2 declaration 0x23018c0
    void push_back(GameCore::Definition::Route_XP2 * value);
    // XP2 declaration 0x231e140
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator"> begin();
    // XP2 declaration 0x231e150
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Route_XP2 *, std::__1::allocator<GameCore::Definition::Route_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Route_XP2 *, std::__1::allocator<GameCore::Definition::Route_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::SavingType">> {
public:
    // XP2 declaration 0x210d3d0
    uint32_t GetCount() const;
    // XP2 declaration 0x210d3e0
    uint32_t size() const;
    // XP2 declaration 0x210d500
    const GameCore::Definition::SavingType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247410
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247ff0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4c00
    void clear();
    // XP2 declaration 0x23020a0
    void reserve(uint32_t count);
    // XP2 declaration 0x23020e0
    void push_back(GameCore::Definition::SavingType * value);
    // XP2 declaration 0x231e1a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator"> begin();
    // XP2 declaration 0x231e1b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::SavingType *, std::__1::allocator<GameCore::Definition::SavingType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::SavingType *, std::__1::allocator<GameCore::Definition::SavingType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::ScoringCategory">> {
public:
    // XP2 declaration 0x2247430
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247fb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4ce0
    void clear();
    // XP2 declaration 0x2302bc0
    void reserve(uint32_t count);
    // XP2 declaration 0x2302c00
    uint32_t size() const;
    // XP2 declaration 0x2302c10
    void push_back(GameCore::Definition::ScoringCategory * value);
    // XP2 declaration 0x231e230
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator"> begin();
    // XP2 declaration 0x231e240
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator"> end();
    // XP2 declaration 0x2320ed0
    const GameCore::Definition::ScoringCategory * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2b7c540
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator"> begin() const;
    // XP2 declaration 0x2b7c550
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ScoringCategory *, std::__1::allocator<GameCore::Definition::ScoringCategory *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::ScoringCategory *, std::__1::allocator<GameCore::Definition::ScoringCategory *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::ScoringLineItem">> {
public:
    // XP2 declaration 0x2247440
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247f90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4d50
    void clear();
    // XP2 declaration 0x23033f0
    void reserve(uint32_t count);
    // XP2 declaration 0x2303430
    uint32_t size() const;
    // XP2 declaration 0x2303440
    void push_back(GameCore::Definition::ScoringLineItem * value);
    // XP2 declaration 0x231e290
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator"> begin();
    // XP2 declaration 0x231e2a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator"> end();
    // XP2 declaration 0x2320b50
    const GameCore::Definition::ScoringLineItem * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2425dc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator"> begin() const;
    // XP2 declaration 0x2425dd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::ScoringLineItem *, std::__1::allocator<GameCore::Definition::ScoringLineItem *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::ScoringLineItem *, std::__1::allocator<GameCore::Definition::ScoringLineItem *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Season">> {
public:
    // XP2 declaration 0x2247450
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247f70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4dc0
    void clear();
    // XP2 declaration 0x2303c20
    void reserve(uint32_t count);
    // XP2 declaration 0x2303c70
    void push_back(GameCore::Definition::Season * value);
    // XP2 declaration 0x231e2f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator"> begin();
    // XP2 declaration 0x231e300
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator"> end();
    // XP2 declaration 0x29651d0
    const GameCore::Definition::Season * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Season *, std::__1::allocator<GameCore::Definition::Season *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Season *, std::__1::allocator<GameCore::Definition::Season *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::SecretSociety">> {
public:
    // XP2 declaration 0x2118f00
    uint32_t GetCount() const;
    // XP2 declaration 0x211aa00
    uint32_t size() const;
    // XP2 declaration 0x2247460
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247f50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22952c0
    const GameCore::Definition::SecretSociety * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a4e30
    void clear();
    // XP2 declaration 0x2304450
    void reserve(uint32_t count);
    // XP2 declaration 0x2304490
    void push_back(GameCore::Definition::SecretSociety * value);
    // XP2 declaration 0x231e350
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator"> begin();
    // XP2 declaration 0x231e360
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator"> end();
    // XP2 declaration 0x295d610
    const GameCore::Definition::SecretSociety * At(uint32_t index) const;
    // XP2 declaration 0x295d630
    const GameCore::Definition::SecretSociety * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2dceb80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator"> begin() const;
    // XP2 declaration 0x2dceb90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::SecretSociety *, std::__1::allocator<GameCore::Definition::SecretSociety *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::SecretSociety *, std::__1::allocator<GameCore::Definition::SecretSociety *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::SettlementPreference">> {
public:
    // XP2 declaration 0x210a180
    uint32_t GetCount() const;
    // XP2 declaration 0x210a190
    uint32_t size() const;
    // XP2 declaration 0x210a440
    const GameCore::Definition::SettlementPreference * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247470
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247f30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4ea0
    void clear();
    // XP2 declaration 0x2304c70
    void reserve(uint32_t count);
    // XP2 declaration 0x2304cb0
    void push_back(GameCore::Definition::SettlementPreference * value);
    // XP2 declaration 0x231e3b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator"> begin();
    // XP2 declaration 0x231e3c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator"> end();
    // XP2 declaration 0x295c460
    const GameCore::Definition::SettlementPreference * At(uint32_t index) const;
    // XP2 declaration 0x295c480
    const GameCore::Definition::SettlementPreference * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::SettlementPreference *, std::__1::allocator<GameCore::Definition::SettlementPreference *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::SettlementPreference *, std::__1::allocator<GameCore::Definition::SettlementPreference *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::StartBiasRiver">> {
public:
    // XP2 declaration 0x22474a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247ed0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x228a890
    const GameCore::Definition::StartBiasRiver * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a4ff0
    void clear();
    // XP2 declaration 0x2305a90
    void reserve(uint32_t count);
    // XP2 declaration 0x2305ad0
    uint32_t size() const;
    // XP2 declaration 0x2305ae0
    void push_back(GameCore::Definition::StartBiasRiver * value);
    // XP2 declaration 0x231e490
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator"> begin();
    // XP2 declaration 0x231e4a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartBiasRiver *, std::__1::allocator<GameCore::Definition::StartBiasRiver *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::StartBiasRiver *, std::__1::allocator<GameCore::Definition::StartBiasRiver *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::StartEra">> {
public:
    // XP2 declaration 0x22474c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247e90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2291a60
    const GameCore::Definition::StartEra * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a50d0
    void clear();
    // XP2 declaration 0x23065c0
    void reserve(uint32_t count);
    // XP2 declaration 0x2306610
    void push_back(GameCore::Definition::StartEra * value);
    // XP2 declaration 0x231e520
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::iterator"> begin();
    // XP2 declaration 0x231e530
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::iterator"> end();
    // XP2 declaration 0x2965050
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::const_iterator"> begin() const;
    // XP2 declaration 0x2965060
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartEra *, std::__1::allocator<GameCore::Definition::StartEra *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::StartEra *, std::__1::allocator<GameCore::Definition::StartEra *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::StartEra_XP2">> {
public:
    // XP2 declaration 0x22474d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247e70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5140
    void clear();
    // XP2 declaration 0x2306df0
    void reserve(uint32_t count);
    // XP2 declaration 0x2306e30
    uint32_t size() const;
    // XP2 declaration 0x2306e40
    void push_back(GameCore::Definition::StartEra_XP2 * value);
    // XP2 declaration 0x231e580
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator"> begin();
    // XP2 declaration 0x231e590
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::StartEra_XP2 *, std::__1::allocator<GameCore::Definition::StartEra_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::StartEra_XP2 *, std::__1::allocator<GameCore::Definition::StartEra_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Strategy">> {
public:
    // XP2 declaration 0x20a0f30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator"> begin() const;
    // XP2 declaration 0x20a0f40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator"> end() const;
    // XP2 declaration 0x2114f80
    uint32_t GetCount() const;
    // XP2 declaration 0x2114f90
    uint32_t size() const;
    // XP2 declaration 0x21150b0
    const GameCore::Definition::Strategy * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21dd430
    const GameCore::Definition::Strategy * At(uint32_t index) const;
    // XP2 declaration 0x21de2e0
    const GameCore::Definition::Strategy * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2247530
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247db0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a53e0
    void clear();
    // XP2 declaration 0x2308520
    void reserve(uint32_t count);
    // XP2 declaration 0x2308560
    void push_back(GameCore::Definition::Strategy * value);
    // XP2 declaration 0x231e6f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator"> begin();
    // XP2 declaration 0x231e700
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Strategy *, std::__1::allocator<GameCore::Definition::Strategy *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Strategy *, std::__1::allocator<GameCore::Definition::Strategy *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::TargetType">> {
public:
    // XP2 declaration 0x2247570
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247d30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a55a0
    void clear();
    // XP2 declaration 0x2309630
    void reserve(uint32_t count);
    // XP2 declaration 0x2309670
    void push_back(GameCore::Definition::TargetType * value);
    // XP2 declaration 0x231e7e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator"> begin();
    // XP2 declaration 0x231e7f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TargetType *, std::__1::allocator<GameCore::Definition::TargetType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::TargetType *, std::__1::allocator<GameCore::Definition::TargetType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Technology">> {
public:
    // XP2 declaration 0x20de430
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::const_iterator"> begin() const;
    // XP2 declaration 0x20de440
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::const_iterator"> end() const;
    // XP2 declaration 0x210cdd0
    const GameCore::Definition::Technology * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247580
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247d10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5610
    void clear();
    // XP2 declaration 0x2309e40
    void reserve(uint32_t count);
    // XP2 declaration 0x2309e80
    void push_back(GameCore::Definition::Technology * value);
    // XP2 declaration 0x231e840
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::iterator"> begin();
    // XP2 declaration 0x231e850
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Technology *, std::__1::allocator<GameCore::Definition::Technology *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Technology *, std::__1::allocator<GameCore::Definition::Technology *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Technology_XP2">> {
public:
    // XP2 declaration 0x2247590
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247cf0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5680
    void clear();
    // XP2 declaration 0x230a650
    void reserve(uint32_t count);
    // XP2 declaration 0x230a690
    uint32_t size() const;
    // XP2 declaration 0x230a6a0
    void push_back(GameCore::Definition::Technology_XP2 * value);
    // XP2 declaration 0x231e8a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator"> begin();
    // XP2 declaration 0x231e8b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Technology_XP2 *, std::__1::allocator<GameCore::Definition::Technology_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Technology_XP2 *, std::__1::allocator<GameCore::Definition::Technology_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Terrain">> {
public:
    // XP2 declaration 0x20e3210
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator"> begin() const;
    // XP2 declaration 0x20e3220
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator"> end() const;
    // XP2 declaration 0x22475c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247c90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282160
    const GameCore::Definition::Terrain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a57d0
    void clear();
    // XP2 declaration 0x230b480
    void reserve(uint32_t count);
    // XP2 declaration 0x230b4c0
    void push_back(GameCore::Definition::Terrain * value);
    // XP2 declaration 0x231e960
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator"> begin();
    // XP2 declaration 0x231e970
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Terrain *, std::__1::allocator<GameCore::Definition::Terrain *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Terrain *, std::__1::allocator<GameCore::Definition::Terrain *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::TerrainClass">> {
public:
    // XP2 declaration 0x22475e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247c50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a58b0
    void clear();
    // XP2 declaration 0x230bf90
    void reserve(uint32_t count);
    // XP2 declaration 0x230bfe0
    void push_back(GameCore::Definition::TerrainClass * value);
    // XP2 declaration 0x231e9e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator"> begin();
    // XP2 declaration 0x231e9f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator"> end();
    // XP2 declaration 0x2322c00
    const GameCore::Definition::TerrainClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x254bec0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator"> begin() const;
    // XP2 declaration 0x254bed0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TerrainClass *, std::__1::allocator<GameCore::Definition::TerrainClass *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::TerrainClass *, std::__1::allocator<GameCore::Definition::TerrainClass *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Trait">> {
public:
    // XP2 declaration 0x22475f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247c30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2282970
    const GameCore::Definition::Trait * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a5920
    void clear();
    // XP2 declaration 0x230c7c0
    void reserve(uint32_t count);
    // XP2 declaration 0x230c800
    uint32_t size() const;
    // XP2 declaration 0x230c810
    void push_back(GameCore::Definition::Trait * value);
    // XP2 declaration 0x231ea40
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator"> begin();
    // XP2 declaration 0x231ea50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Trait *, std::__1::allocator<GameCore::Definition::Trait *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Trait *, std::__1::allocator<GameCore::Definition::Trait *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">> {
public:
    // XP2 declaration 0x21120f0
    const GameCore::Definition::TriggeredBehaviorTree * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247610
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247bf0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5a00
    void clear();
    // XP2 declaration 0x230d2f0
    void reserve(uint32_t count);
    // XP2 declaration 0x230d330
    uint32_t size() const;
    // XP2 declaration 0x230d340
    void push_back(GameCore::Definition::TriggeredBehaviorTree * value);
    // XP2 declaration 0x231ead0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator"> begin();
    // XP2 declaration 0x231eae0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TriggeredBehaviorTree *, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::TriggeredBehaviorTree *, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::TurnSegment">> {
public:
    // XP2 declaration 0x2247630
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247bb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5ae0
    void clear();
    // XP2 declaration 0x230de20
    void reserve(uint32_t count);
    // XP2 declaration 0x230de70
    void push_back(GameCore::Definition::TurnSegment * value);
    // XP2 declaration 0x231eb60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator"> begin();
    // XP2 declaration 0x231eb70
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator"> end();
    // XP2 declaration 0x23237b0
    const GameCore::Definition::TurnSegment * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TurnSegment *, std::__1::allocator<GameCore::Definition::TurnSegment *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::TurnSegment *, std::__1::allocator<GameCore::Definition::TurnSegment *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::TurnTimer">> {
public:
    // XP2 declaration 0x2247640
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247b90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5b50
    void clear();
    // XP2 declaration 0x230e650
    void reserve(uint32_t count);
    // XP2 declaration 0x230e690
    uint32_t size() const;
    // XP2 declaration 0x230e6a0
    void push_back(GameCore::Definition::TurnTimer * value);
    // XP2 declaration 0x231ebc0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator"> begin();
    // XP2 declaration 0x231ebd0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator"> end();
    // XP2 declaration 0x2c84d50
    uint32_t GetCount() const;
    // XP2 declaration 0x2c85340
    const GameCore::Definition::TurnTimer * At(uint32_t index) const;
    // XP2 declaration 0x2c85360
    const GameCore::Definition::TurnTimer * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::TurnTimer *, std::__1::allocator<GameCore::Definition::TurnTimer *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::TurnTimer *, std::__1::allocator<GameCore::Definition::TurnTimer *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Type">> {
public:
    // XP2 declaration 0x2247650
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247b70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5bc0
    void clear();
    // XP2 declaration 0x230ee80
    void reserve(uint32_t count);
    // XP2 declaration 0x230eec0
    uint32_t size() const;
    // XP2 declaration 0x230eed0
    void push_back(GameCore::Definition::Type * value);
    // XP2 declaration 0x231ec20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator"> begin();
    // XP2 declaration 0x231ec30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Type *, std::__1::allocator<GameCore::Definition::Type *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Type *, std::__1::allocator<GameCore::Definition::Type *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Unit">> {
public:
    // XP2 declaration 0x1fe2660
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::const_iterator"> begin() const;
    // XP2 declaration 0x1fe2670
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::const_iterator"> end() const;
    // XP2 declaration 0x2114a20
    const GameCore::Definition::Unit * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247660
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247b50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5c30
    void clear();
    // XP2 declaration 0x230f6b0
    void reserve(uint32_t count);
    // XP2 declaration 0x230f6f0
    void push_back(GameCore::Definition::Unit * value);
    // XP2 declaration 0x231ec80
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::iterator"> begin();
    // XP2 declaration 0x231ec90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit *, std::__1::allocator<GameCore::Definition::Unit *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit *, std::__1::allocator<GameCore::Definition::Unit *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitAbility">> {
public:
    // XP2 declaration 0x20e3310
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator"> begin() const;
    // XP2 declaration 0x20e3320
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator"> end() const;
    // XP2 declaration 0x22476c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247a90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5ed0
    void clear();
    // XP2 declaration 0x2311d30
    void reserve(uint32_t count);
    // XP2 declaration 0x2311d80
    void push_back(GameCore::Definition::UnitAbility * value);
    // XP2 declaration 0x231ee50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator"> begin();
    // XP2 declaration 0x231ee60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitAbility *, std::__1::allocator<GameCore::Definition::UnitAbility *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitAbility *, std::__1::allocator<GameCore::Definition::UnitAbility *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitAiType">> {
public:
    // XP2 declaration 0x214f200
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator"> begin() const;
    // XP2 declaration 0x214f210
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator"> end() const;
    // XP2 declaration 0x21a33a0
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x21a6150
    const GameCore::Definition::UnitAiType * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x21c13f0
    const GameCore::Definition::UnitAiType * At(uint32_t index) const;
    // XP2 declaration 0x22476f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247a30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6020
    void clear();
    // XP2 declaration 0x2312b50
    void reserve(uint32_t count);
    // XP2 declaration 0x2312b90
    uint32_t size() const;
    // XP2 declaration 0x2312ba0
    void push_back(GameCore::Definition::UnitAiType * value);
    // XP2 declaration 0x231ef00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator"> begin();
    // XP2 declaration 0x231ef10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator"> end();
    // XP2 declaration 0x2324d30
    const GameCore::Definition::UnitAiType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x26efd40
    uint32_t GetCount() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitAiType *, std::__1::allocator<GameCore::Definition::UnitAiType *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitAiType *, std::__1::allocator<GameCore::Definition::UnitAiType *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitCommand">> {
public:
    // XP2 declaration 0x2247710
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22479f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2296bf0
    const GameCore::Definition::UnitCommand * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a6100
    void clear();
    // XP2 declaration 0x2313670
    void reserve(uint32_t count);
    // XP2 declaration 0x23136b0
    uint32_t size() const;
    // XP2 declaration 0x23136c0
    void push_back(GameCore::Definition::UnitCommand * value);
    // XP2 declaration 0x231ef90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator"> begin();
    // XP2 declaration 0x231efa0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator"> end();
    // XP2 declaration 0x295cb30
    uint32_t GetCount() const;
    // XP2 declaration 0x295cb40
    const GameCore::Definition::UnitCommand * At(uint32_t index) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitCommand *, std::__1::allocator<GameCore::Definition::UnitCommand *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitCommand *, std::__1::allocator<GameCore::Definition::UnitCommand *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitOperation">> {
public:
    // XP2 declaration 0x20e3640
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::const_iterator"> begin() const;
    // XP2 declaration 0x20e3650
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::const_iterator"> end() const;
    // XP2 declaration 0x2247720
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22479d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6170
    void clear();
    // XP2 declaration 0x2313ea0
    void reserve(uint32_t count);
    // XP2 declaration 0x2313ee0
    void push_back(GameCore::Definition::UnitOperation * value);
    // XP2 declaration 0x231eff0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::iterator"> begin();
    // XP2 declaration 0x231f000
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitOperation *, std::__1::allocator<GameCore::Definition::UnitOperation *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitOperation *, std::__1::allocator<GameCore::Definition::UnitOperation *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitOperation_XP2">> {
public:
    // XP2 declaration 0x2247730
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22479b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a61e0
    void clear();
    // XP2 declaration 0x23146b0
    void reserve(uint32_t count);
    // XP2 declaration 0x23146f0
    uint32_t size() const;
    // XP2 declaration 0x2314700
    void push_back(GameCore::Definition::UnitOperation_XP2 * value);
    // XP2 declaration 0x231f040
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator"> begin();
    // XP2 declaration 0x231f050
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator"> end();
    // XP2 declaration 0x2c2c200
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x2c2c210
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator"> end() const;
    // XP2 declaration 0x2d999c0
    const GameCore::Definition::UnitOperation_XP2 * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitOperation_XP2 *, std::__1::allocator<GameCore::Definition::UnitOperation_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitOperation_XP2 *, std::__1::allocator<GameCore::Definition::UnitOperation_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitPromotion">> {
public:
    // XP2 declaration 0x20b44a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator"> begin() const;
    // XP2 declaration 0x20b44b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator"> end() const;
    // XP2 declaration 0x2247740
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247990
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6250
    void clear();
    // XP2 declaration 0x2314ee0
    void reserve(uint32_t count);
    // XP2 declaration 0x2314f30
    void push_back(GameCore::Definition::UnitPromotion * value);
    // XP2 declaration 0x231f0a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator"> begin();
    // XP2 declaration 0x231f0b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator"> end();
    // XP2 declaration 0x23252b0
    const GameCore::Definition::UnitPromotion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x29074f0
    const GameCore::Definition::UnitPromotion * Find(const char * t) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitPromotion *, std::__1::allocator<GameCore::Definition::UnitPromotion *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitPromotion *, std::__1::allocator<GameCore::Definition::UnitPromotion *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitPromotionClass">> {
public:
    // XP2 declaration 0x20e31e0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::const_iterator"> begin() const;
    // XP2 declaration 0x20e31f0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::const_iterator"> end() const;
    // XP2 declaration 0x21107d0
    const GameCore::Definition::UnitPromotionClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247750
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247970
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a62c0
    void clear();
    // XP2 declaration 0x2315710
    void reserve(uint32_t count);
    // XP2 declaration 0x2315750
    void push_back(GameCore::Definition::UnitPromotionClass * value);
    // XP2 declaration 0x231f100
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::iterator"> begin();
    // XP2 declaration 0x231f110
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitPromotionClass *, std::__1::allocator<GameCore::Definition::UnitPromotionClass *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitPromotionClass *, std::__1::allocator<GameCore::Definition::UnitPromotionClass *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::UnitReplace">> {
public:
    // XP2 declaration 0x2247770
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247930
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a63a0
    void clear();
    // XP2 declaration 0x2316220
    void reserve(uint32_t count);
    // XP2 declaration 0x2316260
    uint32_t size() const;
    // XP2 declaration 0x2316270
    void push_back(GameCore::Definition::UnitReplace * value);
    // XP2 declaration 0x231f180
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator"> begin();
    // XP2 declaration 0x231f190
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator"> end();
    // XP2 declaration 0x2324530
    const GameCore::Definition::UnitReplace * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitReplace *, std::__1::allocator<GameCore::Definition::UnitReplace *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::UnitReplace *, std::__1::allocator<GameCore::Definition::UnitReplace *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Unit_MODE">> {
public:
    // XP2 declaration 0x2247680
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247b10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5d10
    void clear();
    // XP2 declaration 0x23101c0
    void reserve(uint32_t count);
    // XP2 declaration 0x2310200
    uint32_t size() const;
    // XP2 declaration 0x2310210
    void push_back(GameCore::Definition::Unit_MODE * value);
    // XP2 declaration 0x231ed00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator"> begin();
    // XP2 declaration 0x231ed10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_MODE *, std::__1::allocator<GameCore::Definition::Unit_MODE *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_MODE *, std::__1::allocator<GameCore::Definition::Unit_MODE *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Unit_RockbandResult_XP2">> {
public:
    // XP2 declaration 0x22476a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247ad0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5df0
    void clear();
    // XP2 declaration 0x2310ce0
    void reserve(uint32_t count);
    // XP2 declaration 0x2310d30
    void push_back(GameCore::Definition::Unit_RockbandResult_XP2 * value);
    // XP2 declaration 0x231ed90
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator"> begin();
    // XP2 declaration 0x231eda0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator"> end();
    // XP2 declaration 0x295e150
    const GameCore::Definition::Unit_RockbandResult_XP2 * At(uint32_t index) const;
    // XP2 declaration 0x2bf3d50
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator"> begin() const;
    // XP2 declaration 0x2bf3d60
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2 *, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2 *, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Unit_XP2">> {
public:
    // XP2 declaration 0x21d6370
    const GameCore::Definition::Unit_XP2 * Find(const char * t) const;
    // XP2 declaration 0x22476b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247ab0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5e60
    void clear();
    // XP2 declaration 0x2311510
    void reserve(uint32_t count);
    // XP2 declaration 0x2311550
    uint32_t size() const;
    // XP2 declaration 0x2311560
    void push_back(GameCore::Definition::Unit_XP2 * value);
    // XP2 declaration 0x231edf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator"> begin();
    // XP2 declaration 0x231ee00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_XP2 *, std::__1::allocator<GameCore::Definition::Unit_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Unit_XP2 *, std::__1::allocator<GameCore::Definition::Unit_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Victory">> {
public:
    // XP2 declaration 0x206df00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator"> begin() const;
    // XP2 declaration 0x206df10
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator"> end() const;
    // XP2 declaration 0x22477a0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22478d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a64f0
    void clear();
    // XP2 declaration 0x2317050
    void reserve(uint32_t count);
    // XP2 declaration 0x23170a0
    void push_back(GameCore::Definition::Victory * value);
    // XP2 declaration 0x231f240
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator"> begin();
    // XP2 declaration 0x231f250
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator"> end();
    // XP2 declaration 0x2321a40
    const GameCore::Definition::Victory * AtRow(int32_t rowid) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Victory *, std::__1::allocator<GameCore::Definition::Victory *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Victory *, std::__1::allocator<GameCore::Definition::Victory *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Visibility">> {
public:
    // XP2 declaration 0x22477b0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22478b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229c5f0
    const GameCore::Definition::Visibility * AtRow(int32_t rowid) const;
    // XP2 declaration 0x22a6560
    void clear();
    // XP2 declaration 0x2317880
    void reserve(uint32_t count);
    // XP2 declaration 0x23178c0
    uint32_t size() const;
    // XP2 declaration 0x23178d0
    void push_back(GameCore::Definition::Visibility * value);
    // XP2 declaration 0x231f2a0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator"> begin();
    // XP2 declaration 0x231f2b0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Visibility *, std::__1::allocator<GameCore::Definition::Visibility *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Visibility *, std::__1::allocator<GameCore::Definition::Visibility *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Visibility_XP2">> {
public:
    // XP2 declaration 0x22477c0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247890
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a65d0
    void clear();
    // XP2 declaration 0x23180b0
    void reserve(uint32_t count);
    // XP2 declaration 0x23180f0
    uint32_t size() const;
    // XP2 declaration 0x2318100
    void push_back(GameCore::Definition::Visibility_XP2 * value);
    // XP2 declaration 0x231f300
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator"> begin();
    // XP2 declaration 0x231f310
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Visibility_XP2 *, std::__1::allocator<GameCore::Definition::Visibility_XP2 *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Visibility_XP2 *, std::__1::allocator<GameCore::Definition::Visibility_XP2 *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::VotingBlocker">> {
public:
    // XP2 declaration 0x2038e50
    const GameCore::Definition::VotingBlocker * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x22477d0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247870
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6640
    void clear();
    // XP2 declaration 0x23188e0
    void reserve(uint32_t count);
    // XP2 declaration 0x2318920
    uint32_t size() const;
    // XP2 declaration 0x2318930
    void push_back(GameCore::Definition::VotingBlocker * value);
    // XP2 declaration 0x231f360
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator"> begin();
    // XP2 declaration 0x231f370
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::VotingBlocker *, std::__1::allocator<GameCore::Definition::VotingBlocker *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::VotingBlocker *, std::__1::allocator<GameCore::Definition::VotingBlocker *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::WMD">> {
public:
    // XP2 declaration 0x20df520
    const GameCore::Definition::WMD * At(uint32_t index) const;
    // XP2 declaration 0x20e3250
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator"> begin() const;
    // XP2 declaration 0x20e3260
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator"> end() const;
    // XP2 declaration 0x22477f0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247830
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6720
    void clear();
    // XP2 declaration 0x2319930
    void reserve(uint32_t count);
    // XP2 declaration 0x2319970
    uint32_t size() const;
    // XP2 declaration 0x2319980
    void push_back(GameCore::Definition::WMD * value);
    // XP2 declaration 0x231f420
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator"> begin();
    // XP2 declaration 0x231f430
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator"> end();
    // XP2 declaration 0x295beb0
    uint32_t GetCount() const;
    // XP2 declaration 0x295bec0
    const GameCore::Definition::WMD * Find(uint32_t uiHashOrIndex) const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::WMD *, std::__1::allocator<GameCore::Definition::WMD *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::WMD *, std::__1::allocator<GameCore::Definition::WMD *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::War">> {
public:
    // XP2 declaration 0x22477e0
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247850
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a66b0
    void clear();
    // XP2 declaration 0x2319100
    void reserve(uint32_t count);
    // XP2 declaration 0x2319150
    void push_back(GameCore::Definition::War * value);
    // XP2 declaration 0x231f3c0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator"> begin();
    // XP2 declaration 0x231f3d0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator"> end();
    // XP2 declaration 0x2c6daf0
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator"> begin() const;
    // XP2 declaration 0x2c6db00
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator"> end() const;
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::War *, std::__1::allocator<GameCore::Definition::War *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::War *, std::__1::allocator<GameCore::Definition::War *> >"> m_DefinitionsByHash;  // 0x18
};

template<> class DefinitionCollectionWithTypeIndex<xp2::Type<"GameCore::Definition::Yield">> {
public:
    // XP2 declaration 0x2003a20
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator begin() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator"> begin() const;
    // XP2 declaration 0x2003a30
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator end() const;
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator"> end() const;
    // XP2 declaration 0x21100d0
    const GameCore::Definition::Yield * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2247800
    DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x2247810
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6790
    void clear();
    // XP2 declaration 0x231a160
    void reserve(uint32_t count);
    // XP2 declaration 0x231a1a0
    void push_back(GameCore::Definition::Yield * value);
    // XP2 declaration 0x231f470
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator begin();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator"> begin();
    // XP2 declaration 0x231f480
    // DWARF: GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator end();
    xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator"> end();
private:
    xp2::Type<"std::__1::vector<GameCore::Definition::Yield *, std::__1::allocator<GameCore::Definition::Yield *> >"> m_Definitions;  // 0x0
    xp2::Type<"std::__1::vector<GameCore::Definition::Yield *, std::__1::allocator<GameCore::Definition::Yield *> >"> m_DefinitionsByHash;  // 0x18
};

} // namespace GameCore::Definition
