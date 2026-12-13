#pragma once

#if 0 // XP2 scaffold
// GameCore::Optional<FixedPointT<8> >
namespace GameCore {
class Optional<FixedPointT<8> > {
private:
    /* template argument T = FixedPointT<8> */
public:
    // XP2 declaration 0x2128a60
    Optional();
    // No separate body
    Optional(const FixedPointT<8> &);
    // No separate body
    Optional(const std::nullptr_t &);
    // XP2 declaration 0x2129470
    Optional(const GameCore::Optional<FixedPointT<8> > & other);
    // XP2 declaration 0x21297b0
    Optional(GameCore::Optional<FixedPointT<8> > && t);
    // XP2 declaration 0x2d51530
    void Assign(const FixedPointT<8> & t);
    // XP2 declaration 0x21297f0
    void Clear();
    // XP2 declaration 0x1fe73e0
    GameCore::Optional<FixedPointT<8> > & operator=(const FixedPointT<8> & v);
    // No separate body
    GameCore::Optional<FixedPointT<8> > & operator=(std::nullptr_t);
    // XP2 declaration 0x271b7a0
    GameCore::Optional<FixedPointT<8> > & operator=(const GameCore::Optional<FixedPointT<8> > & rhs);
    // XP2 declaration 0x2129870
    GameCore::Optional<FixedPointT<8> > & operator=(GameCore::Optional<FixedPointT<8> > && other);
    // No separate body
    operator bool() const;
    // No separate body
    bool operator!() const;
    // XP2 declaration 0x1fe73b0
    const FixedPointT<8> & Get() const;
    // No separate body
    FixedPointT<8> & Get();
    // XP2 declaration 0x1fe7380
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    FixedPointT<8> m_Value;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<GameCore::GameSummary::DataPoint>
namespace GameCore {
class Optional<GameCore::GameSummary::DataPoint> {
private:
    /* template argument T = GameCore::GameSummary::DataPoint */
public:
    // No separate body
    Optional();
    // XP2 declaration 0x2d373c0
    Optional(const GameCore::GameSummary::DataPoint & t);
    // No separate body
    Optional(const std::nullptr_t &);
    // XP2 declaration 0x2a29e90
    Optional(const GameCore::Optional<GameCore::GameSummary::DataPoint> & other);
    // XP2 declaration 0x2d387f0
    Optional(GameCore::Optional<GameCore::GameSummary::DataPoint> && t);
    // No separate body
    void Assign(const GameCore::GameSummary::DataPoint &);
    // XP2 declaration 0x2d38870
    void Clear();
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataPoint> & operator=(const GameCore::GameSummary::DataPoint &);
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataPoint> & operator=(std::nullptr_t);
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataPoint> & operator=(const GameCore::Optional<GameCore::GameSummary::DataPoint> &);
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataPoint> & operator=(GameCore::Optional<GameCore::GameSummary::DataPoint> &&);
    // No separate body
    operator bool() const;
    // No separate body
    bool operator!() const;
    // XP2 declaration 0x2a25d00
    const GameCore::GameSummary::DataPoint & Get() const;
    // XP2 declaration 0x2d37e40
    GameCore::GameSummary::DataPoint & Get();
    // XP2 declaration 0x2a25cf0
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    GameCore::GameSummary::DataPoint m_Value;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<GameCore::GameSummary::DataSet>
namespace GameCore {
class Optional<GameCore::GameSummary::DataSet> {
private:
    /* template argument T = GameCore::GameSummary::DataSet */
public:
    // XP2 declaration 0x2a26690
    ~Optional();
    // No separate body
    Optional();
    // XP2 declaration 0x2d37460
    Optional(const GameCore::GameSummary::DataSet & t);
    // No separate body
    Optional(const std::nullptr_t &);
    // XP2 declaration 0x2a2ad60
    Optional(const GameCore::Optional<GameCore::GameSummary::DataSet> & other);
    // XP2 declaration 0x2d38bf0
    Optional(GameCore::Optional<GameCore::GameSummary::DataSet> && t);
    // No separate body
    void Assign(const GameCore::GameSummary::DataSet &);
    // XP2 declaration 0x2d38c70
    void Clear();
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataSet> & operator=(const GameCore::GameSummary::DataSet &);
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataSet> & operator=(std::nullptr_t);
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataSet> & operator=(const GameCore::Optional<GameCore::GameSummary::DataSet> &);
    // No separate body
    GameCore::Optional<GameCore::GameSummary::DataSet> & operator=(GameCore::Optional<GameCore::GameSummary::DataSet> &&);
    // No separate body
    operator bool() const;
    // No separate body
    bool operator!() const;
    // XP2 declaration 0x2a25de0
    const GameCore::GameSummary::DataSet & Get() const;
    // XP2 declaration 0x2d37e80
    GameCore::GameSummary::DataSet & Get();
    // XP2 declaration 0x2a25dd0
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    GameCore::GameSummary::DataSet m_Value;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >
namespace GameCore {
class Optional<String::BasicT<String::BasicStringAlloc, ASCII> > {
private:
    /* template argument T = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> */
public:
    // XP2 declaration 0x2278020
    ~Optional();
    // XP2 declaration 0x2278010
    Optional();
    // No separate body
    Optional(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);
    // No separate body
    Optional(const std::nullptr_t &);
    // No separate body
    Optional(const GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > &);
    // No separate body
    Optional(GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > &&);
    // No separate body
    void Assign(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);
    // XP2 declaration 0x221f9a0
    void Clear();
    // XP2 declaration 0x221f980
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & v);
    // No separate body
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(std::nullptr_t);
    // No separate body
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(const GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > &);
    // No separate body
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > &&);
    // XP2 declaration 0x231abf0
    operator bool() const;
    // No separate body
    bool operator!() const;
    // XP2 declaration 0x1fe7280
    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Get() const;
    // No separate body
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Get();
    // XP2 declaration 0x1fe7270
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> m_Value;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<bool>
namespace GameCore {
class Optional<bool> {
private:
    /* template argument T = bool */
public:
    // XP2 declaration 0x2278e90
    Optional();
    // XP2 declaration 0x2224a40
    Optional(const bool & t);
    // XP2 declaration 0x2224a30
    Optional(const std::nullptr_t & t);
    // XP2 declaration 0x21c14c0
    Optional(const GameCore::Optional<bool> & other);
    // No separate body
    Optional(GameCore::Optional<bool> &&);
    // No separate body
    void Assign(const bool &);
    // No separate body
    void Clear();
    // No separate body
    GameCore::Optional<bool> & operator=(const bool &);
    // No separate body
    GameCore::Optional<bool> & operator=(std::nullptr_t);
    // XP2 declaration 0x22793a0
    GameCore::Optional<bool> & operator=(const GameCore::Optional<bool> & rhs);
    // No separate body
    GameCore::Optional<bool> & operator=(GameCore::Optional<bool> &&);
    // XP2 declaration 0x2a3e360
    operator bool() const;
    // XP2 declaration 0x26f91c0
    bool operator!() const;
    // No separate body
    const bool & Get() const;
    // XP2 declaration 0x21c1440
    bool & Get();
    // XP2 declaration 0x21c1430
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    bool m_Value;  // offset 0x1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<float>
namespace GameCore {
class Optional<float> {
private:
    /* template argument T = float */
public:
    // XP2 declaration 0x227d0e0
    Optional();
    // XP2 declaration 0x2239870
    Optional(const float & t);
    // XP2 declaration 0x2239860
    Optional(const std::nullptr_t & t);
    // XP2 declaration 0x243d0a0
    Optional(const GameCore::Optional<float> & other);
    // No separate body
    Optional(GameCore::Optional<float> &&);
    // No separate body
    void Assign(const float &);
    // No separate body
    void Clear();
    // No separate body
    GameCore::Optional<float> & operator=(const float &);
    // No separate body
    GameCore::Optional<float> & operator=(std::nullptr_t);
    // XP2 declaration 0x227d140
    GameCore::Optional<float> & operator=(const GameCore::Optional<float> & rhs);
    // No separate body
    GameCore::Optional<float> & operator=(GameCore::Optional<float> &&);
    // No separate body
    operator bool() const;
    // No separate body
    bool operator!() const;
    // No separate body
    const float & Get() const;
    // XP2 declaration 0x242d360
    float & Get();
    // XP2 declaration 0x242d350
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    float m_Value;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<int>
namespace GameCore {
class Optional<int> {
private:
    /* template argument T = int */
public:
    // XP2 declaration 0x2278920
    Optional();
    // XP2 declaration 0x2222690
    Optional(const int & t);
    // XP2 declaration 0x2222680
    Optional(const std::nullptr_t & t);
    // XP2 declaration 0x1fe6cb0
    Optional(const GameCore::Optional<int> & other);
    // No separate body
    Optional(GameCore::Optional<int> &&);
    // XP2 declaration 0x2d37350
    void Assign(const int & t);
    // XP2 declaration 0x2d388e0
    void Clear();
    // XP2 declaration 0x2cc3250
    GameCore::Optional<int> & operator=(const int & v);
    // No separate body
    GameCore::Optional<int> & operator=(std::nullptr_t);
    // XP2 declaration 0x22789b0
    GameCore::Optional<int> & operator=(const GameCore::Optional<int> & rhs);
    // XP2 declaration 0x2d388c0
    GameCore::Optional<int> & operator=(GameCore::Optional<int> && other);
    // XP2 declaration 0x29d3f90
    operator bool() const;
    // No separate body
    bool operator!() const;
    // XP2 declaration 0x2a25d10
    const int & Get() const;
    // XP2 declaration 0x1fe27c0
    int & Get();
    // XP2 declaration 0x1fe27a0
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    int m_Value;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >
namespace GameCore {
class Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > {
private:
    /* template argument T = std::__1::pair<int, GameCore::GameSummary::DataPoint *> */
public:
    // No separate body
    Optional();
    // XP2 declaration 0x2d37e50
    Optional(const std::__1::pair<int, GameCore::GameSummary::DataPoint *> & t);
    // XP2 declaration 0x2d37e60
    Optional(const std::nullptr_t & t);
    // No separate body
    Optional(const GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > &);
    // No separate body
    Optional(GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > &&);
    // No separate body
    void Assign(const std::__1::pair<int, GameCore::GameSummary::DataPoint *> &);
    // No separate body
    void Clear();
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > & operator=(const std::__1::pair<int, GameCore::GameSummary::DataPoint *> &);
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > & operator=(std::nullptr_t);
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > & operator=(const GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > &);
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > & operator=(GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > &&);
    // No separate body
    operator bool() const;
    // No separate body
    bool operator!() const;
    // No separate body
    const std::__1::pair<int, GameCore::GameSummary::DataPoint *> & Get() const;
    // XP2 declaration 0x2cc3240
    std::__1::pair<int, GameCore::GameSummary::DataPoint *> & Get();
    // XP2 declaration 0x2cc3230
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    std::__1::pair<int, GameCore::GameSummary::DataPoint *> m_Value;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >
namespace GameCore {
class Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > {
private:
    /* template argument T = std::__1::pair<int, GameCore::GameSummary::DataSet *> */
public:
    // No separate body
    Optional();
    // XP2 declaration 0x2d37e90
    Optional(const std::__1::pair<int, GameCore::GameSummary::DataSet *> & t);
    // XP2 declaration 0x2d37ea0
    Optional(const std::nullptr_t & t);
    // No separate body
    Optional(const GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > &);
    // No separate body
    Optional(GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > &&);
    // No separate body
    void Assign(const std::__1::pair<int, GameCore::GameSummary::DataSet *> &);
    // No separate body
    void Clear();
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > & operator=(const std::__1::pair<int, GameCore::GameSummary::DataSet *> &);
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > & operator=(std::nullptr_t);
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > & operator=(const GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > &);
    // No separate body
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > & operator=(GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > &&);
    // No separate body
    operator bool() const;
    // No separate body
    bool operator!() const;
    // No separate body
    const std::__1::pair<int, GameCore::GameSummary::DataSet *> & Get() const;
    // XP2 declaration 0x2cc3270
    std::__1::pair<int, GameCore::GameSummary::DataSet *> & Get();
    // XP2 declaration 0x2cc3260
    bool IsValid() const;
private:
    bool m_bIsValid;  // offset 0x0
    std::__1::pair<int, GameCore::GameSummary::DataSet *> m_Value;  // offset 0x8
};
}
#endif // XP2 scaffold
