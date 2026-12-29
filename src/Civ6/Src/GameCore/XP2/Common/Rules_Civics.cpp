#include "Reconstruction/inc/GameCore/Rules/Civics/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Civics.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Rules::Civics {

// Linux XP2 RVA 0x2bd8590
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bd85b0
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd8500
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Civics.cpp"),
            25, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd8580
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd85f0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd8610
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd8630
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd85c0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Civics

// Linux XP2 RVA 0x2bd8600
void GameCore::Rules::Civics::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bd8620
void GameCore::Rules::Civics::Instance::InitializePostLoad() {
}
