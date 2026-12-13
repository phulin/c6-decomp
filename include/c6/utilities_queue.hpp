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
