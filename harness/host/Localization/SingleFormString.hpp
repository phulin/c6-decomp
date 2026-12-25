#pragma once

#include "Localization/SharedString.hpp"
#include "Localization/StringParameter.hpp"

#include <vector>

namespace Localization {

enum Gender {};

// One grammatical form of a text.
class SingleFormString {
public:
    SingleFormString();
    SingleFormString(const SingleFormString& other);
    SingleFormString(SingleFormString&& other);
    virtual ~SingleFormString();
    SingleFormString& operator=(const SingleFormString& other);
    const SharedString& GetBaseString() const;
    const SharedString& GetComposedString() const;

private:
    SharedString base;
    SharedString composed;
    unsigned int plurality;
    Gender gender;
    std::vector<SharedString> traits;
    std::vector<StringParameter> parameters;
    bool parsed;
    bool valid;
};

static_assert(sizeof(SingleFormString) == 0x88);

} // namespace Localization
