#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Utilities {

// XP2 declaration 0x2165f30
int LoadSortedList(xp2::Type<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >"> & list, const char * listName, xp2::Specialization<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::OperationsListReader">);
// XP2 declaration 0x2166120
int ModifySortedList(xp2::Type<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >"> & list, const char * listName, xp2::Specialization<"xp2::Types::Vector<GameCore::AI::Operation::OperationDef, xp2::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::OperationsListReader">);
// XP2 declaration 0x2d577e0
unsigned int MakeHash(const xp2::Type<"char16"> * pszString);
// XP2 declaration 0x2d57800
unsigned int MakeHash(const xp2::Type<"wchar_t"> * pszString);
// XP2 declaration 0x2d57860
unsigned int MakeChecksum(const void * pvData, unsigned int uiSize);
// XP2 declaration 0x2d578d0
float Range(float fNum, float fLow, float fHigh);
// XP2 declaration 0x2d57910
int ClampToPositveInt(int64_t iNum);
// XP2 declaration 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor);
// XP2 declaration 0x2d57b40
const xp2::Type<"Data::TypedVariant"> * FindVariant(const xp2::Type<"Data::TypedVariantKeyedContainer"> & kParameters, unsigned int uiParamType, unsigned int uiParamTypeAlias);
// XP2 declaration 0x2d57c60
void RegisterAlias(unsigned int uiParamType, unsigned int uiParamAlias);
// XP2 declaration 0x2d57d30
unsigned int GetAlias(unsigned int uiParamType);
} // namespace xp2::GameCore::Utilities
