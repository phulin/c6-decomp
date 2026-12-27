#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Buildings/Instance.cpp.h"

// Linux XP2 RVA 0x2bd3fe0
void GameCore::Rules::Buildings::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Buildings {

// Linux XP2 RVA 0x2bd3f50
bool Instance::IsKindOf(uint type) const {
    if (type == 0) return true;
    if (type != 0x216c57b7) return false;
    return true;
}

// Linux XP2 RVA 0x2bd3f70
bool Instance::IsFinalKindOf(uint type) const { return type == 0x216c57b7; }

// Linux XP2 RVA 0x2bd4040
uint Instance::GetID() const { return 0x216c57b7; }

} // namespace GameCore::Rules::Buildings

// Linux XP2 RVA 0x2bd3fc0
void GameCore::Rules::Buildings::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Buildings {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd3ec0
IInstance* Create() {
    if (!ms_pkInstance)
        ms_pkInstance = new (Platform::GetMemBlockType(),
                            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Buildings.cpp",
                            25, 51, 0) Instance;
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd3f40
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd3f80
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd3fb0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd3fd0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd3ff0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Buildings
