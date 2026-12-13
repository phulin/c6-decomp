#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> {
private:
    /* template argument RefType = GameCore::Definition::Agenda */
    using iterator = std::__1::vector<GameCore::Definition::Agenda *, std::__1::allocator<GameCore::Definition::Agenda *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Agenda *, std::__1::allocator<GameCore::Definition::Agenda *> >::const_iterator;
public:
    // XP2 declaration 0x22463f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> &&);
    // XP2 declaration 0x224a030
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229db20
    void clear();
    // XP2 declaration 0x22a6e00
    void reserve(uint32_t count);
    // XP2 declaration 0x22a6e40
    void push_back(GameCore::Definition::Agenda * value);
    // XP2 declaration 0x2282280
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::const_iterator cbegin() const;
    // XP2 declaration 0x2282290
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::const_iterator cend() const;
    // XP2 declaration 0x1fce7d0  stock catalog-lookup
    const GameCore::Definition::Agenda * At(uint32_t index) const;
    // XP2 declaration 0x210b3b0
    const GameCore::Definition::Agenda * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2104040
    const GameCore::Definition::Agenda * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x21de220
    const GameCore::Definition::Agenda * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x210b290  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x210b280  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Agenda *, std::__1::allocator<GameCore::Definition::Agenda *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Agenda *, std::__1::allocator<GameCore::Definition::Agenda *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> {
private:
    /* template argument RefType = GameCore::Definition::AgendaTag */
    using iterator = std::__1::vector<GameCore::Definition::AgendaTag *, std::__1::allocator<GameCore::Definition::AgendaTag *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::AgendaTag *, std::__1::allocator<GameCore::Definition::AgendaTag *> >::const_iterator;
public:
    // XP2 declaration 0x2246410
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag> &&);
    // XP2 declaration 0x2249ff0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dc00
    void clear();
    // XP2 declaration 0x22a7910
    void reserve(uint32_t count);
    // XP2 declaration 0x22a7960
    void push_back(GameCore::Definition::AgendaTag * value);
    // XP2 declaration 0x2282de0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::const_iterator cbegin() const;
    // XP2 declaration 0x2282df0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AgendaTag>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::AgendaTag * At(uint32_t) const;
    // XP2 declaration 0x229c250
    const GameCore::Definition::AgendaTag * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::AgendaTag * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::AgendaTag * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22a7950
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::AgendaTag *, std::__1::allocator<GameCore::Definition::AgendaTag *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::AgendaTag *, std::__1::allocator<GameCore::Definition::AgendaTag *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> {
private:
    /* template argument RefType = GameCore::Definition::AiEvent */
    using iterator = std::__1::vector<GameCore::Definition::AiEvent *, std::__1::allocator<GameCore::Definition::AiEvent *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::AiEvent *, std::__1::allocator<GameCore::Definition::AiEvent *> >::const_iterator;
public:
    // XP2 declaration 0x2246440
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent> &&);
    // XP2 declaration 0x2249f90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dd50
    void clear();
    // XP2 declaration 0x22a8730
    void reserve(uint32_t count);
    // XP2 declaration 0x22a8770
    void push_back(GameCore::Definition::AiEvent * value);
    // XP2 declaration 0x231aa60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::const_iterator cbegin() const;
    // XP2 declaration 0x231aa70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::const_iterator cend() const;
    // XP2 declaration 0x26e6150
    const GameCore::Definition::AiEvent * At(uint32_t index) const;
    // XP2 declaration 0x2323690
    const GameCore::Definition::AiEvent * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295c0c0
    const GameCore::Definition::AiEvent * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::AiEvent * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x21120e0
    uint32_t size() const;
    // XP2 declaration 0x21120d0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::AiEvent *, std::__1::allocator<GameCore::Definition::AiEvent *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::AiEvent *, std::__1::allocator<GameCore::Definition::AiEvent *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> {
private:
    /* template argument RefType = GameCore::Definition::AiOperationType */
    using iterator = std::__1::vector<GameCore::Definition::AiOperationType *, std::__1::allocator<GameCore::Definition::AiOperationType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::AiOperationType *, std::__1::allocator<GameCore::Definition::AiOperationType *> >::const_iterator;
public:
    // XP2 declaration 0x2246460
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> &&);
    // XP2 declaration 0x2249f50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229de30
    void clear();
    // XP2 declaration 0x22a9250
    void reserve(uint32_t count);
    // XP2 declaration 0x22a9290
    void push_back(GameCore::Definition::AiOperationType * value);
    // XP2 declaration 0x231aad0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator begin();
    // XP2 declaration 0x2150510
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator cbegin() const;
    // XP2 declaration 0x231aae0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::iterator end();
    // XP2 declaration 0x2150520
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::const_iterator cend() const;
    // XP2 declaration 0x214fe40
    const GameCore::Definition::AiOperationType * At(uint32_t index) const;
    // XP2 declaration 0x2114350
    const GameCore::Definition::AiOperationType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x206dd60
    const GameCore::Definition::AiOperationType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::AiOperationType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2114230
    uint32_t size() const;
    // XP2 declaration 0x2114220
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::AiOperationType *, std::__1::allocator<GameCore::Definition::AiOperationType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::AiOperationType *, std::__1::allocator<GameCore::Definition::AiOperationType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> {
private:
    /* template argument RefType = GameCore::Definition::AiScoutUse */
    using iterator = std::__1::vector<GameCore::Definition::AiScoutUse *, std::__1::allocator<GameCore::Definition::AiScoutUse *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::AiScoutUse *, std::__1::allocator<GameCore::Definition::AiScoutUse *> >::const_iterator;
public:
    // XP2 declaration 0x2246470
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> &&);
    // XP2 declaration 0x2249f30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dea0
    void clear();
    // XP2 declaration 0x22a9a60
    void reserve(uint32_t count);
    // XP2 declaration 0x22a9aa0
    void push_back(GameCore::Definition::AiScoutUse * value);
    // XP2 declaration 0x231ab30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::const_iterator cbegin() const;
    // XP2 declaration 0x231ab40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::const_iterator cend() const;
    // XP2 declaration 0x2156c70
    const GameCore::Definition::AiScoutUse * At(uint32_t index) const;
    // XP2 declaration 0x210f960
    const GameCore::Definition::AiScoutUse * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21512f0
    const GameCore::Definition::AiScoutUse * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::AiScoutUse * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x210f840
    uint32_t size() const;
    // XP2 declaration 0x210f830
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::AiScoutUse *, std::__1::allocator<GameCore::Definition::AiScoutUse *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::AiScoutUse *, std::__1::allocator<GameCore::Definition::AiScoutUse *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> {
private:
    /* template argument RefType = GameCore::Definition::Alliance */
    using iterator = std::__1::vector<GameCore::Definition::Alliance *, std::__1::allocator<GameCore::Definition::Alliance *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Alliance *, std::__1::allocator<GameCore::Definition::Alliance *> >::const_iterator;
public:
    // XP2 declaration 0x2246480
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> &&);
    // XP2 declaration 0x2249f10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229df10
    void clear();
    // XP2 declaration 0x22aa270
    void reserve(uint32_t count);
    // XP2 declaration 0x22aa2b0
    void push_back(GameCore::Definition::Alliance * value);
    // XP2 declaration 0x2282fb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator begin();
    // XP2 declaration 0x206de40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator cbegin() const;
    // XP2 declaration 0x2282fc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::iterator end();
    // XP2 declaration 0x206de50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::const_iterator cend() const;
    // XP2 declaration 0x206f900
    const GameCore::Definition::Alliance * At(uint32_t index) const;
    // XP2 declaration 0x21128c0
    const GameCore::Definition::Alliance * AtRow(int32_t rowid) const;
    // XP2 declaration 0x206f1a0  stock catalog-lookup
    const GameCore::Definition::Alliance * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Alliance * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x207f420  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x207f3a0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Alliance *, std::__1::allocator<GameCore::Definition::Alliance *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Alliance *, std::__1::allocator<GameCore::Definition::Alliance *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> {
private:
    /* template argument RefType = GameCore::Definition::AllowedMove */
    using iterator = std::__1::vector<GameCore::Definition::AllowedMove *, std::__1::allocator<GameCore::Definition::AllowedMove *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::AllowedMove *, std::__1::allocator<GameCore::Definition::AllowedMove *> >::const_iterator;
public:
    // XP2 declaration 0x22464a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove> &&);
    // XP2 declaration 0x2249ed0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229dff0
    void clear();
    // XP2 declaration 0x22aad80
    void reserve(uint32_t count);
    // XP2 declaration 0x22aadc0
    void push_back(GameCore::Definition::AllowedMove * value);
    // XP2 declaration 0x231ac30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::const_iterator cbegin() const;
    // XP2 declaration 0x231ac40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>::const_iterator cend() const;
    // XP2 declaration 0x215ab50
    const GameCore::Definition::AllowedMove * At(uint32_t index) const;
    // XP2 declaration 0x2113c90
    const GameCore::Definition::AllowedMove * AtRow(int32_t rowid) const;
    // XP2 declaration 0x215ab80
    const GameCore::Definition::AllowedMove * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::AllowedMove * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2113c70
    uint32_t size() const;
    // XP2 declaration 0x2113c60
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::AllowedMove *, std::__1::allocator<GameCore::Definition::AllowedMove *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::AllowedMove *, std::__1::allocator<GameCore::Definition::AllowedMove *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> {
private:
    /* template argument RefType = GameCore::Definition::BarbarianAttackForce */
    using iterator = std::__1::vector<GameCore::Definition::BarbarianAttackForce *, std::__1::allocator<GameCore::Definition::BarbarianAttackForce *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BarbarianAttackForce *, std::__1::allocator<GameCore::Definition::BarbarianAttackForce *> >::const_iterator;
public:
    // XP2 declaration 0x22464c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce> &&);
    // XP2 declaration 0x2249e90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e0d0
    void clear();
    // XP2 declaration 0x22ab890
    void reserve(uint32_t count);
    // XP2 declaration 0x22ab8e0
    void push_back(GameCore::Definition::BarbarianAttackForce * value);
    // XP2 declaration 0x22832f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::const_iterator cbegin() const;
    // XP2 declaration 0x2283300
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianAttackForce>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::BarbarianAttackForce * At(uint32_t) const;
    // XP2 declaration 0x22833b0
    const GameCore::Definition::BarbarianAttackForce * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::BarbarianAttackForce * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::BarbarianAttackForce * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ab8d0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BarbarianAttackForce *, std::__1::allocator<GameCore::Definition::BarbarianAttackForce *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BarbarianAttackForce *, std::__1::allocator<GameCore::Definition::BarbarianAttackForce *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> {
private:
    /* template argument RefType = GameCore::Definition::BarbarianTribe */
    using iterator = std::__1::vector<GameCore::Definition::BarbarianTribe *, std::__1::allocator<GameCore::Definition::BarbarianTribe *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BarbarianTribe *, std::__1::allocator<GameCore::Definition::BarbarianTribe *> >::const_iterator;
public:
    // XP2 declaration 0x22464d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe> &&);
    // XP2 declaration 0x2249e70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e140
    void clear();
    // XP2 declaration 0x22ac0c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ac110
    void push_back(GameCore::Definition::BarbarianTribe * value);
    // XP2 declaration 0x2283380
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator begin();
    // XP2 declaration 0x263cf40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator cbegin() const;
    // XP2 declaration 0x2283390
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::iterator end();
    // XP2 declaration 0x263cf50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::const_iterator cend() const;
    // XP2 declaration 0x263cf80  stock catalog-lookup
    const GameCore::Definition::BarbarianTribe * At(uint32_t index) const;
    // XP2 declaration 0x2283b80
    const GameCore::Definition::BarbarianTribe * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::BarbarianTribe * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::BarbarianTribe * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ac100
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BarbarianTribe *, std::__1::allocator<GameCore::Definition::BarbarianTribe *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BarbarianTribe *, std::__1::allocator<GameCore::Definition::BarbarianTribe *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> {
private:
    /* template argument RefType = GameCore::Definition::BarbarianTribeName */
    using iterator = std::__1::vector<GameCore::Definition::BarbarianTribeName *, std::__1::allocator<GameCore::Definition::BarbarianTribeName *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BarbarianTribeName *, std::__1::allocator<GameCore::Definition::BarbarianTribeName *> >::const_iterator;
public:
    // XP2 declaration 0x2246530
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName> &&);
    // XP2 declaration 0x2249db0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e3e0
    void clear();
    // XP2 declaration 0x22add20
    void reserve(uint32_t count);
    // XP2 declaration 0x22add70
    void push_back(GameCore::Definition::BarbarianTribeName * value);
    // XP2 declaration 0x2283b30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::const_iterator cbegin() const;
    // XP2 declaration 0x2283b40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::const_iterator cend() const;
    // XP2 declaration 0x26b3270  stock catalog-lookup
    const GameCore::Definition::BarbarianTribeName * At(uint32_t index) const;
    // XP2 declaration 0x22837b0
    const GameCore::Definition::BarbarianTribeName * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2829e70
    const GameCore::Definition::BarbarianTribeName * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::BarbarianTribeName * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22add60
    uint32_t size() const;
    // XP2 declaration 0x2829e60
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BarbarianTribeName *, std::__1::allocator<GameCore::Definition::BarbarianTribeName *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BarbarianTribeName *, std::__1::allocator<GameCore::Definition::BarbarianTribeName *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> {
private:
    /* template argument RefType = GameCore::Definition::BarbarianTribe_MapConditionSet */
    using iterator = std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet *> >::const_iterator;
public:
    // XP2 declaration 0x2246500
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet> &&);
    // XP2 declaration 0x2249e10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e290
    void clear();
    // XP2 declaration 0x22acef0
    void reserve(uint32_t count);
    // XP2 declaration 0x22acf40
    void push_back(GameCore::Definition::BarbarianTribe_MapConditionSet * value);
    // XP2 declaration 0x2283cc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator begin();
    // XP2 declaration 0x263cfb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator cbegin() const;
    // XP2 declaration 0x2283cd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::iterator end();
    // XP2 declaration 0x263cfc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe_MapConditionSet>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::BarbarianTribe_MapConditionSet * At(uint32_t) const;
    // XP2 declaration 0x2283c30
    const GameCore::Definition::BarbarianTribe_MapConditionSet * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::BarbarianTribe_MapConditionSet * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::BarbarianTribe_MapConditionSet * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22acf30
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BarbarianTribe_MapConditionSet *, std::__1::allocator<GameCore::Definition::BarbarianTribe_MapConditionSet *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> {
private:
    /* template argument RefType = GameCore::Definition::Belief */
    using iterator = std::__1::vector<GameCore::Definition::Belief *, std::__1::allocator<GameCore::Definition::Belief *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Belief *, std::__1::allocator<GameCore::Definition::Belief *> >::const_iterator;
public:
    // XP2 declaration 0x2246550
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> &&);
    // XP2 declaration 0x2249d70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e4c0
    void clear();
    // XP2 declaration 0x22ae850
    void reserve(uint32_t count);
    // XP2 declaration 0x22ae890
    void push_back(GameCore::Definition::Belief * value);
    // XP2 declaration 0x2284060
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator begin();
    // XP2 declaration 0x217a9c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator cbegin() const;
    // XP2 declaration 0x2284070
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::iterator end();
    // XP2 declaration 0x217a9d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::const_iterator cend() const;
    // XP2 declaration 0x20e90d0  stock catalog-lookup
    const GameCore::Definition::Belief * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Belief * AtRow(int32_t) const;
    // XP2 declaration 0x20e9100  stock catalog-lookup
    const GameCore::Definition::Belief * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Belief * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x20e9170  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x20e90c0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Belief *, std::__1::allocator<GameCore::Definition::Belief *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Belief *, std::__1::allocator<GameCore::Definition::Belief *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> {
private:
    /* template argument RefType = GameCore::Definition::BeliefClass */
    using iterator = std::__1::vector<GameCore::Definition::BeliefClass *, std::__1::allocator<GameCore::Definition::BeliefClass *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BeliefClass *, std::__1::allocator<GameCore::Definition::BeliefClass *> >::const_iterator;
public:
    // XP2 declaration 0x2246560
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass> &&);
    // XP2 declaration 0x2249d50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e530
    void clear();
    // XP2 declaration 0x22af060
    void reserve(uint32_t count);
    // XP2 declaration 0x22af0b0
    void push_back(GameCore::Definition::BeliefClass * value);
    // XP2 declaration 0x231aeb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::const_iterator cbegin() const;
    // XP2 declaration 0x231aec0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::const_iterator cend() const;
    // XP2 declaration 0x2a17d50
    const GameCore::Definition::BeliefClass * At(uint32_t index) const;
    // XP2 declaration 0x2284090
    const GameCore::Definition::BeliefClass * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::BeliefClass * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::BeliefClass * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22af0a0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2a17d40  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BeliefClass *, std::__1::allocator<GameCore::Definition::BeliefClass *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BeliefClass *, std::__1::allocator<GameCore::Definition::BeliefClass *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> {
private:
    /* template argument RefType = GameCore::Definition::BoostName */
    using iterator = std::__1::vector<GameCore::Definition::BoostName *, std::__1::allocator<GameCore::Definition::BoostName *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BoostName *, std::__1::allocator<GameCore::Definition::BoostName *> >::const_iterator;
public:
    // XP2 declaration 0x22465a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName> &&);
    // XP2 declaration 0x2249cd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229e6f0
    void clear();
    // XP2 declaration 0x22b0190
    void reserve(uint32_t count);
    // XP2 declaration 0x22b01d0
    void push_back(GameCore::Definition::BoostName * value);
    // XP2 declaration 0x231af40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::const_iterator cbegin() const;
    // XP2 declaration 0x231af50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BoostName>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::BoostName * At(uint32_t) const;
    // XP2 declaration 0x22842d0
    const GameCore::Definition::BoostName * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::BoostName * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::BoostName * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2113640
    uint32_t size() const;
    // XP2 declaration 0x2113630
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BoostName *, std::__1::allocator<GameCore::Definition::BoostName *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BoostName *, std::__1::allocator<GameCore::Definition::BoostName *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> {
private:
    /* template argument RefType = GameCore::Definition::BuildingCondition */
    using iterator = std::__1::vector<GameCore::Definition::BuildingCondition *, std::__1::allocator<GameCore::Definition::BuildingCondition *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::BuildingCondition *, std::__1::allocator<GameCore::Definition::BuildingCondition *> >::const_iterator;
public:
    // XP2 declaration 0x2246670
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition> &&);
    // XP2 declaration 0x2249b30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229eca0
    void clear();
    // XP2 declaration 0x22b3d10
    void reserve(uint32_t count);
    // XP2 declaration 0x22b3d60
    void push_back(GameCore::Definition::BuildingCondition * value);
    // XP2 declaration 0x2287420
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator begin();
    // XP2 declaration 0x2a5d220
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator cbegin() const;
    // XP2 declaration 0x2287430
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::iterator end();
    // XP2 declaration 0x2a5d230
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::BuildingCondition * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::BuildingCondition * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::BuildingCondition * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::BuildingCondition * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b3d50
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::BuildingCondition *, std::__1::allocator<GameCore::Definition::BuildingCondition *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::BuildingCondition *, std::__1::allocator<GameCore::Definition::BuildingCondition *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Building_TourismBomb_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2 *, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2 *, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246610
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2> &&);
    // XP2 declaration 0x2249bf0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ea00
    void clear();
    // XP2 declaration 0x22b20c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b2110
    void push_back(GameCore::Definition::Building_TourismBomb_XP2 * value);
    // XP2 declaration 0x2287af0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x2287b00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_TourismBomb_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Building_TourismBomb_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Building_TourismBomb_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2bf3be0  stock catalog-lookup
    const GameCore::Definition::Building_TourismBomb_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Building_TourismBomb_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b2100
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2 *, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Building_TourismBomb_XP2 *, std::__1::allocator<GameCore::Definition::Building_TourismBomb_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Building_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Building_XP2 *, std::__1::allocator<GameCore::Definition::Building_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Building_XP2 *, std::__1::allocator<GameCore::Definition::Building_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246620
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2> &&);
    // XP2 declaration 0x2249bd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ea70
    void clear();
    // XP2 declaration 0x22b28f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b2940
    void push_back(GameCore::Definition::Building_XP2 * value);
    // XP2 declaration 0x2287b50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator begin();
    // XP2 declaration 0x20a1290
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x2287b60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::iterator end();
    // XP2 declaration 0x20a12a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Building_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Building_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x20a11f0  stock catalog-lookup
    const GameCore::Definition::Building_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Building_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b2930
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Building_XP2 *, std::__1::allocator<GameCore::Definition::Building_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Building_XP2 *, std::__1::allocator<GameCore::Definition::Building_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> {
private:
    /* template argument RefType = GameCore::Definition::Calendar */
    using iterator = std::__1::vector<GameCore::Definition::Calendar *, std::__1::allocator<GameCore::Definition::Calendar *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Calendar *, std::__1::allocator<GameCore::Definition::Calendar *> >::const_iterator;
public:
    // XP2 declaration 0x22466a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar> &&);
    // XP2 declaration 0x2249ad0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229edf0
    void clear();
    // XP2 declaration 0x22b4b40
    void reserve(uint32_t count);
    // XP2 declaration 0x22b4b90
    void push_back(GameCore::Definition::Calendar * value);
    // XP2 declaration 0x231b180
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::const_iterator cbegin() const;
    // XP2 declaration 0x231b190
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Calendar>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Calendar * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Calendar * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Calendar * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Calendar * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b4b80
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Calendar *, std::__1::allocator<GameCore::Definition::Calendar *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Calendar *, std::__1::allocator<GameCore::Definition::Calendar *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> {
private:
    /* template argument RefType = GameCore::Definition::CityEvent */
    using iterator = std::__1::vector<GameCore::Definition::CityEvent *, std::__1::allocator<GameCore::Definition::CityEvent *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::CityEvent *, std::__1::allocator<GameCore::Definition::CityEvent *> >::const_iterator;
public:
    // XP2 declaration 0x22466b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> &&);
    // XP2 declaration 0x2249ab0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ee60
    void clear();
    // XP2 declaration 0x22b5370
    void reserve(uint32_t count);
    // XP2 declaration 0x22b53b0
    void push_back(GameCore::Definition::CityEvent * value);
    // XP2 declaration 0x231b1e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::const_iterator cbegin() const;
    // XP2 declaration 0x231b1f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::CityEvent * At(uint32_t) const;
    // XP2 declaration 0x210e100
    const GameCore::Definition::CityEvent * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::CityEvent * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::CityEvent * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x210dfe0
    uint32_t size() const;
    // XP2 declaration 0x210dfd0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::CityEvent *, std::__1::allocator<GameCore::Definition::CityEvent *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::CityEvent *, std::__1::allocator<GameCore::Definition::CityEvent *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Civic_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Civic_XP2 *, std::__1::allocator<GameCore::Definition::Civic_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Civic_XP2 *, std::__1::allocator<GameCore::Definition::Civic_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x22466e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2> &&);
    // XP2 declaration 0x2249a50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229efb0
    void clear();
    // XP2 declaration 0x22b66a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b66f0
    void push_back(GameCore::Definition::Civic_XP2 * value);
    // XP2 declaration 0x231b2b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231b2c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Civic_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Civic_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x297af00  stock catalog-lookup
    const GameCore::Definition::Civic_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Civic_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b66e0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Civic_XP2 *, std::__1::allocator<GameCore::Definition::Civic_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Civic_XP2 *, std::__1::allocator<GameCore::Definition::Civic_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> {
private:
    /* template argument RefType = GameCore::Definition::Civilization */
    using iterator = std::__1::vector<GameCore::Definition::Civilization *, std::__1::allocator<GameCore::Definition::Civilization *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Civilization *, std::__1::allocator<GameCore::Definition::Civilization *> >::const_iterator;
public:
    // XP2 declaration 0x2246710
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> &&);
    // XP2 declaration 0x22499f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f100
    void clear();
    // XP2 declaration 0x22b74d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b7520
    void push_back(GameCore::Definition::Civilization * value);
    // XP2 declaration 0x22896e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator begin();
    // XP2 declaration 0x25382f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator cbegin() const;
    // XP2 declaration 0x22896f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::iterator end();
    // XP2 declaration 0x2538300
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::const_iterator cend() const;
    // XP2 declaration 0x263d5e0  stock catalog-lookup
    const GameCore::Definition::Civilization * At(uint32_t index) const;
    // XP2 declaration 0x2299070
    const GameCore::Definition::Civilization * AtRow(int32_t rowid) const;
    // XP2 declaration 0x1fce240  stock catalog-lookup
    const GameCore::Definition::Civilization * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x28e8be0  stock catalog-lookup
    const GameCore::Definition::Civilization * Find(const char * t) const;
    // XP2 declaration 0x29076e0
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29076c0
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x22b7510  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295ba10  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Civilization *, std::__1::allocator<GameCore::Definition::Civilization *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Civilization *, std::__1::allocator<GameCore::Definition::Civilization *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> {
private:
    /* template argument RefType = GameCore::Definition::CivilizationLevel */
    using iterator = std::__1::vector<GameCore::Definition::CivilizationLevel *, std::__1::allocator<GameCore::Definition::CivilizationLevel *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::CivilizationLevel *, std::__1::allocator<GameCore::Definition::CivilizationLevel *> >::const_iterator;
public:
    // XP2 declaration 0x2246740
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel> &&);
    // XP2 declaration 0x2249990
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f250
    void clear();
    // XP2 declaration 0x22b82f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22b8340
    void push_back(GameCore::Definition::CivilizationLevel * value);
    // XP2 declaration 0x228afc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::const_iterator cbegin() const;
    // XP2 declaration 0x228afd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::const_iterator cend() const;
    // XP2 declaration 0x295ba30
    const GameCore::Definition::CivilizationLevel * At(uint32_t index) const;
    // XP2 declaration 0x228c150
    const GameCore::Definition::CivilizationLevel * AtRow(int32_t rowid) const;
    // XP2 declaration 0x1fe22a0  stock catalog-lookup
    const GameCore::Definition::CivilizationLevel * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::CivilizationLevel * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b8330
    uint32_t size() const;
    // XP2 declaration 0x295ba20
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::CivilizationLevel *, std::__1::allocator<GameCore::Definition::CivilizationLevel *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::CivilizationLevel *, std::__1::allocator<GameCore::Definition::CivilizationLevel *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> {
private:
    /* template argument RefType = GameCore::Definition::CoastalLowland */
    using iterator = std::__1::vector<GameCore::Definition::CoastalLowland *, std::__1::allocator<GameCore::Definition::CoastalLowland *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::CoastalLowland *, std::__1::allocator<GameCore::Definition::CoastalLowland *> >::const_iterator;
public:
    // XP2 declaration 0x2246760
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland> &&);
    // XP2 declaration 0x2249950
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f330
    void clear();
    // XP2 declaration 0x22b8e10
    void reserve(uint32_t count);
    // XP2 declaration 0x22b8e60
    void push_back(GameCore::Definition::CoastalLowland * value);
    // XP2 declaration 0x231b440
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator begin();
    // XP2 declaration 0x2974450
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator cbegin() const;
    // XP2 declaration 0x231b450
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::iterator end();
    // XP2 declaration 0x2974460
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>::const_iterator cend() const;
    // XP2 declaration 0x295e7f0
    const GameCore::Definition::CoastalLowland * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::CoastalLowland * AtRow(int32_t) const;
    // XP2 declaration 0x295e810  stock catalog-lookup
    const GameCore::Definition::CoastalLowland * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::CoastalLowland * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22b8e50  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295e7e0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::CoastalLowland *, std::__1::allocator<GameCore::Definition::CoastalLowland *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::CoastalLowland *, std::__1::allocator<GameCore::Definition::CoastalLowland *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> {
private:
    /* template argument RefType = GameCore::Definition::Continent */
    using iterator = std::__1::vector<GameCore::Definition::Continent *, std::__1::allocator<GameCore::Definition::Continent *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Continent *, std::__1::allocator<GameCore::Definition::Continent *> >::const_iterator;
public:
    // XP2 declaration 0x22467b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> &&);
    // XP2 declaration 0x22498b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f560
    void clear();
    // XP2 declaration 0x22ba760
    void reserve(uint32_t count);
    // XP2 declaration 0x22ba7b0
    void push_back(GameCore::Definition::Continent * value);
    // XP2 declaration 0x231b550
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator begin();
    // XP2 declaration 0x2d19aa0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator cbegin() const;
    // XP2 declaration 0x231b560
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::iterator end();
    // XP2 declaration 0x2d19ab0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::const_iterator cend() const;
    // XP2 declaration 0x295bcf0  stock catalog-lookup
    const GameCore::Definition::Continent * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Continent * AtRow(int32_t) const;
    // XP2 declaration 0x2907510  stock catalog-lookup
    const GameCore::Definition::Continent * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Continent * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ba7a0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x27990e0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Continent *, std::__1::allocator<GameCore::Definition::Continent *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Continent *, std::__1::allocator<GameCore::Definition::Continent *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> {
private:
    /* template argument RefType = GameCore::Definition::DealItem */
    using iterator = std::__1::vector<GameCore::Definition::DealItem *, std::__1::allocator<GameCore::Definition::DealItem *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DealItem *, std::__1::allocator<GameCore::Definition::DealItem *> >::const_iterator;
public:
    // XP2 declaration 0x22467d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> &&);
    // XP2 declaration 0x2249870
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f640
    void clear();
    // XP2 declaration 0x22bb290
    void reserve(uint32_t count);
    // XP2 declaration 0x22bb2e0
    void push_back(GameCore::Definition::DealItem * value);
    // XP2 declaration 0x231b5e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::const_iterator cbegin() const;
    // XP2 declaration 0x231b5f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::const_iterator cend() const;
    // XP2 declaration 0x2c85310
    const GameCore::Definition::DealItem * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::DealItem * AtRow(int32_t) const;
    // XP2 declaration 0x2c70e40
    const GameCore::Definition::DealItem * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DealItem * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22bb2d0
    uint32_t size() const;
    // XP2 declaration 0x2c836c0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DealItem *, std::__1::allocator<GameCore::Definition::DealItem *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DealItem *, std::__1::allocator<GameCore::Definition::DealItem *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> {
private:
    /* template argument RefType = GameCore::Definition::DeforestationEffect */
    using iterator = std::__1::vector<GameCore::Definition::DeforestationEffect *, std::__1::allocator<GameCore::Definition::DeforestationEffect *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DeforestationEffect *, std::__1::allocator<GameCore::Definition::DeforestationEffect *> >::const_iterator;
public:
    // XP2 declaration 0x22467f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> &&);
    // XP2 declaration 0x2249830
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f720
    void clear();
    // XP2 declaration 0x22bc2f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bc340
    void push_back(GameCore::Definition::DeforestationEffect * value);
    // XP2 declaration 0x231b6a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator begin();
    // XP2 declaration 0x29743b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator cbegin() const;
    // XP2 declaration 0x231b6b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::iterator end();
    // XP2 declaration 0x29743c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect>::const_iterator cend() const;
    // XP2 declaration 0x295e5b0
    const GameCore::Definition::DeforestationEffect * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::DeforestationEffect * AtRow(int32_t) const;
    // XP2 declaration 0x295e5d0
    const GameCore::Definition::DeforestationEffect * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DeforestationEffect * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22bc330
    uint32_t size() const;
    // XP2 declaration 0x295e5a0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DeforestationEffect *, std::__1::allocator<GameCore::Definition::DeforestationEffect *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DeforestationEffect *, std::__1::allocator<GameCore::Definition::DeforestationEffect *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> {
private:
    /* template argument RefType = GameCore::Definition::DeforestationLevel */
    using iterator = std::__1::vector<GameCore::Definition::DeforestationLevel *, std::__1::allocator<GameCore::Definition::DeforestationLevel *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DeforestationLevel *, std::__1::allocator<GameCore::Definition::DeforestationLevel *> >::const_iterator;
public:
    // XP2 declaration 0x2246800
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel> &&);
    // XP2 declaration 0x2249810
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f790
    void clear();
    // XP2 declaration 0x22bcb20
    void reserve(uint32_t count);
    // XP2 declaration 0x22bcb70
    void push_back(GameCore::Definition::DeforestationLevel * value);
    // XP2 declaration 0x231b700
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator begin();
    // XP2 declaration 0x29744e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator cbegin() const;
    // XP2 declaration 0x231b710
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::iterator end();
    // XP2 declaration 0x29744f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationLevel>::const_iterator cend() const;
    // XP2 declaration 0x295e390
    const GameCore::Definition::DeforestationLevel * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::DeforestationLevel * AtRow(int32_t) const;
    // XP2 declaration 0x295e3b0
    const GameCore::Definition::DeforestationLevel * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DeforestationLevel * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22bcb60
    uint32_t size() const;
    // XP2 declaration 0x295e380
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DeforestationLevel *, std::__1::allocator<GameCore::Definition::DeforestationLevel *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DeforestationLevel *, std::__1::allocator<GameCore::Definition::DeforestationLevel *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> {
private:
    /* template argument RefType = GameCore::Definition::Difficulty */
    using iterator = std::__1::vector<GameCore::Definition::Difficulty *, std::__1::allocator<GameCore::Definition::Difficulty *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Difficulty *, std::__1::allocator<GameCore::Definition::Difficulty *> >::const_iterator;
public:
    // XP2 declaration 0x2246810
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> &&);
    // XP2 declaration 0x22497f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f800
    void clear();
    // XP2 declaration 0x22bd350
    void reserve(uint32_t count);
    // XP2 declaration 0x22bd390
    void push_back(GameCore::Definition::Difficulty * value);
    // XP2 declaration 0x231b760
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator begin();
    // XP2 declaration 0x251e520
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator cbegin() const;
    // XP2 declaration 0x231b770
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::iterator end();
    // XP2 declaration 0x251e530
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::const_iterator cend() const;
    // XP2 declaration 0x20e9340  stock catalog-lookup
    const GameCore::Definition::Difficulty * At(uint32_t index) const;
    // XP2 declaration 0x2282ef0
    const GameCore::Definition::Difficulty * AtRow(int32_t rowid) const;
    // XP2 declaration 0x20e9370  stock catalog-lookup
    const GameCore::Definition::Difficulty * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Difficulty * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x20e93e0
    uint32_t size() const;
    // XP2 declaration 0x20e9330
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Difficulty *, std::__1::allocator<GameCore::Definition::Difficulty *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Difficulty *, std::__1::allocator<GameCore::Definition::Difficulty *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticAction */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticAction *, std::__1::allocator<GameCore::Definition::DiplomaticAction *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticAction *, std::__1::allocator<GameCore::Definition::DiplomaticAction *> >::const_iterator;
public:
    // XP2 declaration 0x2246820
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &&);
    // XP2 declaration 0x22497d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f870
    void clear();
    // XP2 declaration 0x22bdb60
    void reserve(uint32_t count);
    // XP2 declaration 0x22bdba0
    void push_back(GameCore::Definition::DiplomaticAction * value);
    // XP2 declaration 0x228bbe0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator begin();
    // XP2 declaration 0x206f010
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator cbegin() const;
    // XP2 declaration 0x228bbf0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::iterator end();
    // XP2 declaration 0x206f020
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::const_iterator cend() const;
    // XP2 declaration 0x20181e0
    const GameCore::Definition::DiplomaticAction * At(uint32_t index) const;
    // XP2 declaration 0x2112e70
    const GameCore::Definition::DiplomaticAction * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2017f40  stock catalog-lookup
    const GameCore::Definition::DiplomaticAction * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DiplomaticAction * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2018200  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x20181d0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticAction *, std::__1::allocator<GameCore::Definition::DiplomaticAction *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticAction *, std::__1::allocator<GameCore::Definition::DiplomaticAction *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticAction_XP1 */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticAction_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticAction_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1 *> >::const_iterator;
public:
    // XP2 declaration 0x2246830
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1> &&);
    // XP2 declaration 0x22497b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f8e0
    void clear();
    // XP2 declaration 0x22be370
    void reserve(uint32_t count);
    // XP2 declaration 0x22be3c0
    void push_back(GameCore::Definition::DiplomaticAction_XP1 * value);
    // XP2 declaration 0x228c070
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::const_iterator cbegin() const;
    // XP2 declaration 0x228c080
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP1>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::DiplomaticAction_XP1 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::DiplomaticAction_XP1 * AtRow(int32_t) const;
    // XP2 declaration 0x208ecb0  stock catalog-lookup
    const GameCore::Definition::DiplomaticAction_XP1 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DiplomaticAction_XP1 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22be3b0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticAction_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticAction_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP1 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticAction_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticAction_XP2 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticAction_XP2 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246840
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2> &&);
    // XP2 declaration 0x2249790
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f950
    void clear();
    // XP2 declaration 0x22beb90
    void reserve(uint32_t count);
    // XP2 declaration 0x22bebe0
    void push_back(GameCore::Definition::DiplomaticAction_XP2 * value);
    // XP2 declaration 0x231b840
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator begin();
    // XP2 declaration 0x291cad0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231b850
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::iterator end();
    // XP2 declaration 0x291cae0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::DiplomaticAction_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::DiplomaticAction_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2ab6e10  stock catalog-lookup
    const GameCore::Definition::DiplomaticAction_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DiplomaticAction_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22bebd0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticAction_XP2 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticAction_XP2 *, std::__1::allocator<GameCore::Definition::DiplomaticAction_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticState */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticState *, std::__1::allocator<GameCore::Definition::DiplomaticState *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticState *, std::__1::allocator<GameCore::Definition::DiplomaticState *> >::const_iterator;
public:
    // XP2 declaration 0x2246860
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState> &&);
    // XP2 declaration 0x2249750
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229fa30
    void clear();
    // XP2 declaration 0x22bf6c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bf700
    void push_back(GameCore::Definition::DiplomaticState * value);
    // XP2 declaration 0x228c200
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::const_iterator cbegin() const;
    // XP2 declaration 0x228c210
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::const_iterator cend() const;
    // XP2 declaration 0x208c480  stock catalog-lookup
    const GameCore::Definition::DiplomaticState * At(uint32_t index) const;
    // XP2 declaration 0x228bcf0
    const GameCore::Definition::DiplomaticState * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2097f60
    const GameCore::Definition::DiplomaticState * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DiplomaticState * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2097fd0
    uint32_t size() const;
    // XP2 declaration 0x2097f40
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticState *, std::__1::allocator<GameCore::Definition::DiplomaticState *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticState *, std::__1::allocator<GameCore::Definition::DiplomaticState *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticTrigger */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticTrigger *, std::__1::allocator<GameCore::Definition::DiplomaticTrigger *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticTrigger *, std::__1::allocator<GameCore::Definition::DiplomaticTrigger *> >::const_iterator;
public:
    // XP2 declaration 0x2246890
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger> &&);
    // XP2 declaration 0x22496f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229fb80
    void clear();
    // XP2 declaration 0x22c04c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c0500
    void push_back(GameCore::Definition::DiplomaticTrigger * value);
    // XP2 declaration 0x228ca50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::const_iterator cbegin() const;
    // XP2 declaration 0x228ca60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::DiplomaticTrigger * At(uint32_t) const;
    // XP2 declaration 0x228cb70
    const GameCore::Definition::DiplomaticTrigger * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::DiplomaticTrigger * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::DiplomaticTrigger * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x209a6f0
    uint32_t size() const;
    // XP2 declaration 0x2097120
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticTrigger *, std::__1::allocator<GameCore::Definition::DiplomaticTrigger *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticTrigger *, std::__1::allocator<GameCore::Definition::DiplomaticTrigger *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticVisibilitySource */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource *> >::const_iterator;
public:
    // XP2 declaration 0x22468c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> &&);
    // XP2 declaration 0x2249690
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229fcd0
    void clear();
    // XP2 declaration 0x22c12e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c1330
    void push_back(GameCore::Definition::DiplomaticVisibilitySource * value);
    // XP2 declaration 0x228cc50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator begin();
    // XP2 declaration 0x21b6ef0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator cbegin() const;
    // XP2 declaration 0x228cc60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::iterator end();
    // XP2 declaration 0x21b6f00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::const_iterator cend() const;
    // XP2 declaration 0x29b3480  stock catalog-lookup
    const GameCore::Definition::DiplomaticVisibilitySource * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::DiplomaticVisibilitySource * AtRow(int32_t) const;
    // XP2 declaration 0x29b3650
    const GameCore::Definition::DiplomaticVisibilitySource * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DiplomaticVisibilitySource * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c1320
    uint32_t size() const;
    // XP2 declaration 0x29b3150
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> {
private:
    /* template argument RefType = GameCore::Definition::DiplomaticVisibilitySource_XP1 */
    using iterator = std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1 *> >::const_iterator;
public:
    // XP2 declaration 0x22468d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1> &&);
    // XP2 declaration 0x2249670
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229fd40
    void clear();
    // XP2 declaration 0x22c1b00
    void reserve(uint32_t count);
    // XP2 declaration 0x22c1b50
    void push_back(GameCore::Definition::DiplomaticVisibilitySource_XP1 * value);
    // XP2 declaration 0x228cd70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::const_iterator cbegin() const;
    // XP2 declaration 0x228cd80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::DiplomaticVisibilitySource_XP1 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::DiplomaticVisibilitySource_XP1 * AtRow(int32_t) const;
    // XP2 declaration 0x21b6f10  stock catalog-lookup
    const GameCore::Definition::DiplomaticVisibilitySource_XP1 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DiplomaticVisibilitySource_XP1 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c1b40
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DiplomaticVisibilitySource_XP1 *, std::__1::allocator<GameCore::Definition::DiplomaticVisibilitySource_XP1 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> {
private:
    /* template argument RefType = GameCore::Definition::Discussion */
    using iterator = std::__1::vector<GameCore::Definition::Discussion *, std::__1::allocator<GameCore::Definition::Discussion *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Discussion *, std::__1::allocator<GameCore::Definition::Discussion *> >::const_iterator;
public:
    // XP2 declaration 0x22468e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> &&);
    // XP2 declaration 0x2249650
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229fdb0
    void clear();
    // XP2 declaration 0x22c2320
    void reserve(uint32_t count);
    // XP2 declaration 0x22c2360
    void push_back(GameCore::Definition::Discussion * value);
    // XP2 declaration 0x228cdd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator begin();
    // XP2 declaration 0x2c4f980
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator cbegin() const;
    // XP2 declaration 0x228cde0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::iterator end();
    // XP2 declaration 0x2c4f990
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::const_iterator cend() const;
    // XP2 declaration 0x295e120
    const GameCore::Definition::Discussion * At(uint32_t index) const;
    // XP2 declaration 0x210e460
    const GameCore::Definition::Discussion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2038d50  stock catalog-lookup
    const GameCore::Definition::Discussion * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Discussion * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x210e450  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x210e440  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Discussion *, std::__1::allocator<GameCore::Definition::Discussion *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Discussion *, std::__1::allocator<GameCore::Definition::Discussion *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> {
private:
    /* template argument RefType = GameCore::Definition::DistrictReplace */
    using iterator = std::__1::vector<GameCore::Definition::DistrictReplace *, std::__1::allocator<GameCore::Definition::DistrictReplace *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::DistrictReplace *, std::__1::allocator<GameCore::Definition::DistrictReplace *> >::const_iterator;
public:
    // XP2 declaration 0x2246970
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace> &&);
    // XP2 declaration 0x2249530
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a01a0
    void clear();
    // XP2 declaration 0x22c4d60
    void reserve(uint32_t count);
    // XP2 declaration 0x22c4db0
    void push_back(GameCore::Definition::DistrictReplace * value);
    // XP2 declaration 0x228f9a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator begin();
    // XP2 declaration 0x2939420
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator cbegin() const;
    // XP2 declaration 0x228f9b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::iterator end();
    // XP2 declaration 0x2939430
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DistrictReplace>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::DistrictReplace * At(uint32_t) const;
    // XP2 declaration 0x228f1b0
    const GameCore::Definition::DistrictReplace * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2baaf80  stock catalog-lookup
    const GameCore::Definition::DistrictReplace * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::DistrictReplace * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c4da0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::DistrictReplace *, std::__1::allocator<GameCore::Definition::DistrictReplace *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::DistrictReplace *, std::__1::allocator<GameCore::Definition::DistrictReplace *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> {
private:
    /* template argument RefType = GameCore::Definition::District_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::District_XP2 *, std::__1::allocator<GameCore::Definition::District_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::District_XP2 *, std::__1::allocator<GameCore::Definition::District_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246960
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2> &&);
    // XP2 declaration 0x2249550
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0130
    void clear();
    // XP2 declaration 0x22c4540
    void reserve(uint32_t count);
    // XP2 declaration 0x22c4590
    void push_back(GameCore::Definition::District_XP2 * value);
    // XP2 declaration 0x231bae0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator begin();
    // XP2 declaration 0x288c5e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231baf0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::iterator end();
    // XP2 declaration 0x288c5f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::District_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::District_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x21d5680  stock catalog-lookup
    const GameCore::Definition::District_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::District_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c4580
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::District_XP2 *, std::__1::allocator<GameCore::Definition::District_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::District_XP2 *, std::__1::allocator<GameCore::Definition::District_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> {
private:
    /* template argument RefType = GameCore::Definition::EmergencyAlliance_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2 *, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2 *, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246990
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2> &&);
    // XP2 declaration 0x22494f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0280
    void clear();
    // XP2 declaration 0x22c5db0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c5e00
    void push_back(GameCore::Definition::EmergencyAlliance_XP2 * value);
    // XP2 declaration 0x2290500
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x2290510
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::EmergencyAlliance_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::EmergencyAlliance_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x203baf0  stock catalog-lookup
    const GameCore::Definition::EmergencyAlliance_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::EmergencyAlliance_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c5df0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2 *, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::EmergencyAlliance_XP2 *, std::__1::allocator<GameCore::Definition::EmergencyAlliance_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> {
private:
    /* template argument RefType = GameCore::Definition::EmergencyGoalText */
    using iterator = std::__1::vector<GameCore::Definition::EmergencyGoalText *, std::__1::allocator<GameCore::Definition::EmergencyGoalText *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::EmergencyGoalText *, std::__1::allocator<GameCore::Definition::EmergencyGoalText *> >::const_iterator;
public:
    // XP2 declaration 0x22469b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText> &&);
    // XP2 declaration 0x22494b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0360
    void clear();
    // XP2 declaration 0x22c68d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c6920
    void push_back(GameCore::Definition::EmergencyGoalText * value);
    // XP2 declaration 0x231bc30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::const_iterator cbegin() const;
    // XP2 declaration 0x231bc40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyGoalText>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::EmergencyGoalText * At(uint32_t) const;
    // XP2 declaration 0x22900f0
    const GameCore::Definition::EmergencyGoalText * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::EmergencyGoalText * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::EmergencyGoalText * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c6910
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::EmergencyGoalText *, std::__1::allocator<GameCore::Definition::EmergencyGoalText *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::EmergencyGoalText *, std::__1::allocator<GameCore::Definition::EmergencyGoalText *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> {
private:
    /* template argument RefType = GameCore::Definition::EmergencyScoreSource */
    using iterator = std::__1::vector<GameCore::Definition::EmergencyScoreSource *, std::__1::allocator<GameCore::Definition::EmergencyScoreSource *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::EmergencyScoreSource *, std::__1::allocator<GameCore::Definition::EmergencyScoreSource *> >::const_iterator;
public:
    // XP2 declaration 0x22469d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource> &&);
    // XP2 declaration 0x2249470
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0440
    void clear();
    // XP2 declaration 0x22c7400
    void reserve(uint32_t count);
    // XP2 declaration 0x22c7450
    void push_back(GameCore::Definition::EmergencyScoreSource * value);
    // XP2 declaration 0x231bcc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator begin();
    // XP2 declaration 0x29388a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator cbegin() const;
    // XP2 declaration 0x231bcd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::iterator end();
    // XP2 declaration 0x29388b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyScoreSource>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::EmergencyScoreSource * At(uint32_t) const;
    // XP2 declaration 0x2290880
    const GameCore::Definition::EmergencyScoreSource * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::EmergencyScoreSource * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::EmergencyScoreSource * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c7440
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::EmergencyScoreSource *, std::__1::allocator<GameCore::Definition::EmergencyScoreSource *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::EmergencyScoreSource *, std::__1::allocator<GameCore::Definition::EmergencyScoreSource *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> {
private:
    /* template argument RefType = GameCore::Definition::EmergencyText */
    using iterator = std::__1::vector<GameCore::Definition::EmergencyText *, std::__1::allocator<GameCore::Definition::EmergencyText *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::EmergencyText *, std::__1::allocator<GameCore::Definition::EmergencyText *> >::const_iterator;
public:
    // XP2 declaration 0x22469e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText> &&);
    // XP2 declaration 0x2249450
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a04b0
    void clear();
    // XP2 declaration 0x22c7c30
    void reserve(uint32_t count);
    // XP2 declaration 0x22c7c80
    void push_back(GameCore::Definition::EmergencyText * value);
    // XP2 declaration 0x231bd40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::const_iterator cbegin() const;
    // XP2 declaration 0x231bd50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyText>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::EmergencyText * At(uint32_t) const;
    // XP2 declaration 0x2290060
    const GameCore::Definition::EmergencyText * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::EmergencyText * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::EmergencyText * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c7c70
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::EmergencyText *, std::__1::allocator<GameCore::Definition::EmergencyText *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::EmergencyText *, std::__1::allocator<GameCore::Definition::EmergencyText *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> {
private:
    /* template argument RefType = GameCore::Definition::Era */
    using iterator = std::__1::vector<GameCore::Definition::Era *, std::__1::allocator<GameCore::Definition::Era *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Era *, std::__1::allocator<GameCore::Definition::Era *> >::const_iterator;
public:
    // XP2 declaration 0x22469f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> &&);
    // XP2 declaration 0x2249430
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0520
    void clear();
    // XP2 declaration 0x22c8460
    void reserve(uint32_t count);
    // XP2 declaration 0x22c84a0
    void push_back(GameCore::Definition::Era * value);
    // XP2 declaration 0x2290c50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator begin();
    // XP2 declaration 0x20dfcb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator cbegin() const;
    // XP2 declaration 0x2290c60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::iterator end();
    // XP2 declaration 0x20dfcc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::const_iterator cend() const;
    // XP2 declaration 0x2036910  stock catalog-lookup
    const GameCore::Definition::Era * At(uint32_t index) const;
    // XP2 declaration 0x2284180
    const GameCore::Definition::Era * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21de190  stock catalog-lookup
    const GameCore::Definition::Era * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Era * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x205b720  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2059b00  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Era *, std::__1::allocator<GameCore::Definition::Era *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Era *, std::__1::allocator<GameCore::Definition::Era *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> {
private:
    /* template argument RefType = GameCore::Definition::Era_XP1 */
    using iterator = std::__1::vector<GameCore::Definition::Era_XP1 *, std::__1::allocator<GameCore::Definition::Era_XP1 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Era_XP1 *, std::__1::allocator<GameCore::Definition::Era_XP1 *> >::const_iterator;
public:
    // XP2 declaration 0x2246a00
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1> &&);
    // XP2 declaration 0x2249410
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0590
    void clear();
    // XP2 declaration 0x22c8c70
    void reserve(uint32_t count);
    // XP2 declaration 0x22c8cc0
    void push_back(GameCore::Definition::Era_XP1 * value);
    // XP2 declaration 0x231bdd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::const_iterator cbegin() const;
    // XP2 declaration 0x231bde0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP1>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Era_XP1 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Era_XP1 * AtRow(int32_t) const;
    // XP2 declaration 0x299dd80  stock catalog-lookup
    const GameCore::Definition::Era_XP1 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Era_XP1 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c8cb0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Era_XP1 *, std::__1::allocator<GameCore::Definition::Era_XP1 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Era_XP1 *, std::__1::allocator<GameCore::Definition::Era_XP1 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Era_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Era_XP2 *, std::__1::allocator<GameCore::Definition::Era_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Era_XP2 *, std::__1::allocator<GameCore::Definition::Era_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246a10
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2> &&);
    // XP2 declaration 0x22493f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0600
    void clear();
    // XP2 declaration 0x22c94a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22c94f0
    void push_back(GameCore::Definition::Era_XP2 * value);
    // XP2 declaration 0x231be30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231be40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Era_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Era_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2988970  stock catalog-lookup
    const GameCore::Definition::Era_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Era_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c94e0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Era_XP2 *, std::__1::allocator<GameCore::Definition::Era_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Era_XP2 *, std::__1::allocator<GameCore::Definition::Era_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> {
private:
    /* template argument RefType = GameCore::Definition::Feature */
    using iterator = std::__1::vector<GameCore::Definition::Feature *, std::__1::allocator<GameCore::Definition::Feature *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Feature *, std::__1::allocator<GameCore::Definition::Feature *> >::const_iterator;
public:
    // XP2 declaration 0x2246a70
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> &&);
    // XP2 declaration 0x2249330
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a08a0
    void clear();
    // XP2 declaration 0x22cabd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cac10
    void push_back(GameCore::Definition::Feature * value);
    // XP2 declaration 0x22929a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator begin();
    // XP2 declaration 0x20e3290
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator cbegin() const;
    // XP2 declaration 0x22929b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::iterator end();
    // XP2 declaration 0x20e32a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::const_iterator cend() const;
    // XP2 declaration 0x1fe25c0  stock catalog-lookup
    const GameCore::Definition::Feature * At(uint32_t index) const;
    // XP2 declaration 0x2281f80
    const GameCore::Definition::Feature * AtRow(int32_t rowid) const;
    // XP2 declaration 0x1fe7fc0  stock catalog-lookup
    const GameCore::Definition::Feature * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Feature * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x1fe8030  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe7fa0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Feature *, std::__1::allocator<GameCore::Definition::Feature *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Feature *, std::__1::allocator<GameCore::Definition::Feature *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> {
private:
    /* template argument RefType = GameCore::Definition::Feature_Floodplain */
    using iterator = std::__1::vector<GameCore::Definition::Feature_Floodplain *, std::__1::allocator<GameCore::Definition::Feature_Floodplain *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Feature_Floodplain *, std::__1::allocator<GameCore::Definition::Feature_Floodplain *> >::const_iterator;
public:
    // XP2 declaration 0x2246a90
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain> &&);
    // XP2 declaration 0x22492f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0980
    void clear();
    // XP2 declaration 0x22cb6e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cb730
    void push_back(GameCore::Definition::Feature_Floodplain * value);
    // XP2 declaration 0x231bf40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::const_iterator cbegin() const;
    // XP2 declaration 0x231bf50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_Floodplain>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Feature_Floodplain * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Feature_Floodplain * AtRow(int32_t) const;
    // XP2 declaration 0x2dea360  stock catalog-lookup
    const GameCore::Definition::Feature_Floodplain * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Feature_Floodplain * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cb720
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Feature_Floodplain *, std::__1::allocator<GameCore::Definition::Feature_Floodplain *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Feature_Floodplain *, std::__1::allocator<GameCore::Definition::Feature_Floodplain *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> {
private:
    /* template argument RefType = GameCore::Definition::Feature_UnitMovement */
    using iterator = std::__1::vector<GameCore::Definition::Feature_UnitMovement *, std::__1::allocator<GameCore::Definition::Feature_UnitMovement *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Feature_UnitMovement *, std::__1::allocator<GameCore::Definition::Feature_UnitMovement *> >::const_iterator;
public:
    // XP2 declaration 0x2246ab0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement> &&);
    // XP2 declaration 0x22492b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0a60
    void clear();
    // XP2 declaration 0x22cc210
    void reserve(uint32_t count);
    // XP2 declaration 0x22cc260
    void push_back(GameCore::Definition::Feature_UnitMovement * value);
    // XP2 declaration 0x231bfb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::const_iterator cbegin() const;
    // XP2 declaration 0x231bfc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Feature_UnitMovement * At(uint32_t) const;
    // XP2 declaration 0x2293210
    const GameCore::Definition::Feature_UnitMovement * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Feature_UnitMovement * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Feature_UnitMovement * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cc250
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Feature_UnitMovement *, std::__1::allocator<GameCore::Definition::Feature_UnitMovement *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Feature_UnitMovement *, std::__1::allocator<GameCore::Definition::Feature_UnitMovement *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Feature_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Feature_XP2 *, std::__1::allocator<GameCore::Definition::Feature_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Feature_XP2 *, std::__1::allocator<GameCore::Definition::Feature_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246ac0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2> &&);
    // XP2 declaration 0x2249290
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0ad0
    void clear();
    // XP2 declaration 0x22cca40
    void reserve(uint32_t count);
    // XP2 declaration 0x22cca90
    void push_back(GameCore::Definition::Feature_XP2 * value);
    // XP2 declaration 0x231c010
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231c020
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Feature_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Feature_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x21d54e0  stock catalog-lookup
    const GameCore::Definition::Feature_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Feature_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cca80
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Feature_XP2 *, std::__1::allocator<GameCore::Definition::Feature_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Feature_XP2 *, std::__1::allocator<GameCore::Definition::Feature_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> {
private:
    /* template argument RefType = GameCore::Definition::Flavor */
    using iterator = std::__1::vector<GameCore::Definition::Flavor *, std::__1::allocator<GameCore::Definition::Flavor *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Flavor *, std::__1::allocator<GameCore::Definition::Flavor *> >::const_iterator;
public:
    // XP2 declaration 0x2246ae0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor> &&);
    // XP2 declaration 0x2249250
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0bb0
    void clear();
    // XP2 declaration 0x22cd560
    void reserve(uint32_t count);
    // XP2 declaration 0x22cd5b0
    void push_back(GameCore::Definition::Flavor * value);
    // XP2 declaration 0x231c080
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::const_iterator cbegin() const;
    // XP2 declaration 0x231c090
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Flavor>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Flavor * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Flavor * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Flavor * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Flavor * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cd5a0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Flavor *, std::__1::allocator<GameCore::Definition::Flavor *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Flavor *, std::__1::allocator<GameCore::Definition::Flavor *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> {
private:
    /* template argument RefType = GameCore::Definition::GameSpeed */
    using iterator = std::__1::vector<GameCore::Definition::GameSpeed *, std::__1::allocator<GameCore::Definition::GameSpeed *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GameSpeed *, std::__1::allocator<GameCore::Definition::GameSpeed *> >::const_iterator;
public:
    // XP2 declaration 0x2246af0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> &&);
    // XP2 declaration 0x2249230
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0c20
    void clear();
    // XP2 declaration 0x22cdd90
    void reserve(uint32_t count);
    // XP2 declaration 0x22cdde0
    void push_back(GameCore::Definition::GameSpeed * value);
    // XP2 declaration 0x2293a60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::const_iterator cbegin() const;
    // XP2 declaration 0x2293a70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::const_iterator cend() const;
    // XP2 declaration 0x2849bb0  stock catalog-lookup
    const GameCore::Definition::GameSpeed * At(uint32_t index) const;
    // XP2 declaration 0x2294550
    const GameCore::Definition::GameSpeed * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21e3c60  stock catalog-lookup
    const GameCore::Definition::GameSpeed * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GameSpeed * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cddd0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295bd50  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GameSpeed *, std::__1::allocator<GameCore::Definition::GameSpeed *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GameSpeed *, std::__1::allocator<GameCore::Definition::GameSpeed *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> {
private:
    /* template argument RefType = GameCore::Definition::GameSpeed_Scaling */
    using iterator = std::__1::vector<GameCore::Definition::GameSpeed_Scaling *, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GameSpeed_Scaling *, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling *> >::const_iterator;
public:
    // XP2 declaration 0x2246b10
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling> &&);
    // XP2 declaration 0x22491f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0d00
    void clear();
    // XP2 declaration 0x22ce8b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ce900
    void push_back(GameCore::Definition::GameSpeed_Scaling * value);
    // XP2 declaration 0x2294190
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::const_iterator cbegin() const;
    // XP2 declaration 0x22941a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed_Scaling>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::GameSpeed_Scaling * At(uint32_t) const;
    // XP2 declaration 0x2293a90
    const GameCore::Definition::GameSpeed_Scaling * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::GameSpeed_Scaling * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::GameSpeed_Scaling * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ce8f0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GameSpeed_Scaling *, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GameSpeed_Scaling *, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> {
private:
    /* template argument RefType = GameCore::Definition::GoodyHut */
    using iterator = std::__1::vector<GameCore::Definition::GoodyHut *, std::__1::allocator<GameCore::Definition::GoodyHut *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GoodyHut *, std::__1::allocator<GameCore::Definition::GoodyHut *> >::const_iterator;
public:
    // XP2 declaration 0x2246b30
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> &&);
    // XP2 declaration 0x22491b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0de0
    void clear();
    // XP2 declaration 0x22cf3e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22cf430
    void push_back(GameCore::Definition::GoodyHut * value);
    // XP2 declaration 0x22945d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::const_iterator cbegin() const;
    // XP2 declaration 0x22945e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::const_iterator cend() const;
    // XP2 declaration 0x2b079f0  stock catalog-lookup
    const GameCore::Definition::GoodyHut * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::GoodyHut * AtRow(int32_t) const;
    // XP2 declaration 0x29edfa0
    const GameCore::Definition::GoodyHut * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29eb660
    const GameCore::Definition::GoodyHut * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cf420  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2b079d0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GoodyHut *, std::__1::allocator<GameCore::Definition::GoodyHut *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GoodyHut *, std::__1::allocator<GameCore::Definition::GoodyHut *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> {
private:
    /* template argument RefType = GameCore::Definition::GoodyHutSubType */
    using iterator = std::__1::vector<GameCore::Definition::GoodyHutSubType *, std::__1::allocator<GameCore::Definition::GoodyHutSubType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GoodyHutSubType *, std::__1::allocator<GameCore::Definition::GoodyHutSubType *> >::const_iterator;
public:
    // XP2 declaration 0x2246b40
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType> &&);
    // XP2 declaration 0x2249190
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0e50
    void clear();
    // XP2 declaration 0x22cfc10
    void reserve(uint32_t count);
    // XP2 declaration 0x22cfc60
    void push_back(GameCore::Definition::GoodyHutSubType * value);
    // XP2 declaration 0x231c1e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::const_iterator cbegin() const;
    // XP2 declaration 0x231c1f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType>::const_iterator cend() const;
    // XP2 declaration 0x242f980  stock catalog-lookup
    const GameCore::Definition::GoodyHutSubType * At(uint32_t index) const;
    // XP2 declaration 0x2294630
    const GameCore::Definition::GoodyHutSubType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x29eb5f0
    const GameCore::Definition::GoodyHutSubType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GoodyHutSubType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22cfc50
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GoodyHutSubType *, std::__1::allocator<GameCore::Definition::GoodyHutSubType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GoodyHutSubType *, std::__1::allocator<GameCore::Definition::GoodyHutSubType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> {
private:
    /* template argument RefType = GameCore::Definition::GoodyHutSubType_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2 *, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2 *, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246b50
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2> &&);
    // XP2 declaration 0x2249170
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0ec0
    void clear();
    // XP2 declaration 0x22d0440
    void reserve(uint32_t count);
    // XP2 declaration 0x22d0490
    void push_back(GameCore::Definition::GoodyHutSubType_XP2 * value);
    // XP2 declaration 0x231c240
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231c250
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHutSubType_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::GoodyHutSubType_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::GoodyHutSubType_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2b07be0  stock catalog-lookup
    const GameCore::Definition::GoodyHutSubType_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GoodyHutSubType_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d0480
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2 *, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GoodyHutSubType_XP2 *, std::__1::allocator<GameCore::Definition::GoodyHutSubType_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> {
private:
    /* template argument RefType = GameCore::Definition::Gossip */
    using iterator = std::__1::vector<GameCore::Definition::Gossip *, std::__1::allocator<GameCore::Definition::Gossip *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Gossip *, std::__1::allocator<GameCore::Definition::Gossip *> >::const_iterator;
public:
    // XP2 declaration 0x2246b60
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> &&);
    // XP2 declaration 0x2249150
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0f30
    void clear();
    // XP2 declaration 0x22d0c70
    void reserve(uint32_t count);
    // XP2 declaration 0x22d0cc0
    void push_back(GameCore::Definition::Gossip * value);
    // XP2 declaration 0x231c2a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::const_iterator cbegin() const;
    // XP2 declaration 0x231c2b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::const_iterator cend() const;
    // XP2 declaration 0x295be00
    const GameCore::Definition::Gossip * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Gossip * AtRow(int32_t) const;
    // XP2 declaration 0x2756db0
    const GameCore::Definition::Gossip * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Gossip * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d0cb0
    uint32_t size() const;
    // XP2 declaration 0x295bdf0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Gossip *, std::__1::allocator<GameCore::Definition::Gossip *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Gossip *, std::__1::allocator<GameCore::Definition::Gossip *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> {
private:
    /* template argument RefType = GameCore::Definition::Government */
    using iterator = std::__1::vector<GameCore::Definition::Government *, std::__1::allocator<GameCore::Definition::Government *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Government *, std::__1::allocator<GameCore::Definition::Government *> >::const_iterator;
public:
    // XP2 declaration 0x2246b70
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> &&);
    // XP2 declaration 0x2249130
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0fa0
    void clear();
    // XP2 declaration 0x22d14a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d14e0
    void push_back(GameCore::Definition::Government * value);
    // XP2 declaration 0x22949b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator begin();
    // XP2 declaration 0x203af90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator cbegin() const;
    // XP2 declaration 0x22949c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::iterator end();
    // XP2 declaration 0x203afa0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::const_iterator cend() const;
    // XP2 declaration 0x203ba60  stock catalog-lookup
    const GameCore::Definition::Government * At(uint32_t index) const;
    // XP2 declaration 0x2288450
    const GameCore::Definition::Government * AtRow(int32_t rowid) const;
    // XP2 declaration 0x203d810  stock catalog-lookup
    const GameCore::Definition::Government * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Government * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2052710  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x203a8f0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Government *, std::__1::allocator<GameCore::Definition::Government *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Government *, std::__1::allocator<GameCore::Definition::Government *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> {
private:
    /* template argument RefType = GameCore::Definition::GovernmentBonusName */
    using iterator = std::__1::vector<GameCore::Definition::GovernmentBonusName *, std::__1::allocator<GameCore::Definition::GovernmentBonusName *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GovernmentBonusName *, std::__1::allocator<GameCore::Definition::GovernmentBonusName *> >::const_iterator;
public:
    // XP2 declaration 0x2246ba0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName> &&);
    // XP2 declaration 0x22490d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a10f0
    void clear();
    // XP2 declaration 0x22d27d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d2820
    void push_back(GameCore::Definition::GovernmentBonusName * value);
    // XP2 declaration 0x231c3b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::const_iterator cbegin() const;
    // XP2 declaration 0x231c3c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentBonusName>::const_iterator cend() const;
    // XP2 declaration 0x295c930
    const GameCore::Definition::GovernmentBonusName * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::GovernmentBonusName * AtRow(int32_t) const;
    // XP2 declaration 0x295c950  stock catalog-lookup
    const GameCore::Definition::GovernmentBonusName * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GovernmentBonusName * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d2810  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295c920  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GovernmentBonusName *, std::__1::allocator<GameCore::Definition::GovernmentBonusName *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GovernmentBonusName *, std::__1::allocator<GameCore::Definition::GovernmentBonusName *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> {
private:
    /* template argument RefType = GameCore::Definition::GovernmentSlot */
    using iterator = std::__1::vector<GameCore::Definition::GovernmentSlot *, std::__1::allocator<GameCore::Definition::GovernmentSlot *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GovernmentSlot *, std::__1::allocator<GameCore::Definition::GovernmentSlot *> >::const_iterator;
public:
    // XP2 declaration 0x2246bb0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> &&);
    // XP2 declaration 0x22490b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1160
    void clear();
    // XP2 declaration 0x22d3000
    void reserve(uint32_t count);
    // XP2 declaration 0x22d3040
    void push_back(GameCore::Definition::GovernmentSlot * value);
    // XP2 declaration 0x231c410
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator begin();
    // XP2 declaration 0x203c790
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator cbegin() const;
    // XP2 declaration 0x231c420
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::iterator end();
    // XP2 declaration 0x203c7a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::const_iterator cend() const;
    // XP2 declaration 0x203b470  stock catalog-lookup
    const GameCore::Definition::GovernmentSlot * At(uint32_t index) const;
    // XP2 declaration 0x2294e80
    const GameCore::Definition::GovernmentSlot * AtRow(int32_t rowid) const;
    // XP2 declaration 0x203c3f0  stock catalog-lookup
    const GameCore::Definition::GovernmentSlot * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GovernmentSlot * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2052460  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x203a7a0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GovernmentSlot *, std::__1::allocator<GameCore::Definition::GovernmentSlot *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GovernmentSlot *, std::__1::allocator<GameCore::Definition::GovernmentSlot *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> {
private:
    /* template argument RefType = GameCore::Definition::GovernmentTier */
    using iterator = std::__1::vector<GameCore::Definition::GovernmentTier *, std::__1::allocator<GameCore::Definition::GovernmentTier *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GovernmentTier *, std::__1::allocator<GameCore::Definition::GovernmentTier *> >::const_iterator;
public:
    // XP2 declaration 0x2246bc0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier> &&);
    // XP2 declaration 0x2249090
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a11d0
    void clear();
    // XP2 declaration 0x22d3810
    void reserve(uint32_t count);
    // XP2 declaration 0x22d3860
    void push_back(GameCore::Definition::GovernmentTier * value);
    // XP2 declaration 0x2294de0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::const_iterator cbegin() const;
    // XP2 declaration 0x2294df0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>::const_iterator cend() const;
    // XP2 declaration 0x2a829b0
    const GameCore::Definition::GovernmentTier * At(uint32_t index) const;
    // XP2 declaration 0x22843f0
    const GameCore::Definition::GovernmentTier * AtRow(int32_t rowid) const;
    // XP2 declaration 0x284a570  stock catalog-lookup
    const GameCore::Definition::GovernmentTier * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2849ce0  stock catalog-lookup
    const GameCore::Definition::GovernmentTier * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d3850  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2a80130  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GovernmentTier *, std::__1::allocator<GameCore::Definition::GovernmentTier *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GovernmentTier *, std::__1::allocator<GameCore::Definition::GovernmentTier *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Government_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Government_XP2 *, std::__1::allocator<GameCore::Definition::Government_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Government_XP2 *, std::__1::allocator<GameCore::Definition::Government_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246b90
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2> &&);
    // XP2 declaration 0x22490f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1080
    void clear();
    // XP2 declaration 0x22d1fb0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d2000
    void push_back(GameCore::Definition::Government_XP2 * value);
    // XP2 declaration 0x231c350
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231c360
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Government_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Government_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x21d5b00  stock catalog-lookup
    const GameCore::Definition::Government_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Government_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d1ff0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Government_XP2 *, std::__1::allocator<GameCore::Definition::Government_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Government_XP2 *, std::__1::allocator<GameCore::Definition::Government_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> {
private:
    /* template argument RefType = GameCore::Definition::GovernorCannotAssign */
    using iterator = std::__1::vector<GameCore::Definition::GovernorCannotAssign *, std::__1::allocator<GameCore::Definition::GovernorCannotAssign *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GovernorCannotAssign *, std::__1::allocator<GameCore::Definition::GovernorCannotAssign *> >::const_iterator;
public:
    // XP2 declaration 0x2246bf0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign> &&);
    // XP2 declaration 0x2249030
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1320
    void clear();
    // XP2 declaration 0x22d5080
    void reserve(uint32_t count);
    // XP2 declaration 0x22d50d0
    void push_back(GameCore::Definition::GovernorCannotAssign * value);
    // XP2 declaration 0x231c540
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator begin();
    // XP2 declaration 0x242faa0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator cbegin() const;
    // XP2 declaration 0x231c550
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::iterator end();
    // XP2 declaration 0x242fab0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorCannotAssign>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::GovernorCannotAssign * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::GovernorCannotAssign * AtRow(int32_t) const;
    // XP2 declaration 0x21d5c10
    const GameCore::Definition::GovernorCannotAssign * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GovernorCannotAssign * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d50c0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GovernorCannotAssign *, std::__1::allocator<GameCore::Definition::GovernorCannotAssign *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GovernorCannotAssign *, std::__1::allocator<GameCore::Definition::GovernorCannotAssign *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> {
private:
    /* template argument RefType = GameCore::Definition::GovernorPromotion */
    using iterator = std::__1::vector<GameCore::Definition::GovernorPromotion *, std::__1::allocator<GameCore::Definition::GovernorPromotion *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GovernorPromotion *, std::__1::allocator<GameCore::Definition::GovernorPromotion *> >::const_iterator;
public:
    // XP2 declaration 0x2246c10
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> &&);
    // XP2 declaration 0x2248ff0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1400
    void clear();
    // XP2 declaration 0x22d5ba0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d5be0
    void push_back(GameCore::Definition::GovernorPromotion * value);
    // XP2 declaration 0x2295640
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator begin();
    // XP2 declaration 0x2104360
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator cbegin() const;
    // XP2 declaration 0x2295650
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::iterator end();
    // XP2 declaration 0x2104370
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::const_iterator cend() const;
    // XP2 declaration 0x21195a0  stock catalog-lookup
    const GameCore::Definition::GovernorPromotion * At(uint32_t index) const;
    // XP2 declaration 0x2294f40
    const GameCore::Definition::GovernorPromotion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21195d0
    const GameCore::Definition::GovernorPromotion * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GovernorPromotion * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2115760  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2104350  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GovernorPromotion *, std::__1::allocator<GameCore::Definition::GovernorPromotion *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GovernorPromotion *, std::__1::allocator<GameCore::Definition::GovernorPromotion *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> {
private:
    /* template argument RefType = GameCore::Definition::GovernorPromotionCondition */
    using iterator = std::__1::vector<GameCore::Definition::GovernorPromotionCondition *, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GovernorPromotionCondition *, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition *> >::const_iterator;
public:
    // XP2 declaration 0x2246c20
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition> &&);
    // XP2 declaration 0x2248fd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1470
    void clear();
    // XP2 declaration 0x22d63b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d6400
    void push_back(GameCore::Definition::GovernorPromotionCondition * value);
    // XP2 declaration 0x2295a00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator begin();
    // XP2 declaration 0x2b0d920
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator cbegin() const;
    // XP2 declaration 0x2295a10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::iterator end();
    // XP2 declaration 0x2b0d930
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::GovernorPromotionCondition * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::GovernorPromotionCondition * AtRow(int32_t) const;
    // XP2 declaration 0x2dcebb0
    const GameCore::Definition::GovernorPromotionCondition * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GovernorPromotionCondition * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d63f0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GovernorPromotionCondition *, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GovernorPromotionCondition *, std::__1::allocator<GameCore::Definition::GovernorPromotionCondition *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Governor_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Governor_XP2 *, std::__1::allocator<GameCore::Definition::Governor_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Governor_XP2 *, std::__1::allocator<GameCore::Definition::Governor_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246be0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2> &&);
    // XP2 declaration 0x2249050
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a12b0
    void clear();
    // XP2 declaration 0x22d4850
    void reserve(uint32_t count);
    // XP2 declaration 0x22d48a0
    void push_back(GameCore::Definition::Governor_XP2 * value);
    // XP2 declaration 0x231c4e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231c4f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Governor_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Governor_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2b0d7c0  stock catalog-lookup
    const GameCore::Definition::Governor_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Governor_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d4890
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Governor_XP2 *, std::__1::allocator<GameCore::Definition::Governor_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Governor_XP2 *, std::__1::allocator<GameCore::Definition::Governor_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> {
private:
    /* template argument RefType = GameCore::Definition::GreatPersonClass */
    using iterator = std::__1::vector<GameCore::Definition::GreatPersonClass *, std::__1::allocator<GameCore::Definition::GreatPersonClass *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GreatPersonClass *, std::__1::allocator<GameCore::Definition::GreatPersonClass *> >::const_iterator;
public:
    // XP2 declaration 0x2246c70
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> &&);
    // XP2 declaration 0x2248f30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a16a0
    void clear();
    // XP2 declaration 0x22d77e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d7820
    void push_back(GameCore::Definition::GreatPersonClass * value);
    // XP2 declaration 0x2295b50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator begin();
    // XP2 declaration 0x20a1060
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator cbegin() const;
    // XP2 declaration 0x2295b60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::iterator end();
    // XP2 declaration 0x20a1070
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::const_iterator cend() const;
    // XP2 declaration 0x20de5b0  stock catalog-lookup
    const GameCore::Definition::GreatPersonClass * At(uint32_t index) const;
    // XP2 declaration 0x2287630
    const GameCore::Definition::GreatPersonClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x20de6d0  stock catalog-lookup
    const GameCore::Definition::GreatPersonClass * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GreatPersonClass * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x20e9b60  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x20e9b50  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GreatPersonClass *, std::__1::allocator<GameCore::Definition::GreatPersonClass *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GreatPersonClass *, std::__1::allocator<GameCore::Definition::GreatPersonClass *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> {
private:
    /* template argument RefType = GameCore::Definition::GreatWorkObjectType */
    using iterator = std::__1::vector<GameCore::Definition::GreatWorkObjectType *, std::__1::allocator<GameCore::Definition::GreatWorkObjectType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GreatWorkObjectType *, std::__1::allocator<GameCore::Definition::GreatWorkObjectType *> >::const_iterator;
public:
    // XP2 declaration 0x2246cf0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> &&);
    // XP2 declaration 0x2248e30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1a20
    void clear();
    // XP2 declaration 0x22da9a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22da9e0
    void push_back(GameCore::Definition::GreatWorkObjectType * value);
    // XP2 declaration 0x2296890
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator begin();
    // XP2 declaration 0x203c0b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator cbegin() const;
    // XP2 declaration 0x22968a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::iterator end();
    // XP2 declaration 0x203c0c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::const_iterator cend() const;
    // XP2 declaration 0x203be70
    const GameCore::Definition::GreatWorkObjectType * At(uint32_t index) const;
    // XP2 declaration 0x22876e0
    const GameCore::Definition::GreatWorkObjectType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x203bea0  stock catalog-lookup
    const GameCore::Definition::GreatWorkObjectType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GreatWorkObjectType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x203c0a0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2035590  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GreatWorkObjectType *, std::__1::allocator<GameCore::Definition::GreatWorkObjectType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GreatWorkObjectType *, std::__1::allocator<GameCore::Definition::GreatWorkObjectType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> {
private:
    /* template argument RefType = GameCore::Definition::GreatWorkSlotType */
    using iterator = std::__1::vector<GameCore::Definition::GreatWorkSlotType *, std::__1::allocator<GameCore::Definition::GreatWorkSlotType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GreatWorkSlotType *, std::__1::allocator<GameCore::Definition::GreatWorkSlotType *> >::const_iterator;
public:
    // XP2 declaration 0x2246d00
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType> &&);
    // XP2 declaration 0x2248e10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1a90
    void clear();
    // XP2 declaration 0x22db1b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22db200
    void push_back(GameCore::Definition::GreatWorkSlotType * value);
    // XP2 declaration 0x231c8c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::const_iterator cbegin() const;
    // XP2 declaration 0x231c8d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkSlotType>::const_iterator cend() const;
    // XP2 declaration 0x295cb90
    const GameCore::Definition::GreatWorkSlotType * At(uint32_t index) const;
    // XP2 declaration 0x2296970
    const GameCore::Definition::GreatWorkSlotType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295cbb0  stock catalog-lookup
    const GameCore::Definition::GreatWorkSlotType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GreatWorkSlotType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22db1f0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295cb80  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GreatWorkSlotType *, std::__1::allocator<GameCore::Definition::GreatWorkSlotType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GreatWorkSlotType *, std::__1::allocator<GameCore::Definition::GreatWorkSlotType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> {
private:
    /* template argument RefType = GameCore::Definition::GreatWork_ImprovementType */
    using iterator = std::__1::vector<GameCore::Definition::GreatWork_ImprovementType *, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GreatWork_ImprovementType *, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType *> >::const_iterator;
public:
    // XP2 declaration 0x2246ca0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType> &&);
    // XP2 declaration 0x2248ed0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a17f0
    void clear();
    // XP2 declaration 0x22d9040
    void reserve(uint32_t count);
    // XP2 declaration 0x22d9090
    void push_back(GameCore::Definition::GreatWork_ImprovementType * value);
    // XP2 declaration 0x231c780
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::const_iterator cbegin() const;
    // XP2 declaration 0x231c790
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::GreatWork_ImprovementType * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::GreatWork_ImprovementType * AtRow(int32_t) const;
    // XP2 declaration 0x264cd20
    const GameCore::Definition::GreatWork_ImprovementType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GreatWork_ImprovementType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d9080
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GreatWork_ImprovementType *, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GreatWork_ImprovementType *, std::__1::allocator<GameCore::Definition::GreatWork_ImprovementType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> {
private:
    /* template argument RefType = GameCore::Definition::GreatWork_MODE */
    using iterator = std::__1::vector<GameCore::Definition::GreatWork_MODE *, std::__1::allocator<GameCore::Definition::GreatWork_MODE *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::GreatWork_MODE *, std::__1::allocator<GameCore::Definition::GreatWork_MODE *> >::const_iterator;
public:
    // XP2 declaration 0x2246cb0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE> &&);
    // XP2 declaration 0x2248eb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1860
    void clear();
    // XP2 declaration 0x22d9870
    void reserve(uint32_t count);
    // XP2 declaration 0x22d98c0
    void push_back(GameCore::Definition::GreatWork_MODE * value);
    // XP2 declaration 0x231c7e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::const_iterator cbegin() const;
    // XP2 declaration 0x231c7f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_MODE>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::GreatWork_MODE * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::GreatWork_MODE * AtRow(int32_t) const;
    // XP2 declaration 0x297a9c0  stock catalog-lookup
    const GameCore::Definition::GreatWork_MODE * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::GreatWork_MODE * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d98b0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::GreatWork_MODE *, std::__1::allocator<GameCore::Definition::GreatWork_MODE *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::GreatWork_MODE *, std::__1::allocator<GameCore::Definition::GreatWork_MODE *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> {
private:
    /* template argument RefType = GameCore::Definition::Happiness */
    using iterator = std::__1::vector<GameCore::Definition::Happiness *, std::__1::allocator<GameCore::Definition::Happiness *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Happiness *, std::__1::allocator<GameCore::Definition::Happiness *> >::const_iterator;
public:
    // XP2 declaration 0x2246d10
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> &&);
    // XP2 declaration 0x2248df0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1b00
    void clear();
    // XP2 declaration 0x22db9e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22dba30
    void push_back(GameCore::Definition::Happiness * value);
    // XP2 declaration 0x231c920
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator begin();
    // XP2 declaration 0x2473d70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator cbegin() const;
    // XP2 declaration 0x231c930
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::iterator end();
    // XP2 declaration 0x2473d80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::const_iterator cend() const;
    // XP2 declaration 0x242d310  stock catalog-lookup
    const GameCore::Definition::Happiness * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Happiness * AtRow(int32_t) const;
    // XP2 declaration 0x284bf10
    const GameCore::Definition::Happiness * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Happiness * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22dba20  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295d3f0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Happiness *, std::__1::allocator<GameCore::Definition::Happiness *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Happiness *, std::__1::allocator<GameCore::Definition::Happiness *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> {
private:
    /* template argument RefType = GameCore::Definition::Happiness_XP1 */
    using iterator = std::__1::vector<GameCore::Definition::Happiness_XP1 *, std::__1::allocator<GameCore::Definition::Happiness_XP1 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Happiness_XP1 *, std::__1::allocator<GameCore::Definition::Happiness_XP1 *> >::const_iterator;
public:
    // XP2 declaration 0x2246d20
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1> &&);
    // XP2 declaration 0x2248dd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1b70
    void clear();
    // XP2 declaration 0x22dc210
    void reserve(uint32_t count);
    // XP2 declaration 0x22dc260
    void push_back(GameCore::Definition::Happiness_XP1 * value);
    // XP2 declaration 0x231c980
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::const_iterator cbegin() const;
    // XP2 declaration 0x231c990
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness_XP1>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Happiness_XP1 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Happiness_XP1 * AtRow(int32_t) const;
    // XP2 declaration 0x2be58d0  stock catalog-lookup
    const GameCore::Definition::Happiness_XP1 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Happiness_XP1 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22dc250
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Happiness_XP1 *, std::__1::allocator<GameCore::Definition::Happiness_XP1 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Happiness_XP1 *, std::__1::allocator<GameCore::Definition::Happiness_XP1 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> {
private:
    /* template argument RefType = GameCore::Definition::HeroClass */
    using iterator = std::__1::vector<GameCore::Definition::HeroClass *, std::__1::allocator<GameCore::Definition::HeroClass *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::HeroClass *, std::__1::allocator<GameCore::Definition::HeroClass *> >::const_iterator;
public:
    // XP2 declaration 0x2246d30
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> &&);
    // XP2 declaration 0x2248db0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1be0
    void clear();
    // XP2 declaration 0x22dca40
    void reserve(uint32_t count);
    // XP2 declaration 0x22dca90
    void push_back(GameCore::Definition::HeroClass * value);
    // XP2 declaration 0x2296a50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator begin();
    // XP2 declaration 0x20e32c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator cbegin() const;
    // XP2 declaration 0x2296a60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::iterator end();
    // XP2 declaration 0x20e32d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::const_iterator cend() const;
    // XP2 declaration 0x265a730
    const GameCore::Definition::HeroClass * At(uint32_t index) const;
    // XP2 declaration 0x2296b10
    const GameCore::Definition::HeroClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x265b730
    const GameCore::Definition::HeroClass * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::HeroClass * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22dca80
    uint32_t size() const;
    // XP2 declaration 0x265a5c0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::HeroClass *, std::__1::allocator<GameCore::Definition::HeroClass *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::HeroClass *, std::__1::allocator<GameCore::Definition::HeroClass *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> {
private:
    /* template argument RefType = GameCore::Definition::Improvement */
    using iterator = std::__1::vector<GameCore::Definition::Improvement *, std::__1::allocator<GameCore::Definition::Improvement *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Improvement *, std::__1::allocator<GameCore::Definition::Improvement *> >::const_iterator;
public:
    // XP2 declaration 0x2246d60
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> &&);
    // XP2 declaration 0x2248d50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1d30
    void clear();
    // XP2 declaration 0x22dd870
    void reserve(uint32_t count);
    // XP2 declaration 0x22dd8b0
    void push_back(GameCore::Definition::Improvement * value);
    // XP2 declaration 0x2296c80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator begin();
    // XP2 declaration 0x1fe2600
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator cbegin() const;
    // XP2 declaration 0x2296c90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::iterator end();
    // XP2 declaration 0x1fe2610
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::const_iterator cend() const;
    // XP2 declaration 0x1fe5b30  stock catalog-lookup
    const GameCore::Definition::Improvement * At(uint32_t index) const;
    // XP2 declaration 0x2282010
    const GameCore::Definition::Improvement * AtRow(int32_t rowid) const;
    // XP2 declaration 0x1ffbea0  stock catalog-lookup
    const GameCore::Definition::Improvement * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29077c0  stock catalog-lookup
    const GameCore::Definition::Improvement * Find(const char * t) const;
    // XP2 declaration 0x28e13f0  stock catalog-lookup
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29ec8c0
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x1fe8290  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe2270  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Improvement *, std::__1::allocator<GameCore::Definition::Improvement *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Improvement *, std::__1::allocator<GameCore::Definition::Improvement *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> {
private:
    /* template argument RefType = GameCore::Definition::Improvement_MODE */
    using iterator = std::__1::vector<GameCore::Definition::Improvement_MODE *, std::__1::allocator<GameCore::Definition::Improvement_MODE *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Improvement_MODE *, std::__1::allocator<GameCore::Definition::Improvement_MODE *> >::const_iterator;
public:
    // XP2 declaration 0x2246da0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE> &&);
    // XP2 declaration 0x2248cd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1ef0
    void clear();
    // XP2 declaration 0x22de980
    void reserve(uint32_t count);
    // XP2 declaration 0x22de9d0
    void push_back(GameCore::Definition::Improvement_MODE * value);
    // XP2 declaration 0x231ca90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::const_iterator cbegin() const;
    // XP2 declaration 0x231caa0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_MODE>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Improvement_MODE * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Improvement_MODE * AtRow(int32_t) const;
    // XP2 declaration 0x264ca30  stock catalog-lookup
    const GameCore::Definition::Improvement_MODE * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Improvement_MODE * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22de9c0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Improvement_MODE *, std::__1::allocator<GameCore::Definition::Improvement_MODE *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Improvement_MODE *, std::__1::allocator<GameCore::Definition::Improvement_MODE *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> {
private:
    /* template argument RefType = GameCore::Definition::Improvement_Tourism */
    using iterator = std::__1::vector<GameCore::Definition::Improvement_Tourism *, std::__1::allocator<GameCore::Definition::Improvement_Tourism *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Improvement_Tourism *, std::__1::allocator<GameCore::Definition::Improvement_Tourism *> >::const_iterator;
public:
    // XP2 declaration 0x2246db0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> &&);
    // XP2 declaration 0x2248cb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1f60
    void clear();
    // XP2 declaration 0x22df1b0
    void reserve(uint32_t count);
    // XP2 declaration 0x22df200
    void push_back(GameCore::Definition::Improvement_Tourism * value);
    // XP2 declaration 0x2298ba0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::const_iterator cbegin() const;
    // XP2 declaration 0x2298bb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Improvement_Tourism * At(uint32_t) const;
    // XP2 declaration 0x22887d0
    const GameCore::Definition::Improvement_Tourism * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2883160  stock catalog-lookup
    const GameCore::Definition::Improvement_Tourism * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Improvement_Tourism * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22df1f0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Improvement_Tourism *, std::__1::allocator<GameCore::Definition::Improvement_Tourism *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Improvement_Tourism *, std::__1::allocator<GameCore::Definition::Improvement_Tourism *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Improvement_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Improvement_XP2 *, std::__1::allocator<GameCore::Definition::Improvement_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Improvement_XP2 *, std::__1::allocator<GameCore::Definition::Improvement_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246e20
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2> &&);
    // XP2 declaration 0x2248bd0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2270
    void clear();
    // XP2 declaration 0x22e0be0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e0c30
    void push_back(GameCore::Definition::Improvement_XP2 * value);
    // XP2 declaration 0x231cb90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator begin();
    // XP2 declaration 0x288c620
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231cba0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::iterator end();
    // XP2 declaration 0x288c630
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Improvement_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Improvement_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2a137e0  stock catalog-lookup
    const GameCore::Definition::Improvement_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Improvement_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e0c20
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Improvement_XP2 *, std::__1::allocator<GameCore::Definition::Improvement_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Improvement_XP2 *, std::__1::allocator<GameCore::Definition::Improvement_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> {
private:
    /* template argument RefType = GameCore::Definition::Improvement_YieldsOutsideTerritory */
    using iterator = std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory *, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory *, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory *> >::const_iterator;
public:
    // XP2 declaration 0x2246e40
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory> &&);
    // XP2 declaration 0x2248b90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2350
    void clear();
    // XP2 declaration 0x22e1710
    void reserve(uint32_t count);
    // XP2 declaration 0x22e1760
    void push_back(GameCore::Definition::Improvement_YieldsOutsideTerritory * value);
    // XP2 declaration 0x231cc00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator begin();
    // XP2 declaration 0x289c420
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator cbegin() const;
    // XP2 declaration 0x231cc10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::iterator end();
    // XP2 declaration 0x289c430
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_YieldsOutsideTerritory>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Improvement_YieldsOutsideTerritory * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Improvement_YieldsOutsideTerritory * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Improvement_YieldsOutsideTerritory * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Improvement_YieldsOutsideTerritory * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e1750
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory *, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Improvement_YieldsOutsideTerritory *, std::__1::allocator<GameCore::Definition::Improvement_YieldsOutsideTerritory *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> {
private:
    /* template argument RefType = GameCore::Definition::Leader */
    using iterator = std::__1::vector<GameCore::Definition::Leader *, std::__1::allocator<GameCore::Definition::Leader *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Leader *, std::__1::allocator<GameCore::Definition::Leader *> >::const_iterator;
public:
    // XP2 declaration 0x2246e60
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> &&);
    // XP2 declaration 0x2248b50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2430
    void clear();
    // XP2 declaration 0x22e2240
    void reserve(uint32_t count);
    // XP2 declaration 0x22e2280
    void push_back(GameCore::Definition::Leader * value);
    // XP2 declaration 0x2299050
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator begin();
    // XP2 declaration 0x2104000
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator cbegin() const;
    // XP2 declaration 0x2299060
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::iterator end();
    // XP2 declaration 0x2104010
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::const_iterator cend() const;
    // XP2 declaration 0x1fcc2f0  stock catalog-lookup
    const GameCore::Definition::Leader * At(uint32_t index) const;
    // XP2 declaration 0x2282d20
    const GameCore::Definition::Leader * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2425920  stock catalog-lookup
    const GameCore::Definition::Leader * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x28e8c00  stock catalog-lookup
    const GameCore::Definition::Leader * Find(const char * t) const;
    // XP2 declaration 0x2d70c30
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2d70b60
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x2115770  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2104390  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Leader *, std::__1::allocator<GameCore::Definition::Leader *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Leader *, std::__1::allocator<GameCore::Definition::Leader *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Leader_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Leader_XP2 *, std::__1::allocator<GameCore::Definition::Leader_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Leader_XP2 *, std::__1::allocator<GameCore::Definition::Leader_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246e70
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2> &&);
    // XP2 declaration 0x2248b30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a24a0
    void clear();
    // XP2 declaration 0x22e2a60
    void reserve(uint32_t count);
    // XP2 declaration 0x22e2ab0
    void push_back(GameCore::Definition::Leader_XP2 * value);
    // XP2 declaration 0x231ccd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231cce0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Leader_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Leader_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2b352c0  stock catalog-lookup
    const GameCore::Definition::Leader_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Leader_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e2aa0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Leader_XP2 *, std::__1::allocator<GameCore::Definition::Leader_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Leader_XP2 *, std::__1::allocator<GameCore::Definition::Leader_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> {
private:
    /* template argument RefType = GameCore::Definition::LoyaltyLevel */
    using iterator = std::__1::vector<GameCore::Definition::LoyaltyLevel *, std::__1::allocator<GameCore::Definition::LoyaltyLevel *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::LoyaltyLevel *, std::__1::allocator<GameCore::Definition::LoyaltyLevel *> >::const_iterator;
public:
    // XP2 declaration 0x2246e90
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel> &&);
    // XP2 declaration 0x2248af0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2580
    void clear();
    // XP2 declaration 0x22e3590
    void reserve(uint32_t count);
    // XP2 declaration 0x22e35e0
    void push_back(GameCore::Definition::LoyaltyLevel * value);
    // XP2 declaration 0x231cd60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator begin();
    // XP2 declaration 0x2878f20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator cbegin() const;
    // XP2 declaration 0x231cd70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::iterator end();
    // XP2 declaration 0x2878f30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>::const_iterator cend() const;
    // XP2 declaration 0x288c590  stock catalog-lookup
    const GameCore::Definition::LoyaltyLevel * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::LoyaltyLevel * AtRow(int32_t) const;
    // XP2 declaration 0x295d440
    const GameCore::Definition::LoyaltyLevel * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::LoyaltyLevel * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e35d0
    uint32_t size() const;
    // XP2 declaration 0x295d430
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::LoyaltyLevel *, std::__1::allocator<GameCore::Definition::LoyaltyLevel *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::LoyaltyLevel *, std::__1::allocator<GameCore::Definition::LoyaltyLevel *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> {
private:
    /* template argument RefType = GameCore::Definition::MapTemperature */
    using iterator = std::__1::vector<GameCore::Definition::MapTemperature *, std::__1::allocator<GameCore::Definition::MapTemperature *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::MapTemperature *, std::__1::allocator<GameCore::Definition::MapTemperature *> >::const_iterator;
public:
    // XP2 declaration 0x2246ee0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature> &&);
    // XP2 declaration 0x2248a50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a27b0
    void clear();
    // XP2 declaration 0x22e5420
    void reserve(uint32_t count);
    // XP2 declaration 0x22e5470
    void push_back(GameCore::Definition::MapTemperature * value);
    // XP2 declaration 0x231ce80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::const_iterator cbegin() const;
    // XP2 declaration 0x231ce90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MapTemperature>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::MapTemperature * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::MapTemperature * AtRow(int32_t) const;
    // XP2 declaration 0x2973e50
    const GameCore::Definition::MapTemperature * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::MapTemperature * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e5460
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::MapTemperature *, std::__1::allocator<GameCore::Definition::MapTemperature *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::MapTemperature *, std::__1::allocator<GameCore::Definition::MapTemperature *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Map_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Map_XP2 *, std::__1::allocator<GameCore::Definition::Map_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Map_XP2 *, std::__1::allocator<GameCore::Definition::Map_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2246ed0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2> &&);
    // XP2 declaration 0x2248a70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2740
    void clear();
    // XP2 declaration 0x22e4bf0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e4c40
    void push_back(GameCore::Definition::Map_XP2 * value);
    // XP2 declaration 0x231ce20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231ce30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Map_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Map_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2973db0  stock catalog-lookup
    const GameCore::Definition::Map_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Map_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e4c30
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Map_XP2 *, std::__1::allocator<GameCore::Definition::Map_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Map_XP2 *, std::__1::allocator<GameCore::Definition::Map_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> {
private:
    /* template argument RefType = GameCore::Definition::MinorCivBonus */
    using iterator = std::__1::vector<GameCore::Definition::MinorCivBonus *, std::__1::allocator<GameCore::Definition::MinorCivBonus *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::MinorCivBonus *, std::__1::allocator<GameCore::Definition::MinorCivBonus *> >::const_iterator;
public:
    // XP2 declaration 0x2246ef0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> &&);
    // XP2 declaration 0x2248a30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2820
    void clear();
    // XP2 declaration 0x22e5c50
    void reserve(uint32_t count);
    // XP2 declaration 0x22e5c90
    void push_back(GameCore::Definition::MinorCivBonus * value);
    // XP2 declaration 0x231cee0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator begin();
    // XP2 declaration 0x2604720
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator cbegin() const;
    // XP2 declaration 0x231cef0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::iterator end();
    // XP2 declaration 0x2604730
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::const_iterator cend() const;
    // XP2 declaration 0x20e95a0
    const GameCore::Definition::MinorCivBonus * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::MinorCivBonus * AtRow(int32_t) const;
    // XP2 declaration 0x20e95d0  stock catalog-lookup
    const GameCore::Definition::MinorCivBonus * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2b35330  stock catalog-lookup
    const GameCore::Definition::MinorCivBonus * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x20a2d10  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x20a2d00  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::MinorCivBonus *, std::__1::allocator<GameCore::Definition::MinorCivBonus *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::MinorCivBonus *, std::__1::allocator<GameCore::Definition::MinorCivBonus *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> {
private:
    /* template argument RefType = GameCore::Definition::Moment */
    using iterator = std::__1::vector<GameCore::Definition::Moment *, std::__1::allocator<GameCore::Definition::Moment *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Moment *, std::__1::allocator<GameCore::Definition::Moment *> >::const_iterator;
public:
    // XP2 declaration 0x2246f00
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> &&);
    // XP2 declaration 0x2248a10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2890
    void clear();
    // XP2 declaration 0x22e6460
    void reserve(uint32_t count);
    // XP2 declaration 0x22e64b0
    void push_back(GameCore::Definition::Moment * value);
    // XP2 declaration 0x2299d10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::const_iterator cbegin() const;
    // XP2 declaration 0x2299d20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::const_iterator cend() const;
    // XP2 declaration 0x295be70
    const GameCore::Definition::Moment * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Moment * AtRow(int32_t) const;
    // XP2 declaration 0x242fad0  stock catalog-lookup
    const GameCore::Definition::Moment * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Moment * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e64a0
    uint32_t size() const;
    // XP2 declaration 0x295be60
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Moment *, std::__1::allocator<GameCore::Definition::Moment *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Moment *, std::__1::allocator<GameCore::Definition::Moment *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> {
private:
    /* template argument RefType = GameCore::Definition::MomentDataType */
    using iterator = std::__1::vector<GameCore::Definition::MomentDataType *, std::__1::allocator<GameCore::Definition::MomentDataType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::MomentDataType *, std::__1::allocator<GameCore::Definition::MomentDataType *> >::const_iterator;
public:
    // XP2 declaration 0x2246f10
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType> &&);
    // XP2 declaration 0x22489f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2900
    void clear();
    // XP2 declaration 0x22e6c90
    void reserve(uint32_t count);
    // XP2 declaration 0x22e6ce0
    void push_back(GameCore::Definition::MomentDataType * value);
    // XP2 declaration 0x231cf80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::const_iterator cbegin() const;
    // XP2 declaration 0x231cf90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentDataType>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::MomentDataType * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::MomentDataType * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::MomentDataType * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::MomentDataType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e6cd0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::MomentDataType *, std::__1::allocator<GameCore::Definition::MomentDataType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::MomentDataType *, std::__1::allocator<GameCore::Definition::MomentDataType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> {
private:
    /* template argument RefType = GameCore::Definition::MomentIllustrationType */
    using iterator = std::__1::vector<GameCore::Definition::MomentIllustrationType *, std::__1::allocator<GameCore::Definition::MomentIllustrationType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::MomentIllustrationType *, std::__1::allocator<GameCore::Definition::MomentIllustrationType *> >::const_iterator;
public:
    // XP2 declaration 0x2246f30
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType> &&);
    // XP2 declaration 0x22489b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a29e0
    void clear();
    // XP2 declaration 0x22e77c0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e7810
    void push_back(GameCore::Definition::MomentIllustrationType * value);
    // XP2 declaration 0x231d010
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::const_iterator cbegin() const;
    // XP2 declaration 0x231d020
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::MomentIllustrationType * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::MomentIllustrationType * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::MomentIllustrationType * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::MomentIllustrationType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e7800
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::MomentIllustrationType *, std::__1::allocator<GameCore::Definition::MomentIllustrationType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::MomentIllustrationType *, std::__1::allocator<GameCore::Definition::MomentIllustrationType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> {
private:
    /* template argument RefType = GameCore::Definition::Month */
    using iterator = std::__1::vector<GameCore::Definition::Month *, std::__1::allocator<GameCore::Definition::Month *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Month *, std::__1::allocator<GameCore::Definition::Month *> >::const_iterator;
public:
    // XP2 declaration 0x2246f40
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month> &&);
    // XP2 declaration 0x2248990
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2a50
    void clear();
    // XP2 declaration 0x22e7ff0
    void reserve(uint32_t count);
    // XP2 declaration 0x22e8040
    void push_back(GameCore::Definition::Month * value);
    // XP2 declaration 0x231d070
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::const_iterator cbegin() const;
    // XP2 declaration 0x231d080
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::const_iterator cend() const;
    // XP2 declaration 0x2965180
    const GameCore::Definition::Month * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Month * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Month * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Month * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e8030  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2965160  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Month *, std::__1::allocator<GameCore::Definition::Month *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Month *, std::__1::allocator<GameCore::Definition::Month *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> {
private:
    /* template argument RefType = GameCore::Definition::NamedDesert */
    using iterator = std::__1::vector<GameCore::Definition::NamedDesert *, std::__1::allocator<GameCore::Definition::NamedDesert *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedDesert *, std::__1::allocator<GameCore::Definition::NamedDesert *> >::const_iterator;
public:
    // XP2 declaration 0x2246f70
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert> &&);
    // XP2 declaration 0x2248930
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2ba0
    void clear();
    // XP2 declaration 0x22e8e20
    void reserve(uint32_t count);
    // XP2 declaration 0x22e8e70
    void push_back(GameCore::Definition::NamedDesert * value);
    // XP2 declaration 0x2299f00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator begin();
    // XP2 declaration 0x2df2ae0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator cbegin() const;
    // XP2 declaration 0x2299f10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::iterator end();
    // XP2 declaration 0x2df2af0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>::const_iterator cend() const;
    // XP2 declaration 0x295d860
    const GameCore::Definition::NamedDesert * At(uint32_t index) const;
    // XP2 declaration 0x2299f90
    const GameCore::Definition::NamedDesert * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295d880  stock catalog-lookup
    const GameCore::Definition::NamedDesert * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedDesert * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e8e60
    uint32_t size() const;
    // XP2 declaration 0x295d850
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedDesert *, std::__1::allocator<GameCore::Definition::NamedDesert *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedDesert *, std::__1::allocator<GameCore::Definition::NamedDesert *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> {
private:
    /* template argument RefType = GameCore::Definition::NamedLake */
    using iterator = std::__1::vector<GameCore::Definition::NamedLake *, std::__1::allocator<GameCore::Definition::NamedLake *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedLake *, std::__1::allocator<GameCore::Definition::NamedLake *> >::const_iterator;
public:
    // XP2 declaration 0x2246f90
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake> &&);
    // XP2 declaration 0x22488f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2c80
    void clear();
    // XP2 declaration 0x22e9950
    void reserve(uint32_t count);
    // XP2 declaration 0x22e99a0
    void push_back(GameCore::Definition::NamedLake * value);
    // XP2 declaration 0x229a010
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator begin();
    // XP2 declaration 0x2df2d50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator cbegin() const;
    // XP2 declaration 0x229a020
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::iterator end();
    // XP2 declaration 0x2df2d60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedLake>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::NamedLake * At(uint32_t) const;
    // XP2 declaration 0x229a0a0
    const GameCore::Definition::NamedLake * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2df2890  stock catalog-lookup
    const GameCore::Definition::NamedLake * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedLake * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22e9990
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedLake *, std::__1::allocator<GameCore::Definition::NamedLake *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedLake *, std::__1::allocator<GameCore::Definition::NamedLake *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> {
private:
    /* template argument RefType = GameCore::Definition::NamedMountain */
    using iterator = std::__1::vector<GameCore::Definition::NamedMountain *, std::__1::allocator<GameCore::Definition::NamedMountain *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedMountain *, std::__1::allocator<GameCore::Definition::NamedMountain *> >::const_iterator;
public:
    // XP2 declaration 0x2246fb0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain> &&);
    // XP2 declaration 0x22488b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2d60
    void clear();
    // XP2 declaration 0x22ea480
    void reserve(uint32_t count);
    // XP2 declaration 0x22ea4d0
    void push_back(GameCore::Definition::NamedMountain * value);
    // XP2 declaration 0x229a120
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator begin();
    // XP2 declaration 0x2df2c10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator cbegin() const;
    // XP2 declaration 0x229a130
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::iterator end();
    // XP2 declaration 0x2df2c20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedMountain>::const_iterator cend() const;
    // XP2 declaration 0x295da80
    const GameCore::Definition::NamedMountain * At(uint32_t index) const;
    // XP2 declaration 0x229a1b0
    const GameCore::Definition::NamedMountain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295daa0  stock catalog-lookup
    const GameCore::Definition::NamedMountain * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedMountain * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ea4c0
    uint32_t size() const;
    // XP2 declaration 0x295da70
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedMountain *, std::__1::allocator<GameCore::Definition::NamedMountain *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedMountain *, std::__1::allocator<GameCore::Definition::NamedMountain *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> {
private:
    /* template argument RefType = GameCore::Definition::NamedOcean */
    using iterator = std::__1::vector<GameCore::Definition::NamedOcean *, std::__1::allocator<GameCore::Definition::NamedOcean *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedOcean *, std::__1::allocator<GameCore::Definition::NamedOcean *> >::const_iterator;
public:
    // XP2 declaration 0x2246fd0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean> &&);
    // XP2 declaration 0x2248870
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2e40
    void clear();
    // XP2 declaration 0x22eafb0
    void reserve(uint32_t count);
    // XP2 declaration 0x22eb000
    void push_back(GameCore::Definition::NamedOcean * value);
    // XP2 declaration 0x229a230
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator begin();
    // XP2 declaration 0x2df2e90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator cbegin() const;
    // XP2 declaration 0x229a240
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::iterator end();
    // XP2 declaration 0x2df2ea0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedOcean>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::NamedOcean * At(uint32_t) const;
    // XP2 declaration 0x229a2c0
    const GameCore::Definition::NamedOcean * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2df29c0  stock catalog-lookup
    const GameCore::Definition::NamedOcean * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedOcean * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22eaff0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedOcean *, std::__1::allocator<GameCore::Definition::NamedOcean *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedOcean *, std::__1::allocator<GameCore::Definition::NamedOcean *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> {
private:
    /* template argument RefType = GameCore::Definition::NamedRiver */
    using iterator = std::__1::vector<GameCore::Definition::NamedRiver *, std::__1::allocator<GameCore::Definition::NamedRiver *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedRiver *, std::__1::allocator<GameCore::Definition::NamedRiver *> >::const_iterator;
public:
    // XP2 declaration 0x2246ff0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver> &&);
    // XP2 declaration 0x2248830
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a2f20
    void clear();
    // XP2 declaration 0x22ebae0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ebb30
    void push_back(GameCore::Definition::NamedRiver * value);
    // XP2 declaration 0x229a340
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator begin();
    // XP2 declaration 0x2dea2d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator cbegin() const;
    // XP2 declaration 0x229a350
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::iterator end();
    // XP2 declaration 0x2dea2e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::const_iterator cend() const;
    // XP2 declaration 0x295dca0
    const GameCore::Definition::NamedRiver * At(uint32_t index) const;
    // XP2 declaration 0x229a3d0
    const GameCore::Definition::NamedRiver * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295dcc0  stock catalog-lookup
    const GameCore::Definition::NamedRiver * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedRiver * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ebb20  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295dc90  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedRiver *, std::__1::allocator<GameCore::Definition::NamedRiver *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedRiver *, std::__1::allocator<GameCore::Definition::NamedRiver *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> {
private:
    /* template argument RefType = GameCore::Definition::NamedSea */
    using iterator = std::__1::vector<GameCore::Definition::NamedSea *, std::__1::allocator<GameCore::Definition::NamedSea *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedSea *, std::__1::allocator<GameCore::Definition::NamedSea *> >::const_iterator;
public:
    // XP2 declaration 0x2247010
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea> &&);
    // XP2 declaration 0x22487f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3000
    void clear();
    // XP2 declaration 0x22ec610
    void reserve(uint32_t count);
    // XP2 declaration 0x22ec660
    void push_back(GameCore::Definition::NamedSea * value);
    // XP2 declaration 0x229a450
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator begin();
    // XP2 declaration 0x2df2fd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator cbegin() const;
    // XP2 declaration 0x229a460
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::iterator end();
    // XP2 declaration 0x2df2fe0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::NamedSea * At(uint32_t) const;
    // XP2 declaration 0x229a4e0
    const GameCore::Definition::NamedSea * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2df2930  stock catalog-lookup
    const GameCore::Definition::NamedSea * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedSea * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ec650
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedSea *, std::__1::allocator<GameCore::Definition::NamedSea *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedSea *, std::__1::allocator<GameCore::Definition::NamedSea *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> {
private:
    /* template argument RefType = GameCore::Definition::NamedVolcano */
    using iterator = std::__1::vector<GameCore::Definition::NamedVolcano *, std::__1::allocator<GameCore::Definition::NamedVolcano *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NamedVolcano *, std::__1::allocator<GameCore::Definition::NamedVolcano *> >::const_iterator;
public:
    // XP2 declaration 0x2247030
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano> &&);
    // XP2 declaration 0x22487b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a30e0
    void clear();
    // XP2 declaration 0x22ed140
    void reserve(uint32_t count);
    // XP2 declaration 0x22ed190
    void push_back(GameCore::Definition::NamedVolcano * value);
    // XP2 declaration 0x229a560
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator begin();
    // XP2 declaration 0x2dd96c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator cbegin() const;
    // XP2 declaration 0x229a570
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::iterator end();
    // XP2 declaration 0x2dd96d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::const_iterator cend() const;
    // XP2 declaration 0x295dec0
    const GameCore::Definition::NamedVolcano * At(uint32_t index) const;
    // XP2 declaration 0x229a5f0
    const GameCore::Definition::NamedVolcano * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2907590  stock catalog-lookup
    const GameCore::Definition::NamedVolcano * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NamedVolcano * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ed180  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295deb0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NamedVolcano *, std::__1::allocator<GameCore::Definition::NamedVolcano *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NamedVolcano *, std::__1::allocator<GameCore::Definition::NamedVolcano *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> {
private:
    /* template argument RefType = GameCore::Definition::NodeDefinition */
    using iterator = std::__1::vector<GameCore::Definition::NodeDefinition *, std::__1::allocator<GameCore::Definition::NodeDefinition *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::NodeDefinition *, std::__1::allocator<GameCore::Definition::NodeDefinition *> >::const_iterator;
public:
    // XP2 declaration 0x2247050
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &&);
    // XP2 declaration 0x2248770
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a31c0
    void clear();
    // XP2 declaration 0x22edc70
    void reserve(uint32_t count);
    // XP2 declaration 0x22edcc0
    void push_back(GameCore::Definition::NodeDefinition * value);
    // XP2 declaration 0x231d320
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::const_iterator cbegin() const;
    // XP2 declaration 0x231d330
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::const_iterator cend() const;
    // XP2 declaration 0x26b85e0
    const GameCore::Definition::NodeDefinition * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::NodeDefinition * AtRow(int32_t) const;
    // XP2 declaration 0x26eee90
    const GameCore::Definition::NodeDefinition * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::NodeDefinition * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22edcb0
    uint32_t size() const;
    // XP2 declaration 0x26c19b0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::NodeDefinition *, std::__1::allocator<GameCore::Definition::NodeDefinition *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::NodeDefinition *, std::__1::allocator<GameCore::Definition::NodeDefinition *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> {
private:
    /* template argument RefType = GameCore::Definition::Notification */
    using iterator = std::__1::vector<GameCore::Definition::Notification *, std::__1::allocator<GameCore::Definition::Notification *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Notification *, std::__1::allocator<GameCore::Definition::Notification *> >::const_iterator;
public:
    // XP2 declaration 0x2247060
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> &&);
    // XP2 declaration 0x2248750
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3230
    void clear();
    // XP2 declaration 0x22ee4a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ee4f0
    void push_back(GameCore::Definition::Notification * value);
    // XP2 declaration 0x231d380
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator begin();
    // XP2 declaration 0x2d2fab0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator cbegin() const;
    // XP2 declaration 0x231d390
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::iterator end();
    // XP2 declaration 0x2d2fac0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::const_iterator cend() const;
    // XP2 declaration 0x2c85120
    const GameCore::Definition::Notification * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Notification * AtRow(int32_t) const;
    // XP2 declaration 0x2c85140  stock catalog-lookup
    const GameCore::Definition::Notification * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Notification * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ee4e0
    uint32_t size() const;
    // XP2 declaration 0x2c82d50
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Notification *, std::__1::allocator<GameCore::Definition::Notification *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Notification *, std::__1::allocator<GameCore::Definition::Notification *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> {
private:
    /* template argument RefType = GameCore::Definition::PlotEvalCondition */
    using iterator = std::__1::vector<GameCore::Definition::PlotEvalCondition *, std::__1::allocator<GameCore::Definition::PlotEvalCondition *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::PlotEvalCondition *, std::__1::allocator<GameCore::Definition::PlotEvalCondition *> >::const_iterator;
public:
    // XP2 declaration 0x2247080
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition> &&);
    // XP2 declaration 0x2248710
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3310
    void clear();
    // XP2 declaration 0x22eefd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ef010
    void push_back(GameCore::Definition::PlotEvalCondition * value);
    // XP2 declaration 0x231d3f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::const_iterator cbegin() const;
    // XP2 declaration 0x231d400
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::const_iterator cend() const;
    // XP2 declaration 0x2126ab0
    const GameCore::Definition::PlotEvalCondition * At(uint32_t index) const;
    // XP2 declaration 0x2112fb0
    const GameCore::Definition::PlotEvalCondition * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295c290
    const GameCore::Definition::PlotEvalCondition * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::PlotEvalCondition * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2112fa0
    uint32_t size() const;
    // XP2 declaration 0x2112f90
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::PlotEvalCondition *, std::__1::allocator<GameCore::Definition::PlotEvalCondition *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::PlotEvalCondition *, std::__1::allocator<GameCore::Definition::PlotEvalCondition *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> {
private:
    /* template argument RefType = GameCore::Definition::Policy */
    using iterator = std::__1::vector<GameCore::Definition::Policy *, std::__1::allocator<GameCore::Definition::Policy *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Policy *, std::__1::allocator<GameCore::Definition::Policy *> >::const_iterator;
public:
    // XP2 declaration 0x2247090
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> &&);
    // XP2 declaration 0x22486f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3380
    void clear();
    // XP2 declaration 0x22ef7f0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ef830
    void push_back(GameCore::Definition::Policy * value);
    // XP2 declaration 0x229a730
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator begin();
    // XP2 declaration 0x203b120
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator cbegin() const;
    // XP2 declaration 0x229a740
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::iterator end();
    // XP2 declaration 0x203b130
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::const_iterator cend() const;
    // XP2 declaration 0x20367e0  stock catalog-lookup
    const GameCore::Definition::Policy * At(uint32_t index) const;
    // XP2 declaration 0x210c780
    const GameCore::Definition::Policy * AtRow(int32_t rowid) const;
    // XP2 declaration 0x203c1c0  stock catalog-lookup
    const GameCore::Definition::Policy * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Policy * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2052610  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x203a870  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Policy *, std::__1::allocator<GameCore::Definition::Policy *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Policy *, std::__1::allocator<GameCore::Definition::Policy *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> {
private:
    /* template argument RefType = GameCore::Definition::Religion */
    using iterator = std::__1::vector<GameCore::Definition::Religion *, std::__1::allocator<GameCore::Definition::Religion *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Religion *, std::__1::allocator<GameCore::Definition::Religion *> >::const_iterator;
public:
    // XP2 declaration 0x22472e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> &&);
    // XP2 declaration 0x2248250
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a43b0
    void clear();
    // XP2 declaration 0x22fb960
    void reserve(uint32_t count);
    // XP2 declaration 0x22fb9a0
    void push_back(GameCore::Definition::Religion * value);
    // XP2 declaration 0x231dc70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator begin();
    // XP2 declaration 0x217a4c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator cbegin() const;
    // XP2 declaration 0x231dc80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::iterator end();
    // XP2 declaration 0x217a4d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::const_iterator cend() const;
    // XP2 declaration 0x217a720  stock catalog-lookup
    const GameCore::Definition::Religion * At(uint32_t index) const;
    // XP2 declaration 0x2289e10
    const GameCore::Definition::Religion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x217a750  stock catalog-lookup
    const GameCore::Definition::Religion * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Religion * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x217a7c0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x217a710  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Religion *, std::__1::allocator<GameCore::Definition::Religion *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Religion *, std::__1::allocator<GameCore::Definition::Religion *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> {
private:
    /* template argument RefType = GameCore::Definition::Defeat */
    using iterator = std::__1::vector<GameCore::Definition::Defeat *, std::__1::allocator<GameCore::Definition::Defeat *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Defeat *, std::__1::allocator<GameCore::Definition::Defeat *> >::const_iterator;
public:
    // XP2 declaration 0x22467e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &&);
    // XP2 declaration 0x2249850
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f6b0
    void clear();
    // XP2 declaration 0x22bbac0
    void reserve(uint32_t count);
    // XP2 declaration 0x22bbb10
    void push_back(GameCore::Definition::Defeat * value);
    // XP2 declaration 0x231b640
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator begin();
    // XP2 declaration 0x2a349c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator cbegin() const;
    // XP2 declaration 0x231b650
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator end();
    // XP2 declaration 0x2a349d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Defeat * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Defeat * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22bbb00  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295c6b0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Defeat *, std::__1::allocator<GameCore::Definition::Defeat *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Defeat *, std::__1::allocator<GameCore::Definition::Defeat *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold
