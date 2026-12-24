assert(6*7 == 42)
local a = {1,2,3}
assert(table.concat(a,",") == "1,2,3")
local function add(x) return function(y) return x+y end end
assert(add(20)(22)==42)
assert(string.match("Phoenix42","%d+")=="42")
print(_VERSION .. " : PASS arithmetic, tables, closures, patterns")
