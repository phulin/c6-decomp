#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Value
namespace GameCore::Reporting {
class Value {
public:
    // XP2 declaration 0x2d4c920
    ~Value();
    // XP2 declaration 0x2d4c970
    Value(uint key, bool bValue);
    // XP2 declaration 0x2d4c9b0
    Value(uint key, int32 iValue);
    // XP2 declaration 0x2d4c9f0
    Value(uint key, uint32 uiValue);
    // XP2 declaration 0x2d4ca30
    Value(uint key, float fValue);
    // XP2 declaration 0x2d4ca80
    Value(uint key, int64 iValue);
    // XP2 declaration 0x2d4cac0
    Value(uint key, uint64 uiValue);
    // XP2 declaration 0x2d4cb00
    Value(uint key, const char * pszString);
    // XP2 declaration 0x2d4cb40
    Value(uint key, const char16 * pszString);
    // XP2 declaration 0x2d4cb90
    Value(uint key, const bool * pbValue, uint uiElementCount);
    // XP2 declaration 0x2d4cbe0
    Value(uint key, const int32 * piValue, uint uiElementCount);
    // XP2 declaration 0x2d4cc30
    Value(uint key, const uint32 * puiValue, uint uiElementCount);
    // XP2 declaration 0x2d4cc80
    Value(uint key, const int64 * piValue, uint uiElementCount);
    // XP2 declaration 0x2d4ccd0
    Value(uint key, const uint64 * puiValue, uint uiElementCount);
    // XP2 declaration 0x2d4cd20
    Value(uint key, const float * pfValue, uint uiElementCount);
    // XP2 declaration 0x2d4ce30
    Value(uint key, const Data::TypedVariant & kVariant);
    // XP2 declaration 0x2d4cd70  stock constructor
    Value(uint key, const GameCore::Player::ComponentID & kValue);
    // XP2 declaration 0x2d4cdd0  stock constructor
    Value(uint key, const GameCore::PlotCoord & kValue);
    // XP2 declaration 0x2d4ce80
    Value(uint key, Data::TypedVariant * pkVariant);
    // XP2 declaration 0x2d4b2a0
    uint GetKey() const;
    // No separate body
    void SetKey(uint);
    // XP2 declaration 0x2d4b2b0  stock game-access
    const Data::TypedVariant & GetValue() const;
    // No separate body
    Data::TypedVariant & EditValue();
private:
    uint m_uiKey;  // offset 0x0
    Data::TypedVariant m_kVariant;  // offset 0x8
};
}
#endif // XP2 scaffold
