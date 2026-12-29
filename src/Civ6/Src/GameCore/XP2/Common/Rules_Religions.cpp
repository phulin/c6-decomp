#include "Reconstruction/inc/GameCore/Rules/Religions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Religions.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Rules::Religions {

// Linux XP2 RVA 0x2bf21c0
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf21e0
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf2130
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Religions.cpp"),
            25, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf21b0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf2220
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf2240
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf2260
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf21f0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Religions

// Linux XP2 RVA 0x2bf2230
void GameCore::Rules::Religions::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bf2250
void GameCore::Rules::Religions::Instance::InitializePostLoad() {
}
