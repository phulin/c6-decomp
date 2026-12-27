#pragma once

#include "Libraries.hpp"

#include "hksBool.hpp"
#include "hksChar.hpp"
#include "hksSize.hpp"
#include "hks_debug_map.hpp"

struct HksCompilerSettings {
    enum BytecodeSharingFormat { BYTECODE_DEFAULT = 0, BYTECODE_INPLACE = 1, BYTECODE_REFERENCED = 2, };
    enum IntLiteralOptions { INT_LITERALS_NONE = 0, INT_LITERALS_LUD = 1, INT_LITERALS_32BIT = 1, INT_LITERALS_UI64 = 2, INT_LITERALS_64BIT = 2, INT_LITERALS_ALL = 3, };
protected:
    hksBool m_emitStructCode;
    const hksChar ** m_stripNames;
    hksBool m_emitGlobalMemoization;
    hksBool _m_isHksGlobalMemoTestingMode;
    HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
    HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
public:
    hks_debug_map m_debugMap;
    HksCompilerSettings();
    hksBool isEmitStruct() const;
    void setEmitStruct(hksBool);
    void setStrip(const hksChar **);
    const hksChar ** getStrip() const;
    hksSize getStripSize() const;
    hksBool isGlobalMemoization() const;
    void setGlobalMemoization(hksBool);
    hksBool _isHksGlobalMemoTestingMode() const;
    void _setHksGlobalMemoTestingMode(hksBool);
    HksCompilerSettings::BytecodeSharingFormat getBytecodeSharingFormat() const;
    void setBytecodeSharingFormat(HksCompilerSettings::BytecodeSharingFormat);
    void setIntLiteralsEnabled(HksCompilerSettings::IntLiteralOptions);
    HksCompilerSettings::IntLiteralOptions getIntLiteralsEnabled() const;
};
