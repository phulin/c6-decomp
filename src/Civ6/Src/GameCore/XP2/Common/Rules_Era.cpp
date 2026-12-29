#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"

namespace GameCore::Rules::Era {

// Linux XP2 RVA 0x2be60f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xffb92716) return true;
    return false;
}

// Linux XP2 RVA 0x2be6110
bool Instance::IsFinalKindOf(uint type) const { return type == 0xffb92716; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be6060
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Era.cpp"),
            25, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be60e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be6150
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be6170
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be6190
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2be6120
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Era

// Linux XP2 RVA 0x2be6160
void GameCore::Rules::Era::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2be6180
void GameCore::Rules::Era::Instance::InitializePostLoad() {
}
