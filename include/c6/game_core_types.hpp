#pragma once

#include <cstdint>

namespace GameCore {
struct HashID {
    std::uint32_t ID = UINT32_MAX;
    HashID() = default;
    // Linux XP2 RVA 0x264cca0
    HashID(std::uint32_t id) : ID(id) {}
    // Linux XP2 RVA 0x27807f0
    HashID(std::int32_t id) : ID(static_cast<std::uint32_t>(id)) {}
    // Linux XP2 RVA 0x2d98960
    [[nodiscard]] bool IsValid() const { return ID != UINT32_MAX; }
    // Linux XP2 RVA 0x2817890
    void SetInvalid() { ID = UINT32_MAX; }
    // Linux XP2 RVA 0x270bba0
    operator std::uint32_t() const { return ID; }
};
}

#if 0 // XP2 scaffold
// GameCore::TPlotCoord2<FixedPointT<8> >
namespace GameCore {
struct TPlotCoord2<FixedPointT<8> > {
public:
    /* template argument Component_T = FixedPointT<8> */
    // XP2 declaration 0x2cfbe60
    GameCore::TPlotCoord2<FixedPointT<8> > & operator=(const GameCore::TPlotCoord2<FixedPointT<8> > &);
    // XP2 declaration 0x2cfbc20
    TPlotCoord2();
    // XP2 declaration 0x2cfbe10
    TPlotCoord2(FixedPointT<8> ii, FixedPointT<8> jj);
    // XP2 declaration 0x2cfc510
    bool operator==(const GameCore::TPlotCoord2<FixedPointT<8> > & rhs) const;
    // No separate body
    bool operator!=(const GameCore::TPlotCoord2<FixedPointT<8> > &) const;
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > operator*(GameCore::TPlotCoord2<FixedPointT<8> >) const;
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > operator*(FixedPointT<8>) const;
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > operator+(GameCore::TPlotCoord2<FixedPointT<8> >) const;
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > operator-(GameCore::TPlotCoord2<FixedPointT<8> >) const;
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > & operator*=(const GameCore::TPlotCoord2<FixedPointT<8> > &);
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > & operator*=(FixedPointT<8>);
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > & operator+=(FixedPointT<8>);
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > & operator+=(const GameCore::TPlotCoord2<FixedPointT<8> > &);
    // No separate body
    GameCore::TPlotCoord2<FixedPointT<8> > & operator-=(const GameCore::TPlotCoord2<FixedPointT<8> > &);
    // No separate body
    void set(FixedPointT<8>, FixedPointT<8>);
    // No separate body
    FixedPointT<8> length_sqr() const;
    // No separate body
    operator FixedPointT<8> *();
    // No separate body
    operator const FixedPointT<8> *() const;
    // No separate body
    TFGXInt2<FixedPointT<8> > ToFGX() const;
    FixedPointT<8> x;  // offset 0x0
    FixedPointT<8> y;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::HashID
namespace GameCore {
class HashID {
public:
    uint ID;  // offset 0x0
private:
    enum class  : uint { MAX_INDEX = 2047, INVALID = -1, };
public:
    // No separate body
    HashID();
};
}
#endif // XP2 scaffold
