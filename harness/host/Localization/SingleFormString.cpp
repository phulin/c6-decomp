#include "Localization/SingleFormString.hpp"
#include "Localization/ParameterArgument.hpp"

namespace Localization {

// Linux Civ6 VA 0x3beccd0
SingleFormString::SingleFormString() : plurality(1), gender(static_cast<Gender>(1)), parsed(false), valid(false) {}

// Linux Civ6 VA 0x3bece40
SingleFormString::SingleFormString(SingleFormString&& other)
    : base(std::move(other.base)), composed(std::move(other.composed)), plurality(other.plurality), gender(other.gender),
      traits(std::move(other.traits)), parameters(std::move(other.parameters)), parsed(other.parsed), valid(other.valid) {}

// Linux Civ6 VA 0x3becf20
SingleFormString::SingleFormString(const SingleFormString& other)
    : base(other.base), composed(other.composed), plurality(other.plurality), gender(other.gender),
      traits(other.traits), parameters(other.parameters), parsed(other.parsed), valid(other.valid) {}

// Linux Civ6 VA 0x3becff0
SingleFormString::~SingleFormString() {}

// Linux Civ6 VA 0x3bed0d0
SingleFormString& SingleFormString::operator=(const SingleFormString& other) {
    base = other.base;
    composed = other.composed;
    parameters = other.parameters;
    valid = other.valid;
    parsed = other.parsed;
    gender = other.gender;
    plurality = other.plurality;
    traits = other.traits;
    return *this;
}

// Linux Civ6 VA 0x3bed160
const SharedString& SingleFormString::GetBaseString() const { return base; }

// Linux Civ6 VA 0x3bed170
const SharedString& SingleFormString::GetComposedString() const { return composed; }

} // namespace Localization
