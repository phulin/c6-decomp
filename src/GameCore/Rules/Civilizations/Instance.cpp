#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Civilizations/Instance.cpp.h"

// Linux XP2 RVA 0x2bd87b0
void GameCore::Rules::Civilizations::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Civilizations {

// Linux XP2 RVA 0x2bd8720
bool Instance::IsKindOf(uint type) const {
    if (type == 0x2ea66215) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bd8740
bool Instance::IsFinalKindOf(uint type) const { return type == 0x2ea66215; }

// Linux XP2 RVA 0x2bd8810
uint Instance::GetID() const { return 0x2ea66215; }

} // namespace GameCore::Rules::Civilizations

// Linux XP2 RVA 0x2bd8790
void GameCore::Rules::Civilizations::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Civilizations {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd8690
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Civilizations.cpp",
            22, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd8710
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd8750
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd8780
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd87a0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd87c0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Civilizations
