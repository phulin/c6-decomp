#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.parts/AutoVariableString.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

inline AutoVariableString::AutoVariableString(const eastl::string& s) : eastl::string(s) {}

// Linux Civ6 VA 0x3c49c18
FAutoVariableBase::FAutoVariableBase() {}

// Linux Civ6 VA 0x3c49c28
FAutoVariableBase::FAutoVariableBase(const AutoVariableString& name, FAutoArchive& owner) {
    owner.add(*this);
    owner.setVariableName(*this, name);
}

// Linux Civ6 VA 0x3c49c66
FAutoVariableBase::FAutoVariableBase(const AutoVariableString& name, FAutoArchive& owner, bool) {
    owner.add(*this);
    owner.setVariableName(*this, name);
}

// Linux Civ6 VA 0x3c49ca4
FAutoVariableBase::~FAutoVariableBase() {}

// Linux Civ6 VA 0x3c49d7c
AutoVariableString FAutoVariableBase::debugDump(const AutoVariableCallStack&) const {
    return "Variable Out Of Sync : " + name();
}

// Linux Civ6 VA 0x3c49dfe
std::size_t FAutoVariableBase::GetReleaseMemSize() const { return 0; }

// Linux Civ6 VA 0x3c49e08
const AutoVariableString& FAutoVariableBase::GetEmptyString() {
    static AutoVariableString empty;
    return empty;
}
