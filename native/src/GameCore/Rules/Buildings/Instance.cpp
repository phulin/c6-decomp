#include "GameCore/Rules/Buildings/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd3fe0
void GameCore::Rules::Buildings::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Buildings {

// Linux XP2 RVA 0x2bd3f50
bool Instance::IsKindOf(uint type) const { return type == 0 || type == 0x216c57b7; }

// Linux XP2 RVA 0x2bd3f70
bool Instance::IsFinalKindOf(uint type) const { return type == 0x216c57b7; }

// Linux XP2 RVA 0x2bd4040
uint Instance::GetID() const { return 0x216c57b7; }

} // namespace GameCore::Rules::Buildings

// Linux XP2 RVA 0x2bd3fc0
void GameCore::Rules::Buildings::Instance::Write(::Serialization::OStream &) {}
