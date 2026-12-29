#include "Reconstruction/inc/GameCore/Rules/Civilizations/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Civilizations.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Rules::Civilizations {

// Linux XP2 RVA 0x2bd8720
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0x2ea66215) return true;
    return false;
}

// Linux XP2 RVA 0x2bd8740
bool Instance::IsFinalKindOf(uint type) const { return type == 0x2ea66215; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd8690
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Civilizations.cpp"),
            22, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd8710
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd8780
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd87a0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd87c0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd8750
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Civilizations

// Linux XP2 RVA 0x2bd8790
void GameCore::Rules::Civilizations::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bd87b0
void GameCore::Rules::Civilizations::Instance::InitializePostLoad() {
}
