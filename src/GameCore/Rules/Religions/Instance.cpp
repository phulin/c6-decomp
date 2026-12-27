#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Religions/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Religions/Instance.cpp.h"

// Linux XP2 RVA 0x2bf2250
void GameCore::Rules::Religions::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Religions {

// Linux XP2 RVA 0x2bf21c0
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf21e0
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf22b0
uint Instance::GetID() const { return 0x64423157; }

} // namespace GameCore::Rules::Religions

// Linux XP2 RVA 0x2bf2230
void GameCore::Rules::Religions::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Religions {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf2130
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Religions.cpp",
            25, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf21b0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf21f0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bf2220
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf2240
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf2260
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Religions
