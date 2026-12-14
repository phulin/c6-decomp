#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder {

class ValueEntry {
public:
    // XP2 declaration 0x2d40330
    // DWARF: const Data::TypedVariant & GetValue() const;
    const xp2::Type<"Data::TypedVariant"> & GetValue() const;
    // XP2 declaration 0x2d5cc00
    bool IsValid() const;
    // XP2 declaration 0x2d66fa0
    const char * GetName() const;
    // XP2 declaration 0x2d749b0
    ValueEntry();
    // XP2 declaration 0x2d749f0
    ValueEntry(GameCore::WorldBuilder::ValueEntry && rhs);
    // XP2 declaration 0x2d74a60
    GameCore::WorldBuilder::ValueEntry & operator=(GameCore::WorldBuilder::ValueEntry && rhs);
    // XP2 declaration 0x2d74aa0
    ~ValueEntry();
    // XP2 declaration 0x2d74af0
    void SetName(const char * pszName);
    // XP2 declaration 0x2d74b00
    // DWARF: void SetValue(Data::TypedVariant && kValue);
    void SetValue(xp2::Type<"Data::TypedVariant"> && kValue);
    // XP2 declaration 0x2d74b20
    void SetValue(const char * pszString);
    // XP2 declaration 0x2d74b60
    void Clear();
    // XP2 declaration 0x2d74b90
    void Copy(const GameCore::WorldBuilder::ValueEntry & kSrc);
private:
    String::Basic m_szName;  // 0x0
    xp2::Type<"Data::TypedVariant"> m_kValue;  // 0x8
    bool m_bIsValid;  // 0x20
};

} // namespace xp2::GameCore::WorldBuilder
