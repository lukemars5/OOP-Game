#include <cassert>
#include <iostream>

#include "LuaHelper.h"

extern "C"
{
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
}

#ifdef _WIN32
#pragma comment(lib, "liblua54.a")
#endif // _WIN32

LuaHelper::~LuaHelper()
{
	lua_close(m_state);
}

LuaHelper::LuaHelper()
{
	m_state = luaL_newstate();
	luaL_openlibs(m_state);
	assert(LuaCheck(luaL_dofile(L, "Script.lua")));
}

bool LuaHelper::LuaCheck(int id)
{
	if (id != LUA_OK)
	{
		std::cout << lua_tostring(m_state, -1) << std::endl;
		return false;
	}

	return true;
}
