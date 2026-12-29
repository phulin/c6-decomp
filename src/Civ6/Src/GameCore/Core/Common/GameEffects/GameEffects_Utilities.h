#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::LexicalConversion {

enum class LexicalType : int { Null = 0, Integer = 1, Real = 2, Text = 3, };

} // namespace GameEffects::LexicalConversion

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct ImprovementReference; }
namespace GameEffects { class ObjectPool; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

// XP2 declaration 0x244c060
void MakeHash(uint64_t & seed);
// XP2 declaration 0x233d560
std::string StringOrEmpty(const char * szText);

} // namespace GameEffects

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

namespace GameEffects {

// Linux XP2 RVA 0x241d5b0, 0x244c010
template<class T, class... Args>
void MakeHash(std::uint64_t& seed, const T& value, Args... args) {
    seed ^= std::MSVC2012::Detail::_Bitwise_hash<T>{}(value) + 0x9e3779b9u +
            (seed << 6) + (seed >> 2);
    MakeHash(seed, args...);
}

inline void MakeHash(uint64_t &) {}

// Linux XP2 RVA 0x242e6e0
template<class T>
bool ComponentID_LessThan(const T* a, const T* b) {
    if (!a || !b) return !a && b;
    const auto first = a->GetComponentID();
    return first < b->GetComponentID();
}

// Linux XP2 RVA 0x242e740
template<class T>
bool Index_LessThan(const T* a, const T* b) {
    if (!a || !b) return !a && b;
    return a->GetIndex() < b->GetIndex();
}

} // namespace GameEffects

namespace GameEffects::LexicalConversion {

// XP2 declaration 0x2326e80
bool Convert(const std::string & from, float & to);
// XP2 declaration 0x233d410
bool Convert(const std::string & from, int & to);
// XP2 declaration 0x233d4d0
bool Convert(float from, std::string & to);
// XP2 declaration 0x233d430
bool Convert(int from, std::string & to);
// XP2 declaration 0x2326da0
GameEffects::LexicalConversion::LexicalType GetLexicalType(const std::string & str);

} // namespace GameEffects::LexicalConversion
