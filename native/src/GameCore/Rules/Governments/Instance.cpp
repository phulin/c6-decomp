#include "GameCore/Rules/Governments/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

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
