#include "Data/TypedVariant.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <string>

namespace GameCore::Utilities {

namespace {
using GameCore::AI::Operation::OperationsListReader;

int readOperationList(OperationList& list, const char* listName, int (*readBase)(OperationList&, const char*)) {
    const unsigned capacity = list.capacity();
    auto* db = Context::Globals::GetGameplayDatabase();
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    Query count(db->Query(OperationsListReader::GetListSizeQuery(), -1));
    if (count) {
        count->Bind(1, listName, false);
        count->Step();
        list.reserve(static_cast<int>(capacity + count->GetInt(0)));
    }
    Query base(db->Query(OperationsListReader::GetBaseListQuery(), -1));
    if (base) {
        base->Bind(1, listName, false);
        base->Step();
        if (const char* parent = base->GetText(0)) readBase(list, parent);
    }
    if (!list.capacity()) return 0;

    Query values(db->Query(OperationsListReader::GetValueQuery(), -1));
    if (values) {
        values->Bind(1, listName, false);
        while (values->Step()) OperationsListReader::Apply(values.get(), list);
    }
    return static_cast<int>(list.size());
}
template<class Char>
unsigned int hash_wide_string(const Char* text) {
    if (!text) return UINT32_MAX;
    const auto length = std::char_traits<Char>::length(text);
    return GetLazyHasher().Calc(text, static_cast<std::int32_t>(length * sizeof(Char)), UINT32_MAX);
}
} // namespace

// Linux XP2 RVA 0x2165f30
template<> int LoadSortedList<OperationList, OperationsListReader>(OperationList& list, const char* listName) {
    return readOperationList(list, listName, LoadSortedList<OperationList, OperationsListReader>);
}

// Linux XP2 RVA 0x2166120
template<> int ModifySortedList<OperationList, OperationsListReader>(OperationList& list, const char* listName) {
    return readOperationList(list, listName, ModifySortedList<OperationList, OperationsListReader>);
}

// Linux XP2 RVA 0x2d577c0
Hash MakeHash(const char* name) {
    return GetLazyHasher().CalcString(name, UINT32_MAX);
}

// Linux XP2 RVA 0x2d577e0
unsigned int MakeHash(const char16_t* pszString) {
    return hash_wide_string(pszString);
}

// Linux XP2 RVA 0x2d57800
unsigned int MakeHash(const wchar_t* pszString) {
    return hash_wide_string(pszString);
}

// Linux XP2 RVA 0x2d57860
unsigned int MakeChecksum(const void* pvData, unsigned int uiSize) {
    return MakeChecksum(pvData, uiSize, GetChecksumSeed());
}

// Linux XP2 RVA 0x2d578d0
float Range(float fNum, float fLow, float fHigh) {
    if (fNum < fLow) return fLow;
    return fNum > fHigh ? fHigh : fNum;
}

// Linux XP2 RVA 0x2d57910
int ClampToPositveInt(int64_t iNum) {
    return static_cast<int>(std::clamp<std::int64_t>(iNum, 0, std::numeric_limits<int>::max()));
}

// Linux XP2 RVA 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    const std::int64_t value = iNum;
    return Simulation::Eras::ClampToInt(iDivisor ? value * 100 / iDivisor : value);
}

// Linux XP2 RVA 0x2d57b40
const ::Data::TypedVariant* FindVariant(const ::Data::TypedVariantKeyedContainer& kParameters,
                                        unsigned int uiParamType,
                                        unsigned int uiParamTypeAlias) {
    if (const auto* variant = kParameters.FindVariant(uiParamType)) return variant;
    return kParameters.FindVariant(uiParamTypeAlias);
}

// Linux XP2 RVA 0x2d57d30
unsigned int GetAlias(unsigned int uiParamType) {
    const auto& aliases = GetAliasArray(uiParamType);
    return aliases.empty() ? 0 : aliases.front();
}

template<class Char>
unsigned int hash_wide_string(const Char* text) {
    if (!text) return UINT32_MAX;
    const auto length = std::char_traits<Char>::length(text);
    return GetLazyHasher().Calc(text, static_cast<std::int32_t>(length * sizeof(Char)), UINT32_MAX);
}
} // namespace GameCore::Utilities
