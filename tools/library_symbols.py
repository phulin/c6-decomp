"""Identify the defining namespace of demangled XP2 library functions."""


def callable_name(name):
    """Ignore library types inside a return type, template arguments or parameters."""
    # Demangled function templates can have a qualified return type. Only
    # top-level whitespace separates that type from the actual function.
    depth = start = 0
    for i, char in enumerate(name):
        if not depth and (char == "(" or name.startswith("operator", i)):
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
