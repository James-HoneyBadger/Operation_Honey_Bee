local count=0
local function check(v) assert(v); count=count+1 end
local a={3,1,2}; table.sort(a); check(table.concat(a,",")=="1,2,3")
check(string.gsub("abc123","%d","x")=="abcxxx")
check(utf8.len(utf8.char(0x41,0x20ac))==2)
local co=coroutine.create(function() coroutine.yield(42); return 43 end)
local ok,v=coroutine.resume(co); check(ok and v==42)
ok,v=coroutine.resume(co); check(ok and v==43 and coroutine.status(co)=="dead")
local caught=pcall(function() error("fixture") end); check(not caught)
check(math.floor(12.75)==12 and math.abs(-7)==7)
local f=assert(io.open("D:\\LUATEST.LUA","rb")); local s=f:read("*a"); f:close(); check(s:find("assert",1,true)~=nil)
assert(count==8)
print("LUA EXTENDED PASS 8/8")
