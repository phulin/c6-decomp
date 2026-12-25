-- A placeholder policy: found cities when possible, and otherwise let the
-- harness's seeded random numbers choose among the legal options.
--
-- c6-native-arena stops the game when a unit deletes itself, and when a city
-- purchase or citizen order does not have the exact effect it expects, so
-- those are never chosen.
return function(ctx)
    local options, count = ctx.options, #ctx.options
    for index, option in ipairs(options) do
        if option.name == "found_city" then return index end
        if option.name == "PASS" and ctx.kind:sub(1, 5) == "city_" then return index end
    end
    for step = 0, count - 1 do
        local index = (ctx.random_index - 1 + step) % count + 1
        if options[index].name ~= "DELETE" then return index end
    end
    return ctx.random_index
end
