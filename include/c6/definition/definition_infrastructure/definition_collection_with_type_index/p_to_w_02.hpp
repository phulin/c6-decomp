#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> {
private:
    /* template argument RefType = GameCore::Definition::Policy_XP1 */
    using iterator = std::__1::vector<GameCore::Definition::Policy_XP1 *, std::__1::allocator<GameCore::Definition::Policy_XP1 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Policy_XP1 *, std::__1::allocator<GameCore::Definition::Policy_XP1 *> >::const_iterator;
public:
    // XP2 declaration 0x22470b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1> &&);
    // XP2 declaration 0x22486b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3460
    void clear();
    // XP2 declaration 0x22f0300
    void reserve(uint32_t count);
    // XP2 declaration 0x22f0350
    void push_back(GameCore::Definition::Policy_XP1 * value);
    // XP2 declaration 0x229ab60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::const_iterator cbegin() const;
    // XP2 declaration 0x229ab70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Policy_XP1 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Policy_XP1 * AtRow(int32_t) const;
    // XP2 declaration 0x2036820  stock catalog-lookup
    const GameCore::Definition::Policy_XP1 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Policy_XP1 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f0340
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Policy_XP1 *, std::__1::allocator<GameCore::Definition::Policy_XP1 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Policy_XP1 *, std::__1::allocator<GameCore::Definition::Policy_XP1 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> {
private:
    /* template argument RefType = GameCore::Definition::Project_MODE */
    using iterator = std::__1::vector<GameCore::Definition::Project_MODE *, std::__1::allocator<GameCore::Definition::Project_MODE *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Project_MODE *, std::__1::allocator<GameCore::Definition::Project_MODE *> >::const_iterator;
public:
    // XP2 declaration 0x2247110
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE> &&);
    // XP2 declaration 0x22485f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3700
    void clear();
    // XP2 declaration 0x22f1f30
    void reserve(uint32_t count);
    // XP2 declaration 0x22f1f80
    void push_back(GameCore::Definition::Project_MODE * value);
    // XP2 declaration 0x231d5b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::const_iterator cbegin() const;
    // XP2 declaration 0x231d5c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Project_MODE * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Project_MODE * AtRow(int32_t) const;
    // XP2 declaration 0x285fdc0  stock catalog-lookup
    const GameCore::Definition::Project_MODE * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Project_MODE * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f1f70
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Project_MODE *, std::__1::allocator<GameCore::Definition::Project_MODE *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Project_MODE *, std::__1::allocator<GameCore::Definition::Project_MODE *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> {
private:
    /* template argument RefType = GameCore::Definition::Project_XP1 */
    using iterator = std::__1::vector<GameCore::Definition::Project_XP1 *, std::__1::allocator<GameCore::Definition::Project_XP1 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Project_XP1 *, std::__1::allocator<GameCore::Definition::Project_XP1 *> >::const_iterator;
public:
    // XP2 declaration 0x2247130
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1> &&);
    // XP2 declaration 0x22485b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a37e0
    void clear();
    // XP2 declaration 0x22f2a60
    void reserve(uint32_t count);
    // XP2 declaration 0x22f2ab0
    void push_back(GameCore::Definition::Project_XP1 * value);
    // XP2 declaration 0x231d620
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::const_iterator cbegin() const;
    // XP2 declaration 0x231d630
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Project_XP1 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Project_XP1 * AtRow(int32_t) const;
    // XP2 declaration 0x21d6110  stock catalog-lookup
    const GameCore::Definition::Project_XP1 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Project_XP1 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f2aa0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Project_XP1 *, std::__1::allocator<GameCore::Definition::Project_XP1 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Project_XP1 *, std::__1::allocator<GameCore::Definition::Project_XP1 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Project_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Project_XP2 *, std::__1::allocator<GameCore::Definition::Project_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Project_XP2 *, std::__1::allocator<GameCore::Definition::Project_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2247140
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> &&);
    // XP2 declaration 0x2248590
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3850
    void clear();
    // XP2 declaration 0x22f3280
    void reserve(uint32_t count);
    // XP2 declaration 0x22f32d0
    void push_back(GameCore::Definition::Project_XP2 * value);
    // XP2 declaration 0x229ba00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x229ba10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Project_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Project_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x1fe27d0  stock catalog-lookup
    const GameCore::Definition::Project_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Project_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f32c0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Project_XP2 *, std::__1::allocator<GameCore::Definition::Project_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Project_XP2 *, std::__1::allocator<GameCore::Definition::Project_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> {
private:
    /* template argument RefType = GameCore::Definition::ProposalBlocker */
    using iterator = std::__1::vector<GameCore::Definition::ProposalBlocker *, std::__1::allocator<GameCore::Definition::ProposalBlocker *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::ProposalBlocker *, std::__1::allocator<GameCore::Definition::ProposalBlocker *> >::const_iterator;
public:
    // XP2 declaration 0x2247170
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker> &&);
    // XP2 declaration 0x2248530
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a39a0
    void clear();
    // XP2 declaration 0x22f40a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f40f0
    void push_back(GameCore::Definition::ProposalBlocker * value);
    // XP2 declaration 0x231d6e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::const_iterator cbegin() const;
    // XP2 declaration 0x231d6f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::ProposalBlocker * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::ProposalBlocker * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::ProposalBlocker * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::ProposalBlocker * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f40e0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::ProposalBlocker *, std::__1::allocator<GameCore::Definition::ProposalBlocker *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::ProposalBlocker *, std::__1::allocator<GameCore::Definition::ProposalBlocker *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> {
private:
    /* template argument RefType = GameCore::Definition::ProposalType */
    using iterator = std::__1::vector<GameCore::Definition::ProposalType *, std::__1::allocator<GameCore::Definition::ProposalType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::ProposalType *, std::__1::allocator<GameCore::Definition::ProposalType *> >::const_iterator;
public:
    // XP2 declaration 0x2247180
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType> &&);
    // XP2 declaration 0x2248510
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3a10
    void clear();
    // XP2 declaration 0x22f48d0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f4920
    void push_back(GameCore::Definition::ProposalType * value);
    // XP2 declaration 0x231d740
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator begin();
    // XP2 declaration 0x27ba840
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator cbegin() const;
    // XP2 declaration 0x231d750
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator end();
    // XP2 declaration 0x27ba850
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::ProposalType * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::ProposalType * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::ProposalType * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::ProposalType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f4910
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::ProposalType *, std::__1::allocator<GameCore::Definition::ProposalType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::ProposalType *, std::__1::allocator<GameCore::Definition::ProposalType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> {
private:
    /* template argument RefType = GameCore::Definition::PseudoYield */
    using iterator = std::__1::vector<GameCore::Definition::PseudoYield *, std::__1::allocator<GameCore::Definition::PseudoYield *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::PseudoYield *, std::__1::allocator<GameCore::Definition::PseudoYield *> >::const_iterator;
public:
    // XP2 declaration 0x2247190
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> &&);
    // XP2 declaration 0x22484f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3a80
    void clear();
    // XP2 declaration 0x22f5100
    void reserve(uint32_t count);
    // XP2 declaration 0x22f5140
    void push_back(GameCore::Definition::PseudoYield * value);
    // XP2 declaration 0x231d7c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator begin();
    // XP2 declaration 0x203c770
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator cbegin() const;
    // XP2 declaration 0x231d7d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator end();
    // XP2 declaration 0x203c780
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator cend() const;
    // XP2 declaration 0x1ff84f0
    const GameCore::Definition::PseudoYield * At(uint32_t index) const;
    // XP2 declaration 0x210f040
    const GameCore::Definition::PseudoYield * AtRow(int32_t rowid) const;
    // XP2 declaration 0x1ff8220
    const GameCore::Definition::PseudoYield * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::PseudoYield * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x1ff81e0
    uint32_t size() const;
    // XP2 declaration 0x1ff81d0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::PseudoYield *, std::__1::allocator<GameCore::Definition::PseudoYield *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::PseudoYield *, std::__1::allocator<GameCore::Definition::PseudoYield *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> {
private:
    /* template argument RefType = GameCore::Definition::RandomAgenda */
    using iterator = std::__1::vector<GameCore::Definition::RandomAgenda *, std::__1::allocator<GameCore::Definition::RandomAgenda *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::RandomAgenda *, std::__1::allocator<GameCore::Definition::RandomAgenda *> >::const_iterator;
public:
    // XP2 declaration 0x22471b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> &&);
    // XP2 declaration 0x22484b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3b60
    void clear();
    // XP2 declaration 0x22f6140
    void reserve(uint32_t count);
    // XP2 declaration 0x22f6190
    void push_back(GameCore::Definition::RandomAgenda * value);
    // XP2 declaration 0x229beb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::const_iterator cbegin() const;
    // XP2 declaration 0x229bec0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::const_iterator cend() const;
    // XP2 declaration 0x29fbcf0  stock catalog-lookup
    const GameCore::Definition::RandomAgenda * At(uint32_t index) const;
    // XP2 declaration 0x22825c0
    const GameCore::Definition::RandomAgenda * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::RandomAgenda * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgenda * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f6180  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x29fbad0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::RandomAgenda *, std::__1::allocator<GameCore::Definition::RandomAgenda *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::RandomAgenda *, std::__1::allocator<GameCore::Definition::RandomAgenda *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> {
private:
    /* template argument RefType = GameCore::Definition::RandomAgendaForCivic */
    using iterator = std::__1::vector<GameCore::Definition::RandomAgendaForCivic *, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::RandomAgendaForCivic *, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic *> >::const_iterator;
public:
    // XP2 declaration 0x22471f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic> &&);
    // XP2 declaration 0x2248430
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3d20
    void clear();
    // XP2 declaration 0x22f77a0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f77f0
    void push_back(GameCore::Definition::RandomAgendaForCivic * value);
    // XP2 declaration 0x229c220
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator begin();
    // XP2 declaration 0x2b02740
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator cbegin() const;
    // XP2 declaration 0x229c230
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator end();
    // XP2 declaration 0x2b02750
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::RandomAgendaForCivic * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgendaForCivic * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgendaForCivic * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgendaForCivic * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f77e0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::RandomAgendaForCivic *, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::RandomAgendaForCivic *, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> {
private:
    /* template argument RefType = GameCore::Definition::RandomAgendaInEra */
    using iterator = std::__1::vector<GameCore::Definition::RandomAgendaInEra *, std::__1::allocator<GameCore::Definition::RandomAgendaInEra *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::RandomAgendaInEra *, std::__1::allocator<GameCore::Definition::RandomAgendaInEra *> >::const_iterator;
public:
    // XP2 declaration 0x2247200
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra> &&);
    // XP2 declaration 0x2248410
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3d90
    void clear();
    // XP2 declaration 0x22f7fd0
    void reserve(uint32_t count);
    // XP2 declaration 0x22f8020
    void push_back(GameCore::Definition::RandomAgendaInEra * value);
    // XP2 declaration 0x229c680
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator begin();
    // XP2 declaration 0x29fb9f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator cbegin() const;
    // XP2 declaration 0x229c690
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator end();
    // XP2 declaration 0x29fba00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::RandomAgendaInEra * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgendaInEra * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgendaInEra * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgendaInEra * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f8010
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::RandomAgendaInEra *, std::__1::allocator<GameCore::Definition::RandomAgendaInEra *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::RandomAgendaInEra *, std::__1::allocator<GameCore::Definition::RandomAgendaInEra *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> {
private:
    /* template argument RefType = GameCore::Definition::RandomAgenda_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::RandomAgenda_XP2 *, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::RandomAgenda_XP2 *, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x22471c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> &&);
    // XP2 declaration 0x2248490
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3bd0
    void clear();
    // XP2 declaration 0x22f6970
    void reserve(uint32_t count);
    // XP2 declaration 0x22f69c0
    void push_back(GameCore::Definition::RandomAgenda_XP2 * value);
    // XP2 declaration 0x229c740
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x229c750
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::RandomAgenda_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::RandomAgenda_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x29fbb70  stock catalog-lookup
    const GameCore::Definition::RandomAgenda_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::RandomAgenda_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f69b0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::RandomAgenda_XP2 *, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::RandomAgenda_XP2 *, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> {
private:
    /* template argument RefType = GameCore::Definition::RandomEvent */
    using iterator = std::__1::vector<GameCore::Definition::RandomEvent *, std::__1::allocator<GameCore::Definition::RandomEvent *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::RandomEvent *, std::__1::allocator<GameCore::Definition::RandomEvent *> >::const_iterator;
public:
    // XP2 declaration 0x2247210
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> &&);
    // XP2 declaration 0x22483f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3e00
    void clear();
    // XP2 declaration 0x22f8800
    void reserve(uint32_t count);
    // XP2 declaration 0x22f8850
    void push_back(GameCore::Definition::RandomEvent * value);
    // XP2 declaration 0x229c7d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator begin();
    // XP2 declaration 0x2602630
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator cbegin() const;
    // XP2 declaration 0x229c7e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator end();
    // XP2 declaration 0x2602640
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator cend() const;
    // XP2 declaration 0x295d820  stock catalog-lookup
    const GameCore::Definition::RandomEvent * At(uint32_t index) const;
    // XP2 declaration 0x229d9d0
    const GameCore::Definition::RandomEvent * AtRow(int32_t rowid) const;
    // XP2 declaration 0x29077e0  stock catalog-lookup
    const GameCore::Definition::RandomEvent * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::RandomEvent * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f8840  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295d810  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::RandomEvent *, std::__1::allocator<GameCore::Definition::RandomEvent *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::RandomEvent *, std::__1::allocator<GameCore::Definition::RandomEvent *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> {
private:
    /* template argument RefType = GameCore::Definition::RealismSetting */
    using iterator = std::__1::vector<GameCore::Definition::RealismSetting *, std::__1::allocator<GameCore::Definition::RealismSetting *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::RealismSetting *, std::__1::allocator<GameCore::Definition::RealismSetting *> >::const_iterator;
public:
    // XP2 declaration 0x22472d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> &&);
    // XP2 declaration 0x2248270
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4340
    void clear();
    // XP2 declaration 0x22fb130
    void reserve(uint32_t count);
    // XP2 declaration 0x22fb180
    void push_back(GameCore::Definition::RealismSetting * value);
    // XP2 declaration 0x231dc10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator begin();
    // XP2 declaration 0x25f2b60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator cbegin() const;
    // XP2 declaration 0x231dc20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator end();
    // XP2 declaration 0x25f2b70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator cend() const;
    // XP2 declaration 0x295df00  stock catalog-lookup
    const GameCore::Definition::RealismSetting * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::RealismSetting * AtRow(int32_t) const;
    // XP2 declaration 0x295df20  stock catalog-lookup
    const GameCore::Definition::RealismSetting * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::RealismSetting * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22fb170
    uint32_t size() const;
    // XP2 declaration 0x295def0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::RealismSetting *, std::__1::allocator<GameCore::Definition::RealismSetting *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::RealismSetting *, std::__1::allocator<GameCore::Definition::RealismSetting *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> {
private:
    /* template argument RefType = GameCore::Definition::ResourceCorporation */
    using iterator = std::__1::vector<GameCore::Definition::ResourceCorporation *, std::__1::allocator<GameCore::Definition::ResourceCorporation *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::ResourceCorporation *, std::__1::allocator<GameCore::Definition::ResourceCorporation *> >::const_iterator;
public:
    // XP2 declaration 0x22473b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation> &&);
    // XP2 declaration 0x22480b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4960
    void clear();
    // XP2 declaration 0x22ff9e0
    void reserve(uint32_t count);
    // XP2 declaration 0x22ffa30
    void push_back(GameCore::Definition::ResourceCorporation * value);
    // XP2 declaration 0x231dfc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::const_iterator cbegin() const;
    // XP2 declaration 0x231dfd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::ResourceCorporation * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::ResourceCorporation * AtRow(int32_t) const;
    // XP2 declaration 0x2d987d0
    const GameCore::Definition::ResourceCorporation * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::ResourceCorporation * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22ffa20
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::ResourceCorporation *, std::__1::allocator<GameCore::Definition::ResourceCorporation *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::ResourceCorporation *, std::__1::allocator<GameCore::Definition::ResourceCorporation *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> {
private:
    /* template argument RefType = GameCore::Definition::ResourceIndustry */
    using iterator = std::__1::vector<GameCore::Definition::ResourceIndustry *, std::__1::allocator<GameCore::Definition::ResourceIndustry *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::ResourceIndustry *, std::__1::allocator<GameCore::Definition::ResourceIndustry *> >::const_iterator;
public:
    // XP2 declaration 0x22473c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry> &&);
    // XP2 declaration 0x2248090
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a49d0
    void clear();
    // XP2 declaration 0x2300210
    void reserve(uint32_t count);
    // XP2 declaration 0x2300260
    void push_back(GameCore::Definition::ResourceIndustry * value);
    // XP2 declaration 0x231e020
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::const_iterator cbegin() const;
    // XP2 declaration 0x231e030
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::ResourceIndustry * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::ResourceIndustry * AtRow(int32_t) const;
    // XP2 declaration 0x2d98730  stock catalog-lookup
    const GameCore::Definition::ResourceIndustry * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::ResourceIndustry * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2300250
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::ResourceIndustry *, std::__1::allocator<GameCore::Definition::ResourceIndustry *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::ResourceIndustry *, std::__1::allocator<GameCore::Definition::ResourceIndustry *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> {
private:
    /* template argument RefType = GameCore::Definition::Resource_Condition */
    using iterator = std::__1::vector<GameCore::Definition::Resource_Condition *, std::__1::allocator<GameCore::Definition::Resource_Condition *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Resource_Condition *, std::__1::allocator<GameCore::Definition::Resource_Condition *> >::const_iterator;
public:
    // XP2 declaration 0x2247320
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition> &&);
    // XP2 declaration 0x22481d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4570
    void clear();
    // XP2 declaration 0x22fd490
    void reserve(uint32_t count);
    // XP2 declaration 0x22fd4e0
    void push_back(GameCore::Definition::Resource_Condition * value);
    // XP2 declaration 0x231ddb0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator begin();
    // XP2 declaration 0x2b74820
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator cbegin() const;
    // XP2 declaration 0x231ddc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator end();
    // XP2 declaration 0x2b74830
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Resource_Condition * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Resource_Condition * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Resource_Condition * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Resource_Condition * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22fd4d0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Resource_Condition *, std::__1::allocator<GameCore::Definition::Resource_Condition *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Resource_Condition *, std::__1::allocator<GameCore::Definition::Resource_Condition *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> {
private:
    /* template argument RefType = GameCore::Definition::Resource_Consumption */
    using iterator = std::__1::vector<GameCore::Definition::Resource_Consumption *, std::__1::allocator<GameCore::Definition::Resource_Consumption *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Resource_Consumption *, std::__1::allocator<GameCore::Definition::Resource_Consumption *> >::const_iterator;
public:
    // XP2 declaration 0x2247330
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption> &&);
    // XP2 declaration 0x22481b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a45e0
    void clear();
    // XP2 declaration 0x22fdcc0
    void reserve(uint32_t count);
    // XP2 declaration 0x22fdd10
    void push_back(GameCore::Definition::Resource_Consumption * value);
    // XP2 declaration 0x231de10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator begin();
    // XP2 declaration 0x20ded20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator cbegin() const;
    // XP2 declaration 0x231de20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator end();
    // XP2 declaration 0x20ded30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Resource_Consumption * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Resource_Consumption * AtRow(int32_t) const;
    // XP2 declaration 0x20e0220  stock catalog-lookup
    const GameCore::Definition::Resource_Consumption * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Resource_Consumption * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22fdd00
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Resource_Consumption *, std::__1::allocator<GameCore::Definition::Resource_Consumption *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Resource_Consumption *, std::__1::allocator<GameCore::Definition::Resource_Consumption *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> {
private:
    /* template argument RefType = GameCore::Definition::Route */
    using iterator = std::__1::vector<GameCore::Definition::Route *, std::__1::allocator<GameCore::Definition::Route *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Route *, std::__1::allocator<GameCore::Definition::Route *> >::const_iterator;
public:
    // XP2 declaration 0x22473d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> &&);
    // XP2 declaration 0x2248070
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4a40
    void clear();
    // XP2 declaration 0x2300a40
    void reserve(uint32_t count);
    // XP2 declaration 0x2300a90
    void push_back(GameCore::Definition::Route * value);
    // XP2 declaration 0x231e080
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator begin();
    // XP2 declaration 0x261fae0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator cbegin() const;
    // XP2 declaration 0x231e090
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator end();
    // XP2 declaration 0x261faf0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator cend() const;
    // XP2 declaration 0x295bdb0  stock catalog-lookup
    const GameCore::Definition::Route * At(uint32_t index) const;
    // XP2 declaration 0x23209f0
    const GameCore::Definition::Route * AtRow(int32_t rowid) const;
    // XP2 declaration 0x242d5c0  stock catalog-lookup
    const GameCore::Definition::Route * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Route * Find(const char *) const;
    // XP2 declaration 0x290b3f0
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2907610
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x2300a80
    uint32_t size() const;
    // XP2 declaration 0x295bda0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Route *, std::__1::allocator<GameCore::Definition::Route *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Route *, std::__1::allocator<GameCore::Definition::Route *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Route_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Route_XP2 *, std::__1::allocator<GameCore::Definition::Route_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Route_XP2 *, std::__1::allocator<GameCore::Definition::Route_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2247400
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2> &&);
    // XP2 declaration 0x2248010
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4b90
    void clear();
    // XP2 declaration 0x2301870
    void reserve(uint32_t count);
    // XP2 declaration 0x23018c0
    void push_back(GameCore::Definition::Route_XP2 * value);
    // XP2 declaration 0x231e140
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator begin();
    // XP2 declaration 0x2189e30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231e150
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator end();
    // XP2 declaration 0x2189e40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Route_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Route_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2bcea60  stock catalog-lookup
    const GameCore::Definition::Route_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Route_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x23018b0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Route_XP2 *, std::__1::allocator<GameCore::Definition::Route_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Route_XP2 *, std::__1::allocator<GameCore::Definition::Route_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> {
private:
    /* template argument RefType = GameCore::Definition::SavingType */
    using iterator = std::__1::vector<GameCore::Definition::SavingType *, std::__1::allocator<GameCore::Definition::SavingType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::SavingType *, std::__1::allocator<GameCore::Definition::SavingType *> >::const_iterator;
public:
    // XP2 declaration 0x2247410
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> &&);
    // XP2 declaration 0x2247ff0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4c00
    void clear();
    // XP2 declaration 0x23020a0
    void reserve(uint32_t count);
    // XP2 declaration 0x23020e0
    void push_back(GameCore::Definition::SavingType * value);
    // XP2 declaration 0x231e1a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::const_iterator cbegin() const;
    // XP2 declaration 0x231e1b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::SavingType * At(uint32_t) const;
    // XP2 declaration 0x210d500
    const GameCore::Definition::SavingType * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::SavingType * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::SavingType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x210d3e0
    uint32_t size() const;
    // XP2 declaration 0x210d3d0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::SavingType *, std::__1::allocator<GameCore::Definition::SavingType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::SavingType *, std::__1::allocator<GameCore::Definition::SavingType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> {
private:
    /* template argument RefType = GameCore::Definition::ScoringCategory */
    using iterator = std::__1::vector<GameCore::Definition::ScoringCategory *, std::__1::allocator<GameCore::Definition::ScoringCategory *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::ScoringCategory *, std::__1::allocator<GameCore::Definition::ScoringCategory *> >::const_iterator;
public:
    // XP2 declaration 0x2247430
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> &&);
    // XP2 declaration 0x2247fb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4ce0
    void clear();
    // XP2 declaration 0x2302bc0
    void reserve(uint32_t count);
    // XP2 declaration 0x2302c10
    void push_back(GameCore::Definition::ScoringCategory * value);
    // XP2 declaration 0x231e230
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator begin();
    // XP2 declaration 0x2b7c540
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator cbegin() const;
    // XP2 declaration 0x231e240
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator end();
    // XP2 declaration 0x2b7c550
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator cend() const;
    // XP2 declaration 0x27e35e0  stock catalog-lookup
    const GameCore::Definition::ScoringCategory * At(uint32_t index) const;
    // XP2 declaration 0x2320ed0
    const GameCore::Definition::ScoringCategory * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::ScoringCategory * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::ScoringCategory * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2302c00
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::ScoringCategory *, std::__1::allocator<GameCore::Definition::ScoringCategory *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::ScoringCategory *, std::__1::allocator<GameCore::Definition::ScoringCategory *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> {
private:
    /* template argument RefType = GameCore::Definition::ScoringLineItem */
    using iterator = std::__1::vector<GameCore::Definition::ScoringLineItem *, std::__1::allocator<GameCore::Definition::ScoringLineItem *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::ScoringLineItem *, std::__1::allocator<GameCore::Definition::ScoringLineItem *> >::const_iterator;
public:
    // XP2 declaration 0x2247440
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> &&);
    // XP2 declaration 0x2247f90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4d50
    void clear();
    // XP2 declaration 0x23033f0
    void reserve(uint32_t count);
    // XP2 declaration 0x2303440
    void push_back(GameCore::Definition::ScoringLineItem * value);
    // XP2 declaration 0x231e290
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator begin();
    // XP2 declaration 0x2425dc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator cbegin() const;
    // XP2 declaration 0x231e2a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator end();
    // XP2 declaration 0x2425dd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::ScoringLineItem * At(uint32_t) const;
    // XP2 declaration 0x2320b50
    const GameCore::Definition::ScoringLineItem * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::ScoringLineItem * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::ScoringLineItem * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2303430
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::ScoringLineItem *, std::__1::allocator<GameCore::Definition::ScoringLineItem *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::ScoringLineItem *, std::__1::allocator<GameCore::Definition::ScoringLineItem *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> {
private:
    /* template argument RefType = GameCore::Definition::Season */
    using iterator = std::__1::vector<GameCore::Definition::Season *, std::__1::allocator<GameCore::Definition::Season *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Season *, std::__1::allocator<GameCore::Definition::Season *> >::const_iterator;
public:
    // XP2 declaration 0x2247450
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season> &&);
    // XP2 declaration 0x2247f70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4dc0
    void clear();
    // XP2 declaration 0x2303c20
    void reserve(uint32_t count);
    // XP2 declaration 0x2303c70
    void push_back(GameCore::Definition::Season * value);
    // XP2 declaration 0x231e2f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::const_iterator cbegin() const;
    // XP2 declaration 0x231e300
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::const_iterator cend() const;
    // XP2 declaration 0x29651d0
    const GameCore::Definition::Season * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Season * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Season * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Season * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2303c60  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2965170  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Season *, std::__1::allocator<GameCore::Definition::Season *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Season *, std::__1::allocator<GameCore::Definition::Season *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> {
private:
    /* template argument RefType = GameCore::Definition::SecretSociety */
    using iterator = std::__1::vector<GameCore::Definition::SecretSociety *, std::__1::allocator<GameCore::Definition::SecretSociety *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::SecretSociety *, std::__1::allocator<GameCore::Definition::SecretSociety *> >::const_iterator;
public:
    // XP2 declaration 0x2247460
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> &&);
    // XP2 declaration 0x2247f50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4e30
    void clear();
    // XP2 declaration 0x2304450
    void reserve(uint32_t count);
    // XP2 declaration 0x2304490
    void push_back(GameCore::Definition::SecretSociety * value);
    // XP2 declaration 0x231e350
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator begin();
    // XP2 declaration 0x2dceb80
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator cbegin() const;
    // XP2 declaration 0x231e360
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator end();
    // XP2 declaration 0x2dceb90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator cend() const;
    // XP2 declaration 0x295d610
    const GameCore::Definition::SecretSociety * At(uint32_t index) const;
    // XP2 declaration 0x22952c0
    const GameCore::Definition::SecretSociety * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295d630
    const GameCore::Definition::SecretSociety * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::SecretSociety * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x211aa00
    uint32_t size() const;
    // XP2 declaration 0x2118f00
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::SecretSociety *, std::__1::allocator<GameCore::Definition::SecretSociety *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::SecretSociety *, std::__1::allocator<GameCore::Definition::SecretSociety *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> {
private:
    /* template argument RefType = GameCore::Definition::SettlementPreference */
    using iterator = std::__1::vector<GameCore::Definition::SettlementPreference *, std::__1::allocator<GameCore::Definition::SettlementPreference *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::SettlementPreference *, std::__1::allocator<GameCore::Definition::SettlementPreference *> >::const_iterator;
public:
    // XP2 declaration 0x2247470
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> &&);
    // XP2 declaration 0x2247f30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4ea0
    void clear();
    // XP2 declaration 0x2304c70
    void reserve(uint32_t count);
    // XP2 declaration 0x2304cb0
    void push_back(GameCore::Definition::SettlementPreference * value);
    // XP2 declaration 0x231e3b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::const_iterator cbegin() const;
    // XP2 declaration 0x231e3c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::const_iterator cend() const;
    // XP2 declaration 0x295c460
    const GameCore::Definition::SettlementPreference * At(uint32_t index) const;
    // XP2 declaration 0x210a440
    const GameCore::Definition::SettlementPreference * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295c480
    const GameCore::Definition::SettlementPreference * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::SettlementPreference * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x210a190
    uint32_t size() const;
    // XP2 declaration 0x210a180
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::SettlementPreference *, std::__1::allocator<GameCore::Definition::SettlementPreference *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::SettlementPreference *, std::__1::allocator<GameCore::Definition::SettlementPreference *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> {
private:
    /* template argument RefType = GameCore::Definition::StartBiasRiver */
    using iterator = std::__1::vector<GameCore::Definition::StartBiasRiver *, std::__1::allocator<GameCore::Definition::StartBiasRiver *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::StartBiasRiver *, std::__1::allocator<GameCore::Definition::StartBiasRiver *> >::const_iterator;
public:
    // XP2 declaration 0x22474a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> &&);
    // XP2 declaration 0x2247ed0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4ff0
    void clear();
    // XP2 declaration 0x2305a90
    void reserve(uint32_t count);
    // XP2 declaration 0x2305ae0
    void push_back(GameCore::Definition::StartBiasRiver * value);
    // XP2 declaration 0x231e490
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::const_iterator cbegin() const;
    // XP2 declaration 0x231e4a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::StartBiasRiver * At(uint32_t) const;
    // XP2 declaration 0x228a890
    const GameCore::Definition::StartBiasRiver * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::StartBiasRiver * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::StartBiasRiver * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2305ad0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::StartBiasRiver *, std::__1::allocator<GameCore::Definition::StartBiasRiver *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::StartBiasRiver *, std::__1::allocator<GameCore::Definition::StartBiasRiver *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> {
private:
    /* template argument RefType = GameCore::Definition::StartEra_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::StartEra_XP2 *, std::__1::allocator<GameCore::Definition::StartEra_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::StartEra_XP2 *, std::__1::allocator<GameCore::Definition::StartEra_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x22474d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2> &&);
    // XP2 declaration 0x2247e70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5140
    void clear();
    // XP2 declaration 0x2306df0
    void reserve(uint32_t count);
    // XP2 declaration 0x2306e40
    void push_back(GameCore::Definition::StartEra_XP2 * value);
    // XP2 declaration 0x231e580
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231e590
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::StartEra_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::StartEra_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2b2c250  stock catalog-lookup
    const GameCore::Definition::StartEra_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::StartEra_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2306e30
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::StartEra_XP2 *, std::__1::allocator<GameCore::Definition::StartEra_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::StartEra_XP2 *, std::__1::allocator<GameCore::Definition::StartEra_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> {
private:
    /* template argument RefType = GameCore::Definition::Strategy */
    using iterator = std::__1::vector<GameCore::Definition::Strategy *, std::__1::allocator<GameCore::Definition::Strategy *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Strategy *, std::__1::allocator<GameCore::Definition::Strategy *> >::const_iterator;
public:
    // XP2 declaration 0x2247530
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> &&);
    // XP2 declaration 0x2247db0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a53e0
    void clear();
    // XP2 declaration 0x2308520
    void reserve(uint32_t count);
    // XP2 declaration 0x2308560
    void push_back(GameCore::Definition::Strategy * value);
    // XP2 declaration 0x231e6f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator begin();
    // XP2 declaration 0x20a0f30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator cbegin() const;
    // XP2 declaration 0x231e700
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator end();
    // XP2 declaration 0x20a0f40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator cend() const;
    // XP2 declaration 0x21dd430
    const GameCore::Definition::Strategy * At(uint32_t index) const;
    // XP2 declaration 0x21150b0
    const GameCore::Definition::Strategy * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21de2e0
    const GameCore::Definition::Strategy * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Strategy * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2114f90
    uint32_t size() const;
    // XP2 declaration 0x2114f80
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Strategy *, std::__1::allocator<GameCore::Definition::Strategy *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Strategy *, std::__1::allocator<GameCore::Definition::Strategy *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> {
private:
    /* template argument RefType = GameCore::Definition::TargetType */
    using iterator = std::__1::vector<GameCore::Definition::TargetType *, std::__1::allocator<GameCore::Definition::TargetType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::TargetType *, std::__1::allocator<GameCore::Definition::TargetType *> >::const_iterator;
public:
    // XP2 declaration 0x2247570
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> &&);
    // XP2 declaration 0x2247d30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a55a0
    void clear();
    // XP2 declaration 0x2309630
    void reserve(uint32_t count);
    // XP2 declaration 0x2309670
    void push_back(GameCore::Definition::TargetType * value);
    // XP2 declaration 0x231e7e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::const_iterator cbegin() const;
    // XP2 declaration 0x231e7f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::const_iterator cend() const;
    // XP2 declaration 0x213d780
    const GameCore::Definition::TargetType * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::TargetType * AtRow(int32_t) const;
    // XP2 declaration 0x21699b0
    const GameCore::Definition::TargetType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::TargetType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x21ad210
    uint32_t size() const;
    // XP2 declaration 0x21ad200
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::TargetType *, std::__1::allocator<GameCore::Definition::TargetType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::TargetType *, std::__1::allocator<GameCore::Definition::TargetType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Technology_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Technology_XP2 *, std::__1::allocator<GameCore::Definition::Technology_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Technology_XP2 *, std::__1::allocator<GameCore::Definition::Technology_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2247590
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2> &&);
    // XP2 declaration 0x2247cf0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5680
    void clear();
    // XP2 declaration 0x230a650
    void reserve(uint32_t count);
    // XP2 declaration 0x230a6a0
    void push_back(GameCore::Definition::Technology_XP2 * value);
    // XP2 declaration 0x231e8a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231e8b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Technology_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Technology_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2a2e6c0  stock catalog-lookup
    const GameCore::Definition::Technology_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Technology_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230a690
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Technology_XP2 *, std::__1::allocator<GameCore::Definition::Technology_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Technology_XP2 *, std::__1::allocator<GameCore::Definition::Technology_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> {
private:
    /* template argument RefType = GameCore::Definition::Terrain */
    using iterator = std::__1::vector<GameCore::Definition::Terrain *, std::__1::allocator<GameCore::Definition::Terrain *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Terrain *, std::__1::allocator<GameCore::Definition::Terrain *> >::const_iterator;
public:
    // XP2 declaration 0x22475c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> &&);
    // XP2 declaration 0x2247c90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a57d0
    void clear();
    // XP2 declaration 0x230b480
    void reserve(uint32_t count);
    // XP2 declaration 0x230b4c0
    void push_back(GameCore::Definition::Terrain * value);
    // XP2 declaration 0x231e960
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator begin();
    // XP2 declaration 0x20e3210
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator cbegin() const;
    // XP2 declaration 0x231e970
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator end();
    // XP2 declaration 0x20e3220
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator cend() const;
    // XP2 declaration 0x2194cb0  stock catalog-lookup
    const GameCore::Definition::Terrain * At(uint32_t index) const;
    // XP2 declaration 0x2282160
    const GameCore::Definition::Terrain * AtRow(int32_t rowid) const;
    // XP2 declaration 0x20f36d0  stock catalog-lookup
    const GameCore::Definition::Terrain * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Terrain * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2194f90  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2194f80  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Terrain *, std::__1::allocator<GameCore::Definition::Terrain *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Terrain *, std::__1::allocator<GameCore::Definition::Terrain *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> {
private:
    /* template argument RefType = GameCore::Definition::TerrainClass */
    using iterator = std::__1::vector<GameCore::Definition::TerrainClass *, std::__1::allocator<GameCore::Definition::TerrainClass *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::TerrainClass *, std::__1::allocator<GameCore::Definition::TerrainClass *> >::const_iterator;
public:
    // XP2 declaration 0x22475e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> &&);
    // XP2 declaration 0x2247c50
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a58b0
    void clear();
    // XP2 declaration 0x230bf90
    void reserve(uint32_t count);
    // XP2 declaration 0x230bfe0
    void push_back(GameCore::Definition::TerrainClass * value);
    // XP2 declaration 0x231e9e0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator begin();
    // XP2 declaration 0x254bec0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator cbegin() const;
    // XP2 declaration 0x231e9f0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator end();
    // XP2 declaration 0x254bed0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator cend() const;
    // XP2 declaration 0x295ba90
    const GameCore::Definition::TerrainClass * At(uint32_t index) const;
    // XP2 declaration 0x2322c00
    const GameCore::Definition::TerrainClass * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295bab0  stock catalog-lookup
    const GameCore::Definition::TerrainClass * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::TerrainClass * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230bfd0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295ba80  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::TerrainClass *, std::__1::allocator<GameCore::Definition::TerrainClass *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::TerrainClass *, std::__1::allocator<GameCore::Definition::TerrainClass *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> {
private:
    /* template argument RefType = GameCore::Definition::Trait */
    using iterator = std::__1::vector<GameCore::Definition::Trait *, std::__1::allocator<GameCore::Definition::Trait *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Trait *, std::__1::allocator<GameCore::Definition::Trait *> >::const_iterator;
public:
    // XP2 declaration 0x22475f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> &&);
    // XP2 declaration 0x2247c30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5920
    void clear();
    // XP2 declaration 0x230c7c0
    void reserve(uint32_t count);
    // XP2 declaration 0x230c810
    void push_back(GameCore::Definition::Trait * value);
    // XP2 declaration 0x231ea40
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::const_iterator cbegin() const;
    // XP2 declaration 0x231ea50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Trait * At(uint32_t) const;
    // XP2 declaration 0x2282970
    const GameCore::Definition::Trait * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2425990  stock catalog-lookup
    const GameCore::Definition::Trait * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Trait * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230c800
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Trait *, std::__1::allocator<GameCore::Definition::Trait *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Trait *, std::__1::allocator<GameCore::Definition::Trait *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> {
private:
    /* template argument RefType = GameCore::Definition::TriggeredBehaviorTree */
    using iterator = std::__1::vector<GameCore::Definition::TriggeredBehaviorTree *, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::TriggeredBehaviorTree *, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree *> >::const_iterator;
public:
    // XP2 declaration 0x2247610
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> &&);
    // XP2 declaration 0x2247bf0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5a00
    void clear();
    // XP2 declaration 0x230d2f0
    void reserve(uint32_t count);
    // XP2 declaration 0x230d340
    void push_back(GameCore::Definition::TriggeredBehaviorTree * value);
    // XP2 declaration 0x231ead0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::const_iterator cbegin() const;
    // XP2 declaration 0x231eae0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::TriggeredBehaviorTree * At(uint32_t) const;
    // XP2 declaration 0x21120f0
    const GameCore::Definition::TriggeredBehaviorTree * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::TriggeredBehaviorTree * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::TriggeredBehaviorTree * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230d330
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::TriggeredBehaviorTree *, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::TriggeredBehaviorTree *, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> {
private:
    /* template argument RefType = GameCore::Definition::TurnSegment */
    using iterator = std::__1::vector<GameCore::Definition::TurnSegment *, std::__1::allocator<GameCore::Definition::TurnSegment *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::TurnSegment *, std::__1::allocator<GameCore::Definition::TurnSegment *> >::const_iterator;
public:
    // XP2 declaration 0x2247630
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> &&);
    // XP2 declaration 0x2247bb0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5ae0
    void clear();
    // XP2 declaration 0x230de20
    void reserve(uint32_t count);
    // XP2 declaration 0x230de70
    void push_back(GameCore::Definition::TurnSegment * value);
    // XP2 declaration 0x231eb60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::const_iterator cbegin() const;
    // XP2 declaration 0x231eb70
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::const_iterator cend() const;
    // XP2 declaration 0x295d1a0
    const GameCore::Definition::TurnSegment * At(uint32_t index) const;
    // XP2 declaration 0x23237b0
    const GameCore::Definition::TurnSegment * AtRow(int32_t rowid) const;
    // XP2 declaration 0x295d1c0  stock catalog-lookup
    const GameCore::Definition::TurnSegment * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::TurnSegment * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230de60  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295d190  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::TurnSegment *, std::__1::allocator<GameCore::Definition::TurnSegment *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::TurnSegment *, std::__1::allocator<GameCore::Definition::TurnSegment *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> {
private:
    /* template argument RefType = GameCore::Definition::TurnTimer */
    using iterator = std::__1::vector<GameCore::Definition::TurnTimer *, std::__1::allocator<GameCore::Definition::TurnTimer *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::TurnTimer *, std::__1::allocator<GameCore::Definition::TurnTimer *> >::const_iterator;
public:
    // XP2 declaration 0x2247640
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> &&);
    // XP2 declaration 0x2247b90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5b50
    void clear();
    // XP2 declaration 0x230e650
    void reserve(uint32_t count);
    // XP2 declaration 0x230e6a0
    void push_back(GameCore::Definition::TurnTimer * value);
    // XP2 declaration 0x231ebc0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::const_iterator cbegin() const;
    // XP2 declaration 0x231ebd0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::const_iterator cend() const;
    // XP2 declaration 0x2c85340
    const GameCore::Definition::TurnTimer * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::TurnTimer * AtRow(int32_t) const;
    // XP2 declaration 0x2c85360
    const GameCore::Definition::TurnTimer * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::TurnTimer * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230e690
    uint32_t size() const;
    // XP2 declaration 0x2c84d50
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::TurnTimer *, std::__1::allocator<GameCore::Definition::TurnTimer *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::TurnTimer *, std::__1::allocator<GameCore::Definition::TurnTimer *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> {
private:
    /* template argument RefType = GameCore::Definition::Type */
    using iterator = std::__1::vector<GameCore::Definition::Type *, std::__1::allocator<GameCore::Definition::Type *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Type *, std::__1::allocator<GameCore::Definition::Type *> >::const_iterator;
public:
    // XP2 declaration 0x2247650
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type> &&);
    // XP2 declaration 0x2247b70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5bc0
    void clear();
    // XP2 declaration 0x230ee80
    void reserve(uint32_t count);
    // XP2 declaration 0x230eed0
    void push_back(GameCore::Definition::Type * value);
    // XP2 declaration 0x231ec20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::const_iterator cbegin() const;
    // XP2 declaration 0x231ec30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Type * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Type * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Type * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Type * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x230eec0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Type *, std::__1::allocator<GameCore::Definition::Type *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Type *, std::__1::allocator<GameCore::Definition::Type *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> {
private:
    /* template argument RefType = GameCore::Definition::UnitAbility */
    using iterator = std::__1::vector<GameCore::Definition::UnitAbility *, std::__1::allocator<GameCore::Definition::UnitAbility *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::UnitAbility *, std::__1::allocator<GameCore::Definition::UnitAbility *> >::const_iterator;
public:
    // XP2 declaration 0x22476c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> &&);
    // XP2 declaration 0x2247a90
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5ed0
    void clear();
    // XP2 declaration 0x2311d30
    void reserve(uint32_t count);
    // XP2 declaration 0x2311d80
    void push_back(GameCore::Definition::UnitAbility * value);
    // XP2 declaration 0x231ee50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator begin();
    // XP2 declaration 0x20e3310
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator cbegin() const;
    // XP2 declaration 0x231ee60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator end();
    // XP2 declaration 0x20e3320
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator cend() const;
    // XP2 declaration 0x20dfb90  stock catalog-lookup
    const GameCore::Definition::UnitAbility * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::UnitAbility * AtRow(int32_t) const;
    // XP2 declaration 0x242e000  stock catalog-lookup
    const GameCore::Definition::UnitAbility * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::UnitAbility * Find(const char *) const;
    // XP2 declaration 0x2929e90  stock catalog-lookup
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x2921ad0  stock catalog-lookup
    int32_t FindIndex(const char * t) const;
    // XP2 declaration 0x2311d70  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295b9d0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::UnitAbility *, std::__1::allocator<GameCore::Definition::UnitAbility *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::UnitAbility *, std::__1::allocator<GameCore::Definition::UnitAbility *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> {
private:
    /* template argument RefType = GameCore::Definition::UnitAiType */
    using iterator = std::__1::vector<GameCore::Definition::UnitAiType *, std::__1::allocator<GameCore::Definition::UnitAiType *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::UnitAiType *, std::__1::allocator<GameCore::Definition::UnitAiType *> >::const_iterator;
public:
    // XP2 declaration 0x22476f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> &&);
    // XP2 declaration 0x2247a30
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6020
    void clear();
    // XP2 declaration 0x2312b50
    void reserve(uint32_t count);
    // XP2 declaration 0x2312ba0
    void push_back(GameCore::Definition::UnitAiType * value);
    // XP2 declaration 0x231ef00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator begin();
    // XP2 declaration 0x214f200
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator cbegin() const;
    // XP2 declaration 0x231ef10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator end();
    // XP2 declaration 0x214f210
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator cend() const;
    // XP2 declaration 0x21c13f0
    const GameCore::Definition::UnitAiType * At(uint32_t index) const;
    // XP2 declaration 0x2324d30
    const GameCore::Definition::UnitAiType * AtRow(int32_t rowid) const;
    // XP2 declaration 0x21a6150
    const GameCore::Definition::UnitAiType * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::UnitAiType * Find(const char *) const;
    // XP2 declaration 0x21a33a0
    int32_t FindIndex(uint32_t uiHashOrIndex) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2312b90
    uint32_t size() const;
    // XP2 declaration 0x26efd40
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::UnitAiType *, std::__1::allocator<GameCore::Definition::UnitAiType *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::UnitAiType *, std::__1::allocator<GameCore::Definition::UnitAiType *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> {
private:
    /* template argument RefType = GameCore::Definition::UnitCommand */
    using iterator = std::__1::vector<GameCore::Definition::UnitCommand *, std::__1::allocator<GameCore::Definition::UnitCommand *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::UnitCommand *, std::__1::allocator<GameCore::Definition::UnitCommand *> >::const_iterator;
public:
    // XP2 declaration 0x2247710
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand> &&);
    // XP2 declaration 0x22479f0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6100
    void clear();
    // XP2 declaration 0x2313670
    void reserve(uint32_t count);
    // XP2 declaration 0x23136c0
    void push_back(GameCore::Definition::UnitCommand * value);
    // XP2 declaration 0x231ef90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::const_iterator cbegin() const;
    // XP2 declaration 0x231efa0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::const_iterator cend() const;
    // XP2 declaration 0x295cb40
    const GameCore::Definition::UnitCommand * At(uint32_t index) const;
    // XP2 declaration 0x2296bf0
    const GameCore::Definition::UnitCommand * AtRow(int32_t rowid) const;
    // XP2 declaration 0x285fac0  stock catalog-lookup
    const GameCore::Definition::UnitCommand * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::UnitCommand * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x23136b0
    uint32_t size() const;
    // XP2 declaration 0x295cb30
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::UnitCommand *, std::__1::allocator<GameCore::Definition::UnitCommand *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::UnitCommand *, std::__1::allocator<GameCore::Definition::UnitCommand *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> {
private:
    /* template argument RefType = GameCore::Definition::UnitOperation_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::UnitOperation_XP2 *, std::__1::allocator<GameCore::Definition::UnitOperation_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::UnitOperation_XP2 *, std::__1::allocator<GameCore::Definition::UnitOperation_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x2247730
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2> &&);
    // XP2 declaration 0x22479b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a61e0
    void clear();
    // XP2 declaration 0x23146b0
    void reserve(uint32_t count);
    // XP2 declaration 0x2314700
    void push_back(GameCore::Definition::UnitOperation_XP2 * value);
    // XP2 declaration 0x231f040
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator begin();
    // XP2 declaration 0x2c2c200
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231f050
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator end();
    // XP2 declaration 0x2c2c210
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::UnitOperation_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::UnitOperation_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x2d999c0
    const GameCore::Definition::UnitOperation_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::UnitOperation_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x23146f0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::UnitOperation_XP2 *, std::__1::allocator<GameCore::Definition::UnitOperation_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::UnitOperation_XP2 *, std::__1::allocator<GameCore::Definition::UnitOperation_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> {
private:
    /* template argument RefType = GameCore::Definition::UnitPromotion */
    using iterator = std::__1::vector<GameCore::Definition::UnitPromotion *, std::__1::allocator<GameCore::Definition::UnitPromotion *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::UnitPromotion *, std::__1::allocator<GameCore::Definition::UnitPromotion *> >::const_iterator;
public:
    // XP2 declaration 0x2247740
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> &&);
    // XP2 declaration 0x2247990
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6250
    void clear();
    // XP2 declaration 0x2314ee0
    void reserve(uint32_t count);
    // XP2 declaration 0x2314f30
    void push_back(GameCore::Definition::UnitPromotion * value);
    // XP2 declaration 0x231f0a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator begin();
    // XP2 declaration 0x20b44a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator cbegin() const;
    // XP2 declaration 0x231f0b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator end();
    // XP2 declaration 0x20b44b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator cend() const;
    // XP2 declaration 0x21d6340  stock catalog-lookup
    const GameCore::Definition::UnitPromotion * At(uint32_t index) const;
    // XP2 declaration 0x23252b0
    const GameCore::Definition::UnitPromotion * AtRow(int32_t rowid) const;
    // XP2 declaration 0x242df90  stock catalog-lookup
    const GameCore::Definition::UnitPromotion * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x29074f0
    const GameCore::Definition::UnitPromotion * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2314f20  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x26b0c30  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::UnitPromotion *, std::__1::allocator<GameCore::Definition::UnitPromotion *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::UnitPromotion *, std::__1::allocator<GameCore::Definition::UnitPromotion *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> {
private:
    /* template argument RefType = GameCore::Definition::UnitReplace */
    using iterator = std::__1::vector<GameCore::Definition::UnitReplace *, std::__1::allocator<GameCore::Definition::UnitReplace *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::UnitReplace *, std::__1::allocator<GameCore::Definition::UnitReplace *> >::const_iterator;
public:
    // XP2 declaration 0x2247770
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> &&);
    // XP2 declaration 0x2247930
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a63a0
    void clear();
    // XP2 declaration 0x2316220
    void reserve(uint32_t count);
    // XP2 declaration 0x2316270
    void push_back(GameCore::Definition::UnitReplace * value);
    // XP2 declaration 0x231f180
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::const_iterator cbegin() const;
    // XP2 declaration 0x231f190
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::UnitReplace * At(uint32_t) const;
    // XP2 declaration 0x2324530
    const GameCore::Definition::UnitReplace * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::UnitReplace * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::UnitReplace * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2316260
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::UnitReplace *, std::__1::allocator<GameCore::Definition::UnitReplace *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::UnitReplace *, std::__1::allocator<GameCore::Definition::UnitReplace *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> {
private:
    /* template argument RefType = GameCore::Definition::Unit_MODE */
    using iterator = std::__1::vector<GameCore::Definition::Unit_MODE *, std::__1::allocator<GameCore::Definition::Unit_MODE *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Unit_MODE *, std::__1::allocator<GameCore::Definition::Unit_MODE *> >::const_iterator;
public:
    // XP2 declaration 0x2247680
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE> &&);
    // XP2 declaration 0x2247b10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5d10
    void clear();
    // XP2 declaration 0x23101c0
    void reserve(uint32_t count);
    // XP2 declaration 0x2310210
    void push_back(GameCore::Definition::Unit_MODE * value);
    // XP2 declaration 0x231ed00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::const_iterator cbegin() const;
    // XP2 declaration 0x231ed10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Unit_MODE * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Unit_MODE * AtRow(int32_t) const;
    // XP2 declaration 0x21d6430  stock catalog-lookup
    const GameCore::Definition::Unit_MODE * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Unit_MODE * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2310200
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Unit_MODE *, std::__1::allocator<GameCore::Definition::Unit_MODE *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Unit_MODE *, std::__1::allocator<GameCore::Definition::Unit_MODE *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Unit_RockbandResult_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2 *, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2 *, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x22476a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2> &&);
    // XP2 declaration 0x2247ad0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5df0
    void clear();
    // XP2 declaration 0x2310ce0
    void reserve(uint32_t count);
    // XP2 declaration 0x2310d30
    void push_back(GameCore::Definition::Unit_RockbandResult_XP2 * value);
    // XP2 declaration 0x231ed90
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator begin();
    // XP2 declaration 0x2bf3d50
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231eda0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator end();
    // XP2 declaration 0x2bf3d60
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator cend() const;
    // XP2 declaration 0x295e150
    const GameCore::Definition::Unit_RockbandResult_XP2 * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Unit_RockbandResult_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x295e170  stock catalog-lookup
    const GameCore::Definition::Unit_RockbandResult_XP2 * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::Unit_RockbandResult_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2310d20  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295e140  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2 *, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2 *, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Unit_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Unit_XP2 *, std::__1::allocator<GameCore::Definition::Unit_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Unit_XP2 *, std::__1::allocator<GameCore::Definition::Unit_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x22476b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2> &&);
    // XP2 declaration 0x2247ab0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5e60
    void clear();
    // XP2 declaration 0x2311510
    void reserve(uint32_t count);
    // XP2 declaration 0x2311560
    void push_back(GameCore::Definition::Unit_XP2 * value);
    // XP2 declaration 0x231edf0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231ee00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Unit_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Unit_XP2 * AtRow(int32_t) const;
    // XP2 declaration 0x21c1030  stock catalog-lookup
    const GameCore::Definition::Unit_XP2 * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x21d6370
    const GameCore::Definition::Unit_XP2 * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2311550
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Unit_XP2 *, std::__1::allocator<GameCore::Definition::Unit_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Unit_XP2 *, std::__1::allocator<GameCore::Definition::Unit_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> {
private:
    /* template argument RefType = GameCore::Definition::Visibility */
    using iterator = std::__1::vector<GameCore::Definition::Visibility *, std::__1::allocator<GameCore::Definition::Visibility *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Visibility *, std::__1::allocator<GameCore::Definition::Visibility *> >::const_iterator;
public:
    // XP2 declaration 0x22477b0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility> &&);
    // XP2 declaration 0x22478b0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6560
    void clear();
    // XP2 declaration 0x2317880
    void reserve(uint32_t count);
    // XP2 declaration 0x23178d0
    void push_back(GameCore::Definition::Visibility * value);
    // XP2 declaration 0x231f2a0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::const_iterator cbegin() const;
    // XP2 declaration 0x231f2b0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Visibility * At(uint32_t) const;
    // XP2 declaration 0x229c5f0
    const GameCore::Definition::Visibility * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Visibility * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Visibility * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x23178c0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Visibility *, std::__1::allocator<GameCore::Definition::Visibility *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Visibility *, std::__1::allocator<GameCore::Definition::Visibility *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> {
private:
    /* template argument RefType = GameCore::Definition::Visibility_XP2 */
    using iterator = std::__1::vector<GameCore::Definition::Visibility_XP2 *, std::__1::allocator<GameCore::Definition::Visibility_XP2 *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Visibility_XP2 *, std::__1::allocator<GameCore::Definition::Visibility_XP2 *> >::const_iterator;
public:
    // XP2 declaration 0x22477c0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2> &&);
    // XP2 declaration 0x2247890
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a65d0
    void clear();
    // XP2 declaration 0x23180b0
    void reserve(uint32_t count);
    // XP2 declaration 0x2318100
    void push_back(GameCore::Definition::Visibility_XP2 * value);
    // XP2 declaration 0x231f300
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::const_iterator cbegin() const;
    // XP2 declaration 0x231f310
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::Visibility_XP2 * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::Visibility_XP2 * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Visibility_XP2 * Find(uint32_t) const;
    // No separate body
    const GameCore::Definition::Visibility_XP2 * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x23180f0
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Visibility_XP2 *, std::__1::allocator<GameCore::Definition::Visibility_XP2 *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Visibility_XP2 *, std::__1::allocator<GameCore::Definition::Visibility_XP2 *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> {
private:
    /* template argument RefType = GameCore::Definition::VotingBlocker */
    using iterator = std::__1::vector<GameCore::Definition::VotingBlocker *, std::__1::allocator<GameCore::Definition::VotingBlocker *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::VotingBlocker *, std::__1::allocator<GameCore::Definition::VotingBlocker *> >::const_iterator;
public:
    // XP2 declaration 0x22477d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker> &&);
    // XP2 declaration 0x2247870
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6640
    void clear();
    // XP2 declaration 0x23188e0
    void reserve(uint32_t count);
    // XP2 declaration 0x2318930
    void push_back(GameCore::Definition::VotingBlocker * value);
    // XP2 declaration 0x231f360
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator begin();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::const_iterator cbegin() const;
    // XP2 declaration 0x231f370
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator end();
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::VotingBlocker * At(uint32_t) const;
    // No separate body
    const GameCore::Definition::VotingBlocker * AtRow(int32_t) const;
    // XP2 declaration 0x2038e50
    const GameCore::Definition::VotingBlocker * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::VotingBlocker * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2318920
    uint32_t size() const;
    // No separate body
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::VotingBlocker *, std::__1::allocator<GameCore::Definition::VotingBlocker *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::VotingBlocker *, std::__1::allocator<GameCore::Definition::VotingBlocker *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> {
private:
    /* template argument RefType = GameCore::Definition::WMD */
    using iterator = std::__1::vector<GameCore::Definition::WMD *, std::__1::allocator<GameCore::Definition::WMD *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::WMD *, std::__1::allocator<GameCore::Definition::WMD *> >::const_iterator;
public:
    // XP2 declaration 0x22477f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> &&);
    // XP2 declaration 0x2247830
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6720
    void clear();
    // XP2 declaration 0x2319930
    void reserve(uint32_t count);
    // XP2 declaration 0x2319980
    void push_back(GameCore::Definition::WMD * value);
    // XP2 declaration 0x231f420
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator begin();
    // XP2 declaration 0x20e3250
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator cbegin() const;
    // XP2 declaration 0x231f430
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator end();
    // XP2 declaration 0x20e3260
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator cend() const;
    // XP2 declaration 0x20df520
    const GameCore::Definition::WMD * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::WMD * AtRow(int32_t) const;
    // XP2 declaration 0x295bec0
    const GameCore::Definition::WMD * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::WMD * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2319970
    uint32_t size() const;
    // XP2 declaration 0x295beb0
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::WMD *, std::__1::allocator<GameCore::Definition::WMD *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::WMD *, std::__1::allocator<GameCore::Definition::WMD *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::War> {
private:
    /* template argument RefType = GameCore::Definition::War */
    using iterator = std::__1::vector<GameCore::Definition::War *, std::__1::allocator<GameCore::Definition::War *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::War *, std::__1::allocator<GameCore::Definition::War *> >::const_iterator;
public:
    // XP2 declaration 0x22477e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War> &&);
    // XP2 declaration 0x2247850
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a66b0
    void clear();
    // XP2 declaration 0x2319100
    void reserve(uint32_t count);
    // XP2 declaration 0x2319150
    void push_back(GameCore::Definition::War * value);
    // XP2 declaration 0x231f3c0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator begin();
    // XP2 declaration 0x2c6daf0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator cbegin() const;
    // XP2 declaration 0x231f3d0
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator end();
    // XP2 declaration 0x2c6db00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator cend() const;
    // XP2 declaration 0x295cf90  stock catalog-lookup
    const GameCore::Definition::War * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::War * AtRow(int32_t) const;
    // XP2 declaration 0x295cfb0
    const GameCore::Definition::War * Find(uint32_t uiHashOrIndex) const;
    // No separate body
    const GameCore::Definition::War * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2319140  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295cf80  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::War *, std::__1::allocator<GameCore::Definition::War *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::War *, std::__1::allocator<GameCore::Definition::War *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> {
private:
    /* template argument RefType = GameCore::Definition::Victory */
    using iterator = std::__1::vector<GameCore::Definition::Victory *, std::__1::allocator<GameCore::Definition::Victory *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Victory *, std::__1::allocator<GameCore::Definition::Victory *> >::const_iterator;
public:
    // XP2 declaration 0x22477a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &&);
    // XP2 declaration 0x22478d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a64f0
    void clear();
    // XP2 declaration 0x2317050
    void reserve(uint32_t count);
    // XP2 declaration 0x23170a0
    void push_back(GameCore::Definition::Victory * value);
    // XP2 declaration 0x231f240
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator begin();
    // XP2 declaration 0x206df00
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator cbegin() const;
    // XP2 declaration 0x231f250
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator end();
    // XP2 declaration 0x206df10
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator cend() const;
    // XP2 declaration 0x2321a40
    const GameCore::Definition::Victory * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Victory * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2317090  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295c8d0  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Victory *, std::__1::allocator<GameCore::Definition::Victory *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Victory *, std::__1::allocator<GameCore::Definition::Victory *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>
namespace GameCore::Definition {
class DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> {
private:
    /* template argument RefType = GameCore::Definition::Yield */
    using iterator = std::__1::vector<GameCore::Definition::Yield *, std::__1::allocator<GameCore::Definition::Yield *> >::iterator;
    using const_iterator = std::__1::vector<GameCore::Definition::Yield *, std::__1::allocator<GameCore::Definition::Yield *> >::const_iterator;
public:
    // XP2 declaration 0x2247800
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> &&);
    // XP2 declaration 0x2247810
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6790
    void clear();
    // XP2 declaration 0x231a160
    void reserve(uint32_t count);
    // XP2 declaration 0x231a1a0
    void push_back(GameCore::Definition::Yield * value);
    // XP2 declaration 0x231f470
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator begin();
    // XP2 declaration 0x2003a20
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator begin() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator cbegin() const;
    // XP2 declaration 0x231f480
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator end();
    // XP2 declaration 0x2003a30
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator end() const;
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator cend() const;
    // XP2 declaration 0x1fe47a0  stock catalog-lookup
    const GameCore::Definition::Yield * At(uint32_t index) const;
    // XP2 declaration 0x21100d0
    const GameCore::Definition::Yield * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Yield * Find(const char *) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x1fe8430  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe2360  stock catalog-lookup
    uint32_t GetCount() const;
private:
    std::__1::vector<GameCore::Definition::Yield *, std::__1::allocator<GameCore::Definition::Yield *> > m_Definitions;  // offset 0x0
    std::__1::vector<GameCore::Definition::Yield *, std::__1::allocator<GameCore::Definition::Yield *> > m_DefinitionsByHash;  // offset 0x18
};
}
#endif // XP2 scaffold
