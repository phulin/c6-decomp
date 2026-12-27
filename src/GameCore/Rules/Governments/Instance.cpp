#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Governments/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Governments/Instance.cpp.h"

// Linux XP2 RVA 0x2bea7c0
void GameCore::Rules::Governments::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Governments {

// Linux XP2 RVA 0x2bea730
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bea750
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bea820
uint Instance::GetID() const { return 0xbf8f7586; }

} // namespace GameCore::Rules::Governments

// Linux XP2 RVA 0x2bea7a0
void GameCore::Rules::Governments::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Governments {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bea6a0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Governments.cpp",
            25, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bea720
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bea760
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bea790
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bea7b0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bea7d0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Governments
