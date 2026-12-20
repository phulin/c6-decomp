#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2be6180
void GameCore::Rules::Era::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Era {

// Linux XP2 RVA 0x2be60f0
bool Instance::IsKindOf(uint type) const { return type == 0 || type == 0xffb92716; }

// Linux XP2 RVA 0x2be6110
bool Instance::IsFinalKindOf(uint type) const { return type == 0xffb92716; }

// Linux XP2 RVA 0x2be61e0
uint Instance::GetID() const { return 0xffb92716; }

} // namespace GameCore::Rules::Era

// Linux XP2 RVA 0x2be6160
void GameCore::Rules::Era::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Era {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be6060
IInstance* Create() {
    if (!ms_pkInstance) ms_pkInstance = new Instance;
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be60e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be6120
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2be6150
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be6170
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be6190
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Era
