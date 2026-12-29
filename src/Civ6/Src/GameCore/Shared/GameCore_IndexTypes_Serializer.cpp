#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_SCIENCE;
extern int NUM_YIELD_TYPES;
} // namespace GameCore

namespace GameCore::IndexSerializer {

static int serialVersion = 1;
static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d341d0
void Initialize() {
    serialVersion = 1;
    YIELD_FAITH = Types::GetIndex(static_cast<YieldTypes>(0x7f0f8e76));
    YIELD_CULTURE = Types::GetIndex(static_cast<YieldTypes>(0xeb3f55e8u));
    YIELD_FOOD = Types::GetIndex(static_cast<YieldTypes>(0x24f057ec));
    YIELD_GOLD = Types::GetIndex(static_cast<YieldTypes>(0xb761634au));
    YIELD_PRODUCTION = Types::GetIndex(static_cast<YieldTypes>(0xbb19ce0au));
    YIELD_SCIENCE = Types::GetIndex(static_cast<YieldTypes>(0x3a81f8ab));
    NUM_YIELD_TYPES = Definitions::GetYieldDefinitions().GetCount();
}

// Linux XP2 RVA 0x2d34270
void InitializePostLoad() {
    serialVersion = 1;
}

// Linux XP2 RVA 0x2d34280
void SaveVersion(::Serialization::OStream & writeTo) {
    writeTo << CurrentVersion;
}

// Linux XP2 RVA 0x2d34290
void LoadVersion(::Serialization::IStream & loadFrom) {
    loadFrom >> serialVersion;
}

// Linux XP2 RVA 0x2d342a0
void SetNoVersion() {
    serialVersion = -1;
}

// Linux XP2 RVA 0x2d342b0
int GetVersion() {
    return serialVersion;
}

} // namespace GameCore::IndexSerializer

namespace GameCore {

// Initialize assigns these from the rules database.
YieldTypes YIELD_CULTURE;
YieldTypes YIELD_FAITH;
YieldTypes YIELD_FOOD;
YieldTypes YIELD_GOLD;
YieldTypes YIELD_PRODUCTION;
YieldTypes YIELD_SCIENCE;
int NUM_YIELD_TYPES;

} // namespace GameCore
