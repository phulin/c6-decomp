#pragma once

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>
namespace GameCore::Utilities {
class Queue<GameCore::City::BuildQueueNode, 8> {
private:
    /* template argument T = GameCore::City::BuildQueueNode */
    /* template argument InlineNodeCount = 8 */
public:
    // XP2 declaration 0x270bcb0
    GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> & operator=(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> &);
    // XP2 declaration 0x270d590
    ~Queue();
    // XP2 declaration 0x28608c0
    GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> & operator=(GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> &&);
    // XP2 declaration 0x270bbd0
    Queue();
    // No separate body
    Queue(const GameCore::City::BuildQueueNode *, uint);
private:
    using NodeArray = Types::InlineVector<GameCore::City::BuildQueueNode, 8, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8, 51, 0> >::const_iterator;
public:
    // XP2 declaration 0x270bb00
    const GameCore::City::BuildQueueNode * GetAt(uint uiIndex) const;
    // No separate body
    GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator Find(const GameCore::City::BuildQueueNode &) const;
    // No separate body
    bool Contains(const GameCore::City::BuildQueueNode &) const;
    // XP2 declaration 0x1fe71d0
    const GameCore::City::BuildQueueNode * Front() const;
    // XP2 declaration 0x1fe6ef0
    GameCore::City::BuildQueueNode * Front();
    // No separate body
    const GameCore::City::BuildQueueNode * Back() const;
    // XP2 declaration 0x270baf0
    uint GetSize() const;
    // XP2 declaration 0x1fe6b90
    bool IsEmpty() const;
    // XP2 declaration 0x28606c0
    GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x28606d0
    GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator End() const;
    // XP2 declaration 0x285f500
    void Clear();
    // XP2 declaration 0x285f3d0
    void PopFront();
    // XP2 declaration 0x2860190
    void PopBack();
    // No separate body
    void Remove(const GameCore::City::BuildQueueNode *);
    // No separate body
    void RemoveByValue(const GameCore::City::BuildQueueNode &);
    // No separate body
    void Remove(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 4> &);
    // XP2 declaration 0x285ed30
    void PushBack(const GameCore::City::BuildQueueNode & kNode);
    // No separate body
    void PushBack(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 4> &);
    // XP2 declaration 0x285f460
    void PushFront(const GameCore::City::BuildQueueNode & kNode);
    // No separate body
    void PushFront(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 4> &);
    // XP2 declaration 0x285fea0
    void InsertAt(uint uiLocation, const GameCore::City::BuildQueueNode & kNode);
    // XP2 declaration 0x2860110
    void RemoveAt(uint uiLocation);
    // XP2 declaration 0x285ff50
    bool Swap(uint uiLocation1, uint uiLocation2);
    // XP2 declaration 0x285fff0
    bool Move(uint uiFromLocation, uint uiToLocation);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 4> &) const;
    // No separate body
    bool operator!=(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 4> &) const;
    // No separate body
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::CivicTypes, 4>
namespace GameCore::Utilities {
class Queue<GameCore::CivicTypes, 4> {
private:
    /* template argument T = GameCore::CivicTypes */
    /* template argument InlineNodeCount = 4 */
public:
    // XP2 declaration 0x21dffa0
    ~Queue();
    // XP2 declaration 0x2a8a9e0
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & operator=(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &&);
    // XP2 declaration 0x2a98820
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & operator=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &);
    // XP2 declaration 0x21dfdf0
    Queue();
    // XP2 declaration 0x2b59710
    Queue(const GameCore::CivicTypes * pkArray, uint uiSize);
private:
    using NodeArray = Types::InlineVector<GameCore::CivicTypes, 4, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4, 51, 0> >::const_iterator;
public:
    // XP2 declaration 0x2a80500
    const GameCore::CivicTypes * GetAt(uint uiIndex) const;
    // XP2 declaration 0x2a9a1e0
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator Find(const GameCore::CivicTypes & cmp) const;
    // XP2 declaration 0x2a80530
    bool Contains(const GameCore::CivicTypes & cmp) const;
    // XP2 declaration 0x2036540
    const GameCore::CivicTypes * Front() const;
    // XP2 declaration 0x21dfe30
    GameCore::CivicTypes * Front();
    // No separate body
    const GameCore::CivicTypes * Back() const;
    // XP2 declaration 0x27cb440
    uint GetSize() const;
    // XP2 declaration 0x21dfe20
    bool IsEmpty() const;
    // XP2 declaration 0x2a8a850
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x2a8a860
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator End() const;
    // XP2 declaration 0x2a80190
    void Clear();
    // XP2 declaration 0x21dfe90
    void PopFront();
    // No separate body
    void PopBack();
    // No separate body
    void Remove(const GameCore::CivicTypes *);
    // XP2 declaration 0x203b970
    void PushBack(const GameCore::CivicTypes & kNode);
    // XP2 declaration 0x2a806c0
    void PushBack(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray);
    // XP2 declaration 0x2a805b0
    void PushFront(const GameCore::CivicTypes & kNode);
    // XP2 declaration 0x2a807b0
    void PushFront(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray);
    // No separate body
    void InsertAt(uint, const GameCore::CivicTypes &);
    // No separate body
    void RemoveAt(uint);
    // No separate body
    bool Swap(uint, uint);
    // No separate body
    bool Move(uint, uint);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &) const;
    // XP2 declaration 0x2a80640
    bool operator!=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & rhs) const;
    // XP2 declaration 0x2a8a900
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::TechTypes, 4>
namespace GameCore::Utilities {
class Queue<GameCore::TechTypes, 4> {
private:
    /* template argument T = GameCore::TechTypes */
    /* template argument InlineNodeCount = 4 */
public:
    // XP2 declaration 0x21e5f80
    ~Queue();
    // XP2 declaration 0x2b8f880
    GameCore::Utilities::Queue<GameCore::TechTypes, 4> & operator=(GameCore::Utilities::Queue<GameCore::TechTypes, 4> &&);
    // XP2 declaration 0x21e5dc0
    Queue();
    // XP2 declaration 0x2b596c0
    Queue(const GameCore::TechTypes * pkArray, uint uiSize);
private:
    using NodeArray = Types::InlineVector<GameCore::TechTypes, 4, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4, 51, 0> >::const_iterator;
public:
    // XP2 declaration 0x2b8e300
    const GameCore::TechTypes * GetAt(uint uiIndex) const;
    // XP2 declaration 0x2b925d0
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator Find(const GameCore::TechTypes & cmp) const;
    // XP2 declaration 0x2b8e330
    bool Contains(const GameCore::TechTypes & cmp) const;
    // XP2 declaration 0x2189580
    const GameCore::TechTypes * Front() const;
    // XP2 declaration 0x21e5e10
    GameCore::TechTypes * Front();
    // No separate body
    const GameCore::TechTypes * Back() const;
    // XP2 declaration 0x27eccf0
    uint GetSize() const;
    // XP2 declaration 0x21e5e00
    bool IsEmpty() const;
    // XP2 declaration 0x2b8f6f0
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x2b8f700
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator End() const;
    // XP2 declaration 0x2b8e2d0
    void Clear();
    // XP2 declaration 0x21e5e70
    void PopFront();
    // No separate body
    void PopBack();
    // No separate body
    void Remove(const GameCore::TechTypes *);
    // XP2 declaration 0x21e5df0
    void PushBack(const GameCore::TechTypes & kNode);
    // XP2 declaration 0x2b8e4c0
    void PushBack(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray);
    // XP2 declaration 0x2b8e3b0
    void PushFront(const GameCore::TechTypes & kNode);
    // XP2 declaration 0x2b8e5b0
    void PushFront(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray);
    // No separate body
    void InsertAt(uint, const GameCore::TechTypes &);
    // No separate body
    void RemoveAt(uint);
    // No separate body
    bool Swap(uint, uint);
    // No separate body
    bool Move(uint, uint);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> &) const;
    // XP2 declaration 0x2b8e440
    bool operator!=(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & rhs) const;
    // XP2 declaration 0x2b8f7a0
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>
namespace GameCore::Utilities {
class Queue<GameCore::Unit::Operations::Node, 4> {
private:
    /* template argument T = GameCore::Unit::Operations::Node */
    /* template argument InlineNodeCount = 4 */
public:
    // XP2 declaration 0x2c3eb40
    ~Queue();
    // XP2 declaration 0x2c3ec10
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & operator=(GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &&);
    // XP2 declaration 0x2da6a30
    Queue();
    // No separate body
    Queue(const GameCore::Unit::Operations::Node *, uint);
private:
    using NodeArray = Types::InlineVector<GameCore::Unit::Operations::Node, 4, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4, 51, 0> >::const_iterator;
public:
    // No separate body
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator Find(const GameCore::Unit::Operations::Node &) const;
    // No separate body
    bool Contains(const GameCore::Unit::Operations::Node &) const;
    // No separate body
    const GameCore::Unit::Operations::Node * Back() const;
    // XP2 declaration 0x20e0720
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x20e0730
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator End() const;
    // XP2 declaration 0x21a3a70
    void Clear();
    // No separate body
    void PopBack();
    // No separate body
    void RemoveByValue(const GameCore::Unit::Operations::Node &);
    // No separate body
    void Remove(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &);
    // No separate body
    void PushBack(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &);
    // No separate body
    void PushFront(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &);
    // No separate body
    void InsertAt(uint, const GameCore::Unit::Operations::Node &);
    // No separate body
    void RemoveAt(uint);
    // No separate body
    bool Swap(uint, uint);
    // No separate body
    bool Move(uint, uint);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &) const;
    // No separate body
    bool operator!=(const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &) const;
    // XP2 declaration 0x2da6ad0
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold
