#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Techs/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Techs/Instance.cpp.h"

// Linux XP2 RVA 0x2bf23e0
void GameCore::Rules::Techs::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Techs {

// Linux XP2 RVA 0x2bf2350
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf2370
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf2440
uint Instance::GetID() const { return 0xe09a3f3c; }

} // namespace GameCore::Rules::Techs

// Linux XP2 RVA 0x2bf23c0
void GameCore::Rules::Techs::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Techs {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf22c0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Techs.cpp",
            25, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf2340
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf2380
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bf23b0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf23d0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf23f0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Techs
