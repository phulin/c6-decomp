#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

template<> class CachedValue<xp2::Type<"FixedPointT<8>">> {
public:
    // XP2 declaration 0x289bdf0
    void Reset();
    // XP2 declaration 0x289be60
    CachedValue();
    // XP2 declaration 0x289c3e0
    bool IsCached() const;
    // XP2 declaration 0x289c3f0
    // DWARF: const FixedPointT<8> & Get() const;
    const xp2::Type<"FixedPointT<8>"> & Get() const;
    // XP2 declaration 0x289c400
    // DWARF: const FixedPointT<8> & Set(const FixedPointT<8> & kValue) const;
    const xp2::Type<"FixedPointT<8>"> & Set(const xp2::Type<"FixedPointT<8>"> & kValue) const;
    // XP2 declaration 0x28b7db0
    // DWARF: CachedValue(GameCore::CachedValue<FixedPointT<8> > &&);
    CachedValue(CachedValue<xp2::Type<"FixedPointT<8>">> &&);
    // XP2 declaration 0x28b7dd0
    // DWARF: GameCore::CachedValue<FixedPointT<8> > & operator=(const GameCore::CachedValue<FixedPointT<8> > &);
    CachedValue<xp2::Type<"FixedPointT<8>">> & operator=(const CachedValue<xp2::Type<"FixedPointT<8>">> &);
    // XP2 declaration 0x28b7e00
    // DWARF: CachedValue(const GameCore::CachedValue<FixedPointT<8> > &);
    CachedValue(const CachedValue<xp2::Type<"FixedPointT<8>">> &);
private:
    xp2::Type<"FixedPointT<8>"> m_Value;  // 0x0
    bool m_bIsCached;  // 0x4
};

} // namespace xp2::GameCore
