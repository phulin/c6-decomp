#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariant.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::WorldBuilder {

class ValueEntry {
    ::String::Basic m_szName;
    ::Data::TypedVariant m_kValue;
    bool m_bIsValid;
public:
    // XP2 declaration 0x2d749b0
    ValueEntry();
    // XP2 declaration 0x2d749f0
    ValueEntry(GameCore::WorldBuilder::ValueEntry && rhs);
    // XP2 declaration 0x2d74aa0
    ~ValueEntry();
    // XP2 declaration 0x2d66fa0
    const char * GetName() const;
    // XP2 declaration 0x2d74af0
    void SetName(const char * pszName);
    // XP2 declaration 0x2d40330
    const ::Data::TypedVariant & GetValue() const;
    // XP2 declaration 0x2d74b00
    void SetValue(::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d74b20
    void SetValue(const char * pszString);
    // XP2 declaration 0x2d5cc00
    bool IsValid() const;
    // XP2 declaration 0x2d74b60
    void Clear();
    // XP2 declaration 0x2d74b90
    void Copy(const GameCore::WorldBuilder::ValueEntry & kSrc);
    // XP2 declaration 0x2d74a60
    GameCore::WorldBuilder::ValueEntry & operator=(GameCore::WorldBuilder::ValueEntry && rhs);
private:
    ValueEntry(const GameCore::WorldBuilder::ValueEntry &);
    GameCore::WorldBuilder::ValueEntry & operator=(const GameCore::WorldBuilder::ValueEntry &);
};

} // namespace GameCore::WorldBuilder
