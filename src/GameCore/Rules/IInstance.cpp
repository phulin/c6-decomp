#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bd3ce0
IInstance::IInstance() = default;

// Linux XP2 RVA 0x2bd3df0
IInstance::~IInstance() = default;

bool IInstance::IsKindOf(unsigned int type) const { return type == GetID(); }
bool IInstance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bd3e00
void IInstance::InitializePostLoad() {}

} // namespace GameCore::Rules
