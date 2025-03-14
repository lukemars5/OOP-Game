#include <cassert>
#include <iostream>
#include <string>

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

LuaHelper& LuaHelper::Get()
{
	static LuaHelper instance;
	return instance;
}

int LuaHelper::GetInt(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_isinteger(m_state, -1));
	return static_cast<int>(lua_tointeger(m_state, -1));
}

unsigned LuaHelper::GetUint(const std::string& key)
{
	if (int test = GetInt(key); test > 0)
	{
		return static_cast<unsigned>(test);
	}
}

float LuaHelper::GetFloat(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_isnumber(m_state, -1));
	return static_cast<float>(lua_tonumber(m_state, -1));
}

LuaHelper::LuaHelper()
{
	m_state = luaL_newstate();
	luaL_openlibs(m_state);

#ifdef _DEBUG
	assert(LuaCheck(luaL_dofile(m_state, "Script.lua")));
#else
	LuaCheck(luaL_dofile(m_state, "Script.lua"));
#endif // _DEBUG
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
