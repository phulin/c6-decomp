#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.h"
#include <cstdint>

hksBool HksCompilerSettings::isEmitStruct() const { return m_emitStructCode; }
void HksCompilerSettings::setEmitStruct(hksBool value) { m_emitStructCode = value; }
const hksChar** HksCompilerSettings::getStrip() const { return m_stripNames; }
hksBool HksCompilerSettings::isGlobalMemoization() const { return m_emitGlobalMemoization; }
void HksCompilerSettings::setGlobalMemoization(hksBool value) { m_emitGlobalMemoization = value; }
hksBool HksCompilerSettings::_isHksGlobalMemoTestingMode() const { return _m_isHksGlobalMemoTestingMode; }
void HksCompilerSettings::_setHksGlobalMemoTestingMode(hksBool value) { _m_isHksGlobalMemoTestingMode = value; }
HksCompilerSettings::BytecodeSharingFormat HksCompilerSettings::getBytecodeSharingFormat() const {
    return m_bytecodeSharingFormat;
}
void HksCompilerSettings::setBytecodeSharingFormat(BytecodeSharingFormat value) {
    m_bytecodeSharingFormat = value;
}
HksCompilerSettings::IntLiteralOptions HksCompilerSettings::getIntLiteralsEnabled() const {
    return m_enableIntLiterals;
}
void HksCompilerSettings::setIntLiteralsEnabled(IntLiteralOptions value) {
    m_enableIntLiterals = value;
}

// XP2 exports the assignment operators for these two types.
// Member widths and offsets come from the move operators.
// The heap and state field names aren't available in the exports.
class HksFixedHeapSettings {
public:
    __declspec(dllexport) HksFixedHeapSettings& operator=(const HksFixedHeapSettings&) = default;
    __declspec(dllexport) HksFixedHeapSettings& operator=(HksFixedHeapSettings&&) = default;
private:
    std::uint64_t field00, field08, field10, field18;
    std::uint32_t field20;
    std::uint64_t field28;
};

class HksStateSettings {
public:
    __declspec(dllexport) HksStateSettings& operator=(const HksStateSettings&) = default;
    __declspec(dllexport) HksStateSettings& operator=(HksStateSettings&&) = default;
private:
    std::uint32_t field00, field04;
    std::uint64_t field08, field10, field18, field20, field28;
    std::uint32_t field30, field34, field38;
    HksCompilerSettings compiler;
    std::uint64_t field68;
    std::uint32_t field70;
    std::uint64_t field78;
    std::uint32_t field80, field84, field88;
};

static_assert(sizeof(HksCompilerSettings) == 40, "Windows settings size");
static_assert(sizeof(HksFixedHeapSettings) == 48, "Windows settings size");
static_assert(sizeof(HksStateSettings) == 144, "Windows settings size");
