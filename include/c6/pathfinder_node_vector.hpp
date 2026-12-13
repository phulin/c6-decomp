#pragma once

#if 0 // XP2 scaffold
// GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >
namespace GameCore::Pathfinder {
class NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> > : public Types::LinearAlloc::Default<1, 0> {
private:
    /* template argument T = GameCore::Pathfinder::PackedCoord */
    /* template argument BUFFER_ELEMENTS = 6 */
    /* template argument LINEAR_ALLOCATOR = Types::LinearAlloc::Default<1, 0> */
    using INLINE_LINEAR_BLOCK = Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6>;
    using LINEAR_BLOCK = Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord>;
    using THIS_TYPE = GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >;
    using iterator = GameCore::Pathfinder::PackedCoord *;
public:
    // XP2 declaration 0x2a527a0
    NodeVector();
    // No separate body
    NodeVector(const Types::LinearAlloc::Default<1, 0> &);
    // No separate body
    NodeVector(unsigned int);
    // No separate body
    NodeVector(unsigned int, const Types::LinearAlloc::Default<1, 0> &);
    // No separate body
    NodeVector(unsigned int, const GameCore::Pathfinder::PackedCoord &);
    // No separate body
    NodeVector(unsigned int, const GameCore::Pathfinder::PackedCoord &, const Types::LinearAlloc::Default<1, 0> &);
    // No separate body
    NodeVector(const GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE &);
    // No separate body
    NodeVector(GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE &&);
    // No separate body
    NodeVector(const GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE &, const Types::LinearAlloc::Default<1, 0> &);
    // XP2 declaration 0x2a54610
    ~NodeVector();
    // No separate body
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE & operator=(const GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE &);
    // No separate body
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE & operator=(GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::THIS_TYPE &&);
    // No separate body
    Types::ArrayWrapper<GameCore::Pathfinder::PackedCoord> to_array();
    // No separate body
    Types::ArrayWrapper<const GameCore::Pathfinder::PackedCoord> to_array() const;
    // No separate body
    Types::ArrayWrapper<const GameCore::Pathfinder::PackedCoord> to_carray() const;
    // No separate body
    Types::ArrayWrapper<const GameCore::Pathfinder::PackedCoord> to_carray(uint) const;
    // No separate body
    Types::ArrayWrapper<const GameCore::Pathfinder::PackedCoord> to_carray(uint, uint) const;
    // No separate body
    void reserve(size_t);
    // No separate body
    void resize(size_t);
    // No separate body
    void resize(unsigned int, const GameCore::Pathfinder::PackedCoord &);
    // No separate body
    void assign(unsigned int, const GameCore::Pathfinder::PackedCoord &);
    // No separate body
    void assign_impl(unsigned int, const GameCore::Pathfinder::PackedCoord &, std::__1::true_type);
    // No separate body
    void assign_impl(unsigned int, const GameCore::Pathfinder::PackedCoord &, std::__1::false_type);
    // No separate body
    unsigned int push_back();
    // No separate body
    unsigned int push_back(const GameCore::Pathfinder::PackedCoord &);
    // XP2 declaration 0x2a52ac0
    unsigned int push_back(GameCore::Pathfinder::PackedCoord && kVal);
    // No separate body
    void push_back(const GameCore::Pathfinder::PackedCoord *, unsigned int);
    // No separate body
    void push_back_copy(const GameCore::Pathfinder::PackedCoord &, unsigned int);
    // No separate body
    void pop_back();
    // XP2 declaration 0x2a52930
    void clear();
    // No separate body
    void deallocate();
    // No separate body
    GameCore::Pathfinder::PackedCoord & emplace_back();
    // No separate body
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::iterator erase(GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::iterator);
    // No separate body
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::iterator erase(GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::iterator, GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::iterator);
    // No separate body
    const GameCore::Pathfinder::PackedCoord & operator[](size_t) const;
    // XP2 declaration 0x2a52590
    GameCore::Pathfinder::PackedCoord & operator[](size_t i);
    // No separate body
    const GameCore::Pathfinder::PackedCoord & at(size_t) const;
    // No separate body
    GameCore::Pathfinder::PackedCoord & at(size_t);
    // No separate body
    GameCore::Pathfinder::PackedCoord & front();
    // No separate body
    GameCore::Pathfinder::PackedCoord & back();
    // No separate body
    const GameCore::Pathfinder::PackedCoord & front() const;
    // No separate body
    const GameCore::Pathfinder::PackedCoord & back() const;
    // No separate body
    bool empty() const;
    // XP2 declaration 0x2a52580
    unsigned int size() const;
    // No separate body
    unsigned int capacity() const;
    // No separate body
    GameCore::Pathfinder::PackedCoord * get_iterator(unsigned int) const;
    // No separate body
    const GameCore::Pathfinder::PackedCoord * get_iterator_const(unsigned int) const;
    // No separate body
    GameCore::Pathfinder::PackedCoord * begin();
    // No separate body
    GameCore::Pathfinder::PackedCoord * end();
    // No separate body
    const GameCore::Pathfinder::PackedCoord * begin() const;
    // No separate body
    const GameCore::Pathfinder::PackedCoord * end() const;
    // No separate body
    const GameCore::Pathfinder::PackedCoord * cbegin() const;
    // No separate body
    const GameCore::Pathfinder::PackedCoord * cend() const;
    // No separate body
    const GameCore::Pathfinder::PackedCoord * data() const;
    // No separate body
    GameCore::Pathfinder::PackedCoord * data();
protected:
    // XP2 declaration 0x2a52b50
    void RequestLinearBlock(unsigned int nRequested, bool bExactAmount);
    // No separate body
    void RequestAndAppendLinearBlock(unsigned int, const GameCore::Pathfinder::PackedCoord &, bool);
    // XP2 declaration 0x2a52810
    void Destroy(GameCore::Pathfinder::PackedCoord * pElements, unsigned int nElements);
    // No separate body
    void push_back_rvalue(GameCore::Pathfinder::PackedCoord *, unsigned int);
    GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::INLINE_LINEAR_BLOCK m_kBlock;  // offset 0x0
};
}
#endif // XP2 scaffold
