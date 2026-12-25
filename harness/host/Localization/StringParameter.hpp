#pragma once

#include <memory>
#include <vector>

namespace Localization {

class ParameterArgument;

// One placeholder in a text. Only its layout and lifetime are known here.
struct StringParameter {
    unsigned int words[7];
    std::shared_ptr<ParameterArgument> argument1;
    std::shared_ptr<StringParameter> parameter1;
    std::shared_ptr<ParameterArgument> argument2;
    std::shared_ptr<StringParameter> parameter2;
    std::shared_ptr<ParameterArgument> argument3;
    std::shared_ptr<StringParameter> parameter3;
    std::vector<StringParameter> forms;
};

static_assert(sizeof(StringParameter) == 0x98);

} // namespace Localization
