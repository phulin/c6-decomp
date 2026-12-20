"""Identify the defining namespace of demangled XP2 library functions."""

import re


LOCAL_TYPE_RETURN = re.compile(r"\)(?: const)?::\w+(?:\*| const&) (?=(?:eastl|std)::)")


def callable_name(name):
    """Ignore library types inside a return type, template arguments or parameters."""
    # Demangled function templates can have a qualified return type. Only
    # top-level whitespace separates that type from the actual function.
    depth = start = 0
    for i, char in enumerate(name):
        if not depth and char == "(":
            # R (*fastdelegate::detail::horrible_cast<...>(...))(Args...)
            # puts the callable inside the function pointer declarator.
            if name.startswith("(*fastdelegate::detail::horrible_cast<", i):
                return name[i + 2:]
            # Local pointer and const reference returns start with the enclosing
            # function of the local return type. It can also enclose a
            # lambda's operator()(...) const. Skip nested arguments.
            if match := LOCAL_TYPE_RETURN.search(name, i):
                end = match.start()
                if (name.count("(", i, end) == name.count(")", i, end) + 1
                        and name.count("<", i, end) == name.count(">", i, end)):
                    return name[match.end():]
            break
        if not depth and name.startswith("operator", i):
            break
        if char == "<":
            depth += 1
        elif char == ">" and depth:
            depth -= 1
        elif not depth and char.isspace():
            start = i + 1
    return name[start:]


def library_owner(name):
    if "std::" not in name and "eastl::" not in name:
        return ""
    name = callable_name(name)
    for ns in ("std", "eastl"):
        if name.startswith(ns + "::"):
            return ns
    return ""
