#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd3580
void GameCore::Rules::Appeal::Instance::InitializePostLoad() {
}

// Linux XP2 RVA 0x2bd3560
void GameCore::Rules::Appeal::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Appeal {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd3460
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Appeal.cpp",
            42, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd34e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd34f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0x997e7b28) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bd3510
bool Instance::IsFinalKindOf(uint type) const { return type == 0x997e7b28; }

// Linux XP2 RVA 0x2bd3520
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd3550
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd3570
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd3590
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd3de0
uint Instance::GetID() const { return 0x997e7b28; }

} // namespace GameCore::Rules::Appeal
