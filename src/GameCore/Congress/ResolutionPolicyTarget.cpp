#include "GameCore/Congress/ResolutionPolicyTarget.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5acb0
Serialization::OStream & ResolutionPolicyTarget::Write(Serialization::OStream & saveTo) const {
    return WriteTarget(saveTo);
}

// Linux XP2 RVA 0x2c5ad10
Serialization::IStream & ResolutionPolicyTarget::Read(Serialization::IStream & loadFrom) {
    return ReadTarget(loadFrom);
}

// Linux XP2 RVA 0x2c5a6a0
const char* ResolutionPolicyTarget::GetResolutionTypeString() const { return "PolicyType"; }

} // namespace GameCore::Congress
