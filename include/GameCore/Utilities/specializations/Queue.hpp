#pragma once

#include "xp2/types.hpp"
#include "GameCore/Utilities/queue.hpp"

namespace GameCore::Utilities {

template<> class Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> {
public:
    // XP2 declaration 0x1fe6b90
    bool IsEmpty() const;
    // XP2 declaration 0x1fe6ef0
    GameCore::City::BuildQueueNode * Front();
    // XP2 declaration 0x1fe71d0
    const GameCore::City::BuildQueueNode * Front() const;
    // XP2 declaration 0x270baf0
    unsigned int GetSize() const;
    // XP2 declaration 0x270bb00
    const GameCore::City::BuildQueueNode * GetAt(unsigned int uiIndex) const;
    // XP2 declaration 0x270bbd0
    Queue();
    // XP2 declaration 0x270bcb0
    // DWARF: GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> & operator=(const GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> &);
    Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> & operator=(const Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> &);
    // XP2 declaration 0x270d590
    ~Queue();
    // XP2 declaration 0x285ed30
    void PushBack(const GameCore::City::BuildQueueNode & kNode);
    // XP2 declaration 0x285f3d0
    void PopFront();
    // XP2 declaration 0x285f460
    void PushFront(const GameCore::City::BuildQueueNode & kNode);
    // XP2 declaration 0x285f500
    void Clear();
    // XP2 declaration 0x285fea0
    void InsertAt(unsigned int uiLocation, const GameCore::City::BuildQueueNode & kNode);
    // XP2 declaration 0x285ff50
    bool Swap(unsigned int uiLocation1, unsigned int uiLocation2);
    // XP2 declaration 0x285fff0
    bool Move(unsigned int uiFromLocation, unsigned int uiToLocation);
    // XP2 declaration 0x2860110
    void RemoveAt(unsigned int uiLocation);
    // XP2 declaration 0x2860190
    void PopBack();
    // XP2 declaration 0x28606c0
    // DWARF: GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator Begin() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator"> Begin() const;
    // XP2 declaration 0x28606d0
    // DWARF: GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator End() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator"> End() const;
    // XP2 declaration 0x28608c0
    // DWARF: GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> & operator=(GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> &&);
    Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> & operator=(Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> &&);
private:
    xp2::Type<"GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArray"> m_kNodes;  // 0x0
};

template<> class Queue<xp2::Type<"GameCore::CivicTypes, 4">> {
public:
    // XP2 declaration 0x2036540
    const GameCore::CivicTypes * Front() const;
    // XP2 declaration 0x203b970
    void PushBack(const GameCore::CivicTypes & kNode);
    // XP2 declaration 0x21dfdf0
    Queue();
    // XP2 declaration 0x21dfe20
    bool IsEmpty() const;
    // XP2 declaration 0x21dfe30
    GameCore::CivicTypes * Front();
    // XP2 declaration 0x21dfe90
    void PopFront();
    // XP2 declaration 0x21dffa0
    ~Queue();
    // XP2 declaration 0x27cb440
    unsigned int GetSize() const;
    // XP2 declaration 0x2a80190
    void Clear();
    // XP2 declaration 0x2a80500
    const GameCore::CivicTypes * GetAt(unsigned int uiIndex) const;
    // XP2 declaration 0x2a80530
    bool Contains(const GameCore::CivicTypes & cmp) const;
    // XP2 declaration 0x2a805b0
    void PushFront(const GameCore::CivicTypes & kNode);
    // XP2 declaration 0x2a80640
    // DWARF: bool operator!=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & rhs) const;
    bool operator!=(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> & rhs) const;
    // XP2 declaration 0x2a806c0
    // DWARF: void PushBack(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray);
    void PushBack(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> & kArray);
    // XP2 declaration 0x2a807b0
    // DWARF: void PushFront(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray);
    void PushFront(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> & kArray);
    // XP2 declaration 0x2a8a850
    // DWARF: GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator Begin() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator"> Begin() const;
    // XP2 declaration 0x2a8a860
    // DWARF: GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator End() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator"> End() const;
    // XP2 declaration 0x2a8a900
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2a8a9e0
    // DWARF: GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & operator=(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &&);
    Queue<xp2::Type<"GameCore::CivicTypes, 4">> & operator=(Queue<xp2::Type<"GameCore::CivicTypes, 4">> &&);
    // XP2 declaration 0x2a98820
    // DWARF: GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & operator=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &);
    Queue<xp2::Type<"GameCore::CivicTypes, 4">> & operator=(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> &);
    // XP2 declaration 0x2a9a1e0
    // DWARF: GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator Find(const GameCore::CivicTypes & cmp) const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator"> Find(const GameCore::CivicTypes & cmp) const;
    // XP2 declaration 0x2b59710
    Queue(const GameCore::CivicTypes * pkArray, unsigned int uiSize);
private:
    xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArray"> m_kNodes;  // 0x0
};

template<> class Queue<xp2::Type<"GameCore::TechTypes, 4">> {
public:
    // XP2 declaration 0x2189580
    const GameCore::TechTypes * Front() const;
    // XP2 declaration 0x21e5dc0
    Queue();
    // XP2 declaration 0x21e5df0
    void PushBack(const GameCore::TechTypes & kNode);
    // XP2 declaration 0x21e5e00
    bool IsEmpty() const;
    // XP2 declaration 0x21e5e10
    GameCore::TechTypes * Front();
    // XP2 declaration 0x21e5e70
    void PopFront();
    // XP2 declaration 0x21e5f80
    ~Queue();
    // XP2 declaration 0x27eccf0
    unsigned int GetSize() const;
    // XP2 declaration 0x2b596c0
    Queue(const GameCore::TechTypes * pkArray, unsigned int uiSize);
    // XP2 declaration 0x2b8e2d0
    void Clear();
    // XP2 declaration 0x2b8e300
    const GameCore::TechTypes * GetAt(unsigned int uiIndex) const;
    // XP2 declaration 0x2b8e330
    bool Contains(const GameCore::TechTypes & cmp) const;
    // XP2 declaration 0x2b8e3b0
    void PushFront(const GameCore::TechTypes & kNode);
    // XP2 declaration 0x2b8e440
    // DWARF: bool operator!=(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & rhs) const;
    bool operator!=(const Queue<xp2::Type<"GameCore::TechTypes, 4">> & rhs) const;
    // XP2 declaration 0x2b8e4c0
    // DWARF: void PushBack(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray);
    void PushBack(const Queue<xp2::Type<"GameCore::TechTypes, 4">> & kArray);
    // XP2 declaration 0x2b8e5b0
    // DWARF: void PushFront(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray);
    void PushFront(const Queue<xp2::Type<"GameCore::TechTypes, 4">> & kArray);
    // XP2 declaration 0x2b8f6f0
    // DWARF: GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator Begin() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator"> Begin() const;
    // XP2 declaration 0x2b8f700
    // DWARF: GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator End() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator"> End() const;
    // XP2 declaration 0x2b8f7a0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2b8f880
    // DWARF: GameCore::Utilities::Queue<GameCore::TechTypes, 4> & operator=(GameCore::Utilities::Queue<GameCore::TechTypes, 4> &&);
    Queue<xp2::Type<"GameCore::TechTypes, 4">> & operator=(Queue<xp2::Type<"GameCore::TechTypes, 4">> &&);
    // XP2 declaration 0x2b925d0
    // DWARF: GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator Find(const GameCore::TechTypes & cmp) const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator"> Find(const GameCore::TechTypes & cmp) const;
private:
    xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArray"> m_kNodes;  // 0x0
};

template<> class Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> {
public:
    // XP2 declaration 0x20e0720
    // DWARF: GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator Begin() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator"> Begin() const;
    // XP2 declaration 0x20e0730
    // DWARF: GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator End() const;
    xp2::Type<"GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator"> End() const;
    // XP2 declaration 0x21a3a70
    void Clear();
    // XP2 declaration 0x2c3eb40
    ~Queue();
    // XP2 declaration 0x2c3ec10
    // DWARF: GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & operator=(GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &&);
    Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> & operator=(Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> &&);
    // XP2 declaration 0x2da6a30
    Queue();
    // XP2 declaration 0x2da6ad0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArray"> m_kNodes;  // 0x0
};

} // namespace GameCore::Utilities
