#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

template<> class Optional<xp2::Type<"FixedPointT<8>">> {
public:
    // XP2 declaration 0x1fe7380
    bool IsValid() const;
    // XP2 declaration 0x1fe73b0
    // DWARF: const FixedPointT<8> & Get() const;
    const xp2::Type<"FixedPointT<8>"> & Get() const;
    // XP2 declaration 0x1fe73e0
    // DWARF: GameCore::Optional<FixedPointT<8> > & operator=(const FixedPointT<8> & v);
    Optional<xp2::Type<"FixedPointT<8>">> & operator=(const xp2::Type<"FixedPointT<8>"> & v);
    // XP2 declaration 0x2128a60
    Optional();
    // XP2 declaration 0x2129470
    // DWARF: Optional(const GameCore::Optional<FixedPointT<8> > & other);
    Optional(const Optional<xp2::Type<"FixedPointT<8>">> & other);
    // XP2 declaration 0x21297b0
    // DWARF: Optional(GameCore::Optional<FixedPointT<8> > && t);
    Optional(Optional<xp2::Type<"FixedPointT<8>">> && t);
    // XP2 declaration 0x21297f0
    void Clear();
    // XP2 declaration 0x2129870
    // DWARF: GameCore::Optional<FixedPointT<8> > & operator=(GameCore::Optional<FixedPointT<8> > && other);
    Optional<xp2::Type<"FixedPointT<8>">> & operator=(Optional<xp2::Type<"FixedPointT<8>">> && other);
    // XP2 declaration 0x271b7a0
    // DWARF: GameCore::Optional<FixedPointT<8> > & operator=(const GameCore::Optional<FixedPointT<8> > & rhs);
    Optional<xp2::Type<"FixedPointT<8>">> & operator=(const Optional<xp2::Type<"FixedPointT<8>">> & rhs);
    // XP2 declaration 0x2d51530
    // DWARF: void Assign(const FixedPointT<8> & t);
    void Assign(const xp2::Type<"FixedPointT<8>"> & t);
private:
    bool m_bIsValid;  // 0x0
    xp2::Type<"FixedPointT<8>"> m_Value;  // 0x4
};

template<> class Optional<xp2::Type<"GameCore::GameSummary::DataPoint">> {
public:
    // XP2 declaration 0x2a25cf0
    bool IsValid() const;
    // XP2 declaration 0x2a25d00
    const GameCore::GameSummary::DataPoint & Get() const;
    // XP2 declaration 0x2a29e90
    // DWARF: Optional(const GameCore::Optional<GameCore::GameSummary::DataPoint> & other);
    Optional(const Optional<xp2::Type<"GameCore::GameSummary::DataPoint">> & other);
    // XP2 declaration 0x2d373c0
    Optional(const GameCore::GameSummary::DataPoint & t);
    // XP2 declaration 0x2d37e40
    GameCore::GameSummary::DataPoint & Get();
    // XP2 declaration 0x2d387f0
    // DWARF: Optional(GameCore::Optional<GameCore::GameSummary::DataPoint> && t);
    Optional(Optional<xp2::Type<"GameCore::GameSummary::DataPoint">> && t);
    // XP2 declaration 0x2d38870
    void Clear();
private:
    bool m_bIsValid;  // 0x0
    xp2::Type<"GameCore::GameSummary::DataPoint"> m_Value;  // 0x8
};

template<> class Optional<xp2::Type<"GameCore::GameSummary::DataSet">> {
public:
    // XP2 declaration 0x2a25dd0
    bool IsValid() const;
    // XP2 declaration 0x2a25de0
    const GameCore::GameSummary::DataSet & Get() const;
    // XP2 declaration 0x2a26690
    ~Optional();
    // XP2 declaration 0x2a2ad60
    // DWARF: Optional(const GameCore::Optional<GameCore::GameSummary::DataSet> & other);
    Optional(const Optional<xp2::Type<"GameCore::GameSummary::DataSet">> & other);
    // XP2 declaration 0x2d37460
    Optional(const GameCore::GameSummary::DataSet & t);
    // XP2 declaration 0x2d37e80
    GameCore::GameSummary::DataSet & Get();
    // XP2 declaration 0x2d38bf0
    // DWARF: Optional(GameCore::Optional<GameCore::GameSummary::DataSet> && t);
    Optional(Optional<xp2::Type<"GameCore::GameSummary::DataSet">> && t);
    // XP2 declaration 0x2d38c70
    void Clear();
private:
    bool m_bIsValid;  // 0x0
    xp2::Type<"GameCore::GameSummary::DataSet"> m_Value;  // 0x8
};

template<> class Optional<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> {
public:
    // XP2 declaration 0x1fe7270
    bool IsValid() const;
    // XP2 declaration 0x1fe7280
    // DWARF: const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & Get() const;
    const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & Get() const;
    // XP2 declaration 0x221f980
    // DWARF: GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > & operator=(const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> & v);
    Optional<xp2::Type<"String::BasicT<String::BasicStringAlloc, ASCII>">> & operator=(const xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> & v);
    // XP2 declaration 0x221f9a0
    void Clear();
    // XP2 declaration 0x2278010
    Optional();
    // XP2 declaration 0x2278020
    ~Optional();
    // XP2 declaration 0x231abf0
    operator bool() const;
private:
    bool m_bIsValid;  // 0x0
    xp2::Type<"String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"> m_Value;  // 0x8
};

template<> class Optional<xp2::Type<"bool">> {
public:
    // XP2 declaration 0x21c1430
    bool IsValid() const;
    // XP2 declaration 0x21c1440
    bool & Get();
    // XP2 declaration 0x21c14c0
    // DWARF: Optional(const GameCore::Optional<bool> & other);
    Optional(const Optional<xp2::Type<"bool">> & other);
    // XP2 declaration 0x2224a30
    // DWARF: Optional(const std::nullptr_t & t);
    Optional(const xp2::Type<"std::nullptr_t"> & t);
    // XP2 declaration 0x2224a40
    Optional(const bool & t);
    // XP2 declaration 0x2278e90
    Optional();
    // XP2 declaration 0x22793a0
    // DWARF: GameCore::Optional<bool> & operator=(const GameCore::Optional<bool> & rhs);
    Optional<xp2::Type<"bool">> & operator=(const Optional<xp2::Type<"bool">> & rhs);
    // XP2 declaration 0x26f91c0
    bool operator!() const;
    // XP2 declaration 0x2a3e360
    operator bool() const;
private:
    bool m_bIsValid;  // 0x0
    bool m_Value;  // 0x1
};

template<> class Optional<xp2::Type<"float">> {
public:
    // XP2 declaration 0x2239860
    // DWARF: Optional(const std::nullptr_t & t);
    Optional(const xp2::Type<"std::nullptr_t"> & t);
    // XP2 declaration 0x2239870
    Optional(const float & t);
    // XP2 declaration 0x227d0e0
    Optional();
    // XP2 declaration 0x227d140
    // DWARF: GameCore::Optional<float> & operator=(const GameCore::Optional<float> & rhs);
    Optional<xp2::Type<"float">> & operator=(const Optional<xp2::Type<"float">> & rhs);
    // XP2 declaration 0x242d350
    bool IsValid() const;
    // XP2 declaration 0x242d360
    float & Get();
    // XP2 declaration 0x243d0a0
    // DWARF: Optional(const GameCore::Optional<float> & other);
    Optional(const Optional<xp2::Type<"float">> & other);
private:
    bool m_bIsValid;  // 0x0
    float m_Value;  // 0x4
};

template<> class Optional<xp2::Type<"int">> {
public:
    // XP2 declaration 0x1fe27a0
    bool IsValid() const;
    // XP2 declaration 0x1fe27c0
    int & Get();
    // XP2 declaration 0x1fe6cb0
    // DWARF: Optional(const GameCore::Optional<int> & other);
    Optional(const Optional<xp2::Type<"int">> & other);
    // XP2 declaration 0x2222680
    // DWARF: Optional(const std::nullptr_t & t);
    Optional(const xp2::Type<"std::nullptr_t"> & t);
    // XP2 declaration 0x2222690
    Optional(const int & t);
    // XP2 declaration 0x2278920
    Optional();
    // XP2 declaration 0x22789b0
    // DWARF: GameCore::Optional<int> & operator=(const GameCore::Optional<int> & rhs);
    Optional<xp2::Type<"int">> & operator=(const Optional<xp2::Type<"int">> & rhs);
    // XP2 declaration 0x29d3f90
    operator bool() const;
    // XP2 declaration 0x2a25d10
    const int & Get() const;
    // XP2 declaration 0x2cc3250
    // DWARF: GameCore::Optional<int> & operator=(const int & v);
    Optional<xp2::Type<"int">> & operator=(const int & v);
    // XP2 declaration 0x2d37350
    void Assign(const int & t);
    // XP2 declaration 0x2d388c0
    // DWARF: GameCore::Optional<int> & operator=(GameCore::Optional<int> && other);
    Optional<xp2::Type<"int">> & operator=(Optional<xp2::Type<"int">> && other);
    // XP2 declaration 0x2d388e0
    void Clear();
private:
    bool m_bIsValid;  // 0x0
    int m_Value;  // 0x4
};

template<> class Optional<xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataPoint *>">> {
public:
    // XP2 declaration 0x2cc3230
    bool IsValid() const;
    // XP2 declaration 0x2cc3240
    // DWARF: std::__1::pair<int, GameCore::GameSummary::DataPoint *> & Get();
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataPoint *>"> & Get();
    // XP2 declaration 0x2d37e50
    // DWARF: Optional(const std::__1::pair<int, GameCore::GameSummary::DataPoint *> & t);
    Optional(const xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataPoint *>"> & t);
    // XP2 declaration 0x2d37e60
    // DWARF: Optional(const std::nullptr_t & t);
    Optional(const xp2::Type<"std::nullptr_t"> & t);
private:
    bool m_bIsValid;  // 0x0
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataPoint *>"> m_Value;  // 0x8
};

template<> class Optional<xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataSet *>">> {
public:
    // XP2 declaration 0x2cc3260
    bool IsValid() const;
    // XP2 declaration 0x2cc3270
    // DWARF: std::__1::pair<int, GameCore::GameSummary::DataSet *> & Get();
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataSet *>"> & Get();
    // XP2 declaration 0x2d37e90
    // DWARF: Optional(const std::__1::pair<int, GameCore::GameSummary::DataSet *> & t);
    Optional(const xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataSet *>"> & t);
    // XP2 declaration 0x2d37ea0
    // DWARF: Optional(const std::nullptr_t & t);
    Optional(const xp2::Type<"std::nullptr_t"> & t);
private:
    bool m_bIsValid;  // 0x0
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataSet *>"> m_Value;  // 0x8
};

} // namespace xp2::GameCore
