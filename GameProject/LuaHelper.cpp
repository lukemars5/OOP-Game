extern "C"
{
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
}

#ifdef _WIN32
#pragma comment(lib, "liblua54.a")
#endif // _WIN32

#include <cassert>
#include <string>
#include <cstdlib>
#include <SimpleMath.h>
#include <map>

#include "LuaHelper.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

std::map<std::string, Dispatcher::Command> Dispatcher::library;

LuaHelper& LuaHelper::Get()
{
	static LuaHelper instance;
	return instance;
}

int LuaHelper::GetInt(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_isinteger(m_state, -1));
	int value{ static_cast<int>(lua_tointeger(m_state, -1)) };
	lua_pop(m_state, 1);
	return value;
}

unsigned LuaHelper::GetUint(const std::string& key)
{
	if (int test = GetInt(key); test > 0)
	{
		return static_cast<unsigned>(test);
	}

	WDBOUT("Error: GetUint returned a signed integer.");
	return NULL;
}

float LuaHelper::GetFloat(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_isnumber(m_state, -1));
	float value = static_cast<float>(lua_tonumber(m_state, -1));
	lua_pop(m_state, 1);
	return value;
}

std::string LuaHelper::GetString(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_isstring(m_state, -1));
	std::string value = static_cast<std::string>(lua_tostring(m_state, -1));
	lua_pop(m_state, 1);
	return value;
}

Vector2 LuaHelper::GetVector2(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_istable(m_state, -1));

	lua_pushstring(m_state, "x");
	lua_gettable(m_state, -2);
	float x{ static_cast<float>(lua_tonumber(m_state, -1)) };
	lua_pop(m_state, 1);

	lua_pushstring(m_state, "y");
	lua_gettable(m_state, -2);
	float y{ static_cast<float>(lua_tonumber(m_state, -1)) };
	lua_pop(m_state, 1);

	return Vector2(x, y);
}

Vector2 LuaHelper::GetVector2Int(const std::string& key)
{
	lua_getglobal(m_state, key.c_str());
	assert(lua_istable(m_state, -1));

	lua_pushstring(m_state, "x");
	lua_gettable(m_state, -2);
	int x{ static_cast<int>(lua_tointeger(m_state, -1)) };
	lua_pop(m_state, 1);

	lua_pushstring(m_state, "y");
	lua_gettable(m_state, -2);
	int y{ static_cast<int>(lua_tointeger(m_state, -1)) };
	lua_pop(m_state, 1);

	return Vector2(x, y);
}

float LuaHelper::CallRandomNumber(float min, float max)
{
	lua_getglobal(m_state, "RandomNumber");
	assert(lua_isfunction(m_state, -1));

	lua_pushnumber(m_state, min);
	lua_pushnumber(m_state, max);
	assert(LuaCheck(lua_pcall(m_state, 2, 1, 0)));

	float result = static_cast<float>(lua_tonumber(m_state, -1));
	lua_pop(m_state, 2);
	return result;
}

float LuaHelper::CallDeg2Rad(float angle)
{
	lua_getglobal(m_state, "Deg2Rad");
	assert(lua_isfunction(m_state, -1));

	lua_pushnumber(m_state, angle);
	assert(LuaCheck(lua_pcall(m_state, 1, 1, 0)));

	float result = static_cast<float>(lua_tonumber(m_state, -1));
	lua_pop(m_state, 1);
	return result;
}

Vector2 LuaHelper::CallAngleToVector2(float angle)
{
	lua_getglobal(m_state, "AngleToVector2");
	assert(lua_isfunction(m_state, -1));

	lua_pushnumber(m_state, angle);
	assert(LuaCheck(lua_pcall(m_state, 1, 2, 0)));

	lua_pop(m_state, 1);

	lua_pushstring(m_state, "x");
	lua_gettable(m_state, -2);
	float x{ static_cast<float>(lua_tonumber(m_state, -1)) };
	lua_pop(m_state, 1);

	lua_pushstring(m_state, "y");
	lua_gettable(m_state, -2);
	float y{ static_cast<float>(lua_tonumber(m_state, -1)) };
	lua_pop(m_state, 1);

	return Vector2(x, y);
}

DirectX::SimpleMath::Vector2 LuaHelper::CallRandomPosition(bool isInsideWindow)
{
	lua_getglobal(m_state, "RandomPosition");
	assert(lua_isfunction(m_state, -1));

	lua_pushnumber(m_state, isInsideWindow);
	assert(LuaCheck(lua_pcall(m_state, 1, 2, 0)));

	lua_pop(m_state, 1);

	lua_pushstring(m_state, "x");
	lua_gettable(m_state, -2);
	float x{ static_cast<float>(lua_tonumber(m_state, -1)) };
	lua_pop(m_state, 1);

	lua_pushstring(m_state, "y");
	lua_gettable(m_state, -2);
	float y{ static_cast<float>(lua_tonumber(m_state, -1)) };
	lua_pop(m_state, 1);

	return Vector2(x, y);
}

void LuaHelper::CallVoidVoidCfunc(const std::string& name)
{
	lua_getglobal(m_state, name.c_str());
	assert(lua_isfunction(m_state, -1));
	assert(LuaCheck(lua_pcall(m_state, 0, 0, 0)));
}

lua_State* LuaHelper::GetState()
{
	return m_state;
}

LuaHelper::LuaHelper()
{
	m_state = luaL_newstate();
	luaL_openlibs(m_state);

	try
	{
		if (!LuaCheck(luaL_dofile(m_state, "Script.lua")))
		{
			throw "Lua initialisation failed!";
		}

		WDBOUT("Lua initialised!");
	}
	catch (const char* exception)
	{
		WDBOUT(L"Error: " << exception);
		std::abort();
	}
}

bool LuaHelper::LuaCheck(int id)
{
	if (id != LUA_OK)
	{
		WDBOUT(lua_tostring(m_state, -1));
		return false;
	}

	return true;
}

int Dispatcher::LuaCall(lua_State* L)
{
	std::string name = lua_tostring(L, 1);
	std::map<std::string, Command>::iterator it = library.find(name);
	assert(it != library.end());

	Command& command = (*it).second;
	if (command.voidintfunction)
	{
		int parameter = lua_tointeger(L, 2);
		command.voidintfunction(parameter);
		lua_pop(L, 1);
	}

	return 1;
}

void Dispatcher::Init(lua_State* L)
{
	lua_register(L, "CDispatcher", LuaCall);
}

void Dispatcher::Register(const std::string& name, Command command)
{
	assert(library.find(name) == library.end());
	library[name] = command;
}
