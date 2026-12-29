#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Crypto { class CRC; }
namespace Data { class TypedVariant; }
namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore { class Random; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/char16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Utilities {

// XP2 declaration 0x2d578f0
int ClampToInt(int64 iNum);
// XP2 declaration 0x2d57910
int ClampToPositveInt(int64 iNum);
// XP2 declaration 0x2d57aa0
int ComputePercentComplete(int iProgressRequired, GameCore::FixedPoint iProgressSoFar);
// XP2 declaration 0x2d57990
int ComputeTurnsLeft(int iProgressRequired, GameCore::FixedPoint xProgressSoFar, GameCore::FixedPoint xProgressPerTurn);
// XP2 declaration 0x2d57b70
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, uint uiParamType);
// XP2 declaration 0x2d57b40
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, uint uiParamType, uint uiParamTypeAlias);
// XP2 declaration 0x2d57d30
uint GetAlias(uint uiParamType);
// XP2 declaration 0x2d57bf0
const GameCore::Utilities::AliasArray & GetAliasArray(uint uiParamType);
// XP2 declaration 0x2d57820
uint GetChecksumSeed();
// XP2 declaration 0x2d57760
Crypto::CRC & GetLazyHasher();
// XP2 declaration 0x2d57dc0
uint GetNumberOrHash(const ::Data::TypedVariant * pkVariant);
// XP2 declaration 0x2d57860
uint MakeChecksum(const void * pvData, uint uiSize);
// XP2 declaration 0x2d57830
uint MakeChecksum(const void * pvData, uint uiSize, uint uiCurrentChecksum);
// XP2 declaration 0x2d577e0
uint MakeHash(const char16 * pszString);
// XP2 declaration 0x2d577c0
uint MakeHash(const char * pszString);
// XP2 declaration 0x2d57800
uint MakeHash(const wchar_t * pszString);
// XP2 declaration 0x2d57890
void MakeShuffledArray(int * piShuffle, int iNum, GameCore::Random & rand_wincompatible);
// XP2 declaration 0x2d578d0
float Range(float fNum, float fLow, float fHigh);
// XP2 declaration 0x2d578c0
int Range(int iNum, int iLow, int iHigh);
// XP2 declaration 0x2d57c60
void RegisterAlias(uint uiParamType, uint uiParamAlias);
// XP2 declaration 0x2d57930
int ScaleByPercentageClamped(int iNum, int iMultiplier);
// XP2 declaration 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor);

} // namespace GameCore::Utilities
