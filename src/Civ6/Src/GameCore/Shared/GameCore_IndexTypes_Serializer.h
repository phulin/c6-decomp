#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_SCIENCE;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FAITH;
} // namespace GameCore

namespace GameCore::IndexSerializer {

// Linux XP2 RVA 0x2194880
// Linux XP2 RVA 0x289a040
template<class T>
void YieldTypes_ReadArray(
    ::Serialization::IStream& stream,
    IndexList<T, Definition::DefinitionCollectionWithTypeIndex<Definition::Yield>,
              &Definitions::GetYieldDefinitions, void>& yields,
    bool needsSize) {
    const int version = GetVersion();
    yields.Reset();
    if (version >= 1) {
        stream >> yields;
        return;
    }

    // Unversioned saves store all six values in a fixed order, even
    // when a yield has no entry in the current definition collection.
    if (needsSize) {
        unsigned count;
        stream >> count;
    }
    T value;
    stream >> value;
    if (int(YIELD_FOOD) >= 0) yields[int(YIELD_FOOD)] = value;
    stream >> value;
    if (int(YIELD_PRODUCTION) >= 0) yields[int(YIELD_PRODUCTION)] = value;
    stream >> value;
    if (int(YIELD_GOLD) >= 0) yields[int(YIELD_GOLD)] = value;
    stream >> value;
    if (int(YIELD_SCIENCE) >= 0) yields[int(YIELD_SCIENCE)] = value;
    stream >> value;
    if (int(YIELD_CULTURE) >= 0) yields[int(YIELD_CULTURE)] = value;
    stream >> value;
    if (int(YIELD_FAITH) >= 0) yields[int(YIELD_FAITH)] = value;
}

} // namespace GameCore::IndexSerializer
