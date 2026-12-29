#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

using lua_Integer = HksInteger;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

using lua_Number = HksNumber;

enum HksError { HKS_NO_ERROR = 0, LUA_ERRSYNTAX = -4, LUA_ERRFILE = -5, LUA_ERRRUN = -100, LUA_ERRMEM = -200, LUA_ERRERR = -300, HKS_THROWING_ERROR = -500, HKS_GC_YIELD = 1, };

enum HksBytecodeSharingMode { HKS_BYTECODE_SHARING_OFF = 0, HKS_BYTECODE_SHARING_ON = 1, HKS_BYTECODE_SHARING_SECURE = 2, };

enum HksBytecodeEndianness { HKS_BYTECODE_DEFAULT_ENDIAN = 0, HKS_BYTECODE_BIG_ENDIAN = 1, HKS_BYTECODE_LITTLE_ENDIAN = 2, };

using hks_debug_map = int (*)(const char *, int);

#ifdef _MSC_VER
#define C6_HKS_EXPORT __declspec(dllexport)
#else
#define C6_HKS_EXPORT
#endif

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
#ifdef _MSC_VER
    HksCompilerSettings(const HksCompilerSettings&) = default;
    HksCompilerSettings(HksCompilerSettings&&) = default;
    __declspec(dllexport) HksCompilerSettings& operator=(const HksCompilerSettings&) = default;
    __declspec(dllexport) HksCompilerSettings& operator=(HksCompilerSettings&&) = default;
#endif
    C6_HKS_EXPORT hksBool isEmitStruct() const;
    C6_HKS_EXPORT void setEmitStruct(hksBool);
    void setStrip(const hksChar **);
    C6_HKS_EXPORT const hksChar ** getStrip() const;
    hksSize getStripSize() const;
    C6_HKS_EXPORT hksBool isGlobalMemoization() const;
    C6_HKS_EXPORT void setGlobalMemoization(hksBool);
    C6_HKS_EXPORT hksBool _isHksGlobalMemoTestingMode() const;
    C6_HKS_EXPORT void _setHksGlobalMemoTestingMode(hksBool);
    C6_HKS_EXPORT HksCompilerSettings::BytecodeSharingFormat getBytecodeSharingFormat() const;
    C6_HKS_EXPORT void setBytecodeSharingFormat(HksCompilerSettings::BytecodeSharingFormat);
    C6_HKS_EXPORT void setIntLiteralsEnabled(HksCompilerSettings::IntLiteralOptions);
    C6_HKS_EXPORT HksCompilerSettings::IntLiteralOptions getIntLiteralsEnabled() const;
};

#undef C6_HKS_EXPORT

void hks_pushnamedcclosure(lua_State*, lua_CFunction, int, const char*, int);
